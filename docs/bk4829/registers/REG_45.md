---
reg: 0x45
chip: bk4829
name: TX 300 Hz AF response coefficient (B)
access: RW
reset: 0x31A9
documented_by_vendor: true
---

# REG_45: TX 300 Hz AF response coefficient (B)

Second coefficient word of the 300 Hz AF response filter for the transmit path [S0486 p.26]. Reset 0x31A9 [S0486 p.38]. RT-950 Pro stock writes 0x3040 at start-up [S0084 drivers/bk4829/src/lib.rs#L133], [S0096 src/drivers/bk4829.c#L241].

BK4819 equivalent: same ([REG_45](../../bk4819/registers/REG_45.md)). Identical definition and reset value [S0466 p.17].

Reset value (whole word): 0x31A9 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | AF_RESP_300HZ_TX_B | RW | 0x31a9 | 300Hz AF Response coefficient for Tx. | DS | [S0486 p.26] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3040 | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L241], [S0084 drivers/bk4829/src/lib.rs#L133] |

## Notes

- Pairs with REG_44 ([REG_44](REG_44.md)). DS

