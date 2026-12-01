---
reg: 0x74
chip: bk4819
name: TX 3 kHz AF response coefficient
access: RW
reset: 0xF50B
documented_by_vendor: true
---

# REG_74: TX 3000 Hz AF response coefficient

Single 16-bit coefficient shaping the 3 kHz TX audio response. Reset 0xF50B [S0466 p.23][S0466 p.26] DS. RX mirror: [REG_75](REG_75.md).

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | TX_AF_3KHZ | RW | 0xF50B | 3000 Hz AF response coefficient for TX | DS | [S0466 p.23] |

## Values used in practice (dB table)

| Adjustment | Value | Conf. | Sources |
|---|---|---|---|
| +4 dB | 0xCC35 (52277) | MULTI | [S0086 src/bk_driver.c#L444-L463], [S0225 driver/bk4819.c#L245-L250], [S0002 functions.c#L343-L348] |
| +3 dB | 0xD42D (54317) | MULTI | same |
| +2 dB | 0xDF22 (57122) | MULTI | same |
| +1 dB | 0xE61C (58908) | MULTI | same |
| 0 dB (= reset) | 0xF50B (62731) | MULTI | same |
| -1 dB | 0xFA02 (64002) | MULTI | same; stock RT-470X init writes this [S0070 docs/core-reference.md#L261] |

Other: fagci writes 0xAF1F ("3k resp TX") in one firmware [S0238 src/radio.c#L151] SINGLE.

## Notes

- Application note: adjustment -1 to +4 dB, 3 kHz or 300 Hz branch [S0463 p.9] DS.

See also (source conflicts): [C060](../../conflicts.md#c060) Other incorrect source comments and code behaviour.
