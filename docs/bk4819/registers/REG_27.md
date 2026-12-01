---
reg: 0x27
chip: bk4819
name: TX audio AGC mode (undocumented)
access: W
reset: 0x1430
documented_by_vendor: false
---

# REG_27: Undocumented word toggled with the TX audio AGC

Default 0x1430. OneOfEleven's firmware has a helper with two modes; the stock Retevis C62 decompile contains the same two modes. Mode 1 writes REG_27 = 0x7430 together with REG_4B = 0x7102 ("enable TX audio AGC"), mode 2 writes 0xC430 together with REG_4B = 0x7120 ("disable"). [S0466 p.25] [S0002 driver/bk4819.c#L1089-L1106] [S0211 reconstructed/radio/bk4819.c#L150-L161]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | W | 0x1430 | no field description | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x7430 | TX audio mode 1 (with REG_53 = 0xE678, REG_4B = 0x7102) | MULTI | [S0002 driver/bk4819.c#L1096-L1098], [S0211 reconstructed/radio/bk4819.c#L152-L155] |
| 0xC430 | TX audio mode 2 (with REG_4B = 0x7120) | MULTI | [S0002 driver/bk4819.c#L1101-L1103], [S0211 reconstructed/radio/bk4819.c#L157-L159] |

## Notes

- REG_29 is also written by the C62 variant of this helper (0xAB2A / 0xAB20); OneOfEleven leaves those lines commented out. [S0211 reconstructed/radio/bk4819.c#L156] [S0002 driver/bk4819.c#L1099]
