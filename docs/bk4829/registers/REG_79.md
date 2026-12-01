---
reg: 0x79
chip: bk4829
name: VOX interval and close threshold
access: RW
reset: 0x4040
documented_by_vendor: true
---

# REG_79: VOX interval and close threshold

Bits 15:11 = VOX detection interval time, bits 10:0 = voice amplitude threshold at which VOX goes inactive [S0486 p.36]. Reset 0x4040 [S0486 p.39]. Firmware writes 0x1800 + threshold [S0005 App/driver/bk4829.c#L625], [S0095 v7/board/bk4829.c#L614], [S0046 openocd/fw_annotated.c#L19104].

BK4819 equivalent: same ([REG_79](../../bk4819/registers/REG_79.md)). Identical definition and reset value [S0466 p.23].

Reset value (whole word): 0x4040 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:11 | VOX_INTERVAL | RW | 8 | VoX Detection Interval Time. | DS | [S0486 p.36] |
| 10:0 | VOX_CLOSE_THR | RW | 0x40 | Voice Amplitude Threshold for VOX=0 detect | DS | [S0486 p.36] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- The open threshold is in REG_46, the close delay in REG_7A. DS

