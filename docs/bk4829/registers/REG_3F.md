---
reg: 0x3F
chip: bk4829
name: Interrupt enables
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_3F: Interrupt enables

One enable bit per interrupt flag of REG_02, at the same bit position (bit 15 FSK TX finished ... bit 1 FSK RX sync) [S0486 p.21-23]. Reset 0x0000 [S0486 p.40].

BK4819 equivalent: same ([REG_3F](../../bk4819/registers/REG_3F.md)). Identical definition [S0466 p.14-16].

Reset value (whole word): 0x0000 [S0486 p.40] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | FSK_TX_FINISHED_IRQ_EN | RW | 0 | FSK Tx Finished Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.21] |
| 14 | FSK_FIFO_ALMOST_EMPTY_IRQ_EN | RW | 0 | FSK FIFO Almost Empty Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.22] |
| 13 | FSK_RX_FINISHED_IRQ_EN | RW | 0 | FSK Rx Finished Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.22] |
| 12 | FSK_FIFO_ALMOST_FULL_IRQ_EN | RW | 0 | FSK FIFO Almost Full Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.22] |
| 11 | DTMF_5TONE_FOUND_IRQ_EN | RW | 0 | DTMF/5TONE Found Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.22] |
| 10 | CTCSS_CDCSS_TAIL_FOUND_IRQ_EN | RW | 0 | CTCSS/CDCSS Tail Found Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.22] |
| 9 | CDCSS_FOUND_IRQ_EN | RW | 0 | CDCSS Found Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.22] |
| 8 | CDCSS_LOST_IRQ_EN | RW | 0 | CDCSS Lost Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.22] |
| 7 | CTCSS_FOUND_IRQ_EN | RW | 0 | CTCSS Found Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.22] |
| 6 | CTCSS_LOST_IRQ_EN | RW | 0 | CTCSS Lost Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.23] |
| 5 | VOX_FOUND_IRQ_EN | RW | 0 | VoX Found Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.23] |
| 4 | VOX_LOST_IRQ_EN | RW | 0 | VoX Lost Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.23] |
| 3 | SQL_FOUND_IRQ_EN | RW | 0 | Squelch Found Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.23] |
| 2 | SQL_LOST_IRQ_EN | RW | 0 | Squelch Lost Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.23] |
| 1 | FSK_RX_SYNC_IRQ_EN | RW | 0 | FSK Rx Sync Interrupt Enable. 1=Enable; 0=Disable. | DS | [S0486 p.23] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 | No interrupts; K1 init, also after FSK/receive | MULTI | [S0005 App/driver/bk4829.c#L201], [S0046 openocd/fw_annotated.c#L5887], [S0129 src/drivers/bk48x9/bk4829.c#L194] |
| 0x07FE | RT-950 Pro stock start-up: bits 10:1 enabled (tail, CDCSS found/lost, CTCSS found/lost, VOX found/lost, squelch found/lost, FSK sync) | MULTI | [S0096 src/drivers/bk4829.c#L205], [S0084 drivers/bk4829/src/lib.rs#L125] |
| 0x8000 | FSK TX finished only (K1 FSK send) | SINGLE | [S0005 App/driver/bk4829.c#L1699] |
| FSK_RX_FINISHED + FSK_FIFO_ALMOST_FULL | FSK receive: bits 13 and 12 (0x3000), K1 stock also 0x3000 | MULTI | [S0005 App/driver/bk4829.c#L1728], [S0046 openocd/fw_annotated.c#L19223] |

## Notes

- Bit 1 (FSK RX sync) is added by the Rust driver when FSK receive is armed together with bits 13 and 12 [S0084 drivers/bk4829/src/lib.rs#L609]. SINGLE
- VOX enables bits 5:4 (0x30) in the UV-K10 Pro firmware [S0095 v7/board/bk4829.c#L639]. SINGLE

