---
reg: 0x1E
chip: bk4829
name: Undocumented tuning register 1E
access: unknown
reset: 0x4C51
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_1E: Undocumented tuning register 1E

Not described by the vendor; reset 0x4C51 [S0486 p.39]. All examined firmware writes 0x4C58 at start-up [S0005 App/driver/bk4829.c#L179], [S0046 openocd/fw_annotated.c#L19421], [S0096 src/drivers/bk4829.c#L202], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L201], which is also the (corrected) BK4819 reset value [S0466 p.26].

BK4819 equivalent: same ([REG_1E](../../bk4819/registers/REG_1E.md)). Reset differs by the low bits (0x4C51 vs 0x4C58); the value the firmware writes equals the BK4819 reset. Reset differs: BK4829 0x4C51 [S0486 p.39] vs BK4819 0x4C58 [S0466 p.26].

Reset value (whole word): 0x4C51 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | UNDOC_1E | RW | 0x4C51 | Firmware start-up value 0x4C58 | MULTI | [S0005 App/driver/bk4829.c#L179], [S0046 openocd/fw_annotated.c#L19421], [S0084 drivers/bk4829/src/lib.rs#L124] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4C58 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L179], [S0046 openocd/fw_annotated.c#L19421], [S0096 src/drivers/bk4829.c#L202], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L201] |

## Notes

- The BK4819 manual's revision note says the REG_1E/1F defaults were corrected in V1.1 [S0466 p.27]. SINGLE

