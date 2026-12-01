---
reg: 0x72
chip: bk4829
name: Tone 2 / FSK frequency word
access: RW
reset: 0x2854
documented_by_vendor: true
---

# REG_72: Tone 2 / FSK frequency word

Tone 2 and FSK baud-rate frequency word: frequency (Hz) x 10.32444 (13/26 MHz) or x 10.48576 [S0486 p.35]. Reset 0x2854 [S0486 p.39]. For FSK this register sets the modulation rate: 0x3065 = 1200 Hz, 0x60CB = 2400 Hz (our arithmetic: 12389 / 10.32444 = 1200.0, 24779 / 10.32444 = 2400.0).

BK4819 equivalent: same ([REG_72](../../bk4819/registers/REG_72.md)). Identical definition and reset value [S0466 p.22].

Reset value (whole word): 0x2854 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | TONE2_FREQ_WORD | RW | 0x2854 | TONE2/FSK frequency control word =freq(Hz)* 10.32444 for XTAL 13M/26M or =freq(Hz)* 10.48576 for XTAL 12.8M/19.2M/25.6M/38.4M. | DS | [S0486 p.35] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3065 | 1200 baud FSK (K1 AirCopy; also K1 stock) | MULTI | [S0005 App/driver/bk4829.c#L1111], [S0046 openocd/fw_annotated.c#L19063] |
| 0x60CB | 2400 baud 2-FSK receive (RT-950 Pro / SoTTo) | SINGLE | [S0438] |
| 0x60CA | Doubling the 1200 baud word did not work for TX on the K1 | SINGLE | [S0005 App/driver/bk4829.c#L1099-L1101] |

## Notes

- DTMF frequencies are written to REG_71/REG_72 as two tone words (row/column) [S0005 App/driver/bk4829.c#L1342]. MULTI

See also (source conflicts): [C040](../../conflicts.md#c040) FFSK 1200/2400 (REG_58 mode 011) and 2400 baud FSK.
