---
reg: 0x21
chip: bk4819
name: DTMF / 5-tone detector configuration
access: W
reset: 0x06D8
documented_by_vendor: false
---

# REG_21: DTMF / 5-tone detector configuration (undocumented)

Not described by Beken (default 0x06D8). The Beken reference driver writes a different value when it enables the 5-tone (SelCall) receiver than for DTMF. [S0466 p.25] [S0086 src/bk_dtmf.c#L28] [S0086 src/bk_5tone.c#L27]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | W | 0x06D8 | no field description | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x06D8 | DTMF detection (equal to the reset value); written before [REG_24](REG_24.md) is set | MULTI | [S0001 driver/bk4819.c#L421-L424], [S0086 src/bk_dtmf.c#L28], [S0086 src/bk4819_ll.c#L660] |
| 0x06FD | 5-tone / SelCall detection | SINGLE | [S0086 src/bk_5tone.c#L27] |

## Notes

- 0x06FD differs from 0x06D8 in bits 5, 2 and 0 (computed). INFER
- BK4829 firmware chooses 0x06D8 for DTMF and 0x06FD for SelCall as well. [S0095 v7/board/bk4829.c#L799] (K5a)
