---
reg: 0x59
chip: bk4829
name: FSK FIFO and control
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_59: FSK FIFO and control

Bit 15 clears the TX FIFO, bit 14 clears the RX FIFO (both: 1 = clear), bit 13 enables the FSK scrambler, bit 12 enables FSK RX, bit 11 enables FSK TX, bit 10 inverts received data, bit 9 inverts transmitted data, bits 7:4 give the preamble length (0 = 1 byte ... 15 = 16 bytes), bit 3 selects the sync length (1 = 4 bytes, 0 = 2 bytes) [S0486 p.32]. Reset 0x0000 [S0486 p.39]. K1 stock and K1 firmware use the base value 0x0068 (7-byte preamble, 4-byte sync) [S0005 App/driver/bk4829.c#L1123], [S0046 openocd/fw_annotated.c#L19202].

BK4819 equivalent: same ([REG_59](../../bk4819/registers/REG_59.md)). Identical definition and reset value [S0466 p.20-21].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CLR_TX_FIFO | RW | 0 | Clear TX FIFO, 1=clear | DS | [S0486 p.32] |
| 14 | CLR_RX_FIFO | RW | 0 | Clear RX FIFO, 1=clear | DS | [S0486 p.32] |
| 13 | FSK_SCRAMBLE_EN | RW | 0 | 1=Enable FSK Scramble | DS | [S0486 p.32] |
| 12 | FSK_RX_EN | RW | 0 | 1=Enable FSK RX | DS | [S0486 p.32] |
| 11 | FSK_TX_EN | RW | 0 | 1=Enable FSK TX | DS | [S0486 p.32] |
| 10 | FSK_RX_INVERT | RW | 0 | 1=Invert FSK data when RX | DS | [S0486 p.32] |
| 9 | FSK_TX_INVERT | RW | 0 | 1=Invert FSK data when TX | DS | [S0486 p.32] |
| 7:4 | FSK_PREAMBLE_LEN | RW | 0 | FSK Preamble Length Selection 0=1 byte; 1=2 bytes; 2=3 bytes; …; 15=16 bytes. | DS | [S0486 p.32] |
| 3 | FSK_SYNC_LEN | RW | 0 | FSK Sync Length Selection. 1=4 bytes (FSK Sync Byte 0,1,2,3) 0=2 bytes (FSK Sync Byte 0,1) | DS | [S0486 p.32] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0068 | Base: preamble 7 bytes, sync 4 bytes; everything else off | MULTI | [S0005 App/driver/bk4829.c#L1123], [S0046 openocd/fw_annotated.c#L19202] |
| 0x8068, then 0x0068 | Clear the TX FIFO (bit 15 pulse) before loading words | MULTI | [S0005 App/driver/bk4829.c#L1700], [S0046 openocd/fw_annotated.c#L19242], [S0084 drivers/bk4829/src/tx.rs#L197-L198] |
| 0x2868 | Start FSK TX with the scrambler enabled (bits 13 and 11) | MULTI | [S0005 App/driver/bk4829.c#L1710], [S0046 openocd/fw_annotated.c#L19254], [S0436] |
| 0x0868 | Start FSK TX with the scrambler off (bit 11 only): required for unscrambled preambles such as POCSAG | SINGLE | [S0436], [S0005 App/driver/bk4829.c#L1824] |
| 0x4068, then 0x3068 | Receive: clear the RX FIFO (bit 14), then enable RX (bit 12) with the scrambler (bit 13) | MULTI | [S0005 App/driver/bk4829.c#L1733], [S0005 App/driver/bk4829.c#L1739], [S0046 openocd/fw_annotated.c#L19224], [S0046 openocd/fw_annotated.c#L19225] |

## Notes

- The hardware scrambler on bit 13 randomises the preamble; send POCSAG-like unscrambled data with bit 13 clear [S0436]. SINGLE
- TX sequence: enable the TX-finished interrupt in REG_3F, pulse bit 15, load the FIFO words through REG_5F, set the TX enable bit, wait for the TX-finished interrupt, write REG_02 = 0 and reset [S0005 App/driver/bk4829.c#L1698-L1715], [S0084 drivers/bk4829/src/tx.rs#L194-L202]. MULTI
- RX sequence: clear the RX FIFO, then enable RX; on FIFO-almost-full read REG_5E[2:0] words from REG_5F, on RX-finished read the rest, and check REG_0B bit 4 for CRC [S0084 drivers/bk4829/src/lib.rs#L605-L627]. SINGLE

