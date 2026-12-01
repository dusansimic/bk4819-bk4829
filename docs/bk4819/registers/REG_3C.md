---
reg: 0x3C
chip: bk4819
name: Crystal frequency high byte and mode select
access: RW
reset: 0x4F88
documented_by_vendor: true
---

# REG_3C: Crystal frequency, high 8 bits, and crystal mode

Together with [REG_3B](REG_3B.md) this describes the crystal. Bits 15:8 are the high byte of the frequency in 5 Hz units; bits 7:6 select a crystal family (13 / 19.2 / 26 / 38.4 MHz) so the chip knows the divider ratios; the 12.8 and 25.6 MHz crystals share the mode of 13 and 26 MHz respectively. Reset 0x4F88. [S0466 p.14] [S0463 p.36]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | XTAL_FREQ_HI | RW | 0x4F | crystal frequency, high 8 bits (5 Hz units) | DS | [S0466 p.14] |
| 7:6 | XTAL_MODE | RW | 0b10 | 00 = 13 MHz, 01 = 19.2 MHz, 10 = 26 MHz, 11 = 38.4 MHz | DS | [S0466 p.14], [S0454 p.6] |
| 5:0 | (undocumented) | RW | 0b001000 | 0x08 in all written words | INFER | [S0466 p.25] (0x4F88 & 0x3F) |

## Crystal set-up table

Words written by the Beken reference driver for crystals other than 26 MHz (26 MHz is the reset state and is not written). Computed check: ((REG_3C >> 8) << 16 | REG_3B) x 5 Hz equals the crystal frequency in every row; the mode bits 7:6 match the vendor mode list (12.8 MHz uses mode 00, 25.6 MHz uses mode 10). [S0086 src/bk_driver.c#L548-L592] [S0211 reconstructed/radio/bk4819.c#L121-L147]

| Crystal | REG_3B | REG_3C | REG_3D | REG_41 | Check (REG_3C[15:8]:REG_3B x 5) | Conf. |
|---|---|---|---|---|---|---|
| 26 MHz (reset) | 0x5880 | 0x4F88 | 0x2AAB | - | 5 200 000 x 5 = 26.0 MHz | DS |
| 13 MHz | 0xAC40 | 0x2708 | 0x3555 | 0x81C1 | 0x27AC40 = 2 600 000 -> 13.0 MHz | MULTI |
| 19.2 MHz | 0x9800 | 0x3A48 | 0x2E39 | 0x81C2 | 0x3A9800 = 3 840 000 -> 19.2 MHz | MULTI |
| 12.8 MHz | 0x1000 | 0x2708 | 0x3555 | 0x81C1 | 0x271000 = 2 560 000 -> 12.8 MHz | MULTI |
| 25.6 MHz | 0x2000 | 0x4E88 | (unchanged) | - | 0x4E2000 = 5 120 000 -> 25.6 MHz | MULTI |
| 38.4 MHz | 0x3000 | 0x75C8 | 0x261C (Beken, fagci K1 on REG_1D) or 0x271C (C62 stock reconstruction) | 0x81C5 | 0x753000 = 7 680 000 -> 38.4 MHz | CONFLICT ([C004](../../conflicts.md#c004)) |

Sources for the rows: Beken reference code; the C62 stock reconstruction has the identical pairs and REG_40 = 0x34D0 with REG_41 as listed; fagci's K1 firmware reuses the same 3B/3C pairs (it writes the IF words to REG_1D, see [REG_3D](REG_3D.md)). [S0086 src/bk_driver.c#L555-L590] [S0211 reconstructed/radio/bk4819.c#L125-L143] [S0076 src/driver/bk4829.c#L289-L316]

The Beken reference code also writes REG_40 (RF TX deviation) with a crystal-dependent comment: 0x5D0 for 13/12.8 MHz, 0x53A for 19.2 MHz, 0x43A (comment) / 0x3D0 (constant list) for 38.4 MHz. [S0086 src/bk_driver.c#L556-L585, inc/bk_include.h#L56]

## Values used in practice

Same words as the table. No Quansheng UV-K5 firmware writes REG_3C (DualTachyon-lineage code only has the commented line). [S0003 settings.c#L333] The TRM lists the supported crystals: 26, 25.6, 13, 12.8, 19.2 and 38.4 MHz, with 26 MHz the default. [S0463 p.36] DS

## Notes

- Dependent formulas change with the crystal family: tone/CTCSS words use factors 20.64888 / 10.32444 for 13/26 MHz and 20.97152 / 10.48576 for 12.8/19.2/25.6/38.4 MHz. [S0466 p.4] See [REG_07](REG_07.md).
- See [conflicts](../../conflicts.md#c004) (REG_3D 38.4 MHz).
