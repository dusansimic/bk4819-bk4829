---
reg: 0x73
chip: bk4819
name: AFC range and disable
access: RW
reset: 0x4682
documented_by_vendor: true
---

# REG_73: Automatic frequency correction (AFC) range and disable

Controls the FM AFC: range selection (bits 13:11) and disable (bit 4). Reset 0x4682, i.e. AFC enabled at maximum range [S0466 p.23][S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 13:11 | AFC_RANGE | RW | 0b000 | AFC range selection: 000 = maximum, 111 = minimum | DS | [S0466 p.23], [S0463 p.27] |
| 4 | AFC_DISABLE | RW | 0 | 1 = disable AFC, 0 = enable | DS | [S0466 p.23], [S0463 p.27] |
| 10:5 | AFC_SPEED | RW | 0x34 | Not in the vendor table. fagci code writes a 6-bit speed here (written as 63 - speed; "9..63" in one helper's comment); reset value of this 6-bit group is 0x34 | SINGLE | [S0075 src/driver/bk4819.c#L988-L992], [S0075 src/driver/bk4819.c#L1040-L1052] |
| 15:14, 3:0 | (undocumented) | RW | 0b01, 0x2 | Rest of reset 0x4682; one helper composes the register as 0x4005 \| range<<11 \| speed<<5 \| disable<<4 | SINGLE | [S0466 p.25], [S0075 src/driver/bk4819.c#L991-L992] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4691 | BK4829 K1 / K5-V3 init: sets bit 4 (AFC off at init); other bits differ from reset (0x4682) | SINGLE | [S0005 App/driver/bk4829.c#L184] |
| reg \| 0x0010 | Disable AFC for raw/AM/SSB/digital modes (read-modify-write) | MULTI | [S0052 functions.c#L208-L209], [S0005 App/apps/scan406/scan406_app.c#L640] |
| level 0 = off; 1..8 = range | fagci helper: range code = 8 - level in bits 14:11 (4-bit mask in the helper, vendor field is 13:11), level 0 sets bit 4 with default code 7 | SINGLE | [S0075 src/driver/bk4819.c#L1000-L1026] |

## Notes

- AFC read-back: [REG_6D](REG_6D.md) (undocumented). Without AFC, FM receive tolerance falls to the crystal accuracy.
- Both TRM chapter "AFC, ALC, MIC AGC" and V3 lists agree on this register [S0463 p.27][S0454 p.11].

See also (source conflicts): [C035](../../conflicts.md#c035) REG_73 range width.
