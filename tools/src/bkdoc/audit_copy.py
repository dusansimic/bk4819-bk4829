"""Copy audit: make sure no third-party file is committed byte-for-byte.

Everything under `.cache/` is untrusted and is only hashed, never executed. Committed files are
indexed by size, so only cache files with a matching size are actually read.
"""

import hashlib
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

CACHE_DIRS = ("files", "files2", "pdf", "web")
BINARY_EXT = {".pdf", ".docx", ".xlsx", ".png", ".jpg", ".zip"}
SKIP_DIRS = {".git"}


@dataclass
class Report:
    committed: int = 0
    cache_files_seen: int = 0
    cache_files_hashed: int = 0
    matches: list[tuple[str, str]] = field(default_factory=list)  # (committed, cache path)
    binaries: list[tuple[str, int]] = field(default_factory=list)


def _jobs() -> int:
    return max(1, (os.cpu_count() or 4) - 2)


def tracked_files(root: Path) -> list[str]:
    out = subprocess.run(
        ["git", "-c", "core.hooksPath=/dev/null", "-C", str(root), "ls-files", "-z"],
        check=True,
        capture_output=True,
    ).stdout
    return [p.decode("utf-8", "surrogateescape") for p in out.split(b"\0") if p]


def _walk(base: Path):
    for dp, dns, fns in os.walk(base, followlinks=False):
        dns[:] = [d for d in dns if d not in SKIP_DIRS and not (Path(dp) / d).is_symlink()]
        for fn in fns:
            p = Path(dp) / fn
            if not p.is_symlink():
                yield p


def _sha256(p: Path) -> str | None:
    try:
        h = hashlib.sha256()
        with p.open("rb") as fh:
            while chunk := fh.read(1 << 20):
                h.update(chunk)
        return h.hexdigest()
    except OSError:
        return None


def _blob_sha1(p: Path, size: int) -> str | None:
    try:
        h = hashlib.sha1(f"blob {size}\0".encode())
        with p.open("rb") as fh:
            while chunk := fh.read(1 << 20):
                h.update(chunk)
        return h.hexdigest()
    except OSError:
        return None


def code_dirs(index: Path) -> list[Path]:
    """Checkout directories of code entries listed in the cache index."""
    dirs: list[Path] = []
    if not index.exists():
        return dirs
    for i, line in enumerate(index.read_text(encoding="utf-8").splitlines()):
        cols = line.split("\t")
        if i == 0 or len(cols) < 5 or cols[1] != "code":
            continue
        base = Path(cols[4])
        dirs.append(base / "repo" if (base / "repo").is_dir() else base)
    return dirs


# Files this small (e.g. ".python-version", one-line configs) carry no copyrightable content.
TRIVIAL_BYTES = 32


def run(root: Path, cache: Path, index: Path, trivial: int = TRIVIAL_BYTES) -> Report:
    rep = Report()
    files = tracked_files(root)
    rep.committed = len(files)
    by_size: dict[int, list[str]] = {}
    sha256s: dict[str, str] = {}
    blobs: dict[str, str] = {}
    for rel in files:
        p = root / rel
        if p.is_symlink() or not p.is_file():
            continue
        size = p.stat().st_size
        if size == 0:
            continue
        if size < trivial and p.suffix.lower() not in BINARY_EXT:
            continue
        if p.suffix.lower() in BINARY_EXT:
            rep.binaries.append((rel, size))
        by_size.setdefault(size, []).append(rel)
        sha256s[_sha256(p) or rel] = rel
        blobs[_blob_sha1(p, size) or rel] = rel

    jobs: list[tuple[Path, str]] = []  # (path, "sha256"|"blob")
    for sub in CACHE_DIRS:
        base = cache / sub
        if base.is_dir():
            jobs += [(p, "sha256") for p in _walk(base)]
    for d in code_dirs(index):
        if d.is_dir():
            jobs += [(p, "blob") for p in _walk(d)]
    rep.cache_files_seen = len(jobs)

    def check(job: tuple[Path, str]) -> tuple[str, str] | int:
        p, mode = job
        try:
            size = p.stat().st_size
        except OSError:
            return 0
        if size not in by_size:
            return 0
        digest = _sha256(p) if mode == "sha256" else _blob_sha1(p, size)
        table = sha256s if mode == "sha256" else blobs
        if digest in table:
            return (table[digest], str(p))
        return 1

    with ThreadPoolExecutor(_jobs()) as ex:
        for r in ex.map(check, jobs, chunksize=256):
            if isinstance(r, tuple):
                rep.cache_files_hashed += 1
                rep.matches.append(r)
            elif r == 1:
                rep.cache_files_hashed += 1
    rep.matches.sort()
    return rep


def format_report(rep: Report) -> str:
    out = ["# Copy audit", ""]
    out.append(f"- committed files: {rep.committed}")
    out.append(f"- cache files considered: {rep.cache_files_seen}")
    out.append(f"- cache files hashed (size matched a committed file): {rep.cache_files_hashed}")
    out.append(f"- identical to third-party content: {len(rep.matches)}")
    out.append(
        f"- committed binary/office files (.pdf .docx .xlsx .png .jpg .zip): {len(rep.binaries)}"
    )
    out.append("")
    out.append("Method: committed files are matched by size, then by sha256 (cached documents) or")
    out.append(
        "git blob id (code checkouts). Empty files and text files under the trivial-size"
        " threshold are ignored."
    )
    out.append("")
    out.append("## Byte-identical matches")
    out.append("")
    out += [f"- `{a}` == `{b}`" for a, b in rep.matches] or ["None."]
    out.append("")
    out.append("## Committed binary files")
    out.append("")
    out += [f"- `{a}` ({s} bytes)" for a, s in rep.binaries] or ["None."]
    out.append("")
    return "\n".join(out)
