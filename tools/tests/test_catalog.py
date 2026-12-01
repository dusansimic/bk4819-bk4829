import copy
from pathlib import Path

import pytest

from bkdoc import catalog, cli, wayback

SHA1 = "a" * 40
SHA256 = "b" * 64

BASE = [
    {
        "id": "S0001",
        "title": "Repo",
        "kind": "code",
        "chips": ["bk4819"],
        "url": "https://github.com/o/r",
        "status": "candidate",
    },
    {
        "id": "S0002",
        "title": "Doc",
        "kind": "pdf",
        "chips": ["bk4819", "bk4829"],
        "url": "https://example.com/a.pdf",
        "status": "candidate",
    },
]


def data():
    return copy.deepcopy(BASE)


def test_valid():
    assert catalog.validate(data()) == []


@pytest.mark.parametrize(
    ("mutate", "needle"),
    [
        (lambda d: d[0].update(id="X1"), "id must match"),
        (lambda d: d[1].update(id="S0001"), "duplicate id"),
        (lambda d: d[1].update(url="https://github.com/o/r/"), "url duplicates"),
        (lambda d: d[0].update(chips=[]), "chips"),
        (lambda d: d[0].update(kind="zip"), "kind"),
        (lambda d: d[0].update(status="duplicate"), "duplicate_of is required"),
        (lambda d: d[0].update(status="duplicate", duplicate_of="S0099"), "unknown id"),
        (lambda d: d[0].update(parent="S0099"), "parent references unknown"),
        (lambda d: d[1].update(files=["a"]), "files is only allowed"),
        (lambda d: d[0].update(commit="xyz"), "commit must be"),
    ],
)
def test_invalid(mutate, needle):
    d = data()
    mutate(d)
    assert any(needle in e for e in catalog.validate(d))


def test_strict():
    d = data()
    d[0]["status"] = "read"
    d[1]["status"] = "canonical"
    errs = catalog.validate(d, strict=True)
    assert any(e.startswith("S0001") and "commit" in e for e in errs)
    assert any(e.startswith("S0002") and "sha256" in e for e in errs)
    d[0]["commit"], d[1]["sha256"] = SHA1, SHA256
    assert catalog.validate(d, strict=True) == []
    assert catalog.validate(data(), strict=True) == []


def write_catalog(path: Path):
    path.write_text(
        "# top comment\n"
        "- id: S0001\n"
        '  title: "Repo"  # inline\n'
        "  kind: code\n"
        "  chips: [bk4819]\n"
        "  url: https://github.com/o/r\n"
        f"  commit: {SHA1}\n"
        "  status: candidate\n"
        "  wayback: null\n"
        "\n"
        "- id: S0002\n"
        '  title: "Page"\n'
        "  kind: web\n"
        "  chips: [bk4819]\n"
        "  url: https://Example.com/page/\n"
        "  status: candidate\n",
        encoding="utf-8",
    )


def test_wayback_import_roundtrip(tmp_path):
    cat = tmp_path / "c.yaml"
    write_catalog(cat)
    pairs = tmp_path / "p.txt"
    pairs.write_text(
        "https://example.com/page\thttps://web.archive.org/web/2026/https://example.com/page\n"
        f"https://github.com/o/r/tree/{SHA1} -> https://web.archive.org/web/2026/https://github.com/o/r/tree/{SHA1}\n"
        "https://nowhere.example/x https://web.archive.org/web/2026/x\n",
        encoding="utf-8",
    )
    updated, unmatched = wayback.import_file(cat, pairs)
    assert updated == 2
    assert unmatched == ["https://nowhere.example/x"]
    text = cat.read_text(encoding="utf-8")
    assert "# top comment" in text and "# inline" in text
    assert text.index("S0001") < text.index("S0002")
    assert catalog.validate(catalog.load(cat)) == []
    loaded = catalog.load(cat)
    assert loaded[1]["wayback"].startswith("https://web.archive.org/")


def test_parse_pairs_csv_and_whitespace():
    text = "original,archived\nhttp://a.example/x,https://web.archive.org/1\nhttp://b.example/y https://web.archive.org/2\n"
    assert wayback.parse_pairs(text) == [
        ("http://a.example/x", "https://web.archive.org/1"),
        ("http://b.example/y", "https://web.archive.org/2"),
    ]


def test_todo_and_cli(tmp_path, monkeypatch, capsys):
    cat = tmp_path / "c.yaml"
    write_catalog(cat)
    out = tmp_path / "todo.txt"
    assert cli.main(["--catalog", str(cat), "wayback-todo", "--output", str(out)]) == 0
    lines = out.read_text().splitlines()
    assert lines == [
        "https://github.com/o/r",
        f"https://github.com/o/r/tree/{SHA1}",
        "https://Example.com/page/",
    ]
    assert cli.main(["--catalog", str(cat), "catalog-check"]) == 0
    assert "2 entries" in capsys.readouterr().out
