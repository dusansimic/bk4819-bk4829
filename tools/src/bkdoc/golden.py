"""Collect `yaml golden` blocks from sequence docs into reference/tests/golden/<chip>.json."""

import json
import re
from pathlib import Path
from typing import Any

from ruamel.yaml import YAML

from bkdoc.docscan import TAGS

CHIPS = ("bk4819", "bk4829")
OPEN_RE = re.compile(r"^(`{3,}|~{3,})\s*yaml\s+golden\s*$")


def extract(text: str) -> list[tuple[int, str]]:
    """Return (line of first content line, block body)."""
    blocks = []
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        m = OPEN_RE.match(lines[i].strip())
        if not m:
            i += 1
            continue
        fence = m.group(1)
        j = i + 1
        while j < len(lines) and not (
            lines[j].strip().startswith(fence)
            and lines[j].strip() == fence[0] * len(lines[j].strip())
        ):
            j += 1
        blocks.append((i + 1, "\n".join(lines[i + 1 : j])))
        i = j + 1
    return blocks


def _pair(v: Any, mx: int = 0xFFFF) -> bool:
    return (
        isinstance(v, list)
        and len(v) == 2
        and all(isinstance(x, int) and not isinstance(x, bool) for x in v)
        and 0 <= v[0] <= 0x7F
        and 0 <= v[1] <= mx
    )


def validate_vector(v: Any) -> tuple[list[str], dict[str, Any]]:
    errs: list[str] = []
    if not isinstance(v, dict):
        return ["vector must be a mapping"], {}
    known = {
        "name",
        "op",
        "args",
        "writes",
        "reads",
        "result",
        "order_matters",
        "confidence",
        "sources",
        "notes",
        "delays_ms",
    }
    for k in v:
        if k not in known:
            errs.append(f"unknown key '{k}'")
    for k in ("name", "op"):
        if not isinstance(v.get(k), str) or not v[k].strip():
            errs.append(f"{k} must be a non-empty string")
    if not isinstance(v.get("args"), dict):
        errs.append("args must be a mapping")
    w = v.get("writes")
    if not isinstance(w, list) or not all(_pair(p) for p in w):
        errs.append("writes must be a list of [reg 0..0x7F, value 0..0xFFFF]")
    r = v.get("reads", [])
    if not isinstance(r, list) or not all(_pair(p) for p in r):
        errs.append("reads must be a list of [reg 0..0x7F, value 0..0xFFFF]")
    d = v.get("delays_ms", [])
    if not isinstance(d, list) or not all(
        isinstance(p, list)
        and len(p) == 2
        and all(isinstance(x, int) and not isinstance(x, bool) and x >= 0 for x in p)
        for p in d
    ):
        errs.append("delays_ms must be a list of [writes_done, ms]")
    n = v.get("notes", "")
    if not isinstance(n, str):
        errs.append("notes must be a string")
    om = v.get("order_matters", True)
    if not isinstance(om, bool):
        errs.append("order_matters must be a bool")
    if v.get("confidence") not in TAGS:
        errs.append(f"confidence must be one of {list(TAGS)}")
    s = v.get("sources")
    if not isinstance(s, list) or not all(isinstance(x, str) for x in s):
        errs.append("sources must be a list of strings")
    if errs:
        return errs, {}
    out = {
        "name": v["name"],
        "op": v["op"],
        "args": json.loads(json.dumps(dict(v["args"]), default=str)),
        "writes": [list(p) for p in w],
        "reads": [list(p) for p in r],
        "result": json.loads(json.dumps(v.get("result"), default=str)),
        "order_matters": om,
        "confidence": v["confidence"],
        "sources": list(s),
        "delays_ms": [list(p) for p in d],
        "notes": n,
    }
    return errs, out


def collect(docs: Path, chip: str) -> tuple[list[dict[str, Any]], list[str]]:
    vectors: list[dict[str, Any]] = []
    errors: list[str] = []
    seen: dict[str, str] = {}
    for f in sorted((docs / chip / "sequences").glob("*.md")):
        for line, body in extract(f.read_text(encoding="utf-8")):
            try:
                data = YAML(typ="safe").load(body)
            except Exception as ex:
                errors.append(f"{f}:{line}: invalid YAML: {str(ex).splitlines()[0]}")
                continue
            if not isinstance(data, list):
                errors.append(f"{f}:{line}: block must be a list of vectors")
                continue
            for idx, v in enumerate(data):
                errs, clean = validate_vector(v)
                label = f"{f}:{line}"
                for e in errs:
                    errors.append(f"{label}: vector #{idx}: {e}")
                if errs:
                    continue
                if clean["name"] in seen:
                    errors.append(
                        f"{label}: duplicate name {clean['name']} (also {seen[clean['name']]})"
                    )
                    continue
                seen[clean["name"]] = label
                clean["file"] = str(f)
                clean["line"] = line
                vectors.append(clean)
    vectors.sort(key=lambda x: x["name"])
    return vectors, errors


def run(docs: Path, outdir: Path) -> tuple[int, list[str]]:
    all_errors: list[str] = []
    results = {}
    for chip in CHIPS:
        vectors, errors = collect(docs, chip)
        all_errors += errors
        results[chip] = vectors
    if all_errors:
        return 1, all_errors
    outdir.mkdir(parents=True, exist_ok=True)
    msgs = []
    for chip, vectors in results.items():
        (outdir / f"{chip}.json").write_text(
            json.dumps({"chip": chip, "vectors": vectors}, indent=2) + "\n", encoding="utf-8"
        )
        msgs.append(f"{chip}: {len(vectors)} vector(s)")
    from bkdoc import golden_c

    msgs += golden_c.write(outdir, results)
    return 0, msgs
