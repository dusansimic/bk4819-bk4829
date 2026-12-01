"""URL helpers."""

from urllib.parse import urlsplit, urlunsplit


def normalize(url: str) -> str:
    """Normalize a URL for comparison (scheme, www, case of host, fragment, trailing slash)."""
    parts = urlsplit(url.strip())
    host = (parts.hostname or "").lower().removeprefix("www.")
    if parts.port:
        host = f"{host}:{parts.port}"
    path = parts.path.rstrip("/")
    return urlunsplit(("https", host, path, parts.query, ""))


def github_repo(url: str) -> tuple[str, str] | None:
    """Return (owner, repo) for a github.com repository URL, else None."""
    parts = urlsplit(url)
    if (parts.hostname or "").lower().removeprefix("www.") != "github.com":
        return None
    segs = [s for s in parts.path.split("/") if s]
    if len(segs) < 2:
        return None
    return segs[0], segs[1].removesuffix(".git")
