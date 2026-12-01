---
reg: 0x41
chip: bk4829
name: Reserved (reset value only)
access: unknown
reset: 0x81C3
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_41: Reserved (reset value only)

Not described by the vendor; reset 0x81C3 [S0486 p.38]. Not written by any examined firmware.

BK4819 equivalent: same ([REG_41](../../bk4819/registers/REG_41.md)). Reset value only; identical on the BK4819 [S0466 p.25].

Reset value (whole word): 0x81C3 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (unknown) | unknown | - | No source describes the fields of this register | - | - |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS

