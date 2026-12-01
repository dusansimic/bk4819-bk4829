---
reg: 0x23
chip: bk4829
name: Reserved (reset value only)
access: unknown
reset: 0x8410
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_23: Reserved (reset value only)

Not described by the vendor; reset 0x8410 [S0486 p.38]. Not written by any examined firmware.

BK4819 equivalent: same. Reset value only; identical on the BK4819 [S0466 p.25].

Reset value (whole word): 0x8410 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (unknown) | unknown | - | No source describes the fields of this register | - | - |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS

