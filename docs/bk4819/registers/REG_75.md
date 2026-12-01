---
reg: 0x75
chip: bk4819
name: RX 3 kHz AF response coefficient
access: RW
reset: 0xF50B
documented_by_vendor: true
---

# REG_75: RX 3000 Hz AF response coefficient

RX counterpart of [REG_74](REG_74.md); reset 0xF50B [S0466 p.23][S0466 p.26] DS. Same dB table as REG_74.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | RX_AF_3KHZ | RW | 0xF50B | 3000 Hz AF response coefficient for RX | DS | [S0466 p.23] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xF50B / 0xFC13 | fagci: 0xFC13 for SSB, 0xF50B otherwise | SINGLE | [S0076 src/driver/bk4829.c#L633] |
| table value written to 0x75 | RX 3 kHz adjustment | MULTI | [S0225 driver/bk4819.c#L276], [S0086 src/bk_driver.c#L535] |

## Notes

- A K6/FD6818 firmware writes 0xD42D here ("a different chip" audio EQ: not evidence for BK4819) [S0249 c/k6/mod/i2sprobe.c#L34] SINGLE.

See also (source conflicts): [C060](../../conflicts.md#c060) Other incorrect source comments and code behaviour.
