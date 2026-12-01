---
reg: 0x66
chip: bk4829
name: Adjacent channel relative power
access: R
reset: unknown
documented_by_vendor: true
---

# REG_66: Adjacent channel relative power

Read-only: bits 14:8 upper adjacent-channel relative power, bits 6:0 lower adjacent-channel relative power [S0486 p.33-34].

BK4819 equivalent: no equivalent ([REG_66](../../bk4819/registers/REG_66.md)). Not in the BK4819 register manual.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:8 | ADJ_POWER_UPPER | R | - | Upper Channel Relative Power Strength | DS | [S0486 p.33] |
| 6:0 | ADJ_POWER_LOWER | R | - | Lower Channel Relative Power Strength | DS | [S0486 p.34] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- A kernel driver reads this register for adjacent-channel power [S0170 src/drivers/src/bk4829.rs#L589]. SINGLE

