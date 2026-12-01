---
reg: 0x48
chip: bk4829
name: AF RX gain
access: RW
reset: 0x338F
documented_by_vendor: true
---

# REG_48: AF RX gain

Bits 9:4 are AF RX Gain 2 (-28 dB ... +3.5 dB in 0.5 dB steps), bits 3:0 the AF DAC gain after Gain 1 and Gain 2 (1111 = maximum, about 2 dB per step) [S0486 p.26-27]. Reset 0x338F [S0486 p.38]. Receive volume is adjusted with these fields; bits 15:10 are not documented by the vendor.

BK4819 equivalent: differs (see below) ([REG_48](../../bk4819/registers/REG_48.md)). The BK4819 document adds AF RX Gain 1 in bits 11:10 (0 / -6 / -12 / -18 dB) and states Gain 2 as -26 ... +5.5 dB with 0x00 = mute [S0466 p.18]; the BK4829 table has no Gain 1 and gives -28 ... +3.5 dB. Reset differs: BK4829 0x338F [S0486 p.38] vs BK4819 0x33CF [S0466 p.25].

Reset value (whole word): 0x338F [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:4 | AF_RX_GAIN2 | RW | 0x3C (0x38 per word default) | AF RX Gain 2: -28 dB ... +3.5 dB, 0.5 dB per step (0x3F = +3.5 dB, 0x00 = -28 dB) | DS | [S0486 p.26-27] |
| 3:0 | AF_DAC_GAIN | RW | 0b1111 | AF DAC gain after Gain 1 and Gain 2: 1111 = max, 0000 = min, about 2 dB per step | DS | [S0486 p.26-27] |
| 15:10 | (undocumented) | RW | - | Firmware writes 0xB000 or 0x3000 prefixes; the vendor describes nothing here | INFER | [S0046 openocd/fw_annotated.c#L5927], [S0046 openocd/fw_annotated.c#L19401] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xB000 + (gain2 << 4) + dac | Receive level as the RT-950 Pro stock builds it; stock forces gain2 = 0x2B (-4.5 dB), DAC 15, giving 0xB2BF | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L158-L162], [S0083 manual/32-sound.md#L32], [S0083 manual/35-calibration.md#L75] |
| 0x33A8 | `BK48X9_Init`, `bk4829_probe` | MULTI | [S0129 src/drivers/bk48x9/bk4829.c#L197], [S0046 openocd/fw_annotated.c#L19401], [S0095 v7/board/bk4829.c#L198] |
| 0xB3BF | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L218], [S0084 drivers/bk4829/src/lib.rs#L127] |
| 0xB3FF | start-up init table, `bk4829_set_af_rx` | MULTI | [S0096 src/drivers/bk4829.c#L231], [S0084 drivers/bk4829/src/lib.rs#L133] |
| 0xB0A3 | `bk4829_set_af_beep`, `bk4829_set_mode` | SINGLE | [S0096 src/drivers/bk4829.c#L409] |
| 0xB3A8 | stock firmware write | SINGLE | [S0046 openocd/fw_annotated.c#L5927] |

## Notes

- The BK4819 table value 0x33CF differs from BK4829 0x338F in bits 7:6 only (gain 2 field 0x3C vs 0x38). INFER (comparison of [S0486 p.38] and [S0466 p.18])
- A K1 discussion asked whether REG_10..14 and REG_48 differ between BK4819 and BK4829 [S0429]; comparing the two vendor tables, REG_10..14 are identical ([S0486 p.8-9], [S0466 p.6-7]) and REG_48 differs as described above ([S0486 p.26-27], [S0466 p.18]). INFER
- Reset inconsistency inside the vendor document: the field table gives bits 9:4 a reset of 0x3C, but the full-word default table implies 0x38 for the same bits [S0486 p.26], [S0486 p.38]. CONFLICT (see [C053](../../conflicts.md#c053), topic "REG_48 reset").

See also (source conflicts): [C059](../../conflicts.md#c059) Hermes (S0169) and Ferrite (S0084) internal arithmetic errors.
