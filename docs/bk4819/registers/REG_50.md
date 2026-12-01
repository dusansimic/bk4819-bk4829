---
reg: 0x50
chip: bk4819
name: AF TX mute
access: RW
reset: 0x3B20
documented_by_vendor: true
---

# REG_50: AF TX mute

Bit 15 mutes the AF TX path (used while sending DTMF or similar tones so microphone audio does not mix in). Reset 0x3B20 in V1.1 (BK4829 table: 0x0000) [S0466 p.25][S0486 p.39] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | AF_TX_MUTE | RW | 0 | 1 = mute AF TX, 0 = normal | DS | [S0466 p.18], [S0463 p.10], [S0463 p.16] |
| 14:0 | (undocumented) | RW | 0x3B20 | Firmware keeps 0x3B20 as base and sets bit 15 | MULTI | [S0001 driver/bk4819.c#L464-L469], [S0086 inc/bk_include.h#L89] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xBB20 | Enter TX mute (0x3B20 with bit 15) | MULTI | [S0001 driver/bk4819.c#L464], [S0086 src/bk_driver.c#L179] |
| 0x3B20 | Exit TX mute | MULTI | [S0001 driver/bk4819.c#L469], [S0086 src/bk_driver.c#L184] |
| 0xBB18 / 0x3B18 | Stock C62 tone on/off (low byte 0x18 instead of 0x20) | SINGLE | [S0211 reconstructed/radio/bk4819.c#L352-L353] |
| 0x0000 | Reset value on BK4829 and used in BK4829 sequences | SINGLE | [S0486 p.39] |

## Notes

- Typical tone-send sequence: mute (0xBB20), program tone registers, enable TX link, wait, unmute (0x3B20) [S0001 driver/bk4819.c#L455-L469] SINGLE.
- Related: [REG_70](REG_70.md)..[REG_72](REG_72.md) tone generators.
