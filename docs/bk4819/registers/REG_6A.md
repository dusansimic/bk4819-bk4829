---
reg: 0x6A
chip: bk4819
name: CDCSS code low 12 bits
access: R
reset: unknown
documented_by_vendor: true
---

# REG_6A: CDCSS code low 12 bits

[S0466 p.22] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:0 | CDCSS_LO12 | R | - | CDCSS code low 12 bits | DS | [S0466 p.22], [S0463 p.38] |

## Notes

- Used with [REG_69](REG_69.md) (high 12 bits); see practice there [S0003 driver/bk4819.c#L1496].
