---
reg: 0x26
chip: bk4829
name: Reserved (reset value only)
access: unknown
reset: 0x0000
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_26: Reserved (reset value only)

Not described by the vendor; reset 0x0000 [S0486 p.38]. Not written by any examined firmware.

BK4819 equivalent: differs (see below) ([REG_26](../../bk4819/registers/REG_26.md)). Reset value only; the BK4819 manual lists 0x33B0 [S0466 p.25]. Reset differs: BK4829 0x0000 [S0486 p.38] vs BK4819 0x33B0 [S0466 p.25].

Reset value (whole word): 0x0000 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (unknown) | unknown | - | No source describes the fields of this register | - | - |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS

