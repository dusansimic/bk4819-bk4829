import json
from pathlib import Path

from bkdoc import cite_check, cli, docscan, golden, reg_index, sources_md, status_table

SHA = "a" * 40


def ent(i, kind="code", status="canonical", **kw):
    e = {"id": i, "title": f"T {i}", "kind": kind, "chips": ["bk4819"],
         "url": f"https://github.com/o/r{i}", "status": status}  # fmt: skip
    e.update(kw)
    return e


def cat_file(tmp_path, entries):
    from bkdoc import catalog

    p = tmp_path / "cat.yaml"
    catalog.save(p, entries)
    return p


ENTRIES = [
    ent("S0001", commit=SHA, wayback="https://web.archive.org/x"),
    ent("S0002", status="duplicate", duplicate_of="S0001"),
    ent("S0003", kind="pdf", url="https://x.org/a.pdf"),
    ent("S0004", status="irrelevant"),
    ent("S0005", status="candidate"),
]


def test_sources_md(tmp_path):
    text = sources_md.render(ENTRIES)
    assert f"https://github.com/o/rS0001/tree/{SHA}" in text
    assert "([archived](<https://web.archive.org/x>))" in text
    assert "dup of S0001" in text
    assert "S0004" not in text and "S0005" not in text
    assert text.index("## code") < text.index("## pdf")
    assert text == sources_md.render(list(reversed(ENTRIES)))


def test_count_tags():
    t = "| a | DS |\n| b | MULTI | x |\nfact. SINGLE\n```\nDS\n```\nDS in the middle\n"
    c = docscan.count_tags(t)
    assert (c["DS"], c["MULTI"], c["SINGLE"]) == (1, 1, 1)


def test_parse_citations_multi():
    t = "x [S0001 a.c#L3, S0086 b.c#L9] and `[S0009]` and [S0003 p.2]\n"
    got = cite_check.parse_citations(t)
    assert [(g[1], g[2]) for g in got] == [
        ("S0001", "a.c#L3"), ("S0086", "b.c#L9"), ("S0003", "p.2")
    ]  # fmt: skip


def test_cite_check(tmp_path):
    root = tmp_path
    code = root / ".cache/code/S0001"
    code.mkdir(parents=True)
    (code / "a.c").write_text("1\n2\n3\n")
    pdf = root / ".cache/pdf"
    pdf.mkdir()
    (pdf / "S0003.pdf.txt").write_text("p1\fp2\fp3")
    (root / ".cache/index.tsv").write_text(
        "id\tkind\tchips\tstatus\tlocal_path\tcommit\turl\ttitle\n"
        "S0001\tcode\tbk4819\tcanonical\t.cache/code/S0001\t\tu\tt\n"
        "S0003\tpdf\tbk4819\tcanonical\t.cache/pdf/S0003.pdf\t\tu\tt\n"
    )
    docs = root / "docs"
    docs.mkdir()
    (docs / "p.md").write_text(
        "ok [S0001 a.c#L1-L3] bad [S0001 a.c#L2-L9] [S0001 nope.c#L1] [S0099]\n"
        "[S0002] [S0004] [S0005] [S0003 p.3] [S0003 p.4]\n"
        "```\n[S0777]\n```\n"
    )
    rep = cite_check.run([docs], ENTRIES, root / ".cache/index.tsv", root)
    msgs = "\n".join(rep.errors)
    assert "out of range" in msgs and "not found: nope.c" in msgs
    assert "unknown source S0099" in msgs and "S0004 has status irrelevant" in msgs
    assert "S0005 has status candidate" in msgs and "p.4 beyond page count 3" in msgs
    assert "p.3" not in msgs and "S0777" not in msgs
    assert len(rep.errors) == 6
    assert any("duplicate" in w for w in rep.warnings)


def test_cite_check_no_index(tmp_path):
    (tmp_path / "a.md").write_text("[S0001 a.c#L9]\n")
    rep = cite_check.run([tmp_path], ENTRIES, tmp_path / "none.tsv", tmp_path)
    assert not rep.errors and rep.infos


def test_cite_cli_exit(tmp_path, monkeypatch):
    monkeypatch.chdir(tmp_path)
    cat = cat_file(tmp_path, ENTRIES)
    (tmp_path / "a.md").write_text("[S0002] fact DS\n")
    argv = ["--catalog", str(cat), "cite-check", "a.md"]
    assert cli.main(argv) == 0
    assert cli.main([*argv, "--strict"]) == 1
    (tmp_path / "a.md").write_text("[S0099]\n")
    assert cli.main(argv) == 1


GOOD = """
text
```yaml golden
- name: b
  op: set_frequency
  args: {hz: 1}
  writes:
    - [0x38, 0x3A70]
  confidence: MULTI
  sources: ["S0001 x"]
- name: a
  op: o
  args: {}
  writes: []
  reads: [[0x10, 1]]
  result: 5
  order_matters: false
  confidence: DS
  sources: []
```
"""


def make_docs(tmp_path, body):
    d = tmp_path / "docs/bk4819/sequences"
    d.mkdir(parents=True)
    (d / "s.md").write_text(body)
    return tmp_path / "docs"


def test_golden_ok(tmp_path):
    docs = make_docs(tmp_path, GOOD)
    out = tmp_path / "out"
    code, _ = golden.run(docs, out)
    assert code == 0
    data = json.loads((out / "bk4819.json").read_text())
    assert [v["name"] for v in data["vectors"]] == ["a", "b"]
    b = data["vectors"][1]
    assert b["order_matters"] is True and b["reads"] == [] and b["line"] == 3
    assert b["writes"] == [[0x38, 0x3A70]]
    assert json.loads((out / "bk4829.json").read_text())["vectors"] == []


def test_golden_invalid(tmp_path):
    bad = GOOD.replace("0x3A70", "0x1FFFF").replace("name: a", "name: b").replace("DS", "XX")
    docs = make_docs(tmp_path, bad)
    code, errs = golden.run(docs, tmp_path / "out")
    assert code == 1
    text = "\n".join(errs)
    assert "s.md:3" in text and "writes" in text and "confidence" in text
    assert not (tmp_path / "out").exists()


def test_golden_bad_yaml_and_dup(tmp_path):
    docs = make_docs(tmp_path, "```yaml golden\n- [unclosed\n```\n")
    code, errs = golden.run(docs, tmp_path / "out")
    assert code == 1 and "invalid YAML" in errs[0]


def reg_page(d: Path, n: int, vendor: bool):
    (d / f"REG_{n:02X}.md").write_text(
        f"---\nreg: 0x{n:02X}\nchip: x\nname: N{n:02X}\naccess: RW\nreset: 0x0000\n"
        f"documented_by_vendor: {str(vendor).lower()}\n---\n# x\n"
    )


def test_reg_index(tmp_path):
    for chip in ("bk4819", "bk4829"):
        (tmp_path / chip / "registers").mkdir(parents=True)
    reg_page(tmp_path / "bk4819/registers", 0x38, True)
    reg_page(tmp_path / "bk4819/registers", 0x10, False)
    reg_page(tmp_path / "bk4829/registers", 0x38, True)
    (tmp_path / "bk4829/registers/README.md").write_text("hand written")
    msgs, _ = reg_index.run(tmp_path)
    t = (tmp_path / "bk4819/registers/README.md").read_text()
    assert reg_index.MARKER in t
    assert t.index("0x10") < t.index("0x38")
    assert "| 0x38 | N38 | RW | 0x0000 | yes | [REG_38](REG_38.md) |" in t
    assert (tmp_path / "bk4829/registers/README.md").read_text() == "hand written"
    assert reg_index.MARKER in (tmp_path / "bk4829/registers/INDEX.md").read_text()
    reg_index.run(tmp_path)  # idempotent: regenerates own README
    assert not (tmp_path / "bk4819/registers/INDEX.md").exists()


def test_status_table(tmp_path):
    (tmp_path / "bk4819/registers").mkdir(parents=True)
    reg_page(tmp_path / "bk4819/registers", 1, True)
    reg_page(tmp_path / "bk4819/registers", 2, False)
    (tmp_path / "f.md").write_text("| a | DS |\nthing SINGLE\n")
    table = status_table.render(ENTRIES, tmp_path)
    assert "| bk4819 | 1 | 2 |" in table
    assert "| 1 | 0 | 1 | 0 | 0 | 0 |" in table
    new = status_table.replace_block("a\n<!-- status:start -->\nold\n<!-- status:end -->\nb", table)
    assert new and "old" not in new and new.startswith("a\n<!-- status:start -->\n")
    assert status_table.replace_block("no markers", table) is None


def test_status_cli_no_markers(tmp_path, monkeypatch, capsys):
    monkeypatch.chdir(tmp_path)
    cat = cat_file(tmp_path, ENTRIES)
    (tmp_path / "R.md").write_text("x")
    assert cli.main(["--catalog", str(cat), "status-table", "--docs", "d", "--write", "R.md"]) == 0
    assert (tmp_path / "R.md").read_text() == "x"
    assert "markers not found" in capsys.readouterr().err


def test_count_tags_with_conflict_link():
    from bkdoc import docscan

    text = (
        "| 1 | x | CONFLICT ([C010](../conflicts.md#c010)) |\n"
        "Some claim. CONFLICT ([C002](c.md#c002))\n"
    )
    assert docscan.count_tags(text)["CONFLICT"] == 2
