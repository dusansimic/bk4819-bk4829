---
reg: 0x4B
chip: bk4829
name: ALC control (BK4819 location)
access: unknown
reset: 0x710D
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_4B: ALC control (BK4819 location)

Not described in the BK4829 table (reset 0x710D [S0486 p.38]). On the BK4819 bit 5 of this register is the ALC disable [S0466 p.18]; on the BK4829 the same function is documented at REG_7D bit 6 ([REG_7D](REG_7D.md)). A kernel driver still names REG_4B as the ALC control [S0170 src/drivers/src/bk4829/registers.rs#L39].

BK4819 equivalent: differs (see below) ([REG_4B](../../bk4819/registers/REG_4B.md)). BK4819 REG_4B bit 5 = ALC disable [S0466 p.18]; BK4829 moves it (or documents it twice) as REG_7D bit 6. Reset differs: BK4829 0x710D [S0486 p.38] vs BK4819 0x7100 [S0466 p.25].

Reset value (whole word): 0x710D [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 5 | ALC_DISABLE (BK4819 location) | unknown | - | BK4819 REG_4B bit 5 = ALC disable; not confirmed for the BK4829, where REG_7D bit 6 is documented | INFER | [S0466 p.18], [S0486 p.37] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Reset differs from the BK4819 value only in low bits (0x710D vs 0x7100). INFER (comparison)

See also (source conflicts): [C055](../../conflicts.md#c055) ALC disable location (REG_7D<6> vs REG_4B<5>).
