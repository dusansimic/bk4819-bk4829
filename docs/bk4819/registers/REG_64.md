---
reg: 0x64
chip: bk4819
name: Voice amplitude out
access: R
reset: unknown
documented_by_vendor: true
---

# REG_64: Voice amplitude out

Read-only microphone/voice amplitude used by VOX (compare with REG_46 and REG_79). 16-bit value [S0466 p.22] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | VOICE_AMP | R | - | Voice amplitude out | DS | [S0466 p.22], [S0463 p.22] |

## Values used in practice

| Context | Description | Conf. | Sources |
|---|---|---|---|
| Read mask | `REG_64 & 0x7FFF` (bit 15 masked) in K5 firmware | MULTI | [S0001 driver/bk4819.c#L944], [S0003 driver/bk4819.c#L1791] |
| Raw read | Fagci reads the full 16 bits | SINGLE | [S0075 src/driver/bk4819.c#L1097] |
| Measured | quiet about 24, 1 kHz tone about 24000 on one BK4819 K5 bench | SINGLE | [S0051 app/aprs_minimal.c#L1475] |

## Notes

- Related: [REG_46](REG_46.md), [REG_79](REG_79.md), [REG_7A](REG_7A.md).
