---
reg: 0x15
chip: bk4829
name: Reserved (reset value only)
access: unknown
reset: 0x8005
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_15: Reserved (reset value only)

Not described by the vendor; reset value 0x8005 [S0486 p.39]. Not written by any examined firmware.

BK4819 equivalent: same. Reset value only; identical reset in the BK4819 table [S0466 p.25].

Reset value (whole word): 0x8005 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (unknown) | unknown | - | No source describes the fields of this register | - | - |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS

