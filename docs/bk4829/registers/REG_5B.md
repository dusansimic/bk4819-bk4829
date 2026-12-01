---
reg: 0x5B
chip: bk4829
name: FSK sync bytes 2 and 3
access: RW
reset: 0xAB45
documented_by_vendor: true
---

# REG_5B: FSK sync bytes 2 and 3

Bits 15:8 = FSK sync byte 2, bits 7:0 = sync byte 3 [S0486 p.33]. Reset 0xAB45 [S0486 p.39]. Used only when REG_59 bit 3 selects a 4-byte sync.

BK4819 equivalent: same ([REG_5B](../../bk4819/registers/REG_5B.md)). Identical definition and reset value [S0466 p.21].

Reset value (whole word): 0xAB45 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | FSK_SYNC_BYTE2 | RW | 0xAB | FSK Sync Byte 2 | DS | [S0486 p.33] |
| 7:0 | FSK_SYNC_BYTE3 | RW | 0x45 | FSK Sync Byte 3 | DS | [S0486 p.33] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4099 | `bk4829_audio_filter_config` | SINGLE | [S0096 src/drivers/bk4829.c#L389] |

## Notes

- K1 stock points this write at a RAM table when sending MDC1200-style FSK [S0046 openocd/fw_annotated.c#L19938]. SINGLE

