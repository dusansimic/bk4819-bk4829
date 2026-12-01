---
reg: 0x42
chip: bk4819
name: Demodulator/AM-FM tuning (undocumented)
access: RW
reset: 0x6B5C
documented_by_vendor: false
---

# REG_42: Undocumented demodulator setting

Not described in any Beken BK4819 table; reset value is 0x6B5C [S0466 p.25] DS (BK4829 table: 0x6B5A [S0486 p.38] DS). Firmware writes it when switching between FM and AM demodulation, always together with REG_31<0> (AM demod enable), REG_2A and REG_2B.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0x6B5C | Two known firmware values differ in bits 7..0 and in bit 10 (0x6F5C vs 0x6B5A) | INFER | [S0075 src/driver/bk4819.c#L503-L510] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x6F5C | AM demodulation: written after `REG_31 \|= 1`, with REG_2A = 0x7434, REG_2B = 0x0600 (RX HPF300 off) or 0x0500 per profile | MULTI | [S0075 src/driver/bk4819.c#L503], [S0005 App/radio.c#L1160], [S0084 drivers/bk4829/src/lib.rs#L173] |
| 0x6B5A | FM demodulation: written after `REG_31 &= ~1`, with REG_2A = 0x7400 and REG_2B = 0 | MULTI | [S0075 src/driver/bk4819.c#L510], [S0005 App/radio.c#L1179], [S0084 drivers/bk4829/src/lib.rs#L171] |

## Notes

- Ferrite (BK4829) states "REG_42 and REG_2A are undocumented" and reproduces the stock mode pair above [S0084 drivers/bk4829/src/lib.rs#L629] SINGLE.
- The values originate from stock UV-K1 firmware; no pre-K1 BK4819 firmware in the corpus writes REG_42 (K5 DualTachyon lineage does not) [S0001 driver/bk4819.c] SINGLE.
