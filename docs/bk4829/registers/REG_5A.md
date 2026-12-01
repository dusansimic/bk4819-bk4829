---
reg: 0x5A
chip: bk4829
name: FSK sync bytes 0 and 1
access: RW
reset: 0x85CF
documented_by_vendor: true
---

# REG_5A: FSK sync bytes 0 and 1

Bits 15:8 = FSK sync byte 0 (sent first), bits 7:0 = sync byte 1 [S0486 p.32]. Reset 0x85CF [S0486 p.39]. K1 stock overwrites with 0x5555 for roger-beep FSK [S0046 openocd/fw_annotated.c#L19937].

BK4819 equivalent: same ([REG_5A](../../bk4819/registers/REG_5A.md)). Identical definition and reset value [S0466 p.21].

Reset value (whole word): 0x85CF [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | FSK_SYNC_BYTE0 | RW | 0x85 | FSK Sync Byte 0 (Sync Byte 0 first, then 1,2,3) | DS | [S0486 p.32] |
| 7:0 | FSK_SYNC_BYTE1 | RW | 0xCF | FSK Sync Byte 1 | DS | [S0486 p.32] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x5555 | stock firmware write | SINGLE | [S0046 openocd/fw_annotated.c#L19937] |
| 0xFB72 | `bk4829_audio_filter_config` | SINGLE | [S0096 src/drivers/bk4829.c#L388] |

## Notes

- With 4-byte sync (REG_59 bit 3 = 1) the sync word is 85 CF AB 45 by default [S0083 manual/37-terminal-cps.md#L180]. SINGLE

