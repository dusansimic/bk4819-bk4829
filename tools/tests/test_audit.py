import subprocess
from pathlib import Path

from bkdoc import audit_copy, audit_sim

LOGIC = "\n".join(f"    x{i} = foo(a{i}, b) + {i} * (c >> {i % 5});" for i in range(40))
SRC = f"void f(int a) {{\n{LOGIC}\n}}\n"
TABLE = (
    "static const int t[] = {\n"
    + "\n".join(f"  {0x10 + i}, {i * 7}," for i in range(40))
    + "\n};\n"
)


def test_tokenize_normalises():
    t = audit_sim.tokenize('/* c */ int a = 0x10; // x\nb = 16u + "s";')
    assert t.exact == ["int", "a", "=", "16", ";", "b", "=", "16", "+", '"s"', ";"]
    assert t.structural[1] == "ID" and t.structural[0] == "int"
    assert t.lines[5] == 2


def test_is_data():
    assert audit_sim.is_data(["{", "1", ",", "2", "}", ";"])
    assert not audit_sim.is_data(["if", "(", "a", ")", "b", "=", "c", ";"])


def _fixture(tmp: Path, third: str) -> tuple[list[Path], list[dict], Path]:
    ref = tmp / "reference" / "src"
    ref.mkdir(parents=True)
    (ref / "a.c").write_text(third.replace("foo", "bar") if False else third)
    repo = tmp / ".cache" / "code" / "S0001" / "repo" / "driver"
    repo.mkdir(parents=True)
    (repo / "bk4819.c").write_text("// header\n" + third)
    (repo / "other.c").write_text("int unrelated;\n")
    index = tmp / "index.tsv"
    index.write_text(
        "id\tkind\tchips\tstatus\tlocal_path\tcommit\turl\ttitle\n"
        f"S0001\tcode\tbk4819\tread\t{tmp / '.cache/code/S0001'}\tc\tu\tt\n"
    )
    entries = [{"id": "S0001", "kind": "code", "status": "read", "files": ["driver/bk4819.c"]}]
    return [ref / "a.c"], entries, index


def test_similarity_code_run(tmp_path):
    refs, entries, index = _fixture(tmp_path, SRC)
    res = audit_sim.run(refs, entries, index, jobs=1)
    assert res.corpus_count == 1
    code = res.code_hits()
    assert code and max(r.length for r in code) > 100
    assert code[0].corpus.startswith("S0001:driver/bk4819.c")
    assert "a.c" in audit_sim.format_report(res)


def test_similarity_data_table_flagged(tmp_path):
    refs, entries, index = _fixture(tmp_path, TABLE)
    res = audit_sim.run(refs, entries, index, jobs=1)
    assert res.runs and not res.code_hits()


def test_similarity_identifier_rename_structural_only(tmp_path):
    refs, entries, index = _fixture(tmp_path, SRC)
    refs[0].write_text(SRC.replace("foo", "baz").replace("x", "y"))
    res = audit_sim.run(refs, entries, index, jobs=1)
    assert res.runs and all(r.mode == "structural" for r in res.runs)


def test_similarity_no_match(tmp_path):
    refs, entries, index = _fixture(tmp_path, SRC)
    refs[0].write_text("int main(void) { return 0; }\n")
    assert audit_sim.run(refs, entries, index, jobs=1).runs == []


def _git(cwd: Path, *a: str) -> None:
    subprocess.run(["git", "-C", str(cwd), *a], check=True, capture_output=True)


def test_copy_audit(tmp_path):
    _git(tmp_path, "init", "-q")
    (tmp_path / "ok.md").write_text("original\n")
    (tmp_path / "copied.txt").write_text("third party text\n")
    (tmp_path / "doc.pdf").write_bytes(b"%PDF-1")
    _git(tmp_path, "add", ".")
    cache = tmp_path / "cache"
    (cache / "web").mkdir(parents=True)
    (cache / "web" / "page.html").write_text("third party text\n")
    (cache / "files").mkdir()
    (cache / "files" / "x.bin").write_text("different\n")
    repo = cache / "code" / "S0001" / "repo"
    repo.mkdir(parents=True)
    (repo / "orig.c").write_text("original\n")
    index = tmp_path / "idx.tsv"
    index.write_text(
        "id\tkind\tchips\tstatus\tlocal_path\tcommit\turl\ttitle\n"
        f"S0001\tcode\tbk4819\tread\t{cache / 'code/S0001'}\tc\tu\tt\n"
    )
    rep = audit_copy.run(tmp_path, cache, index, trivial=0)
    pairs = {(a, Path(b).name) for a, b in rep.matches}
    assert pairs == {("copied.txt", "page.html"), ("ok.md", "orig.c")}
    assert rep.binaries == [("doc.pdf", 6)]
    assert "copied.txt" in audit_copy.format_report(rep)
