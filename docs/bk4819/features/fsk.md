# FSK / FFSK modem (1200 / 2400 baud), FIFO, AFSK, MDC1200, packet use

## Summary

The BK4819 contains a packet modem. The MCU writes payload words into a TX FIFO (REG_5F) and the chip adds a preamble, a 2- or
4-byte sync word, optionally a CRC, and modulates the transmitter; on RX the chip looks for the sync word and returns payload words
through the RX FIFO. Frame layout (CRC optional): preamble 1-16 bytes, sync 2 or 4 bytes, data (up to 2048 bytes, 1024 words), CRC 2 bytes.
The modem is separate from normal audio, can run while DTMF/5-tone decoding is on, and its bit-rate word is shared with the Tone2 generator (REG_72).
[S0463 p.17] DS

Two physical layers exist: plain two-level FSK (REG_58 TX/RX mode 0, the data level drives the modulator directly; baud rate set by
REG_72) and FFSK (modes with fixed tone pairs 1200/1800 Hz or 1200/2400 Hz). There is no documented Gaussian-shaping control; "GFSK" appears only in a firmware that steps
REG_71 in software (unverified, see Variants). [S0463 p.17-18] DS

Related: [interrupts-and-gpio.md](interrupts-and-gpio.md), [tones-selcall.md](tones-selcall.md) (REG_70/REG_72 are shared), sequences: [../sequences/fsk.md](../sequences/fsk.md).

## Registers involved

| Register | Role |
|---|---|
| [REG_58](../registers/REG_58.md) | Modem mode, RX gain, preamble type, RX bandwidth, enable |
| [REG_59](../registers/REG_59.md) | FIFO clear, scrambler, TX/RX enable, data inversion, preamble length, sync length |
| [REG_5A](../registers/REG_5A.md), [REG_5B](../registers/REG_5B.md) | Sync bytes 0..3 |
| [REG_5C](../registers/REG_5C.md) | Bit 6 = CRC enable (other bits stock-defined) |
| [REG_5D](../registers/REG_5D.md) | Data length (11 bits) |
| [REG_5E](../registers/REG_5E.md) | FIFO thresholds |
| [REG_5F](../registers/REG_5F.md) | FIFO data port |
| [REG_70](../registers/REG_70.md), [REG_72](../registers/REG_72.md) | Tone2 enable+gain, baud-rate word |
| [REG_0B](../registers/REG_0B.md) | RX sync-found flags, CRC indicator |
| [REG_02](../registers/REG_02.md), [REG_3F](../registers/REG_3F.md), [REG_0C](../registers/REG_0C.md) | Interrupt flags, enables, pending bit |
| [REG_51](../registers/REG_51.md), [REG_40](../registers/REG_40.md), [REG_2B](../registers/REG_2B.md), [REG_30](../registers/REG_30.md), [REG_37](../registers/REG_37.md) | Sub-tone off, deviation, TX filters, TX/RX path (set by the caller) |

## Fields

| Field | Meaning | Reset | Conf. | Sources |
|---|---|---|---|---|
| REG_58[15:13] | TX mode: 000 = FSK 1.2K and 2.4K TX; 001 = FFSK 1200/1800 TX; 011 = FFSK 1200/2400 TX; 101 = NOAA SAME TX | 0 | DS | [S0466 p.20], [S0463 p.17] |
| REG_58[12:10] | RX mode: 000 = FSK 1.2K, FSK 2.4K and NOAA SAME RX; 111 = FFSK 1200/1800 RX; 100 = FFSK 1200/2400 RX | 0 | DS | [S0466 p.20] |
| REG_58[9:8] | FSK RX gain 0..3 | 0 | DS | [S0466 p.20] |
| REG_58[7:6] | 11 = FSK enable, 00 = disable (BK4819 document; every working example sets 11; absent from the BK4829 table) | 0 | DS | [S0466 p.20], [S0051 app/aprs_minimal.c#L197] |
| REG_58[5:4] | Preamble type: 11 = 0xAA, 10 = 0x55, 00 = 0xAA or 0x55 depending on the MSB of sync byte 0 | 0 | DS | [S0466 p.20] |
| REG_58[3:1] | RX bandwidth: 100 = FSK 2.4K and FFSK 1200/2400; 000 = FSK 1.2K; 001 = FFSK 1200/1800; 010 = NOAA SAME RX | 0 | DS | [S0466 p.20-21] |
| REG_58[0] | FSK enable | 0 | DS | [S0466 p.20-21] |
| REG_59[15] | 1 = clear TX FIFO (write 1, then write again with 0) | 0 | DS | [S0466 p.20-21] |
| REG_59[14] | 1 = clear RX FIFO | 0 | DS | [S0466 p.21] |
| REG_59[13] | 1 = enable FSK scrambler (data whitening; both ends must agree; POCSAG/APRS/MDC use 0) | 0 | DS | [S0466 p.21], [S0436] |
| REG_59[12] | 1 = enable FSK RX | 0 | DS | [S0466 p.21] |
| REG_59[11] | 1 = enable FSK TX | 0 | DS | [S0466 p.21] |
| REG_59[10] | 1 = invert received data | 0 | DS | [S0466 p.21] |
| REG_59[9] | 1 = invert transmitted data | 0 | DS | [S0466 p.21] |
| REG_59[7:4] | Preamble length: value + 1 bytes (0 = 1 byte .. 15 = 16 bytes) | 0 | DS | [S0466 p.21] |
| REG_59[3] | Sync length: 1 = 4 bytes (sync bytes 0..3), 0 = 2 bytes (0, 1) | 0 | DS | [S0466 p.21] |
| REG_5A[15:8], [7:0] | Sync byte 0 (sent first), sync byte 1 | 0x85, 0xCF | DS | [S0466 p.21] |
| REG_5B[15:8], [7:0] | Sync byte 2, sync byte 3 | 0xAB, 0x45 | DS | [S0466 p.21] |
| REG_5C[6] | CRC enable (reset value 0x56F9 has it set); stock values: `0x5665` CRC on, `0x5625` / `0xAA30` CRC off | 1 | DS | [S0466 p.21], [S0466 p.26] |
| REG_5D[15:8] | Data length, low 8 bits (vendor example: 0xF means 16 bytes, i.e. field = bytes - 1) | 0x0F | DS | [S0466 p.21] |
| REG_5D[7:5] | Data length, high 3 bits (11 bits in total) | 0 | DS | [S0466 p.21], [S0486 p.33] |
| REG_5E[9:3] | TX FIFO almost-empty threshold (TX FIFO is 128 words) | 64 | DS | [S0466 p.21] |
| REG_5E[2:0] | RX FIFO almost-full threshold in words (RX FIFO is 8 words) | 4 | DS | [S0466 p.21] |
| REG_5F[15:0] | FIFO word in/out | - | DS | [S0466 p.21] |
| REG_72[15:0] | Baud rate word: `baud * 10.32444` (13/26 MHz), `* 10.48576` (other crystals) | 0x2854 | DS | [S0463 p.19] |
| REG_70[7] / [6:0] | Tone2 enable / gain: must be enabled for the modem; stock gain 96 (`0x00E0`) | 0 | DS | [S0463 p.19] |
| REG_0B[7] | FSK RX sync "negative" found | - | DS | [S0466 p.5] |
| REG_0B[6] | FSK RX sync "positive" found | - | DS | [S0466 p.5] |
| REG_0B[4] | FSK RX CRC indicator: documented as 1 = pass, 0 = fail | - | CONFLICT ([C017](../../conflicts.md#c017)) | [S0466 p.6], [S0001 app/aircopy.c#L68-L71] |

Reset values REG_58 = 0x0000, REG_59 = 0x0000, REG_5A = 0x85CF, REG_5B = 0xAB45, REG_5C = 0x56F9, REG_5D = 0x0F00, REG_5E = 0x3204. [S0466 p.26] DS

Baud-rate words seen: 1200 -> 0x3065, 2400 -> 0x60CB (= 2400 x 10.32444; the vendor demo doubles the baud word), 700 -> 7227, 450 -> 4646. [S0001 driver/bk4819.c#L495-L503], [S0438], [S0539 app/messenger.c#L595-L606], [S0086 src/bk_fsk.c#L19-L25] MULTI
(The REG_72 word is the bit rate in Hz times 10.32444; both the 700 and 450 baud values were used by a messenger firmware in direct FSK mode.)

Common REG_58 values (composition from the fields above):

| Value | Meaning | Sources |
|---|---|---|
| `0x00C1` | FSK 1.2K TX and RX, RX BW 1.2K, preamble by sync MSB, gain 0 (stock aircopy) | [S0001 driver/bk4819.c#L495-L503], [S0086 src/bk_fsk.c#L19-L25] |
| `0x00C9` | same with RX BW 4 (FSK 2.4K; vendor `FSK2400`) | [S0086 src/bk_fsk.c#L19-L22], [S0084 drivers/bk4829/src/lib.rs#L259-L260] |
| `0x00E9` | FSK 2.4K receive, preamble 0x55 (BK4829 D/2400, measured 41/44 packets) | [S0438] SINGLE |
| `0x37C3` | TX FFSK 1200/1800, RX mode 5 (undocumented), gain 3, RX BW 1 (roger-MDC packet; RT-470X stock) | [S0001 driver/bk4819.c#L909-L934], [S0070 docs/bk4819-regwrites.md#L213] |
| `0x3F03` | TX FFSK 1200/1800, RX FFSK 1200/1800, gain 3, BW 1 | [S0128 driver/bk4819.c#L2279] SINGLE |
| `0x3C03` | same with RX gain 0 (S0002 MDC1200 TX) | [S0002 driver/bk4819.c#L2303-L2310] SINGLE |
| `0x33C3` | TX FFSK 1200/1800, RX mode 4 (FFSK 1200/2400), gain 3, BW 1 (APRS receive) | [S0154 src/aprs.c#L44] SINGLE |
| `0x3FC3` | TX/RX FFSK 1200/1800, gain 3, bits 7:6 = 11 (APRS TX/RX test) | [S0051 app/aprs_minimal.c#L193-L199] SINGLE |
| `0x3FC2` + enable | BK4829 stock FFSK 1200 (Ferrite) | [S0084 drivers/bk4829/src/lib.rs#L261-L262] SINGLE |

## Procedures

Preconditions for TX: the chip must be in TX mode with the PA path set up by the caller (e.g. `REG_30 = 0xC1FE`) and the sub-tone turned off (`REG_51 = 0`);
data-mode firmwares also set the deviation (REG_40) and disable the TX high-pass and pre-emphasis (`REG_2B = 0x0005`) and restore afterwards.
[S0002 driver/bk4819.c#L2270-L2300], [S0539 app/messenger.c#L81-L120], [S0051 app/aprs_minimal.c#L160-L176] MULTI

### Configure (aircopy-style plain FSK 1200)

1. `REG_70 = 0x00E0` (Tone2 on, gain 96), `REG_72 = 0x3065`. [S0086 src/bk_fsk.c#L15-L25], [S0001 driver/bk4819.c#L495-L503] MULTI
2. `REG_58 = 0x00C1`. `REG_5C = 0x5665` (CRC on). `REG_5D = (length_bytes - 1) << 8`; stock aircopy uses 72 bytes: `0x4700`. [S0086 src/bk_fsk.c#L26-L27], [S0001 driver/bk4819.c#L495-L503] MULTI
3. Idle state between packets: `REG_3F = 0`, `REG_59 = 0x0068` (preamble field 6 = 7 bytes, 4-byte sync, nothing enabled). Reset sync words are the defaults 0x85CF/0xAB45. [S0001 driver/bk4819.c#L505-L511], [S0466 p.26] MULTI
4. Stop modem: `REG_70 = 0`, `REG_58 = 0`. [S0086 src/bk_fsk.c#L30-L34], [S0001 driver/bk4819.c#L909-L934] MULTI

### Transmit a packet

1. Wait 20 ms; `REG_3F = 0x8000` (only the TX-finished interrupt). [S0001 driver/bk4819.c#L834-L866], [S0086 src/bk_fsk.c#L47-L53] MULTI
2. Clear the TX FIFO: `REG_59 = 0x8068` then `REG_59 = 0x0068`. [S0001 driver/bk4819.c#L834-L866], [S0086 src/bk_fsk.c#L52-L53] MULTI
3. Write the words to REG_5F: 36 words for the stock aircopy packet, 16 words in the vendor demo. FIFO capacity is 128 words. [S0001 driver/bk4819.c#L834-L866], [S0086 src/bk_fsk.c#L55-L60], [S0466 p.21] MULTI
4. Wait 20 ms, then start: `REG_59 = 0x2868` (TX enable bit 11 + scrambler bit 13 + the idle bits). Stock/vendor aircopy keep the scrambler on both ends; for
   non-scrambled traffic use `0x0868`. [S0001 driver/bk4819.c#L834-L866], [S0436], [S0051 app/aprs_minimal.c#L215] MULTI
5. Wait for completion: poll `REG_0C` bit 0 every 5 ms (up to 200 polls, about 1 s), then write `REG_02 = 0`; the flags in REG_02 should show bit 15
   (TX finished). S0002 repeats the poll with 4 ms steps for 300 ms and checks REG_02[15]. [S0086 src/bk_fsk.c#L66-L78], [S0002 driver/bk4819.c#L2223-L2515] MULTI
6. Wait 20 ms, then `REG_3F = 0`, `REG_59 = 0x0068`, 30 ms, `REG_30 = 0` (stock returns to idle). [S0001 driver/bk4819.c#L505-L511], [S0001 driver/bk4819.c#L834-L866] SINGLE
7. S0051 skips the interrupt and simply waits `(10 + bytes) * 20/3 + 100` ms (6.67 ms/byte at 1200 baud). [S0051 app/aprs_minimal.c#L218] SINGLE

### Receive packets

1. `REG_02 = 0`, `REG_3F = 0`. Configure the modem as above. [S0001 driver/bk4819.c#L868-L888] SINGLE
2. Turn the receiver on: `REG_37 = 0x1F0F`, `REG_30 = 0`, `REG_30 = 0xBFF1`. [S0001 driver/bk4819.c#L346-L375] SINGLE
3. Enable interrupts: `REG_3F = 0x3000` (RX finished bit 13 + FIFO almost full bit 12); optionally add bit 1 (RX sync) to learn the start of a packet.
   [S0001 driver/bk4819.c#L868-L888], [S0002 driver/bk4819.c#L1956], [S0086 src/bk_fsk.c#L95-L99] MULTI
4. Clear the RX FIFO `REG_59 = 0x4068`, then enable RX with the scrambler: `REG_59 = 0x3068` (use `0x1068` for unscrambled traffic). [S0001 driver/bk4819.c#L868-L888], [S0154 src/aprs.c#L33-L36] MULTI
5. On each interrupt (poll `REG_0C` bit 0, write `REG_02 = 0`, read `REG_02`): bit 12 (almost full) -> read REG_5E[2:0] words
   (4 with the reset value) from REG_5F; bit 13 (finished) -> read the remaining words (vendor: `FSK_LEN & 3`), then read REG_0B for the CRC indicator; bit 1 (sync) ->
   a new packet begins, reset the receive buffer, REG_0B[7] / [6] tell whether the sync was seen inverted/normal. [S0001 app/app.c#L572-L580], [S0235 nicfw/bk4819/fsk.c#L2-L24], [S0086 src/bk_fsk.c#L93-L172], [S0002 mdc1200.c#L619-L700] MULTI
6. Re-arm after each packet: write `REG_59` with bit 14 (clear RX FIFO), then with RX enable again. [S0001 app/aircopy.c#L68-L71], [S0002 mdc1200.c#L619-L700] MULTI
7. A packet shorter than the length in REG_5D never completes; S0002 notes the receive size must be rounded up to an even byte count, "else FSK RX doesn't work". [S0002 driver/bk4819.c#L2198-L2201] SINGLE

### FIFO word and bit order

- TX: the first byte on air is the low byte of the first word (little-endian word writes: S0051 builds `(buf[i+1] << 8) | buf[i]`; S0002 sends the packet array as 16-bit words).
  RX: the first byte received is in the low half of the word, bits arrive most-significant first inside each byte. [S0051 app/aprs_minimal.c#L209-L212], [S0154 src/aprs.c#L195-L216], [S0438] MULTI
  The BK4829 behaves the same; a different (FD6818) chip swaps the halves. [S0438] SINGLE
- tsujamin's experimental modem writes `(buf[i] << 8) | buf[i+1]`; it records no on-air confirmation. [S0541 driver/bk4819.c#L1116-L1124] SINGLE
- Data length: stock aircopy writes N-1 (72 bytes -> 0x47); vendor `(FSK_LEN*2-1) << 8`; Ferrite `(n-1)`. Hermes docs, tsujamin and the messenger write the byte count without the -1.
  [S0001 driver/bk4819.c#L495-L503], [S0086 src/bk_fsk.c#L27], [S0084 drivers/bk4829/src/lib.rs#L588-L598], [S0169 src/docs/content/docs/rfc/physical/04-bk4819-registers.mdx], [S0541 driver/bk4819.c#L1104-L1108] CONFLICT ([C030](../../conflicts.md#c030))

## Worked configurations

| Use | Setup | Sources | Conf. |
|---|---|---|---|
| Stock aircopy (plain FSK 1200, scrambled, CRC on, 72-byte packet: marker 0xABCD, offset word, 64 payload bytes, CRC, marker 0xDCBA) | REG_70 0x00E0, REG_72 0x3065, REG_58 0x00C1, REG_5C 0x5665, REG_5D 0x4700, REG_59 0x0068 / 0x2868 TX / 0x3068 RX, REG_3F 0x8000 TX / 0x3000 RX | [S0001 driver/bk4819.c#L495-L511], [S0001 app/aircopy.c#L36-L72] | MULTI |
| nicFW clone link (40-byte blocks: header 6789 ABCD EF<blk> checksum + 16 data words) | REG_70 0x00E0, REG_72 0x3065, REG_58 0x00C1, REG_5C 0x5665, REG_5D 0xA000; RX REG_37 0x1F0F, REG_30 0 -> 0xBFF1, REG_3F 0x3000, REG_59 0x4068 -> 0x3068; TX REG_3F 0x8000, REG_59 0x8068 -> 0x0068, then 0x2868 | [S0235 nicfw/bk4819/fsk.h#L7-L40], [S0235 nicfw/bk4819/fsk.c#L2-L87] | SINGLE |
| RT-470X stock TX | REG_58 0x37C3, REG_59 0x6028/0x3028 (RX arm), 0xA028 (clear TX), 0x2828 (TX), 0x2028 (stop); REG_5A 0xCC73, REG_5B 0x419A, REG_5C 0xA730, REG_5D 0x1B00, REG_70 0x00B4, REG_72 0x3065, REG_3F 0x3000 / 0x8000 | [S0070 docs/bk4819-regwrites.md#L152-L160], [S0070 docs/bk4819-regwrites.md#L212-L272] | SINGLE |
| Roger "MDC" burst (FFSK 1200/1800, 7 words) | REG_58 0x37C3, REG_72 0x3065, REG_70 0x00E0, REG_5D 0x0D00, REG_59 0x8068 -> 0x0068, REG_5A 0x5555, REG_5B 0x55AA, REG_5C 0xAA30, words 0xF1A2 0x7446 0x61A4 0x6544 0x4E8A 0xE044 0xEA84, wait 20 ms, REG_59 0x0868, wait 180 ms, REG_59 0x0068, REG_70 0, REG_58 0 | [S0001 driver/bk4819.c#L24-L27], [S0001 driver/bk4819.c#L909-L934] | SINGLE |
| MDC1200 TX (S0002) | FFSK 1200/1800 TX (REG_58 0x3C03), REG_72 0x3065, REG_70 0x00E0, REG_5A = REG_5B = 0, REG_5C 0x5625 (CRC off), REG_5D (len-1)<<8, REG_59 preamble field 15 (long) or 3 with sync-4, REG_2B 0x0005, REG_51 0, REG_40 deviation 1050/850/750 | [S0002 driver/bk4819.c#L2223-L2515] | SINGLE |
| MDC1200 RX (S0128/S0002) | REG_58 0x3F03, REG_5A 0x7240, REG_5B 0x99A7, REG_5C 0x5625, REG_5E 0x0201 (RX threshold 1 word in S0002), REG_5D 0x3600 (S0128) / 0x0D00 (S0002), REG_59 0xC008 -> 0x1008, REG_70 0x00E0, REG_72 0x3065, REG_02 0 | [S0128 driver/bk4819.c#L2276-L2287], [S0002 driver/bk4819.c#L2014-L2221] | SINGLE |
| APRS AFSK 1200 TX (S0051) | REG_70 0x80E0, REG_71 22714, REG_72 12389, REG_58 0x3FC3, REG_5A = REG_5B = 0xAAAA, REG_5C 0xAA30, REG_5D (nbytes-1)<<8, REG_59 0x8068 -> 0x0068 -> 0x0868, REG_51 0, REG_2B 0x0005, REG_40 low 12 bits 1200 | [S0051 app/aprs_minimal.c#L150-L226] | SINGLE |
| APRS RX (S0154) | REG_58 0x33C3, REG_72 0x3065, REG_5A = REG_5B = 0xFEFE, REG_5C 0xAA30, REG_5D 0xFF00, REG_59 0x4068 -> 0x1068, REG_3F sync + almost-full + finished | [S0154 src/aprs.c#L33-L52] | SINGLE |
| BK4829 POCSAG RX 1200/2400 (Ferrite) | FSK 1.2K or 2.4K, POCSAG sync codeword as 4-byte sync, 16 preamble bytes, CRC off, words read as they fall due rather than on almost-full | [S0083 manual/27-decoders.md#L47] | SINGLE |
| BK4829 direct 2-FSK 2400 RX | REG_58 0x00E9, REG_72 0x60CB, RX HPF off; FFSK 1200/1800 RX never synced on a BK4829 | [S0438] | SINGLE |

MDC1200 framing: the packet bytes are built in software (3 preamble bytes 0x00, 5-byte sync 07 09 2A 44 6F, op, arg, 16-bit unit id, 16-bit CRC, a status byte, then the rate-1/2 K=7 convolutional-coded copy), converted
by "XOR with the previous bit and invert" and pushed through the FFSK 1200/1800 modem; on RX the sync word registers hold the bit-XORed form of the sync (0xFB 72 40 99 A7 -> REG_5A 0x7240, REG_5B 0x99A7) and the code
re-inserts the missing sync bytes and flips bits if REG_0B[7] (sync negative) was set. [S0002 mdc1200.c#L15-L36], [S0002 mdc1200.c#L264-L420], [S0002 mdc1200.c#L619-L700] SINGLE (S0128, S0542 copy it)

## Variants and BK4829 notes

| Topic | Variant | Sources |
|---|---|---|
| 2400 baud on BK4829 | K1 firmware: doubling REG_72 (`0x60CA`) broke modulation, FFSK 1200/2400 mode 011 transmitted nothing; BK4829 app note says the 2400 variants need Beken's proprietary macros | [S0005 App/driver/bk4829.c#L1099-L1115] SINGLE |
| FFSK 1200/2400 on BK4819 TX | S0051 measured mode 011 as unusable (no 2400 Hz appears); mode 001 really sends 1200/1800 Hz and REG_71 does not change the tone pair | [S0051 app/aprs_minimal.c#L186-L199] SINGLE |
| APRS RX mode | S0154 uses RX mode 4 with RX BW 1; S0051 and Hermes use RX mode 7 | [S0154 src/aprs.c#L44], [S0051 app/aprs_minimal.c#L381-L387] SINGLE |
| BK4829 modulator | AC-coupled: it transmits transitions, not held levels, so POCSAG NRZ runs of identical bits collapse; deviation needs REG_40 about 0x19FC (vs 0x1470 on BK4819 for +/-4.5 kHz); scrambler must be off (REG_59 0x0868) | [S0436], [S0036] |
| BK4829 RX | Direct 2-FSK D/2400 receives; the FIFO word has the first byte on air in its low half | [S0438] SINGLE |
| TX clock level | TX tone2 gain 96 everywhere; RT-470X 0x34 | [S0070 docs/bk4819-regwrites.md#L258] SINGLE |
| GFSK / FT4 | A linear-satellite FT4 experiment writes REG_71 per 4-GFSK symbol (`f * 1353245 >> 17` = f * 10.3244) with REG_70 = 0x00E0 (Tone2 enable) and REG_30 = 0x0302; claims unverified (Tone1 is not enabled) | [S0049 uvk5cec-0.3q/app/ft4_tx.c#L77-L98], [S0049 uvk5cec-0.3q/app/ft4_tx.c#L150-L152] SINGLE |
| Hermes docs | The Hermes physical-layer register page lists REG_58 `0x2C01` while its own field table composes `0x3F03`, and REG_5D `0x8000` for 128 bytes; treated as unreliable | [S0169 src/docs/content/docs/rfc/physical/04-bk4819-registers.mdx], [S0169 src/docs/content/docs/rfc/physical/01-modulation.mdx#L30-L55] SINGLE |
| BK4815/BK4818 frame compatibility | Application note: to talk to a BK4815/BK4818 radio, build that chip's Addr/Type/Size/CRC-A/Payload/CRC-B frame in the data part, switch the BK4819 hardware CRC off and use the same preamble and sync word on both | [S0453 p.9] DS |
| FSK frame limits (app note) | Preamble 1-16 bytes, sync 2 or 4 bytes, data up to 1024 words, optional 2-byte CRC; 1 word = 2 bytes; FSK shares REG_70/REG_72 with Tone2, so it can run together with DTMF/5-tone receive | [S0453 p.9-10] DS |
| MDC1200 note (app note) | Default mode 1200/1800; 1200/2400 needs a vendor macro; the same hardware also supports HDC1200; MDC and NOAA SAME rate registers are the Tone2 registers | [S0453 p.11-12] DS |
| POCSAG receive on BK4819 (K6-LBJ-RX candidate, unverified on hardware) | REG_70 = 0x00E0, REG_72 = 0x3065, REG_58 = 0x00C1, REG_5A = 0x7CD2, REG_5B = 0x15D8 (POCSAG sync word), REG_5C = 0x5625 (CRC off), REG_5D = 0xFFE0 (2048 bytes, the maximum of the 11-bit field, about 13.7 s at 1200 baud), REG_5E = 0x0204 (RX almost-full at 4 words), REG_59 = 0x10F8 (RX on, 16-byte preamble, 4-byte sync, no scrambler). The chip consumes the sync, so software re-inserts it; words are read low byte first and REG_0B[7] marks negative polarity | [S0185 docs/FSK_ADAPTER_DESIGN.md] SINGLE |
| FFSK receive hand-off plan (K6-LBJ-RX, unverified) | Mode REG_58 RX 111 / BW 001, 2-byte sync REG_59[3] = 0 with REG_5A = 0xAAAA as an alternating-preamble match, TX enable REG_59[11] = 0; for 664 bits (83 bytes) after the 16-bit match the plan computes REG_5D = 0x5200 (82 << 8, length minus one). Not approved for device use by its author; raw FIFO capture still pending | [S0185 research/tdcsrx_rx03/K6_BK4819_FIFO_ADAPTER.md] SINGLE |
| MDC TX length field (ApeX Edition, BK4829) | ApeX MDC bursts write REG_5D as the raw FIFO byte count (0x1A00 for 26 bytes, 0x2E00 for 46 bytes; 78-byte stream fits the 128-word TX FIFO); the author records that the length-minus-one / preamble-stripped encoding (0x1400, 0x2800) gave no audible burst on real hardware. The hardware adds 6 preamble + 4 sync bytes and a guard (11 bytes) before the FIFO bytes at 1200 bps; the firmware blind-waits ((bytes + 11) x 20 / 3 + 35) ms because REG_0C[0] reads "done" immediately on this path and truncates the burst. The stock roger burst on the same firmware uses REG_5D = 0x0D00 for a 14-byte table (minus one) | [S0142 App/driver/mdc.c#L33-L36], [S0142 App/driver/mdc.c#L313-L327], [S0142 App/driver/bk4829.c#L1843] SINGLE (see conflicts K7) |
| PC-side FSK chat (QuanshengDock) | PC writes REG_70 0x00E0, REG_72 0x3065, REG_58 0x00C1, REG_5C 0x5665, REG_5D 0x4700, REG_3F 0x8000, REG_59 0x8068 then 0x0068, 33 data words framed by 0xABCD / CRC / 0xDCBA, enables TX with REG_59 = 0x2868 and polls REG_0C[0] up to 10 times at 125 ms | [S0151 QuanshengDock/ExtendedVFO/BK4819.cs#L333-L355] SINGLE (same framing as stock aircopy) |
| Raw FSK discriminator receive (RS41 radiosonde) | For 4800 baud GFSK the firmware sets REG_30 = 0 then 0xBFF1, RF bandwidth 4.5 kHz x2 on both REG_43 fields in 25 kHz mode, sets REG_2B bits 10:8 = 1 (RX HPF, LPF and de-emphasis off), writes REG_4D = 0, REG_4E = 0x206F (squelch off), REG_13 = 0x03FF (maximum LNA/gain) and REG_48 Gain2 = 30 | [S0543 app/radiosonde.c#L299-L364] SINGLE |

## Open questions

- REG_58 RX mode 5 (stock `0x37C3`), REG_58[7:6], REG_59[8] and [2:0], and the other REG_5C bits are undocumented.
- Exact meaning of the length field when CRC is enabled (whether the hardware CRC adds two bytes beyond REG_5D).
- Whether REG_5D takes N or N-1 (vendor and the working stock aircopy say N-1; ApeX MDC bursts on the BK4829 reportedly only work with N, see the variants table).
- CRC polarity bit (REG_0B[4]).
- Maximum reliable packet length given an 8-word RX FIFO and the 128-word TX FIFO.

See also (source conflicts): [C028](../../conflicts.md#c028) REG_58 <7:6> FSK enable field; [C029](../../conflicts.md#c029) FSK RX mode code for FFSK 1.2k/1.8k and APRS; [C040](../../conflicts.md#c040) FFSK 1200/2400 (REG_58 mode 011) and 2400 baud FSK; [C060](../../conflicts.md#c060) Other incorrect source comments and code behaviour.
