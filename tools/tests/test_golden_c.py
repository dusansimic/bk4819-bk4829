from bkdoc import golden_c


def test_render_basic():
    vec = {
        "name": "v1",
        "op": "set_frequency",
        "args": {"hz": 145500000, "mode": "fm", "words": [1, 2], "on": True},
        "writes": [[0x38, 0x3A70], [0x39, 0x00DD]],
        "reads": [],
        "result": {"a": 1},
        "order_matters": True,
        "confidence": "MULTI",
        "delays_ms": [[1, 5]],
        "file": "docs/x.md",
        "line": 3,
    }
    out = golden_c.render("bk4819", [vec])
    assert "bk4819_golden_count = 1" in out
    assert "{0x38, 0x3A70}" in out
    assert "GV_LIST" in out and "GV_MAP" in out and "GV_STR" in out
    assert "{1u, 5u}" in out
