---
reg: 0x7D
chip: bk4819
name: MIC sensitivity
access: RW
reset: 0xE550
documented_by_vendor: true
---

# REG_7D: MIC sensitivity tuning

Microphone gain in 0.5 dB steps (5 bits). Reset 0xE550 in V1.1 [S0466 p.23][S0466 p.26] DS; the field default is 0x10 (0xE550 low 5 bits = 0x10).

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 4:0 | MIC_SENS | RW | 0x10 | MIC sensitivity tuning, 0.5 dB/step: 0x00 = min, 0x1F = max | DS | [S0466 p.23], [S0463 p.10] |
| 15:5 | (undocumented) | RW | 0x72A | Firmware keeps 0xE940 as the base (bits 15:5 = 0x74A) | MULTI | [S0001 driver/bk4819.c#L45], [S0040 bk4819/src/registers.rs#L1094-L1109] |

BK4829 differences: <5:0> is a 6-bit field (reset 0x1C, 0x3F max) and <6> is the AF level controller disable (see [REG_4B](REG_4B.md)); reset 0xE51C [S0486 p.37-39] DS.

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xE940 \| mic (0..31) | K5 init and per-TX mic gain from EEPROM | MULTI | [S0001 driver/bk4819.c#L45], [S0001 radio.c#L509], [S0086 inc/bk_include.h#L93], [S0116 cross/rquansheng/src/bk4819/driver.rs#L147-L194] |
| 0xE952 | Stock RT-470X init (mic field 0x12), overwritten per TX | SINGLE | [S0070 docs/core-reference.md#L244] |
| 0xE950 | Stock C62 init | SINGLE | [S0211 reconstructed/radio/bk4819.c#L171] |
| 0xE94F \| mic | PUNKTRACKER variant | SINGLE | [S0042 driver/bk4819.c#L50] |
| 0xE920 | BK4829 init (K1 / K5-V3) | SINGLE | [S0005 App/driver/bk4829.c#L124] |
| 0xE940 \| (mic & 0x3F) | BK4829 firmware mic gain with 6-bit field | SINGLE | [S0005 App/radio.c#L844] |
| 0xE940 \| 31 | AM TX: max mic gain with ALC disabled via REG_4B | SINGLE | [S0052 functions.c#L212] |

## Notes

- Related: [REG_19](REG_19.md) (MIC AGC disable), [REG_4B](REG_4B.md), [REG_40](REG_40.md).
- agrif/uvk5-rust types MIC_SENS as 5 bits [4:0] (reset 0x10), a separate 2-bit "unknown" field at 11:10 (reset 0b01), and keeps the remaining bits fixed; whole-register reset 0xE550, matching the vendor reset (0x72A in 15:5). Its test builds 0xE940 (sensitivity 0, bits 11:10 = 10), i.e. the same base word the K5 lineage writes. Independent lineage, agrees. [S0040 bk4819/src/registers.rs#L728-L750], [S0040 bk4819/src/registers.rs#L1094-L1109] MULTI
- Kezii/rQuansheng types MIC_SENS 4:0 plus 11 undocumented bits (from the vendor SVD, not independent). [S0116 cross/rquansheng/src/bk4819/regs.rs#L1762-L1768] DS

See also (source conflicts): [C066](../../conflicts.md#c066) Mic gain field width (REG_7D).
