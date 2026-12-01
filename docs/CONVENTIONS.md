# Knowledge base conventions

Rules every page in `docs/` follows. The reference drivers in `reference/` are written
from these pages alone (clean-room), so pages must be precise and self-contained.

## Facts, not code

- Record facts: register fields, bit positions, values written, order of operations,
  timing, formulas, observed behaviour.
- Do not paste source code. The only code-like text allowed is a single register write
  per fact, written as `REG_38 = 0x1234` or `REG_30[15] = 1`, and formulas
  (`REG_38 = (f_Hz / 10) & 0xFFFF`).
- Describe algorithms in prose or numbered steps, not in any programming language.

## Citations

Every factual sentence or table row carries at least one citation, using ids from
[`sources/catalog.yaml`](../sources/catalog.yaml) (rendered list: [sources.md](sources.md)).

| Form | Meaning |
|---|---|
| `[S0466 p.12]` | page 12 of PDF source S0466 (1-based PDF page, not the printed page number) |
| `[S0003 driver/bk4819.c#L410]` | file and line (or `#L410-L420`) in code source S0003, at the commit pinned in the catalog |
| `[S0430]` | whole web page / forum thread / video |
| `[S0083 manual/12-squelch.md]` | file in a documentation repository |

Cite the **canonical** entry, not a duplicate. If two independent lineages agree, cite both.

## Confidence tags

Each fact (table row or paragraph) ends with one tag:

| Tag | Meaning |
|---|---|
| `DS` | Stated in a Beken document for that chip (datasheet, register table, TRM, application note) |
| `MULTI` | At least two independent implementations (different lineages, not forks of each other) agree |
| `SINGLE` | One implementation or one post |
| `INFER` | Inferred from behaviour, magic values or analogy; the reasoning is written next to it |
| `CONFLICT` | Sources disagree; see [conflicts.md](conflicts.md) |
| `NOVEL` | Not found in any source; our own derivation (used in `reference/` only, never invented in docs) |

Lineages (for `MULTI`): see [`sources/reports/lineage.md`](../sources/reports/lineage.md).
Everything descending from DualTachyon (OneOfEleven, egzumer, F4HWN, armel K1, ...) is ONE
lineage. Independent examples: gabizro/opensheng, agrif/uvk5-rust, nicsure nicFW, FerriteFW,
RT-890 OEFW, Kezii/rQuansheng, Hertzz58 RT-950, stock firmware reverse engineering.

## Register pages

Path: `docs/<chip>/registers/REG_XX.md` (`XX` = two upper-case hex digits).

```markdown
---
reg: 0x38
chip: bk4819
name: Frequency low word
access: RW          # RW | R | W | unknown
reset: 0x0000       # or unknown
documented_by_vendor: true
---

# REG_38: Frequency low word

One-paragraph summary with citations.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FREQ_LO | RW | 0x0000 | Low 16 bits of RF frequency in 10 Hz units | DS | [S0466 p.18] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x... | written when ... | MULTI | [S0001 ...], [S0086 ...] |

## Notes

Quirks, read-back behaviour, cross-links to feature pages.
```

## Feature pages

Path: `docs/<chip>/features/<topic>.md`. Sections: Summary, Registers involved (links to
register pages), Procedure (numbered steps, each with register writes and citations),
Formulas, Timing, Variants between implementations, Open questions.

BK4829 feature pages exist only where BK4829 differs; otherwise
[`docs/bk4829/diff-vs-bk4819.md`](bk4829/diff-vs-bk4819.md) states that the BK4819 page applies.

## Sequences and golden vectors

Path: `docs/<chip>/sequences/<topic>.md`. Prose description of the sequence, then one or
more fenced blocks tagged `yaml golden`, parsed by tests in `reference/tests/`:

````markdown
```yaml golden
- name: set_frequency_145_5MHz
  op: set_frequency            # driver operation, snake_case
  args: {hz: 145500000}
  writes:                       # ordered register writes the operation must produce
    - [0x38, 0x3A70]
    - [0x39, 0x00DD]
  reads: []                     # optional: [reg, value-returned-by-mock]
  result: null                  # optional: expected return value
  order_matters: true
  delays_ms: []                 # optional: [writes_done, ms] = wait ms after that many writes
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L380", "S0086 ..."]
  notes: "optional free text"
```
````

`mise run ref:golden` validates all blocks and writes `reference/tests/golden/<chip>.json`.
Vector names are unique per chip.

Golden vectors are facts derived from sources (values computed by an implementation or
stated in a document), never invented.

## Conflicts

Every `CONFLICT` row has an entry in [conflicts.md](conflicts.md): the claims, their sources,
which one the reference driver follows, and why.
