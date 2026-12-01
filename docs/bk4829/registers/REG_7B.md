---
reg: 0x7B
chip: bk4829
name: RSSI table (A)
access: RW
reset: 0xAE34
documented_by_vendor: true
---

# REG_7B: RSSI table (A)

RSSI conversion table word [S0486 p.36]. Reset 0xAE34 [S0486 p.39]. Every BK4829 firmware overwrites it with 0x73DC at start-up [S0005 App/driver/bk4829.c#L120], [S0046 openocd/fw_annotated.c#L19399], [S0096 src/drivers/bk4829.c#L199], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L198].

BK4819 equivalent: same ([REG_7B](../../bk4819/registers/REG_7B.md)). Identical definition and reset value [S0466 p.23].

Reset value (whole word): 0xAE34 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | RSSI_TABLE_A | RW | 0xae34 | RSSI conversion table word | DS | [S0486 p.36] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x73DC | `BK4819_Init`, `BK4819_InitAGC`, `BK48X9_SetAGC` (+2 more) | MULTI | [S0005 App/driver/bk4829.c#L120], [S0046 openocd/fw_annotated.c#L19399], [S0096 src/drivers/bk4829.c#L199], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L198] |
| 0x8420 | `BK4819_InitAGC` | SINGLE | [S0538 src/drivers/bsp/bk4829.c#L405] |

## Notes

- The older BK4819 AGC strategy wrote 0x8420 / 0x318C here; it is not used on the BK4829 [S0005 App/driver/bk4829.c#L345-L348]. SINGLE

