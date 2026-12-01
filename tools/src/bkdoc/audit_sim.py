"""Clean-room similarity audit: reference/ sources vs. third-party code in the cache.

Cache content is untrusted: it is only read as text and tokenised, never executed.
"""

import hashlib
import os
import re
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass
from pathlib import Path

MAX_BYTES = 2 * 1024 * 1024
CORPUS_EXT = {".c", ".h", ".rs", ".cpp", ".hpp"}
CORPUS_STATUS = {"canonical", "read", "duplicate"}
SKIP_DIRS = {".git", "node_modules"}
MODES = ("exact", "structural")
DATA_FRACTION = 0.8
PUNCT = {",", "{", "}", "(", ")", ";", "[", "]"}
KEYWORDS = set(
    [
        "auto",
        "break",
        "case",
        "char",
        "const",
        "continue",
        "default",
        "do",
        "double",
        "else",
        "enum",
        "extern",
        "float",
        "for",
        "goto",
        "if",
        "inline",
        "int",
        "long",
        "register",
        "restrict",
        "return",
        "short",
        "signed",
        "sizeof",
        "static",
        "struct",
        "switch",
        "typedef",
        "union",
        "unsigned",
        "void",
        "volatile",
        "while",
        "bool",
        "true",
        "false",
        "NULL",
        "uint8_t",
        "uint16_t",
        "uint32_t",
        "int8_t",
        "int16_t",
        "int32_t",
        "uint64_t",
        "int64_t",
        "size_t",
        "fn",
        "let",
        "mut",
        "pub",
        "impl",
        "use",
        "mod",
        "self",
        "match",
        "loop",
    ]  # noqa: E501
)

TOKEN_RE = re.compile(  # noqa: E501
    r"""
    (?P<ws>\s+)
  | (?P<lc>//[^\n]*)
  | (?P<bc>/\*.*?\*/)
  | (?P<str>"(?:\\.|[^"\\\n])*")
  | (?P<chr>'(?:\\.|[^'\\\n])*')
  | (?P<num>0[xX][0-9a-fA-F_]+[uUlL]*|0[bB][01_]+[uUlL]*
            |\d[\d_]*(?:\.\d+)?(?:[eE][+-]?\d+)?[uUlLfF]*)
  | (?P<id>[A-Za-z_]\w*)
  | (?P<op><<=|>>=|\.\.\.|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|::|=>|.)
    """,
    re.VERBOSE | re.DOTALL,
)


def _norm_num(text: str) -> str:
    t = text.replace("_", "").rstrip("uUlL")
    try:
        return str(int(t, 0))
    except ValueError:
        pass
    if re.fullmatch(r"0\d+", t):
        return str(int(t))
    return t


@dataclass
class Tokens:
    exact: list[str]
    structural: list[str]
    lines: list[int]


def tokenize(text: str) -> Tokens:
    exact: list[str] = []
    struct: list[str] = []
    lines: list[int] = []
    line = 1
    for m in TOKEN_RE.finditer(text):
        kind = m.lastgroup
        s = m.group()
        start_line = line
        line += s.count("\n")
        if kind in ("ws", "lc", "bc"):
            continue
        if kind == "num":
            t = _norm_num(s)
            exact.append(t)
            struct.append(t)
        elif kind == "id":
            exact.append(s)
            struct.append(s if s in KEYWORDS else "ID")
        else:
            exact.append(s)
            struct.append(s)
        lines.append(start_line)
    return Tokens(exact, struct, lines)


def is_data(toks: list[str]) -> bool:
    n = sum(1 for t in toks if t in PUNCT or t.lstrip("-").isdigit())
    return bool(toks) and n / len(toks) >= DATA_FRACTION


# ---- corpus discovery -------------------------------------------------------------------


def _ci_chip_name(p: str) -> bool:
    low = p.lower()
    return "bk4819" in low or "bk4829" in low or "bk48" in low


def corpus_files(entries, index: Path) -> list[tuple[str, Path, str]]:
    """Return (entry id, absolute path, label) for chip-related files of code entries."""
    wanted = {
        e["id"]: e for e in entries if e.get("kind") == "code" and e.get("status") in CORPUS_STATUS
    }
    out: dict[Path, tuple[str, Path, str]] = {}
    if not index.exists():
        return []
    for i, line in enumerate(index.read_text(encoding="utf-8").splitlines()):
        cols = line.split("\t")
        if i == 0 or len(cols) < 5 or cols[0] not in wanted:
            continue
        sid, base = cols[0], Path(cols[4])
        root = base / "repo" if (base / "repo").is_dir() else base
        if not root.is_dir():
            continue
        cands: set[Path] = set()
        for f in wanted[sid].get("files") or []:
            p = root / str(f)
            if p.is_file():
                cands.add(p)
        for dp, dns, fns in os.walk(root, followlinks=False):
            dns[:] = [d for d in dns if d not in SKIP_DIRS and not Path(dp, d).is_symlink()]
            for fn in fns:
                p = Path(dp) / fn
                if p.suffix.lower() in CORPUS_EXT and _ci_chip_name(str(p.relative_to(root))):
                    cands.add(p)
        for p in cands:
            if p.is_symlink() or not p.is_file():
                continue
            out.setdefault(p, (sid, p, f"{sid}:{p.relative_to(root)}"))
    return sorted(out.values(), key=lambda t: t[2])


# ---- matching ---------------------------------------------------------------------------

_MASK = (1 << 61) - 1
_BASE = 1000003
_REF: dict = {}


def _ids(toks: list[str]) -> list[int]:
    return [
        int.from_bytes(hashlib.blake2b(t.encode(), digest_size=6).digest(), "big") for t in toks
    ]


def _kgrams(ids: list[int], k: int):
    if len(ids) < k:
        return
    top = pow(_BASE, k - 1, _MASK)
    h = 0
    for x in ids[:k]:
        h = (h * _BASE + x) & _MASK
    yield 0, h
    for i in range(1, len(ids) - k + 1):
        h = ((h - ids[i - 1] * top) * _BASE + ids[i + k - 1]) & _MASK
        yield i, h


def _read_tokens(p: Path) -> Tokens | None:
    try:
        if p.stat().st_size > MAX_BYTES:
            return None
        return tokenize(p.read_bytes().decode("utf-8", "replace"))
    except OSError:
        return None


def _init(ref_paths: list[str], k: int) -> None:
    refs = []
    index: dict[str, dict[int, list[tuple[int, int]]]] = {m: {} for m in MODES}
    for ri, rp in enumerate(ref_paths):
        t = _read_tokens(Path(rp)) or Tokens([], [], [])
        refs.append(t)
        for mode in MODES:
            for pos, h in _kgrams(_ids(getattr(t, mode)), k):
                index[mode].setdefault(h, []).append((ri, pos))
    _REF.update(refs=refs, index=index, k=k)


def _scan(job: tuple[str, str]) -> list[tuple]:
    """Scan one corpus file; return runs (mode, ref_idx, ref_start, corpus_start, length, ...)."""
    label, path = job
    t = _read_tokens(Path(path))
    if t is None:
        return []
    k = _REF["k"]
    res: list[tuple] = []
    for mode in MODES:
        ctoks = getattr(t, mode)
        covered: dict[tuple[int, int], int] = {}
        for cpos, h in _kgrams(_ids(ctoks), k):
            for ri, rpos in _REF["index"][mode].get(h, ()):
                rtoks = getattr(_REF["refs"][ri], mode)
                diag = (ri, rpos - cpos)
                if covered.get(diag, -1) > rpos:
                    continue
                if rtoks[rpos : rpos + k] != ctoks[cpos : cpos + k]:
                    continue
                b = 0
                while rpos - b > 0 and cpos - b > 0 and rtoks[rpos - b - 1] == ctoks[cpos - b - 1]:
                    b += 1
                f = k
                while (
                    rpos + f < len(rtoks)
                    and cpos + f < len(ctoks)
                    and rtoks[rpos + f] == ctoks[cpos + f]
                ):
                    f += 1
                covered[diag] = rpos + f
                s, c = rpos - b, cpos - b
                n = b + f
                res.append(
                    (mode, ri, s, c, n, is_data(rtoks[s : s + n]), t.lines[c], t.lines[c + n - 1])
                )
    return [(label, *r) for r in res]


@dataclass
class Run:
    mode: str
    ref: str
    ref_lines: tuple[int, int]
    corpus: str
    corpus_lines: tuple[int, int]
    length: int
    data: bool


@dataclass
class Result:
    refs: list[str]
    runs: list[Run]
    corpus_count: int
    min_exact: int
    min_struct: int

    def code_hits(self) -> list[Run]:
        return [r for r in self.runs if not r.data]


def reference_files(root: Path) -> list[Path]:
    out: list[Path] = []
    for sub in ("include", "src"):
        d = root / sub
        if d.is_dir():
            out += sorted(p for p in d.iterdir() if p.suffix in (".c", ".h") and p.is_file())
    return out


def run(
    refs: list[Path],
    entries,
    index: Path,
    k: int = 25,
    min_exact: int = 40,
    min_struct: int = 60,
    jobs: int | None = None,
) -> Result:
    k = max(4, min(k, min_exact, min_struct))
    corpus = corpus_files(entries, index)
    # identical contents are scanned once; the other paths are listed as aliases.
    uniq: dict[str, list[str]] = {}
    for _sid, p, label in corpus:
        try:
            d = hashlib.sha1(p.read_bytes()).hexdigest()
        except OSError:
            continue
        uniq.setdefault(d, []).append(label)
    work = [
        (ls[0] + (f" (+{len(ls) - 1} identical)" if len(ls) > 1 else ""), ls[0])
        for ls in uniq.values()
    ]
    path_of = {label: p for _sid, p, label in corpus}
    job_list = [(lab, str(path_of[first])) for lab, first in work]
    ref_paths = [str(r) for r in refs]
    n = max(1, min(jobs or (os.cpu_count() or 4) - 2, (os.cpu_count() or 4) - 2))
    raw: list[tuple] = []
    if n == 1 or len(job_list) < 4:
        _init(ref_paths, k)
        for j in job_list:
            raw += _scan(j)
    else:
        with ProcessPoolExecutor(n, initializer=_init, initargs=(ref_paths, k)) as ex:
            for r in ex.map(_scan, job_list, chunksize=8):
                raw += r
    _init(ref_paths, k)
    reflines = [t.lines for t in _REF["refs"]]
    runs: list[Run] = []
    for label, mode, ri, rs, _cs, ln, data, cl0, cl1 in raw:
        if ln < (min_exact if mode == "exact" else min_struct):
            continue
        rl = reflines[ri]
        runs.append(
            Run(mode, refs[ri].name, (rl[rs], rl[rs + ln - 1]), label, (cl0, cl1), ln, data)
        )
    runs.sort(key=lambda r: (-r.length, r.ref, r.corpus))
    return Result([r.name for r in refs], runs, len(job_list), min_exact, min_struct)


def format_report(res: Result, top: int = 5) -> str:
    out = ["# Clean-room similarity audit", ""]
    out.append(f"- reference files: {len(res.refs)}")
    out.append(f"- third-party corpus files scanned (unique content): {res.corpus_count}")
    out.append(
        f"- thresholds: exact >= {res.min_exact} tokens, structural >= {res.min_struct} tokens"
    )
    code = res.code_hits()
    out.append(f"- code runs over threshold: {len(code)}")
    out.append(
        f"- data-table runs over threshold (facts, e.g. register tables): {len(res.runs) - len(code)}"  # noqa: E501
    )
    out += [
        "",
        "Tokens ignore comments and whitespace; numbers are normalised to integer values.",
        "A run is a *data table* when >= 80% of its tokens are numbers or punctuation.",
        "Exact mode keeps identifiers; structural mode replaces them with `ID`.",
        "",
        "## Summary: longest run per reference file",
        "",
        "| reference file | longest code run (exact) | longest code run (structural) | longest data run |",  # noqa: E501
        "|---|---|---|---|",
    ]
    for ref in res.refs:

        def longest(mode: str | None, data: bool, ref: str = ref) -> str:
            c = [
                r.length
                for r in res.runs
                if r.ref == ref and r.data == data and mode in (None, r.mode)
            ]
            return str(max(c)) if c else "-"

        out.append(
            f"| {ref} | {longest('exact', False)} | {longest('structural', False)} | {longest(None, True)} |"  # noqa: E501
        )
    for label, data in (("Code runs", False), ("Data-table runs", True)):
        out += ["", f"## {label} (top {top} per reference file)", ""]
        any_ = False
        for ref in res.refs:
            rs = [r for r in res.runs if r.ref == ref and r.data == data][:top]
            if not rs:
                continue
            any_ = True
            out.append(f"### {ref}")
            out.append("")
            for r in rs:
                out.append(
                    f"- {r.mode} {r.length} tokens: `{r.ref}:{r.ref_lines[0]}-{r.ref_lines[1]}` "
                    f"~ `{r.corpus}:{r.corpus_lines[0]}-{r.corpus_lines[1]}`"
                )
            out.append("")
        if not any_:
            out += ["None.", ""]
    return "\n".join(out)
