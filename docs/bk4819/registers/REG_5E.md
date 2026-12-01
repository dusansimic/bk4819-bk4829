---
reg: 0x5E
chip: bk4819
name: FSK FIFO thresholds
access: RW
reset: 0x3204
documented_by_vendor: true
---

# REG_5E: FSK FIFO almost-empty / almost-full thresholds

Thresholds for the FSK FIFO interrupts: TX FIFO (128 words) almost-empty, RX FIFO (8 words) almost-full. Reset 0x3204 [S0466 p.26] DS; the field defaults are 64 and 4 [S0466 p.21].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:3 | TX_FIFO_AE_THR | RW | 64 | FSK TX FIFO (total 128 words) almost-empty threshold | DS | [S0466 p.21] |
| 2:0 | RX_FIFO_AF_THR | RW | 4 | FSK RX FIFO (total 8 words) almost-full threshold | DS | [S0466 p.21] |
| 15:10 | (undocumented) | RW | 0xC | Reset 0x3204 has bits 13:12 = 11 | SINGLE | [S0466 p.26] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0201 | MDC1200 RX: TX threshold 64, RX almost-full threshold 1 (word-by-word interrupt) | SINGLE | [S0128 driver/bk4819.c#L2283] |

## Notes

- K5 aircopy and demo RX leave REG_5E at reset (4 words per almost-full event); the vendor demo's receive loop reads 4 words per interrupt [S0086 src/bk_fsk.c#L80-L120].
- Related: [REG_3F](REG_3F.md) bits 14 (almost empty) and 12 (almost full) enable the interrupts.
