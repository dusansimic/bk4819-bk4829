---
reg: 0x36
chip: bk4819
name: PA bias and gain control
access: RW
reset: 0x003F
documented_by_vendor: true
---

# REG_36: Power-amplifier bias output, PACTL enable and PA gains

Sets the analog PA-control output (0..3.2 V on the VRAMP/PA bias pin), enables that output, and sets two PA gain stages. TX output power is controlled through bias and the two gain fields; the TRM gives a measured power table. Reset 0x003F (bias 0 V, PACTL disabled, both gains maximum). [S0466 p.12-13] [S0463 p.29] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | PA_BIAS | RW | 0x00 | PA bias output voltage 0 V (0x00) .. 3.2 V (0xFF) | DS | [S0466 p.12], [S0463 p.29] |
| 7 | PACTL_EN | RW | 0 | 1 = enable PA CTL output, 0 = disabled (0 V output) | DS | [S0466 p.12], [S0463 p.29] |
| 5:3 | PA_GAIN1 | RW | 0b111 | PA gain 1 tuning: 111 max .. 000 min | DS | [S0466 p.13], [S0463 p.29] |
| 2:0 | PA_GAIN2 | RW | 0b111 | PA gain 2 tuning: 111 max .. 000 min | DS | [S0466 p.13], [S0463 p.29] |
| 6 | (unused) | RW | 0 | not described | DS | [S0466 p.13] |

## Output power table (TRM, dBm)

Rows = PA gain 2, columns = PA gain 1. Orientation inferred from firmware comments: gain1 = 1, gain2 = 0 is annotated "-14.9 dBm" and gain1 = 4, gain2 = 2 "0.13 dBm", which are the row-000/column-001 and row-010/column-100 cells. [S0463 p.29] [S0116 cross/rquansheng/src/bk4819/driver.rs#L318-L328] INFER (orientation)

| gain2 \ gain1 | 111 | 110 | 101 | 100 | 011 | 010 | 001 | 000 |
|---|---|---|---|---|---|---|---|---|
| 111 | 7.26 | 7.01 | 6.67 | 6.17 | 5.39 | 4.10 | 1.52 | -5.02 |
| 110 | 6.38 | 6.08 | 5.67 | 6.06 | 4.12 | 2.53 | -0.72 | -9.45 |
| 101 | 5.65 | 5.30 | 4.82 | 4.13 | 3.03 | 1.18 | -2.58 | -13.4 |
| 100 | 5.01 | 4.62 | 4.08 | 3.30 | 2.08 | 0.01 | -4.16 | -16.9 |
| 011 | 4.19 | 3.73 | 3.11 | 2.21 | 0.84 | -1.48 | -6.11 | -20.5 |
| 010 | 2.60 | 2.04 | 1.24 | 0.13 | -1.56 | -4.25 | -9.50 | -22.9 |
| 001 | 1.04 | 0.35 | -0.63 | -1.98 | -3.90 | -6.80 | -12.3 | -23.7 |
| 000 | -0.70 | -1.51 | -2.65 | -4.16 | -6.20 | -9.35 | -14.9 | -24.3 |

The row-110 / column-100 cell (6.06) is out of order with its neighbours (5.67 and 4.12) and is probably a misprint in the TRM. INFER [S0463 p.29] DS (table), INFER (misprint)

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0022 | init: bias 0, PACTL disabled, gain1 = 4, gain2 = 2 (also the "PA off" idle in the DualTachyon lineage and the K5 stock decompile) | MULTI | [S0001 driver/bk4819.c#L42], [S0086 src/bk4819_ll.c#L90], [S0040 k5firmware/src/main.rs#L186-L190], [S0116 cross/rquansheng/src/bk4819/driver.rs#L134], [S0144 firmware/main/airband_bk4819.c#L57] |
| (bias << 8) \| 0x80 \| gain, gain = 0x08 below 280 MHz (gain1 = 1, gain2 = 0), 0x22 at or above (gain1 = 4, gain2 = 2) | TX power set-up of the DualTachyon lineage (bias from calibration) | MULTI | [S0001 driver/bk4819.c#L301-L319], [S0086 src/bk4819_ll.c#L522-L538], [S0116 cross/rquansheng/src/bk4819/driver.rs#L310-L330] |
| (bias << 10) \| 0x7F, plus 0x80 when bias != 0 | RT-890 open firmware (bias occupies bits 15:10; gains fixed at 7/7) | SINGLE | [S0225 driver/bk4819.c#L559-L569] |
| gain byte 0xFF / 0xD7 / 0xD7 for power 0/1/2, \| bias << 8; off = 0x007F | RT-470X stock | SINGLE | [S0070 docs/bk4819.md#L130, L143, L300-L301] |
| ((p & 0x3F) << 10) \| (p ? 0xFF : 0x7F) | RT-1000 | SINGLE | [S0065 firmware/src/bk4819.c#L170] |
| bias in <15:8>, low byte 0x86 | nicFW PA bias (gain1 = 0, gain2 = 6, PACTL on) | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L352-L358] |
| 0xDFBF | A36Plus / C62 custom firmware init value (A36Plus commented out) | SINGLE | [S0157 drivers/bk4819/radio.c#L166-L168], [S0108 Drivers/BK4819/bk4819.c#L177] |

## Notes

- The Beken reference driver comments the TX power write as `bias << 8 | PACTL_EN << 7 | PA_GAIN` and ships default constants PACTL = 0, PA_GAIN = 0x3F (gain1 = gain2 = 7). [S0086 inc/bk_include.h#L60-L62] [S0086 src/bk_driver.c#L45]
- Frequency threshold for choosing the 0x08 / 0x22 gain pair: 28 000 000 in 10 Hz units (280 MHz). [S0001 driver/bk4819.c#L308-L316]
- External PA enable and band-dependent biasing are board-specific GPIO ([REG_33](REG_33.md)) and calibration values.
- The Chinese application note repeats the same approximate power table, including the out-of-order 6.06 cell, so the misprint is in the vendor source. [S0453 p.15-16] DS

See also (source conflicts): [C007](../../conflicts.md#c007) TX output power range; [C060](../../conflicts.md#c060) Other incorrect source comments and code behaviour.
