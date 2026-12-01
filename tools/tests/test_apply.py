from pathlib import Path

from bkdoc import apply, catalog, cli

SRC = """# header comment
- id: S0001
  title: "Repo"
  kind: code
  chips: [bk4819]
  url: https://github.com/o/r
  status: candidate
  # keep me
  notes: "n"
"""


def write(tmp_path: Path, patch: str) -> tuple[Path, Path]:
    cat = tmp_path / "c.yaml"
    cat.write_text(SRC)
    pf = tmp_path / "p.yaml"
    pf.write_text(patch)
    return cat, pf


def test_set_canonical_order_and_comments(tmp_path):
    cat, pf = write(
        tmp_path, "- {id: S0001, set: {commit: %s, license: MIT, lang: en}}\n" % ("a" * 40)
    )
    code, _ = apply.run(cat, pf)
    assert code == 0
    text = cat.read_text()
    assert "# header comment" in text
    assert "# keep me" in text
    keys = [
        ln.split(":")[0].strip() for ln in text.splitlines() if ln.startswith("  ") and ":" in ln
    ]
    assert keys.index("url") < keys.index("commit") < keys.index("license") < keys.index("status")
    assert keys.index("lang") < keys.index("status")


def test_unset_and_dry_run(tmp_path):
    cat, pf = write(tmp_path, "- {id: S0001, unset: [notes]}\n")
    code, out = apply.run(cat, pf, dry_run=True)
    assert code == 0 and "dry run" in out[-1]
    assert "notes" in cat.read_text()
    apply.run(cat, pf)
    assert "notes" not in cat.read_text()


def test_new_and_duplicate_url(tmp_path):
    patch = """
- new: {title: New, kind: web, chips: [bk4819], url: "https://example.com/x/"}
- new: {title: Dup, kind: code, chips: [bk4819], url: "http://www.github.com/o/r/"}
"""
    cat, pf = write(tmp_path, patch)
    code, out = apply.run(cat, pf)
    assert code == 0
    assert "https://example.com/x/ -> S0002" in out
    assert "http://www.github.com/o/r/ -> S0001" in out
    data = catalog.load(cat)
    assert [e["id"] for e in data] == ["S0001", "S0002"]
    assert list(data[1])[:5] == ["id", "title", "kind", "chips", "url"]
    assert catalog.validate(data) == []


def test_invalid_refuses_write(tmp_path):
    cat, pf = write(tmp_path, "- {id: S0001, set: {kind: bogus}}\n")
    code, out = apply.run(cat, pf)
    assert code == 1 and any("kind" in line for line in out)
    assert cat.read_text() == SRC


def test_cli_apply(tmp_path, capsys):
    cat, pf = write(tmp_path, "- {id: S0001, set: {lang: en}}\n")
    assert cli.main(["--catalog", str(cat), "catalog-apply", str(pf), "--dry-run"]) == 0


def test_url_refs_in_new_and_set(tmp_path):
    patch = """
- new: {title: Child, kind: web, chips: [bk4819], url: "https://example.com/c", parent_url: "https://example.com/p"}
- new: {title: Parent, kind: web, chips: [bk4819], url: "https://example.com/p"}
- {id: S0001, set: {status: duplicate, duplicate_of_url: "https://example.com/p"}}
- {url: "http://www.github.com/o/r/", set: {lang: en}}
"""
    cat, pf = write(tmp_path, patch)
    code, out = apply.run(cat, pf)
    assert code == 0, out
    data = {e["id"]: e for e in catalog.load(cat)}
    assert data["S0002"]["parent"] == "S0003"
    assert data["S0001"]["duplicate_of"] == "S0003"
    assert data["S0001"]["lang"] == "en"
    assert "parent_url" not in data["S0002"]


def test_unresolvable_url_refs(tmp_path):
    patch = """
- {id: S0001, set: {parent_url: "https://nope.example/"}}
- {url: "https://nope2.example/", set: {lang: en}}
"""
    cat, pf = write(tmp_path, patch)
    for dry in (False, True):
        code, out = apply.run(cat, pf, dry_run=dry)
        assert code == 1
        assert any("nope.example" in line for line in out)
        assert any("nope2.example" in line for line in out)
        assert cat.read_text() == SRC


def test_dry_run_validates_url_refs(tmp_path):
    cat, pf = write(tmp_path, '- {id: S0001, set: {parent_url: "https://github.com/o/r"}}\n')
    code, out = apply.run(cat, pf, dry_run=True)
    assert code == 1 and any("invalid" in line for line in out)
    assert cat.read_text() == SRC
