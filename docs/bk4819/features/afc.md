# Automatic frequency correction (AFC) (BK4819)

## Summary

The BK4819 has a hardware AFC for FM reception. The vendor documents two fields in
[REG_73](../registers/REG_73.md): an enable/disable bit (`<4>`) and a 3-bit range (`<13:11>`).
The signed correction the loop currently applies can be read back from [REG_6D](../registers/REG_6D.md)
(undocumented by the vendor, found in K5 forks). Firmware turns AFC off for AM/SSB/RAW modes and for spectrum
sweeps, and offers a coarse range choice for FM. BK4829 note: bit 4 is the same; K1 firmware writes
REG_73 = 0x4691 at init (bit 4 set, AFC disabled) [S0005 App/driver/bk4829.c#L184]; see BK4829 pages. SINGLE

## Registers involved

[REG_73](../registers/REG_73.md), [REG_6D](../registers/REG_6D.md), [REG_47](../registers/REG_47.md)
(modulation), [REG_43](../registers/REG_43.md) (bandwidth affects REG_6D scale in one fork).

## Fields

### REG_73

| Bits | Name | Values | Conf. | Sources |
|---|---|---|---|---|
| 15:14 | undocumented; reset 01 | Robzyl writes 10 | SINGLE | [S0466 p.25], [S0042 driver/bk4819.c#L378] |
| 13:11 | AFC range | 000 = max range ... 111 = min range | DS | [S0463 p.27], [S0466 p.23] |
| 10:5 | undocumented; 6-bit "speed" per hawk5, stored inverted: field = 63 - speed (63 = fastest = field 0); reset field 52 | hawk5 range 9..63 | SINGLE, INFER | [S0075 src/driver/bk4819.c#L990-L1060] |
| 4 | AFC disable | 1 = disabled, 0 = enabled | DS | [S0463 p.27], [S0466 p.23] |
| 3:0 | undocumented; reset 0010 | hawk5 writes 0101 | SINGLE | [S0466 p.25], [S0075 src/driver/bk4819.c#L990-L995] |

Reset value 0x4682 [S0466 p.25]. DS.

### REG_6D (read-back)

Signed 16-bit value; "contains the signed current correction; it must never be accumulated, the register
already represents the complete offset from the RX reference" (PUNKTRACKER). Scale differs:

| Source | Hz per LSB | Conf. | Sources |
|---|---|---|---|
| hawk5 / Robzyl V1.4: `raw * 10 / 3` | 3.33 | SINGLE lineage | [S0075 src/driver/bk4819.c#L1089-L1093], [S0100 driver/bk4819.c#L208-L212] |
| Robzyl V1.5.4 (PUNKTRACKER): `raw * 50 / 11` for the wide filter, `raw * 25 / 11` otherwise | 4.55 / 2.27 | SINGLE | [S0042 driver/bk4819.c#L794-L800] |

CONFLICT ([C033](../../conflicts.md#c033)) (bandwidth dependence vs fixed scale); see conflicts. The hardware range of the loop is not
documented; PUNKTRACKER clamps the displayed offset to +/-10 kHz (max range) or +/-7 kHz (standard)
[S0042 afc.c#L28-L31]. SINGLE.

## Procedure

### Enable/disable by modulation

Disable AFC for every mode except FM (K5 lineage, nicFW and RT-890 OEFW agree) by a read-modify-write of
`REG_73<4>`: FM clears it, AM/SSB/RAW set it.

| Implementation | FM | Other | Conf. | Sources |
|---|---|---|---|---|
| fagci / egzumer / F4HWN | `<4> = 0` | `<4> = 1` | MULTI | [S0003 radio.c#L848], [S0081 driver/bk4819.c#L349-L355] |
| nicFW | `REG_73 &= 0xC7EF` then `|= 0x3800` (clear bit 4 and range, set range 111 = minimum) | `|= 0x0010` | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L339-L343] |
| RT-890 OEFW omegatee | clear bit 4 | set bit 4 | SINGLE | [S0268 driver/bk4819.c#L718-L739] |
| hawk5 | AFC only disabled for SSB, `_BK4819_SetAFC` composes the whole word | | SINGLE | [S0075 src/driver/bk4819.c#L485], [S0075 src/driver/bk4819.c#L990-L1000] |

D10S (UV-K1) disables AFC with a read-modify-write of REG_73<4> during spectrum sweeps so the loop does not pull
the tuned frequency while bins are measured [S0237 docs/bk4829-afc-status.md#L12], [S0237 docs/bk4829-upstream-evidence.md#L36].
SINGLE.

### Choose a range

- OneOfEleven `set_AFC(level)`: level 0 sets bit 4 (read-modify-write); level 1..8 writes
  `REG_73 = ((8 - level) << 11)` (whole register, bits 10:0 cleared) [S0002 driver/bk4819.c#L268-L277]. SINGLE.
- hawk5 `SetAFC(level)`: level 0 = off (bit 4 = 1, range field 7); level 1..8 writes
  `(8 - level)` into bits 14:11 (4-bit mask) with bit 4 cleared; `GetAFC` returns `8 - range` or 0 when
  bit 4 is set [S0075 src/driver/bk4819.c#L1004-L1040]. SINGLE.
- hawk5 `_SetAFC(disable, range, speed)` writes the whole word `0x4005 | (range << 11) | (speed << 5) | (disable << 4)`
  and `SetAFCSpeed` writes `63 - speed` into bits 10:5 [S0075 src/driver/bk4819.c#L990-L1060]. SINGLE.
- Robzyl FM: `REG_73 = 0x8BC1` (range code 001, called MAX in its menu) or `0x93C1` (range 010, STD), speed
  field 30, enabled [S0042 driver/bk4819.c#L378-L383]. SINGLE.

### Read the correction

1. Read `REG_6D`, treat as `int16`.
2. Convert with the scale in the table above. Robzyl samples every 100 ms in FM receive only (not during scans,
   CSS scan or idle) [S0042 afc.c#L21], [S0042 afc.c#L61-L78]. SINGLE.

## Formulas

`offset_Hz = raw * 10 / 3` (hawk5) or `raw * 50 / 11` (wide) / `raw * 25 / 11` (narrow) (Robzyl V1.5.4).

## Timing

No documented lock time. PUNKTRACKER polls every 100 ms [S0042 afc.c#L21]. SINGLE.

## Variants between implementations

As above. The BK4829 K1 driver also writes REG_73 = 0x4691 during init and keeps RAW receive with AFC disabled
[S0005 App/driver/bk4829.c#L184], [S0237 docs/bk4829-afc-status.md#L5-L12].

## Open questions

- Hardware meaning of REG_73<10:5> and <3:0>; real range in Hz for codes 000..111 (a 4PDA "AFCR 0..7" setting
  is a lead only) [S0237 docs/bk4829-afc-status.md#L29-L33].
- True Hz-per-LSB of REG_6D, and whether it depends on REG_43 bandwidth.
