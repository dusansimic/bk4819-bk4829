---
reg: 0x13
chip: bk4819
name: RX AGC gain table entry 3
access: RW
reset: 0x03DE
documented_by_vendor: true
---

# REG_13: RX AGC gain table entry 3

REG_13 (table index 3, highest gain) of the five-entry RX AGC gain table. The bit layout (LNA-short, LNA, mixer, PGA attenuations) is identical for all five registers and is documented once on [REG_10](REG_10.md). Reset value 0x03DE. [S0466 p.7] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:8 | LNA_SHORT | RW | see value | LNA short gain: 11 = 0 dB, 10 = -11, 01 = -16, 00 = -19 dB | CONFLICT ([C018](../../conflicts.md#c018)) | [S0466 p.6], [S0003 driver/bk4819.c#L278-L283] |
| 7:5 | LNA | RW | see value | 111 = 0 dB .. 000 = -24 dB (see REG_10) | DS | [S0466 p.6] |
| 4:3 | MIXER | RW | see value | 11 = 0 dB .. 00 = -8 dB | DS | [S0466 p.7] |
| 2:0 | PGA | RW | see value | 111 = 0 dB .. 000 = -33 dB | DS | [S0466 p.7] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x03BE | init ("AGC mode 0") of the DualTachyon lineage, the Beken reference driver and the stock RT-470X/Talkpod/A36Plus tables | MULTI | [S0001 driver/bk4819.c#L174], [S0086 src/bk_driver.c#L71-L80], [S0070 docs/bk4819.md#L60-L64], [S0195 docs/stock-firmware.md#L66-L67] |

## Notes

- The full list of AGC values and their per-entry total gain is on [REG_10](REG_10.md).
- Index 3 is the entry the AGC uses at the weakest signal levels (highest gain, vendor order 3, 2, 1, 0, -1 from max to min gain). [S0466 p.7]
- Field layout and vendor default confirmed by the independent agrif/uvk5-rust typed map; see [REG_10](REG_10.md). [S0040 bk4819/src/registers.rs#L281-L366] MULTI

See also (source conflicts): [C043](../../conflicts.md#c043) AM-fix gain table entry 39.
