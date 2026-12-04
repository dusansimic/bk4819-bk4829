# BK4819 / BK4829 documentation and reference drivers

Open documentation of the Beken **BK4819** and **BK4829** half-duplex RF transceiver chips,
found in the Quansheng UV-K5 / K6 / K1 / K5 V3, Radtel RT-890 / RT-950 Pro and many other
low-cost radios, plus clean-room C99 reference drivers for both chips.

Everything here is collected from public sources: Beken datasheets and register tables that are
available online, open-source firmware, reverse-engineering notes, forum threads and
schematics. Every fact is cited to its source and tagged with a confidence level.

## Contents

| Path | Contents |
|---|---|
| [`docs/index.md`](docs/index.md) | Knowledge base entry point |
| [`docs/bk4819/`](docs/bk4819/), [`docs/bk4829/`](docs/bk4829/) | Register pages, feature pages, sequences with golden vectors |
| [`docs/bk4829/diff-vs-bk4819.md`](docs/bk4829/diff-vs-bk4819.md) | How the BK4829 differs from the BK4819 |
| [`docs/common/`](docs/common/) | Serial bus, frequency synthesis, power/reset, hardware integration |
| [`docs/conflicts.md`](docs/conflicts.md) | Places where sources disagree, and which option the drivers follow |
| [`docs/quirks.md`](docs/quirks.md), [`docs/radios.md`](docs/radios.md) | Undocumented behaviour; radios and boards using the chips |
| [`docs/sources.md`](docs/sources.md) | All sources (links only), generated from [`sources/catalog.yaml`](sources/catalog.yaml) |
| [`reference/`](reference/) | Clean-room C99 drivers: [design](reference/DESIGN.md), [provenance](reference/PROVENANCE.md), [MCU notes](reference/MCU-NOTES.md), [implementation comparison](reference/comparison.md) |
| [`sources/reports/`](sources/reports/) | Discovery, dedup, lineage, audits, Wayback to-do list |
| [`tools/`](tools/) | `bkdoc` Python CLI used to maintain the catalog and check the docs |

## Status

<!-- status:start -->
**Sources**

| kind | candidate | canonical | duplicate | irrelevant | read | total |
|---|---|---|---|---|---|---|
| code | 0 | 0 | 91 | 82 | 98 | 271 |
| forum | 0 | 1 | 3 | 41 | 19 | 64 |
| image | 0 | 0 | 0 | 1 | 2 | 3 |
| pdf | 3 | 0 | 72 | 12 | 22 | 109 |
| video | 0 | 0 | 0 | 1 | 0 | 1 |
| web | 0 | 2 | 6 | 78 | 12 | 98 |

**Registers**

| chip | documented by vendor | pages |
|---|---|---|
| bk4819 | 87 | 106 |
| bk4829 | 89 | 120 |

**Confidence tags**

| DS | MULTI | SINGLE | INFER | CONFLICT | NOVEL |
|---|---|---|---|---|---|
| 1348 | 609 | 1051 | 75 | 74 | 0 |

**Driver API doc comments by confidence**

| chip | DS | MULTI | SINGLE | INFER | CONFLICT | NOVEL |
|---|---|---|---|---|---|---|
| bk4819 | 50 | 71 | 44 | 2 | 0 | 1 |
| bk4829 | 72 | 56 | 15 | 1 | 0 | 4 |
<!-- status:end -->

| Phase | Description | Status |
|---|---|---|
| 0 | Repository bootstrap, catalog schema, tooling | done |
| 1 | Source discovery | done |
| 2 | Skim, deduplicate, pin versions | done |
| 3 | Knowledge base in `docs/` | done |
| 4 | Clean-room reference drivers in `reference/` | done |
| 5 | Citation, clean-room and copy audits | done |
| 6 | Wayback Machine snapshots of all sources | partial (113 of 428), see [#1](https://github.com/dusansimic/bk4819-bk4829/issues/1) |
| 7 | Import Wayback links into the catalog | partial, see [#1](https://github.com/dusansimic/bk4819-bk4829/issues/1) |

## Reference drivers

- `reference/include/bk48xx_hal.h`: the only hardware dependency. Provide either pin callbacks
  (bit-bang SCN / SCL / SDA plus `delay_us`) or one transaction callback (`xfer`) for hardware
  SPI, DMA or simulators.
- `reference/src/bk4819.c`, `reference/src/bk4829.c`: one driver per chip, no heap, no globals,
  no floating point. Builds warning-free with `-std=c99 -Wall -Wextra -Werror -pedantic` on the
  host and for Cortex-M0+ (`arm-none-eabi-gcc -Os`).
- Tests replay the golden vectors from `docs/*/sequences/` against a mock bus. Vectors the
  drivers deliberately do not reproduce (variants of other firmwares, conflicts resolved the
  other way) are listed with reasons in `reference/tests/test_golden_*.c`.

### Clean-room process

Source code from other projects was read only as behavioural evidence. One group of workers
wrote facts with citations into `docs/` (no code); a separate group wrote the drivers from
`docs/` alone, without access to any third-party code. `reference/PROVENANCE.md` maps every
public function to the knowledge-base pages it was built from. The
[similarity audit](sources/reports/clean-room-audit.md) compares the drivers with all cached
third-party chip drivers, and the [copy audit](sources/reports/copy-audit.md) checks that no
third-party file is committed.

## Link-only policy

No third-party files (PDFs, source code, page dumps) are committed. Sources are referenced by
URL, with commit SHA (code) or SHA-256 (documents) to identify the exact version. Vendor
documents that circulate online are linked, never copied. Wayback Machine snapshots are
added to the catalog as `wayback:` fields and shown as "archived" links in
[`docs/sources.md`](docs/sources.md). The full URL list is in
[`sources/reports/wayback-todo.txt`](sources/reports/wayback-todo.txt); URLs still without a
snapshot are tracked in [#1](https://github.com/dusansimic/bk4819-bk4829/issues/1).

## Licenses

- `docs/` and `sources/`: CC-BY-4.0 (`LICENSES/CC-BY-4.0.txt`)
- `reference/` and `tools/`: BSD-2-Clause (`LICENSE`)

## Development setup

Tools are managed by [mise](https://mise.jdx.dev); Python dependencies by uv.

```sh
mise install
```

Pinned in `mise.toml`: python, uv, cmake, ninja, Arm GNU Toolchain `arm-none-eabi-gcc` (via the
`vfox:jdx/vfox-gcc-arm-none-eabi` plugin), clang-format and clang-tidy (conda-forge). A host C
compiler (gcc) is needed, e.g. `sudo dnf install gcc` on Fedora.

### Tasks

| Task | Purpose |
|---|---|
| `mise run ref:build` / `ref:test` | Build the drivers and run host tests (CTest) |
| `mise run ref:arm-check` | Cross-compile for Cortex-M0+ and print sizes |
| `mise run ref:golden` | Regenerate golden vectors (`reference/tests/golden/`) from `docs/` |
| `mise run lint` | ruff on `tools/`, clang-format check on `reference/` |
| `mise run tools:test` | pytest for `tools/` |
| `mise run docs:cite-check` | Validate citations (ids, file/line and page ranges against `.cache/`) |
| `mise run docs:sources` / `docs:reg-index` / `docs:status` | Regenerate `docs/sources.md`, register indexes, the status table above |
| `mise run catalog:check [--strict]` / `catalog:apply <patch>` | Validate / patch `sources/catalog.yaml` |
| `mise run cache:fetch` / `dedup` | Fetch sources into the gitignored `.cache/`, write dedup evidence |
| `mise run audit:similarity` / `audit:copy` | Clean-room similarity audit, copy audit |
| `mise run wayback:todo` / `wayback:import <file>` | Write the URL list to archive; import archived URLs |

Pass extra options after `--`, e.g. `mise run docs:cite-check -- --strict`.
