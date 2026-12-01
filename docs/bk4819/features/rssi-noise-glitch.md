# RSSI, ex-noise and glitch measurements (BK4819)

## Summary

The chip continuously reports three receive-quality readings: signal strength ([REG_67](../registers/REG_67.md)),
an out-of-band "ex-noise" level ([REG_65](../registers/REG_65.md)) and a glitch count
([REG_63](../registers/REG_63.md)). They feed the hardware squelch ([squelch](squelch.md)) and are used by firmware for
S-meters, scanning and spectrum sweeps ([spectrum-scan](spectrum-scan.md)). Read-back needs no enable bit; the
readings are valid while the RX chain is on ([sequences/rx](../sequences/rx.md)).

## Registers involved

| Register | Bits | Meaning | Conf. | Sources |
|---|---|---|---|---|
| [REG_67](../registers/REG_67.md) | `<8:0>` | RSSI, 0.5 dB/step, `dBm = raw / 2 - 160` | DS | [S0463 p.26], [S0466 p.22], [S0027 p.21] |
| [REG_65](../registers/REG_65.md) | `<6:0>` | ex-noise indicator, "dB/step" (BK4829: ">10 kHz AF" noise) | DS | [S0463 p.26], [S0466 p.22], [S0486 p.33] |
| [REG_63](../registers/REG_63.md) | `<7:0>` | glitch indicator (BK4829: glitch count within about 10 ms) | DS | [S0463 p.26], [S0466 p.21], [S0486 p.33] |
| [REG_64](../registers/REG_64.md) | `<15:0>` | voice amplitude out (mic), see [vox](vox.md) | DS | [S0466 p.22] |
| [REG_6F](../registers/REG_6F.md) | `<6:0>` | AF TX/RX input amplitude in dB (BK4829 `<7:0>`) | DS | [S0466 p.22], [S0486 p.35] |
| [REG_62](../registers/REG_62.md) | BK4829 `<14:8>` | signal strength after RX ADC, LSB = dB; K5 forks read `<15:8>` as "AGC RSSI" and `<7:0>` as "LNA peak RSSI" | DS / SINGLE | [S0486 p.33], [S0075 src/driver/bk4819.c#L1063-L1067] |
| [REG_66](../registers/REG_66.md) | BK4829 `<14:8>`, `<6:0>` | upper / lower adjacent-channel relative power | DS | [S0486 p.33-34] |
| [REG_7E](../registers/REG_7E.md) | `<11:5>` | AGC's internal signal strength (see [agc](agc.md)) | SINGLE | [S0003 driver/bk4819.c#L331-L352] |
| [REG_61](../registers/REG_61.md) | `<7:0>` | SNR (hawk5, not in vendor docs) | SINGLE | [S0075 src/driver/bk4819.c#L1095] |
| [REG_0C](../registers/REG_0C.md) | `<1>` | squelch result | DS | [S0466 p.6] |

All readers mask: RSSI `& 0x01FF`, noise `& 0x007F`, glitch `& 0x00FF` [S0001 driver/bk4819.c#L741-L744],
[S0003 driver/bk4819.c#L1452-L1475], [S0075 src/driver/bk4819.c#L1069-L1079], [S0086 src/bk4819_ll.c#L446-L473]. MULTI.

## Formulas

- `dBm = raw / 2 - 160` (raw 0..511 gives -160 to +95.5 dBm), `raw = (dBm + 160) * 2`
  [S0003 driver/bk4819.c#L360-L365], [S0075 src/helper/measurements.c#L26], [S0546 platform/drivers/baseband/BK4819.c#L283-L286],
  [S0083 manual/12-squelch.md#L62]. DS formula, MULTI usage.
- Gain-compensated RSSI: when software changes the RF gain (AM fix), add the gain reduction back: egzumer adds
  `gain_diff_dB` to the dBm value (or `2 * gain_diff_dB` to the raw count in the spectrum analyzer)
  [S0003 ui/main.c#L198-L205], [S0003 app/spectrum.c#L314-L326]. SINGLE. A commented-out `- rx_gain_dB` in the dBm helper
  shows the author considered correcting for the table gain generally [S0003 driver/bk4819.c#L363]. SINGLE.
- Per-band display corrections (K5, egzumer): add `-15, -25, -20, -4, -7, -6, -1` dB for bands 1..7
  (50, 108, 137, 174, 350, 400, 470 MHz starts) [S0003 ui/main.c#L42-L50]. SINGLE. Robzyl adds a raw offset of +5 on
  UHF for its spectrum noise floor [S0100 app/spectrum.c#L146], [S0100 app/spectrum.c#L798]. SINGLE.
- S-meter (egzumer): `S0 = -S0_LEVEL dBm`, `S9 = -S9_LEVEL dBm`, calibration defaults 130 and 76; `s = clamp((dBm - S0)
  * 100 / (S0_9_span * 100 / 9), 0, 9)` [S0003 ui/main.c#L198-L209], [S0003 settings.c#L137-L142]. SINGLE.
- nicFW works in raw counts above a per-band noise floor: floor 90 up to 107.5 MHz, 110 up to 137.6 MHz, 100 up to
  173.7 MHz, 68 up to 350 MHz, 74 up to 399.7 MHz, 72 up to 469.9 MHz, 62 above (breakpoints are high words
  0xA4, 0xD2, 0x109, 0x216, 0x262, 0x2CD of the 10 Hz frequency word); signal = `raw - floor` clamped at 0
  [S0235 nicfw/bk4819/rssi.c#L126-L150]. SINGLE.
- Ex-noise and glitch have no unit conversion; lower is better (clean signal), see [squelch](squelch.md).

## Procedure: read a settled RSSI

1. After a retune the chip needs time: the first sample after tuning is stale. D10S/armel scanners discard one RSSI
   conversion after `REG_38/39` and `REG_30` retrigger and use the next [S0237 docs/bk4829-upstream-evidence.md#L22]. SINGLE.
2. Optionally poll the glitch count to detect settling: egzumer waits while `REG_63 & 0xFF >= 255` in 100 us steps;
   D10S treats `>= 200` as busy; AFIK reads up to 8 times until below 200 [S0003 app/spectrum.c#L314-L326],
   [S0237 docs/spectrum-algorithm.md#L25], [S0132 crates/radio-bk4819/src/receive.rs#L116-L124]. SINGLE each (INFER: the
   glitch count is high while the PLL/VCO is still settling).
3. Read `REG_67 & 0x1FF`.

Averages: egzumer's AM fix averages the new sample with the previous one [S0003 am_fix.c#L288-L294]; Ferrite's scope averages the
current and previous sweep per bar [S0083 manual/21-scope.md#L41]. SINGLE each.

## Timing

Robzyl waits `DelayRssi` ms (default 2, menu 1..6 ms; 12 ms while a signal is being listened to) between tune and read
[S0100 app/spectrum.c#L61], [S0100 app/spectrum.c#L795-L796]; hawk5 waits 50 us (fast) or 1200 us (precise tune)
[S0075 src/helper/scan.c#L36], [S0075 src/helper/scan.c#L72]; stock K1 scope dwell about 10 ms [S0083 manual/21-scope.md#L41].
All SINGLE; see [spectrum-scan](spectrum-scan.md).

## Variants between implementations

BK4829 adds REG_62/REG_66 measurements and defines REG_63 as a 10 ms window count; BK4829 RSSI formula is the same
[S0486 p.33-34]. DS.

## Open questions

- Whether `dBm = raw/2 - 160` is band-flat; per-band offsets above are display corrections only.
- Unit and scaling of the ex-noise indicator.
- REG_62 bit layout (BK4819).

See also (source conflicts): [C027](../../conflicts.md#c027) REG_4D / REG_4E glitch thresholds reversed in the vendor demo; [C031](../../conflicts.md#c031) REG_61 SNR byte; [C032](../../conflicts.md#c032) REG_62 byte assignment; [C042](../../conflicts.md#c042) RSSI to dBm offset.
