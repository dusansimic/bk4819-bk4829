"""Catalog loading, validation and round-trip saving."""

import re
from collections import Counter
from pathlib import Path
from typing import Any

from ruamel.yaml import YAML

from bkdoc.urls import normalize

KINDS = {"code", "pdf", "web", "forum", "video", "image"}
CHIPS = {"bk4819", "bk4829", "related"}
STATUSES = {"candidate", "canonical", "duplicate", "irrelevant", "read"}
ID_RE = re.compile(r"^S\d{4}$")
SHA1_RE = re.compile(r"^[0-9a-f]{40}$")
SHA256_RE = re.compile(r"^[0-9a-f]{64}$")
LANG_RE = re.compile(r"^[a-z]{2}$")
HTTP_RE = re.compile(r"^https?://\S+$")
KNOWN_KEYS = {
    "id", "title", "kind", "chips", "url", "commit", "files", "sha256", "license",
    "lang", "status", "duplicate_of", "parent", "wayback", "notes",
}  # fmt: skip


def _yaml() -> YAML:
    yaml = YAML(typ="rt")
    yaml.preserve_quotes = True
    yaml.width = 4096
    yaml.indent(mapping=2, sequence=2, offset=0)
    yaml.representer.add_representer(
        type(None), lambda r, _data: r.represent_scalar("tag:yaml.org,2002:null", "null")
    )
    return yaml


def load(path: Path) -> Any:
    with path.open(encoding="utf-8") as fh:
        return _yaml().load(fh)


def save(path: Path, data: Any) -> None:
    with path.open("w", encoding="utf-8") as fh:
        _yaml().dump(data, fh)


def validate(data: Any, strict: bool = False) -> list[str]:
    """Return a list of 'id: message' errors."""
    if not isinstance(data, list):
        return ["catalog: top level must be a list of mappings"]
    errors: list[str] = []
    ids = [e.get("id") for e in data if isinstance(e, dict)]
    id_set = {i for i in ids if isinstance(i, str)}
    for i, n in Counter(ids).items():
        if n > 1:
            errors.append(f"{i}: duplicate id")
    seen_urls: dict[str, str] = {}

    for idx, e in enumerate(data):
        if not isinstance(e, dict):
            errors.append(f"#{idx}: entry must be a mapping")
            continue
        eid = e.get("id")
        label = eid if isinstance(eid, str) else f"#{idx}"

        def err(msg: str, label: str = label) -> None:
            errors.append(f"{label}: {msg}")

        if not isinstance(eid, str) or not ID_RE.match(eid):
            err("id must match ^S\\d{4}$")
        for k in e:
            if k not in KNOWN_KEYS:
                err(f"unknown key '{k}'")
        title = e.get("title")
        if not isinstance(title, str) or not title.strip():
            err("title is required")
        kind = e.get("kind")
        if kind not in KINDS:
            err(f"kind must be one of {sorted(KINDS)}")
        status = e.get("status")
        if status not in STATUSES:
            err(f"status must be one of {sorted(STATUSES)}")
        chips = e.get("chips")
        if not isinstance(chips, list) or not chips:
            err("chips must be a non-empty list")
        elif any(c not in CHIPS for c in chips):
            err(f"chips items must be in {sorted(CHIPS)}")
        url = e.get("url")
        if not isinstance(url, str) or not HTTP_RE.match(url):
            err("url is required and must be http(s)")
        else:
            norm = normalize(url)
            if norm in seen_urls:
                err(f"url duplicates {seen_urls[norm]}")
            else:
                seen_urls[norm] = label
        commit = e.get("commit")
        if commit is not None and not (isinstance(commit, str) and SHA1_RE.match(commit)):
            err("commit must be a 40-hex sha")
        sha = e.get("sha256")
        if sha is not None and not (isinstance(sha, str) and SHA256_RE.match(sha)):
            err("sha256 must be 64-hex")
        files = e.get("files")
        if files is not None:
            if kind != "code":
                err("files is only allowed for kind=code")
            if not isinstance(files, list) or not all(isinstance(f, str) for f in files):
                err("files must be a list of strings")
        lang = e.get("lang")
        if lang is not None and not (isinstance(lang, str) and LANG_RE.match(lang)):
            err("lang must be an ISO 639-1 code")
        for key in ("license", "notes"):
            if e.get(key) is not None and not isinstance(e[key], str):
                err(f"{key} must be a string")
        dup = e.get("duplicate_of")
        if status == "duplicate":
            if not dup:
                err("duplicate_of is required when status=duplicate")
        elif dup is not None:
            err("duplicate_of only allowed when status=duplicate")
        if dup is not None:
            if dup not in id_set:
                err(f"duplicate_of references unknown id {dup}")
            elif dup == eid:
                err("duplicate_of references itself")
        parent = e.get("parent")
        if parent is not None:
            if parent not in id_set:
                err(f"parent references unknown id {parent}")
            elif parent == eid:
                err("parent references itself")
        wb = e.get("wayback")
        if wb is not None and not (isinstance(wb, str) and HTTP_RE.match(wb)):
            err("wayback must be null or an http(s) URL")
        if strict and status in {"canonical", "read"}:
            if kind == "code" and not commit:
                err("commit required in strict mode for kind=code")
            if kind == "pdf" and not sha:
                err("sha256 required in strict mode for kind=pdf")
    return errors


def summarize(data: list[Any]) -> str:
    by_status = Counter(e["status"] for e in data)
    by_kind = Counter(e["kind"] for e in data)
    fmt = lambda c: ", ".join(f"{k}={v}" for k, v in sorted(c.items()))  # noqa: E731
    return f"{len(data)} entries\nby status: {fmt(by_status)}\nby kind: {fmt(by_kind)}"
