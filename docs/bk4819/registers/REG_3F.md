---
reg: 0x3F
chip: bk4819
name: Interrupt enable
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_3F: Interrupt enable mask

One enable bit per interrupt source; the bit positions are identical to the status flags in [REG_02](REG_02.md). Reset 0x0000 (all interrupts off). Writing 0 disables them all; every firmware does this at init, and then enables only the sources a given mode needs. [S0466 p.14-16] [S0463 p.30-31] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | FSK_TX_FINISHED_EN | RW | 0 | FSK TX finished | DS | [S0466 p.14] |
| 14 | FSK_FIFO_ALMOST_EMPTY_EN | RW | 0 | FSK TX FIFO almost empty | DS | [S0466 p.15] |
| 13 | FSK_RX_FINISHED_EN | RW | 0 | FSK RX finished | DS | [S0466 p.15] |
| 12 | FSK_FIFO_ALMOST_FULL_EN | RW | 0 | FSK RX FIFO almost full | DS | [S0466 p.15] |
| 11 | DTMF_5TONE_FOUND_EN | RW | 0 | DTMF / 5-tone symbol found | DS | [S0466 p.15] |
| 10 | CxCSS_TAIL_FOUND_EN | RW | 0 | CTCSS/CDCSS tail found | DS | [S0466 p.15] |
| 9 | CDCSS_FOUND_EN | RW | 0 | CDCSS found | DS | [S0466 p.15] |
| 8 | CDCSS_LOST_EN | RW | 0 | CDCSS lost | DS | [S0466 p.15] |
| 7 | CTCSS_FOUND_EN | RW | 0 | CTCSS found | DS | [S0466 p.15] |
| 6 | CTCSS_LOST_EN | RW | 0 | CTCSS lost | DS | [S0466 p.15] |
| 5 | VOX_FOUND_EN | RW | 0 | VOX found | DS | [S0466 p.15] |
| 4 | VOX_LOST_EN | RW | 0 | VOX lost | DS | [S0466 p.15] |
| 3 | SQUELCH_FOUND_EN | RW | 0 | squelch found (opened) | DS | [S0466 p.16] |
| 2 | SQUELCH_LOST_EN | RW | 0 | squelch lost (closed) | DS | [S0466 p.16] |
| 1 | FSK_RX_SYNC_EN | RW | 0 | FSK RX sync | DS | [S0466 p.16] |
| 0 | (none) | RW | 0 | not described | DS | [S0466 p.16] |

Layout is identical in the TRM, the application note and both V3 lists. [S0463 p.30-31] [S0454 p.6-7] [S0471 p.9-10]

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 | last write of every init sequence; also before reconfiguring FSK and when stopping interrupts | MULTI | [S0001 driver/bk4819.c#L67, L507], [S0086 src/bk4819_ll.c#L117], [S0225 driver/bk4819.c#L222], [S0235 nicfw/bk4819/fsk.c#L85] |
| squelch found \| lost = 0x000C | plain RX with no sub-audio (the opensheng port keeps this as a commented alternative) | MULTI | [S0001 radio.c#L528-L531], [S0086 src/bk4819.c#L224-L225] |
| 0x04CC = tail (0x0400) + CTCSS found/lost (0x00C0) + squelch found/lost (0x000C) | CTCSS RX | SINGLE | [S0001 radio.c#L559-L565] |
| 0x070C = tail (0x0400) + CDCSS found/lost (0x0300) + squelch found/lost (0x000C) | CDCSS RX | SINGLE | [S0001 radio.c#L548-L554] |
| 0x0200 | CTCSS/CDCSS tail-found only | SINGLE | [S0086 src/bk4819.c#L221] |
| OR 0x0030 (VOX found/lost) | VOX enabled | SINGLE | [S0001 radio.c#L599-L602] |
| OR 0x0800 (DTMF/5-tone found) | DTMF decode enabled; 0x0800 alone for the 5-tone receive routine and the RT-470X DTMF set-up | MULTI | [S0001 radio.c#L609-L610], [S0086 src/bk_5tone.c#L81], [S0070 docs/bk4819.md#L247] |
| 0x8000 | FSK TX finished interrupt only, while sending a burst | MULTI | [S0001 driver/bk4819.c#L843], [S0086 src/bk4819_ll.c#L786], [S0070 docs/bk4819.md#L259-L261] |
| 0x3000 (FSK RX finished + FIFO almost full) | FSK receive (AIRCOPY, messenger) | MULTI | [S0001 driver/bk4819.c#L874-L877], [S0086 src/bk4819_ll.c#L769], [S0070 docs/bk4819.md#L259] |
| 0x07FE | all sources except bits 15:11 and 0 enabled (bits 10..1): stock RT-470X, Talkpod, A36Plus init value | MULTI | [S0070 docs/bk4819.md#L72, L283], [S0195 docs/stock-firmware.md#L67], [S0108 Drivers/BK4819/bk4819.c#L144], [S0157 drivers/bk4819/radio.c#L27] |
| 0x040C / 0x0C00 / 0x0800 | TinyRT library; TD-H3 (tail ? 0x0C00 : 0x0800 plus VOX) | SINGLE | [S0009 src/BK4819.cpp#L422], [S0125 fw/bk4819.c#L287] |
| read-modify-write OR of FSK RX sync, FSK finished etc. | messenger/MDC1200 RX (losehu, OneOfEleven); present only as a commented-out line in both | SINGLE | [S0128 driver/bk4819.c#L2318], [S0002 driver/bk4819.c#L2214] |

(All hex values for combined masks are computed from the bit layout above.)

## Notes

- Which interrupts are active at which time is decided per mode by firmware; the DualTachyon lineage rewrites REG_3F at the end of `SetupRegisters` ([S0001 radio.c#L612]) and always clears pending status in [REG_02](REG_02.md) first.
- The RT-470X stock enables 0x07FE but never reads REG_02; it polls [REG_0C](REG_0C.md). [S0070 docs/bk4819.md#L283-L285] SINGLE
- The BK4829 K1 init also writes 0x0000 last (the register map matches for this register). [S0005 App/driver/bk4829.c] (K5a)

See also (source conflicts): [C014](../../conflicts.md#c014) REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost).
