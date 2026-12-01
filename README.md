# BK4819 / BK4829 documentation and reference drivers

Open documentation of the Beken **BK4819** and **BK4829** RF transceiver chips (used in the Quansheng UV-K5 / K6 / K1 and other radios), plus clean-room C99 reference drivers.

## Navigation

| Path | Contents |
|---|---|
| [`docs/index.md`](docs/index.md) | Knowledge base entry point, citation and confidence conventions |
| `docs/common/`, `docs/bk4819/`, `docs/bk4829/` | Shared concepts, registers, features, sequences |
| [`docs/related-chips.md`](docs/related-chips.md) | Related Beken chips, context only |
| `sources/catalog.yaml` | Catalog of all sources (links only) |
| `sources/reports/` | Generated reports (e.g. Wayback todo list) |
| `reference/` | Clean-room C99 reference drivers (`include/`, `src/`, `tests/`) |
| `tools/` | `bkdoc` Python CLI (uv project) for catalog maintenance |

## Status

| Phase | Description | Status |
|---|---|---|
| 0 | Repository bootstrap, catalog schema, tooling | done |
| 1 | Source discovery | TBD |
| 2 | Fetch + dedup | TBD |
| 3 | Knowledge base in `docs/` | TBD |
| 4 | Reference drivers in `reference/` | TBD |

## Link-only policy

No third-party files (PDFs, source code, page dumps) are ever committed. Sources are referenced by URL (plus commit SHA / SHA-256 where applicable, and Wayback Machine snapshots). Working copies live in the gitignored `.cache/` directory.

## Licenses

- `docs/` and `sources/`: CC-BY-4.0 (`LICENSES/CC-BY-4.0.txt`)
- `reference/` and `tools/`: BSD-2-Clause (`LICENSE`)

## Development setup

Tools are managed by [mise](https://mise.jdx.dev); Python dependencies by uv.

```sh
mise install
```

Pinned in `mise.toml`: python 3.14, uv, cmake, ninja, Arm GNU Toolchain `arm-none-eabi-gcc` 13.3.Rel1 (via the `vfox:jdx/vfox-gcc-arm-none-eabi` plugin), clang-format and clang-tidy (via conda-forge `clang-format` / `clang-tools`).

Host requirement (not provided by mise): a system C compiler (gcc), e.g. `sudo dnf install gcc` on Fedora.

### Tasks

| Task | Purpose |
|---|---|
| `mise run catalog:check [--strict]` | Validate `sources/catalog.yaml` |
| `mise run wayback:todo` | Write `sources/reports/wayback-todo.txt` |
| `mise run wayback:import <file>` | Import `original -> archived` URL pairs into catalog `wayback:` fields |
| `mise run lint` | ruff check + format check on `tools/` |
| `mise run tools:test` | pytest for `tools/` |
| `mise run cache:fetch` | Fetch catalog sources into `.cache/` |
| `mise run dedup` | Write dedup evidence reports to `.cache/dedup/` (see `summary.md`) |
| `mise run ref:build`, `ref:test`, `ref:arm-check` | Not implemented yet (Phase 4) |
