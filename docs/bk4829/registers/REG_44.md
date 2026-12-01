---
reg: 0x44
chip: bk4829
name: TX 300 Hz AF response coefficient (A)
access: RW
reset: 0x9009
documented_by_vendor: true
---

# REG_44: TX 300 Hz AF response coefficient (A)

First coefficient word of the 300 Hz AF response filter for the transmit path [S0486 p.26]. Reset 0x9009 [S0486 p.38]. RT-950 Pro stock overwrites it with 0x91C1 at the end of its start-up table [S0084 drivers/bk4829/src/lib.rs#L133], [S0096 src/drivers/bk4829.c#L240].

BK4819 equivalent: same ([REG_44](../../bk4819/registers/REG_44.md)). Identical definition and reset value [S0466 p.17].

Reset value (whole word): 0x9009 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | AF_RESP_300HZ_TX_A | RW | 0x9009 | 300Hz AF Response coefficient for Tx. | DS | [S0486 p.26] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x91C1 | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L240], [S0084 drivers/bk4829/src/lib.rs#L133] |

## Notes

- The RT-950 Pro driver in S0096 labels REG_44/45/54/55 as "dual-tone detector"; the vendor table calls them 300 Hz AF response coefficients, which is followed here [S0096 src/drivers/bk4829.c#L240-L244]. DS (vendor name) / SINGLE (observed values)

