---
reg: 0x75
chip: bk4829
name: RX 3000 Hz AF response coefficient
access: RW
reset: 0xF50B
documented_by_vendor: true
---

# REG_75: RX 3000 Hz AF response coefficient

Coefficient word of the 3000 Hz AF response filter for the receive path [S0486 p.36]. Reset 0xF50B [S0486 p.39]. RT-950 Pro stock writes 0xE61C [S0084 drivers/bk4829/src/lib.rs#L133], [S0096 src/drivers/bk4829.c#L242].

BK4819 equivalent: same ([REG_75](../../bk4819/registers/REG_75.md)). Identical definition and reset value [S0466 p.23].

Reset value (whole word): 0xF50B [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | AF_RESP_3000HZ_RX | RW | 0xf50b | 3000Hz AF Response coefficient for Rx. | DS | [S0486 p.36] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xE61C | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L242], [S0084 drivers/bk4829/src/lib.rs#L133] |

## Notes

- Pair with REG_74. DS

