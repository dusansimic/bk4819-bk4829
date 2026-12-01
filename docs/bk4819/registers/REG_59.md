---
reg: 0x59
chip: bk4819
name: FSK control (FIFO clear, TX/RX enable, preamble/sync length)
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_59: FSK control

Clears the FSK FIFOs, enables FSK scrambling, RX and TX, inverts data, and sets preamble and sync lengths. Reset 0x0000 [S0466 p.26] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CLR_TX_FIFO | RW | 0 | 1 = clear TX FIFO | DS | [S0466 p.20-21] |
| 14 | CLR_RX_FIFO | RW | 0 | 1 = clear RX FIFO | DS | [S0466 p.21] |
| 13 | FSK_SCRAMBLE | RW | 0 | 1 = enable FSK scramble | DS | [S0466 p.21] |
| 12 | FSK_RX_EN | RW | 0 | 1 = enable FSK RX | DS | [S0466 p.21] |
| 11 | FSK_TX_EN | RW | 0 | 1 = enable FSK TX | DS | [S0466 p.21] |
| 10 | INV_RX | RW | 0 | 1 = invert FSK data in RX | DS | [S0466 p.21] |
| 9 | INV_TX | RW | 0 | 1 = invert FSK data in TX | DS | [S0466 p.21] |
| 7:4 | PREAMBLE_LEN | RW | 0 | 0 = 1 byte, 1 = 2 bytes, ..., 15 = 16 bytes | DS | [S0466 p.21] |
| 3 | SYNC_LEN | RW | 0 | 1 = 4 bytes (Sync Bytes 0..3), 0 = 2 bytes (Sync Bytes 0,1) | DS | [S0466 p.21] |
| 8, 2:0 | (undocumented) | RW | 0 | Named "unknown" in K5 sources; reset 0x0000 | SINGLE | [S0541 app/modem.c#L183-L196], [S0128 driver/bk4819.c#L2040-L2072] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0068 | Idle/"reset" base: preamble 7 bytes (6<<4), sync length 4 bytes, FIFOs not cleared | MULTI | [S0001 driver/bk4819.c#L508], [S0541 driver/bk4819.c#L519-L521] |
| 0x8068 then 0x0068 | Clear TX FIFO (pulse bit 15) before loading data | MULTI | [S0001 driver/bk4819.c#L844-L845], [S0003 driver/bk4819.c#L1649-L1650] |
| 0x2868 | Start TX: base + TX enable (bit 11) + scramble (bit 13) | SINGLE | [S0001 driver/bk4819.c#L853] |
| 0x4068 then 0x3068 | Clear RX FIFO, then enable RX + scramble | SINGLE | [S0001 driver/bk4819.c#L881], [S0001 driver/bk4819.c#L886] |
| 0x0868 | Roger/FFSK TX: base + TX enable, no scramble | SINGLE | [S0001 driver/bk4819.c#L928] |
| 0x0028 base | Vendor demo and RT-890 base: preamble 3 bytes (2<<4), sync 4 bytes; FIFO clear \| 0x8000 / 0x4000; TX \| 0x2800; RX \| 0x3000 | MULTI | [S0086 inc/bk_include.h#L91], [S0086 src/bk_fsk.c#L52-L99], [S0225 driver/bk4819.c#L441], [S0225 radio/data.c#L173-L180] |
| 0x6028 / 0x3028 / 0x2028 | Stock RT-470X FSK TX set-up and send sequence (0xA028 = clear FIFO, 0x2828 = TX enable) | SINGLE | [S0070 docs/bk4819-regwrites.md#L216-L224] |
| 0xC008 then 0x1008 | MDC1200 RX: clear both FIFOs, then RX enable (bit 12); preamble 1 byte, sync 4 bytes | SINGLE | [S0128 driver/bk4819.c#L2279-L2290] |
| fsk_reg59 with preamble 3 or 15 | MDC1200 TX: preamble 4 bytes, or 16 bytes ("long") with sync length bit set | SINGLE | [S0128 driver/bk4819.c#L2063-L2070] |

## Notes

- Sequence in all K5 drivers: write base with bit 15 set, write base again (FIFO cleared), push words to REG_5F, wait, then write base with TX enable [S0001 driver/bk4819.c#L844-L853] [S0086 src/bk_fsk.c#L52-L64].
- Related: [REG_58](REG_58.md), [REG_5F](REG_5F.md), [REG_3F](REG_3F.md) / [REG_02](REG_02.md) interrupt enable and status.
