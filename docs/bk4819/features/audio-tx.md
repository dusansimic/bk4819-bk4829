# Transmit audio path: mic gain, deviation, filters, mute (BK4819)

## Summary

Transmit audio enters through the MIC ADC (enabled by [REG_30](../registers/REG_30.md)`<2>`), passes AF TX filters
(HPF300, LPF1, pre-emphasis, LPF2), an optional compander and ALC / mic AGC, and frequency-modulates the synthesizer.
The deviation scale is [REG_40](../registers/REG_40.md); mic sensitivity is [REG_7D](../registers/REG_7D.md).
There is no PA-linearity or modulation-index API beyond these. BK4829 differs in mic gain width, ALC location and
default tables; see [diff-vs-bk4829](../../bk4829/diff-vs-bk4819.md) and leads.

## Registers involved

| Register | Role |
|---|---|
| [REG_7D](../registers/REG_7D.md) | `<4:0>` mic sensitivity (BK4819), 0.5 dB/step |
| [REG_19](../registers/REG_19.md) | `<15>` MIC PGA AGC disable |
| [REG_4B](../registers/REG_4B.md) | `<5>` ALC (AF level controller) disable |
| [REG_40](../registers/REG_40.md) | `<12>` enable RF TX deviation, `<11:0>` deviation |
| [REG_2B](../registers/REG_2B.md) | `<2>` TX HPF300, `<1>` TX LPF1, `<0>` pre-emphasis disables |
| [REG_43](../registers/REG_43.md) | `<8:6>` AF TX LPF2 bandwidth |
| [REG_44](../registers/REG_44.md), [REG_45](../registers/REG_45.md), [REG_74](../registers/REG_74.md) | TX 300 Hz / 3 kHz response coefficients |
| [REG_47](../registers/REG_47.md) | `<0>` bypass all AF TX filters |
| [REG_50](../registers/REG_50.md) | `<15>` AF TX mute |
| [REG_7E](../registers/REG_7E.md) | `<5:3>` TX DC filter bandwidth |
| [REG_64](../registers/REG_64.md), [REG_6F](../registers/REG_6F.md) | read-back voice amplitude / AF TX-RX input amplitude (dB) |

## Mic gain (REG_7D)

| Bits | Meaning | Conf. | Sources |
|---|---|---|---|
| 4:0 | MIC sensitivity tuning, 0x00 min ... 0x1F max, 0.5 dB/step (reset field 0x10) | DS | [S0463 p.10], [S0466 p.23], [S0027 p.7] |
| 15:5 | undocumented; reset word 0xE550; firmware writes 0xE940 (K5, RT-890 OEFW), 0xE94C (nicFW init), 0xE959 (OpenRTX) | MULTI | [S0466 p.26], [S0001 driver/bk4819.c#L45], [S0225 driver/bk4819.c#L582-L588], [S0235 nicfw/bk4819/bk4819.h#L24], [S0546 platform/drivers/baseband/BK4819.c#L67] |

Write: `REG_7D = 0xE940 | level` with level 0..31 (K5: stock EEPROM byte, `Mic < 32 ? Mic : 15`; egzumer menu
levels map to {3, 8, 16, 24, 31}) [S0001 radio.c#L509], [S0001 board.c#L733], [S0003 misc.c#L80]. MULTI-lineage
constant; the write happens in the RX setup that precedes TX [S0001 radio.c#L509]. RT-890 OEFW uses a per-band
calibration value, separate for narrow and wide [S0225 driver/bk4819.c#L582-L588]. SINGLE.

Minimum mic gain (field 0) is used for M17 via bypass, where the digital source drives TX [S0546 platform/drivers/baseband/radio_C62.cpp#L139].
SINGLE.

## MIC AGC and ALC

- `REG_19<15>` MIC PGA gain controller disable: reset value 0x9041 has the bit set (disabled). K5 firmware writes
  `REG_19 = 0x1041` (bit cleared = enabled) at init [S0466 p.25], [S0001 driver/bk4819.c#L44]. DS for the field, MULTI for the K5
  write (K5 lineage; hawk5 repeats it) [S0075 src/driver/bk4819.c#L1245]. TRM: disable it (`REG_19<15> = 1`) and also ALC
  (`REG_4B<5> = 1`) for DMR/digital TX [S0463 p.27]. DS.
- `REG_4B<5>` ALC disable: reset word 0x7100 (ALC enabled) [S0466 p.25]. DS. Observed writes: 0x7102 "enable TX audio
  AGC", 0x7120 "disable TX audio AGC" [S0002 driver/bk4819.c#L1089-L1103]; RT-890 OEFW and OpenRTX init write 0x7102
  [S0225 driver/bk4819.c#L226], [S0546 platform/drivers/baseband/BK4819.c#L77]. MULTI.
- Other constants written alongside by RT-890 OEFW and OpenRTX identically (undocumented): `REG_53 = 0xE678`
  (vendor reset 0xE66C), `REG_2C = 0x5705`, `REG_77 = 0x88EF`, `REG_26 = 0x13A0`; 1o11 writes `REG_53 = 0xE678`,
  `REG_2C = 0x5705`, `REG_26 = 0x13A0`, `REG_4B = 0x7102`, `REG_2A = 0x4F18`, `REG_1E = 0x4C58` in a disabled
  (RT-890) block [S0225 driver/bk4819.c#L222-L228], [S0546 platform/drivers/baseband/BK4819.c#L73-L82],
  [S0002 driver/bk4819.c#L127-L138]. MULTI for the values; meaning unknown (REG_53 is "ALC time constant" on BK4829
  [S0486 p.29-30]).

## TX deviation (REG_40)

`REG_40<12>` enables RF TX deviation, `<11:0>` is the deviation tuning, "for both in-band signals and sub-audio
signals" [S0463 p.10], [S0466 p.16]. DS. Reset word 0x34D0 (field 0x4D0 = 1232, bit 12 set, bit 13 set) [S0466 p.25].

Values written by implementations:

| Implementation | Value | Notes | Conf. | Sources |
|---|---|---|---|---|
| K5 stock / DualTachyon / OneOfEleven / egzumer | not written | chip reset 0x34D0 stays; `set_TX_deviation` is a no-op in 1o11 | MULTI | [S0002 driver/bk4819.c#L442-L456] |
| sfotis ssbtx | `REG_40 = ((dev>0)<<12) | dev` with `dev = Deviation * 0x5B`, default 8 (0x2D8) per modulation | SINGLE | [S0544 driver/bk4819.c#L698-L702], [S0544 radio.c#L271], [S0544 radio.c#L894-L900] |
| nicFW | `REG_40 = 0x3000 | (dev * 19 - (narrow ? 1 : 0))`; init writes 0x34F1 | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L178-L184], [S0235 nicfw/bk4819/bk4819.h#L27] |
| RT-890 OEFW | whole word from calibration (wide/narrow), minus 200 when scrambling | SINGLE | [S0225 driver/bk4819.c#L571-L580] |
| hawk5 | `(REG_40 & ~0x7FF) | (deviation*10) | (1<<12)` | SINGLE | [S0075 src/driver/bk4819.c#L1274-L1276] |
| POCSAG on K5 | `REG_40 = 0x1470` gives about 9 kHz deviation (+/-4.5 kHz) in WIDE | SINGLE | [S0036] |
| OpenRTX C62 M17 | `0x1582`, "raw value, not Hz" | SINGLE | [S0546 platform/drivers/baseband/radio_C62.cpp#L129-L133] |

Deviation is linear in the field per sfotis/nicFW usage (INFER). The same register scales CTCSS/DCS deviation.

## TX audio filters

| Item | Detail | Conf. | Sources |
|---|---|---|---|
| Disable bits | `REG_2B<2>` TX HPF300, `<1>` TX LPF1, `<0>` pre-emphasis; 0 = enabled | DS | [S0463 p.8-9], [S0466 p.9] |
| Bypass all | `REG_47<0> = 1` bypasses all TX filters | DS | [S0466 p.18] |
| TX LPF2 | `REG_43<8:6>` 3 kHz for 25 kHz spacing, 2.5 kHz for 12.5 kHz spacing, other codes in [filters-bandwidth](filters-bandwidth.md) | DS | [S0463 p.9], [S0466 p.17] |
| TX DC filter | `REG_7E<5:3>` 000 bypass, reset 101 | DS | [S0466 p.24] |
| Tone bypass for digital | `REG_47 |= 3`, `REG_7E &= 0xFFC7` | DS | [S0463 p.41] |

nicFW exposes a combined `REG_2B` word `(RX bits << 8) | TX bits`; value 8 (all) writes 0x0707
[S0235 nicfw/bk4819/bk4819.c#L227-L233]. SINGLE.

### AF response coefficients (300 Hz and 3 kHz)

`RF_SetAfResponse(tx, f3k, db)` adjusts the 300 Hz or 3 kHz corner by -1..+4 dB [S0463 p.9]. DS. The coefficient
words are not published; they appear in firmware:

| Adjust | REG_44 (TX 300 Hz) / REG_54 (RX) | REG_45 / REG_55 | REG_74 (TX 3 kHz) / REG_75 (RX) | Conf. | Sources |
|---|---|---|---|---|---|
| reset (0 dB) | 0x9009 | 0x31A9 | 0xF50B | DS | [S0466 p.25] |
| -3 dB | 0x935A | 0x2EFF | | SINGLE | [S0002 driver/bk4819.c#L142-L170] |
| -2 dB | 0x920B | 0x3010 | | SINGLE | [S0002 driver/bk4819.c#L142-L170] |
| -1 dB | 0x91C1 | 0x3040 | 0xFA02 | SINGLE | [S0002 driver/bk4819.c#L142-L170] |
| +1 dB | 0x8F90 | 0x31F3 | 0xE61C | SINGLE | [S0002 driver/bk4819.c#L142-L170] |
| +2 dB | 0x8F46 | 0x31E7 | 0xDF22 | SINGLE | [S0002 driver/bk4819.c#L142-L170] |
| +3 dB | 0x8ED8 | 0x3232 | 0xD42D | SINGLE | [S0002 driver/bk4819.c#L142-L170] |
| +4 dB | 0x8D8F | 0x3359 | 0xCC35 | SINGLE | [S0002 driver/bk4819.c#L142-L170] |

The 3 kHz values (0xFA02, 0xE61C, 0xDF22, 0xD42D, 0xCC35 for -1, +1..+4 dB) are also the RT-890 calibration-index
table; its 300 Hz table has seven (REG_44, REG_45) pairs by index: 0 (0x8BD7, 0x3507), 1 (0x8AED, 0x35E1),
2 (0x8A96, 0x3606), 3 (0x8908, 0x3779), 4 (0x8DDE, 0x335A), 5 (0x8EB3, 0x32BA), 6 (0x8F88, 0x3201),
default (0x8BE3, 0x352D) [S0225 driver/bk4819.c#L237-L279]. MULTI for the 3 kHz table (K5 and RT-890 agree);
SINGLE for the rest. OpenRTX writes pair index 6 and `REG_74 = 0xFA02` for TX [S0546 platform/drivers/baseband/BK4819.c#L105-L110]. SINGLE.

OneOfEleven's labelling of these 3 kHz values as "REG_75, TX 3 kHz" conflicts with the vendor assignment
(REG_74 = TX, REG_75 = RX) [S0002 driver/bk4819.c#L142-L170], [S0466 p.23]; vendor wins.

## TX mute

`REG_50<15> = 1` mutes the AF TX path "for DTMF TX or other applications" [S0463 p.10]. DS. Firmware words: mute
`REG_50 = 0xBB20`, unmute `REG_50 = 0x3B20` (reset 0x3B20) [S0001 driver/bk4819.c#L462-L470],
[S0003 driver/bk4819.c#L1027-L1035], [S0075 src/driver/bk4819.c#L830-L832], [S0546 platform/drivers/baseband/BK4819.c#L363-L379]. MULTI.
Used while sending DTMF/tones through the TX path so the microphone does not leak. See [sequences/tx](../sequences/tx.md).

## Level read-back (meter)

`REG_6F<6:0>` is the AF TX/RX input amplitude in dB; nicFW computes a TX modulation meter from it:
`level = reg & 0x7F; level = level > 55 ? level - 55 : 0; bar = level < 40 ? level*3 : 120` [S0235 nicfw/bk4819/bk4819.c#L428-L440].
SINGLE. `REG_64` (voice amplitude out) is the VOX amplitude, also readable as a mic meter [S0466 p.22]. DS.

## Procedure: prepare TX audio (K5)

1. In RX setup (before PTT): `REG_7D = 0xE940 | mic_gain` [S0001 radio.c#L509]. SINGLE
2. At TX entry: unmute `REG_50 = 0x3B20`, bypass exited (`REG_7E = 0x302E` and AF route muted), then `REG_30`
   TX word (see [sequences/tx](../sequences/tx.md)) [S0001 driver/bk4819.c#L525-L538]. SINGLE
3. Optional deviation write (`REG_40`) after the PA is on [S0544 radio.c#L894-L900]. SINGLE

## Timing

No timing documented for mic gain or deviation changes. OpenRTX waits 250 ms with only the MIC ADC enabled after init
so mic bias settles before audio starts ("otherwise the mic AGC can stay at a low gain") [S0546 platform/drivers/baseband/BK4819.c#L121-L130].
SINGLE.

## Variants between implementations

See tables. BK4829: mic gain field is 6 bits (`REG_7D<5:0>`, reset 0x1C), ALC disable is `REG_7D<6>`, and several TX
audio registers (REG_2C pre-emphasis gain, REG_2F soft limiter, REG_53 ALC time constants) are documented
[S0486 p.12-14, p.27-30, p.37]. Details in BK4829 pages. DS

### Flat (digital-mode) transmit and receive, K6 modification (Mobilinkd)

For 9600 baud GFSK and M17 4-FSK the K6 "DIG" mode (egzumer firmware base) does the following on the chip: no TX pre-emphasis and no RX de-emphasis; TX and RX 300 Hz high-pass filters off; TX and RX 3 kHz low-pass off and the TX low-pass bypassed; MIC AGC and ALC off; squelch disabled; REG_30 MIC ADC bit 2 pulsed on at power-up (RX DSP off) so the mic-line DC level settles. Board changes in the same article: remove C71 (100 nF after EARO) and bridge it, bridge C77 and replace R69 with 1 uF on the mic input, parallel two 10 uF with C31 at the audio amplifier input. [S0234 UV-K6.ipynb] SINGLE

- Mic-line bias: after power-on the mic input sits near 3 V instead of the nominal half of the ADC supply (about 1.35 V); enabling the MIC ADC (REG_30 bit 2) with the RX DSP (bit 0) off pulls it down, taking about 2.5 s with a 10 uF coupling capacitor and about 250 ms with 1 uF; with RX DSP on, the bias does not self-adjust. The author suspects the firmware's MIC AGC enable at init contributes (unchecked). [S0234 UV-K6.ipynb] SINGLE
- Turn-around (TX to RX recovery) measured on a scope: stock firmware 376 ms, egzumer 140 ms, the Mobilinkd DIG build 79 ms (by leaving the audio amplifier enabled during TX and avoiding some reconfiguration); PTT to full power is about 120 ms, of which 30 ms is key debounce. [S0234 UV-K6.ipynb] SINGLE
- The article keeps the volume knob at about one third rotation because the audio path overloads a TNC input otherwise; DIG deviation values are fixed for the TNC4 (output level 190 for wide GMSK, narrow 4-FSK). [S0234 UV-K6.ipynb] SINGLE
- The same figures corroborate the 250 ms mic-bias settle used in [../sequences/init.md](../sequences/init.md). SINGLE

## Open questions

- Units/scale of REG_40 in Hz per count (BK4819 vs BK4829 differ: POCSAG test needed 0x1470 on BK4819 and ~0x19FC
  on BK4829 for the same deviation) [S0036], [S0436].
- Role of REG_7D<15:5> and of REG_53, REG_2C, REG_26, REG_2A, REG_1E in the TX audio chain.

See also (source conflicts): [C019](../../conflicts.md#c019) REG_19 MIC AGC at init; [C023](../../conflicts.md#c023) TX low-pass LPF2 (REG_43<8:6>) selection; [C024](../../conflicts.md#c024) AF response coefficients: 0 dB baseline (REG_44/45, REG_54/55).
