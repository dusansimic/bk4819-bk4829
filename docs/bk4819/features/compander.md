# Compander (BK4819)

## Summary

The BK4819 has a speech compander: a TX compressor and an RX expander with selectable ratios and level points.
[REG_31](../registers/REG_31.md)`<3>` enables both; [REG_29](../registers/REG_29.md) (TX compress) and
[REG_28](../registers/REG_28.md) (RX expander) hold ratio, 0 dB point and noise point. The vendor TRM mentions
only the enable bit [S0463 p.8]; the full field layout is in the register list [S0466 p.8] and the V1.0
application note [S0027 p.5]. DS.

IMPORTANT BK4829 difference: on the BK4829 `REG_28`/`REG_29` are **not** compander registers (they hold an RX/TX AF
noise gate and the HPF1 DC filter); only `REG_31<3>` exists [S0486 p.10-11, p.15]. DS. See leads and
[diff-vs-bk4819](../../bk4829/diff-vs-bk4819.md). Do not write BK4819 ratio tables into BK4829 registers.

## Registers involved

| Register | Role |
|---|---|
| [REG_31](../registers/REG_31.md) | `<3>` compander enable; `<2>` VOX enable; `<1>` scramble enable |
| [REG_28](../registers/REG_28.md) | RX expander ratio / 0 dB point / noise point (BK4819) |
| [REG_29](../registers/REG_29.md) | TX compressor ratio / 0 dB point / noise point (BK4819) |
| [REG_6F](../registers/REG_6F.md) | read-only AF TX/RX input amplitude in dB (useful to pick the points) |

## Fields

| Reg bits | Name | Values | Reset | Conf. | Sources |
|---|---|---|---|---|---|
| REG_28<15:14> | Expander (AF RX) ratio | 00 off, 01 1:2, 10 1:3, 11 1:4 | 01 | DS | [S0466 p.8] |
| REG_28<13:7> | Expander 0 dB point (dB) | | 0x56 (86) | DS | [S0466 p.8] |
| REG_28<6:0> | Expander noise point (dB) | | 0x38 (56) | DS | [S0466 p.8] |
| REG_29<15:14> | Compress (AF TX) ratio | 00 off, 01 1.333:1, 10 2:1, 11 4:1 | 10 | DS | [S0466 p.8] |
| REG_29<13:7> | Compress 0 dB point (dB) | | 0x56 (86) | DS | [S0466 p.8] |
| REG_29<6:0> | Compress noise point (dB) | | 0x40 (64) | DS | [S0466 p.8] |
| REG_31<3> | Compander enable | 1 = enable | 0 | DS | [S0463 p.8], [S0466 p.10] |

Reset values: REG_28 = 0x6B38, REG_29 = 0xAB40 [S0466 p.25]. DS. They equal the values firmware writes.

## Procedure: set compander mode (OneOfEleven / egzumer)

Mode 0 off, 1 TX only, 2 RX only, 3 TX+RX.

1. Read `REG_31`.
2. Mode 0: `REG_31 &= ~(1<<3)`; OneOfEleven additionally writes `REG_29 = 0` and `REG_28 = 0`
   (egzumer leaves them) [S0002 driver/bk4819.c#L775-L810], [S0003 driver/bk4819.c#L866-L925]. SINGLE
3. Otherwise write `REG_29 = (ratio_tx << 14) | (86 << 7) | 64` with ratio 2 (2:1) when TX is included else 0.
4. Write `REG_28 = (ratio_rx << 14) | (86 << 7) | 56` with ratio 1 (1:2) when RX is included else 0.
5. Write `REG_31 = r31 | (1<<3)`.

Resulting words: TX+RX: `REG_29 = 0xAB40`, `REG_28 = 0x6B38`; TX only: `REG_29 = 0xAB40`, `REG_28 = 0x2B38`; RX only:
`REG_29 = 0x2B40`, `REG_28 = 0x6B38` (computed from the formula). MULTI in values with the vendor defaults; the
call sequence is SINGLE lineage (K5 forks) [S0002 driver/bk4819.c#L775-L810], [S0003 driver/bk4819.c#L866-L925].

## Other implementations

| Implementation | Behaviour | Conf. | Sources |
|---|---|---|---|
| nicFW (RT-890) | `bkSetRxExpanderAndVox(exp, vox)`: `REG_31 = (vox?4:0) | (exp?8:0)`; `REG_28 = ((0x2B | (exp<<6)) << 8) | 0x38` (ratio 1:2 when exp, else 0, 0 dB point 86, noise 56); TX start sequence writes `REG_28 = 0x6B00`, `REG_29 = 0xAB24` and clears REG_31 | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L206-L226], [S0235 nicfw/bk4819/bk4819.h#L77-L90] |
| RT-890 OEFW | `EnableCompander(bool)`: clears `REG_31<3>`, then writes `REG_28`/`REG_29` from calibration data when enabling, zero when disabling. The code **never sets REG_31<3>** | SINGLE | [S0225 driver/bk4819.c#L394-L404] |
| OpenRTX C62 | init writes `REG_28 = 0x6B00`, later `0x6B38`, `REG_29 = 0xB4CB`, clears `REG_31<3>` | SINGLE | [S0546 platform/drivers/baseband/BK4819.c#L74-L115] |
| M17 / digital modes | compander and VOX forced off (`REG_31 &= ~0x000C`) as part of the "flat audio" profile | SINGLE | [S0546 platform/drivers/baseband/BK4819.c#L334-L342] |

Scrambling uses the neighbouring bit (`REG_31<1>`) and `REG_71`; not covered here.

## Formulas

`REG_28 = (rx_ratio << 14) | (rx_0dB << 7) | rx_noise`, `REG_29 = (tx_ratio << 14) | (tx_0dB << 7) | tx_noise`.

## Timing

None documented.

## Variants between implementations

- nicFW uses noise point 36 for TX (REG_29 = 0xAB24) versus 64 in the vendor default and OneOfEleven.
- On the stock RT-890 the enable bit is not set by the reviewed driver: either the compander is effectively
  always driven by REG_28/REG_29 or the stock never enables it (open).
- OpenRTX C62 REG_29 = 0xB4CB has ratio 10 (2:1), 0 dB point 105, noise point 75, unlike the vendor default.

## Open questions

- Units and meaning of "0 dB point" and "noise point" relative to the AF amplitude (REG_6F, dB).
- Whether the ratio fields have any effect while `REG_31<3>` = 0.

See also (source conflicts): [C038](../../conflicts.md#c038) Compander enable on RT-890.
