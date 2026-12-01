---
reg: 0x66
chip: bk4819
name: Adjacent-channel relative power (undocumented on BK4819)
access: R
reset: unknown
documented_by_vendor: false
---

# REG_66: Adjacent channel relative power

Not in the BK4819 field tables. The BK4829 table documents it as upper/lower adjacent-channel relative power [S0486 p.33-34] DS; fagci BK4829 code reads the same two bytes on BK4819 K5-V3 radios.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:8 | UPPER_CH_PWR | R | - | Upper channel relative power strength | DS | [S0486 p.33] |
| 6:0 | LOWER_CH_PWR | R | - | Lower channel relative power strength | DS | [S0486 p.34] |

## Values used in practice

| Context | Description | Conf. | Sources |
|---|---|---|---|
| Read | `(REG_66 >> 8) & 0xFF` and `REG_66 & 0xFF` | MULTI | [S0076 src/driver/bk4829.c#L1238-L1241], [S0170 src/drivers/src/bk4829.rs#L587-L590] |

## Notes

- Full BK4829 description: docs/bk4829/registers/REG_66.md.
