"""Shared helpers for scanning markdown docs."""

import re
from collections.abc import Iterator
from pathlib import Path
from typing import Any

from ruamel.yaml import YAML

TAGS = ("DS", "MULTI", "SINGLE", "INFER", "CONFLICT", "NOVEL")
_FENCE_RE = re.compile(r"^\s*(`{3,}|~{3,})(.*)$")
_CELL_TAG_RE = re.compile(rf"^(?:{'|'.join(TAGS)})$")
_END_TAG_RE = re.compile(rf"\b({'|'.join(TAGS)})\b[\s.*_)]*$")
# trailing conflict links like "CONFLICT ([C010](../conflicts.md#c010))"
_CLINK_RE = re.compile(r"\s*\((?:\[C\d{3}\]\([^)]*\)[,;\s]*)+\)")


def md_files(paths: list[Path]) -> list[Path]:
    out: list[Path] = []
    for p in paths:
        if p.is_dir():
            out.extend(sorted(p.rglob("*.md")))
        elif p.suffix == ".md" and p.exists():
            out.append(p)
    return out


def prose_lines(text: str) -> Iterator[tuple[int, str]]:
    """Yield (1-based lineno, line) outside fenced code blocks, inline code removed."""
    fence: str | None = None
    for n, line in enumerate(text.splitlines(), 1):
        m = _FENCE_RE.match(line)
        if fence is None:
            if m:
                fence = m.group(1)[0] * len(m.group(1))
                continue
            yield n, re.sub(r"`[^`]*`", "", line)
        elif m and m.group(1).startswith(fence) and not m.group(2).strip():
            fence = None


def count_tags(text: str) -> dict[str, int]:
    counts = dict.fromkeys(TAGS, 0)
    for _n, line in prose_lines(text):
        s = line.strip()
        if s.startswith("|"):
            for cell in s.strip("|").split("|"):
                c = _CLINK_RE.sub("", cell).strip().strip("*_ ")
                if _CELL_TAG_RE.match(c):
                    counts[c] += 1
        else:
            m = _END_TAG_RE.search(_CLINK_RE.sub("", s))
            if m:
                counts[m.group(1)] += 1
    return counts


def frontmatter(text: str) -> dict[str, Any] | None:
    lines = text.splitlines()
    if not lines or lines[0].strip() != "---":
        return None
    for i in range(1, len(lines)):
        if lines[i].strip() == "---":
            try:
                data = YAML(typ="safe").load("\n".join(lines[1:i]))
            except Exception:
                return None
            return data if isinstance(data, dict) else None
    return None
