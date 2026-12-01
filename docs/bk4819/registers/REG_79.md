---
reg: 0x79
chip: bk4819
name: VOX detection interval and off threshold
access: RW
reset: 0x4040
documented_by_vendor: true
---

# REG_79: VOX detection interval and voice-amplitude threshold (VOX off)

Reset 0x4040 [S0466 p.23][S0466 p.26] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:11 | VOX_INTERVAL | RW | 8 | VOX detection interval time (unit not given) | DS | [S0466 p.23], [S0463 p.22] |
| 10:0 | VOX_OFF_THR | RW | 0x40 | Voice amplitude threshold for VOX off | DS | [S0466 p.23] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x1800 \| (thr & 0x7FF) | K5 VOX disable threshold; interval field = 3 | MULTI | [S0001 driver/bk4819.c#L285], [S0075 src/driver/bk4819.c#L910], [S0002 driver/bk4819.c#L432] |
| (interval<<11) \| thr | Vendor demo, interval 12, thr 5 | SINGLE | [S0086 src/bk_driver.c#L210], [S0086 inc/bk_include.h#L72-L74] |
| (reg & 0x7FF) \| (1<<11) | APRS RX firmware narrows the interval to 1 to use the register as a fast voice-amplitude meter | SINGLE | [S0051 app/aprs_minimal.c#L1541-L1543], [S0051 app/app.c#L1385-L1391] |

## Notes

- Related: [REG_46](REG_46.md), [REG_7A](REG_7A.md), [REG_64](REG_64.md).
- The Chinese application note lists REG_79<15:11> = 8 (VOX detection interval), REG_79<10:0> = 0x40 (off threshold), REG_7A<15:12> = 8 (off delay, 128 ms per count) and REG_46<10:0> = 0x50 (on threshold), and a voice-amplitude read-back in REG_64 and VOX flag in REG_0C<2>: same as the values here. [S0453 p.12] DS
