---
reg: 0x63
chip: bk4829
name: Glitch count
access: R
reset: unknown
documented_by_vendor: true
---

# REG_63: Glitch count

Read-only: bits 7:0 hold the number of glitches counted in about 10 ms (squelch input) [S0486 p.33].

BK4819 equivalent: same ([REG_63](../../bk4819/registers/REG_63.md)). Same register; the BK4819 text says only "glitch indicator" [S0466 p.21].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 7:0 | GLITCH_COUNT | R | - | Glitch Total Number within about 10ms | DS | [S0486 p.33] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Read by K1 firmware for its software squelch decisions [S0005 App/driver/bk4829.c#L1519], [S0129 src/drivers/bk48x9/common.c#L192]. MULTI

