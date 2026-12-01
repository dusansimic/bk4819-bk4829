"""Check citations in docs/ against the catalog and the local cache."""

import csv
import re
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

from bkdoc.docscan import TAGS, count_tags, md_files, prose_lines

CITE_RE = re.compile(r"\[(S\d{4}(?: [^\]]+)?)\]")
PART_RE = re.compile(r"^(S\d{4})(?:\s+(.*))?$")
LINES_RE = re.compile(r"^(?P<path>\S+?)#L(?P<a>\d+)(?:-L?(?P<b>\d+))?$")
PAGE_RE = re.compile(r"^p\.(\d+)")


@dataclass
class Report:
    errors: list[str] = field(default_factory=list)
    warnings: list[str] = field(default_factory=list)
    infos: list[str] = field(default_factory=list)
    stats: dict[str, dict[str, int]] = field(default_factory=dict)
    citations: int = 0


def load_index(path: Path) -> dict[str, dict[str, str]] | None:
    if not path.exists():
        return None
    with path.open(encoding="utf-8", newline="") as fh:
        return {r["id"]: r for r in csv.DictReader(fh, delimiter="\t")}


def parse_citations(text: str) -> list[tuple[int, str, str]]:
    """Return (lineno, id, locator) for every citation in prose."""
    out = []
    for n, line in prose_lines(text):
        for m in CITE_RE.finditer(line):
            for part in m.group(1).split(","):
                pm = PART_RE.match(part.strip())
                if pm:
                    out.append((n, pm.group(1), (pm.group(2) or "").strip()))
    return out


def pdf_pages(local: Path) -> int | None:
    cands = [local] if local.suffix == ".txt" else []
    if local.is_dir():
        cands += sorted(local.glob("*.pdf.txt"))
    else:
        cands += [Path(f"{local}.txt"), local.with_suffix(".txt")]
    for c in cands:
        if c.is_file():
            return c.read_text(encoding="utf-8", errors="replace").count("\f") + 1
    return None


def _check_locator(
    where: str, eid: str, loc: str, row: dict[str, str], root: Path, rep: Report
) -> None:
    local = root / row["local_path"] if row.get("local_path") else None
    kind = row.get("kind")
    if local is None:
        return
    lm = LINES_RE.match(loc)
    if kind == "code" and lm and local.is_dir():
        if (local / "repo").is_dir():
            local = local / "repo"
        f = local / lm["path"]
        if not f.is_file():
            rep.errors.append(f"{where}: {eid} file not found: {lm['path']}")
            return
        n = len(f.read_text(encoding="utf-8", errors="replace").splitlines())
        hi = int(lm["b"] or lm["a"])
        if int(lm["a"]) < 1 or hi < int(lm["a"]) or hi > n:
            rep.errors.append(
                f"{where}: {eid} {lm['path']} lines {lm['a']}-{hi} out of range (1-{n})"
            )
    pm = PAGE_RE.match(loc)
    if kind == "pdf" and pm:
        pages = pdf_pages(local)
        if pages is not None and not 1 <= int(pm[1]) <= pages:
            rep.errors.append(f"{where}: {eid} p.{pm[1]} beyond page count {pages}")


def run(paths: list[Path], catalog_entries: list[Any], index_path: Path, root: Path) -> Report:
    rep = Report()
    cat = {e["id"]: e for e in catalog_entries}
    index = load_index(index_path)
    if index is None:
        rep.infos.append(f"{index_path} missing: skipping line and page range checks")
    for f in md_files(paths):
        text = f.read_text(encoding="utf-8")
        rep.stats[str(f)] = count_tags(text)
        for n, eid, loc in parse_citations(text):
            rep.citations += 1
            where = f"{f}:{n}"
            e = cat.get(eid)
            if e is None:
                rep.errors.append(f"{where}: unknown source {eid}")
                continue
            if e["status"] in {"irrelevant", "candidate"}:
                rep.errors.append(f"{where}: {eid} has status {e['status']}")
            elif e["status"] == "duplicate":
                rep.warnings.append(
                    f"{where}: {eid} is a duplicate, cite canonical {e.get('duplicate_of')}"
                )
            if index is not None and eid in index:
                _check_locator(where, eid, loc, index[eid], root, rep)
    return rep


def format_report(rep: Report) -> str:
    out = [f"ERROR {m}" for m in rep.errors]
    out += [f"WARN {m}" for m in rep.warnings]
    out += [f"INFO {m}" for m in rep.infos]
    out.append("")
    out.append("file | " + " ".join(TAGS))
    for f, c in sorted(rep.stats.items()):
        if any(c.values()):
            out.append(f"{f} | " + " ".join(str(c[t]) for t in TAGS))
    out.append(
        f"{len(rep.stats)} file(s), {rep.citations} citation(s), "
        f"{len(rep.errors)} error(s), {len(rep.warnings)} warning(s)"
    )
    return "\n".join(out)
