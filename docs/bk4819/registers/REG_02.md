---
reg: 0x02
chip: bk4819
name: Interrupt status
access: R
reset: unknown
documented_by_vendor: true
---

# REG_02: Interrupt status

Read-only status flags, one bit per interrupt source. Each source can be enabled in [REG_3F](REG_3F.md) (same bit position). The interrupt output pin and [REG_0C](REG_0C.md) bit 0 go high while a request is pending. Writing any value to REG_02 clears the pending interrupt; the flags must be cleared before the next vector can be read. [S0466 p.4] [S0463 p.30]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | FSK_TX_FINISHED | R | - | FSK TX finished interrupt | DS | [S0466 p.4] |
| 14 | FSK_FIFO_ALMOST_EMPTY | R | - | FSK TX FIFO almost-empty interrupt | DS | [S0466 p.4] |
| 13 | FSK_RX_FINISHED | R | - | FSK RX finished interrupt | DS | [S0466 p.4] |
| 12 | FSK_FIFO_ALMOST_FULL | R | - | FSK RX FIFO almost-full interrupt | DS | [S0466 p.4] |
| 11 | DTMF_5TONE_FOUND | R | - | DTMF / 5-tone symbol found | DS | [S0466 p.4] |
| 10 | CxCSS_TAIL_FOUND | R | - | CTCSS/CDCSS tail found | DS | [S0466 p.4] |
| 9 | CDCSS_FOUND | R | - | CDCSS code found | DS | [S0466 p.4] |
| 8 | CDCSS_LOST | R | - | CDCSS lost | DS | [S0466 p.4] |
| 7 | CTCSS_FOUND | R | - | CTCSS found | DS | [S0466 p.4] |
| 6 | CTCSS_LOST | R | - | CTCSS lost | DS | [S0466 p.4] |
| 5 | VOX_FOUND | R | - | VOX voice found | DS | [S0466 p.4] |
| 4 | VOX_LOST | R | - | VOX voice lost | DS | [S0466 p.4] |
| 3 | SQUELCH_FOUND | R | - | Squelch opened (signal found) | DS | [S0466 p.4] |
| 2 | SQUELCH_LOST | R | - | Squelch closed (signal lost) | DS | [S0466 p.4] |
| 1 | FSK_RX_SYNC | R | - | FSK RX sync word matched | DS | [S0466 p.4] |
| 0 | (none) | R | - | not described | DS | [S0466 p.4] |

All 15 bit names above are the vendor's descriptions; the same layout appears in the implementation header [S0001 driver/bk4819-regs.h#L110-L124]. The 2020 V3 list labels bits 14 and 13 "Interrupt Enable" by copy-paste; they are status bits like the rest. [S0454 p.1]

## Values used in practice

| Value / action | Context | Conf. | Sources |
|---|---|---|---|
| write 0x0000 | clear the pending interrupt; used inside the interrupt poll loop and after FSK transfers | MULTI | [S0001 driver/bk4819.c#L863], [S0001 app/app.c#L512], [S0463 p.30], [S0086 src/bk4819.c#L222], [S0235 nicfw/bk4819/fsk.c#L11-L12] |
| loop: while REG_0C[0] = 1 { write REG_02 = 0; wait 1 ms } | drain pending interrupts after reset before configuring RX | SINGLE | [S0001 radio.c#L500-L507] |
| write REG_02 = 0 then read REG_02 | read-and-acknowledge: first clear, then read the flag word to see which sources fired | SINGLE | [S0001 app/app.c#L509-L513] |
| write REG_02 = 0x0008 | nicFW writes bit 3 after an FSK burst (effect not stated; any value clears) | SINGLE | [S0235 nicfw/bk4819/fsk.c#L83] |

## Notes

- Polling REG_0C is the normal way to detect that something is pending; the radio MCU interrupt pin is not used by the Quansheng UV-K5 firmware. The RT-470X stock firmware never reads REG_02 at all (only clears it) and polls REG_0C instead. [S0070 docs/bk4819.md#L283-L284] SINGLE
- Enable bits live in [REG_3F](REG_3F.md); stock/derived firmwares enable only the sources they need per mode (see that page).
- The DualTachyon-lineage handler reads REG_02 after clearing it; whether the cleared-then-read order returns the flags of the already-latched event (not zero) is implied by that working code. INFER (reasoning: the handler dispatches on the value read straight after the clear).
- agrif/uvk5-rust types this register with the same 15:1 flag order and names (bit 11 `tone_found`, bit 10 `tail_found`, bit 0 unused); it states that any write clears the flags. Independent lineage, agrees with the vendor table. [S0040 bk4819/src/registers.rs#L165-L222], [S0040 bk4819/src/registers.rs#L849-L868] MULTI

See also (source conflicts): [C014](../../conflicts.md#c014) REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost); [C056](../../conflicts.md#c056) REG_02 bit labels in the 2020 V3 list.
