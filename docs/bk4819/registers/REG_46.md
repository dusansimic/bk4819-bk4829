---
reg: 0x46
chip: bk4819
name: VOX enable threshold
access: RW
reset: 0xA050
documented_by_vendor: true
---

# REG_46: VOX voice-amplitude threshold (VOX on)

Voice amplitude threshold above which VOX is declared active ("VOX = 1"); reset 0xA050 (field value 0x50) [S0466 p.17][S0466 p.25] DS. VOX also needs REG_31<2> = 1 and the interrupt enables in REG_3F [S0463 p.22].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 10:0 | VOX_ON_THR | RW | 0x50 | Voice amplitude threshold for VOX on (compare with REG_64 voice amplitude) | DS | [S0466 p.17], [S0463 p.22] |
| 15:11 | (undocumented) | RW | 0b10100 | Reset 0xA050 has bits 15:11 = 10100; firmware ORs 0xA000 to the threshold | SINGLE | [S0001 driver/bk4819.c#L283], [S0086 inc/bk_include.h#L84] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xA000 \| (thr & 0x7FF) | VOX enable threshold write (K5 family, vendor demo, fagci hawk5) | MULTI | [S0001 driver/bk4819.c#L283], [S0086 src/bk_driver.c#L209], [S0075 src/driver/bk4819.c#L909] |
| (20<<11) \| thr | Same, high bits written as value 20 = 0b10100 (identical to 0xA000) | SINGLE | [S0002 driver/bk4819.c#L430] |
| 0x600A | Fixed BK4829 init write (K1 / K5-V3) | MULTI | [S0005 App/driver/bk4829.c#L194], [S0076 src/driver/bk4829.c#L388] |
| 0x6000 \| thr | BK4829-based UV-K10 Pro VOX threshold | SINGLE | [S0095 v7/board/bk4829.c#L613] |

## Notes

- Stock RT-470X firmware never writes REG_46/79/7A (its VOX is an MCU function), so the chip VOX path is untested by that stock RE [S0070 docs/bk4819.md#L272] SINGLE.
- Companion registers: [REG_79](REG_79.md) (VOX off threshold + interval), [REG_7A](REG_7A.md) (off delay), [REG_64](REG_64.md) (amplitude read-back).
