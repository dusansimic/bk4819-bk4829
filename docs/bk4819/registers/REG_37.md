---
reg: 0x37
chip: bk4819
name: Power / LDO / enable control
access: RW
reset: 0x1F00
documented_by_vendor: true
---

# REG_37: LDO voltage selects, LDO bypass and block power (band gap, XTAL, DSP)

Controls the on-chip regulators and the three basic power domains. Written right after reset ("power up"), and re-written when switching between sleep, RX and TX. The standard words are 0x1D0F (power-up / TX), 0x1F0F (RX) and 0x1D00 (sleep). Reset value 0x1F00 (V1.1 table; the bit-level reset values in the same document give 0x1F00 as well: DSP voltage 001, all four LDOs 2.7 V, bypasses off, DSP/XTAL/band-gap off). [S0466 p.13-14] [S0463 p.23-24] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:12 | DSP_VOLTAGE | RW | 0b001 | DSP voltage setting | DS | [S0466 p.13] |
| 11 | ANA_LDO_SEL | RW | 1 | analog LDO: 1 = 2.7 V, 0 = 2.4 V | DS | [S0466 p.13] |
| 10 | VCO_LDO_SEL | RW | 1 | VCO LDO: 1 = 2.7 V, 0 = 2.4 V | DS | [S0466 p.13] |
| 9 | RF_LDO_SEL | RW | 1 | RF LDO: 1 = 2.7 V, 0 = 2.4 V | DS | [S0466 p.13] |
| 8 | PLL_LDO_SEL | RW | 1 | PLL LDO: 1 = 2.7 V, 0 = 2.4 V | DS | [S0466 p.13] |
| 7 | ANA_LDO_BYPASS | RW | 0 | 1 = bypass, 0 = enable | DS | [S0466 p.13] |
| 6 | VCO_LDO_BYPASS | RW | 0 | 1 = bypass, 0 = enable | DS | [S0466 p.13] |
| 5 | RF_LDO_BYPASS | RW | 0 | 1 = bypass, 0 = enable | DS | [S0466 p.13] |
| 4 | PLL_LDO_BYPASS | RW | 0 | 1 = bypass, 0 = enable | DS | [S0466 p.13] |
| 3 | (reserved) | RW | 0 | reserved; every firmware writes 1 here during operation | DS | [S0466 p.14], [S0001 driver/bk4819.c#L357] |
| 2 | DSP_EN | RW | 0 | 1 = DSP enabled | DS | [S0466 p.14] |
| 1 | XTAL_EN | RW | 0 | 1 = crystal oscillator enabled | DS | [S0466 p.14] |
| 0 | BANDGAP_EN | RW | 0 | 1 = band-gap reference enabled | DS | [S0466 p.14] |

Bits 14:12 are not named in the DualTachyon header; the vendor labels are used. The 2021 V3 list and the TRM/app note carry the same layout. [S0471 p.8-9] [S0463 p.23-24]

## Values used in practice

| Value | Bits | Context | Conf. | Sources |
|---|---|---|---|---|
| 0x1D0F | 14:12=001, 11,10,8 = 2.7 V, RF LDO 9 = 2.4 V, 3 and 2:0 set | first write after reset; TX start (also used for TX-tone); "power-up" in the Beken reference (`REG_37 \| 0xF`, REG_37 = 0x1D00) | MULTI | [S0001 driver/bk4819.c#L41, L534], [S0086 src/bk_driver.c#L33, L386], [S0235 nicfw/bk4819/bk4819.h#L15], [S0070 docs/bk4819.md#L59, L133], [S0040 k5firmware/src/main.rs#L177-L185] |
| 0x1F0F | as 0x1D0F with RF LDO = 2.7 V | RX start and scan start | MULTI | [S0001 driver/bk4819.c#L361], [S0086 src/bk_driver.c#L394], [S0225 driver/bk4819.c#L283], [S0070 docs/bk4819.md#L120] |
| 0x1D00 | DSP/XTAL/band-gap off (sleep, ~200-300 uA) | sleep / battery save | MULTI | [S0001 driver/bk4819.c#L474-L475], [S0086 src/bk_driver.c#L425-L429], [S0070 docs/bk4819.md#L142], [S0125 fw/bk4819.c#L325] |
| 0x160F | ANA LDO and PLL LDO 2.4 V, VCO/RF 2.7 V, enables set | SSB / special RX modes of the TinyRT library and the RT-890 APRS-GPS fork (the latter writes REG_3D = 0x2B45 with it); a commented-out line in bricky149's fork | SINGLE | [S0009 src/BK4819.cpp#L1136], [S0542 driver/bk4819.c#L554], [S0268 driver/bk4819.c#L742-L743] |
| 0x9D1F / 0x9F1F | BK4829 words (bit 15 set, bit 4 set) | UV-K1 firmware and others | SINGLE | [S0005 App/driver/bk4829.c#L109, L871] (K5a) |

Sleep timing: the TRM quotes ~200-300 uA in sleep and ~3 mA idle after wake-up. [S0463 p.23] DS

## Notes

- Beken's reference driver writes 0x1D0F | bit 9 for RX and keeps bit 9 = 0 for TX, noting "[9] ldo_rf_vsel = 0 when TX on, 1 when RX on". [S0086 src/bk_driver.c#L377, L394, L410] SINGLE
- Wake-up sequence in the reference: write `REG_37 | 0xF`; sleep: REG_30 = 0 then REG_37 without the low nibble. [S0086 src/bk_driver.c#L425-L434] SINGLE
- Stock RT-470X wake-up writes 0x1D0F and then starts RX (0x1F0F). [S0070 docs/bk4819.md#L142]
- Related: [REG_30](REG_30.md) block enables; the init sequence page lists REG_37 as the first write after reset ([init](../sequences/init.md)).
- The Chinese application note puts sleep current at 200 uA and idle after wake at 3 mA, both with question marks ("to be improved") in the original; wake-up may be through RF_WakeUp or by going straight to RX or TX. [S0453 p.12] DS
