---
reg: 0x4A
chip: bk4829
name: Undocumented register 4A
access: unknown
reset: 0x5448
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_4A: Undocumented register 4A

Not described by the vendor; reset 0x5448 [S0486 p.38]. All examined firmware writes 0x5430 at start-up [S0005 App/driver/bk4829.c#L195], [S0046 openocd/fw_annotated.c#L19435], [S0096 src/drivers/bk4829.c#L217], [S0084 drivers/bk4829/src/lib.rs#L126], [S0095 v7/board/bk4829.c#L205].

BK4819 equivalent: differs (see below) ([REG_4A](../../bk4819/registers/REG_4A.md)). Reset value only; the BK4819 manual lists 0x5450 [S0466 p.25]. Reset differs: BK4829 0x5448 [S0486 p.38] vs BK4819 0x5450 [S0466 p.25].

Reset value (whole word): 0x5448 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | UNDOC_4A | RW | 0x5448 | Firmware start-up value 0x5430 | MULTI | [S0005 App/driver/bk4829.c#L195], [S0046 openocd/fw_annotated.c#L19435], [S0084 drivers/bk4829/src/lib.rs#L126] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x5430 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L195], [S0046 openocd/fw_annotated.c#L19435], [S0096 src/drivers/bk4829.c#L217], [S0084 drivers/bk4829/src/lib.rs#L126], [S0095 v7/board/bk4829.c#L205] |

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS

