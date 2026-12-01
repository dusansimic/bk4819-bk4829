# Reference driver review log (Phase 5, reviewer R1)

Scope: `src/bk48xx_bus.c`, `src/bk4819.c`, `src/bk4829.c`, `include/*.h` against `docs/`.
Clean-room rules observed (only `docs/**`, `reference/**`, `mise.toml`, `LICENSE`, `README.md` read).
Gates after the fixes: `mise run ref:test`, `ref:arm-check` and `lint` are green.

## What was checked

- Register macros: a script compared every `BK48xx_REG_xx_<FIELD>_MASK/_SHIFT` and `_RESET` in
  `bk4819_regs.h` (279 masks) and `bk4829_regs.h` (287 masks) with the field tables and `reset:`
  front matter of `docs/<chip>/registers/REG_xx.md`: no mismatch.
- Hand-written value words (`BK4829_REG30_*`, `REG37_*`, `REG43_*`, `REG47_BASE`, `REG50_*`,
  `REG51_*`, `REG52_*`, IRQ bits) against the register pages and `diff-vs-bk4819.md`: consistent
  (BK4829 uses 0x9D1F/0x9F1F, 0x6042, 0x3B18/0xBB18, BK4829 AGC table, own REG_4E/7D/48/2B layouts).
- Spot-checked against the KB: PA power table (all 64 entries and the gain2/gain1 indexing),
  hawk5 manual-gain table (words and dB), AM-fix table and step algorithm, DTMF row/column words,
  CTCSS/CDCSS word formulas, DCS Golay word (BK4819 LFSR form and BK4829 generator form give the
  same word for all 104 codes), REG_43 step table, GPIO bit/nibble mapping (REG_33/34/35/0A).
- Bus: R/W polarity, MSB-first framing, 24 clocks, `sda_dir(false)` after the last address falling
  edge, `>= 1 us` before the first data rising edge (tNXT), SCN idle high, SCK low before SCN low.
  No defect found.
- Integer math: every `freq * constant` product checked for overflow (REG_6E AF frequency fits
  uint32: 127 * 25390625 < 2^32; `lerp` fits int32), signs, rounding.
- SPDX/copyright header present on every file under `reference/{src,include,tests}`.

## Findings

| id | file:line | severity | description | KB page | status |
|---|---|---|---|---|---|
| R1-01 | include/bk4819.h (95 functions), include/bk48xx_bus.h | low | Public function comments lacked the `KB:` line (and 20 also the `Confidence:` line) required by the brief. Added from the feature/sequence page each function is built from. | docs/CONVENTIONS.md, per-function pages | fixed |
| R1-02 | src/bk4819.c:`bk4819_dtmf_rx_enable`, src/bk4829.c:`bk4829_reg24_word` | info | REG_24 THRESHOLD width: register page says `<12:7>` (vendor "0..63") but `features/dtmf.md` says `<14:7>` and S0002 needed 128..247. Driver keeps the 8-bit `<14:7>` form (no clipping), so a value above 63 is not vendor-specified. Not changed. | bk4819/registers/REG_24.md vs bk4819/features/dtmf.md | accepted (KB conflict, see below) |
| R1-03 | src/bk4829.c:761, 935, 939, 1109 (`bk4829_ctc1_word`, `bk4829_tone_word`, `bk4829_tone_word_dhz`, `bk4829_fsk_baud_word`) | medium | The 64-bit product was truncated with `U16()`: a tone above about 6349 Hz wrapped (7000 Hz gave 6735 instead of saturating), and a CTCSS frequency of 6500 Hz wrapped to a small word that passed the `w > 0x1FFF` check in `bk4829_ctcss_rx/tx`. Now saturates to 0xFFFF (same as the BK4819 helpers), so out-of-range values are rejected. | common/frequency-synthesis.md (tone/CTCSS words) | fixed, tests in test_bk4829_units.c |
| R1-04 | src/bk4829.c:1114 (`bk4829_fsk_length_word`, `bk4829_fsk_configure`) | medium | A one-byte frame encodes as REG_5D = 0x0000 (N - 1 = 0, C030) but 0 was also the "invalid" return, so `bk4829_fsk_configure` rejected `length = 1`. Invalid input now returns 0xFFFF (never a valid word; max valid is 0xFFE0). | bk4829/features/fsk.md, conflicts C030 | fixed, tests |
| R1-05 | src/bk4819.c:1064 (`bk4819_ctcss_counts_to_dhz`) | low | `counts * 484289` overflows uint32 for counts above 8868; the REG_68 field is 13 bits (callers already masked). Public pure function now masks to 13 bits. | bk4819/registers/REG_68.md | fixed, test in test_bk4819_units.c |
| R1-06 | src/bk4819.c:292 (`bk4819_set_frequency`) | low | No range check on BK4819 (BK4829 defaults to 18-580/760-1160 MHz). C002 allows the board layer to own this and the header says so. | conflicts C002 | accepted |
| R1-07 | src/bk4819.c:`bk4819_tone_word_dhz` | info | Saturates silently to 0xFFFF above about 6347 Hz; documented range of the tone generator is lower. Behaviour is consistent with R1-03. | features/tones-selcall.md | accepted |
| R1-08 | src/bk4829.c:1425 (`bk4829_freq_scan_read`) | info | Returns 1 (busy) and 0 (done), not a negative error; unlike other functions. Documented in the header, callers must not treat it as an error code. | features/spectrum-scan.md | accepted |
| R1-09 | src/bk48xx_bus.c | info | `bk48xx_bus_write/read` mask `reg & 0x7F` silently; `pins_ok()` demands `sda_get/sda_dir` even for writes. Harmless. | common/serial-bus.md | accepted |

## KB problems noticed (docs/ not edited by R1)

1. `bk4819/registers/REG_24.md` (THRESHOLD `<12:7>`, vendor 0..63) contradicts
   `bk4819/features/dtmf.md` (`<14:7>`, working values 128..247). Needs a conflicts.md entry; the
   driver cannot clip to 6 bits without breaking the documented non-Quansheng DTMF case.
2. `bk4829/registers/REG_24.md` lists no THRESHOLD or the two always-1 bits (15, 6), although the
   driver (and `sequences/rx.md`, REG_24 = 0x87FF) relies on them.
3. GPIO naming: BK4829 `REG_0A.md`/`REG_33.md` use the V1.1 labels (bit 6 = "GPIO6 (PIN28)") while
   the BK4819 pages use V3 (bit 6 = GPIO0 (PIN28)); C010 covers BK4819 but the BK4829 pages should
   say they follow the same pin/bit decision.
4. `bk4819/features/tx-power.md` interpolation text says "as coded, including the odd use of
   `mid - low`"; the driver implements plain piecewise-linear interpolation (marked NOVEL). The
   page should state that the odd form is a bug in the lineage rather than the intended recipe.
