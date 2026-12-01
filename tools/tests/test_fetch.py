import json

import httpx

from bkdoc import fetch


def _make_pdf() -> bytes:
    import io

    from pypdf import PdfWriter

    w = PdfWriter()
    w.add_blank_page(10, 10)
    buf = io.BytesIO()
    w.write(buf)
    return buf.getvalue()


MIN_PDF = _make_pdf()


def test_classify():
    c = fetch.classify
    assert c("https://github.com/o/r", "code").handler == "repo"
    assert c("https://gitee.com/o/r", "code").handler == "repo"
    p = c("https://github.com/o/r/blob/main/a/b.h", "code")
    assert (p.handler, p.ref, p.path) == ("file", "main", "a/b.h")
    assert fetch.raw_url(p) == "https://raw.githubusercontent.com/o/r/main/a/b.h"
    assert c("https://github.com/o/r/tree/main/docs", "code").handler == "tree"
    assert c("https://github.com/o/r/wiki/Page", "web").handler == "web"
    assert c("https://x.org/a.PDF", "web").handler == "pdf"
    assert c("https://x.org/a", "pdf").handler == "pdf"
    assert c("https://github.com/o/r/blob/main/a.pdf", "pdf").handler == "file"


def test_html_to_text():
    text, title = fetch.html_to_text(
        "<html><title>T</title><nav>menu</nav><script>x=1</script><p>Hello</p><div>World</div></html>"
    )
    assert title == "T"
    assert text == "Hello\nWorld"


def test_max_jobs_leaves_two_cores(monkeypatch):
    monkeypatch.setattr(fetch.os, "cpu_count", lambda: 12)
    assert fetch.max_jobs() == 10
    monkeypatch.setattr(fetch.os, "cpu_count", lambda: 2)
    assert fetch.max_jobs() == 1


def _fetcher(tmp_path, handler):
    f = fetch.Fetcher(tmp_path / ".cache")
    f._local.client = httpx.Client(transport=httpx.MockTransport(handler), follow_redirects=True)
    return f


def test_pdf_and_idempotent(tmp_path):
    calls = []

    def handler(req):
        calls.append(1)
        return httpx.Response(200, content=MIN_PDF, headers={"content-type": "application/pdf"})

    f = _fetcher(tmp_path, handler)
    t = fetch.Target("S0002", "https://example.com/a.pdf", "pdf")
    row = f.fetch(t)
    assert row["ok"] and row["sha"] == fetch.sha256_bytes(MIN_PDF)
    meta = json.loads((tmp_path / ".cache/pdf/S0002.meta.json").read_text())
    assert meta["pdf"]["pages"] == 1 and meta["flags"] == ["scanned_or_no_text"]
    assert f.fetch(t).get("skipped") and len(calls) == 1
    f.fetch(t, refresh=True)
    assert len(calls) == 2


def test_pdf_landing_page_saved_as_web(tmp_path):
    f = _fetcher(
        tmp_path,
        lambda r: httpx.Response(200, html="<p>captcha</p>", headers={"content-type": "text/html"}),
    )
    row = f.fetch(fetch.Target("S0003", "https://example.com/a.pdf", "pdf"))
    assert "not_pdf" in row["flags"]
    assert (tmp_path / ".cache/web/S0003.html").is_file()


def test_web_failure_is_recorded_and_retried(tmp_path):
    state = {"code": 404}

    def handler(req):
        return httpx.Response(state["code"], html="<p>" + "word " * 100 + "</p>")

    f = _fetcher(tmp_path, handler)
    t = fetch.Target("S0004", "https://example.com/p", "web")
    row = f.fetch(t)
    assert not row["ok"] and fetch.classify_failure(row) == "http_404"
    state["code"] = 200
    assert f.fetch(t)["ok"]
    rows = fetch.run([t], jobs=2, cache=tmp_path / ".cache", fetcher=f)
    assert rows[0]["skipped"]
    report = json.loads((tmp_path / ".cache/fetch-report.json").read_text())
    assert report["S0004"]["ok"]


def test_git_clone_local_flags(tmp_path, monkeypatch):
    seen = {}

    def fake_run(cmd, **kw):
        seen.setdefault("cmds", []).append(cmd)

        class R:
            returncode = 0
            stdout = "deadbeef" if "rev-parse" in cmd else "main"
            stderr = ""

        return R()

    monkeypatch.setattr(fetch.subprocess, "run", fake_run)
    res = fetch.git_clone("https://github.com/o/r", tmp_path / "x" / "repo")
    cmd = seen["cmds"][0]
    assert "core.hooksPath=/dev/null" in cmd and "--no-recurse-submodules" in cmd
    assert "--depth" in cmd and "--no-tags" in cmd
    assert res["branch"] == "main"


def test_fork_targets(tmp_path):
    p = tmp_path / "f.yaml"
    p.write_text("- {url: https://github.com/A/b, parent: x}\n- {url: https://github.com/A/b}\n")
    ts = fetch.fork_targets(p)
    assert [t.id for t in ts] == ["A__b"] and ts[0].fork


def test_http_get_response_is_readable():
    client = httpx.Client(
        transport=httpx.MockTransport(
            lambda r: httpx.Response(
                200, html="<p>héllo</p>", headers={"content-type": "text/html"}
            )
        )
    )
    resp, data = fetch.http_get("https://example.com/", client)
    assert resp.text == "<p>héllo</p>" and data == resp.content
