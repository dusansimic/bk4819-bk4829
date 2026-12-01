---
reg: 0x03
chip: bk4829
name: Control register 03 (AF enable bit)
access: unknown
reset: unknown
documented_by_vendor: false
---

# REG_03: Control register 03 (AF enable bit)

Not in the vendor register table. The vendor text for REG_47 says that the beep-out-for-TX route needs REG_03 bit 9 set to enable the AF output [S0005 App/driver/bk4829.c#L845] ([REG_47](REG_47.md)). No examined firmware writes REG_03; no reset value is listed.

BK4819 equivalent: no equivalent. Not in the BK4819 register manual as a row; the BK4819 REG_47 text carries the same remark [S0466 p.17].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9 | AF_ENABLE | unknown | - | Must be set to hear the TX beep route of REG_47 (route 3), per the REG_47 description | DS | [S0486 p.26] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- The remark is the only statement about this register in any source. DS

