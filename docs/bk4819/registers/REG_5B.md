---
reg: 0x5B
chip: bk4819
name: FSK sync bytes 2 and 3
access: RW
reset: 0xAB45
documented_by_vendor: true
---

# REG_5B: FSK sync bytes 2 and 3

Bytes 2 and 3 of the 4-byte sync word (only used when REG_59<3> = 1). Reset 0xAB45 [S0466 p.21][S0466 p.26] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | SYNC2 | RW | 0xAB | FSK Sync Byte 2 | DS | [S0466 p.21] |
| 7:0 | SYNC3 | RW | 0x45 | FSK Sync Byte 3 | DS | [S0466 p.21] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x55AA | Roger FSK sequence (with REG_5A = 0x5555) | SINGLE | [S0001 driver/bk4819.c#L922] |
| 0x99A7 | MDC1200 RX sync half | SINGLE | [S0128 driver/bk4819.c#L2281] |
| 0x419A | Stock RT-470X FSK TX | SINGLE | [S0070 docs/bk4819-regwrites.md#L229] |

## Notes

- See [REG_5A](REG_5A.md).
