---
reg: 0x5A
chip: bk4819
name: FSK sync bytes 0 and 1
access: RW
reset: 0x85CF
documented_by_vendor: true
---

# REG_5A: FSK sync bytes 0 and 1

Sync word bytes transmitted/matched first (Sync Byte 0 in bits 15:8, Byte 1 in bits 7:0); Byte 2 and 3 are in [REG_5B](REG_5B.md). Reset 0x85CF [S0466 p.21][S0466 p.26] DS. The MSB of Sync Byte 0 selects the preamble pattern when REG_58<5:4> = 00 [S0466 p.20].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | SYNC0 | RW | 0x85 | FSK Sync Byte 0 (sent first) | DS | [S0466 p.21] |
| 7:0 | SYNC1 | RW | 0xCF | FSK Sync Byte 1 | DS | [S0466 p.21] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x5555 | Roger FSK tone sequence (sync 55 55 55 AA with REG_5B = 0x55AA) | SINGLE | [S0001 driver/bk4819.c#L921] |
| 0x7240 | MDC1200 RX sync half (with REG_5B = 0x99A7) | SINGLE | [S0128 driver/bk4819.c#L2280] |
| 0x0000 | MDC1200 TX sync bytes written zero (a firmware comment says the preamble and sync cannot be disabled) | SINGLE | [S0128 driver/bk4819.c#L2080] |
| 0xCC73 | Stock RT-470X FSK TX | SINGLE | [S0070 docs/bk4819-regwrites.md#L226] |

## Notes

- Aircopy leaves REG_5A at its reset value (no write in K5 aircopy setup) and uses frame markers inside the data instead [S0001 driver/bk4819.c#L496-L503] SINGLE.
