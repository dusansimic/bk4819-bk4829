# DTMF: TX tone pairs, RX decoder

## Summary

DTMF transmit uses the chip's two tone generators: Tone1 (REG_71 frequency, REG_70[15:8] enable+gain) carries the
low (row) frequency and Tone2 (REG_72, REG_70[7:0]) the high (column) frequency. The MCU times the digits; the chip only
produces the tones. Reception uses a hardware decoder: the MCU loads sixteen detection coefficients through REG_09, enables the
decoder in REG_24, enables the DTMF interrupt in REG_3F and reads the decoded symbol from REG_0B[11:8] when REG_02[11] is
raised. The decoder does not disturb normal audio and can run together with the FSK receiver. [S0463 p.16-17] DS

Related pages: [tones-selcall.md](tones-selcall.md) (single tones, 5-tone, tone generator formula), [interrupts-and-gpio.md](interrupts-and-gpio.md),
sequences: [../sequences/dtmf.md](../sequences/dtmf.md).

## Registers involved

| Register | Role here |
|---|---|
| [REG_70](../registers/REG_70.md) | Bit 15 enable Tone1, 14:8 Tone1 gain, bit 7 enable Tone2, 6:0 Tone2 gain |
| [REG_71](../registers/REG_71.md) | Tone1 frequency word (also the scrambler frequency) |
| [REG_72](../registers/REG_72.md) | Tone2 frequency word (also the FSK baud word) |
| [REG_50](../registers/REG_50.md) | Bit 15 = AF TX mute ("for DTMF TX or other applications") |
| [REG_47](../registers/REG_47.md) | AF output route (sidetone); route 3 = beep/tone out |
| [REG_30](../registers/REG_30.md) | TX path enable: tone TX uses AF DAC on, mic ADC off |
| [REG_09](../registers/REG_09.md) | Detection coefficient table (bits 15:12 symbol number, 7:0 coefficient) |
| [REG_21](../registers/REG_21.md), [REG_24](../registers/REG_24.md) | Decoder configuration, enable |
| [REG_0B](../registers/REG_0B.md) | Bits 11:8 = received DTMF / 5-tone code |
| [REG_02](../registers/REG_02.md) / [REG_3F](../registers/REG_3F.md) | Bit 11 DTMF/5-tone found: flag / enable |

## TX tone pairs

Word = `round(f_Hz * 10.32444)` (13/26 MHz crystal; * 10.48576 for 12.8/19.2/25.6/38.4 MHz). [S0463 p.16] DS

| Group | Hz | Word |
|---|---|---|
| Row (Tone1, REG_71) | 697 | 0x1C1C |
| | 770 | 0x1F0E |
| | 852 | 0x225C |
| | 941 | 0x25F3 |
| Column (Tone2, REG_72) | 1209 | 0x30C2 |
| | 1336 | 0x35E1 |
| | 1477 | 0x3B91 |
| | 1633 | 0x41DC |

Source of the words: vendor header constants and the K5 stock-derived driver (both agree). [S0086 inc/bk_include.h#L115-L122], [S0001 driver/bk4819.c#L600-L668] MULTI

Symbol to (REG_71, REG_72):

| Symbol | Row / column Hz | REG_71 | REG_72 |
|---|---|---|---|
| 1 | 697 / 1209 | 0x1C1C | 0x30C2 |
| 2 | 697 / 1336 | 0x1C1C | 0x35E1 |
| 3 | 697 / 1477 | 0x1C1C | 0x3B91 |
| A | 697 / 1633 | 0x1C1C | 0x41DC |
| 4 | 770 / 1209 | 0x1F0E | 0x30C2 |
| 5 | 770 / 1336 | 0x1F0E | 0x35E1 |
| 6 | 770 / 1477 | 0x1F0E | 0x3B91 |
| B | 770 / 1633 | 0x1F0E | 0x41DC |
| 7 | 852 / 1209 | 0x225C | 0x30C2 |
| 8 | 852 / 1336 | 0x225C | 0x35E1 |
| 9 | 852 / 1477 | 0x225C | 0x3B91 |
| C | 852 / 1633 | 0x225C | 0x41DC |
| * | 941 / 1209 | 0x25F3 | 0x30C2 |
| 0 | 941 / 1336 | 0x25F3 | 0x35E1 |
| # | 941 / 1477 | 0x25F3 | 0x3B91 |
| D | 941 / 1633 | 0x25F3 | 0x41DC |

[S0001 driver/bk4819.c#L600-L668], [S0086 src/bk_dtmf.c#L44-L128], [S0084 drivers/bk4829/src/tx.rs#L215-L220] MULTI

Symbol code numbers used by the decoder and the vendor demos: 0-9 = digits, 10-13 = A-D, 14 = `*`, 15 = `#`.
[S0086 inc/bk_include.h#L124], [S0001 app/dtmf.c#L112-L134] MULTI

## TX procedure

1. Choose the AF route for the local sidetone: `REG_47 = 0x6040 | (route << 8)`; route 0 mutes, route 3 plays the tone
   locally. The low byte `0x40` and the `0x60xx` pattern are stock values (undocumented bits); the DS defines only bit 0 of REG_47.
   [S0001 driver/bk4819.c#L339-L344], [S0086 src/bk_driver.c#L164-L175] MULTI
2. Set `REG_70` with both tones enabled and the gains: K5 stock `0xD3D3` (gain 83 each); vendor and RT-470X stock `0xE0E0`
   (gain 96 each); K1 custom/Ferrite BK4829 `0xC5C5` (gain 0x45 each). nicFW composes the gain from a setting. The deviation of the tone
   comes from REG_40, not from the REG_70 gain, on BK4829. [S0001 driver/bk4819.c#L952-L964], [S0086 src/bk_dtmf.c#L40], [S0070 docs/bk4819-regwrites.md#L257], [S0084 drivers/bk4829/src/tx.rs#L39], [S0083 manual/16-tones.md#L62] MULTI
3. Mute the TX audio: `REG_50 = 0xBB20` (bit 15 set); unmute with `REG_50 = 0x3B20`. [S0001 driver/bk4819.c#L462-L470], [S0086 inc/bk_include.h#L89] MULTI
4. Enable the TX path with tone source: `REG_30 = 0xC3FA` (VCO calibration, bit 14, AF DAC, discriminator bit, PLL/VCO 0xF,
   PA gain, TX DSP; mic ADC off). The voice TX value is `0xC1FE`. [S0001 driver/bk4819.c#L584-L598], [S0086 src/bk_driver.c#L375-L382], [S0225 driver/bk4819.c#L520-L522] MULTI
5. Wait 50 ms (stock) before the first digit. [S0001 driver/bk4819.c#L952-L964], [S0086 src/bk_dtmf.c#L44-L48] MULTI
6. For each digit: write REG_71 and REG_72 for the symbol while muted, unmute (`REG_50 = 0x3B20`), hold for the digit time, mute again, wait the
   gap time. The vendor demo uses 50 ms tone + 50 ms gap; K5 stock uses user-configurable persist/interval times (first
   digit, `*`/`#` and normal digits have separate persist times). [S0086 src/bk_dtmf.c#L44-L134], [S0001 driver/bk4819.c#L670-L689] MULTI
7. After the last digit: `REG_70 = 0x0000`, REG_47 route to mute, restore voice TX (`REG_30 = 0xC1FE`) and unmute.
   [S0001 driver/bk4819.c#L572-L582], [S0086 src/bk_dtmf.c#L134-L138] MULTI

The decoder-side setup (REG_21/REG_24) is also written at the start of the K5 transmit path, so a radio decodes its own tones while
sending ("local loopback"). [S0001 driver/bk4819.c#L421-L432], [S0001 driver/bk4819.c#L952-L964] SINGLE

## RX procedure

1. Load the coefficient table once at init: sixteen writes `REG_09 = (n << 12) | coeff[n]` for n = 0..15.
   The values below are written by the vendor demo, K5 stock-derived code, RT-470X stock and the BK4829 K1/Ferrite drivers.
   [S0086 src/bk_dtmf.c#L11-L26], [S0001 driver/bk4819.c#L47-L62], [S0070 docs/bk4819-regwrites.md#L32-L49], [S0084 drivers/bk4829/src/lib.rs#L138-L141], [S0005 App/driver/bk4829.c#L154-L174] MULTI

   | n | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
   |---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
   | coeff | 0x6F | 0x6B | 0x67 | 0x62 | 0x50 | 0x47 | 0x3A | 0x2C | 0x41 | 0x37 | 0x25 | 0x17 | 0xE4 | 0xCB | 0xB5 | 0x9F |

   Meaning: the vendor comment gives `coeff = cos(3*pi*f*K/1024/128) * 64 * 2` with K = 10.32444 (K = 10.48576 for the other
   crystals), 8-bit two's complement. Evaluating it at 697, 770, 852, 941, 1209, 1336, 1477, 1633 Hz gives 0x6F, 0x6C, 0x67, 0x62,
   0x50, 0x46, 0x3A, 0x2D, i.e. entries 0-7 within one LSB; entries 8-15 are close to the same formula at about 2x those frequencies
   (second-harmonic rejection; computed here, not stated by a source). [S0086 src/bk_dtmf.c#L9-L10] DS / INFER
2. Write `REG_21 = 0x06D8`. Its function is unknown ("no idea what this does" in S0002); the 5-tone mode uses `0x06FD`. [S0086 src/bk_dtmf.c#L28], [S0002 driver/bk4819.c#L845-L846] MULTI
3. Enable the decoder: `REG_24 = 0x8C7E` = bit 15, threshold 24 in bits 14:7, bit 6, enable (bit 5), DTMF mode (bit 4 = 1), 14 in bits 3:0.
   The reset value is `0x8C5E` (decoder disabled). [S0086 src/bk_dtmf.c#L29], [S0001 driver/bk4819.c#L421-L432], [S0466 p.8], [S0466 p.25] MULTI
4. `REG_3F |= 0x0800` (DTMF/5-tone found interrupt). [S0086 src/bk_dtmf.c#L144], [S0001 radio.c#L606-L612] MULTI
5. On interrupt (REG_0C[0] = 1): write `REG_02 = 0` to clear, read `REG_02`; if bit 11 is set read `REG_0B` and take bits 11:8 as the symbol code.
   [S0001 app/app.c#L503-L525], [S0086 src/bk_dtmf.c#L141-L178], [S0463 p.30] MULTI
6. Disable: `REG_24 = 0x0000` (vendor, K5) or clear bit 5 only (RT-470X teardown, Ferrite). [S0086 src/bk_dtmf.c#L32-L35], [S0070 docs/bk4819-regwrites.md#L84-L88], [S0084 drivers/bk4829/src/lib.rs#L562-L574] MULTI

REG_24 field summary (documented fields only; others are implementation facts):

| Bits | Meaning | Conf. | Sources |
|---|---|---|---|
| 5 | DTMF/SelCall enable | DS | [S0466 p.8] |
| 4 | Detection mode: 1 = DTMF, 0 = SelCall | DS | [S0466 p.8] |
| 3:0 | Max symbol number for SelCall detection (reset 0xE) | DS | [S0466 p.8] |
| 14:7 | Detection threshold, 8-bit field (stock 24; S0002 found 128..247 needed to decode non-Quansheng DTMF; the Beken reference code comment says 0..63, which is the stock range, not the field width; Ferrite/K1 BK4829 `0x87FF` = threshold 15). Not defined in any Beken register table; width per [C067](../../conflicts.md#c067) | CONFLICT | [S0001 driver/bk4819.c#L421-L432], [S0002 driver/bk4819.c#L866-L876], [S0086 inc/bk_include.h#L112], [S0084 drivers/bk4829/src/lib.rs#L567] |
| 15, 6 | Undocumented, always 1 in written values | SINGLE | [S0001 driver/bk4819.c#L421-L432] |

## Variants between implementations

| Topic | Variant | Sources |
|---|---|---|
| Max symbols | 14 (stock, vendor), 15 (S0002, RT-470X `0x8C7F`) | [S0001 driver/bk4819.c#L421-L432], [S0002 driver/bk4819.c#L866-L876], [S0070 docs/bk4819-regwrites.md#L85] |
| Threshold | 24 (stock) vs 130 (S0002) | [S0002 driver/bk4819.c#L866-L876] SINGLE |
| Tone gain | 83 / 96 / 0x45 | see TX procedure |
| Decoder disable | REG_24 = 0 vs clearing bit 5 | see RX procedure |
| BK4829 | Same registers and coefficient table; K1 stock init writes the table, Ferrite's `dtmf_rx` writes `REG_24 = 0x87FF` and `REG_70 = 0xC5C5` and the DTMF decoder cannot be used while tones/FSK are being transmitted because REG_70 is shared | [S0084 drivers/bk4829/src/lib.rs#L562-L574], [S0005 App/driver/bk4829.c#L154-L174] |

## Open questions

- Function of REG_21 (0x06D8 DTMF, 0x06FD 5-tone) and of REG_24 bits 15 and 6.
- Permitted threshold range and its effect on twist/level tolerance (0..63 comment in the Beken reference code vs 8-bit field in implementations, [C067](../../conflicts.md#c067)).
- REG_0B[12] is described as the "DTMF/5-tone received" level in the vendor GPIO comment (output type 8) but not in the register tables. [S0086 src/bk_driver.c#L706]

See also (source conflicts): [C067](../../conflicts.md#c067) threshold field width (bits 14:7); [C041](../../conflicts.md#c041) DTMF decoder threshold and symbol count (REG_24); [C064](../../conflicts.md#c064) DTMF receive code register on RT-950 Pro (S0096).
