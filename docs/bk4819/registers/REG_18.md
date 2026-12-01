---
reg: 0x18
chip: bk4819
name: Undocumented (default-only)
access: unknown
reset: 0x4525
documented_by_vendor: true
---

# REG_18: Undocumented configuration word

Listed by Beken only as a bit pattern with no description. No BK4819 firmware read in this slice writes it. [S0466 p.7] [S0466 p.26]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:11 | (unnamed) | unknown | 0b01000 | no description | DS | [S0466 p.7] |
| 10:9 | (unnamed) | unknown | 0b10 | no description | DS | [S0466 p.7] |
| 8:7 | (unnamed) | unknown | 0b10 | no description | DS | [S0466 p.7] |
| 6 | (unnamed) | unknown | 0b0 | no description | DS | [S0466 p.7] |
| 5:4 | (unnamed) | unknown | 0b10 | no description | DS | [S0466 p.7] |
| 3 | (unnamed) | unknown | 0b0 | no description | DS | [S0466 p.7] |
| 2:0 | (unnamed) | unknown | 0b101 | no description | DS | [S0466 p.7] |

The pieces concatenate to 0x4525, matching the default-value table. [S0466 p.26] The 2021 V3 list prints the first field as "0b0100 0" (same value). [S0471 p.5]

## Values used in practice

None found for BK4819. (A BK4819-compatible FD6818 clone driver writes 0x18 = 0x2125; that chip is out of scope here.) [S0173 drivers/rf/fd6818/fd6818sh.c#L81]

## Notes

- Leave at the reset value.
