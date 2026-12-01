"""Apply a YAML patch (updates and new entries) to the catalog."""

from pathlib import Path
from typing import Any

from ruamel.yaml import YAML
from ruamel.yaml.comments import CommentedMap

from bkdoc import catalog
from bkdoc.urls import normalize

CANONICAL_ORDER = [
    "id", "title", "kind", "chips", "url", "commit", "files", "sha256", "license",
    "lang", "status", "duplicate_of", "parent", "wayback", "notes",
]  # fmt: skip


def _insert_canonical(entry: CommentedMap, key: str, value: Any) -> None:
    """Set key; if new, insert before the first existing key that sorts later canonically."""
    if key in entry:
        entry[key] = value
        return
    rank = CANONICAL_ORDER.index(key) if key in CANONICAL_ORDER else len(CANONICAL_ORDER)
    pos = len(entry)
    for i, existing in enumerate(entry):
        er = CANONICAL_ORDER.index(existing) if existing in CANONICAL_ORDER else 999
        if er > rank:
            pos = i
            break
    entry.insert(pos, key, value)


def _next_id(data: list[Any]) -> str:
    nums = [
        int(e["id"][1:]) for e in data if isinstance(e.get("id"), str) and e["id"][1:].isdigit()
    ]
    return f"S{(max(nums, default=0) + 1):04d}"


def _build_new(spec: dict[str, Any], new_id: str) -> CommentedMap:
    entry = CommentedMap()
    entry["id"] = new_id
    spec = dict(spec)
    spec.setdefault("status", "candidate")
    spec.setdefault("wayback", None)
    for key in CANONICAL_ORDER[1:]:
        if key in spec:
            entry[key] = spec.pop(key)
    for key, value in spec.items():  # unknown keys: kept so validation reports them
        entry[key] = value
    return entry


REF_KEYS = {"parent_url": "parent", "duplicate_of_url": "duplicate_of"}


def _split_refs(values: dict[str, Any]) -> tuple[dict[str, Any], dict[str, Any]]:
    """Split a mapping into (plain values, {target key: url} deferred references)."""
    plain = {k: v for k, v in values.items() if k not in REF_KEYS}
    refs = {REF_KEYS[k]: v for k, v in values.items() if k in REF_KEYS}
    return plain, refs


def _apply_set_unset(
    entry: CommentedMap, item: dict[str, Any], n: int, log: list[str], warnings: list[str]
) -> dict[str, Any]:
    """Apply set/unset of a patch item; returns deferred URL references."""
    values, refs = _split_refs(item.get("set") or {})
    for key, value in values.items():
        _insert_canonical(entry, key, value)
        log.append(f"set {entry['id']}.{key}")
    for key in item.get("unset") or []:
        if key in entry:
            del entry[key]
            log.append(f"unset {entry['id']}.{key}")
        else:
            warnings.append(f"item {n}: {entry['id']} has no '{key}' to unset")
    return refs


def _url_index(data: list[Any]) -> dict[str, str]:
    return {normalize(e["url"]): e["id"] for e in data if isinstance(e.get("url"), str)}


def apply_patch(data: list[Any], patch: Any) -> tuple[list[str], dict[str, str], list[str]]:
    """Mutate data in place. Returns (log lines, url->id for new items, warnings).

    Raises ValueError (one problem per line) if a patch is malformed or a URL reference
    cannot be resolved; data may then be partially mutated and must not be saved.
    """
    log: list[str] = []
    warnings: list[str] = []
    mapping: dict[str, str] = {}
    if not isinstance(patch, list):
        raise ValueError("patch must be a YAML list")
    by_id = {e["id"]: e for e in data}
    by_url = _url_index(data)
    # (item number, entry, {key: url}) references resolved once all new items exist
    deferred_refs: list[tuple[int, CommentedMap, dict[str, Any]]] = []
    # (item number, item) targeting an entry by url, handled after new items exist
    deferred_items: list[tuple[int, dict[str, Any]]] = []
    for n, item in enumerate(patch, 1):
        if not isinstance(item, dict):
            warnings.append(f"item {n}: not a mapping, skipped")
        elif "new" in item:
            spec = item["new"]
            url = spec.get("url")
            if not isinstance(url, str):
                warnings.append(f"item {n}: new entry without url, skipped")
                continue
            norm = normalize(url)
            plain, refs = _split_refs(spec)
            if norm in by_url:
                warnings.append(f"item {n}: {url} already exists as {by_url[norm]}, skipped")
                mapping[url] = by_url[norm]
                continue
            entry = _build_new(plain, _next_id(data))
            data.append(entry)
            by_id[entry["id"]] = entry
            by_url[norm] = entry["id"]
            mapping[url] = entry["id"]
            log.append(f"new {entry['id']}: {url}")
            if refs:
                deferred_refs.append((n, entry, refs))
        elif "id" in item:
            entry = by_id.get(item["id"])
            if entry is None:
                warnings.append(f"item {n}: unknown id {item['id']}, skipped")
                continue
            refs = _apply_set_unset(entry, item, n, log, warnings)
            if refs:
                deferred_refs.append((n, entry, refs))
            if "url" in (item.get("set") or {}):
                by_url = _url_index(data)
        elif isinstance(item.get("url"), str):
            deferred_items.append((n, item))
        else:
            warnings.append(f"item {n}: needs 'id', 'url' or 'new', skipped")

    by_url = _url_index(data)
    errors: list[str] = []
    for n, item in deferred_items:
        sid = by_url.get(normalize(item["url"]))
        if sid is None:
            errors.append(f"item {n}: cannot resolve target url {item['url']}")
            continue
        entry = by_id[sid]
        refs = _apply_set_unset(entry, item, n, log, warnings)
        if refs:
            deferred_refs.append((n, entry, refs))
    for n, entry, refs in deferred_refs:
        for key, url in refs.items():
            sid = by_url.get(normalize(url)) if isinstance(url, str) else None
            if sid is None:
                errors.append(f"item {n}: cannot resolve {key}_url {url} for {entry['id']}")
                continue
            _insert_canonical(entry, key, sid)
            log.append(f"set {entry['id']}.{key} = {sid} (from {url})")
    if errors:
        raise ValueError("\n".join(errors))
    return log, mapping, warnings


def run(catalog_path: Path, patch_path: Path, dry_run: bool = False) -> tuple[int, list[str]]:
    """Apply patch file. Returns (exit code, output lines)."""
    out: list[str] = []
    data = catalog.load(catalog_path)
    patch = YAML(typ="safe").load(patch_path.read_text(encoding="utf-8"))
    try:
        log, mapping, warnings = apply_patch(data, patch)
    except ValueError as exc:
        return 1, [f"error: {line}" for line in str(exc).splitlines()] + ["catalog NOT written"]
    out += [f"warning: {w}" for w in warnings]
    out += log
    errors = catalog.validate(data)
    if errors:
        out += [f"invalid: {e}" for e in errors]
        out.append(f"{len(errors)} error(s); catalog NOT written")
        return 1, out
    for url, sid in mapping.items():
        out.append(f"{url} -> {sid}")
    out.append(f"{len(log)} change(s), {len(mapping)} new/matched url(s)")
    if dry_run:
        out.append("dry run: catalog not written")
    else:
        catalog.save(catalog_path, data)
    return 0, out
