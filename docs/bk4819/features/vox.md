# VOX (voice-operated transmit) (BK4819)

## Summary

The chip measures the microphone amplitude and runs a two-threshold detector with a hold time. The MCU can either
use the chip's VOX flag/interrupt or read the raw amplitude and decide itself. VOX is enabled with
[REG_31](../registers/REG_31.md)`<2>`. The reported amplitude is [REG_64](../registers/REG_64.md); the detector
state is [REG_0C](../registers/REG_0C.md)`<2>` (1 = voice present). Thresholds are 11-bit values programmed into
[REG_46](../registers/REG_46.md) (on) and [REG_79](../registers/REG_79.md) (off); the off hold delay is in
[REG_7A](../registers/REG_7A.md)`<15:12>` [S0463 p.22], [S0466 p.17], [S0466 p.23]. DS. BK4829 has the same VOX
registers [S0486 p.7-8, p.26, p.36]. DS.

## Registers involved

| Register | Role |
|---|---|
| [REG_31](../registers/REG_31.md) | `<2>` VOX detection enable |
| [REG_46](../registers/REG_46.md) | `<10:0>` voice amplitude threshold for VOX on (reset 0x50) |
| [REG_79](../registers/REG_79.md) | `<15:11>` VOX detection interval time (reset 8); `<10:0>` threshold for VOX off (reset 0x40) |
| [REG_7A](../registers/REG_7A.md) | `<15:12>` VOX = 0 detection delay (reset 8, "about 128 ms" per count); reset word 0x889A |
| [REG_64](../registers/REG_64.md) | read-only voice amplitude out (16 bit; K5 masks 0x7FFF) |
| [REG_0C](../registers/REG_0C.md) | `<2>` VOX indicator |
| [REG_3F](../registers/REG_3F.md) / [REG_02](../registers/REG_02.md) | `<5>` VOX found, `<4>` VOX lost: enable / flag |

## Fields

| Field | Description | Conf. | Sources |
|---|---|---|---|
| REG_31<2> | 1 = enable VOX detection | DS | [S0463 p.22] |
| REG_46<10:0> | amplitude above which voice is "on"; reset 0x50; reset word 0xA050 | DS | [S0463 p.22], [S0466 p.25] |
| REG_79<10:0> | amplitude below which voice is "off" (after the delay); reset 0x40; reset word 0x4040 | DS | [S0463 p.22], [S0466 p.26] |
| REG_79<15:11> | VOX detection interval time, reset 8 | DS | [S0463 p.22] |
| REG_7A<15:12> | VOX = 0 detection delay; "about 128 ms", "x 128 ms" (so 8 = about 1 s if linear); reset 8 | DS | [S0463 p.22], [S0027 p.18] |
| REG_64 | voice amplitude out | DS | [S0463 p.22] |
| REG_0C<2> | 0 = no voice, 1 = voice | DS | [S0463 p.22] |

Detector (K5 comment): `if amplitude > enable_threshold: VOX = 1; else if amplitude < disable_threshold (after
the delay): VOX = 0` [S0001 driver/bk4819.c#L276-L279]. SINGLE.

## Procedure: enable VOX

K5 firmware (read `REG_31` first):

1. `REG_46 = 0xA000 | (on_threshold & 0x07FF)`.
2. `REG_79 = 0x1800 | (off_threshold & 0x07FF)` (interval field = 3).
3. `REG_7A = 0x289A` (delay field = 2).
4. `REG_31 = REG_31 | 4`.

MULTI-lineage constants (DualTachyon, OneOfEleven, egzumer, hawk5 all identical; OneOfEleven clamps thresholds to 2047)
[S0001 driver/bk4819.c#L274-L290], [S0002 driver/bk4819.c#L417-L440], [S0003 driver/bk4819.c#L539-L559],
[S0075 src/driver/bk4819.c#L906-L913]. The constant upper bits are undocumented (0xA0 in REG_46 high byte; the
interval field 3 instead of reset 8; delay 2 instead of 8).
Comment in the sources says the REG_7A choice is "vox disable delay = 128*5 = 640 ms" while the written field value is
2, i.e. 256 ms under the vendor linear reading; see conflicts. CONFLICT ([C036](../../conflicts.md#c036)) (unresolved).

Disable: clear `REG_31<2>` with a read-modify-write (`& 0xFFFB`) [S0001 driver/bk4819.c#L408-L414]. SINGLE.

Thresholds: stock K5 reads two 16-bit calibration words per level from EEPROM: `0x1F50 + level*2` (VOX on) and
`0x1F68 + level*2` (VOX off), level 0..9 (default 5) [S0001 board.c#L524], [S0001 board.c#L729-L730]. SINGLE.
Enabled only when VOX is on in settings, not in FM radio, not on NOAA and not in AM [S0001 radio.c#L593-L604].

## Other implementations

| Implementation | Behaviour | Conf. | Sources |
|---|---|---|---|
| nicFW | level `vox` (1..): `v = 16 - vox`; `REG_46 = 0xA000 | (8*v)`, `REG_79 = 0x1800 | (4*v)`, `REG_31 = (vox?4:0) | (exp?8:0)` | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L206-L226] |
| OpenRTX C62 | `REG_31 |= 4`, `REG_79 = (interval << 10) | off`, `REG_46 = on`; the delay argument is unused. (The interval shift of 10 differs from the vendor field `<15:11>`) | SINGLE | [S0546 platform/drivers/baseband/BK4819.c#L252-L262] |
| RT-890 OEFW | only toggles `REG_31<2>`; thresholds not written in the driver | SINGLE | [S0225 driver/bk4819.c#L406-L418] |

## Using the VOX flag

Poll `REG_0C<2>` or take the interrupt. DualTachyon's application treats `REG_02<4>` (named "VOX Lost") as voice
detected (start TX, hold 100 ticks) and `REG_02<5>` ("VOX Found") as voice ended, i.e. the opposite of the literal names
[S0001 app/app.c#L545-L561], [S0001 app/app.c#L629-L635]. SINGLE, see conflicts (same observation as squelch).
Amplitude read: `REG_64 & 0x7FFF` [S0001 driver/bk4819.c#L942-L944]. SINGLE. The MCU may run VOX itself on this amplitude
("the return value ... is used by the MCU to determine whether to activate the VOX") [S0463 p.22]. DS.

Observed amplitude on a BK4829 (K1, via REG_64): quiet floor about 110-114, normal speech median 263 with peaks 700-1050,
the value is before the mic gain stages [S0083 manual/15-transmitting.md#L85-L87]. SINGLE (BK4829).

## Formulas

None beyond field packing.

## Timing

Off delay = `REG_7A<15:12>` x about 128 ms; interval time `REG_79<15:11>` undefined unit. K5 app adds its own
holdoffs (pause 10 ticks after VOX lost, stop countdown 100 ticks) [S0001 app/app.c#L547], [S0001 app/app.c#L609].
SINGLE.

## Variants between implementations

See table; the K5 constants write undocumented upper bits as above.

## Open questions

- Unit of `REG_79<15:11>`; how `REG_7A` low 12 bits (0x89A) matter.
- Whether "VOX Found/Lost" interrupt names are inverted in the vendor document.
