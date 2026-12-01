---
reg: 0x56
chip: bk4829
name: Reserved (FSK CRC polynomial?)
access: unknown
reset: 0x1021
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_56: Reserved (FSK CRC polynomial?)

Not described by the vendor; reset 0x1021 [S0486 p.39], which is the CRC-CCITT polynomial. Not written by any examined firmware. The FSK hardware CRC is switched in REG_5C.

BK4819 equivalent: same. Reset value only; identical (0x1021) on the BK4819 [S0466 p.25].

Reset value (whole word): 0x1021 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (unknown) | unknown | - | No source describes the fields of this register | - | - |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- The CRC-polynomial reading is only an observation about the value. INFER

