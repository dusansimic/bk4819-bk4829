---
reg: 0x6A
chip: bk4829
name: CDCSS scan result (low)
access: R
reset: unknown
documented_by_vendor: true
---

# REG_6A: CDCSS scan result (low)

Read-only: bits 11:0 = low 12 bits of the detected CDCSS code [S0486 p.34].

BK4819 equivalent: same ([REG_6A](../../bk4819/registers/REG_6A.md)). Identical definition [S0466 p.22].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:0 | CDCSS_LO | R | - | CDCSS Low 12 bits. | DS | [S0486 p.34] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- See REG_69. [S0005 App/driver/bk4829.c#L1564] SINGLE

