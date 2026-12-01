---
reg: 0x5F
chip: bk4819
name: FSK word input/output (FIFO port)
access: RW
reset: unknown
documented_by_vendor: true
---

# REG_5F: FSK FIFO data port

Writing a 16-bit word pushes it into the TX FIFO (128 words); reading pops a word from the RX FIFO (8 words). Reset value is "x" (undefined) [S0466 p.21] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FSK_DATA | RW | x | FSK word input/output; TX FIFO write, RX FIFO read | DS | [S0466 p.21], [S0463 p.19] |

## Values used in practice

| Context | Description | Conf. | Sources |
|---|---|---|---|
| TX | After clearing the TX FIFO via REG_59<15>, write N words with REG_5F, wait ~20 ms, enable TX; the K5 aircopy sends 36 words (72 bytes) | MULTI | [S0001 driver/bk4819.c#L844-L853], [S0086 src/bk_fsk.c#L52-L64] |
| RX | On "almost full" (REG_02 FIFO-almost-full), read 4 words from REG_5F in a loop; K5 app reads one word per call | MULTI | [S0086 src/bk_fsk.c#L80-L120], [S0001 app/app.c#L576] |
| Roger/MDC1200 TX | 7 words for the roger tone sequence; messenger sends fixed-length frames | SINGLE | [S0001 driver/bk4819.c#L925] |

## Notes

- The FIFO words are big-endian pairs of data bytes as framed by the firmware; the hardware adds preamble, sync, optional CRC [S0463 p.17] INFER.
- The BK4829 table lists the same FIFO sizes (128-word TX, 8-word RX) [S0486 p.33].
