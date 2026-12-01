---
reg: 0x64
chip: bk4829
name: Voice amplitude out
access: R
reset: unknown
documented_by_vendor: true
---

# REG_64: Voice amplitude out

Read-only 16-bit voice amplitude after the microphone path; used for VOX [S0486 p.33]. On the RT-950 Pro it reads the mic level before the gain stages [S0083 manual/15-transmitting.md#L87].

BK4819 equivalent: same ([REG_64](../../bk4819/registers/REG_64.md)). Identical definition [S0466 p.22].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | VOICE_AMPLITUDE | R | - | Voice Amplitude Out. | DS | [S0486 p.33] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Read by VOX code [S0005 App/driver/bk4829.c#L1851]. SINGLE

