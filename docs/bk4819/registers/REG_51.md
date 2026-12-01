---
reg: 0x51
chip: bk4819
name: CTCSS/CDCSS TX control
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_51: CTCSS/CDCSS TX enable, mode and gain

Enables sub-audio transmit, selects CTCSS or CDCSS (DCS), CDCSS polarity and width, enables the 1050 Hz detection mode, controls automatic detection-bandwidth and sets the TX gain. Reset 0x0000 [S0466 p.25] DS. Frequency/code words are in REG_07/REG_08 (K2a pages).

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | TX_CXCSS_EN | RW | 0 | 1 = enable TX CTCSS/CDCSS | DS | [S0466 p.19], [S0463 p.12] |
| 14 | GPIO_CDCSS_IN | RW | 0 | 1 = CDCSS input from a GPIO pin, 0 = normal. Pin named GPIO0 in V1.1/TRM/V3-2020 and GPIO6 (PIN2) in V3-2021 and K5 constants | CONFLICT ([C010](../../conflicts.md#c010)) | [S0466 p.19], [S0454 p.8], [S0471 p.11], [S0001 driver/bk4819-regs.h#L307-L332] |
| 13 | CDCSS_NEG | RW | 0 | 1 = transmit negative CDCSS code, 0 = positive | DS | [S0466 p.19] |
| 12 | CXCSS_MODE | RW | 0 | 1 = CTCSS, 0 = CDCSS | DS | [S0466 p.19] |
| 11 | CDCSS_24BIT | RW | 0 | 1 = 24-bit CDCSS, 0 = 23-bit | DS | [S0466 p.19] |
| 10 | DET_1050 | RW | 0 | 1 = enable 1050 Hz detection (1050/4 mode; set CTC1 to 1050/4 Hz in REG_07) | DS | [S0466 p.19] |
| 9 | CDCSS_BW_AUTO_DIS | RW | 0 | Auto CDCSS bandwidth mode: 1 = disable, 0 = enable | DS | [S0466 p.19] |
| 8 | CTCSS_BW_AUTO_DIS | RW | 0 | Auto CTCSS bandwidth mode: 0 = enable, 1 = disable | DS | [S0466 p.19] |
| 6:0 | TX_GAIN1 | RW | 0 | CTCSS/CDCSS TX gain 1 tuning, 0 = min, 0x7F = max (second stage: REG_2E<9:8>) | DS | [S0466 p.19], [S0463 p.13] |
| 7 | (undocumented) | RW | 0 | | SINGLE | [S0070 docs/bk4819-regwrites.md#L196-L197] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x904A | CTCSS TX on: enable, CTCSS mode, auto BW on, gain 0x4A (74); also written as the "enable CTCSS" call | MULTI | [S0001 driver/bk4819.c#L261], [S0001 driver/bk4819.c#L738], [S0211 reconstructed/radio/bk4819.c#L279] |
| 0x944A | Same with 1050 Hz detection enabled (CTC1 word 2625) | SINGLE | [S0001 driver/bk4819.c#L248-L252] |
| 0x804A | CDCSS tail/enable call after generating the 134.4 Hz tail (enable, CDCSS mode, gain 74) | SINGLE | [S0001 driver/bk4819.c#L732] |
| 0x8033 | CDCSS TX with gain 51 (0x8000 \| 51, our arithmetic from the field list written by `SetCDCSSCodeWord`) | SINGLE | [S0001 driver/bk4819.c#L220-L229] |
| 0x9000 \| gain / 0x8000 \| gain | Vendor demo: CTCSS / CDCSS with variable gain | SINGLE | [S0086 src/bk_driver.c#L139], [S0086 src/bk_driver.c#L151] |
| 0x9400 \| gain / 0x9000 \| gain / 0x8000 \| gain | Stock C62 (1050 Hz / CTCSS / DCS) | SINGLE | [S0211 reconstructed/radio/bk4819.c#L275-L294] |
| 0x0000 | Sub-audio off | MULTI | [S0001 driver/bk4819.c#L542], [S0086 src/bk_driver.c#L161], [S0070 docs/bk4819-regwrites.md#L199] |
| 0x0300 | Scan set-up: tone TX off, both auto-bandwidth modes disabled | MULTI | [S0086 src/bk_scan.c#L50], [S0070 docs/bk4819-regwrites.md#L203] |
| 0x9040 / 0x9440 / 0x8040 | BK4829 K1 values with gain 0x40 (CTCSS/DCS/tail) | SINGLE | [S0068 docs/research/15-k5v3-hal-reference.md#L162] |

## Notes

- Stock sets gain per channel from calibration: `(cal & 0x7F) | 0x9000` for CTCSS and `| 0x8080` for the DCS-tail variant, with bit 7 observed set in the DCS path [S0070 docs/bk4819-regwrites.md#L195-L204] SINGLE.
- Related: [REG_52](REG_52.md) (tail/thresholds), [REG_68](REG_68.md)/[REG_69](REG_69.md)/[REG_6A](REG_6A.md) (scan results).

See also (source conflicts): [C048](../../conflicts.md#c048) REG_51[13] DCS transmit polarity.
