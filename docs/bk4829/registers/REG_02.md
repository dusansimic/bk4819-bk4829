---
reg: 0x02
chip: bk4829
name: Interrupt status
access: R
reset: unknown
documented_by_vendor: true
---

# REG_02: Interrupt status

Read-only interrupt flags, bits 15:1 [S0486 p.3-4]. Software polls REG_0C bit 0 (interrupt request) first; if it is set, it writes 0 to REG_02 and then reads REG_02 to get the pending flags [S0084 drivers/bk4829/src/lib.rs#L493], [S0084 drivers/bk4829/src/lib.rs#L496-L497], [S0095 v7/board/bk4829.c#L692-L693]. Each flag has an enable at the same bit position in REG_3F.

BK4819 equivalent: same ([REG_02](../../bk4819/registers/REG_02.md)). Same fifteen flags and positions [S0466 p.4].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | FSK_TX_FINISHED_IRQ | R | - | FSK Tx Finished Interrupt. | DS | [S0486 p.3] |
| 14 | FSK_FIFO_ALMOST_EMPTY_IRQ | R | - | FSK FIFO Almost Empty Interrupt Enable. | DS | [S0486 p.3] |
| 13 | FSK_RX_FINISHED_IRQ | R | - | FSK Rx Finished Interrupt Enable. | DS | [S0486 p.3] |
| 12 | FSK_FIFO_ALMOST_FULL_IRQ | R | - | FSK FIFO Almost Full Interrupt. | DS | [S0486 p.3] |
| 11 | DTMF_5TONE_FOUND_IRQ | R | - | DTMF/5TONE Found Interrupt. | DS | [S0486 p.3] |
| 10 | CTCSS_CDCSS_TAIL_FOUND_IRQ | R | - | CTCSS/CDCSS Tail Found Interrupt. | DS | [S0486 p.3] |
| 9 | CDCSS_FOUND_IRQ | R | - | CDCSS Found Interrupt. | DS | [S0486 p.3] |
| 8 | CDCSS_LOST_IRQ | R | - | CDCSS Lost Interrupt. | DS | [S0486 p.3] |
| 7 | CTCSS_FOUND_IRQ | R | - | CTCSS Found Interrupt. | DS | [S0486 p.3] |
| 6 | CTCSS_LOST_IRQ | R | - | CTCSS Lost Interrupt. | DS | [S0486 p.3] |
| 5 | VOX_FOUND_IRQ | R | - | VoX Found Interrupt. | DS | [S0486 p.3] |
| 4 | VOX_LOST_IRQ | R | - | VoX Lost Interrupt. | DS | [S0486 p.3] |
| 3 | SQL_FOUND_IRQ | R | - | Squelch Found Interrupt. | DS | [S0486 p.4] |
| 2 | SQL_LOST_IRQ | R | - | Squelch Lost Interrupt. | DS | [S0486 p.4] |
| 1 | FSK_RX_SYNC_IRQ | R | - | FSK Rx Sync Interrupt. | DS | [S0486 p.4] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 | `BK4819_SendFSKData`, `BK4819_PrepareFSKReceive`, `RADIO_SetupRegisters` (+10 more) | MULTI | [S0005 App/driver/bk4829.c#L1715], [S0046 openocd/fw_annotated.c#L5878], [S0084 drivers/bk4829/src/lib.rs#L496], [S0170 src/drivers/src/bk4829.rs#L463], [S0095 v7/board/bk4829.c#L692] |

## Notes

- The vendor table words the bit 14 and bit 13 rows as "Interrupt Enable" ([S0486 p.3-4]); the same rows in the BK4819 document carry no "Enable" wording [S0466 p.4], and the enables live in REG_3F. Treated as a wording slip. INFER
- Naming of the "found"/"lost" pairs is ambiguous. For squelch, three independent implementations treat bit 2 (vendor name "Squelch Lost") as the squelch-open event and bit 3 ("Squelch Found") as squelch-closed: [S0095 v7/board/bk4829.c#L72], [S0095 v7/board/bk4829.c#L899-L904], [S0170 src/drivers/src/bk4829.rs#L473-L478] and the Renode model [S0533 sim/renode/PY32_BK4819.cs#L415-L416]. A Rust driver instead names bit 3 "SQ_OPEN" ([S0084 drivers/bk4829/src/lib.rs#L113-L114]). For CTCSS/CDCSS, the vendor names (bit 7 CTCSS found, bit 6 lost, bit 9 CDCSS found, bit 8 lost) are used by [S0170 src/drivers/src/bk4829.rs#L481-L493] and [S0084 drivers/bk4829/src/lib.rs#L107-L110], while the UV-K10 Pro firmware swaps them (bit 6 = CTCSS found, bit 7 = lost, bit 8 = DCS found, bit 9 = DCS lost) [S0095 v7/board/bk4829.c#L72-L73]. CONFLICT (see [C014](../../conflicts.md#c014), topic "REG_02 found/lost polarity")
- A decoded DTMF/5-tone symbol is fetched from REG_0B after bit 11 is seen [S0095 v7/board/bk4829.c#L873-L875]. SINGLE
- Some firmware retries the read after 180 ms when REG_0C reports an interrupt but REG_02 reads zero [S0095 v7/board/bk4829.c#L840-L865]. SINGLE

