# Receive RF filter, channel bandwidth and AF filters (BK4829)

## Summary

REG_43 keeps the same bit layout as on the BK4819 but the code-to-bandwidth tables changed:
the RF filter codes now span 2.0 to 5.5 kHz in 0.5 kHz steps (BK4819: 1.7 to 4.5 kHz,
irregular) and the TX LPF2 codes 100..111 are 5.5, 5.0, 4.5, 4.0 kHz (BK4819: 4.5, 4.25, 4.0,
3.75). Because every firmware keeps writing the same literal words (0x3028, 0x4048 ...), the
same word selects a somewhat wider filter on a BK4829. BK4819 page
`docs/bk4829/features/filters-bandwidth.md`: **does not apply** to REG_43 values. The AF
filter disable bits in REG_2B apply unchanged. [S0486 p.24-25] [S0466 p.16-17] DS

## Registers involved

[REG_43](../registers/REG_43.md), [REG_2B](../registers/REG_2B.md), [REG_47](../registers/REG_47.md) bit 0,
[REG_54](../registers/REG_54.md)/[REG_55](../registers/REG_55.md), [REG_44](../registers/REG_44.md)/[REG_45](../registers/REG_45.md),
[REG_74](../registers/REG_74.md)/[REG_75](../registers/REG_75.md), [REG_7E](../registers/REG_7E.md) <5:0>.

## REG_43 fields (vendor)

| Bits | Meaning | BK4829 codes 000..111 | BK4819 codes 000..111 | Conf. | Sources |
|---|---|---|---|---|---|
| 14:12 | RF filter bandwidth (Apass 0.1 dB) | 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5 kHz | 1.7, 2.0, 2.5, 3.0, 3.75, 4.0, 4.25, 4.5 kHz | DS | [S0486 p.24] [S0466 p.16] |
| 11:9 | RF bandwidth when the signal is weak | same list as 14:12 (the BK4829 text prints 110 and 111 with stray "4.25" / "4.5" characters) | same list as 14:12 | DS | [S0486 p.24-25] [S0466 p.16-17] |
| 8:6 | AF TX LPF2 (Apass 1 dB) | 000 3.0, 001 2.5, 010 2.75, 011 3.5, 100 5.5, 101 5.0, 110 4.5, 111 4.0 kHz | 000 3.0, 001 2.5, 010 2.75, 011 3.5, 100 4.5, 101 4.25, 110 4.0, 111 3.75 kHz | DS | [S0486 p.25] [S0466 p.17] |
| 5:4 | BW mode: 00 = 12.5 kHz, 01 = 6.25 kHz, 10 = 25/20 kHz | same | same | DS | [S0486 p.25] [S0466 p.17] |
| 5 | when 1 the two RF bandwidths are doubled (the bit is also the low bit of the mode 10 code) | same | same | DS | [S0486 p.24] |
| 2 | gain after FM demodulation: 1 = 6 dB | same | same | DS | [S0486 p.25] [S0466 p.17] |
| 3, 1:0 | undocumented | undocumented | undocumented | DS | [S0486 p.24-25] |

Reset value 0x4048 on both chips. [S0486 p.38] [S0466 p.25] DS

## Worked decodes of words used in practice

Computed from the tables above. "BK4819 reading" is what the same word means on a BK4819.

| Word | Used by | RF / weak RF, BK4829 | LPF2 | Mode | Bit 3 | BK4819 reading (RF / weak) | Conf. | Sources |
|---|---|---|---|---|---|---|---|---|
| 0x3028 | wide (25 kHz) in K5, K1, K10 Pro, RT-950 stock; AM in Ferrite | 3.5 x2 = 7.0 / 2.0 x2 = 4.0 kHz | 3.0 | 25 kHz | 1 | 6.0 / 3.4 | MULTI | [S0001 driver/bk4819.c#L295] [S0095 v7/board/tx_board.c#L122] [S0214 source/custom/voice_tx_registers.hpp#L11] [S0083 manual/09-vfo.md#L39] |
| 0x4048 | narrow in K5, K1, K10 Pro stock; reset value | 4.0 / 2.0 kHz | 2.5 | 12.5 kHz | 1 | 3.75 / 1.7 | MULTI | [S0001 driver/bk4819.c#L297] [S0095 v7/board/tx_board.c#L122] [S0005 App/driver/bk4829.c#L695-L702] |
| 0x4008 | narrow in RT-950 stock (Ferrite, S0214), NAM (airband 8.33 kHz) | 4.0 / 2.0 kHz | 3.0 | 12.5 kHz | 0 | 3.75 / 1.7 | MULTI | [S0214 source/custom/voice_tx_registers.hpp#L11] [S0084 drivers/bk4829/src/lib.rs#L183-L184] [S0084 drivers/bk4829/src/lib.rs#L408-L409] [S0083 manual/15-transmitting.md#L145] |
| 0x2058 | K1 6.25 kHz preset | 3.0 / 2.0 kHz | 2.5 | 6.25 kHz | 1 | 2.5 / 1.7 | SINGLE | [S0005 App/driver/bk4829.c#L703-L710] |
| 0x345C | K1 stock AM preset | 3.5 / 3.0 kHz | 2.5 | 6.25 kHz | 1, bit 2 = 1 | 3.0 / 2.5 | SINGLE | [S0005 App/driver/bk4829.c#L711-L720] |
| 0x5A20 | stock RT-950 "25 kHz data mode" | 4.5 x2 = 9.0 / 4.5 x2 = 9.0 kHz | 3.0 | 25 kHz | 0 | 7.5 / 7.5 | SINGLE | [S0083 manual/37-terminal-cps.md#L174] |
| 0x0058 | briand fork "narrowest" for CW / narrow USB | 2.0 / 2.0 kHz | 2.5 | 6.25 kHz | 1 | 1.7 / 1.7 | SINGLE | [S0534 App/driver/bk4829.c#L713-L718] |
| 0x47A8, 0x7800 | dikei100 fork digital wide / digital narrow (with REG_2B and REG_7E changes below) | 8.0 / 7.0 kHz; 5.5 / 4.0 kHz | 4.5; 3.0 | 25 kHz; 12.5 kHz | 1; 0 | 7.5 / 6.0; 4.5 / 3.0 | SINGLE | [S0535 App/driver/bk4829.c#L692-L713] |
| 0x3648 | superogira fork APRS receive | 3.5 / 3.5 kHz | 2.5 | 12.5 kHz | 1 | 3.0 / 3.0 | SINGLE | [S0537 App/driver/bk4829.c#L1594-L1623] |
| 0x7E28 | uvk-gogu RDS probe "maximum documented" (5.5 kHz, doubled: 11 kHz) | 11.0 / 11.0 kHz | 3.0 | 25 kHz | 1 | 9.0 / 9.0 | SINGLE | [S0274 App/driver/bk4829.c#L1174-L1183] [S0274 App/driver/bk4829.c#L1264] |

Ferrite also writes REG_43 with every key-up: 0x3028 wide, 0x4008 narrow, from the keyed slot's
own bandwidth, "whatever the chip last held". [S0083 manual/15-transmitting.md#L145] [S0214 source/custom/voice_tx_registers.hpp#L64] MULTI
Ferrite found that for 8.33 kHz airband channels the narrow filter word 0x4008 rejects a
neighbour on both sides while 0x3028 passes it at full strength. [S0083 manual/09-vfo.md#L39] SINGLE

## AF filters

| Fact | Conf. | Sources |
|---|---|---|
| REG_2B<10> RX HPF300 disable, <9> RX LPF3K disable, <8> RX de-emphasis disable, <2> TX HPF300 disable, <1> TX LPF1 disable, <0> TX pre-emphasis disable (1 = filter off). Same bits as BK4819. | DS | [S0486 p.11-12] [S0466 p.8-9] |
| BK4819 REG_2B<15:14> (DC cancellation after demodulation, reset 0xC000) do not exist in the BK4829 table (reset 0x0000). | DS | [S0466 p.8] [S0486 p.11] |
| Ferrite voice receive writes REG_2B = 0x0000 (all filters on); AM and the APRS data profile write 0x0500 (RX HPF300 off, LPF3K on, de-emphasis off). | MULTI | [S0084 drivers/bk4829/src/lib.rs#L171-L175] [S0084 drivers/bk4829/src/lib.rs#L631-L636] [S0083 manual/25-aprs.md#L196] [S0046 openocd/fw_annotated.c#L19028-L19035] |
| K1 stock AM writes REG_2B = 0x0400 (RX HPF300 off only); Ferrite AM uses 0x0500. | CONFLICT ([C046](../../conflicts.md#c046)) | [S0046 openocd/fw_annotated.c#L19034] [S0084 drivers/bk4829/src/lib.rs#L171-L175] [S0084 drivers/bk4829/src/lib.rs#L631-L636] |
| Fusion's RX audio presets use REG_2B values 0x000 / 0x300 / 0x400 / 0x500 for bits 10:8; value 0x700 turns all three RX filters off but leaks CTCSS; a user found 0x300 sounded clearer than stock. Odd/even digit = emphasis, +2 = LPF, +4 = HPF. | SINGLE | [S0005 App/radio.c#L60-L117] [S0431] |
| Data-mode TX filter profiles (REG_2B[2:0] = 100: TX HPF off, pre-emphasis and LPF on; 111: all three off, measured falling 6 dB/octave above about 150 Hz); with REG_47<0> = 1 and the soft limiter off (REG_2F<7:5> = 000) the 3.1 kHz wall disappears. | SINGLE | [S0083 manual/37-terminal-cps.md#L125-L131] |
| REG_54/55 (RX) and REG_44/45 (TX) 300 Hz response coefficients (reset 0x9009 / 0x31A9) and REG_74/75 3 kHz coefficients (0xF50B) exist on both chips; stock RT-950 writes 0x91C1/0x3040 to 44/45/54/55 and 0xDF22/0xE61C to 74/75. | MULTI | [S0486 p.26] [S0486 p.30] [S0214 source/custom/voice_rx.hpp#L26-L27] [S0147 Source/radio.c#L30-L32] |
| dikei100 digital profiles also clear REG_7E<5:0> (DC filter bandwidths for TX mic and RX IF) and set REG_2B low bits 2:0 and 10:8 to 111 for flat response; REG_7E<5:3> / <2:0> = 000 means DC filter bypass in the vendor text. | SINGLE | [S0535 App/driver/bk4829.c#L692-L713] [S0486 p.37] |

## Procedure: set channel bandwidth

1. Choose the word from the table above for the intended filter (wide 0x3028, narrow 0x4048 or
   0x4008 as the platform does). Write REG_43. [S0084 drivers/bk4829/src/lib.rs#L408-L409] [S0005 App/driver/bk4829.c#L634-L727] MULTI
2. Write it with every RX tune and every TX tune (TX restores the keyed slot's word).
   [S0083 manual/15-transmitting.md#L145] SINGLE

## Open questions

- Real -3 dB bandwidth per code: the vendor figures are "Apass 0.1 dB" corners; the K1 code comments say the project width labels are not measurements. [S0005 App/driver/bk4829.c#L634-L685]
- Whether the digital-mode words (0x47A8, 0x7800) give flat data response on BK4829; the dikei100 comments reuse BK4819 numbers.
