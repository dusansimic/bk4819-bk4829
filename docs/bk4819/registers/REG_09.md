---
reg: 0x09
chip: bk4819
name: DTMF / SelCall symbol coefficient
access: W
reset: unknown
documented_by_vendor: true
---

# REG_09: DTMF / SelCall (5-tone) symbol detection coefficient

Writing this register loads one entry of the 16-entry detector coefficient table: the symbol number goes in bits 15:12 and an 8-bit coefficient in bits 7:0. Firmware loads the whole table once at start-up. [S0466 p.5]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | SYMBOL_NUMBER | W | - | table index 0..15 | DS | [S0466 p.5] |
| 11:8 | (unused) | W | - | written as 0 | INFER | [S0001 driver/bk4819.c#L47-L62] |
| 7:0 | COEFFICIENT | W | - | detector coefficient (signed 8-bit cosine-like value) | DS | [S0466 p.5] |

The Beken reference driver states the coefficient as cos(3 x pi x f x FACTOR / 1024 / 128) x 64 x 2 with FACTOR = 10.32444 (13/26 MHz XTAL) or 10.48576 (12.8/19.2/25.6/38.4 MHz XTAL). [S0086 src/bk_dtmf.c#L9-L10] SINGLE

## Values used in practice

DTMF table (written in this order, value = (index << 12) | coefficient). Computed check of the formula: entries 0..7 correspond to the DTMF frequencies 697, 770, 852, 941, 1209, 1336, 1477, 1633 Hz (formula gives 111.2, 107.7, 103.2, 98.0, 79.8, 70.0, 58.5, 44.9 against 111, 107, 103, 98, 80, 71, 58, 44 written, i.e. within one count); entries 8..15 are close to the formula values at about twice those frequencies (1394..3266 Hz), presumably second-harmonic rejection. INFER (computed here, not stated by any source)

| Index | Coefficient | Approx. freq | Conf. | Sources |
|---|---|---|---|---|
| 0..7 | 0x6F 0x6B 0x67 0x62 0x50 0x47 0x3A 0x2C | 697 770 852 941 1209 1336 1477 1633 Hz | MULTI | [S0001 driver/bk4819.c#L47-L54], [S0086 src/bk_dtmf.c#L11-L18], [S0070 docs/bk4819.md#L83], [S0195 drivers/bk4819.c#L93-L96] |
| 8..15 | 0x41 0x37 0x25 0x17 0xE4 0xCB 0xB5 0x9F | (INFER) 2nd harmonics | MULTI | [S0001 driver/bk4819.c#L55-L62], [S0086 src/bk_dtmf.c#L19-L26], [S0070 docs/bk4819.md#L83] |

SelCall / 5-tone table (15 entries 0..14), loaded by the 5-tone receive set-up of the Beken reference driver: 0x74 0x6E 0x66 0x5C 0x53 0x49 0x3E 0x30 0x24 0x18 0xFB 0xE2 0x0B 0xEF 0x77. [S0086 src/bk_5tone.c#L11-L25] SINGLE

The stock RT-470X, Talkpod and TD-H3 firmwares write the DTMF table during init in the same index order. [S0070 docs/bk4819.md#L83] [S0125 fw/bk4819.c#L75-L77, L91-L92] MULTI (with the DualTachyon lineage: these are independent stock firmwares)

## Notes

- Quansheng-derived firmwares replaced the 16 literal writes by a loop over an array holding the coefficients 111, 107, 103, 98, 80, 71, 58, 44, 65, 55, 37, 23, 228, 203, 181, 159 (same values). [S0003 driver/bk4819.c#L95-L97]
- Detection is enabled in [REG_24](REG_24.md); [REG_21](REG_21.md) is also set differently for DTMF and 5-tone.
- The A36Plus init writes index 6 (0x603A) once early in its table and the rest later, order is otherwise unchanged. [S0108 Drivers/BK4819/bk4819.c#L134-L169]
