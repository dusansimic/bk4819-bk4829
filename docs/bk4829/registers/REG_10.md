---
reg: 0x10
chip: bk4829
name: RX AGC gain table entry 0
access: RW
reset: 0x0038
documented_by_vendor: true
---

# REG_10: RX AGC gain table entry 0

Gain setting used by the receive AGC for index 0; fields: LNA short, LNA, mixer, PGA gain [S0486 p.8]. Together with REG_11..REG_14 it forms the five-entry table indexed 3, 2, 1, 0, -1 from maximum to minimum gain [S0486 p.8]. Written at start-up by every BK4829 firmware.

BK4819 equivalent: same ([REG_10](../../bk4819/registers/REG_10.md)). Identical definition and reset value 0x0038 [S0466 p.6].

Reset value (whole word): 0x0038 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:8 | LNA_GAIN_SHORT | RW | - | LNA short-path gain: 11 = 0 dB, 10 = -11 dB, 01 = -16 dB, 00 = -19 dB | DS | [S0486 p.8] |
| 7:5 | LNA_GAIN | RW | - | LNA gain: 111 = 0 dB, 110 = -2 dB, 101 = -4 dB, 100 = -6 dB, 011 = -9 dB, 010 = -14 dB, 001 = -19 dB, 000 = -24 dB | DS | [S0486 p.8] |
| 4:3 | MIXER_GAIN | RW | - | Mixer gain: 11 = 0 dB, 10 = -3 dB, 01 = -6 dB, 00 = -8 dB | DS | [S0486 p.8] |
| 2:0 | PGA_GAIN | RW | - | PGA gain: 111 = 0 dB, 110 = -3 dB, 101 = -6 dB, 100 = -9 dB, 011 = -15 dB, 010 = -21 dB, 001 = -27 dB, 000 = -33 dB | DS | [S0486 p.8] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0318 | `BK4819_Init`, `BK4819_InitAGC`, start-up init table (+1 more) | MULTI | [S0005 App/driver/bk4829.c#L114], [S0046 openocd/fw_annotated.c#L19393], [S0096 src/drivers/bk4829.c#L196], [S0084 drivers/bk4829/src/lib.rs#L123], [S0095 v7/board/bk4829.c#L196] |
| 0x007A | `BK4819_InitAGC` | SINGLE | [S0538 src/drivers/bsp/bk4829.c#L395] |

## Notes

- Reset value of the whole table (REG_10..REG_14): 0x0038, 0x025A, 0x037B, 0x03DE, 0x0000 [S0486 p.39]. DS
- The firmware set written at start-up (decoded with the vendor enumerations; sum of the four stage attenuations): REG_10 0x0318 = 0/-24/0/-33 dB (short/LNA/mixer/PGA), REG_11 0x033A, REG_12 0x03DB, REG_13 0x03DF (0/-2/0/0 dB, highest gain), REG_14 0x0210 (-11/-24/-3/-33 dB, lowest). The decode is our arithmetic on the vendor tables. INFER
- Five-entry table order: REG_13 is index 3 (maximum gain), REG_10 index 0, REG_14 index -1 (minimum) [S0486 p.8]. DS
- One scanner project exposes six REG_13-only gain presets (0x03DF, 0x03DD, 0x03DB, 0x03D9, 0x0379, 0x0139) and keeps REG_13 bits 15:10 untouched [S0237 src/radio/bk4829.c#L42-L57]. SINGLE

See also (source conflicts): [C018](../../conflicts.md#c018) LNA short gain steps (REG_10..REG_14 bits 9:8).
