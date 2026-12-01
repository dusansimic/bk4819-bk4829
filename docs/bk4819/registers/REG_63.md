---
reg: 0x63
chip: bk4819
name: Glitch indicator
access: R
reset: unknown
documented_by_vendor: true
---

# REG_63: Glitch indicator

Read-only glitch count used by the squelch (compared against thresholds in REG_4D/REG_4E). Bits 7:0 [S0466 p.21] DS. BK4829 table: "glitch total number within about 10 ms" [S0486 p.33] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 7:0 | GLITCH | R | - | Glitch indicator | DS | [S0466 p.21], [S0463 p.26] |

## Values used in practice

| Context | Description | Conf. | Sources |
|---|---|---|---|
| Read mask | `REG_63 & 0xFF` as glitch level; also reported in the K5 UART status | MULTI | [S0003 driver/bk4819.c#L1459], [S0001 app/uart.c#L319], [S0116 cross/rquansheng/src/bk4819/driver.rs#L697] |

## Notes

- Related: [REG_4D](REG_4D.md), [REG_4E](REG_4E.md), [REG_65](REG_65.md), [REG_67](REG_67.md).
