"""Status table for the README."""

import re
from collections import Counter
from pathlib import Path
from typing import Any

from bkdoc.catalog import KINDS, STATUSES
from bkdoc.docscan import TAGS, count_tags, frontmatter, md_files

START = "<!-- status:start -->"
END = "<!-- status:end -->"


def render(entries: list[Any], docs: Path) -> str:
    c = Counter((e["kind"], e["status"]) for e in entries)
    sts = sorted(STATUSES)
    lines = ["**Sources**", "", "| kind | " + " | ".join(sts) + " | total |"]
    lines.append("|---|" + "---|" * (len(sts) + 1))
    for k in sorted(KINDS):
        row = [c[(k, s)] for s in sts]
        lines.append(f"| {k} | " + " | ".join(map(str, row)) + f" | {sum(row)} |")
    lines += ["", "**Registers**", "", "| chip | documented by vendor | pages |", "|---|---|---|"]
    for chip in ("bk4819", "bk4829"):
        pages = sorted((docs / chip / "registers").glob("REG_*.md"))
        doc = sum(
            1
            for p in pages
            if (frontmatter(p.read_text(encoding="utf-8")) or {}).get("documented_by_vendor")
            is True
        )
        lines.append(f"| {chip} | {doc} | {len(pages)} |")
    tags = dict.fromkeys(TAGS, 0)
    for f in md_files([docs]):
        for t, n in count_tags(f.read_text(encoding="utf-8")).items():
            tags[t] += n
    lines += ["", "**Confidence tags**", "", "| " + " | ".join(TAGS) + " |"]
    lines.append("|" + "---|" * len(TAGS))
    lines.append("| " + " | ".join(str(tags[t]) for t in TAGS) + " |")
    ref = docs.parent / "reference" / "include"
    rows = []
    for chip in ("bk4819", "bk4829"):
        h = ref / f"{chip}.h"
        if h.is_file():
            conf = Counter(re.findall(r"Confidence:\s*([A-Z]+)", h.read_text(encoding="utf-8")))
            rows.append(f"| {chip} | " + " | ".join(str(conf[t]) for t in TAGS) + " |")
    if rows:
        lines += ["", "**Driver API doc comments by confidence**", ""]
        lines += ["| chip | " + " | ".join(TAGS) + " |", "|---|" + "---|" * len(TAGS)] + rows
    return "\n".join(lines) + "\n"


def replace_block(text: str, table: str) -> str | None:
    a, b = text.find(START), text.find(END)
    if a < 0 or b < a:
        return None
    return text[: a + len(START)] + "\n" + table + text[b:]
