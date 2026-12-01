"""Fetch catalog sources into the gitignored .cache/ directory.

Everything fetched is untrusted data: it is only ever stored, hashed and (for PDFs/HTML) parsed
as text. Nothing from the cache is executed; git clones run with hooks disabled.
"""

import hashlib
import json
import os
import shutil
import subprocess
import threading
import time
from collections.abc import Callable
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from datetime import UTC, datetime
from html.parser import HTMLParser
from pathlib import Path, PurePosixPath
from typing import Any
from urllib.parse import unquote, urlsplit

import httpx
from ruamel.yaml import YAML

CACHE = Path(".cache")
FORKS_FILE = Path("sources/reports/fork-candidates.yaml")
MAX_BYTES = 50 * 1024 * 1024
TIMEOUT = 60.0
UA = (
    "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) "
    "Chrome/131.0 Safari/537.36"
)
GIT_HOSTS = {"github.com", "gitee.com"}
SKIP_TAGS = {"script", "style", "nav", "header", "footer", "noscript", "svg", "template", "aside"}
BLOCK_TAGS = {"p", "div", "br", "li", "tr", "h1", "h2", "h3", "h4", "h5", "h6", "pre", "table"}
PDF_TEXT_PAGE_LIMIT = 3000


def max_jobs() -> int:
    return max(1, (os.cpu_count() or 4) - 2)


@dataclass
class Target:
    id: str
    url: str
    kind: str
    fork: bool = False


@dataclass
class Plan:
    handler: str  # repo | file | tree | pdf | web
    host: str = ""
    owner: str = ""
    repo: str = ""
    ref: str = ""
    path: str = ""


def classify(url: str, kind: str) -> Plan:
    parts = urlsplit(url)
    host = (parts.hostname or "").lower().removeprefix("www.")
    segs = [unquote(s) for s in parts.path.split("/") if s]
    if host in GIT_HOSTS and len(segs) >= 2:
        owner, repo = segs[0], segs[1].removesuffix(".git")
        if len(segs) == 2:
            return Plan("repo", host, owner, repo)
        if len(segs) >= 5 and segs[2] in {"blob", "raw"}:
            return Plan("file", host, owner, repo, segs[3], "/".join(segs[4:]))
        if len(segs) >= 4 and segs[2] == "tree" and host == "github.com":
            return Plan("tree", host, owner, repo, segs[3], "/".join(segs[4:]))
    if kind == "pdf" or parts.path.lower().endswith(".pdf"):
        return Plan("pdf", host)
    return Plan("web", host)


def raw_url(plan: Plan) -> str:
    if plan.host == "github.com":
        return f"https://raw.githubusercontent.com/{plan.owner}/{plan.repo}/{plan.ref}/{plan.path}"
    return f"https://gitee.com/{plan.owner}/{plan.repo}/raw/{plan.ref}/{plan.path}"


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def _now() -> str:
    return datetime.now(UTC).strftime("%Y-%m-%dT%H:%M:%SZ")


def write_json(path: Path, obj: Any) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(obj, indent=2, ensure_ascii=False, sort_keys=True) + "\n")


# ---------------------------------------------------------------- GitHub API via gh


class GitHubAPI:
    """Thin `gh api` wrapper with shared rate-limit handling."""

    def __init__(self, check_every: int = 25, low_water: int = 30) -> None:
        self._lock = threading.Lock()
        self._calls = 0
        self.check_every = check_every
        self.low_water = low_water

    def _run(self, args: list[str]) -> subprocess.CompletedProcess[str]:
        return subprocess.run(["gh", "api", *args], capture_output=True, text=True, timeout=120)

    def _wait_if_low(self) -> None:
        with self._lock:
            self._calls += 1
            if self._calls % self.check_every != 1:
                return
            res = self._run(["rate_limit", "--jq", ".resources.core"])
            if res.returncode != 0:
                return
            try:
                core = json.loads(res.stdout)
            except ValueError:
                return
            if core.get("remaining", 999) < self.low_water:
                delay = max(0.0, float(core.get("reset", 0)) - time.time()) + 5
                time.sleep(min(delay, 3700))

    def get(self, endpoint: str) -> Any:
        self._wait_if_low()
        for attempt in range(2):
            res = self._run([endpoint])
            if res.returncode == 0:
                return json.loads(res.stdout)
            err = (res.stderr + res.stdout).lower()
            if attempt == 0 and ("rate limit" in err or "abuse" in err):
                with self._lock:
                    time.sleep(60)
                continue
            raise RuntimeError((res.stderr or res.stdout).strip()[:300])
        raise RuntimeError("unreachable")


# ---------------------------------------------------------------- git clone


def git_env() -> dict[str, str]:
    env = dict(os.environ)
    env.update(
        GIT_LFS_SKIP_SMUDGE="1",
        GIT_TERMINAL_PROMPT="0",
        GIT_CONFIG_NOSYSTEM="1",
        GIT_ALLOW_PROTOCOL="https",
    )
    return env


def git_clone(url: str, dest: Path, timeout: int = 900) -> dict[str, str]:
    """Shallow, hook-less, submodule-less clone. Returns {'commit', 'branch'}."""
    if dest.exists():
        shutil.rmtree(dest)
    dest.parent.mkdir(parents=True, exist_ok=True)
    cmd = [
        "git", "-c", "core.hooksPath=/dev/null", "-c", "filter.lfs.smudge=",
        "-c", "filter.lfs.process=", "-c", "filter.lfs.required=false",
        "-c", "core.fsmonitor=false", "-c", "protocol.file.allow=never",
        "clone", "--depth", "1", "--no-tags", "--single-branch", "--no-recurse-submodules",
        "--", url, str(dest),
    ]  # fmt: skip
    res = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, env=git_env())
    if res.returncode != 0:
        shutil.rmtree(dest, ignore_errors=True)
        raise RuntimeError(res.stderr.strip()[-300:])
    gd = f"--git-dir={dest / '.git'}"

    def out(*a: str) -> str:
        r = subprocess.run(["git", gd, *a], capture_output=True, text=True, env=git_env())
        return r.stdout.strip()

    return {"commit": out("rev-parse", "HEAD"), "branch": out("symbolic-ref", "--short", "HEAD")}


# ---------------------------------------------------------------- HTTP helpers


def http_get(url: str, client: httpx.Client) -> tuple[httpx.Response, bytes]:
    """GET with size cap. Retries once on transport errors."""
    last: Exception | None = None
    for _ in range(2):
        try:
            with client.stream("GET", url) as resp:
                buf = bytearray()
                for chunk in resp.iter_bytes():
                    buf += chunk
                    if len(buf) > MAX_BYTES:
                        raise RuntimeError(f"response exceeds {MAX_BYTES} bytes")
                headers = {
                    k: v
                    for k, v in resp.headers.items()
                    if k.lower() not in {"content-encoding", "content-length", "transfer-encoding"}
                }
                done = httpx.Response(
                    resp.status_code, headers=headers, content=bytes(buf), request=resp.request
                )
                return done, bytes(buf)
        except (httpx.TransportError, httpx.InvalidURL) as exc:
            last = exc
            time.sleep(1)
    raise RuntimeError(f"{type(last).__name__}: {last}")


def make_client() -> httpx.Client:
    return httpx.Client(
        follow_redirects=True,
        timeout=TIMEOUT,
        headers={"User-Agent": UA, "Accept": "*/*", "Accept-Language": "en,*;q=0.5"},
    )


# ---------------------------------------------------------------- HTML -> text


class _TextExtractor(HTMLParser):
    def __init__(self) -> None:
        super().__init__(convert_charrefs=True)
        self.parts: list[str] = []
        self.title = ""
        self._skip = 0
        self._in_title = False

    def handle_starttag(self, tag: str, attrs: list[tuple[str, str | None]]) -> None:
        if tag in SKIP_TAGS:
            self._skip += 1
        elif tag == "title":
            self._in_title = True
        elif tag in BLOCK_TAGS:
            self.parts.append("\n")

    def handle_endtag(self, tag: str) -> None:
        if tag in SKIP_TAGS:
            self._skip = max(0, self._skip - 1)
        elif tag == "title":
            self._in_title = False
        elif tag in BLOCK_TAGS:
            self.parts.append("\n")

    def handle_data(self, data: str) -> None:
        if self._in_title:
            self.title += data
        elif not self._skip:
            self.parts.append(data)


def html_to_text(html: str) -> tuple[str, str]:
    """Return (readable text, title)."""
    p = _TextExtractor()
    try:
        p.feed(html)
        p.close()
    except Exception:  # noqa: BLE001  - malformed HTML must not abort a fetch
        pass
    lines = (" ".join(ln.split()) for ln in "".join(p.parts).splitlines())
    text = "\n".join(ln for ln in lines if ln)
    return text, " ".join(p.title.split())


# ---------------------------------------------------------------- PDF


def analyze_pdf(path: Path) -> dict[str, Any]:
    """Page count, metadata and extracted text (written to <path>.txt side file by caller)."""
    from pypdf import PdfReader

    info: dict[str, Any] = {"pages": None, "text": "", "scanned": False}
    try:
        reader = PdfReader(str(path))
        info["pages"] = len(reader.pages)
        md = reader.metadata
        if md:
            info["pdf_title"] = md.title
            info["pdf_author"] = md.author
            info["pdf_creator"] = md.creator
            info["pdf_creation_date"] = str(md.get("/CreationDate", "") or "") or None
        chunks = []
        for i, page in enumerate(reader.pages):
            if i >= PDF_TEXT_PAGE_LIMIT:
                info["text_truncated"] = True
                break
            try:
                chunks.append(page.extract_text() or "")
            except Exception as exc:  # noqa: BLE001
                chunks.append("")
                info.setdefault("page_errors", []).append(f"{i + 1}: {type(exc).__name__}")
        info["text"] = "\n\f".join(chunks)
    except Exception as exc:  # noqa: BLE001
        info["error"] = f"{type(exc).__name__}: {exc}"[:300]
    if not info["text"].strip():
        info["scanned"] = True
    return info


# ---------------------------------------------------------------- handlers


class Fetcher:
    def __init__(self, cache: Path = CACHE, api: GitHubAPI | None = None) -> None:
        self.cache = cache
        self.api = api or GitHubAPI()
        self._local = threading.local()

    @property
    def client(self) -> httpx.Client:
        c = getattr(self._local, "client", None)
        if c is None:
            c = self._local.client = make_client()
        return c

    # -- paths
    def meta_paths(self, t: Target, plan: Plan) -> list[Path]:
        c = self.cache
        if t.fork:
            return [c / "forks" / t.id / "meta.json"]
        return [
            c / "code" / t.id / "meta.json",
            c / "files" / t.id / "meta.json",
            c / "pdf" / f"{t.id}.meta.json",
            c / "web" / f"{t.id}.meta.json",
        ]

    def is_done(self, t: Target, plan: Plan) -> dict[str, Any] | None:
        for p in self.meta_paths(t, plan):
            if p.is_file():
                try:
                    meta = json.loads(p.read_text())
                except ValueError:
                    continue
                if meta.get("ok"):
                    return meta
        return None

    # -- dispatch
    def fetch(self, t: Target, refresh: bool = False) -> dict[str, Any]:
        plan = classify(t.url, "code" if t.fork else t.kind)
        if t.fork:
            plan = Plan("repo", *plan_parts(t.url))
        if not refresh and (done := self.is_done(t, plan)):
            return report_row(t, done, skipped=True)
        handlers: dict[str, Callable[[Target, Plan], dict[str, Any]]] = {
            "repo": self.fetch_repo,
            "file": self.fetch_file,
            "tree": self.fetch_tree,
            "pdf": self.fetch_pdf,
            "web": self.fetch_web,
        }
        try:
            meta = handlers[plan.handler](t, plan)
        except Exception as exc:  # noqa: BLE001  - one bad source must not stop the run
            meta = {"ok": False, "handler": plan.handler, "error": f"{type(exc).__name__}: {exc}"}
            meta_dir = self._fail_meta_path(t, plan)
            write_json(meta_dir, {**meta, "id": t.id, "url": t.url, "fetched_at": _now()})
        return report_row(t, meta)

    def _fail_meta_path(self, t: Target, plan: Plan) -> Path:
        c = self.cache
        if t.fork:
            return c / "forks" / t.id / "meta.json"
        return {
            "repo": c / "code" / t.id / "meta.json",
            "file": c / "files" / t.id / "meta.json",
            "tree": c / "files" / t.id / "meta.json",
            "pdf": c / "pdf" / f"{t.id}.meta.json",
            "web": c / "web" / f"{t.id}.meta.json",
        }[plan.handler]

    # -- repo
    def fetch_repo(self, t: Target, plan: Plan) -> dict[str, Any]:
        base = self.cache / ("forks" if t.fork else "code") / t.id
        meta: dict[str, Any] = {
            "id": t.id, "url": t.url, "handler": "repo", "ok": False, "fetched_at": _now(),
        }  # fmt: skip
        if plan.host == "github.com":
            try:
                api = self.api.get(f"repos/{plan.owner}/{plan.repo}")
                meta["api"] = {
                    "full_name": api.get("full_name"),
                    "fork": api.get("fork"),
                    "parent": (api.get("parent") or {}).get("full_name"),
                    "license": (api.get("license") or {}).get("spdx_id"),
                    "pushed_at": api.get("pushed_at"),
                    "archived": api.get("archived"),
                    "stargazers": api.get("stargazers_count"),
                    "default_branch": api.get("default_branch"),
                }
            except RuntimeError as exc:
                meta["api_error"] = str(exc)
        try:
            res = git_clone(f"https://{plan.host}/{plan.owner}/{plan.repo}", base / "repo")
        except Exception as exc:  # noqa: BLE001
            meta["error"] = f"clone failed: {exc}"[:400]
            write_json(base / "meta.json", meta)
            return meta
        meta.update(commit=res["commit"], default_branch=res["branch"], ok=True)
        write_json(base / "meta.json", meta)
        return meta

    # -- file
    def fetch_file(self, t: Target, plan: Plan) -> dict[str, Any]:
        base = self.cache / "files" / t.id
        meta: dict[str, Any] = {
            "id": t.id, "url": t.url, "handler": "file", "ok": False, "fetched_at": _now(),
            "ref": plan.ref, "path": plan.path,
        }  # fmt: skip
        if plan.host == "github.com":
            try:
                c = self.api.get(f"repos/{plan.owner}/{plan.repo}/commits/{plan.ref}")
                meta["commit"] = c.get("sha")
            except RuntimeError as exc:
                meta["api_error"] = str(exc)
        resp, data = http_get(raw_url(plan), self.client)
        meta["status_code"] = resp.status_code
        meta["final_url"] = str(resp.url)
        if resp.status_code != 200:
            meta["error"] = f"HTTP {resp.status_code}"
            write_json(base / "meta.json", meta)
            return meta
        name = PurePosixPath(plan.path).name or "file"
        base.mkdir(parents=True, exist_ok=True)
        (base / name).write_bytes(data)
        meta.update(
            ok=True, filename=name, size=len(data), sha256=sha256_bytes(data),
            content_type=resp.headers.get("content-type"),
        )  # fmt: skip
        if data.startswith(b"%PDF"):
            info = analyze_pdf(base / name)
            (base / f"{name}.txt").write_text(info.pop("text"), encoding="utf-8")
            meta["pdf"] = info
        write_json(base / "meta.json", meta)
        return meta

    # -- tree
    def fetch_tree(self, t: Target, plan: Plan) -> dict[str, Any]:
        base = self.cache / "files" / t.id
        meta: dict[str, Any] = {
            "id": t.id, "url": t.url, "handler": "tree", "ok": False, "fetched_at": _now(),
            "ref": plan.ref, "path": plan.path,
        }  # fmt: skip
        try:
            c = self.api.get(f"repos/{plan.owner}/{plan.repo}/commits/{plan.ref}")
            meta["commit"] = c.get("sha")
            listing = self.api.get(
                f"repos/{plan.owner}/{plan.repo}/contents/{plan.path}?ref={plan.ref}"
            )
        except RuntimeError as exc:
            meta["error"] = str(exc)
            write_json(base / "meta.json", meta)
            return meta
        if isinstance(listing, list):
            meta["listing"] = [
                {"name": e["name"], "type": e["type"], "size": e.get("size"), "sha": e.get("sha")}
                for e in listing
            ]
        meta["ok"] = True
        write_json(base / "meta.json", meta)
        return meta

    # -- pdf
    def fetch_pdf(self, t: Target, plan: Plan) -> dict[str, Any]:
        url = t.url
        parts = urlsplit(url)
        segs = parts.path.split("/")
        if parts.hostname == "gitee.com" and "blob" in segs:  # blob page -> raw bytes
            url = url.replace("/blob/", "/raw/", 1)
        meta: dict[str, Any] = {
            "id": t.id, "url": t.url, "handler": "pdf", "ok": False, "fetched_at": _now(),
        }  # fmt: skip
        resp, data = http_get(url, self.client)
        meta.update(
            status_code=resp.status_code, final_url=str(resp.url),
            content_type=resp.headers.get("content-type"), size=len(data),
        )  # fmt: skip
        if resp.status_code != 200:
            meta["error"] = f"HTTP {resp.status_code}"
            write_json(self.cache / "pdf" / f"{t.id}.meta.json", meta)
            return meta
        if not data.lstrip()[:1024].startswith(b"%PDF"):
            # HTML landing page / captcha rather than the document: keep it as a web capture.
            meta["flags"] = ["not_pdf"]
            return self._store_web(t, resp, data, meta, handler="pdf->web")
        pdf = self.cache / "pdf" / f"{t.id}.pdf"
        pdf.parent.mkdir(parents=True, exist_ok=True)
        pdf.write_bytes(data)
        info = analyze_pdf(pdf)
        text = info.pop("text")
        (self.cache / "pdf" / f"{t.id}.txt").write_text(text, encoding="utf-8")
        meta.update(ok=True, sha256=sha256_bytes(data), pdf=info)
        if info.get("scanned"):
            meta["flags"] = ["scanned_or_no_text"]
        write_json(self.cache / "pdf" / f"{t.id}.meta.json", meta)
        return meta

    # -- web
    def fetch_web(self, t: Target, plan: Plan) -> dict[str, Any]:
        meta: dict[str, Any] = {
            "id": t.id, "url": t.url, "handler": "web", "ok": False, "fetched_at": _now(),
        }  # fmt: skip
        resp, data = http_get(t.url, self.client)
        meta.update(status_code=resp.status_code, final_url=str(resp.url), size=len(data))
        meta["content_type"] = resp.headers.get("content-type")
        return self._store_web(t, resp, data, meta, handler="web")

    def _store_web(
        self, t: Target, resp: httpx.Response, data: bytes, meta: dict[str, Any], handler: str
    ) -> dict[str, Any]:
        web = self.cache / "web"
        web.mkdir(parents=True, exist_ok=True)
        meta["handler"] = handler
        ctype = (resp.headers.get("content-type") or "").lower()
        flags = meta.setdefault("flags", [])
        if resp.status_code >= 400:
            meta["error"] = f"HTTP {resp.status_code}"
        if "html" in ctype or "xml" in ctype or "text" in ctype or not ctype:
            html = resp.text
            (web / f"{t.id}.html").write_text(html, encoding="utf-8")
            text, title = html_to_text(html)
            (web / f"{t.id}.txt").write_text(text, encoding="utf-8")
            meta["title"] = title
            meta["text_chars"] = len(text)
            low = html[:200000].lower()
            if any(
                k in low for k in ("captcha", "cf-challenge", "just a moment", "are you a robot")
            ):
                flags.append("captcha_or_challenge")
            if len(text) < 200:
                flags.append("little_text")
        else:
            (web / f"{t.id}.bin").write_bytes(data)
            flags.append("non_text_content")
        meta["sha256"] = sha256_bytes(data)
        meta["ok"] = resp.status_code < 400
        write_json(web / f"{t.id}.meta.json", meta)
        return meta


def plan_parts(url: str) -> tuple[str, str, str]:
    p = classify(url, "code")
    return p.host, p.owner, p.repo


def report_row(t: Target, meta: dict[str, Any], skipped: bool = False) -> dict[str, Any]:
    row: dict[str, Any] = {
        "id": t.id,
        "ok": bool(meta.get("ok")),
        "kind": t.kind,
        "handler": meta.get("handler"),
        "sha": meta.get("commit") or meta.get("sha256"),
    }
    if meta.get("error"):
        row["error"] = meta["error"]
    if meta.get("flags"):
        row["flags"] = meta["flags"]
    if skipped:
        row["skipped"] = True
    return row


# ---------------------------------------------------------------- orchestration


def fork_targets(path: Path = FORKS_FILE) -> list[Target]:
    if not path.is_file():
        return []
    with path.open(encoding="utf-8") as fh:
        items = YAML(typ="safe").load(fh) or []
    out, seen = [], set()
    for it in items:
        host, owner, repo = plan_parts(it["url"])
        fid = f"{owner}__{repo}"
        if not owner or fid in seen:
            continue
        seen.add(fid)
        out.append(Target(fid, it["url"], "code", fork=True))
    return out


def select_targets(
    entries: list[Any], ids: set[str] | None = None, kind: str | None = None
) -> list[Target]:
    out = []
    for e in entries:
        if ids and e["id"] not in ids:
            continue
        if kind and e["kind"] != kind:
            continue
        out.append(Target(e["id"], e["url"], e["kind"]))
    return out


def classify_failure(row: dict[str, Any]) -> str:
    err = (row.get("error") or "").lower()
    for code in ("403", "404", "429", "410", "401", "5"):
        if f"http {code}" in err:
            return f"http_{code}" if code != "5" else "http_5xx"
    if "timeout" in err or "timed out" in err:
        return "timeout"
    if "captcha_or_challenge" in (row.get("flags") or []):
        return "captcha"
    if "clone failed" in err:
        return "clone_failed"
    return "other"


def run(
    targets: list[Target],
    jobs: int | None = None,
    refresh: bool = False,
    cache: Path = CACHE,
    fetcher: Fetcher | None = None,
) -> list[dict[str, Any]]:
    jobs = max(1, min(jobs or max_jobs(), max_jobs()))
    f = fetcher or Fetcher(cache)
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        rows = list(pool.map(lambda t: f.fetch(t, refresh), targets))
    report_path = cache / "fetch-report.json"
    merged: dict[str, Any] = {}
    if report_path.is_file():
        try:
            merged = json.loads(report_path.read_text())
        except ValueError:
            merged = {}
    for r in rows:
        merged[r["id"]] = r
    write_json(report_path, merged)
    return rows


def count_summary(rows: list[dict[str, Any]]) -> dict[str, Any]:
    by: dict[str, dict[str, int]] = {}
    fails: dict[str, int] = {}
    for r in rows:
        k = by.setdefault(r["kind"], {"ok": 0, "failed": 0, "skipped": 0})
        k["ok" if r["ok"] else "failed"] += 1
        k["skipped"] += 1 if r.get("skipped") else 0
        if not r["ok"]:
            c = classify_failure(r)
            fails[c] = fails.get(c, 0) + 1
    return {"by_kind": by, "failures": fails}
