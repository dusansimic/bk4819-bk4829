---
reg: 0x1A
chip: bk4819
name: Crystal oscillator trim / band-select bits
access: RW
reset: 0x5850
documented_by_vendor: true
---

# REG_1A: Crystal vReg / iBit and Range/Band select

Analog trim bits of the crystal oscillator and of the band selection; the vendor gives bit names only. Reset value 0x5850. [S0466 p.7] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | XTAL_VREG | RW | 0b0101 | crystal vReg bit | DS | [S0466 p.7], [S0454 p.3] |
| 11:8 | XTAL_IBIT | RW | 0b1000 | crystal iBit | DS | [S0466 p.7], [S0454 p.3] |
| 7:5 | RANGE_SEL | RW | 0b010 | Range_sel | DS | [S0466 p.7], [S0471 p.5] |
| 4:0 | BAND_SEL | RW | 0b10000 | Band_sel | DS | [S0466 p.7], [S0471 p.5] |

The 2020 V3 list documents only bits 15:8; the 2021 list and V1.1 add the lower two fields. [S0454 p.3] [S0471 p.5]

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x5C00 | written in the reconstructed Retevis C62 stock init (iBit 0xC, range/band select 0) | SINGLE | [S0211 reconstructed/radio/bk4819.c#L181] |
| 0x7850 | commented-out line in the TinyRT Arduino library | SINGLE | [S0009 src/BK4819.cpp#L415] |

## Notes

- Normal firmwares leave REG_1A at its reset value.
