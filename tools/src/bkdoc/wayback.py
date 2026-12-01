"""Wayback helpers: todo list and import of archived URLs."""

import csv
import io
from pathlib import Path
from typing import Any

from bkdoc import catalog
from bkdoc.urls import github_repo, normalize


def todo_urls(data: list[Any]) -> list[str]:
    out: dict[str, None] = {}
    for e in data:
        if e.get("status") == "irrelevant":
            continue
        url = e["url"]
        out.setdefault(url)
        if e.get("kind") == "code" and e.get("commit"):
            repo = github_repo(url)
            if repo:
                out.setdefault(f"https://github.com/{repo[0]}/{repo[1]}/tree/{e['commit']}")
    # dedupe on normalized form while preserving first spelling
    seen: set[str] = set()
    result = []
    for u in out:
        n = normalize(u)
        if n not in seen:
            seen.add(n)
            result.append(u)
    return result


def parse_pairs(text: str) -> list[tuple[str, str]]:
    pairs = []
    for raw in text.splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if " -> " in line:
            a, b = line.split(" -> ", 1)
        elif "\t" in line:
            a, b = line.split("\t", 1)
        elif "," in line and not line.split(",")[0].strip().count(" "):
            row = next(csv.reader(io.StringIO(line)))
            if len(row) != 2:
                raise ValueError(f"cannot parse line: {raw!r}")
            a, b = row
        else:
            fields = line.split()
            if len(fields) != 2:
                raise ValueError(f"cannot parse line: {raw!r}")
            a, b = fields
        a, b = a.strip().strip('"'), b.strip().strip('"')
        if not a.startswith(("http://", "https://")):
            continue  # header row or junk
        pairs.append((a, b))
    return pairs


def import_pairs(data: list[Any], pairs: list[tuple[str, str]]) -> tuple[int, list[str]]:
    """Apply pairs to data in place. Returns (updated_count, unmatched_original_urls)."""
    index: dict[str, list[Any]] = {}
    for e in data:
        index.setdefault(normalize(e["url"]), []).append(e)
        commit, repo = e.get("commit"), github_repo(e["url"])
        if e.get("kind") == "code" and commit and repo:
            tree = f"https://github.com/{repo[0]}/{repo[1]}/tree/{commit}"
            index.setdefault(normalize(tree), []).append(e)
    updated, unmatched = 0, []
    for orig, archived in pairs:
        entries = index.get(normalize(orig))
        if not entries:
            unmatched.append(orig)
            continue
        for e in entries:
            if e.get("wayback") != archived:
                e["wayback"] = archived
                updated += 1
    return updated, unmatched


def import_file(catalog_path: Path, pairs_path: Path) -> tuple[int, list[str]]:
    data = catalog.load(catalog_path)
    pairs = parse_pairs(pairs_path.read_text(encoding="utf-8"))
    updated, unmatched = import_pairs(data, pairs)
    if updated:
        catalog.save(catalog_path, data)
    return updated, unmatched
