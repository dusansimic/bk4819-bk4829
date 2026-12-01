---
reg: 0x05
chip: bk4829
name: Reserved (reset value only)
access: unknown
reset: 0x7819
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_05: Reserved (reset value only)

Not described by the vendor; only the reset value 0x7819 appears in the default table [S0486 p.38]. No firmware writes or reads it.

BK4819 equivalent: differs (see below). Reset value only; the BK4819 manual lists 0x7812 for the same address [S0466 p.25]. Reset differs: BK4829 0x7819 [S0486 p.38] vs BK4819 0x7812 [S0466 p.25].

Reset value (whole word): 0x7819 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (unknown) | unknown | - | No source describes the fields of this register | - | - |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- The reset differs from the BK4819 value only in bits 3:0 (9 vs 2). INFER (comparison)

