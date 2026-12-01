# Modulation and demodulation modes (BK4819)

## Summary

The BK4819 is an FM transceiver. Transmit is FM only: the audio modulates the synthesizer
directly [S0455 p.4]. DS. The vendor documents only the FM voice path plus a handful of
test/utility AF routes in [REG_47](../registers/REG_47.md)<11:8>; AM, SSB ("USB"), RAW and BYP
reception are implementation tricks built from undocumented AF route values, the zero-IF
selector [REG_3D](../registers/REG_3D.md), AFC off, and a different AGC policy.
BK4829 differences: see [diff-vs-bk4829](../../bk4829/diff-vs-bk4819.md).

Every receive mode shares one front end; the mode is chosen by what is written to
`REG_47<11:8>` (which demodulator output reaches the AF DAC), plus the side registers below.

## Registers involved

| Register | Role here |
|---|---|
| [REG_47](../registers/REG_47.md) | `<11:8>` AF output route (selects the demodulator output); `<13>` AF output inverse; `<0>` bypass all AF TX filters |
| [REG_48](../registers/REG_48.md) | `<3:0>` AF DAC gain (set to 0xF on every mode switch by fagci/egzumer) |
| [REG_3D](../registers/REG_3D.md) | IF selector: 0 = zero IF, 0x2AAB = 8.46 kHz IF |
| [REG_73](../registers/REG_73.md) | `<4>` AFC disable (1 = off) |
| [REG_7E](../registers/REG_7E.md) | AGC fix/auto and DC-filter bandwidths (BYP/RAW bypass the DC filters) |
| [REG_2B](../registers/REG_2B.md) | AF RX/TX filter disables (HPF300, LPF3K, de-emphasis, TX HPF/LPF1/pre-emphasis) |
| [REG_43](../registers/REG_43.md) | RF filter bandwidth / BW mode (see [filters-bandwidth](filters-bandwidth.md)) |
| [REG_3C](../registers/REG_3C.md) | crystal mode (abused by hawk5 to rescale IF and filters) |

## AF route values (REG_47<11:8>)

Reset value of REG_47 is 0x6140, i.e. route 1 [S0466 p.25]. DS.

| Value | Name | Meaning | Conf. | Sources |
|---|---|---|---|---|
| 0x0 | Mute | AF output muted | DS | [S0466 p.17] |
| 0x1 | FM / normal | Normal demodulated AF (FM) | DS | [S0466 p.17] |
| 0x2 | Tone out (RX) | Tone1 generator to AF, tone1 must be enabled first | DS | [S0466 p.17] |
| 0x3 | Beep out (TX) | Tone1 beep to AF while transmitting; also requires REG_03[9]=1 per vendor text | DS | [S0466 p.17] |
| 0x4 | RAW / baseband 1 | Demodulator output without IF filtering (an "SDR raw" output). Label differs between sources, see conflicts | CONFLICT ([C025](../../conflicts.md#c025)) | [S0003 driver/bk4819.h#L31], [S0075 src/driver/bk4819.h#L27], [S0268 driver/bk4819.h#L243] |
| 0x5 | USB / baseband 2 | Zero-IF baseband demodulator, used for SSB (both sidebands present, user retunes for LSB) | MULTI | [S0003 driver/bk4819.h#L32], [S0081 driver/bk4819.c#L350], [S0268 driver/bk4819.c#L106] |
| 0x6 | CTCSS/CDCSS out | Sub-audio detector audio, vendor "RX test" | DS | [S0466 p.17] |
| 0x7 | AM | AM-envelope demodulator output | MULTI | [S0003 driver/bk4819.h#L34], [S0225 driver/bk4819.h#L29], [S0235 nicfw/bk4819/bk4819.c#L245], [S0546 platform/drivers/baseband/BK4819.h#L160] |
| 0x8 | FSK out | FSK receive test output | DS | [S0466 p.17] |
| 0x9 | BYP / bypass | FM discriminator without AF filters, vendor "digital walkie-talkie" path | DS | [S0463 p.41], [S0081 driver/bk4819.c#L350], [S0546 platform/drivers/baseband/BK4819.h#L161] |
| 0xA..0xF | undocumented | Observed audio: 10 nothing, 11 and 12 distorted, 13 and 14 "interesting", 15 faint | SINGLE | [S0003 driver/bk4819.h#L37-L42] |

Hawk5 comment on route 5: "SSB, i.e. LSB and USB at the same time"; route 4: "SSB without IF filter"
(raw). [S0075 src/driver/bk4819.h#L27-L28]. SINGLE.

### Other REG_47 bits seen in writes

| Bits | Observation | Conf. | Sources |
|---|---|---|---|
| 14 | Always 1 in every full write (0x6040, 0x6142, 0x6740); not documented | MULTI | [S0001 driver/bk4819.c#L343], [S0235 nicfw/bk4819/bk4819.c#L235-L250], [S0546 platform/drivers/baseband/BK4819.c#L119] |
| 13 | AF output inverse mode = 1 (doc: 1 = inverse) | DS | [S0466 p.17] |
| 6 | Always 1 in K5-lineage full writes (0x..40); not documented | SINGLE | [S0001 driver/bk4819.c#L343] |
| 1 | TRM bypass example sets bits [1:0] = 11, commenting `[1]=1 for gain; [0]=1 for Tx`; bit 1 undocumented in the table | DS | [S0463 p.41] |
| 0 | AF TX filter bypass all (1 = bypass) | DS | [S0466 p.18] |

Full-word writers: K5 lineage writes `0x6040 | (route << 8)` [S0001 driver/bk4819.c#L343],
[S0003 driver/bk4819.c#L777-L780] (egzumer builds `(6<<12)|(route<<8)|(1<<6)`, same value). MULTI with
RT-890 OEFW [S0225 driver/bk4819.c#L289] and nicFW (0x60, 0x61, 0x67, 0x65, 0x63 high bytes with
low byte 0x40) [S0235 nicfw/bk4819/bk4819.c#L235-L250].
OpenRTX-C62 instead reads REG_47 and replaces only `<11:8>` to keep polarity and TX bypass
[S0546 platform/drivers/baseband/BK4819.c#L320-L326].

## Procedure: select a receive mode (fagci / egzumer)

Write order used by fagci `SetModulation` [S0081 driver/bk4819.c#L349-L355] and
egzumer `RADIO_SetModulation` [S0003 radio.c#L819-L851]: SINGLE

1. `REG_47 = 0x6040 | (route << 8)` with route 1 = FM, 7 = AM, 5 = USB, 9 = BYP, 4 = RAW.
2. `REG_48[3:0] = 0xF` (read-modify-write, AF DAC gain to maximum).
3. `REG_3D = 0` for USB, `REG_3D = 0x2AAB` for every other mode.
4. `REG_73[4] = 1` (AFC disabled) when the mode is not FM, otherwise 0.
5. egzumer only: apply the AGC policy for the mode (see [agc](agc.md)): AM uses a software gain
   loop (AM fix) with the hardware AGC locked, other modes use hardware AGC.

Confidence per step: step 1 route 7 for AM and AFC off outside FM is MULTI (K5 lineage plus independent
RT-890 sources nicFW and omegatee) [S0235 nicfw/bk4819/bk4819.c#L339-L347],
[S0268 driver/bk4819.c#L718-L745]; step 3 `REG_3D = 0` for USB only is MULTI (fagci plus nicFW)
[S0235 nicfw/bk4819/bk4819.c#L344]; step 2 (DAC gain 0xF) is SINGLE lineage (K5 forks only,
PUNKTRACKER repeats the same code) [S0042 driver/bk4819.c#L367-L383].

Other implementations of the same step set:

| Implementation | Mode setup | Conf. | Sources |
|---|---|---|---|
| nicFW (RT-890) | Per-VFO apply: route (REG_47 hi byte 0x61 FM, 0x67 AM, 0x65 USB), `REG_73` AFC bit (FM: clear bit 4 and OR 0x3800 = narrowest range; AM/USB: set bit 4), `REG_3D = 0` for USB else `ifTable[ifFreq]`, `REG_4A = 0x5448` for AM else `0x5450`, then `REG_37 = 0x1F0F` | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L339-L347] |
| RT-890 OEFW / omegatee | AM: route 7; FM: route 1; LSB route 4, USB route 5 (omegatee), AFC bit set for AM/SSB, cleared for FM; SSB additionally `REG_37 = 0x160F` and `REG_3D = 0x2B45` ("undocumented IF selection") | SINGLE | [S0268 driver/bk4819.c#L106-L121], [S0268 driver/bk4819.c#L718-L745] |
| hawk5 | route 1 for FM/AM/WFM (!), 5 for LSB/USB, 9 BYP, 4 RAW; AFC disable only for SSB; crystal-mode tricks below | SINGLE | [S0075 src/driver/bk4819.c#L25-L30], [S0075 src/driver/bk4819.c#L468-L517] |
| OpenRTX C62 | FM route 1, AM route 7, digital (flat) modes route 9 | SINGLE | [S0546 platform/drivers/baseband/radio_C62.cpp#L258-L263] |

## AM

Beyond route 7, AM needs special handling because the chip's AGC does not keep the AM demodulator out
of clipping. Documented in detail in [agc](agc.md); summary:

- egzumer: hardware AGC locked (`REG_7E<15>=1`, fix index 3), a 10 ms software loop writes `REG_13`
  from a 43-entry table based on RSSI ("AM fix"), target RSSI -89 dBm. SINGLE lineage
  [S0003 am_fix.c#L225-L376], [S0003 radio.c#L853-L879].
- Without AM fix: AGC auto, `REG_14 = 0x0000`, `REG_49 = (50<<7)|32 = 0x1920` for AM
  [S0003 driver/bk4819.c#L317] (Robzyl variant uses low threshold 20, value 0x1914) [S0100 driver/bk4819.c#L270]. SINGLE
- hawk5 AM extras: `REG_31 |= 1` (undocumented bit 0), `REG_42 = 0x6F5C` (FM: 0x6B5A), `REG_2A = 0x7434`
  (FM: 0x7400, "noise gate time constants"), `REG_2B = 0x0600` (RX HPF300 and LPF3K disabled; FM: 0),
  `REG_2F = 0x9990` (FM: 0x9890). SINGLE, attributed to an armel (F4HWN K1) pull request
  [S0075 src/driver/bk4819.c#L500-L516].
- AM RX bandwidth words: see [filters-bandwidth](filters-bandwidth.md) (nicFW 0x0028, hawk5 comment 0x347C).
- AF DAC gain reduced for AM on RT-890 OEFW: if the DAC gain nibble is above 4 it is lowered by 4
  before the REG_48 write [S0225 driver/bk4819.c#L473-L480]. SINGLE.

## USB / SSB

- Route 5, `REG_3D = 0` (zero IF), AFC off [S0081 driver/bk4819.c#L349-L355]. The BK4819 provides no
  sideband selector in any reviewed source: LSB and USB both use the same output, retune by the
  audio offset in software (hawk5 maps both to route 5) [S0075 src/driver/bk4819.c#L25-L30]. SINGLE.
  RT-890 omegatee uses route 4 for LSB and 5 for USB, an unconfirmed claim [S0268 driver/bk4819.c#L106-L121]. SINGLE.
- Hawk5 SSB: `REG_3C = 20424` (0x4FC8, crystal mode 11 "38.4 MHz") and `REG_3D = 0`, a way to rescale the
  chip's internal filters while the real crystal stays 26 MHz. SINGLE, INFER about purpose
  [S0075 src/driver/bk4819.c#L955-L985].
- RT-890 omegatee SSB: `REG_37 = 0x160F` (ANA and PLL LDO select 2.4 V, others unchanged), `REG_3D = 0x2B45`
  [S0268 driver/bk4819.c#L741-L745]. SINGLE.
- SSB transmit: not provided by the chip. sfotis `ssbtx` fork only adds per-modulation FM deviation presets
  (value `DeviationX * 0x5B` into `REG_40`, default 8) [S0544 driver/bk4819.c#L698-L702],
  [S0544 radio.c#L894]. SINGLE. DSB/SSB TX on BK4819/BK4829 is described as not a hidden-register feature
  by the F4HWN maintainer [S0432]. SINGLE.

## Wide FM ("WFM")

Hawk5 only: `REG_43` RF BW 7/7, BW mode 3, crystal mode 00 (13 MHz label: `REG_3C = 20232` = 0x4F08,
`REG_3D = 0x3555`), audio route 1. SINGLE [S0075 src/driver/bk4819.c#L486-L492],
[S0075 src/driver/bk4819.c#L955-L985].

## BYP and RAW

- Vendor bypass: `REG_47 |= (9 << 8) | 3` and `REG_7E &= 0xFFC7` (TX DC filter bypassed); leaving bypass
  mutes AF and restores `REG_7E` to the saved value [S0463 p.41]. DS.
- K5 firmware leave-bypass: `REG_47` route 0, then `REG_7E = 0x302E` [S0001 driver/bk4819.c#L519-L523]. SINGLE
- Hawk5 enter-bypass: clear `REG_7E<5:3>` and `<2:0>` (both DC filters bypassed) then route 9; exit writes
  route 0 and `REG_7E = 0x302E` [S0075 src/driver/bk4819.c#L892-L900]. SINGLE.
- OpenRTX C62 "flat audio" profile used for M17/TETRA over bypass route 9:
  `REG_2B |= 0x0707` (all six speech filters off), `REG_31 &= ~0x000C` (compander and VOX off),
  `REG_47<0> = 1` (TX filter bypass), `REG_4B<5> = 1` (ALC off), `REG_50<15> = 0`, `REG_70` tones off,
  `REG_7E<5:0> = 0` (both DC filters bypassed) [S0546 platform/drivers/baseband/BK4819.c#L334-L352].
  Additional M17 RX values: `REG_43 = 0x7808`, `REG_47<1> = 1`, `REG_48` gain1 -6 dB with gain2 0x3F
  [S0546 platform/drivers/baseband/radio_C62.cpp#L129-L141]. SINGLE.
  For TETRA the RX DC filter `REG_7E<2:0> = 0b110` is re-enabled to remove an IF DC tone
  [S0546 platform/drivers/baseband/radio_C62.cpp#L173-L186].

## Formulas

None; routes are enumerated values. IF frequency vs `REG_3D`: see the table below.

### REG_3D IF selector (BK4819)

| REG_3D | IF | Conf. | Sources |
|---|---|---|---|
| 0x0000 | zero IF | DS | [S0466 p.14] |
| 0x2AAB | 8.46 kHz (reset) | DS | [S0466 p.14] |
| 0x4924 | 7.25 kHz | DS | [S0466 p.14] |
| 0x6800 | 6.35 kHz | DS | [S0466 p.14] |
| 0x871C | 5.64 kHz | DS | [S0466 p.14] |
| 0xA666 | 5.08 kHz | DS | [S0466 p.14] |
| 0xC5D1 | 4.62 kHz | DS | [S0466 p.14] |
| 0xE555 | 4.23 kHz | DS | [S0466 p.14] |

If `REG_43<5> = 1` the IF is doubled [S0466 p.14]. DS. nicFW exposes the same seven non-zero values as a user
IF table [S0235 nicfw/core/codedata.h#L117-L125]. SINGLE. On the C62 in 25 kHz mode the IF was reported as
16.9 kHz (2 x 8.46) [S0546 platform/drivers/baseband/radio_C62.cpp#L173-L186]. SINGLE.
Spectrum analyzers expose `REG_3D` as a free "IF" tuning knob [S0081 app/spectrum.c#L72]. SINGLE.

## Timing

No settle times are documented for mode switches. egzumer's spectrum "ToggleRX(true), ToggleRX(false)" is used
once to avoid noise when entering spectrum mode [S0003 app/spectrum.c#L1296]. SINGLE.

## Variants between implementations

See table above. Biggest divergences: labelling of routes 4/5 (RAW vs LSB/USB), AM route (7 in all
BK4819 sources; hawk5 uses route 1 for AM and instead changes REG_2B/42/2A/2F), and whether AFC is forced off for AM.

## Open questions

- What are routes 10 to 15? Only audible descriptions exist.
- Which sideband does route 5 produce, and does route 4 differ from route 5 only by IF filtering?
- Meaning of undocumented REG_47 bits 14, 6, 1 and of REG_31 bit 0, REG_42, REG_2A, REG_2F.

See also (source conflicts): [C021](../../conflicts.md#c021) REG_30 bit 8 meaning; [C050](../../conflicts.md#c050) RAW / BYP receive on BK4829.
