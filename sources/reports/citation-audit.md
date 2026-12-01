# Citation audit (phase 5)

Random sample of citations in `docs/**/*.md` and `reference/comparison.md`, checked by four
independent reviewers (none of them wrote the pages) against the cached sources at the pinned
commit / document version. Sample: 20% of 7,434 citation instances (seed 20261201), split by file.

| Verdict | Count |
|---|---|
| OK | 1453 |
| LOC | 17 |
| WRONG | 3 |
| UNVERIFIABLE | 14 |
| **total** | 1487 |

Mismatch rate (LOC + WRONG over verifiable): **20/1473 = 1.4%**. All mismatches were fixed in place.

- OK: the cited location supports the claim.
- LOC: claim supported, locator (line or page) off; corrected.
- WRONG: cited location does not support the claim; claim corrected or citation removed.
- UNVERIFIABLE: image-only schematic PDFs (no text layer) and one page whose cache is a bot-challenge page.

Systematic finding: page numbers for the Beken register PDFs were occasionally off by one
(printed vs PDF page), and a few code citations pointed at commented-out code or a neighbouring line.

## Corrections

| Docs location | Citation | Verdict | Fix |
|---|---|---|---|
| docs/bk4819/registers/REG_3F.md:52 | `S0002 driver/bk4819.c#L2214` | WRONG | lines are commented-out code; claim annotated |
| docs/bk4829/features/ctcss.md:75 | `S0084 drivers/bk4829/src/lib.rs#L513` | LOC | L513 -> L511 |
| docs/bk4819/overview.md:30 | `S0461 p.7, p.16` | LOC | fixed locator to S0461 p.7, p.15 |
| docs/bk4819/registers/REG_2A.md:18 | `S0075 src/driver/bk4819.c#L507` | LOC | fixed locator to S0075 src/driver/bk4819.c#L505 |
| docs/bk4819/registers/REG_44.md:12 | `S0086 src/bk_driver.c#L395-L545` | LOC | fixed locator to S0086 src/bk_driver.c#L436-L545 |
| reference/comparison.md:158 | `S0096 src/drivers/bk4829.c#L180-L186` | LOC | fixed locator to S0096 src/drivers/bk4829.c#L192-L196 |
| docs/bk4819/registers/REG_19.md:12 | `S0466 p.25` | LOC | S0466 p.25 -> p.26 (REG_19 default 9041 on p.26) |
| docs/bk4819/registers/REG_19.md:19 | `S0466 p.25` | LOC | same |
| docs/bk4829/diff-vs-bk4819.md:103 | `S0463 p.9` | LOC | S0463 p.9 -> p.8 + p.13 (formulas) |
| docs/bk4829/registers/REG_10.md:25 | `S0486 p.8` | LOC | S0486 p.8 -> p.9 (PGA gain field on p.9) |
| docs/bk4819/features/audio-rx.md:36 | `S0109 firmware-v1/app/ardf.c#L92-L96` | LOC | #L91-L93 |
| docs/bk4819/features/audio-rx.md:44 | `S0225 driver/bk4819.c#L473-L495` | WRONG | remove S0225 cite (no 0xB3A8 there) |
| docs/bk4819/features/scrambler.md:27 | `S0463 p.9` | LOC | p.8 |
| docs/bk4819/features/scrambler.md:53 | `S0463 p.9` | LOC | p.8 |
| docs/bk4819/features/spectrum-scan.md:80 | `S0132 docs/receive-control.md` | WRONG | remove cite; doc has nothing on REG_63/probe |
| docs/bk4819/registers/REG_2F.md:12 | `S0075 src/driver/bk4819.c#L506-L511` | LOC | #L506-L514 |
| docs/bk4819/registers/REG_5C.md:12 | `S0466 p.26` | LOC | last cite p.25 (REG_56 reset on p.25) |
| docs/bk4829/registers/REG_43.md:40 | `S0274 App/driver/bk4829.c#L1272-L1274` | LOC | #L1262-L1264 |
| docs/bk4829/registers/REG_58.md:37 | `S0046 openocd/fw_annotated.c#L19931` | LOC | #L19954 |
| docs/common/frequency-synthesis.md:209 | `S0237 src/radio/bk4829_scanner_adapter.c#L56` | LOC | #L65-L72 |

## Unverifiable

| Docs location | Citation | Reason |
|---|---|---|
| docs/bk4819/registers/REG_1E.md:30 | `S0332` | S0332 cache file empty |
| docs/conflicts.md:243 | `S0531` | S0531 is a PNG image, not readable |
| docs/bk4819/pinout.md:46 | `S0524 p.1` | schematic PDF has no extractable text |
| docs/bk4819/pinout.md:53 | `S0524 p.1` | schematic PDF has no extractable text |
| docs/bk4819/pinout.md:53 | `S0523 p.1` | schematic PDF has no extractable text |
| docs/bk4829/pinout.md:18 | `S0523 p.1` | schematic PDF has no extractable text |
| docs/bk4819/registers/REG_7B.md:32 | `S0332` | S0332 cache file empty |
| docs/common/hardware-integration.md:122 | `S0522 p.2` | S0522 is image-only PDF; no text layer, no renderer available |
| docs/common/hardware-integration.md:154 | `S0526 p.1` | S0526 image-only PDF |
| docs/common/hardware-integration.md:175 | `S0524 p.1` | S0524 image-only PDF |
| docs/radios.md:156 | `S0526 p.1` | S0526 image-only PDF |
| docs/common/power-and-reset.md:155 | `S0523 p.1` | schematic PDF has no text layer |
| docs/quirks.md:132 | `S0332` | S0332 cache is a Cloudflare 403 page |
| docs/quirks.md:133 | `S0332` | S0332 cache is a Cloudflare 403 page |
