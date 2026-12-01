---
reg: 0x4D
chip: bk4829
name: Squelch close glitch threshold
access: RW
reset: 0xA020
documented_by_vendor: true
---

# REG_4D: Squelch close glitch threshold

Bits 7:0 set the glitch-count threshold used to close the squelch [S0486 p.27]. Reset 0xA020 (threshold 0x20) [S0486 p.38]. Firmware writes 0xA000 + threshold [S0005 App/driver/bk4829.c#L790], [S0129 src/drivers/bk48x9/bk4829.c#L63], [S0095 v7/board/bk4829.c#L807], [S0046 openocd/fw_annotated.c#L19502].

BK4819 equivalent: same ([REG_4D](../../bk4819/registers/REG_4D.md)). Identical definition and reset value [S0466 p.18].

Reset value (whole word): 0xA020 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 7:0 | GLITCH_THR_CLOSE | RW | 0x20 | Glitch threshold for Squelch =0 | DS | [S0486 p.27] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xA004 | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L221], [S0084 drivers/bk4829/src/lib.rs#L127] |
| 0xA000 | `bk4829_set_squelch` | SINGLE | [S0096 src/drivers/bk4829.c#L719] |

## Notes

- RT-950 Pro stock start-up writes 0xA004 (threshold 4) [S0096 src/drivers/bk4829.c#L221], [S0084 drivers/bk4829/src/lib.rs#L127]; the high byte 0xA0 is kept in all variants. SINGLE
- REG_7D<6> (AF level controller disable) appears twice in the vendor table: once between REG_49 and REG_4D ([S0486 p.27]) and once in its own position [S0486 p.37]; see REG_7D. DS

