---
reg: 0x5F
chip: bk4829
name: FSK word input/output
access: RW
reset: unknown
documented_by_vendor: true
---

# REG_5F: FSK word input/output

FSK FIFO port: write words to fill the TX FIFO, read words from the RX FIFO [S0486 p.33]. Reset is undefined (printed as x) [S0486 p.40]. Words are 16 bits.

BK4819 equivalent: same ([REG_5F](../../bk4819/registers/REG_5F.md)). Same function [S0466 p.21].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FSK_FIFO_PORT | RW | x | FSK word input/output port (TX FIFO write, RX FIFO read); reset undefined | DS | [S0486 p.33] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- The BK4829 returns the first byte of a received word in the other byte position than an FD6818-based pager radio, so portable receivers must swap the bytes [S0438]. SINGLE
- A lost almost-full interrupt can leave several words in the FIFO; read the number given by REG_5E[2:0] each time [S0438]. SINGLE

