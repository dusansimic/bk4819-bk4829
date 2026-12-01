# CDCSS (digital coded squelch, DCS): code word, TX, RX, 134.4 Hz tail, scan readback

## Summary

CDCSS is the chip's name for DCS. The MCU computes the 23-bit Golay code word of the DCS code and hands it
to the chip as two 12-bit halves through REG_08; the chip then generates the 134.4 baud sub-audible bit stream
on TX and matches the same word on RX. REG_51 selects CDCSS mode, REG_07 supplies the 134.4 Hz bit-rate
word. Detection results are in REG_0C (positive/negative code received) and the interrupt flags; an independent
scan detector (REG_69/REG_6A) returns whatever 23-bit word is on air. [S0463 p.12-14] DS

Related pages: [ctcss.md](ctcss.md) (shared registers and tail forms), [interrupts-and-gpio.md](interrupts-and-gpio.md),
sequences: [../sequences/cdcss.md](../sequences/cdcss.md).

## Registers involved

| Register | Role here |
|---|---|
| [REG_51](../registers/REG_51.md) | Bit 15 TX enable, 14 GPIO input for CDCSS, 13 TX polarity, 12 mode (0 = CDCSS), 11 24/23-bit select, 9 auto CDCSS bandwidth, 6:0 level |
| [REG_07](../registers/REG_07.md) | 134.4 Hz bit-rate word |
| [REG_08](../registers/REG_08.md) | Code word, two 12-bit halves selected by bit 15 |
| [REG_52](../registers/REG_52.md) | 134.4 Hz tail generation (`0x828F`) |
| [REG_0C](../registers/REG_0C.md) | Bit 14 positive code received, bit 15 negative code received |
| [REG_02](../registers/REG_02.md) / [REG_3F](../registers/REG_3F.md) | Bit 9 CDCSS found, bit 8 CDCSS lost, bit 10 tail found |
| [REG_69](../registers/REG_69.md), [REG_6A](../registers/REG_6A.md) | CDCSS scan result (high 12 bits, low 12 bits) |

## Fields

| Field | Meaning | Conf. | Sources |
|---|---|---|---|
| REG_51[15] | 1 = enable TX CTCSS/CDCSS | DS | [S0466 p.19] |
| REG_51[14] | 1 = GPIO input used for CDCSS (external CDCSS input); 0 = normal. Older notes call the pin "GPIO6 (PIN2)", the 2022 docs "GPIO0": same package pin, renumbered GPIOs (see interrupts-and-gpio.md) | DS | [S0466 p.19], [S0027 p.8], [S0482 p.7] |
| REG_51[13] | 1 = transmit negative CDCSS code, 0 = positive (BK4819 behaviour; BK4829 measured opposite, see Variants) | DS | [S0466 p.19] |
| REG_51[12] | 0 = CDCSS mode | DS | [S0466 p.19] |
| REG_51[11] | 1 = 24-bit code word, 0 = 23-bit | DS | [S0466 p.19] |
| REG_51[9] | Auto CDCSS bandwidth: 0 = enable, 1 = disable | DS | [S0466 p.19] |
| REG_07[15:13] = 2 | "CDCSS 134.4 Hz" slot; word = `134.4 * 20.64888` = 2775.2 = 0x0AD7 | DS | [S0463 p.13], [S0466 p.4-5] |
| REG_08[15] | 1 = write the high 12 bits, 0 = write the low 12 bits | DS | [S0466 p.5] |
| REG_08[11:0] | 12-bit half of the code word | DS | [S0466 p.5] |
| REG_0C[14] | CDCSS positive code received | DS | [S0466 p.6] |
| REG_0C[15] | CDCSS negative code received | DS | [S0466 p.6] |
| REG_69[15] | CDCSS scan indicator: 1 = busy, 0 = found | DS | [S0466 p.22] |
| REG_69[14] | 1 = 24-bit, 0 = 23-bit word found | DS | [S0466 p.22] |
| REG_69[11:0], REG_6A[11:0] | Received word, high 12 / low 12 bits | DS | [S0466 p.22] |

## Code word construction

The standard DCS code is a 3-digit octal number (023 .. 754); the chip is given a 23-bit word:

| Bits | Content | Conf. | Sources |
|---|---|---|---|
| 8:0 | The code's 9-bit value (the three octal digits packed 3 bits each; 023 = 0b000010011 = 0x013) | MULTI | [S0001 dcs.c#L37-L64], [S0235 nicfw/bk4819/subtone.h#L1-L15] |
| 11:9 | Fixed `100` (adds 0x800 to the code value) | MULTI | [S0001 dcs.c#L81-L91], [S0235 nicfw/bk4819/subtone.c#L1-L18], [S0084 drivers/bk4829/src/lib.rs#L284-L300] |
| 22:12 | 11 parity bits of the (23,12) Golay code over bits 11:0 | MULTI | same |

Parity algorithm (any of the forms below yields identical words; verified here for all 104 standard codes) INFER:

- Standard form: take `d = 0x800 | code9`; compute the remainder of `d * x^11` modulo the generator polynomial
  g(x) = x^11 + x^10 + x^6 + x^5 + x^4 + x^2 + 1 (binary 0xC75) over GF(2); parity = the 11-bit remainder;
  word = `d | (parity << 12)`. [S0084 drivers/bk4829/src/lib.rs#L284-L300] SINGLE
- K5 stock form: start with `w = d`; repeat 12 times: shift `w` left by one; if bit 12 of `w` is set, XOR `w` with 0x08EA.
  Then parity bits are `(w & 0x0FFE) >> 1` placed at bits 22:12, i.e. `word = d | ((w & 0x0FFE) << 11)`.
  [S0001 dcs.c#L66-L79], [S0235 nicfw/bk4819/subtone.c#L1-L18] MULTI

The vendor example for code 023 lists the two halves as low 12 bits = 0x813 and high 12 bits = 0x763, i.e. word
0x763813, which both forms reproduce. [S0086 src/bk_driver.c#L149-L157] DS

Standard code table (octal, 104 codes; S0001 stores them as hex of the octal digits, e.g. 0x13 = 0o23):
023 025 026 031 032 036 043 047 051 053 054 065 071 072 073 074 114 115 116 122 125 131 132 134 143 145 152 155 156 162 165 172 174
205 212 223 225 226 243 244 245 246 251 252 255 261 263 265 266 271 274 306 311 315 325 331 332 343 346 351 356 364 365 371
411 412 413 423 431 432 445 446 452 454 455 462 464 465 466 503 506 516 523 526 532 546 565 606 612 624 627 631 632 654 662 664
703 712 723 731 732 734 743 754. [S0001 dcs.c#L37-L64], [S0235 nicfw/bk4819/subtone.h#L1-L15] MULTI

### Inverted ("reverse", DCS-I) codes

BK4819 firmware sends an inverted code by writing the complement of the 23-bit word: `word ^ 0x7FFFFF`,
with REG_51[13] left at 0 (positive). For 023I the halves become low 0x7EC, high 0x09C.
[S0001 dcs.c#L81-L91], [S0235 nicfw/bk4819/subtone.c#L1-L18] MULTI

The RT-890 open firmware builds its words differently: it bit-reverses the 12 data bits before the Golay step and
makes the inverse by modifying the data (`(code ^ 0x28) + 0xA00`, then XOR 0x200 on the result) instead of complementing
the whole word; how it feeds REG_08 was not traced, so its words are not directly comparable. [S0225 app/css.c#L66-L82] SINGLE

Receiver-side consequence: the complement of a code word is, as a rotated 23-bit pattern, another standard
code's word (D023I is on air D047N; also D025I = D244N, D026I = D464N), so the scan detector cannot distinguish a code from the
other polarity's equivalent; the polarity of a *programmed* code is distinguished by REG_0C[14] vs [15]. Derived by
rotating complements over the code table here, matching Ferrite's note. [S0083 manual/16-tones.md#L71] INFER

## Procedure

### TX / RX programming (same writes for both)

1. `REG_51`: enable (bit 15), CDCSS mode (bit 12 = 0), 23-bit (bit 11 = 0), polarity bit 13, level 6:0.
   Stock K5: `0x8033` (level 51, auto bandwidth on). Vendor reference: `0x8000 | 0x3D`. S0002 uses bits 9:8 = 1
   (`0x8333`); nicFW uses `0x81xx` (bit 8 set, level from settings). [S0001 driver/bk4819.c#L211-L239], [S0086 src/bk_driver.c#L149-L157], [S0002 driver/bk4819.c#L1463-L1475], [S0235 nicfw/bk4819/subtone.c#L40-L69] MULTI
2. `REG_07 = 0x0AD7` (134.4 baud word). All BK4819 drivers write it with bits 15:13 = 0, although the register
   description assigns the CDCSS slot to mode 2; RT-470X stock writes both `0x0AD7` and `0x2AD7`; nicFW writes the
   odd literal `0x2775`. See conflicts. [S0001 driver/bk4819.c#L211-L239], [S0086 src/bk_driver.c#L149-L157], [S0070 docs/bk4819-regwrites.md#L19-L25], [S0235 nicfw/bk4819/subtone.c#L58-L62] CONFLICT ([C015](../../conflicts.md#c015))
3. `REG_08 = 0x0000 | (word & 0xFFF)`, then `REG_08 = 0x8000 | ((word >> 12) & 0xFFF)`: low half first, high half second.
   Every implementation uses this order. [S0001 driver/bk4819.c#L236-L238], [S0002 driver/bk4819.c#L1500-L1505], [S0086 src/bk_driver.c#L153-L156], [S0235 nicfw/bk4819/subtone.c#L63-L68] MULTI
4. For RX enable interrupts CDCSS found (REG_3F bit 9), CDCSS lost (bit 8) and tail found (bit 10); stock K5 mask
   = tail + CDCSS found + CDCSS lost + squelch found + squelch lost = `0x070C`. [S0001 radio.c#L545-L554] SINGLE
5. Stop: `REG_51 = 0x0000`. [S0001 driver/bk4819.c#L540-L543] MULTI

### RX result

- Positive code received: REG_0C[14]; negative: REG_0C[15]. Stock reads `(REG_0C >> 14) & 3` when the
  CDCSS-lost interrupt arrives (1 = positive, 2 = negative, matching the vendor `RF_GetCdcss` return values).
  [S0001 driver/bk4819.c#L823-L826], [S0086 src/bk_driver.c#L630-L639] MULTI (the vendor code comment swaps the two bit names relative to the register table; see conflicts)
- The chip compares the received stream with the word in REG_08. It reports REG_02[9] CDCSS found / [8] CDCSS lost.
  [S0463 p.31-32] DS

### 134.4 Hz tail (turn-off signal at end of TX)

- TX: with CDCSS active write `REG_52 = 0x828F` (bit 15 = 1, mode 00); stock K5 additionally writes `REG_51 = 0x804A`
  (CDCSS mode, level 74). Hold the carrier about 200-250 ms. The RT-890 firmware writes `REG_52 = 0x823F` instead (thresholds field changed to 8/63). [S0001 driver/bk4819.c#L708-L733], [S0225 driver/bk4819.c#L553-L557], [S0086 src/bk_driver.c#L265-L267] MULTI
- Clearing: rewrite `REG_52 = 0x028F` at the next TX start. [S0086 src/bk_driver.c#L384-L390], [S0225 driver/bk4819.c#L594] MULTI
- RX: the tail is reported through REG_02[10] (tail found); S0001 sets that interrupt together with CDCSS found/lost. [S0001 radio.c#L545-L554] SINGLE

### Scan readback (find the code in use)

1. Put the chip in RX; `REG_51 = 0x0300` (CDCSS mode, both auto-bandwidth bits disabled, TX off), with the CTC1 slot
   at 134.4 Hz (`REG_07 = 0x0AD7`; Ferrite's BK4829 scan setup writes `REG_51 = 51` and `REG_07 = 0x0AD7`).
   [S0001 driver/bk4819.c#L791-L805], [S0084 drivers/bk4829/src/lib.rs#L540-L543] MULTI
2. Poll REG_69[15]: 0 = a word was found. Then read REG_6A and compute `word = ((REG_69 & 0xFFF) << 12) | (REG_6A & 0xFFF)`.
   REG_69[14] says 24-bit (1) or 23-bit (0). [S0463 p.37-38], [S0001 driver/bk4819.c#L761-L779], [S0086 src/bk4819_ll.c#L180-L210] DS
3. The received word is not frame aligned: firmware rotates it right (23-bit rotate) up to 23 times; at each step, if bits
   11:9 = `100`, it looks up bits 8:0 in the code table and checks that the Golay word of that code equals the rotated value. The first
   match gives the code. [S0001 dcs.c#L93-L119], [S0235 nicfw/bk4819/subtone.c#L144-L170] MULTI
4. CTCSS has priority-less coexistence: if REG_69[15] = 1 (busy) check REG_68[15] for a CTCSS tone (see ctcss.md).
   [S0001 driver/bk4819.c#L761-L779] SINGLE

## Variants between implementations

| Topic | Variant | Sources |
|---|---|---|
| BK4829 TX/RX polarity bit | Ferrite and stock K1: normal code = `REG_51 bit 13 = 1` (`0xA000 | level`), inverted = bit 13 clear, always with the normal code word; K1 custom firmware writes `REG_51 = 0xA033` for the normal word and complements the word for reverse. BK4819 sources use bit 13 = 0 for the normal word | [S0084 drivers/bk4829/src/tx.rs#L133-L138], [S0083 manual/16-tones.md#L67-L70], [S0005 App/driver/bk4829.c#L496] |
| Squelch open on polarity | BK4829 stock opens only on the channel's own polarity: normal code on REG_0C[14], inverted on [15] | [S0083 manual/16-tones.md#L70] SINGLE |
| 24-bit mode | Never used by any firmware read; vendor registers define it | [S0466 p.19] DS |
| REG_51 level | K5 stock 51; vendor ref 0x3D; S0070 `0x8080 | level`; BK4829 from calibration | [S0001 driver/bk4819.c#L211-L239], [S0070 docs/bk4819-regwrites.md#L197], [S0083 manual/16-tones.md#L34] |

## Open questions

- Bit transmission order and the sign convention of "positive/negative" on air are not stated by any source (only the 23-bit word and register polarity are).
- REG_07 slot for the CDCSS baud word: mode 0 (used by stock-derived firmware) vs mode 2 (vendor description) vs both slots (RT-470X). Whether mode 0 and mode 2 are equivalent is not proven.
- Meaning of REG_51[7] (set in RT-470X stock `0x8080`). [S0070 docs/bk4819-regwrites.md#L197]

See also (source conflicts): [C048](../../conflicts.md#c048) REG_51[13] DCS transmit polarity.
