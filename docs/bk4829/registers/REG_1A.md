---
reg: 0x1A
chip: bk4829
name: Crystal regulator and current bias
access: RW
reset: 0x5850
documented_by_vendor: true
---

# REG_1A: Crystal regulator and current bias

Bits 15:12 set the crystal oscillator regulator (vReg) and bits 11:8 the crystal oscillator bias current (iBit) [S0486 p.10]. Reset value 0x5850 [S0486 p.39]. No examined implementation writes this register.

BK4819 equivalent: differs (see below) ([REG_1A](../../bk4819/registers/REG_1A.md)). The BK4819 document additionally names bits 7:5 (range select) and bits 4:0 (band select) [S0466 p.7]; the BK4829 table describes only bits 15:8.

Reset value (whole word): 0x5850 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | XTAL_VREG | RW | 0b0101 | Crystal vReg Bit. | DS | [S0486 p.10] |
| 11:8 | XTAL_IBIT | RW | 0b1000 | Crystal iBit. | DS | [S0486 p.10] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Bits 7:0 of the reset value 0x5850 are 0x50, equal to the BK4819 fields (range_sel 0b010, band_sel 0b10000) [S0466 p.7]; whether they have the same meaning on the BK4829 is not documented. INFER

