---
reg: 0x18
chip: bk4829
name: Reserved / analogue trim
access: unknown
reset: 0x4525
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_18: Reserved / analogue trim

Not described in the BK4829 table; reset value 0x4525 [S0486 p.39], identical to the BK4819 reset value, which the BK4819 manual splits into bit groups without names (15:11 = 01000, 10:9 = 10, 8:7 = 10, 6 = 0, 5:4 = 10, 3 = 0, 2:0 = 101) [S0466 p.7]. No BK4829 firmware writes it.

BK4819 equivalent: same ([REG_18](../../bk4819/registers/REG_18.md)). Same reset value; only the BK4819 manual lists the bit groups, and it names none of them [S0466 p.7].

Reset value (whole word): 0x4525 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (unknown) | unknown | - | No source describes the fields of this register | - | - |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Whether the BK4819 bit groups exist on the BK4829 is not documented. INFER

