import json
from pathlib import Path

from bkdoc import dedup, dedup_code, dedup_docs

DRIVER = """\
#include "bk4819.h"
/* write a register */
void BK4819_WriteRegister(uint8_t Reg, uint16_t Data)
{
    // bit-bang
    GPIO_Clear(0x1); /* x */
    SPI_Write(Reg, Data);
}

uint16_t BK4819_ReadRegister(uint8_t Reg)
{
    return SPI_Read(Reg);
}

static const char *s = "} not a brace {";

void BK4819_SetAGC(bool on)
{
    if (on) {
        BK4819_WriteRegister(BK4819_REG_7E, 0x1234);
    }
    BK4819_WriteRegister(0x13, 0);
}
"""


def test_strip_comments_keeps_strings():
    out = dedup_code.strip_comments('a = "//x"; // c\n/* d */ b', ".c")
    assert '"//x"' in out and "// c" not in out and "/* d */" not in out


def test_normalized_hash_ignores_comments_and_whitespace():
    a = dedup_code.normalize_text("int  x;  // hi\n\n", ".c")
    b = dedup_code.normalize_text("int x; /* other */", ".c")
    assert dedup_code.norm_hash(a) == dedup_code.norm_hash(b)
    c = dedup_code.normalize_text("int y;", ".c")
    assert dedup_code.norm_hash(a) != dedup_code.norm_hash(c)


def test_extract_c_functions():
    funcs = dedup_code.extract_c_functions(DRIVER)
    assert set(funcs) == {"BK4819_WriteRegister", "BK4819_ReadRegister", "BK4819_SetAGC"}
    changed = DRIVER.replace("SPI_Read(Reg)", "SPI_Read(Reg) & 0xFFFF")
    funcs2 = dedup_code.extract_c_functions(changed)
    assert funcs2["BK4819_ReadRegister"] != funcs["BK4819_ReadRegister"]
    assert funcs2["BK4819_SetAGC"] == funcs["BK4819_SetAGC"]


def test_extract_c_functions_namespace_and_struct():
    src = 'extern "C" {\nstruct S { int a; };\nint f(int a) { return a; }\n}\nint g[2] = {1, 2};\n'
    assert set(dedup_code.extract_c_functions(src)) == {"f"}


def test_extract_segment_functions():
    src = "def a(x):\n    return 1\n\ndef b():\n    pass\n"
    assert set(dedup_code.extract_functions(src, ".py")) == {"a", "b"}


def test_registers_touched():
    assert dedup_code.registers_touched(DRIVER) == {"7E", "13"}
    assert dedup_code.registers_touched("self.write_reg(0x3, 1); x = read_register(REG_0c)") == {
        "03",
        "0C",
    }


def test_classify_file():
    funcs = dedup_code.extract_c_functions(DRIVER)
    assert dedup_code.classify_file("driver/bk4819.c", DRIVER, funcs) == "driver"
    regs = "\n".join(f"#define BK4819_REG_{i:02X} 0x{i:02X}" for i in range(10))
    assert dedup_code.classify_file("driver/bk4819-regs.h", regs, {}) == "regs"
    assert dedup_code.classify_file("app/x.c", "BK4819_SetAGC(1);", {"main": "h"}) == "user"
    assert dedup_code.classify_file("README.md", "BK4819", {}) == "doc"


def test_is_root_name():
    assert dedup_code.is_root_name("DualTachyon/uv-k5-firmware")
    assert dedup_code.is_root_name("fagci/anything")
    assert not dedup_code.is_root_name("someone/uv-k5-firmware-custom")


def _repo(funcs, regs, files):
    return {
        "functions": funcs,
        "registers": regs,
        "files": [{"path": p, "cls": "user", "norm_sha256": h} for p, h in files],
    }


def test_diff_and_score():
    ref = _repo({"a": "1", "b": "2", "c": "3"}, ["01"], [("x.c", "h1"), ("y.c", "h2")])
    new = _repo(
        {"a": "1", "b": "X", "d": "4"}, ["01", "02"], [("x.c", "h1"), ("y.c", "h9"), ("z.c", "h3")]
    )
    d = dedup_code.diff_repos(new, ref)
    assert d.functions_added == ["d"] and d.functions_removed == ["c"]
    assert d.functions_changed == ["b"] and d.novel_registers == ["02"]
    assert d.files_new == ["z.c"] and d.files_changed == ["y.c"]
    assert d.score == 4  # d + b + 02 + z.c
    assert dedup_code.diff_repos(ref, ref).score == 0


def test_similarity_helpers():
    assert dedup_code.text_ratio("abc", "abc") == 1.0
    assert dedup_code.text_ratio("", "abc") == 0.0
    a, b = dedup_code.line_set("x\ny\nz"), dedup_code.line_set("y\nz\nw")
    assert dedup_code.jaccard(a, b) == 0.5
    texts = {"a": "hello world " * 20, "b": "hello world " * 20 + "x"}
    r = dedup_code.compute_pair_ratios([("a", "b")], texts, workers=1)
    assert r[("a", "b")] > 0.95


def test_analyze_tree(tmp_path: Path):
    repo = tmp_path / "r"
    (repo / "driver").mkdir(parents=True)
    (repo / ".git").mkdir()
    (repo / ".git" / "bk4819.c").write_text(DRIVER)
    (repo / "driver" / "bk4819.c").write_text(DRIVER)
    (repo / "driver" / "other.c").write_text("int unrelated(void) { return 0; }\n")
    (repo / "app.c").write_text("void f(void) { BK4819_SetAGC(1); }\n")
    (repo / "docs.pdf").write_bytes(b"%PDF-1.4 fake")
    (repo / "link.c").symlink_to(repo / "driver" / "bk4819.c")
    res = dedup_code.analyze_tree(str(repo))
    paths = {f["path"]: f["cls"] for f in res["files"]}
    assert paths == {"driver/bk4819.c": "driver", "app.c": "user"}  # no .git, no symlink
    assert res["driver_fingerprint"] and res["chip"] == "bk4819"
    assert set(res["registers"]) == {"13", "7E"}
    assert len(res["binary_docs"]) == 1


def test_resolve_parents():
    recs = {
        "S1": {"full_name": "a/x", "kind": "repo", "api_parent": None, "catalog_parent": None},
        "f1": {"full_name": "b/x", "kind": "fork", "api_parent": "a/x", "catalog_parent": None},
        "f2": {"full_name": "c/x", "kind": "fork", "api_parent": "b/x", "catalog_parent": "S1"},
        "f3": {"full_name": "d/x", "kind": "fork", "api_parent": "zz/x", "catalog_parent": None},
        "S9": {"full_name": "a/x", "kind": "file", "api_parent": None, "catalog_parent": None},
    }
    dedup.resolve_parents(recs)
    assert recs["f1"]["parent"] == "S1" and recs["f2"]["parent"] == "f1"
    assert recs["f3"]["parent"] is None and recs["f3"]["parent_external"] == "zz/x"


def test_doc_helpers():
    assert dedup_docs.version_tokens("DS-BK4829-E01 V1.1 20201218", "", "x.pdf")[:3] == [
        "DS-BK4829-E01",
        "V1.1",
        "20201218",
    ]
    assert dedup_docs.first_line("\n  \n BK4819 Datasheet \nmore") == "BK4819 Datasheet"
    assert dedup_docs.components(5, [(0, 1), (1, 2), (3, 4)]) == [[0, 1, 2], [3, 4]]
    base = "bk4819 datasheet register description " * 50
    pairs = dedup_docs.near_pairs([base, base + "extra", "completely different words here"], 90, 1)
    assert [(i, j) for i, j, _ in pairs] == [(0, 1)]
    assert dedup_docs.text_hash("short") is None


def test_web_report(tmp_path: Path):
    web = tmp_path / "web"
    web.mkdir()
    body = "BK4819 REG_30 register notes " * 40

    def add(i, url, text, flags=()):
        (web / f"{i}.meta.json").write_text(
            json.dumps({"ok": True, "url": url, "final_url": url, "flags": list(flags),
                        "text_chars": len(text), "title": i})
        )  # fmt: skip
        (web / f"{i}.txt").write_text(text)

    add("S1", "https://www.example.com/a/", body)
    add("S2", "http://example.com/a", body + "!")
    add("S3", "https://example.com/c", "Just a moment", ["captcha_or_challenge"])
    rep = dedup_docs.build_web_report(tmp_path, {}, 1)
    assert [g["ids"] for g in rep["url_groups"]] == [["S1", "S2"]]
    assert [g["ids"] for g in rep["near_groups"]] == [["S1", "S2"]]
    p = {x["id"]: x for x in rep["pages"]}
    assert p["S1"]["chip_mentions"] == 40 and p["S1"]["reg_mentions"] == 40
    assert p["S3"]["captcha"] and rep["counts"]["compared_for_text_dups"] == 2
