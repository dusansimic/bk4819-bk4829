# Tone generator, single tones, roger beep, alarm, 5-tone / SelCall (ZVEI-style)

## Summary

Two programmable sine generators (Tone1 and Tone2) feed the TX modulator and, via the AF route, the local audio output.
Tone1: REG_71 (frequency word), REG_70[15] enable, REG_70[14:8] gain. Tone2: REG_72, REG_70[7] enable, REG_70[6:0] gain.
The same registers carry other jobs: REG_71 is the scrambler inversion frequency ([scrambler.md](scrambler.md)), REG_72 is the FSK
bit-rate word ([fsk.md](fsk.md)). Tone sequences (DTMF, 5-tone, selcall, roger, alarm, CW) are timed by the MCU by rewriting
the frequency word while toggling the TX-audio mute bit REG_50[15]. [S0463 p.16-17] DS

5-tone/SelCall reception uses the DTMF decoder hardware in "SelCall" mode with a different coefficient set. [S0463 p.15] DS

See also [dtmf.md](dtmf.md) (the DTMF special case), [interrupts-and-gpio.md](interrupts-and-gpio.md), sequences: [../sequences/tones.md](../sequences/tones.md).

## Registers involved

| Register | Role |
|---|---|
| [REG_70](../registers/REG_70.md) | Tone enables and gains |
| [REG_71](../registers/REG_71.md), [REG_72](../registers/REG_72.md) | Tone1 / Tone2 frequency words |
| [REG_50](../registers/REG_50.md) | Bit 15 TX audio mute (base value 0x3B20; muted 0xBB20) |
| [REG_47](../registers/REG_47.md) | AF output route |
| [REG_30](../registers/REG_30.md) | Power/path: TX tone path `0xC3FA`, local-only tone path `0x0302`, voice TX `0xC1FE`, RX `0xBFF1` |
| [REG_09](../registers/REG_09.md), [REG_21](../registers/REG_21.md), [REG_24](../registers/REG_24.md) | 5-tone RX coefficient set and decoder enable |
| [REG_0B](../registers/REG_0B.md), [REG_02](../registers/REG_02.md), [REG_3F](../registers/REG_3F.md) | Decoded symbol, found flag, enable |
| [REG_40](../registers/REG_40.md) | TX deviation (sets the on-air level of tones on BK4829) |

## Formulas

| Quantity | Formula | Conf. | Sources |
|---|---|---|---|
| Tone word (13/26 MHz crystal) | `word = f_Hz * 10.32444` | DS | [S0463 p.16] |
| Tone word (12.8/19.2/25.6/38.4 MHz) | `word = f_Hz * 10.48576` | DS | [S0463 p.16] |
| Reset values | REG_71 = 0x8517 = 3300 Hz, REG_72 = 0x2854 = 1000 Hz (consistent with the formula) | DS | [S0466 p.25-26], derived check INFER |
| Maximum frequency | 16-bit word, so f < 6347 Hz at 26 MHz; S0002 notes 12695 Hz for its `scale_freq` helper using Q15 arithmetic (not a chip statement) | INFER | [S0002 driver/bk4819.c#L46-L50] |
| Rounding | S0001 truncates (`(uint16_t)(f*10.32444)`), S0002/Ferrite/S0235/vendor tables round to nearest. They differ by 1 LSB for some frequencies (1750 Hz: 18067 vs 18068) | CONFLICT ([C039](../../conflicts.md#c039)) | [S0001 driver/bk4819.c#L691-L706], [S0002 driver/bk4819.c#L46-L50], [S0084 drivers/bk4829/src/lib.rs#L273-L277], [S0235 nicfw/bk4819/bk4819.c#L257-L263] |

Words that appear in sources: 500 Hz = 0x142A, 700 Hz = 0x1C3B, 520 Hz = 0x14F8, 780 Hz = 0x1F75, 915 Hz = 0x24E6, 1200 Hz = 0x3065,
1000 Hz = 0x2854, 2400 Hz = 0x60CB, 3300 Hz = 0x8517. [S0001 driver/bk4819.c#L890-L907], [S0086 src/bk_driver.c#L309-L337], [S0001 driver/bk4819.c#L495-L503], [S0438] MULTI

Gain: 7-bit linear-ish field; values used: 96 (0x60), 83, 66, 69 (0x45), 28, 23 (0x17), 60 (0x3C), 64 (vendor `TONE_GAIN` 0xC0 = enable + 0x40).
No absolute level mapping is documented; on BK4829 the on-air deviation is set by REG_40, not by the gain
(Ferrite measurements: at REG_40 low bits 0x50A, 800 Hz gives 1.82 kHz, 1000 Hz 2.43 kHz, 1200 Hz 3.04 kHz, 1500 Hz 3.89 kHz,
2475 Hz 4.30 kHz, because voice pre-emphasis is in the path). [S0083 manual/16-tones.md#L61-L63], [S0084 drivers/bk4829/src/tx.rs#L23-L32] SINGLE

### AF output route (REG_47[11:8]) values relevant to tones

| Value | Meaning | Conf. | Sources |
|---|---|---|---|
| 0 | Mute (normal RX AF mute) | DS | [S0482 p.6], [S0086 src/bk_driver.c#L164-L175] |
| 1 | Normal AF out | DS | [S0482 p.6] |
| 2 | Tone out for RX (enable Tone1 first) | DS | [S0482 p.6] |
| 3 | Beep out for TX (enable Tone1 first; REG_03[9] = 1 to enable AF in TX per the V3 note) | DS | [S0482 p.6] |
| 6 | CTCSS/CDCSS out for RX test | DS | [S0482 p.6] |
| 8 | FSK out for RX test | DS | [S0482 p.6] |
| 9 | Beken bypass route (vendor `RF_EnterBypass`: `REG_47 |= 9 << 8 | 3`) | DS | [S0086 src/bk_driver.c#L239-L244] |

The stock-derived drivers write `REG_47 = 0x6040 | (route << 8)`, i.e. keep bits 14:13 and 6 set (undocumented; bit 13 is "AF output inverse mode" in the V3 note).
[S0001 driver/bk4819.c#L339-L344], [S0482 p.6] MULTI

## Procedures

### Transmit a single tone on air (tone burst, 1750 Hz, alarm, CW ID)

1. Mute TX audio: `REG_50 = 0xBB20`. [S0001 driver/bk4819.c#L462-L466] MULTI
2. `REG_70 = 0x8000 | (gain << 8)` (Tone1 only; K5 stock gain 96 -> `0xE000`). [S0001 driver/bk4819.c#L691-L706] SINGLE
3. `REG_71` = tone word. [S0001 driver/bk4819.c#L691-L706] SINGLE
4. AF route: `REG_47 = 0x6040` (mute) or `0x6340` (route 3: local sidetone). [S0001 driver/bk4819.c#L339-L344] MULTI
5. Enable the TX path: `REG_30 = 0xC3FA`. Wait 50 ms, then unmute: `REG_50 = 0x3B20`. [S0001 driver/bk4819.c#L584-L598], [S0001 driver/bk4819.c#L691-L706] MULTI
6. Change frequency by rewriting REG_71 while the chip stays keyed; mute between tones for a clean gap. To end: `REG_70 = 0`, restore `REG_30 = 0xC1FE`, unmute.
   [S0004 driver/bk4819.c#L987-L1020] SINGLE

Variation: the vendor `RF_Txon_Beep` writes `REG_37 |= 0xF`, `REG_52 = base`, `REG_30 = 0`, `REG_30 = 0xC1FA | (1<<9)` (= 0xC3FA).
[S0086 src/bk_driver.c#L375-L382] DS

### Local-only tone (key beep, call tone, RX alarm)

Chip not transmitting: `REG_47` route 3 (beep) or route 2 (RX tone out, "Tone1 must be enabled first"); `REG_70` = Tone1 enable + gain;
`REG_30 = 0x0000` then `0x0302` (AF DAC, discriminator bit, TX DSP, no PA); `REG_71` = word; mute control via `REG_50`.
[S0086 src/bk_driver.c#L311-L336], [S0001 driver/bk4819.c#L434-L460], [S0482 p.6] DS, vendor demo and K5 drivers agree MULTI

The vendor demo key tone: REG_47 beep, REG_70 `0xC000`, REG_50 muted, REG_30 0 then 0x0302, 75 ms, then two tones 520 Hz and
915 Hz (100 ms each, unmuted), REG_30 0, REG_47 open, REG_70 0. The vendor "call/ring tone" transmits 520/780/520/780/520 Hz for 50 ms each,
75 ms mute, repeated 8 times after a 500 ms lead, then a 55 Hz tail for 300 ms. [S0086 src/bk_driver.c#L309-L372] DS

### Roger beep (end-of-transmission tone)

| Source | Tones | Timing |
|---|---|---|
| K5 stock-derived | 500 Hz (0x142A), then 700 Hz (0x1C3B), REG_70 `0xE000`, REG_30 `0xC3FA` | 50 ms lead (muted), 80 ms + 80 ms, then REG_70 = 0, REG_30 = `0xC1FE` |
| S0002 | type 1: 1540 Hz then 1310 Hz; type 2: 500 Hz then 700 Hz | 150 ms each |
| BK4829 stock K1 (Ferrite capture) | 1000 Hz then 850 Hz | 80 ms each, no lead-in |
| MDC roger | FFSK packet of seven words via the FSK FIFO | see [fsk.md](fsk.md) |

Sources: [S0001 driver/bk4819.c#L890-L907], [S0002 driver/bk4819.c#L1043-L1071], [S0083 manual/16-tones.md#L56] MULTI

The first tone after entering tone transmit on BK4829 "swells" with an 80 ms time constant (90 % at about 190 ms); Ferrite starts the sequence with the
generator silent for 200 ms. [S0083 manual/16-tones.md#L56] SINGLE

### Alarm sweep (K5 stock)

Repeatedly `REG_71` = word for `500 + 25*n` Hz (n counts up; wraps to 500 Hz after 1500 Hz) while transmitting the alarm. [S0001 app/app.c#L915-L927] SINGLE

### ZVEI-style single-tone sequence (F4HWN REGA alarm)

Five single tones sent with the single-tone sequence above: 70 ms per tone, 10 ms pause, 300 ms lead after keying, 100 ms tail; level 100.
Alarm sequence digits 2,1,4,1,4 = 1160, 1060, 1400, 1060, 1400 Hz; test sequence 2,1,3,0,1 = 1160, 1060, 1260, 2400, 1060 Hz.
[S0004 app/rega.c#L64-L78], [S0004 app/rega.h#L52-L58], [S0004 driver/bk4819.c#L987-L1020] SINGLE

## 5-tone / SelCall (vendor reference)

TX: `REG_47` beep route, `REG_70 = 0xE000` (Tone1, gain 96), TX mute, TX tone path (`REG_30 = 0xC3FA`), 50 ms, then for each symbol write REG_71,
unmute, 50 ms; finally mute, 50 ms, idle, restore, `REG_70 = 0`. [S0086 src/bk_5tone.c#L36-L76] DS

Vendor symbol/frequency/word table (the vendor demo plan, equal 141 Hz spacing; it is not ZVEI/CCIR/EEA):

| Symbol | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | A | B | C | D | E |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Hz | 600 | 741 | 882 | 1023 | 1164 | 1305 | 1446 | 1587 | 1728 | 1869 | 2151 | 2435 | 2010 | 2295 | 495 |
| REG_71 | 6195 | 7650 | 9106 | 10562 | 12018 | 13473 | 14929 | 16385 | 17841 | 19296 | 22208 | 25140 | 20752 | 23695 | 5111 |

[S0086 src/bk_5tone.c#L38-L55] DS

RX: write fifteen coefficients `REG_09 = (n << 12) | c[n]` with c = 0x74, 0x6E, 0x66, 0x5C, 0x53, 0x49, 0x3E, 0x30, 0x24, 0x18, 0xFB, 0xE2, 0x0B, 0xEF, 0x77
(same cosine formula as DTMF: `cos(3*pi*f*K/1024/128) * 128`, K = 10.32444); `REG_21 = 0x06FD`; `REG_24 = 0x802E | (threshold << 7)` (vendor threshold 24 -> `0x8C2E`:
enable bit 5, bit 4 = 0 for SelCall, 14 symbols); enable `REG_3F` bit 11; read the symbol from `REG_0B[11:8]` after each interrupt. [S0086 src/bk_5tone.c#L6-L29], [S0086 src/bk_5tone.c#L78-L116], [S0466 p.8] DS

Note the coefficient check: evaluating the formula for the table frequencies reproduces the written bytes within one LSB (computed here). INFER

## Variants between implementations

| Topic | Variant | Sources |
|---|---|---|
| Tone TX gain / deviation | see Gain above | |
| Word rounding | truncate vs round | see Formulas |
| REG_70 on RX alarm | K5 uses REG_47 route "TONE" (route 2) to hear a tone while receiving | [S0002 driver/bk4819.c#L923-L982], [S0086 src/bk_driver.c#L164-L170] |
| BK4829 | Generator phase-continuous; first tone swells; REG_40 sets tone deviation (stock K1 writes `0x50A`, Ferrite uses `0x43C` while tones play) | [S0048 README.md#L25], [S0083 manual/16-tones.md#L56-L63] |

## Open questions

- Absolute tone amplitude versus REG_70 gain (no table in the vendor documents).
- Maximum number of symbols and exact detection thresholds for SelCall mode (REG_24[3:0] documented only as "max symbol number").
