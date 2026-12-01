# TX output power and PA control (BK4819)

## Summary

TX output power is set with one register, [REG_36](../registers/REG_36.md): an 8-bit PA bias voltage on the PA
control output (pin 18, "PA regulator output", VRAMP in the reference schematic), an enable bit, and two 3-bit PA
gain fields. The chip's RF output ([REG_30](../registers/REG_30.md)`<3>` PA gain enable) drives an external
power amplifier whose bias is this PA-control voltage. Power levels (low/mid/high) are firmware policy: the bias
byte comes from per-radio calibration and the gain field is chosen by frequency. BK4829 uses the same REG_36
layout [S0486 p.19]. DS

## Registers involved

| Register | Role |
|---|---|
| [REG_36](../registers/REG_36.md) | PA bias, PA control enable, PA gain1/gain2 |
| [REG_30](../registers/REG_30.md) | `<3>` PA gain enable, `<1>` TX DSP, `<2>` MIC ADC, `<7:4>` PLL/VCO, `<15>` VCO cal |
| [REG_37](../registers/REG_37.md) | power blocks (LDOs); TX word 0x1D0F |
| [REG_33](../registers/REG_33.md) | GPIO output state: board PA enable and RX/TX path switches (GPIO0/GPIO1) |

## REG_36 fields

| Bits | Name | Values | Conf. | Sources |
|---|---|---|---|---|
| 15:8 | PA bias output | 0x00 = 0 V ... 0xFF = 3.2 V (about 12.5 mV/LSB) | DS | [S0463 p.29], [S0466 p.12], [S0027 p.24] |
| 7 | PA CTL output enable | 1 = enable, 0 = disable (output 0 V) | DS | [S0463 p.29], [S0466 p.12] |
| 5:3 | PA Gain1 | 111 max ... 000 min | DS | [S0463 p.29], [S0466 p.13] |
| 2:0 | PA Gain2 | 111 max ... 000 min | DS | [S0463 p.29], [S0466 p.13] |
| 6 | undocumented | set to 1 by RT-890 OEFW (0x7F gain byte) | SINGLE | [S0225 driver/bk4819.c#L559-L569] |

Reset 0x003F (bias 0, disabled, gain1 = gain2 = 7) [S0466 p.26]. DS.
Bias voltage of a code: `V = code * 3.2 / 255`.

## Power table (vendor, approximate, dBm)

Vendor table; rows are PA Gain2 (111 down to 000), columns PA Gain1 (111 down to 000). The orientation is deduced
from egzumer's annotated example (gain1 = 1, gain2 = 0 gives -14.9 dBm; gain1 = 4, gain2 = 2 gives 0.13 dBm)
[S0463 p.29], [S0003 driver/bk4819.c#L684]. DS for numbers, INFER for orientation.

| Gain2 \ Gain1 | 111 | 110 | 101 | 100 | 011 | 010 | 001 | 000 |
|---|---|---|---|---|---|---|---|---|
| 111 | 7.26 | 7.01 | 6.67 | 6.17 | 5.39 | 4.10 | 1.52 | -5.02 |
| 110 | 6.38 | 6.08 | 5.67 | 6.06 | 4.12 | 2.53 | -0.72 | -9.45 |
| 101 | 5.65 | 5.30 | 4.82 | 4.13 | 3.03 | 1.18 | -2.58 | -13.4 |
| 100 | 5.01 | 4.62 | 4.08 | 3.30 | 2.08 | 0.01 | -4.16 | -16.9 |
| 011 | 4.19 | 3.73 | 3.11 | 2.21 | 0.84 | -1.48 | -6.11 | -20.5 |
| 010 | 2.60 | 2.04 | 1.24 | 0.13 | -1.56 | -4.25 | -9.50 | -22.9 |
| 001 | 1.04 | 0.35 | -0.63 | -1.98 | -3.90 | -6.80 | -12.3 | -23.7 |
| 000 | -0.70 | -1.51 | -2.65 | -4.16 | -6.20 | -9.35 | -14.9 | -24.3 |

The entry "6.06" (row 110, column 100) breaks the monotone trend (likely a misprint for about 5.06) in every copy
of the table [S0463 p.29], [S0027 p.24], [S0482 p.15]. INFER.
Datasheet output range: -24 to +7 dBm in Rev. 1.0 [S0455 p.3], [S0455 p.8]; -5 to +8 dBm (v1.0 2021, and BK4829)
[S0461 p.13], [S0275 p.14]. DS.

## Firmware recipe (K5 lineage)

Value: `REG_36 = (bias << 8) | 0x80 | gain` with `gain = 0x08` (Gain1 = 1, Gain2 = 0) below 280 MHz and
`gain = 0x22` (Gain1 = 4, Gain2 = 2) at or above 280 MHz; bias 0..255 clamped. The frequency is compared in 10 Hz
units against 28 000 000. MULTI (DualTachyon, OneOfEleven, egzumer, hawk5 and the RT-890 stock-decompile all use 0x08
below the split and 0x22 above; OneOfEleven moves the split to 265 MHz and treats frequency 0 as gain 0)
[S0001 driver/bk4819.c#L301-L319], [S0002 driver/bk4819.c#L556-L575], [S0003 driver/bk4819.c#L666-L688],
[S0075 src/driver/bk4819.c#L883-L886], [S0086 src/bk4819_ll.c#L522-L538].

Bias comes from calibration (firmware policy, not chip behaviour): the stock EEPROM holds, per band (16 bytes) and per power level (low/mid/high), three calibration bytes taken at the lower band edge, the band middle and the upper band edge; the firmware turns them into one bias by frequency. The three bytes are called `low`, `mid`, `high` below (bias at lower edge, middle, upper edge); the middle frequency is the average of the band limits. [S0001 radio.c#L405-L409], [S0003 radio.c#L455-L480]. SINGLE lineage.

What the sources do, in order: `f <= lower` returns `low`; `f >= upper` returns `high`; `f <= middle` returns `mid + (mid - low)*(f - lower)/(middle - lower)`; otherwise `mid + (high - mid)*(f - middle)/(upper - middle)` (integer arithmetic). [S0001 frequencies.c#L103-L118], [S0003 radio.c#L455-L480] SINGLE

Observation (not chip behaviour): the lower-half branch starts from `mid` instead of `low`, so the result jumps from `low` at the band edge to about `mid` just above it and then rises above `mid` up to `2*mid - low` at the middle, where the upper branch restarts at `mid`. A continuous linear interpolation would use `low + (mid - low)*(f - lower)/(middle - lower)`. This is most likely a bug in the DualTachyon-derived firmware; the other lineages' interpolation was not checked. A driver should treat the bias as a calibration input and may use the continuous form. INFER (reasoning: discontinuity at both ends of the lower half and a non-monotonic result when `mid > low`)

Other PA writers:

| Implementation | REG_36 | Notes | Conf. | Sources |
|---|---|---|---|---|
| Init (K5) | 0x0022 | bias 0, PA CTL disabled, Gain1 = 4, Gain2 = 2 | MULTI | [S0001 driver/bk4819.c#L42], [S0003 driver/bk4819.c#L61] |
| RX idle (K5) | `SetupPowerAmplifier(0,0)` = 0x0088 (K5) or 0x0080 (1o11, frequency 0 -> gain 0) | bias 0, enable 1 | SINGLE | [S0001 radio.c#L497-L498], [S0132 crates/radio-bk4819/src/transmit.rs#L347] |
| hawk5 RX turn-on | 0x0000 first | | SINGLE | [S0075 src/driver/bk4819.c#L834-L836] |
| RT-890 OEFW | `(Bias << 10) | 0x7F | (Bias ? 0x80 : 0)` | 6-bit bias scaled into bits 15:10 | SINGLE | [S0225 driver/bk4819.c#L559-L569] |
| nicFW | `(bias << 8) | 0x86` | bias = power level - 1; a bias LDO GPIO is raised first and dropped after | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L352-L358], [S0235 nicfw/bk4819/bk4819.c#L360-L400] |
| OpenRTX C62 | 0xDFBF | bias 0xDF (2.8 V), enable, Gain1 = Gain2 = 7 (+7.26 dBm) | SINGLE | [S0546 platform/drivers/baseband/BK4819.c#L113-L118] |
| AFIK (Rust) | 0x0088 at TX shutdown | | SINGLE | [S0132 crates/radio-bk4819/src/transmit.rs#L347] |

## Procedure: enter and leave TX (K5 order)

1. Select TX bandwidth and frequency, `PrepareTransmit` (REG_47 route 0, `REG_7E = 0x302E`, `REG_50 = 0x3B20`,
   `REG_37 = 0x1D0F`, `REG_52 = 0x028F`, `REG_30 = 0`, `REG_30 = 0xC1FE`).
2. Wait 10 ms.
3. Select the TX RF filter path (GPIO3/GPIO4) and raise the board PA-enable line (BK4819 GPIO1).
4. Wait 5 ms.
5. Write `REG_36` with the calibrated bias and gain.
6. Wait 10 ms, then enable sub-tones / deviation.
7. Leave TX: stop tones, `TurnsOffTones_TurnsOnRX`, `REG_36` with bias 0, drop the PA-enable GPIO, raise the RX-enable GPIO.

MULTI (K5 lineage and hawk5 identical) [S0001 radio.c#L658-L693], [S0075 src/radio.c#L1322-L1368].
nicFW: frequency, then TX sequence, bias LDO + `REG_36 = bias<<8 | 0x86`, 10 ms, `REG_30 = 0xC1FE`, `REG_50 = 0x3B20`
[S0235 nicfw/bk4819/bk4819.c#L360-L400]. SINGLE; note the order differs (PA bias before TX word).

Ferrite (K1, BK4829) stock order: drive PA to 0, wait 100 ms, chip out of transmit (PA control off, `REG_30 = 0`)
[S0083 manual/15-transmitting.md#L148]. SINGLE.

## Timing

10 ms after the TX word, 5 ms after PA enable, 10 ms after setting the PA bias [S0001 radio.c#L673-L681]. MULTI
with hawk5 [S0075 src/radio.c#L1333-L1337]. K1 stock waits 100 ms at unkey. No ramp is implemented: the bias is
written in one step in every reviewed driver (no stepped ramp or slew limiting found).

## Variants between implementations

See tables: gain split frequency (280 vs 265 MHz), bias width (8 bit vs 6 bit RT-890), PA bias before/after TX
word. Output power vs `REG_36` is board dependent (external PA); only the table above is vendor data.

## Open questions

- Meaning of REG_36<6>.
- Does PA gain stage affect the external PA drive or only the chip output stage?
- Verify the corrected table cell (row 110, column 100).

See also (source conflicts): [C007](../../conflicts.md#c007) TX output power range; [C060](../../conflicts.md#c060) Other incorrect source comments and code behaviour.
