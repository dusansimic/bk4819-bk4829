# Frequency scan and RSSI sweep (spectrum analyzers) (BK4819)

## Summary

Two different mechanisms exist:

1. The chip's hardware **frequency scan**: it measures the frequency of a strong carrier at LNAIN by itself
   ([REG_32](../registers/REG_32.md), result in [REG_0D](../registers/REG_0D.md)/[REG_0E](../registers/REG_0E.md)).
   Vendor requirement: signal amplitude larger than -40 dBm [S0463 p.37]. DS.
2. The firmware **RSSI sweep** ("spectrum"): step the synthesizer over a grid, wait, read
   [REG_67](../registers/REG_67.md), repeat. This is not a chip feature; it is retune + settle + read, and the quality
   depends on the settle time and on which filters and gains are set during the sweep.

## Registers involved

| Register | Role |
|---|---|
| [REG_32](../registers/REG_32.md) | `<15:14>` scan time, `<0>` scan enable, `<13:1>` undocumented (reset 0x122) |
| [REG_0D](../registers/REG_0D.md) | `<15>` scan busy (1) / finished (0); `<10:0>` result high bits |
| [REG_0E](../registers/REG_0E.md) | result low 16 bits |
| [REG_38](../registers/REG_38.md), [REG_39](../registers/REG_39.md) | tuning, 10 Hz units |
| [REG_30](../registers/REG_30.md) | retrigger VCO calibration (`<15>`), AF DAC `<9>` |
| [REG_43](../registers/REG_43.md) | channel filter per step |
| [REG_47](../registers/REG_47.md), [REG_48](../registers/REG_48.md), [REG_7E](../registers/REG_7E.md), [REG_13](../registers/REG_13.md) | mute, gain, AGC |
| [REG_67](../registers/REG_67.md), [REG_63](../registers/REG_63.md) | RSSI, glitch (settling indicator) |
| [REG_33](../registers/REG_33.md) | GPIO3/GPIO4 LNA filter path selection |

## Hardware frequency scan (REG_32)

| Field | Meaning | Conf. | Sources |
|---|---|---|---|
| REG_32<15:14> | scan time: 00 0.2 s, 01 0.4 s, 10 0.8 s, 11 1.6 s | DS | [S0463 p.37], [S0466 p.10] |
| REG_32<0> | scan enable | DS | [S0463 p.37], [S0466 p.10] |
| REG_32 reset | 0x0244 (bits 9, 6, 2 set) | DS | [S0466 p.25] |
| REG_0D<15> | 1 = busy, 0 = finished | DS | [S0463 p.37] |
| result | `freq_10Hz = (REG_0D<10:0> << 16) + REG_0E`, unit 10 Hz | DS | [S0463 p.37], [S0466 p.6] |

Firmware values: enable `REG_32 = 0x0245`, disable `REG_32 = 0x0244` (K5, 0.2 s) [S0001 driver/bk4819.c#L781-L790];
RT-890 OEFW start `REG_32 = 0x0B01` then wait 200 ms, stop `REG_32 = 0x0000` [S0225 driver/bk4819.c#L603-L611];
hawk5 `REG_32 = 0x0245 | (time << 14)` or `(time << 14) | (hz << 1) | 1` [S0075 src/driver/bk4819.c#L1115-L1125];
Robzyl and AFIK document `290 << 1` (0x0244) as the idle value [S0100 driver/bk4819.c#L1215-L1232],
[S0132 crates/radio-bk4819/src/receive.rs#L131-L133]. MULTI for 0x0245/0x0244 (K5 lineage and AFIK from the K1 tree),
SINGLE for 0x0B01. The meaning of bits 13:1 is unknown.

### Procedure (K5 frequency scanner)

1. Stop any scan (`REG_32 = 0x0244`, `REG_30 = 0`), set up RX normally.
2. Disable both LNA filter GPIOs (frequency value 0xFFFFFFFF): the scan input is the unfiltered LNAIN path.
3. Write `REG_32 = 0x0245`.
4. Every 210 ms (21 ticks of 10 ms) read `REG_0D`; if bit 15 is set, wait.
5. Result = `(REG_0D & 0x7FF) << 16 | REG_0E`. If the new result is within 100 units (1 kHz) of the previous one, count a hit,
   else reset the count.
6. Write `REG_32 = 0x0244`; if fewer than 3 consecutive hits, write `REG_32 = 0x0245` again.
7. After 3 hits tune the radio to the result and (optionally) start the CTCSS/DCS scan.

[S0001 app/scanner.c#L287-L330], [S0001 app/app.c#L984-L1011]. SINGLE lineage. The TRM describes the same use: scan, then
tune and run the CTCSS/CDCSS scan [S0463 p.37]. DS.

## RSSI sweep (spectrum analyzer)

### Common structure

1. Save `REG_30, REG_37, REG_3D, REG_43, REG_47, REG_48, REG_7E` (egzumer; fagci also `REG_13, REG_31, REG_40, REG_7D`)
   and restore them on exit [S0003 app/spectrum.c#L224-L246], [S0081 app/spectrum.c#L79-L81]. SINGLE.
2. Select the modulation ([modulation](modulation.md)), listen bandwidth, and AGC policy (menu offers locking `REG_13`).
3. For each step `f` in the grid: set frequency (`REG_38/39`), select the VHF/UHF LNA path (GPIO), retrigger the VCO
   calibration, wait, read RSSI.
4. When a threshold is exceeded, open audio: re-enable AF DAC (`REG_30<9>`), route (`REG_47<8>`), switch `REG_43` to the
   listen bandwidth; otherwise keep audio off and use the scan-step bandwidth.

### Retune and settle by implementation

| Implementation | Tune | Settle | Read | Conf. | Sources |
|---|---|---|---|---|---|
| egzumer / fagci spectrum | `REG_38/39`; LNA path; `REG_30 = 0` then write back saved `REG_30` (full recalibration) | poll `REG_63 & 0xFF` while >= 255, 100 us per poll (no fixed delay) | `REG_67 & 0x1FF` (+ `2*gain_diff` for AM fix) | SINGLE | [S0003 app/spectrum.c#L257-L265], [S0003 app/spectrum.c#L314-L326] |
| Robzyl (K5) | same | `DelayRssi` ms (1..6, default 2) when scanning, 12 ms when listening | `REG_67`, then a dummy read of `REG_63`; +5 on UHF | SINGLE | [S0100 app/spectrum.c#L792-L801] |
| hawk5 scanner | `REG_38/39` cached (only changed word is written); "precise" mode writes `REG_30 = 0x0200` then restores the saved `REG_30` (recalibration), fast mode only clears `REG_30<15>` and restores | 1200 us (precise) or 50 us (fast) | `REG_67` | SINGLE | [S0075 src/driver/bk4819.c#L433-L450], [S0075 src/helper/scan.c#L36], [S0075 src/helper/scan.c#L66-L73] |
| D10S / armel K1 scanners (BK4829) | tune, receiver setup | configured settle interval; discard the first RSSI after tuning; optional Turbo: poll `REG_63` (>= 200 busy) then accept when readings are stable | `REG_67 & 0x1FF` | SINGLE | [S0237 docs/bk4829-upstream-evidence.md#L21-L22], [S0237 docs/spectrum-algorithm.md#L25] |
| Ferrite scope (K1 stock-derived) | `REG_38/39`; `REG_30 = 0x0200` then `0xBFF1` (VCO recalibration) | dwell about 10 ms (stock tick) | `REG_67`; bar = average of this and last sweep | SINGLE | [S0083 manual/21-scope.md#L41] |
| AFIK (Rust) | frequency scan words; `REG_30` AF DAC bit cleared during the probe | read `REG_63` up to 8 times until < 200, then RSSI | `REG_67` | SINGLE | [S0132 crates/radio-bk4819/src/receive.rs#L116-L124], [S0132 docs/receive-control.md] |

The retrigger rule: after writing a new frequency, the VCO must be recalibrated by pulsing `REG_30<15>` (cleared then set) or
re-writing the whole `REG_30`; without it the synthesizer may not lock to the new channel (K5 spectrum and OneOfEleven
`set_rf_frequency(trigger_update)` do this) [S0002 driver/bk4819.c#L580-L592]. SINGLE.

### Scan-step bandwidth words

egzumer picks a REG_43 word per step size (list in [filters-bandwidth](filters-bandwidth.md)): narrow 1.7/2.5/3.75 kHz RF filters for steps up to
5 kHz, 4.25 kHz for 8.33-10 kHz, 4.5 kHz for 12.5 kHz, 25 kHz mode above [S0003 app/spectrum.h#L52-L85]. SINGLE. Step list (10 Hz units):
1, 10, 50, 100, 250, 500, 625, 833, 1000, 1250, 1500, 2000, 2500, 5000, 10000 [S0003 app/spectrum.h#L47-L50]. SINGLE.

### Audio and gain during sweeps

- Keep the speaker muted while hopping (AF DAC off and route off) and use a "listen" bandwidth when stopping on a signal
  [S0003 app/spectrum.c#L340-L356]. SINGLE.
- D10S disables AFC (`REG_73<4> = 1`) during sweeps [S0237 docs/bk4829-afc-status.md#L5-L12]. SINGLE.
- AGC: auto (hardware) is the default; locking `REG_13` for repeatability is a user option [S0003 app/spectrum.c#L124-L150]. SINGLE.

## Formulas

`bins = range / step`; `rssi_dBm = raw / 2 - 160` (+ band correction, see [rssi-noise-glitch](rssi-noise-glitch.md)).

## Timing summary

Fixed dwell from 50 us (hawk5 fast) to 12 ms; hardware scan 0.2 to 1.6 s per measurement (K5 poll 210 ms). The
datasheets state that on power-up or channel reselection the synthesizer settles in less than 0.3 ms
[S0455 p.4], [S0461 p.7], [S0275 p.8]. DS. Implementations that use dwells below 300 us (50 us "fast" mode) therefore
read before the PLL has settled and rely on the VCO-calibration retrigger and RSSI averaging; this is INFER.

## Variants between implementations

See table. BK4829: D10S/armel K1 pass a RSSI-discard rule and a 280 MHz LNA split (VHF/UHF paths).

## Open questions

- Minimum safe dwell versus REG_63 settling detection.
- Whether the REG_30 retrigger is required on BK4829 (Ferrite writes 0x0200 then 0xBFF1 per point).
- Function of REG_32<13:1>.

See also (source conflicts): [C022](../../conflicts.md#c022) REG_32 undocumented base bits.
