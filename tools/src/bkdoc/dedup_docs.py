"""PDF / binary-document and web-page deduplication evidence.

All inputs are untrusted cached files: they are hashed and parsed as text only.
"""

import hashlib
import json
import re
import zipfile
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
from typing import Any

import numpy as np
from rapidfuzz import fuzz, process

from bkdoc import urls

NEAR_DUP = 90
FAMILY_MIN = 70
FAMILY_LEN_RATIO = 0.4
CMP_CHARS = 20000
MIN_TEXT = 300
BIN_EXT = {".pdf", ".docx", ".xlsx", ".xls", ".doc", ".pptx"}
MAX_PDF_PAGES = 500
MAX_ZIP_MEMBER = 20 * 1024 * 1024

VERSION_RES = [
    re.compile(r"DS-BK\d{4}-[A-Z]\d+", re.I),
    re.compile(r"\bV(?:ersion)?\s?\d+(?:\.\d+)+\b", re.I),
    re.compile(r"\bv\d+\b(?![.\d])", re.I),
    re.compile(r"\bRev(?:ision)?\.?\s?[A-Z0-9][\w.]*", re.I),
    re.compile(r"\b20[12]\d[01]\d[0-3]\d\b"),
    re.compile(r"\b20[12]\d[-./][01]?\d[-./][0-3]?\d\b"),
]
CHIP_RE = re.compile(r"(?i)\bBK48[12]9")
REG_RE = re.compile(r"REG_[0-9A-Fa-f]{2}")


# ---------------------------------------------------------------- helpers


def norm_doc_text(text: str) -> str:
    return " ".join(text.lower().split())


def text_hash(norm: str) -> str | None:
    return hashlib.sha256(norm.encode(errors="replace")).hexdigest() if len(norm) >= 200 else None


def version_tokens(*sources: str) -> list[str]:
    seen: list[str] = []
    for src in sources:
        for rx in VERSION_RES:
            for m in rx.finditer(src or ""):
                tok = " ".join(m.group(0).split())
                if tok.lower() not in {s.lower() for s in seen}:
                    seen.append(tok)
    return seen[:12]


def first_line(text: str) -> str:
    for line in text.splitlines():
        line = " ".join(line.split())
        if sum(c.isalnum() for c in line) >= 4:
            return line[:160]
    return ""


def components(n: int, edges: list[tuple[int, int]]) -> list[list[int]]:
    parent = list(range(n))

    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for a, b in edges:
        parent[find(a)] = find(b)
    groups: dict[int, list[int]] = defaultdict(list)
    for i in range(n):
        groups[find(i)].append(i)
    return [g for g in groups.values() if len(g) > 1]


def near_pairs(texts: list[str], threshold: int, workers: int) -> list[tuple[int, int, int]]:
    """Pairs (i, j, score) with token_set_ratio >= threshold on the first CMP_CHARS chars."""
    if len(texts) < 2:
        return []
    head = [t[:CMP_CHARS] for t in texts]
    mat = process.cdist(
        head, head, scorer=fuzz.token_set_ratio, score_cutoff=threshold, workers=workers,
        dtype=np.uint8,
    )  # fmt: skip
    out = []
    for i in range(len(texts)):
        for j in range(i + 1, len(texts)):
            if mat[i][j] >= threshold:
                out.append((i, j, int(mat[i][j])))
    return out


# ---------------------------------------------------------------- extraction


def extract_document(path: str) -> dict[str, Any]:
    """Metadata and text of a PDF/docx/xlsx file. Never raises."""
    ext = Path(path).suffix.lower()
    info: dict[str, Any] = {"pages": None, "text": ""}
    try:
        if ext == ".pdf":
            import logging

            from pypdf import PdfReader

            logging.getLogger("pypdf").setLevel(logging.CRITICAL)

            reader = PdfReader(path)
            info["pages"] = len(reader.pages)
            md = reader.metadata
            if md:
                info.update(
                    title=md.title, author=md.author, creator=md.creator,
                    created=str(md.get("/CreationDate", "") or "") or None,
                )  # fmt: skip
            chunks = []
            for i, page in enumerate(reader.pages):
                if i >= MAX_PDF_PAGES:
                    break
                try:
                    chunks.append(page.extract_text() or "")
                except Exception:  # noqa: BLE001
                    chunks.append("")
            info["text"] = "\n".join(chunks)
        elif ext in {".docx", ".xlsx"}:
            member = "word/document.xml" if ext == ".docx" else "xl/sharedStrings.xml"
            with zipfile.ZipFile(path) as zf:
                data = zf.open(member).read(MAX_ZIP_MEMBER)
            xml = data.decode("utf-8", errors="replace")
            info["text"] = re.sub(r"\s+", " ", re.sub(r"<[^>]+>", " ", xml))
    except Exception as exc:  # noqa: BLE001
        info["error"] = f"{type(exc).__name__}: {exc}"[:200]
    return info


# ---------------------------------------------------------------- PDF / binary docs


def extract_cached(args: tuple[str, str, str]) -> dict[str, Any]:
    """extract_document with an on-disk cache keyed by sha256 (under .cache/dedup/extracted)."""
    sha, path, cache_dir = args
    cf = Path(cache_dir) / f"{sha}.json"
    try:
        return json.loads(cf.read_text())
    except OSError, ValueError:
        pass
    res = extract_document(path)
    try:
        cf.parent.mkdir(parents=True, exist_ok=True)
        cf.write_text(json.dumps(res, ensure_ascii=False))
    except OSError, ValueError:
        pass
    return res


def _read_text(path: Path) -> str | None:
    try:
        return path.read_text(errors="replace")
    except OSError:
        return None


def _collect_refs(
    cache: Path, entries: dict[str, dict[str, Any]], code: dict[str, Any]
) -> tuple[list[dict[str, Any]], list[dict[str, Any]]]:
    """All document references (one per file copy) and failed catalog pdf fetches."""
    refs: list[dict[str, Any]] = []
    failed: list[dict[str, Any]] = []
    for mp in sorted((cache / "pdf").glob("*.meta.json")):
        meta = json.loads(mp.read_text())
        eid = mp.name.removesuffix(".meta.json")
        pdf = cache / "pdf" / f"{eid}.pdf"
        if not meta.get("ok") or not pdf.is_file() or meta.get("flags") == ["not_pdf"]:
            failed.append({"id": eid, "error": meta.get("error"), "flags": meta.get("flags")})
            continue
        refs.append(
            {"ref": f"pdf:{eid}", "source": "catalog-pdf", "catalog_id": eid, "path": str(pdf),
             "name": pdf.name, "sha256": meta["sha256"], "size": meta.get("size"),
             "meta": meta.get("pdf") or {}, "txt": str(pdf.with_suffix(".txt"))}
        )  # fmt: skip
    for mp in sorted((cache / "files").glob("*/meta.json")):
        meta = json.loads(mp.read_text())
        if not meta.get("ok") or Path(meta.get("filename", "")).suffix.lower() not in BIN_EXT:
            continue
        f = mp.parent / meta["filename"]
        if f.is_file():
            refs.append(
                {"ref": f"file:{mp.parent.name}", "source": "catalog-file",
                 "catalog_id": mp.parent.name, "path": str(f), "name": f.name,
                 "sha256": meta["sha256"], "size": meta.get("size"),
                 "meta": meta.get("pdf") or {}, "txt": str(f) + ".txt"}
            )  # fmt: skip
    for rid, repo in sorted(code["repos"].items()):
        sub = {"repo": "code", "fork": "forks"}.get(repo["kind"])
        if not sub:
            continue
        for d in repo["binary_docs"]:
            refs.append(
                {"ref": f"repo:{rid}:{d['path']}", "source": "repo", "catalog_id": None,
                 "repo": rid, "path": str(cache / sub / rid / "repo" / d["path"]),
                 "name": Path(d["path"]).name, "sha256": d["sha256"], "size": d["size"],
                 "meta": {}, "txt": None}
            )  # fmt: skip
    return refs, failed


def _label(docs: list[dict[str, Any]], entries: dict[str, dict[str, Any]]) -> str:
    names = sorted({n for d in docs for n in d["names"]})
    ids = sorted({c for d in docs for c in d["catalog_ids"]})
    repos = sorted({r["repo"] for d in docs for r in d["repo_copies"]})
    parts = [", ".join(names[:3])]
    if ids:
        parts.append("catalog " + ",".join(ids[:10]))
    if repos:
        parts.append(f"{len(repos)} repo(s)")
    return " | ".join(parts)


def build_pdf_report(
    cache: Path, entries: dict[str, dict[str, Any]], code: dict[str, Any], workers: int
) -> dict[str, Any]:
    refs, failed = _collect_refs(cache, entries, code)
    by_sha: dict[str, list[dict[str, Any]]] = defaultdict(list)
    for r in refs:
        by_sha[r["sha256"]].append(r)
    # text and metadata per unique sha: prefer cached .txt, else extract
    info: dict[str, dict[str, Any]] = {}
    to_extract: list[tuple[str, str]] = []
    for sha, rs in by_sha.items():
        text = None
        meta: dict[str, Any] = {}
        for r in rs:
            if r["txt"] and (t := _read_text(Path(r["txt"]))) is not None:
                text = t
                m = r["meta"]
                meta = {"pages": m.get("pages"), "title": m.get("pdf_title"),
                        "author": m.get("pdf_author"), "creator": m.get("pdf_creator"),
                        "created": m.get("pdf_creation_date")}  # fmt: skip
                break
        if text is None:
            to_extract.append((sha, rs[0]["path"]))
            info[sha] = {}
        else:
            info[sha] = {**meta, "text": text}
    if to_extract:
        with ProcessPoolExecutor(max_workers=workers) as ex:
            for (sha, _p), res in zip(
                to_extract,
                ex.map(
                    extract_cached,
                    [(sha, p, str(cache / "dedup" / "extracted")) for sha, p in to_extract],
                    chunksize=1,
                ),
                strict=True,
            ):
                info[sha] = res
    docs: list[dict[str, Any]] = []
    for sha, rs in sorted(by_sha.items()):
        i = info[sha]
        text = i.get("text") or ""
        norm = norm_doc_text(text)
        head = text[:3000]
        name = rs[0]["name"]
        docs.append(
            {
                "sha256": sha,
                "size": rs[0]["size"],
                "ext": Path(name).suffix.lower(),
                "names": sorted({r["name"] for r in rs}),
                "catalog_ids": sorted({r["catalog_id"] for r in rs if r["catalog_id"]}),
                "catalog_titles": sorted(
                    {(entries.get(r["catalog_id"]) or {}).get("title") or ""
                     for r in rs if r["catalog_id"]} - {""}
                ),
                "repo_copies": sorted(
                    ({"repo": r["repo"], "path": r["ref"].split(":", 2)[2]}
                     for r in rs if r["source"] == "repo"),
                    key=lambda d: (d["repo"], d["path"]),
                ),
                "pages": i.get("pages"),
                "title": i.get("title"),
                "author": i.get("author"),
                "creator": i.get("creator"),
                "created": i.get("created"),
                "first_line": first_line(text),
                "versions": version_tokens(head, str(i.get("title") or ""), name),
                "text_chars": len(norm),
                "text_hash": text_hash(norm),
                "extract_error": i.get("error"),
                "_norm": norm,
            }
        )  # fmt: skip
    exact = [
        {"sha256": d["sha256"], "label": _label([d], entries),
         "refs": sorted(r["ref"] for r in by_sha[d["sha256"]])}
        for d in docs
        if len(by_sha[d["sha256"]]) > 1
    ]  # fmt: skip
    by_text: dict[str, list[dict[str, Any]]] = defaultdict(list)
    for d in docs:
        if d["text_hash"]:
            by_text[d["text_hash"]].append(d)
    text_groups = [
        {"text_hash": h, "sha256s": [d["sha256"] for d in ds], "label": _label(ds, entries)}
        for h, ds in by_text.items()
        if len(ds) > 1
    ]
    with_text = [d for d in docs if d["text_chars"] >= MIN_TEXT]
    pairs = near_pairs([d["_norm"] for d in with_text], FAMILY_MIN, workers)
    strict = [p for p in pairs if p[2] >= NEAR_DUP]
    loose = [
        p
        for p in pairs
        if min(with_text[p[0]]["text_chars"], with_text[p[1]]["text_chars"])
        >= FAMILY_LEN_RATIO * max(with_text[p[0]]["text_chars"], with_text[p[1]]["text_chars"])
    ]

    def groups(ps: list[tuple[int, int, int]]) -> list[dict[str, Any]]:
        out = []
        for comp in components(len(with_text), [(a, b) for a, b, _ in ps]):
            members = [with_text[i] for i in comp]
            cset = set(comp)
            scores = [s for a, b, s in ps if a in cset and b in cset]
            out.append(
                {
                    "sha256s": [m["sha256"] for m in members],
                    "min_score": min(scores),
                    "label": _label(members, entries),
                    "members": [
                        {"sha256": m["sha256"], "names": m["names"][:3], "pages": m["pages"],
                         "created": m["created"], "versions": m["versions"],
                         "first_line": m["first_line"], "text_chars": m["text_chars"]}
                        for m in members
                    ],
                }
            )  # fmt: skip
        return sorted(out, key=lambda g: -len(g["sha256s"]))

    near = groups(strict)
    families = groups(loose)
    for f in families:
        ver = sorted({v for m in f["members"] for v in m["versions"]})
        f["label"] = f"{f['label']} | versions: {', '.join(ver[:8])}"
    catalog_shas = {d["sha256"] for d in docs if d["catalog_ids"]}
    for d in docs:
        d.pop("_norm")
    repo_docs = [d for d in docs if d["repo_copies"]]
    counts = {
        "document_refs": len(refs),
        "unique_sha256": len(docs),
        "failed_catalog_pdf_fetches": len(failed),
        "exact_groups": len(exact),
        "text_hash_groups": len(text_groups),
        "near_groups": len(near),
        "families": len(families),
        "docs_with_text": len(with_text),
        "repo_docs_unique": len(repo_docs),
        "repo_docs_matching_catalog": sum(1 for d in repo_docs if d["sha256"] in catalog_shas),
        "repo_docs_not_in_catalog": sum(1 for d in repo_docs if d["sha256"] not in catalog_shas),
    }
    return {
        "counts": counts,
        "documents": docs,
        "exact_groups": exact,
        "text_hash_groups": text_groups,
        "near_groups": near,
        "families": families,
        "failed_catalog_pdfs": failed,
    }


# ---------------------------------------------------------------- web


def clean_web_text(text: str) -> str:
    return " ".join(text.lower().split())


def build_web_report(
    cache: Path, entries: dict[str, dict[str, Any]], workers: int
) -> dict[str, Any]:
    pages: list[dict[str, Any]] = []
    for mp in sorted((cache / "web").glob("*.meta.json")):
        meta = json.loads(mp.read_text())
        eid = mp.name.removesuffix(".meta.json")
        txt = _read_text(cache / "web" / f"{eid}.txt") or ""
        flags = meta.get("flags") or []
        chip = len(CHIP_RE.findall(txt))
        reg = len(REG_RE.findall(txt))
        chars = meta.get("text_chars") or len(txt)
        pages.append(
            {
                "id": eid,
                "kind": (entries.get(eid) or {}).get("kind"),
                "ok": bool(meta.get("ok")),
                "error": meta.get("error"),
                "url": meta.get("url"),
                "final_url": meta.get("final_url"),
                "title": meta.get("title"),
                "text_chars": chars,
                "flags": flags,
                "captcha": "captcha_or_challenge" in flags,
                "empty": "little_text" in flags or chars < MIN_TEXT,
                "chip_mentions": chip,
                "reg_mentions": reg,
                "density_per_1k": round((chip + reg) * 1000 / chars, 2) if chars else 0.0,
                "_clean": clean_web_text(txt),
            }
        )  # fmt: skip
    # normalized URL groups (union of url and final_url keys)
    key_to_idx: dict[str, list[int]] = defaultdict(list)
    for i, p in enumerate(pages):
        keys = {urls.normalize(u) for u in (p["url"], p["final_url"]) if u}
        for k in keys:
            key_to_idx[k].append(i)
    url_edges = [(v[0], j) for v in key_to_idx.values() for j in v[1:]]
    url_groups = [
        {"ids": [pages[i]["id"] for i in comp],
         "urls": sorted({pages[i]["final_url"] or pages[i]["url"] or "" for i in comp})}
        for comp in components(len(pages), url_edges)
    ]  # fmt: skip
    usable = [p for p in pages if p["ok"] and not p["captcha"] and not p["empty"]]
    by_text: dict[str, list[str]] = defaultdict(list)
    for p in usable:
        by_text[hashlib.sha256(p["_clean"].encode(errors="replace")).hexdigest()].append(p["id"])
    text_groups = [{"ids": ids} for ids in by_text.values() if len(ids) > 1]
    pairs = near_pairs([p["_clean"] for p in usable], NEAR_DUP, workers)
    near = []
    for comp in components(len(usable), [(a, b) for a, b, _ in pairs]):
        cset = set(comp)
        near.append(
            {
                "ids": [usable[i]["id"] for i in comp],
                "min_score": min(s for a, b, s in pairs if a in cset and b in cset),
            }
        )
    for p in pages:
        p.pop("_clean")
    counts = {
        "pages": len(pages),
        "fetched_ok": sum(1 for p in pages if p["ok"]),
        "captcha_flagged": sum(1 for p in pages if p["captcha"]),
        "empty_or_little_text": sum(1 for p in pages if p["empty"]),
        "compared_for_text_dups": len(usable),
        "url_groups": len(url_groups),
        "text_hash_groups": len(text_groups),
        "near_groups": len(near),
    }
    return {
        "counts": counts,
        "pages": pages,
        "url_groups": url_groups,
        "text_hash_groups": text_groups,
        "near_groups": near,
    }
