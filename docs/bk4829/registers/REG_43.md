---
reg: 0x43
chip: bk4829
name: IF filter bandwidth and demodulator gain
access: RW
reset: 0x4048
documented_by_vendor: true
---

# REG_43: IF filter bandwidth and demodulator gain

Receive IF filter and TX LPF selection [S0486 p.24-25]: bits 14:12 RF filter bandwidth, bits 11:9 RF filter bandwidth when the signal is weak (both code 000 = 2.0 kHz, 001 = 2.5, 010 = 3.0, 011 = 3.5, 100 = 4.0, 101 = 4.5, 110 = 5.0, 111 = 5.5 kHz; multiplied by 2 when bit 5 is set), bits 8:6 AF TX LPF2 bandwidth (000 = 3 kHz, 001 = 2.5, 010 = 2.75, 011 = 3.5, 100 = 5.5, 101 = 5.0, 110 = 4.5, 111 = 4 kHz), bits 5:4 bandwidth mode (00 = 12.5 kHz, 01 = 6.25 kHz, 10 = 25/20 kHz), bit 2 gain after FM demodulation (1 = 6 dB). Reset 0x4048 [S0486 p.38].

BK4819 equivalent: differs (see below) ([REG_43](../../bk4819/registers/REG_43.md)). Same bit layout, different bandwidth tables: BK4819 uses 1.7 kHz ... 4.5 kHz for the two RF filter fields and 3 ... 4.5 kHz for the TX LPF2 [S0466 p.16-17]; the BK4829 table runs 2 ... 5.5 kHz and 2.5 ... 5.5 kHz.

Reset value (whole word): 0x4048 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:12 | RF_FILTER_BW | RW | 0b100 | RF filter bandwidth (Apass 0.1 dB): 000 = 2 kHz, 001 = 2.5, 010 = 3, 011 = 3.5, 100 = 4, 101 = 4.5, 110 = 5, 111 = 5.5 kHz; doubled if bit 5 = 1 | DS | [S0486 p.24-25] |
| 11:9 | RF_FILTER_BW_WEAK | RW | 0b000 | RF filter bandwidth when the signal is weak, same codes as 14:12; doubled if bit 5 = 1. The vendor rows for codes 110 and 111 show overwritten values (4.25 / 5.0 and 4.5 / 5.5); the mentanah header reads 5.0 and 5.5 kHz | DS | [S0486 p.24-25] |
| 8:6 | AF_TX_LPF2_BW | RW | 0b001 | AF TX LPF2 bandwidth (Apass 1 dB): 000 = 3 kHz, 001 = 2.5, 010 = 2.75, 011 = 3.5, 100 = 5.5, 101 = 5.0, 110 = 4.5, 111 = 4 kHz | DS | [S0486 p.24-25] |
| 5:4 | BW_MODE | RW | 0b00 | Bandwidth mode: 00 = 12.5 kHz, 01 = 6.25 kHz, 10 = 25/20 kHz | DS | [S0486 p.24-25] |
| 2 | FM_DEMOD_GAIN | RW | 0 | Gain after FM demodulation: 1 = 6 dB, 0 = 0 dB | DS | [S0486 p.24-25] |
| 3, 1:0 | (undocumented) | RW | - | Bit 3 is 1 in the reset value 0x4048 and in every written bandwidth value | INFER | [S0486 p.38] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3028 | Wide (25 kHz): RF 3.5 kHz doubled, weak 2 kHz doubled, TX LPF2 3 kHz, mode 25/20 kHz; K1 armel and RT-950 Pro stock | MULTI | [S0005 App/driver/bk4829.c#L692], [S0084 drivers/bk4829/src/lib.rs#L409], [S0095 v7/board/bk4829.c#L339] |
| 0x4048 | Narrow (12.5 kHz): equals the reset value; K1 armel, K1 stock, UV-K10 Pro; also the spectrum listening width | MULTI | [S0005 App/driver/bk4829.c#L700], [S0046 openocd/fw_annotated.c#L19557], [S0095 v7/board/bk4829.c#L339] |
| 0x4008 | Narrow, RT-950 Pro stock: bit 6 (TX LPF2 2.5 kHz) clear versus 0x4048 | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L409] |
| 0x2058 / 0x205C | 6.25 kHz mode (K1 armel 0x2058; deltafw 0x205C) | SINGLE | [S0005 App/driver/bk4829.c#L708], [S0538 src/drivers/bsp/bk4829.c#L725] |
| 0x345C | AM preset: RF 3.5, weak 3.0, TX LPF2 2.5 kHz, 6.25 kHz mode, bit 2 set | MULTI | [S0005 App/driver/bk4829.c#L718], [S0095 v7/board/bk4829.c#L337] |
| 0x005C | USB receive width (UV-K10 Pro) | SINGLE | [S0095 v7/board/bk4829.c#L338] |
| 0x5A20 | Data-mode 25 kHz receive (bench tool) | SINGLE | [S0083 manual/37-terminal-cps.md#L174] |
| 0x7E28 | Documented maximum (5.5 kHz RF fields doubled) tried for 88-108 MHz broadcast receive | SINGLE | [S0274 App/driver/bk4829.c#L1262-L1264] |

## Notes

- The wide value 0x3028 and narrow 0x4008 are written with every TX frequency at key-up on the RT-950 Pro [S0083 manual/15-transmitting.md#L145]. SINGLE
- A bit-3-only difference matters for no documented behaviour; bit 3 is set in all values. INFER
- Airband AM on 8.33 kHz channels uses 0x4008 (narrow) in one firmware because the wide filter passed a neighbour channel [S0083 manual/09-vfo.md#L39]. SINGLE

See also (source conflicts): [C023](../../conflicts.md#c023) TX low-pass LPF2 (REG_43<8:6>) selection; [C053](../../conflicts.md#c053) BK4829 vendor reset values: field table vs full-word default table.
