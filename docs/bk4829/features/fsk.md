# FSK modem (BK4829)

## Summary

The FSK modem registers (REG_58, 59, 5A-5F, 0B, 02/3F bits 15:12 and 1) have the same documented
layout as on the BK4819, except that the BK4819 line "REG_58<7:6> = 11 enables FSK" is missing
from the BK4829 table (working BK4829 values still keep bits 7:6 = 11). BK4829 evidence adds
facts the BK4819 pages do not have: the FIFO word carries the first byte in its low half,
2.4 kBaud direct FSK receive works, the TX modulator behaves AC-coupled on one UV-K1 capture,
and the hardware scrambler must be off for non-BK partners. BK4819 page
`docs/bk4829/features/fsk.md`: **applies for register definitions**; read this page for
the BK4829 specifics. [S0486 p.31-33] [S0466 p.20-21] [S0463 p.17-19] DS

## Registers involved

[REG_58](../registers/REG_58.md), [REG_59](../registers/REG_59.md), [REG_5A](../registers/REG_5A.md),
[REG_5B](../registers/REG_5B.md), [REG_5C](../registers/REG_5C.md), [REG_5D](../registers/REG_5D.md),
[REG_5E](../registers/REG_5E.md), [REG_5F](../registers/REG_5F.md), [REG_70](../registers/REG_70.md),
[REG_72](../registers/REG_72.md), [REG_0B](../registers/REG_0B.md), [REG_0C](../registers/REG_0C.md),
[REG_02](../registers/REG_02.md), [REG_3F](../registers/REG_3F.md), [REG_40](../registers/REG_40.md).

| Register | Fields (vendor) | Conf. | Sources |
|---|---|---|---|
| REG_58 | <15:13> TX mode (000 FSK 1.2K/2.4K, 001 FFSK 1200/1800, 011 FFSK 1200/2400, 101 NOAA SAME); <12:10> RX mode (000 FSK and SAME, 111 FFSK 1200/1800, 100 FFSK 1200/2400); <9:8> RX gain; <5:4> preamble type (11 = 0xAA, 10 = 0x55, 00 = from sync byte 0 MSB); <3:1> RX bandwidth (100 FSK 2.4K and FFSK 1200/2400, 000 FSK 1.2K, 001 FFSK 1200/1800, 010 NOAA SAME); <0> enable | DS | [S0486 p.31-32] |
| REG_59 | <15> clear TX FIFO, <14> clear RX FIFO, <13> scramble, <12> RX enable, <11> TX enable, <10> invert RX data, <9> invert TX data, <7:4> preamble length - 1 (1..16 bytes), <3> sync length (1 = 4 bytes, 0 = 2) | DS | [S0486 p.32] |
| REG_5A/5B | sync bytes 0,1 / 2,3, byte 0 sent first; reset 0x85CF / 0xAB45 | DS | [S0486 p.32-33] [S0486 p.39] |
| REG_5C | <6> CRC enable (reset 0x56F9) | DS | [S0486 p.33] [S0486 p.39] |
| REG_5D | <15:8> data length low 8 bits, <7:5> high 3 bits; the value is length - 1 (0x0F = 16 bytes) | DS | [S0486 p.33] |
| REG_5E | <9:3> TX FIFO almost-empty threshold (128-word FIFO), <2:0> RX FIFO almost-full threshold (8-word FIFO) | DS | [S0486 p.33] |
| REG_5F | FIFO word in/out | DS | [S0486 p.33] |
| REG_70<7>, <6:0> / REG_72 | tone 2 enable and gain / baud rate word = baud x 10.32444 (1200 -> 0x3065) | DS | [S0486 p.35] |
| REG_0B | <7> sync negative found, <6> sync positive found, <4> CRC pass | DS | [S0486 p.6-7] |
| REG_02 / REG_3F | bit 15 TX finished, 14 FIFO almost empty, 13 RX finished, 12 FIFO almost full, 1 RX sync | DS | [S0486 p.3-4] [S0486 p.21-23] |

BK4829 default REG_5E is printed as 0x3044 in the vendor default table: the RX threshold <2:0> = 4
matches the field list, but the TX threshold field <9:3> reads 8, not the 64 listed (BK4819 reset
0x3204 gives 64). AirCopy-derived code writes 0x3204; Ferrite never writes REG_5E and relies on
the reset value. [S0486 p.33] [S0486 p.39] [S0466 p.26] [S0005 App/apps/pocsagrx/pocsagrx_app.c#L105-L108] [S0084 drivers/bk4829/src/lib.rs#L588-L599] SINGLE

## Known-good register sets

| Use | Writes (in order) | Conf. | Sources |
|---|---|---|---|
| FSK 1200 data, K1 AirCopy | REG_70 = 0x00C3, REG_72 = 0x3065, REG_58 = 0x00C1, REG_5C = 0x5665 (CRC on), REG_5D = 0x4700 (72 bytes), REG_5E = 0x3204 | MULTI | [S0005 App/driver/bk4829.c#L1108-L1116] [S0095 v7/board/tx_signals.c#L18-L25] [S0001 driver/bk4819.c#L497-L502] |
| FSK 2400 direct receive, RT-950 stock | REG_58 = 0x00C8 | 1 (0x00C9), REG_72 = 2400 x 10.32444 | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L258-L262] [S0084 drivers/bk4829/src/lib.rs#L589] |
| D/2400 direct 2-FSK RX with RX HPF off, UV-21 on air (41 of 44 packets good at -81.5 / -91.5 dBm) | REG_58 = 0x00E9, REG_72 = 0x60CB | SINGLE | [S0438] |
| FFSK 1200/1800, RT-950 stock | REG_58 = 0x3FC3 (TX mode 001, RX mode 111, gain 3, bandwidth 001), REG_72 = 0x3065, REG_70 = 0x00EC, REG_5D = 0x0D00 (14 bytes), REG_59 = 0x4028 then 0x1028, REG_5C = 0xA730 | MULTI | [S0147 Source/radio.c#L34-L40] [S0084 drivers/bk4829/src/lib.rs#L260-L262] |
| NOAA SAME RX (Ferrite) | REG_58 = 0x03C4 + enable, rate 520.833 baud x 10.32444, sync ZCZC, REG_5C = 0xA730 with bit 6 cleared, 16 preamble bytes | SINGLE | [S0084 crates/ferrite-radio/src/chip.rs#L331-L346] |
| POCSAG 1200 / 2400 RX | see below | MULTI | [S0083 manual/27-decoders.md#L47] [S0005 App/apps/pocsagrx/README.md#L19-L38] |
| TX FIFO data (roger/digital tail) | REG_58 = 0x37C3, REG_72 = 0x3065, REG_70 = 0x00C3, REG_5D = 0x0D00, REG_59 = 0x8068, 0x0068, REG_5A = 0x5555, REG_5B = 0x55AA, REG_5C = 0xAA30, 7 FIFO words, then REG_59 = 0x0868 | SINGLE | [S0095 v7/board/tx_signals.c#L18-L25] |

### POCSAG receive on BK4829

1. Modem off: REG_3F = 0, REG_59 = 0, REG_58 = 0, REG_02 = 0. [S0005 App/apps/pocsagrx/pocsagrx_app.c#L406-L409] SINGLE
2. REG_70 = 0x00C3, REG_72 = 0x3065 (1200 baud), REG_5A = 0x7CD2, REG_5B = 0x15D8 (sync codeword 0x7CD215D8), REG_5C = 0x5625 (CRC off), REG_5D = 0xF7E0 (2040 bytes = 30 batches), REG_5E = 0x3204. [S0005 App/apps/pocsagrx/pocsagrx_app.c#L105-L108] [S0005 App/apps/pocsagrx/README.md#L28-L38] SINGLE
3. REG_58 = 0x00C1, REG_59 = 0x40F8 (clear RX FIFO; preamble 16 bytes, sync 4 bytes), REG_59 = 0x10F8 (RX on), REG_02 = 0, REG_3F = 0x3002 (sync, FIFO almost full, frame done). [S0005 App/apps/pocsagrx/README.md#L36-L38] SINGLE
4. At each almost-full interrupt (REG_5E<2:0> = 4 words) read four FIFO words; swap the bytes of each word to get on-air order. [S0005 App/apps/pocsagrx/pocsagrx_app.c#L429-L433] SINGLE
5. To end a frame turn the modem off and on (RX off/on alone does not end it). [S0005 App/apps/pocsagrx/pocsagrx_app.c#L413-L421] SINGLE

Ferrite's variant differs only in values: REG_58 = 0x00C0 (+1) for 1200 or 0x00C8 for 2400 with receive gain 0 ("gain 1 and 2 decoded less near the floor"), tone gain 0x2C, REG_5C = 0x5665 with bit 6 cleared, 16 preamble bytes, one frame covering up to 30 batches, FIFO words read at fixed times rather than from the almost-full flag (the modem does not always raise it). With 8 preamble bytes about half of the first syncs stalled. [S0084 crates/ferrite-radio/src/chip.rs#L349-L366] [S0083 manual/27-decoders.md#L47] SINGLE

## Behaviour facts

| Fact | Conf. | Sources |
|---|---|---|
| FIFO word byte order: the first byte off the air is in the LOW half of each 16-bit word, on UV-K1 (POCSAG RX), RT-950 Pro and UV-21; the FD6818 pager clone of BK4819 hands over the other order. TX FIFO order is not documented in these sources. | MULTI | [S0005 App/apps/pocsagrx/pocsagrx_app.c#L27-L30] [S0083 manual/27-decoders.md#L47] [S0438] |
| The modem syncs on both polarities of the sync word; an inverted codeword is still a codeword; an all-zero FIFO word is a stalled FIFO, not data. | SINGLE | [S0083 manual/27-decoders.md#L47] [S0005 App/apps/pocsagrx/pocsagrx_app.c#L33-L35] |
| Hardware scrambler (REG_59<13>) on: pseudo-random on air for a constant 0xAAAA preamble. AirCopy TX start REG_59 = 0x2868 enables it; non-BK receivers need 0x0868 (scrambler off). | SINGLE | [S0436] [S0005 App/driver/bk4829.c#L1710] |
| TX modulator through the FSK FIFO is AC-coupled: an alternating preamble (0xAAAA) holds +-3.5 kHz for 1.5 s, but runs of equal bits (sync word, 0xFF00) fall to zero deviation within one symbol, so NRZ POCSAG TX is not decodable by a normal pager. Only direct PLL stepping (REG_38/39 per bit) would be DC-coupled; synthesizer settle below 0.3 ms per datasheet is not yet shown usable. | SINGLE | [S0436] [S0275 p.8] |
| REG_40 = 0x19FC gave about +-4 kHz through the FSK path on UV-K1 (0x1470, from BK4819 audio-path work, gave about +-2 kHz). Different paths; not a like-for-like BK4819 comparison. | SINGLE | [S0436] [S0036] |
| CRC: REG_5C<6> clear disables the hardware CRC; POCSAG uses its own BCH so the CRC must be off. 0x5665 -> 0x5625. | MULTI | [S0436] [S0005 App/apps/pocsagrx/pocsagrx_app.c#L100-L104] [S0084 crates/ferrite-radio/src/chip.rs#L349-L366] |
| 2400 baud: the BK4819 TRM says 2400 needs the macro "FSK 2.4K" (and MDC 1200/2400 needs the macro MDC2400); K1 AirCopy notes TX at 2400 failed (doubling REG_72 to 0x60CA broke the modulation, FFSK 1200/2400 mode 011 transmitted nothing) and cites "Beken application notes, proprietary macros". RX at 2400 works on stock RT-950 and UV-21. | CONFLICT ([C040](../../conflicts.md#c040)) | [S0463 p.17] [S0005 App/driver/bk4829.c#L1098-L1107] [S0438] [S0084 drivers/bk4829/src/lib.rs#L258-L262] |
| Ferrite bench commands accept any rate 300-9600 to find the modem edge and report FFSK 1800 and 2400 modes; results are not published in the manual. | SINGLE | [S0083 manual/37-terminal-cps.md#L180] |
| ACARS cannot use the modem: it needs an alternating preamble ACARS does not send. | SINGLE | [S0083 manual/27b-acars.md#L56] |
| FFSK 1200/1800 on air (Pluto) never synced on UV-21 (-76 / -66 dBm); direct FSK did. | SINGLE | [S0438] |
| kern: its driver encodes the scramble bit at REG_59<8> and the RX/TX invert bits as 9/10 (vendor: scramble <13>, invert RX <10>, invert TX <9>), uses 0x00C1 for 1200, 2400 and 4800 alike, and rounds packet length to even bytes. Treat as unverified. | SINGLE | [S0170 src/drivers/src/bk4829/fsk.rs#L8-L74] [S0486 p.32] |

## Procedure: send a packet (AirCopy style, BK4829 and BK4819)

1. Wait about 30 ms; REG_3F = 0x8000 (TX finished interrupt). [S0005 App/driver/bk4829.c#L1693-L1699] SINGLE
2. REG_59 = 0x8068 (clear TX FIFO), REG_59 = 0x0068 (7 byte preamble, 4 byte sync). [S0005 App/driver/bk4829.c#L1700-L1701] MULTI
3. Write each 16-bit word to REG_5F (FIFO holds 128 words); REG_5D must already hold length - 1. [S0005 App/driver/bk4829.c#L1703-L1706] SINGLE
4. Wait 20 ms, REG_59 = 0x2868 (TX enable with scrambler) or 0x0868 (scrambler off). [S0005 App/driver/bk4829.c#L1708-L1710] [S0436] SINGLE
5. Poll REG_0C bit 0 every 5 ms until set (timeout about words x 3 + 100 ticks), then REG_02 = 0, wait 30 ms; REG_3F = 0, REG_59 = 0x0068, REG_30 = 0. [S0005 App/driver/bk4829.c#L1687-L1726] SINGLE
6. Ferrite's variant: REG_3F read-modify-write to the TX-done bit; REG_59 with bit 15, REG_59 without it, load FIFO, REG_59 with bit 11 set. The transmitter must already be on in tone mode (REG_30 = 0xC3FA, mic ADC off). [S0084 drivers/bk4829/src/tx.rs#L194-L204] SINGLE

Golden vectors: [../sequences/fsk.md](../sequences/fsk.md).

## Open questions

- Whether the TX AC-coupling also affects BK4819 (not tested in these sources).
- FIFO byte order for TX words on BK4829.
- Real 2400 baud TX capability and any additional configuration (macro) the vendor refers to.
- Source of the REG_5E default 0x3044 in the vendor default table.

See also (source conflicts): [C017](../../conflicts.md#c017) REG_0B[4] FSK CRC indicator polarity; [C047](../../conflicts.md#c047) REG_40 deviation constants.
