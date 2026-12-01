---
reg: 0x43
chip: bk4819
name: RX filter bandwidth / bandwidth mode
access: RW
reset: 0x4048
documented_by_vendor: true
---

# REG_43: RX filter bandwidth and bandwidth mode

Selects the receive channel-filter bandwidth (normal and weak-signal), the TX audio LPF2 bandwidth, the channel-spacing mode (which also doubles the filter widths and the IF) and a 6 dB demodulator gain. Reset 0x4048 [S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:12 | RF_FILTER_BW | RW | 0b100 | RF filter bandwidth (Apass 0.1 dB): 000=1.7 kHz, 001=2, 010=2.5, 011=3, 100=3.75, 101=4, 110=4.25, 111=4.5 kHz. Doubled when bit 5 = 1 | DS | [S0466 p.16], [S0463 p.39] |
| 11:9 | RF_FILTER_BW_WEAK | RW | 0b000 | Filter bandwidth used when the signal is weak; same code table as 14:12; doubled when bit 5 = 1 | DS | [S0466 p.16-17], [S0463 p.39] |
| 8:6 | AF_TX_LPF2_BW | RW | 0b001 | AF TX LPF2 bandwidth (Apass 1 dB): 000=3 kHz (25 kHz spacing), 001=2.5 kHz (12.5 kHz spacing), 010=2.75, 011=3.5, 100=4.5, 101=4.25, 110=4, 111=3.75 kHz | DS | [S0466 p.17], [S0463 p.9] |
| 5:4 | BW_MODE | RW | 0b00 | Bandwidth mode: 00 = 12.5k, 01 = 6.25k, 10 = 25k/20k. Bit 5 also doubles the RF filter widths and the REG_3D IF | DS | [S0466 p.17], [S0454 p.6-7] |
| 2 | FM_DEMOD_GAIN | RW | 0 | Gain after FM demodulation: 1 = 6 dB, 0 = 0 dB | DS | [S0466 p.17] |
| 15, 3, 1:0 | (undocumented) | RW | 0,1,0 | Reset value 0x4048 has bit 3 = 1; firmware keeps bit 3 = 1 in all profiles and calls bit 15 and bits 1:0 unknown | SINGLE | [S0003 driver/bk4819.c#L560-L610] |

Differences between vendor revisions: S0454, S0471 and S0466 give identical tables for this register [S0454 p.7][S0471 p.10-11][S0466 p.16-17]. The BK4829 table is different (RF bandwidth codes start at 2 kHz and step 0.5 kHz up to 5.5 kHz; LPF2 codes 100..111 = 5.5, 5.0, 4.5, 4 kHz; reset 0x4048) [S0486 p.24-25] DS, see docs/bk4829/registers/REG_43.md.

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3028 | Wide (25 kHz) filter: RF 3 kHz x2, LPF2 3 kHz, BW mode 25k/20k | MULTI | [S0001 driver/bk4819.c#L295], [S0086 src/bk_driver.c#L117], [S0211 reconstructed/radio/bk4819.c#L211] |
| 0x4048 | Narrow (12.5 kHz) filter, also the reset value | MULTI | [S0001 driver/bk4819.c#L297], [S0086 src/bk_driver.c#L113], [S0211 reconstructed/radio/bk4819.c#L210] |
| 0x205C | 6.25 kHz mode: RF 2.5 kHz, LPF2 2.5 kHz, BW mode 01 | MULTI | [S0086 src/bk_driver.c#L121], [S0211 reconstructed/radio/bk4819.c#L212] |
| 0x2028 | Alternative 25 kHz setting (RF 5 kHz) | MULTI | [S0086 src/bk_driver.c#L125], [S0211 reconstructed/radio/bk4819.c#L213] |
| 0x41A8 / 0x4008 / 0x3658 | Wide / narrow / 6.25 kHz values composed field by field (egzumer family); weak-signal field adds (4<<9) or (2<<9) variants | SINGLE | [S0003 driver/bk4819.c#L563-L663] |
| 0x7E48 | Widest IF filter used by one stock mode (value from stock C62 reconstruction) | SINGLE | [S0211 reconstructed/radio/bk4819.c#L228] |
| 0x0048 | AM mode in the stock C62 profile | SINGLE | [S0211 reconstructed/radio/bk4819.c#L405] |

(The 0x41A8/0x4008/0x3658 values are our arithmetic from the field-by-field composition in the cited function: wide = (4<<12)|(6<<6)|(2<<4)|(1<<3); narrow = (4<<12)|(1<<3); 6.25k = (3<<12)|(3<<9)|(1<<6)|(1<<4)|(1<<3).)

## Notes

- Spectrum/scanner code saves and restores this register and writes bandwidth-table values for scan vs listen [S0003 app/spectrum.c#L352-L354].
- Relation to IF: REG_3D (IF selection) is doubled when REG_43<5> = 1 [S0454 p.6].
- Related: [REG_40](REG_40.md).
- The Chinese application note describes the channel-spacing helper as supporting 12.5 / 25 / 6.25 / 20 kHz, and gives the same RF-filter bandwidth table (1.7 to 4.5 kHz, doubled when bit 5 = 1) for both the normal and the weak-signal field. [S0453 p.20-21] DS

See also (source conflicts): [C023](../../conflicts.md#c023) TX low-pass LPF2 (REG_43<8:6>) selection; [C060](../../conflicts.md#c060) Other incorrect source comments and code behaviour.
