---
reg: 0x11
chip: bk4819
name: RX AGC gain table entry 1
access: RW
reset: 0x025A
documented_by_vendor: true
---

# REG_11: RX AGC gain table entry 1

REG_11 (table index 1) of the five-entry RX AGC gain table. The bit layout (LNA-short, LNA, mixer, PGA attenuations) is identical for all five registers and is documented once on [REG_10](REG_10.md). Reset value 0x025A. [S0466 p.7] [S0466 p.25]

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
| 0x027B | init ("AGC mode 0") of the DualTachyon lineage, the Beken reference driver and the stock RT-470X/Talkpod/A36Plus tables | MULTI | [S0001 driver/bk4819.c#L176], [S0086 src/bk_driver.c#L71-L80], [S0070 docs/bk4819.md#L60-L64], [S0195 docs/stock-firmware.md#L66-L67] |

## Notes

- The full list of AGC values and their per-entry total gain is on [REG_10](REG_10.md).
- Field layout and vendor default confirmed by the independent agrif/uvk5-rust typed map; see [REG_10](REG_10.md). [S0040 bk4819/src/registers.rs#L281-L366] MULTI

See also (source conflicts): [C020](../../conflicts.md#c020) AGC "mode 1" register table.
