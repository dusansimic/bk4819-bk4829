"""`bkdoc dedup`: machine-readable evidence reports for source deduplication.

Writes `.cache/dedup/{code,pdf,web,lineage}.json`, `lineage.txt` and `summary.md`. The reports
do not decide anything; they provide evidence for human/agent reviewers.

unique_score (per code repo) = number of chip functions added or changed + novel registers +
new chip-relevant files, all measured against the repo's *reference*: its GitHub/catalog parent
when that parent is cloned in the cache, else the most similar lineage root. Lineage roots have
no reference (score against nothing) and are flagged `root: true`.
"""

import json
import multiprocessing
import sys
import time
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
from typing import Any

from bkdoc import catalog, dedup_code, dedup_docs, fetch, urls

TOP_N = 50
NEIGHBORS = 3
MIN_PREFILTER = 0.02


def _repo_records(cache: Path, entries: dict[str, dict[str, Any]]) -> dict[str, dict[str, Any]]:
    """Base records for every cloned repo / fetched file directory."""
    recs: dict[str, dict[str, Any]] = {}

    def add(kind: str, rid: str, root: Path, meta: dict[str, Any]) -> None:
        api = meta.get("api") or {}
        url = meta.get("url", "")
        gh = urls.github_repo(url)
        full = api.get("full_name") or (f"{gh[0]}/{gh[1]}" if gh else "")
        recs[rid] = {
            "id": rid,
            "kind": kind,
            "root": str(root),
            "url": url,
            "title": (entries.get(rid) or {}).get("title"),
            "full_name": full,
            "api_parent": api.get("parent"),
            "catalog_parent": (entries.get(rid) or {}).get("parent"),
            "commit": meta.get("commit"),
        }

    for kind, sub in (("repo", "code"), ("fork", "forks")):
        for mp in sorted((cache / sub).glob("*/meta.json")):
            meta = json.loads(mp.read_text())
            repo = mp.parent / "repo"
            if meta.get("ok") and repo.is_dir():
                add(kind, mp.parent.name, repo, meta)
    for mp in sorted((cache / "files").glob("*/meta.json")):
        meta = json.loads(mp.read_text())
        if meta.get("ok"):
            add("file", mp.parent.name, mp.parent, meta)
    return recs


def resolve_parents(recs: dict[str, dict[str, Any]]) -> None:
    """Fill `parent` (cloned parent id or None) and `parent_external` for every record."""
    by_name = {
        r["full_name"].lower(): rid
        for rid, r in recs.items()
        if r["full_name"] and r["kind"] != "file"
    }
    for rid, r in recs.items():
        api_id = by_name.get(str(r["api_parent"]).lower()) if r["api_parent"] else None
        cat = r["catalog_parent"] if r["catalog_parent"] in by_name.values() else None
        parent = api_id if api_id and api_id != rid else cat if cat != rid else None
        r["parent"] = parent
        r["parent_source"] = "api" if parent and parent == api_id else "catalog" if parent else None
        r["parent_external"] = None if parent else r["api_parent"]


def _analyze_all(recs: dict[str, dict[str, Any]], workers: int) -> None:
    ids = sorted(recs)
    roots = [recs[i]["root"] for i in ids]
    ctx = multiprocessing.get_context("fork")
    with ProcessPoolExecutor(max_workers=workers, mp_context=ctx) as ex:
        for rid, res in zip(ids, ex.map(dedup_code.analyze_tree, roots, chunksize=1), strict=True):
            if recs[rid]["kind"] == "file":
                res["binary_docs"] = []
            recs[rid].update(res)


def build_code(recs: dict[str, dict[str, Any]], workers: int) -> dict[str, Any]:
    """Cluster, compare and score. Returns the code.json content."""
    texts = {rid: recs[rid].pop("_text") for rid in recs}
    clusters: dict[str, list[str]] = defaultdict(list)
    for rid in sorted(recs):
        fp = recs[rid]["driver_fingerprint"]
        if fp:
            clusters[fp].append(rid)
    rep = {fp: ids[0] for fp, ids in clusters.items()}
    line_sets = {fp: dedup_code.line_set(texts[rep[fp]]) for fp in clusters}
    ctexts = {fp: texts[rep[fp]] for fp in clusters}
    root_ids = sorted(
        rid
        for rid, r in recs.items()
        if r["kind"] != "file" and dedup_code.is_root_name(r["full_name"])
    )
    fps = sorted(clusters)

    # candidate neighbor clusters by Jaccard on normalized lines
    neigh: dict[str, list[tuple[str, float]]] = {}
    jac: dict[tuple[str, str], float] = {}
    for a in fps:
        scored = []
        for b in fps:
            if a == b:
                continue
            key = dedup_code.pair_key(a, b)
            if key not in jac:
                jac[key] = dedup_code.jaccard(line_sets[a], line_sets[b])
            scored.append((b, jac[key]))
        scored.sort(key=lambda t: -t[1])
        neigh[a] = [t for t in scored[:NEIGHBORS] if t[1] > 0]

    wanted: set[tuple[str, str]] = set()

    def want(a: str | None, b: str | None) -> None:
        if a and b and a != b and jac.get(dedup_code.pair_key(a, b), 0) >= MIN_PREFILTER:
            wanted.add(dedup_code.pair_key(a, b))

    root_fps = {rid: recs[rid]["driver_fingerprint"] for rid in root_ids}
    for fp in fps:
        for b, _j in neigh[fp]:
            want(fp, b)
        for rid in clusters[fp]:
            want(
                fp, recs[recs[rid]["parent"]]["driver_fingerprint"] if recs[rid]["parent"] else None
            )
            for rfp in root_fps.values():
                want(fp, rfp)
    ratios = dedup_code.compute_pair_ratios(sorted(wanted), ctexts, workers)

    def sim(a: str | None, b: str | None) -> float:
        if not a or not b:
            return 0.0
        if a == b:
            return 1.0
        return round(ratios.get(dedup_code.pair_key(a, b), 0.0), 4)

    out_repos: dict[str, Any] = {}
    for rid in sorted(recs):
        r = recs[rid]
        fp = r["driver_fingerprint"]
        parent = recs[r["parent"]] if r["parent"] else None
        entry: dict[str, Any] = {
            k: r[k]
            for k in (
                "kind", "url", "title", "full_name", "commit", "chip", "mentions", "parent",
                "parent_source", "parent_external", "driver_fingerprint", "driver_files",
                "functions", "registers", "files", "binary_docs", "skipped_large",
            )
        }  # fmt: skip
        entry["root"] = rid in root_ids
        entry["identical_to"] = [i for i in clusters[fp] if i != rid] if fp else []
        entry["neighbors"] = (
            [
                {"id": rep[b], "full_name": recs[rep[b]]["full_name"], "jaccard": round(j, 4),
                 "similarity": sim(fp, b)}
                for b, j in neigh[fp]
            ]
            if fp
            else []
        )  # fmt: skip
        entry["similarity_to_parent"] = (
            sim(fp, parent["driver_fingerprint"]) if parent and fp else None
        )
        entry["similarity_to_roots"] = (
            {rr: sim(fp, root_fps[rr]) for rr in root_ids if rr != rid and root_fps[rr]}
            if fp
            else {}
        )
        near_root = None
        if entry["similarity_to_roots"]:
            best = max(entry["similarity_to_roots"].items(), key=lambda kv: (kv[1], kv[0]))
            if best[1] > 0:
                near_root = best[0]
        entry["nearest_root"] = (
            {"id": near_root, "full_name": recs[near_root]["full_name"],
             "similarity": entry["similarity_to_roots"][near_root]}
            if near_root
            else None
        )  # fmt: skip
        entry["vs_parent"] = dedup_code.diff_repos(r, parent).as_dict() if parent else None
        entry["vs_nearest_root"] = (
            dedup_code.diff_repos(r, recs[near_root]).as_dict() if near_root else None
        )
        if rid in root_ids:
            ref_id, ref_diff = None, dedup_code.diff_repos(r, None)
        elif parent:
            ref_id, ref_diff = r["parent"], dedup_code.diff_repos(r, parent)
        elif near_root:
            ref_id, ref_diff = near_root, dedup_code.diff_repos(r, recs[near_root])
        elif entry["neighbors"]:
            ref_id = entry["neighbors"][0]["id"]
            ref_diff = dedup_code.diff_repos(r, recs[ref_id])
        else:
            ref_id, ref_diff = None, dedup_code.diff_repos(r, None)
        entry["score_reference"] = ref_id
        entry["unique_score"] = ref_diff.score
        entry["score_breakdown"] = {
            "functions_added_or_changed": len(ref_diff.functions_added)
            + len(ref_diff.functions_changed),
            "novel_registers": len(ref_diff.novel_registers),
            "new_files": len(ref_diff.files_new),
        }
        out_repos[rid] = entry
    cluster_list = [
        {
            "fingerprint": fp,
            "size": len(ids),
            "members": ids,
            "driver_files": recs[ids[0]]["driver_files"],
        }
        for fp, ids in sorted(clusters.items(), key=lambda kv: (-len(kv[1]), kv[0]))
    ]
    ranking = sorted(
        (
            {"id": rid, "full_name": e["full_name"], "unique_score": e["unique_score"],
             "reference": e["score_reference"], "root": e["root"]}
            for rid, e in out_repos.items()
        ),
        key=lambda x: (-x["unique_score"], x["id"]),
    )  # fmt: skip
    counts = {
        "trees_analyzed": len(recs),
        "with_driver_files": sum(1 for r in recs.values() if r["driver_fingerprint"]),
        "with_chip_files": sum(1 for r in recs.values() if r["files"]),
        "identical_driver_clusters": sum(1 for ids in clusters.values() if len(ids) > 1),
        "repos_in_identical_clusters": sum(len(ids) for ids in clusters.values() if len(ids) > 1),
        "unique_driver_fingerprints": len(clusters),
        "unique_score_gt0": sum(
            1 for e in out_repos.values() if e["unique_score"] > 0 and e["kind"] != "file"
        ),
        "repos_and_forks": sum(1 for r in recs.values() if r["kind"] != "file"),
        "repos_and_forks_with_chip_files": sum(
            1 for r in recs.values() if r["kind"] != "file" and r["files"]
        ),
        "unscored_baseline_missing": sum(
            1
            for e in out_repos.values()
            if e["score_reference"] is None and not e["root"] and e["unique_score"] > 0
        ),
        "roots": root_ids,
    }
    code = {"counts": counts, "clusters": cluster_list, "ranking": ranking, "repos": out_repos}
    return code


# ---------------------------------------------------------------- lineage


def build_lineage(recs: dict[str, dict[str, Any]], code: dict[str, Any]) -> tuple[dict, str]:
    children: dict[str | None, list[str]] = defaultdict(list)
    ext_groups: dict[str, list[str]] = defaultdict(list)
    nodes: dict[str, Any] = {}
    for rid, r in sorted(recs.items()):
        if r["kind"] == "file":
            continue
        e = code["repos"][rid]
        nodes[rid] = {
            "full_name": r["full_name"],
            "url": r["url"],
            "kind": r["kind"],
            "parent": r["parent"],
            "parent_source": r["parent_source"],
            "parent_external": r["parent_external"],
            "unique_score": e["unique_score"],
            "chip": e["chip"],
            "children": [],
        }
        if r["parent"]:
            children[r["parent"]].append(rid)
        elif r["parent_external"]:
            ext_groups[str(r["parent_external"])].append(rid)
        else:
            children[None].append(rid)
    for pid, kids in children.items():
        if pid is not None:
            nodes[pid]["children"] = sorted(kids)

    lines: list[str] = []
    seen: set[str] = set()

    def label(rid: str) -> str:
        n = nodes[rid]
        return f"[{rid}] {n['full_name'] or n['url']} (score {n['unique_score']}, {n['chip']})"

    def walk(rid: str, depth: int) -> None:
        seen.add(rid)
        lines.append("  " * depth + label(rid))
        for c in sorted(children.get(rid, []), key=lambda c: nodes[c]["full_name"].lower()):
            if c not in seen:
                walk(c, depth + 1)

    for rid in sorted(children.get(None, []), key=lambda c: nodes[c]["full_name"].lower()):
        walk(rid, 0)
    for ext, members in sorted(ext_groups.items(), key=lambda kv: kv[0].lower()):
        lines.append(f"(not cloned) {ext}")
        for rid in sorted(members, key=lambda c: nodes[c]["full_name"].lower()):
            walk(rid, 1)
    for rid in sorted(set(nodes) - seen):  # parent cycles, if any
        walk(rid, 0)
    lineage = {
        "nodes": nodes,
        "roots": sorted(children.get(None, [])),
        "external_parents": {k: sorted(v) for k, v in sorted(ext_groups.items())},
    }
    return lineage, "\n".join(lines) + "\n"


# ---------------------------------------------------------------- summary


def build_summary(code: dict, pdf: dict, web: dict, runtime: float) -> str:
    c = code["counts"]
    out = [
        "# Dedup summary",
        "",
        f"Generated in {runtime:.0f}s. Evidence only; nothing is decided.",
        "",
    ]
    out += ["## Code", ""]
    for k in (
        "trees_analyzed",
        "repos_and_forks",
        "repos_and_forks_with_chip_files",
        "with_chip_files",
        "with_driver_files",
        "unique_driver_fingerprints",
        "identical_driver_clusters",
        "repos_in_identical_clusters",
        "unique_score_gt0",
        "unscored_baseline_missing",
    ):  # fmt: skip
        out.append(f"- {k}: {c[k]}")
    out += ["", "### Identical-driver clusters (size >= 2)", ""]
    for cl in [x for x in code["clusters"] if x["size"] > 1][:80]:
        names = [code["repos"][m]["full_name"] or m for m in cl["members"]]
        out.append(f"- {cl['size']}x `{cl['fingerprint'][:10]}`: " + ", ".join(names[:12])
                   + (" ..." if len(names) > 12 else ""))  # fmt: skip
    out += ["", f"### Top {TOP_N} repos by unique_score (roots excluded)", ""]
    out += [
        "| # | id | repo | score | reference | sim parent | nearest root |",
        "|--|--|--|--|--|--|--|",
    ]
    rank = [x for x in code["ranking"] if not x["root"]][:TOP_N]
    for i, x in enumerate(rank, 1):
        e = code["repos"][x["id"]]
        nr = e["nearest_root"]
        out.append(
            f"| {i} | {x['id']} | {x['full_name']} | {x['unique_score']} | "
            f"{x['reference'] or '(none)'} | "
            f"{e['similarity_to_parent'] if e['similarity_to_parent'] is not None else '-'} | "
            f"{nr['full_name'] + ' ' + str(nr['similarity']) if nr else '-'} |"
        )
    roots = [x for x in code["ranking"] if x["root"]]
    out += ["", "Lineage roots: " + ", ".join(f"{x['id']} {x['full_name']}" for x in roots), ""]
    out += ["## PDFs / binary docs", ""]
    for k, v in pdf["counts"].items():
        out.append(f"- {k}: {v}")
    out += ["", "### Exact (sha256) groups", ""]
    for g in pdf["exact_groups"]:
        out.append(f"- `{g['sha256'][:10]}` x{len(g['refs'])}: {g['label']}")
    out += ["", "### Text-hash groups (different bytes, same text)", ""]
    for g in pdf["text_hash_groups"]:
        out.append(f"- x{len(g['sha256s'])} shas: {g['label']}")
    out += ["", f"### Near-duplicate groups (token_set_ratio >= {dedup_docs.NEAR_DUP})", ""]
    for g in pdf["near_groups"]:
        out.append(f"- min {g['min_score']}: {g['label']}")
    out += ["", "### Version families (looser, related documents)", ""]
    for g in pdf["families"]:
        out.append(f"- {g['label']}")
    out += ["", "## Web / forum", ""]
    for k, v in web["counts"].items():
        out.append(f"- {k}: {v}")
    out += ["", "### Duplicate groups", ""]
    for key in ("url_groups", "text_hash_groups", "near_groups"):
        for g in web[key]:
            out.append(f"- {key[:-7]}: {', '.join(g['ids'])}")
    out.append("")
    return "\n".join(out)


def run(catalog_path: Path, cache: Path = fetch.CACHE, jobs: int | None = None) -> dict[str, Any]:
    t0 = time.time()
    workers = min(jobs or fetch.max_jobs(), fetch.max_jobs())
    entries = {e["id"]: dict(e) for e in catalog.load(catalog_path)}
    out = cache / "dedup"

    def log(msg: str) -> None:
        print(f"[dedup {time.time() - t0:6.1f}s] {msg}", file=sys.stderr, flush=True)

    recs = _repo_records(cache, entries)
    resolve_parents(recs)
    log(f"analyzing {len(recs)} trees")
    _analyze_all(recs, workers)
    log("clustering + similarity")
    code = build_code(recs, workers)
    lineage, tree = build_lineage(recs, code)
    log("documents")
    pdf = dedup_docs.build_pdf_report(cache, entries, code, workers)
    log("web pages")
    web = dedup_docs.build_web_report(cache, entries, workers)
    runtime = time.time() - t0
    for name, obj in (("code", code), ("pdf", pdf), ("web", web), ("lineage", lineage)):
        dedup_code.write_json(out / f"{name}.json", obj)
    (out / "lineage.txt").write_text(tree)
    (out / "summary.md").write_text(build_summary(code, pdf, web, runtime))
    return {"code": code["counts"], "pdf": pdf["counts"], "web": web["counts"], "runtime": runtime}
