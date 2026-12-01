# CTCSS, CDCSS (DCS) and tail tones (BK4829)

## Summary

The sub-audible tone engine is programmed through the same registers as on the BK4819 (REG_07,
REG_08, REG_51, REG_52, REG_0C, REG_68/69/6A) with identical word formulas. Three practical
differences matter: (1) a normal DCS code needs REG_51<13> = 1 on the BK4829 (BK4819 code uses 0),
(2) the CTCSS scan readout REG_68 may need a different divisor, and (3) stock firmware values
(gains, thresholds) differ. BK4819 page `docs/bk4829/features/ctcss.md`: **applies** for words,
tails and detection flags; **not** for the DCS polarity bit; scan scale is a conflict.
[S0486 p.4-5] [S0486 p.28-29] [S0466 p.4-5] [S0466 p.19-20] DS

## Registers involved

[REG_07](../registers/REG_07.md), [REG_08](../registers/REG_08.md), [REG_0C](../registers/REG_0C.md),
[REG_2E](../registers/REG_2E.md), [REG_51](../registers/REG_51.md), [REG_52](../registers/REG_52.md),
[REG_68](../registers/REG_68.md), [REG_69](../registers/REG_69.md), [REG_6A](../registers/REG_6A.md),
[REG_32](../registers/REG_32.md).

## Formulas

| Quantity | Formula (26 MHz crystal) | Conf. | Sources |
|---|---|---|---|
| CTC1 word (REG_07<12:0>, mode <15:13> = 0) | round(f_Hz x 20.64888); written values: 88.5 Hz -> 1827 = 0x0723 | DS | [S0486 p.4] [S0084 drivers/bk4829/src/lib.rs#L279-L282] |
| CTC2 tail word (mode 1) | 25391 / f_Hz, below 100 Hz; 55 Hz -> 461 (0x21CD, Ferrite and RT-950 stock) or 462 (0x21CE, K1 stock, rounded) | DS | [S0486 p.4-5] [S0084 drivers/bk4829/src/lib.rs#L530-L534] [S0214 source/custom/voice_tx_registers.hpp#L24] [S0046 openocd/fw_annotated.c#L1932] |
| CDCSS bit rate | 134.4 Hz x 20.64888 = 2775 (0x0AD7). Stock firmware (RT-950, K1, K10 Pro) writes it with REG_07 mode bits 000, not mode 2. | MULTI | [S0486 p.5] [S0084 drivers/bk4829/src/lib.rs#L524-L530] [S0214 source/custom/voice_tx_registers.hpp#L39-L44] [S0095 v7/board/bk4829.c#L601-L602] |
| DCS codeword (23 bit) | data = 0x800 + code (9-bit octal code value), 11 parity bits of the (23,12) Golay code, generator 0xC75; D023N = 0x763813, inverse = 0x09C7EC (0x763813 xor 0x7FFFFF) | MULTI | [S0084 drivers/bk4829/src/lib.rs#L284-L300] [S0214 source/custom/voice_tx_registers.hpp#L27-L36] [S0005 App/dcs.c#L65-L84] |
| REG_08 loading | low 12 bits first (bit 15 = 0), then high 12 bits with bit 15 = 1; D023N: 0x0813 then 0x8763 | DS | [S0486 p.5] [S0214 source/custom/voice_tx_registers.hpp#L43] |
| Tail 55 Hz, TX | REG_51 = 0x9000 or gain, REG_07 = 0x0471 (55.0 Hz x 20.64888 = 1136 = 0x470; stock writes 0x471) or 0x046F (K5/K1 code) | MULTI | [S0214 source/custom/voice_tx_registers.hpp#L81-L87] [S0005 App/driver/bk4829.c#L1455] [S0001 driver/bk4819.c#L724] |
| REG_68 CTCSS scan readout | f_Hz = REG_68<12:0> / 20.64888 (vendor) | CONFLICT ([C049](../../conflicts.md#c049)) | [S0486 p.34] |

## REG_51 values

| Value | Meaning on BK4829 | Conf. | Sources |
|---|---|---|---|
| 0x9040 | TX enable, CTCSS mode, auto bandwidths, gain 0x40 (K1 and K10 Pro stock CTCSS; their comment says gain 74) | MULTI | [S0005 App/driver/bk4829.c#L565] [S0095 v7/board/bk4829.c#L588] |
| 0x9000 + calibrated gain | CTCSS TX, RT-950 stock (gain = factory byte, +15 optional); also the 55 Hz tail setup | SINGLE | [S0214 source/custom/voice_tx_registers.hpp#L19-L25] |
| 0x104A | CTCSS detect only (TX enable bit 15 off, mode CTCSS, gain 74), Ferrite receive | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L507-L512] |
| 0xA000 + gain | DCS TX/RX, normal code, normal codeword (bit 13 set); gain 51 is the detect default | MULTI | [S0084 drivers/bk4829/src/tx.rs#L20-L25] [S0214 source/custom/voice_tx_registers.hpp#L39-L44] [S0005 App/driver/bk4829.c#L496] [S0170 src/drivers/src/bk4829/subaudible.rs#L40-L46] |
| 0x8000 + gain | DCS inverted: same normal codeword, bit 13 clear makes the chip send the complement | MULTI | [S0084 drivers/bk4829/src/tx.rs#L21-L25] [S0214 source/custom/voice_tx_registers.hpp#L39-L44] |
| 0x8020 | K10 Pro stock DCS: bit 13 clear and the codeword is complemented in software for a normal code (net result a normal code) | SINGLE | [S0095 v7/board/bk4829.c#L586-L606] [S0095 v7/board/tx_board.c#L80-L104] |
| 0x0033 / 51 | Ferrite sub-tone scan setup (CDCSS mode, auto bandwidths, gain 51) with REG_07 = 0x0AD7 | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L540-L545] |
| 0x0300 | uvk6-reborn tone-scan start: auto CSS bandwidth off, TX CSS off | SINGLE | [S0129 src/drivers/bk48x9/tone-scan.c#L4-L8] |

### Polarity bit (REG_51<13>)

On the BK4819 the K5 firmware sends a normal DCS code with REG_51<13> = 0 and the plain Golay
word, and a reverse code by complementing the word. [S0001 driver/bk4819.c#L220-L229] [S0005 App/dcs.c#L78-L84] SINGLE
On the BK4829, Ferrite's SDR check and three stock-derived sources show that bit 13 = 0 makes the
chip transmit the complement of the word it was given; a normal code therefore needs bit 13 = 1
(RT-950 stock, Ferrite, K1 fork) or a software-complemented word (K10 Pro stock). The vendor
text calls bit 13 "1 = transmit negative code" for both chips, so for BK4829 the vendor wording
is reversed in practice. [S0083 manual/16-tones.md#L67] [S0084 drivers/bk4829/src/tx.rs#L127-L138] [S0214 source/custom/voice_tx_registers.hpp#L38-L44] [S0095 v7/board/bk4829.c#L586-L606] [S0005 App/driver/bk4829.c#L496] MULTI

Ferrite's evidence: a stock receiver on D023N opened only to bit 13 clear with the inverted
codeword; an SDR read bit 13 clear with the normal codeword as 047N (the inverse of 023). [S0083 manual/16-tones.md#L67] [S0084 drivers/bk4829/src/tx.rs#L127-L132] SINGLE

## Receive detection

| Fact | Conf. | Sources |
|---|---|---|
| REG_0C<10> = CTC1 received, <11> = CTC2 (55 Hz tail) received, <13:12> phase shift 00/01/10/11 = none/120/180/240 degrees, <14> = DCS positive code, <15> = DCS negative code received. | DS | [S0486 p.7-8] |
| DCS receive: Ferrite loads the normal codeword for both polarities and opens only on the channel's polarity (bit 14 for normal, bit 15 for inverted); a D023N channel stays shut to D023I. | SINGLE | [S0083 manual/16-tones.md#L69-L70] [S0084 drivers/bk4829/src/lib.rs#L208-L216] [S0084 drivers/bk4829/src/lib.rs#L519-L523] |
| Interrupt flags: REG_02/REG_3F bits 10 tail found, 9 CDCSS found, 8 CDCSS lost, 7 CTCSS found, 6 CTCSS lost. | DS | [S0486 p.3-4] [S0486 p.22-23] |
| REG_52: reset 0x028F; <15> tail enable, <14:13> tail type (00 = 134.4 Hz for CDCSS, 01/10/11 = 120/180/240 degree phase), <12> threshold mode, <11:6> found threshold (0x0A), <5:0> lost threshold (0x0F). Ferrite writes 0x0292 for CTCSS receive; RT-950 stock writes 0x0292 at key-up as a mask base. | MULTI | [S0486 p.29] [S0084 drivers/bk4829/src/lib.rs#L507-L513] [S0214 source/custom/voice_tx_registers.hpp#L24] |
| Tail generation, same words on BK4819 and BK4829: DCS 134.4 Hz tail REG_52 = 0x828F, CTCSS phase shifts 0xA28F (120), 0xC28F (180), 0xE28F (240). | MULTI | [S0001 driver/bk4819.c#L708-L721] [S0005 App/driver/bk4829.c#L1452] [S0084 drivers/bk4829/src/tx.rs#L140-L153] |
| Ferrite's tail elimination holds the carrier 400 ms after unkey (stock behaviour): 55 Hz tone when the channel has no sub-tone, phase shift on CTCSS, 134.4 Hz turn-off code on DCS. | SINGLE | [S0083 manual/16-tones.md#L74] |

## Procedures

### Receive CTCSS

1. REG_51 = 0x104A (Ferrite) or 0x9040 (K1/K10 Pro: leaves TX enable on). [S0084 drivers/bk4829/src/lib.rs#L507-L512] [S0005 App/driver/bk4829.c#L565] MULTI
2. REG_07 = round(f x 20.64888) (mode bits 000). [S0486 p.4] DS
3. REG_52 = 0x0292 (Ferrite). [S0084 drivers/bk4829/src/lib.rs#L513] SINGLE
4. Optionally REG_07 = 0x2000 | (25391/55) for tail detection (same register, mode 1). [S0084 drivers/bk4829/src/lib.rs#L532-L534] SINGLE

### Receive or transmit DCS

1. REG_51 = 0xA000 | 51 (normal) or 0x8000 | 51 (inverted). [S0084 drivers/bk4829/src/lib.rs#L216-L217] SINGLE
2. REG_07 = 0x0AD7. [S0084 drivers/bk4829/src/lib.rs#L524-L526] MULTI
3. REG_08 = low 12 bits; REG_08 = 0x8000 | high 12 bits (always of the normal codeword). [S0084 drivers/bk4829/src/lib.rs#L526-L528] MULTI

### Identify an unknown tone (scan)

1. REG_51 = 51 and REG_07 = 0x0AD7 (no compare), receive on. [S0084 drivers/bk4829/src/lib.rs#L540-L545] SINGLE
2. Read REG_69; if bit 15 = 0 the DCS code is REG_69<11:0> (high 12) and REG_6A<11:0> (low 12). [S0486 p.34] DS
3. Else read REG_68; if bit 15 = 0, frequency = REG_68<12:0> divided by the counts-per-Hz scale (see below). [S0486 p.34] DS

## Variants and conflicts

| Topic | Claim A | Claim B | Status |
|---|---|---|---|
| REG_68 scale | /20.64888 (vendor; K5 and K1 code: x4843/10000, the K1 code inherits it from K5 and was not measured on BK4829) [S0486 p.34] [S0001 driver/bk4819.c#L774] [S0005 App/driver/bk4829.c#L1573] [S0129 src/drivers/bk48x9/tone-scan.c#L19] | about 20.38 counts/Hz: 88.5 Hz read as 87.3 Hz on a BK4829 (RT-950 Pro); count 1803-1804 for 88.5 Hz [S0084 drivers/bk4829/src/lib.rs#L662-L674] [S0083 manual/22-tone-search-counter.md#L31] [S0170 src/drivers/src/bk4829/subaudible.rs#L23-L27] | CONFLICT C1 ([C049](../../conflicts.md#c049)), unresolved |
| 55 Hz tail word | 0x21CD (floor, RT-950 stock and Ferrite) | 0x21CE (round, K1 stock REG_07 g1441) and 0x046F / 0x0471 CTC1 words (K5/K1 code, RT-950 TX) | cosmetic |
| REG_51 gain | 74 (K1 comment) but 0x9040 is 64; 0x904A in kern | 51 for DCS detect | undefined |

CTCSS RX with a 1050 Hz detection mode (REG_51<10>, CTC1 = 1050/4 Hz): K1 code writes 0x9440
for it, same as K5. [S0005 App/driver/bk4829.c#L554-L567] SINGLE

## Open questions

- Which REG_68 scale is right for a given board (crystal frequency, REG_3B/3C trim)? Measure two or more tones.
- Whether the REG_51<13> polarity reversal is silicon behaviour or a vendor documentation error, and what the RX comparison does with bit 13 (K10 Pro stock complements the RX word for inverted codes, Ferrite does not). [S0095 v7/board/bk4829.c#L586-L606] [S0083 manual/16-tones.md#L69]

See also (source conflicts): [C016](../../conflicts.md#c016) 55 Hz tail words (REG_07 detect, TX tail, CTC2 coexistence).
