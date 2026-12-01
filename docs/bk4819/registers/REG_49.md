---
reg: 0x49
chip: bk4819
name: RF AGC thresholds and LO selection
access: RW
reset: 0x2830
documented_by_vendor: true
---

# REG_49: RF AGC high/low thresholds, High/Low LO select

Thresholds (1 dB/LSB) at which the RF AGC steps gain down/up, plus a manual or automatic high/low local-oscillator selection. Reset 0x2830 [S0466 p.25] DS. This register is documented only in V1.1 (S0471) and later, not in the 2020 V3 list [S0471 p.11][S0454 p.7-8] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:14 | LO_SEL | RW | 0b00 | High/Low LO selection: 0X = automatic, 10 = low LO, 11 = high LO | DS | [S0466 p.18] |
| 13:7 | AGC_HIGH_THR | RW | 0x50 | RF AGC high threshold, 1 dB per LSB | DS | [S0466 p.18] |
| 6:0 | AGC_LOW_THR | RW | 0x30 | RF AGC low threshold, 1 dB per LSB | DS | [S0466 p.18] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x2A38 | (0<<14)\|(84<<7)\|(56): K5 AGC preset (stock RT-470X, C62, RT-890 OEFW, K5 family, vendor demo) | MULTI | [S0001 driver/bk4819.c#L179], [S0070 docs/core-reference.md#L242], [S0211 reconstructed/radio/bk4819.c#L106], [S0225 driver/bk4819.c#L151], [S0086 src/bk_driver.c#L77], [S0040 bk4819/src/registers.rs#L1063-L1081] |
| (50<<7)\|32 = 0x1920 | Alternative preset: egzumer "AGC low gain" branch | MULTI | [S0003 driver/bk4819.c#L317], [S0116 cross/rquansheng/src/bk4819/driver.rs#L226] |
| (84<<7)\|(66<<0) = 0x2A42 | Robzyl-style variant | SINGLE | [S0100 driver/bk4819.c#L274] |
| 0x2AB2 | BK4829 init (K1/K5-V3), fixed, never changed | MULTI | [S0005 App/driver/bk4829.c#L119], [S0096 include/drivers/bk4829.h#L131] |
| Lo<<14 \| high<<7 \| low | Parameterised write | SINGLE | [S0238 src/driver/bk4819.c#L230] |

## Notes

- Related AGC: [REG_7E](REG_7E.md) (AGC fix mode/index), [REG_7B](REG_7B.md)/[REG_7C](REG_7C.md) (RSSI tables). REG_10..14 gain tables are on the K2a pages.
- agrif/uvk5-rust types the register as three "unknown" fields (6:0 reset 0x30, 13:7 reset 0x50, 15:14 reset 0), whole-register reset 0x2830, and builds 0x2A38 as 56 + (84 << 7) in its test; it guesses an AGC role. Independent lineage, agrees with the vendor threshold layout above. [S0040 bk4819/src/registers.rs#L693-L711], [S0040 bk4819/src/registers.rs#L1063-L1081] MULTI
- Kezii/rQuansheng treats REG_49 as completely undocumented (one 16-bit field); it does not use the vendor split. [S0116 cross/rquansheng/src/bk4819/regs.rs#L1305-L1311] SINGLE
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_49 = 0x2A38 next to the post-reset value 0x2830; also written by the UV-K5 init; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)
