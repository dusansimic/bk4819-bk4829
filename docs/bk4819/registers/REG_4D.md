---
reg: 0x4D
chip: bk4819
name: Squelch glitch threshold (close)
access: RW
reset: 0xA020
documented_by_vendor: true
---

# REG_4D: Glitch threshold for squelch = 0 (squelch close)

Glitch-count threshold above which squelch closes. Reset 0xA020 (field 0x20) [S0466 p.18][S0466 p.25] DS. Counterpart for squelch open is REG_4E<7:0> [S0463 p.26].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 7:0 | GLITCH_THR_CLOSE | RW | 0x20 | Glitch threshold for squelch = 0 (close) | DS | [S0466 p.18], [S0463 p.26] |
| 15:8 | (undocumented) | RW | 0xA0 | Firmware writes 0xA000 \| threshold | SINGLE | [S0001 driver/bk4819.c#L330] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xA000 \| close_glitch | Squelch set-up (K5 family, vendor demo, RT-890) | MULTI | [S0001 driver/bk4819.c#L330], [S0086 src/bk_driver.c#L36], [S0086 inc/bk_include.h#L87] |
| (never written) | Stock RT-470X leaves REG_4D at reset | SINGLE | [S0070 docs/core-reference.md#L268] |

## Notes

- Vendor demo writes its "IN" glitch constant 0x04 into REG_4D and its "OUT" constant 0x16 into REG_4E [S0086 src/bk_driver.c#L36-L37][S0086 inc/bk_include.h#L68-L69]; the demo's comments call REG_4D the open threshold, which is the opposite of the vendor table (REG_4D = close). See conflicts. CONFLICT ([C027](../../conflicts.md#c027)). Read-back: [REG_63](REG_63.md).
- Related: [REG_4E](REG_4E.md), [REG_4F](REG_4F.md), [REG_78](REG_78.md), [REG_77](REG_77.md).
