---
reg: 0x20
chip: bk4819
name: AGC mode-1 undocumented word
access: W
reset: 0x0000
documented_by_vendor: false
---

# REG_20: Undocumented word written by the alternative AGC set-up

Only listed in the default-value table (0x0000). Written with 0x8DEF as part of the "AGC mode 1" routine, together with REG_06, REG_7B and REG_7C. Function unknown. [S0466 p.25] [S0001 driver/bk4819.c#L181-L197]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | W | 0x0000 | no description | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x8DEF | AGC mode 1: after REG_7B = 0x318C and REG_7C = 0x595E, before the REG_06 loop. Written by the DualTachyon lineage, the Beken reference driver and the Retevis C62 stock decompile (in the C62 case the table is the stock variant of "mode 1") | MULTI | [S0001 driver/bk4819.c#L192], [S0086 src/bk_driver.c#L92], [S0211 reconstructed/radio/bk4819.c#L108-L118] |

## Notes

- The C62 stock "mode 1" table differs from the DualTachyon one in REG_10..14 (0x031A/0x035B/0x0B7C/0x03BE/0x0258 against 0x007A/0x027B/0x037C/0x03BE/0x0018) but also ends with REG_20 = 0x8DEF. [S0211 reconstructed/radio/bk4819.c#L108-L118] SINGLE
- Not part of the default init (default init uses AGC mode 0, which leaves REG_20 alone). See [REG_10](REG_10.md) and [REG_06](REG_06.md).
