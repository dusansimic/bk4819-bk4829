# Receive audio path: AF gain, filters, de-emphasis, DAC, mute (BK4819)

## Summary

The FM demodulator output passes AF RX filters (HPF300, LPF3K, de-emphasis), optional post-demod gain and
expander, then a three-stage gain network ([REG_48](../registers/REG_48.md): Gain1, Gain2, DAC gain) and the AF DAC
(enabled by [REG_30](../registers/REG_30.md)`<9>`). The AF route in [REG_47](../registers/REG_47.md)`<11:8>` decides
what reaches the DAC and doubles as the hardware mute. K5-class firmware has no software volume control: speaker
volume is an analog stage after the chip; software only sets REG_48 once per RX setup. BK4829 differs
(gain range, extra filters); see [diff-vs-bk4829](../../bk4829/diff-vs-bk4819.md).

## Registers involved

| Register | Role |
|---|---|
| [REG_48](../registers/REG_48.md) | `<11:10>` Gain1, `<9:4>` Gain2, `<3:0>` AF DAC gain |
| [REG_47](../registers/REG_47.md) | `<11:8>` route (0 = mute, 1 = FM audio) |
| [REG_30](../registers/REG_30.md) | `<9>` AF DAC enable |
| [REG_2B](../registers/REG_2B.md) | `<10>` RX HPF300, `<9>` RX LPF3K, `<8>` RX de-emphasis disables; `<15:14>` DC cancellation |
| [REG_43](../registers/REG_43.md) | `<2>` +6 dB gain after FM demodulation |
| [REG_54](../registers/REG_54.md), [REG_55](../registers/REG_55.md), [REG_75](../registers/REG_75.md) | RX 300 Hz / 3 kHz response coefficients |

## REG_48 fields

| Bits | Name | Values | Conf. | Sources |
|---|---|---|---|---|
| 15:12 | undocumented | reset 3; firmware writes 11 ("???, 0..15, no audible change") | SINGLE | [S0466 p.25], [S0001 app/app.c#L351], [S0081 app/app.c#L367-L373] |
| 11:10 | AF RX Gain1 | 00 = 0 dB, 01 = -6, 10 = -12, 11 = -18 | DS | [S0463 p.10], [S0466 p.18] |
| 9:4 | AF RX Gain2 | -26 dB ... +5.5 dB in 0.5 dB steps; 0x00 = mute; reset 0x3C | DS | [S0463 p.10], [S0466 p.18] |
| 3:0 | AF DAC gain (after Gain1/Gain2) | about 2 dB/step, 0xF max; reset 0xF | DS | [S0463 p.10], [S0466 p.18] |

Reset word 0x33CF [S0466 p.25]. DS.

Gain2 formula: code 1 is -25.5 dB and code 63 is +5.5 dB, so `gain_dB = (code - 52) * 0.5` for code >= 1
(derived from the vendor range; the ARDF fork lists the same end points "1 = -25.5 dB ... 63 = +5.5 dB")
[S0109 firmware-v1/app/ardf.c#L92-L96]. INFER. BK4829 range is -28 dB to +3.5 dB [S0486 p.26-27] so `(code - 56) * 0.5` there.

### Values written

| Implementation | REG_48 | Notes | Conf. | Sources |
|---|---|---|---|---|
| K5 stock (FM) | `0xB000 | (VOLUME_GAIN << 4) | DAC_GAIN` with calibration defaults 58 and 8 = 0xB3A8 | EEPROM bytes at 0x1F88+6/7; out of range falls back to 58 / 8 | SINGLE | [S0001 app/app.c#L351-L358], [S0001 board.c#L735-L750] |
| K5 stock (AM) | fixed 0xB3A8 | | SINGLE | [S0001 app/app.c#L350-L352] |
| K5 init | 0xB3A8 | `(11<<12) | (0<<10) | (58<<4) | (8<<0)` | MULTI | [S0001 driver/bk4819.c#L46], [S0002 driver/bk4819.c#L93-L96], [S0075 src/driver/bk4819.c#L1228-L1235], [S0225 driver/bk4819.c#L473-L495] |
| RT-890 OEFW | per-band calibration word for narrow / wide; AM lowers a DAC nibble above 4 by 4; FM lowers it by 3 when REG_01 reads 2, 3, 6 or 7 (undocumented register) | | SINGLE | [S0225 driver/bk4819.c#L155-L169], [S0225 driver/bk4819.c#L473-L495] |
| omegatee | `Gain2 = 0x3F`, DAC = 0xF, Gain1 = -6 dB for FM (code 1), 0 dB for AM/SSB | | SINGLE | [S0268 driver/bk4819.c#L756-L775] |
| OpenRTX C62 | init 0xB3C1; M17 RX uses Gain1 = -6 dB, Gain2 = 0x3F | | SINGLE | [S0546 platform/drivers/baseband/BK4819.c#L68], [S0546 platform/drivers/baseband/radio_C62.cpp#L137-L138] |
| ARDF attenuation steps | e.g. `(11<<12)|(0<<10)|(32<<4)|(6)` ... `(0<<12)|(3<<10)|(1<<4)|0` | extra "negative" gain below the minimum RF gain | SINGLE | [S0109 firmware-v1/app/ardf.c#L98-L122] |

fagci/egzumer write the same formula with user-controlled Gain2 and DAC gain fields (`VOLUME_GAIN`, `DAC_GAIN`)
[S0003 radio.c#L594-L599], [S0003 app/app.c#L471-L475]. SINGLE.

## RX AF filters

| Bits | Meaning (0 = enabled, 1 = disabled) | Conf. | Sources |
|---|---|---|---|
| REG_2B<10> | RX HPF300 | DS | [S0463 p.8], [S0466 p.8] |
| REG_2B<9> | RX LPF3K | DS | [S0463 p.8], [S0466 p.9] |
| REG_2B<8> | RX de-emphasis | DS | [S0463 p.8], [S0466 p.9] |
| REG_2B<15> | CTCSS/CDCSS DC cancellation after FM demod, reset 1 (BK4819 table only) | DS | [S0466 p.8] |
| REG_2B<14> | AF DC cancellation after FM demod, reset 1 (BK4819 table only) | DS | [S0466 p.8] |

Reset REG_2B = 0xC000 [S0466 p.25]. DS. The RX nibble of firmware words follows the same bit order: value 1 = de-emphasis
off, 2 = LPF off, 4 = HPF off; a combined word `(rx << 8) | tx` has been used as a user "AF filter" option
(nicFW) and in a reported tweak on K1 (0x300 sounded better than stock, 0x700 leaks CTCSS) [S0235 nicfw/bk4819/bk4819.c#L227-L233],
[S0431]. SINGLE. nicFW writes `REG_2B` as a whole word, clearing `<15:14>`.

AM extra: hawk5 sets `REG_2B = 0x0600` (RX HPF300 and LPF3K off) for AM [S0075 src/driver/bk4819.c#L506].
SINGLE.

### Response coefficients (REG_54, REG_55, REG_75)

Reset 0x9009, 0x31A9, 0xF50B [S0466 p.20, p.25]. DS. RX "300 Hz" pair and "3000 Hz" word; the dB-indexed
tables are in [audio-tx](audio-tx.md) (same words, different registers). Values seen:

| Source | REG_54 | REG_55 | REG_75 | Notes | Conf. | Sources |
|---|---|---|---|---|---|---|
| nicFW RX sequence | 0x9009 | 0x31A9 | 0xE102 | 3 kHz coefficient 57602 | SINGLE | [S0235 nicfw/bk4819/bk4819.h#L62-L75] |
| Robzyl "sound boost" | 0x90D1 | 0x3271 | 0xFC13 | menu option in spectrum listen mode | SINGLE | [S0100 app/spectrum.c#L2907-L2909] |
| RT-890 OEFW | calibration index into the 300 Hz table | | 3 kHz table (+1..+4 dB, -1) | scramble on forces index 4 (-1 dB) | SINGLE | [S0225 driver/bk4819.c#L237-L279], [S0225 driver/bk4819.c#L445-L470] |

F4HWN's RxA profile also touches REG_54/55 ("IF receive profile and its gain"); the vendor calls them AF
response coefficients [S0431], [S0466 p.20]. Conflict of naming; use the vendor meaning.

## Mute and open audio

- Mute: `REG_47` route 0 (`0x6040`); squelch setup always ends with `SetAF(MUTE)` then RX turn-on
  [S0001 driver/bk4819.c#L327-L337]. Open: route 1 (`0x6140`) [S0001 driver/bk4819.c#L339-L344]. MULTI.
- Spectrum code toggles only `REG_47<8>`: for route 1/7/5 clearing the bit yields route 0/6/4, so it mutes FM
  only; AM then plays route 6 (CTCSS audio) and USB route 4 (INFER) [S0003 app/spectrum.c#L216-L222]. SINGLE.
- AF DAC on/off: `REG_30<9>` toggled by read-modify-write [S0003 app/spectrum.c#L249-L255]. nicFW uses whole words
  `REG_30 = 0xBFF1` (DAC on) and `0xBDF1` (DAC off) in RX [S0235 nicfw/bk4819/bk4819.c#L120-L129]. On the BK4829 a
  receive retune must not write `REG_30 = 0` while audio is open (click in the shared amplifier) [S0437].
  See [sequences/rx](../sequences/rx.md).

## Volume

No software volume in the stock chip path: volume is analog (K1: "the firmware has no volume control") and REG_48
is set once per RX setup [S0083 manual/32-sound.md#L32]. SINGLE (BK4829 device, same principle for K5).

## De-emphasis

Enabled by default (`REG_2B<8> = 0`). The chip has no selectable time constant on BK4819; BK4829 adds
`REG_2F<13:8>` de-emphasis gain and `REG_2C` pre-emphasis gain [S0486 p.12-14]. DS.

## Variants between implementations

See tables. BK4829 stock RX level reported as 0xB2BF (Gain2 -4.5 dB, DAC 15) by Ferrite; the chip default 0xB3FF
is 8 dB hotter and distorted [S0083 manual/32-sound.md#L32]. SINGLE (leads).

## Open questions

- Meaning of REG_48<15:12>.
- Exact dB of the DAC gain steps (about 2 dB each per vendor).

See also (source conflicts): [C024](../../conflicts.md#c024) AF response coefficients: 0 dB baseline (REG_44/45, REG_54/55).
