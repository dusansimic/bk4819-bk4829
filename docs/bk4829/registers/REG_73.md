---
reg: 0x73
chip: bk4829
name: AFC control
access: RW
reset: 0x4682
documented_by_vendor: true
---

# REG_73: AFC control

Automatic frequency correction: bits 13:11 range (000 = maximum ... 111 = minimum), bit 4 AFC disable (1 = disabled) [S0486 p.36]. Reset 0x4682 [S0486 p.39]. K1 writes 0x4691 at start-up (bit 4 set, AFC off) and enables AFC only for FM [S0005 App/driver/bk4829.c#L184], [S0046 openocd/fw_annotated.c#L19424], [S0129 src/drivers/bk48x9/bk4829.c#L168], [S0005 App/radio.c#L1208].

BK4819 equivalent: same ([REG_73](../../bk4819/registers/REG_73.md)). Identical definition and reset value [S0466 p.23].

Reset value (whole word): 0x4682 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 13:11 | AFC_RANGE | RW | 0b000 | Automatic Frequency Correction(AFC) Range Selection. 000=max; 111=min | DS | [S0486 p.36] |
| 4 | AFC_DISABLE | RW | 0 | Automatic Frequency Correction(AFC) Disable. 1=Disable; 0=Enable. | DS | [S0486 p.36] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4691 | `BK4819_Init`, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L184], [S0046 openocd/fw_annotated.c#L19424], [S0095 v7/board/bk4829.c#L202] |

## Notes

- A scanner sets bit 4 during sweeps so the AFC does not pull the tuned frequency [S0237 docs/bk4829-afc-status.md#L25]. SINGLE
- Only bit 4 is source-confirmed; a user-facing AFCR 0..7 setting has no known register field here [S0237 docs/bk4829-afc-status.md#L31]. SINGLE
- AFC bit is set for non-FM modes (AM, USB, raw) in K1 firmware [S0005 App/radio.c#L1208]. SINGLE

See also (source conflicts): [C035](../../conflicts.md#c035) REG_73 range width.
