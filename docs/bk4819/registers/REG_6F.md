---
reg: 0x6F
chip: bk4819
name: AF TX/RX input amplitude
access: R
reset: unknown
documented_by_vendor: true
---

# REG_6F: AF TX/RX input amplitude (dB)

Read-only AF input amplitude in dB, in TX (microphone side) and RX (demodulated audio) [S0466 p.22][S0027 p.5] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 6:0 | AF_AMP_DB | R | - | AF Tx/Rx input amplitude (dB). BK4829 table widens it to <7:0> | CONFLICT ([C034](../../conflicts.md#c034)) | [S0466 p.22], [S0486 p.35] |

## Values used in practice

| Context | Description | Conf. | Sources |
|---|---|---|---|
| Read mask | `REG_6F & 0x3F` (6 bits) in K5 family; `& 0x3F` in fagci | MULTI | [S0003 driver/bk4819.c#L1474], [S0075 src/driver/bk4819.c#L1082] |

## Notes

- Vendor field is 7 bits; both firmware families mask 6 bits. Unresolved whether bit 6 is used. See conflicts.
- Used in compander/AF-level tuning discussions (application note chapter "TX/RX Audio") [S0027 p.5].
