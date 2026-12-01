---
reg: 0x74
chip: bk4829
name: TX 3000 Hz AF response coefficient
access: RW
reset: 0xF50B
documented_by_vendor: true
---

# REG_74: TX 3000 Hz AF response coefficient

Coefficient word of the 3000 Hz AF response filter for the transmit path [S0486 p.36]. Reset 0xF50B [S0486 p.39]. RT-950 Pro stock writes 0xDF22 at start-up [S0084 drivers/bk4829/src/lib.rs#L133], [S0096 src/drivers/bk4829.c#L239].

BK4819 equivalent: same ([REG_74](../../bk4819/registers/REG_74.md)). Identical definition and reset value [S0466 p.23].

Reset value (whole word): 0xF50B [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | AF_RESP_3000HZ_TX | RW | 0xf50b | 3000Hz AF Response coefficient for Tx. | DS | [S0486 p.36] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xDF22 | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L239], [S0084 drivers/bk4829/src/lib.rs#L133] |

## Notes

- Pair with REG_75 for the receive path. DS

