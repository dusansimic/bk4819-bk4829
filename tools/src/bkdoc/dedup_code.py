"""Code deduplication analysis: chip-file discovery, fingerprints, functions, similarity.

Everything under `.cache/` is untrusted. Files are only read as bytes/text and parsed with
regular expressions; symlinks are never followed and nothing is executed.
"""

import hashlib
import json
import multiprocessing
import os
import re
import stat
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path, PurePosixPath
from typing import Any

from rapidfuzz import fuzz

MAX_TEXT_BYTES = 2 * 1024 * 1024
MAX_FUNC_BYTES = 600 * 1024
MAX_SIM_TEXT = 300 * 1024
SKIP_DIRS = {".git", "node_modules", ".hg", ".svn"}
C_LIKE = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".ino"}
SEGMENT_LANGS = {".rs", ".py", ".js", ".mjs", ".ts", ".tsx", ".jsx", ".go"}
CODE_EXT = C_LIKE | SEGMENT_LANGS | {".asm", ".s", ".md"}
BIN_DOC_EXT = {".pdf", ".xlsx", ".xls", ".docx", ".doc", ".pptx"}

NAME_RE = re.compile(r"(?i)bk48[12]9")
CONTENT_RE = re.compile(r"(?i)\bBK48[12]9")
IDIOM_RE = re.compile(r"BK4819_(?:Write|Read)Register|BK4829_")
REG_RE = re.compile(r"REG_[0-9A-F]{2}")
CHIP_CALL_RE = re.compile(r"(?i)\bbk48[12]9_\w+\s*\(")
REG_CALL_RE = re.compile(
    r"(?i)\b\w*(?:write|read)_?reg(?:ister)?s?\w*\s*\(\s*(?:\(\s*\w+\s*\)\s*)?(\w+)"
)
REG_DEF_RE = re.compile(
    r"(?m)^[ \t]*(?:#[ \t]*define[ \t]+|(?:pub[ \t]+)?const[ \t]+)?\w*REG_[0-9A-Fa-f]{2}\w*"
    r"[ \t]*(?:=|:|0x)"
)
REG_NAME_RE = re.compile(r"(?i)REG_([0-9A-F]{2})(?![0-9A-F])")
HEX_RE = re.compile(r"(?i)^0x([0-9A-F]{1,2})$")
REGACCESS_NAME_RE = re.compile(r"(?i)^(?:\w*_)?(?:write|read)_?reg(?:ister)?s?$")
SEGMENT_RE = re.compile(
    r"(?m)^[ \t]*(?:export[ \t]+)?(?:pub(?:\([^)]*\))?[ \t]+)?(?:async[ \t]+)?"
    r"(?:(?:unsafe|const)[ \t]+)*(?:def|function|func|fn)[ \t]+(?:\([^)]*\)[ \t]*)?(\w+)"
)

TOPICS = {
    "spectrum": r"spectrum|scan|sweep|rssi",
    "fsk": r"fsk|afsk|aprs|packet|modem|data",
    "dtmf": r"dtmf|selcall|ctcss|dcs|tone",
    "am_ssb": r"\bam\b|[_\-\.]am[_\-\.]|ssb|demod|\bfm\b",
    "agc": r"agc|gain|lna",
    "vox_scramble": r"vox|scrambl|noaa|alarm|\bfm[_\-]?radio",
}
TOPIC_RES = {k: re.compile(v, re.I) for k, v in TOPICS.items()}

ROOT_FULL_NAMES = {
    "dualtachyon/uv-k5-firmware",
    "oneofeleven/uv-k5-firmware-custom",
    "egzumer/uv-k5-firmware-custom",
    "armel/uv-k5-firmware-custom",
    "armel/uv-k1-k5v3-firmware-custom",
    "oefw-community/rt-890-custom-firmware",
}
ROOT_PREFIXES = ("fagci/", "dualtachyon/")


def is_root_name(full_name: str) -> bool:
    n = full_name.lower()
    return n in ROOT_FULL_NAMES or n.startswith(ROOT_PREFIXES)


# ---------------------------------------------------------------- normalization

_C_TOKEN = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
_PY_TOKEN = re.compile(
    r"#[^\n]*|\"\"\".*?\"\"\"|'''.*?'''|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S
)
_ASM_TOKEN = re.compile(r";[^\n]*|@[^\n]*|//[^\n]*|/\*.*?\*/", re.S)
_PREPROC = re.compile(r"(?m)^[ \t]*#(?:[^\n]*\\\n)*[^\n]*")


def strip_comments(text: str, ext: str) -> str:
    """Remove comments (string-literal aware where it matters), keeping everything else."""
    ext = ext.lower()
    if ext == ".md":
        return text
    if ext == ".py":
        return _PY_TOKEN.sub(lambda m: " " if m.group(0).startswith("#") else m.group(0), text)
    if ext in {".asm", ".s"}:
        return _ASM_TOKEN.sub(" ", text)
    return _C_TOKEN.sub(lambda m: " " if m.group(0).startswith("/") else m.group(0), text)


def normalize_text(text: str, ext: str) -> str:
    """Comments stripped, per-line whitespace collapsed, blank lines dropped."""
    stripped = strip_comments(text, ext)
    lines = (" ".join(line.split()) for line in stripped.splitlines())
    return "\n".join(line for line in lines if line)


def norm_hash(normalized: str) -> str:
    """Hash of comment-free text with all whitespace removed (identifiers are kept)."""
    return hashlib.sha256("".join(normalized.split()).encode()).hexdigest()


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _body_hash(body: str) -> str:
    return hashlib.sha256("".join(body.split()).encode()).hexdigest()[:16]


# ---------------------------------------------------------------- function extraction

_KEYWORDS = {
    "if", "while", "for", "switch", "else", "do", "return", "sizeof", "catch",
    "struct", "enum", "union", "typedef", "defined",
}  # fmt: skip
_ATTR_RE = re.compile(r"__attribute__\s*\(\(.*?\)\)", re.S)
_TAIL_RE = re.compile(r"(?:\s+(?:const|noexcept|override|final|volatile))+\s*$")
_TRANSPARENT_RE = re.compile(r"^\s*(?:extern\s*\"[^\"]*\"|namespace\b[^()=]*)\s*$")
_SCAN_RE = re.compile(r"\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'|[{};]")


def _func_name(header: str) -> str | None:
    h = _ATTR_RE.sub(" ", header).strip()
    h = _TAIL_RE.sub("", h).rstrip()
    if not h.endswith(")"):
        return None
    depth = 0
    idx = -1
    for i in range(len(h) - 1, -1, -1):
        if h[i] == ")":
            depth += 1
        elif h[i] == "(":
            depth -= 1
            if depth == 0:
                idx = i
                break
    if idx < 0:
        return None
    prefix = h[:idx].rstrip()
    m = re.search(r"([~\w:]+)$", prefix)
    if not m or "=" in prefix:
        return None
    name = m.group(1)
    if name in _KEYWORDS or name[0].isdigit():
        return None
    return name


def extract_c_functions(text: str, ext: str = ".c") -> dict[str, str]:
    """Best-effort C/C++ function extraction: {name: normalized body hash}.

    Uses brace matching on comment- and preprocessor-stripped text. Same-named definitions
    (e.g. under #if branches) are merged into one combined hash.
    """
    stripped = _PREPROC.sub("", strip_comments(text, ext))
    funcs: dict[str, list[str]] = {}
    stack: list[str] = []  # 'T' transparent scope, 'B' block
    nb = 0
    boundary = 0
    cur: tuple[str, int] | None = None
    for m in _SCAN_RE.finditer(stripped):
        tok = m.group(0)
        pos = m.start()
        if tok[0] in "\"'":
            continue
        if tok == ";":
            if nb == 0:
                boundary = pos + 1
        elif tok == "{":
            if nb == 0:
                header = stripped[boundary:pos]
                if _TRANSPARENT_RE.match(header):
                    stack.append("T")
                    boundary = pos + 1
                    continue
                name = _func_name(header)
                cur = (name, pos + 1) if name else None
            stack.append("B")
            nb += 1
        elif stack:
            kind = stack.pop()
            if kind == "B":
                nb -= 1
                if nb == 0:
                    if cur:
                        funcs.setdefault(cur[0], []).append(_body_hash(stripped[cur[1] : pos]))
                    cur = None
                    boundary = pos + 1
            else:
                boundary = pos + 1
    return {
        n: (hs[0] if len(hs) == 1 else _body_hash("".join(sorted(hs)))) for n, hs in funcs.items()
    }


def extract_segment_functions(text: str, ext: str) -> dict[str, str]:
    """Function extraction for Rust/Python/JS/TS/Go by definition-line segments."""
    stripped = strip_comments(text, ext)
    marks = list(SEGMENT_RE.finditer(stripped))
    out: dict[str, list[str]] = {}
    for i, m in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(stripped)
        out.setdefault(m.group(1), []).append(_body_hash(stripped[m.end() : end]))
    return {
        n: (hs[0] if len(hs) == 1 else _body_hash("".join(sorted(hs)))) for n, hs in out.items()
    }


def extract_functions(text: str, ext: str) -> dict[str, str]:
    ext = ext.lower()
    if len(text) > MAX_FUNC_BYTES:
        return {}
    if ext in C_LIKE:
        return extract_c_functions(text, ext)
    if ext in SEGMENT_LANGS:
        return extract_segment_functions(text, ext)
    return {}


# ---------------------------------------------------------------- registers / classification


def registers_touched(text: str) -> set[str]:
    """Two-digit uppercase hex register numbers passed as first arg to read/write calls."""
    regs: set[str] = set()
    for m in REG_CALL_RE.finditer(text):
        arg = m.group(1)
        mm = REG_NAME_RE.search(arg)
        if mm:
            regs.add(mm.group(1).upper())
            continue
        mm = HEX_RE.match(arg)
        if mm:
            regs.add(mm.group(1).upper().zfill(2))
    return regs


def classify_file(path: str, text: str, funcs: dict[str, str]) -> str:
    """driver | regs | user | doc (see module docs of `bkdoc dedup`)."""
    ext = PurePosixPath(path).suffix.lower()
    if ext == ".md":
        return "doc"
    base = PurePosixPath(path).name
    names_chip = bool(NAME_RE.search(base))
    chip_funcs = [n for n in funcs if NAME_RE.match(n)]
    regaccess_def = any(REGACCESS_NAME_RE.match(n) for n in funcs)
    if regaccess_def or len(chip_funcs) >= 3:
        return "driver"
    if ext in {".h", ".hh", ".hpp"} and names_chip and len(CHIP_CALL_RE.findall(text)) >= 3:
        return "driver"
    if len(REG_DEF_RE.findall(text)) >= 8:
        return "regs"
    if names_chip and re.search(r"(?i)reg", base):
        return "regs"
    if names_chip and ext not in C_LIKE:
        return "driver"
    return "user"


def topics_for(path: str) -> list[str]:
    return [k for k, rx in TOPIC_RES.items() if rx.search(path)]


# ---------------------------------------------------------------- per-tree analysis


def _read_regular(path: str, limit: int) -> bytes | None:
    try:
        st = os.lstat(path)
        if not stat.S_ISREG(st.st_mode) or st.st_size > limit:
            return None
        with open(path, "rb") as fh:
            return fh.read(limit + 1)
    except OSError:
        return None


def _sha256_path(path: str) -> str | None:
    try:
        if not stat.S_ISREG(os.lstat(path).st_mode):
            return None
        h = hashlib.sha256()
        with open(path, "rb") as fh:
            for chunk in iter(lambda: fh.read(1 << 20), b""):
                h.update(chunk)
        return h.hexdigest()
    except OSError:
        return None


def analyze_tree(root: str) -> dict[str, Any]:
    """Analyze one cached tree (repo clone or file directory). Returns plain JSON-able data.

    The key `_text` holds the normalized driver text used for similarity (not persisted).
    """
    candidates: list[tuple[str, str, bool, bool]] = []
    bin_docs: list[dict[str, Any]] = []
    skipped_large = 0
    repo_mentions = False
    texts: dict[str, str] = {}
    for dirpath, dirnames, filenames in os.walk(root, followlinks=False):
        dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
        for fn in filenames:
            full = os.path.join(dirpath, fn)
            rel = os.path.relpath(full, root).replace(os.sep, "/")
            ext = os.path.splitext(fn)[1].lower()
            if ext in BIN_DOC_EXT:
                sha = _sha256_path(full)
                if sha:
                    bin_docs.append({"path": rel, "size": os.lstat(full).st_size, "sha256": sha})
                continue
            if ext not in CODE_EXT or (rel == "meta.json") or rel.endswith(".pdf.txt"):
                continue
            data = _read_regular(full, MAX_TEXT_BYTES)
            if data is None or len(data) > MAX_TEXT_BYTES:
                skipped_large += 1
                continue
            text = data.decode("utf-8", errors="replace")
            name_hit = bool(NAME_RE.search(fn))
            content_hit = bool(CONTENT_RE.search(text) or IDIOM_RE.search(text))
            reg_hit = bool(REG_RE.search(text))
            if name_hit or content_hit:
                repo_mentions = True
            if name_hit or content_hit or reg_hit:
                candidates.append((rel, ext, name_hit or content_hit, reg_hit))
                texts[rel] = text
    files: list[dict[str, Any]] = []
    functions: dict[str, str] = {}
    registers: set[str] = set()
    driver_parts: list[tuple[str, str, str]] = []
    mentions = {"bk4819": 0, "bk4829": 0}
    for rel, ext, direct, _reg in candidates:
        if not direct and not repo_mentions:
            continue
        text = texts[rel]
        funcs = extract_functions(text, ext) if ext != ".md" else {}
        cls = classify_file(rel, text, funcs)
        norm = normalize_text(text, ext)
        nh = norm_hash(norm)
        mentions["bk4819"] += len(re.findall(r"(?i)bk4819", text))
        mentions["bk4829"] += len(re.findall(r"(?i)bk4829", text))
        files.append(
            {
                "path": rel,
                "cls": cls,
                "size": len(text.encode()),
                "sha256": sha256_bytes(text.encode()),
                "norm_sha256": nh,
                "topics": topics_for(rel),
                "functions": len(funcs),
            }
        )
        if cls == "driver":
            for n, h in funcs.items():
                functions[n] = h if n not in functions else _body_hash(functions[n] + h)
        if cls in {"driver", "regs"}:
            driver_parts.append((PurePosixPath(rel).name.lower(), rel, norm))
        if cls != "regs" and ext != ".md":
            registers |= registers_touched(text)
    files.sort(key=lambda f: f["path"])
    driver_parts.sort()
    fingerprint = None
    if driver_parts:
        hashes = sorted(f["norm_sha256"] for f in files if f["cls"] in {"driver", "regs"})
        fingerprint = hashlib.sha256("\n".join(hashes).encode()).hexdigest()
    sim_text = "\n".join(p[2] for p in driver_parts)[:MAX_SIM_TEXT]
    a, b = mentions["bk4819"], mentions["bk4829"]
    chip = "unknown" if a + b == 0 else "both" if a and b else "bk4819" if a else "bk4829"
    return {
        "files": files,
        "binary_docs": sorted(bin_docs, key=lambda d: d["path"]),
        "driver_fingerprint": fingerprint,
        "driver_files": [f["path"] for f in files if f["cls"] in {"driver", "regs"}],
        "functions": dict(sorted(functions.items())),
        "registers": sorted(registers),
        "chip": chip,
        "mentions": mentions,
        "skipped_large": skipped_large,
        "_text": sim_text,
    }


# ---------------------------------------------------------------- diffs and scoring


def _file_map(files: list[dict[str, Any]]) -> dict[str, frozenset[str]]:
    out: dict[str, set[str]] = {}
    for f in files:
        if f["cls"] == "doc":
            continue
        out.setdefault(PurePosixPath(f["path"]).name.lower(), set()).add(f["norm_sha256"])
    return {k: frozenset(v) for k, v in out.items()}


@dataclass
class Diff:
    functions_added: list[str] = field(default_factory=list)
    functions_removed: list[str] = field(default_factory=list)
    functions_changed: list[str] = field(default_factory=list)
    novel_registers: list[str] = field(default_factory=list)
    files_new: list[str] = field(default_factory=list)
    files_changed: list[str] = field(default_factory=list)

    @property
    def score(self) -> int:
        return (
            len(self.functions_added)
            + len(self.functions_changed)
            + len(self.novel_registers)
            + len(self.files_new)
        )

    def as_dict(self, cap: int = 150) -> dict[str, Any]:
        d: dict[str, Any] = {}
        for k, v in self.__dict__.items():
            d[k] = v[:cap]
            d[f"{k}_count"] = len(v)
        d["score"] = self.score
        return d


def diff_repos(repo: dict[str, Any], ref: dict[str, Any] | None) -> Diff:
    """What `repo` adds/changes relative to `ref` (None = everything is new)."""
    fa = repo["functions"]
    fb = ref["functions"] if ref else {}
    ma = _file_map(repo["files"])
    mb = _file_map(ref["files"]) if ref else {}
    return Diff(
        functions_added=sorted(set(fa) - set(fb)),
        functions_removed=sorted(set(fb) - set(fa)),
        functions_changed=sorted(n for n in fa if n in fb and fa[n] != fb[n]),
        novel_registers=sorted(set(repo["registers"]) - set(ref["registers"] if ref else [])),
        files_new=sorted(set(ma) - set(mb)),
        files_changed=sorted(n for n in ma if n in mb and ma[n] != mb[n]),
    )


# ---------------------------------------------------------------- similarity

_SIM_TEXTS: dict[str, str] = {}


def text_ratio(a: str, b: str) -> float:
    if not a or not b:
        return 0.0
    return fuzz.ratio(a, b) / 100.0


def line_set(text: str) -> frozenset[int]:
    return frozenset(hash(line) for line in text.split("\n") if line)


def jaccard(a: frozenset[int], b: frozenset[int]) -> float:
    if not a or not b:
        return 0.0
    inter = len(a & b)
    return inter / (len(a) + len(b) - inter)


def _pair_ratio(pair: tuple[str, str]) -> tuple[tuple[str, str], float]:
    return pair, text_ratio(_SIM_TEXTS[pair[0]], _SIM_TEXTS[pair[1]])


def compute_pair_ratios(
    pairs: list[tuple[str, str]], texts: dict[str, str], workers: int
) -> dict[tuple[str, str], float]:
    """Ratios for fingerprint pairs, in a forked process pool (texts shared copy-on-write)."""
    global _SIM_TEXTS  # noqa: PLW0603
    _SIM_TEXTS = texts
    if not pairs:
        return {}
    if workers <= 1 or len(pairs) < 8:
        return dict(map(_pair_ratio, pairs))
    ctx = multiprocessing.get_context("fork")
    with ProcessPoolExecutor(max_workers=workers, mp_context=ctx) as ex:
        return dict(ex.map(_pair_ratio, pairs, chunksize=8))


def pair_key(a: str, b: str) -> tuple[str, str]:
    return (a, b) if a <= b else (b, a)


def write_json(path: Path, obj: Any) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(obj, indent=1, ensure_ascii=False, sort_keys=True) + "\n")
