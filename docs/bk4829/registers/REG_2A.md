---
reg: 0x2A
chip: bk4829
name: Noise gate time constant / demodulator profile
access: RW
reset: 0x5109
documented_by_vendor: true
---

# REG_2A: Noise gate time constant / demodulator profile

Bits 13:8 are the noise-gate time constant: bits 13:11 (field bits 5:3) release time, bits 10:8 (field bits 2:0) attack time, each coded 000 = 0 ms, 001 = 6 ms, 010 = 12 ms, 011 = 24 ms, 100 = 48 ms, 101 = 96 ms, 110 = 192 ms, 111 = 384 ms [S0486 p.11]. Reset 0x5109 [S0486 p.38].

BK4819 equivalent: no equivalent ([REG_2A](../../bk4819/registers/REG_2A.md)). Not documented in the BK4819 register manual (S0466 lists only a reset value, 0x4711). Reset differs: BK4829 0x5109 [S0486 p.38] vs BK4819 0x4711 [S0466 p.25].

Reset value (whole word): 0x5109 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 13:8 | NOISE_GATE_TIME_CONST | RW | 0b010000 | Noise Gate Time Constant. <5:3>for Release Time <2:0>for Attack Time. 000=0 ms 001=6 ms 010=12 ms 011=24 ms 100=48 ms 101=96 ms 110=192 ms 111=384 ms | DS | [S0486 p.11] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x6600 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L189], [S0046 openocd/fw_annotated.c#L19429], [S0084 drivers/bk4829/src/lib.rs#L126], [S0095 v7/board/bk4829.c#L203] |
| 0x7400 | `RADIO_SetModulation`, `bk4829_scrambler_disable`, `set_demodulator` | MULTI | [S0005 App/radio.c#L1180], [S0046 openocd/fw_annotated.c#L19123], [S0096 src/drivers/bk4829.c#L772], [S0095 v7/board/bk4829.c#L312] |
| 0x7434 | `RADIO_SetModulation`, `bk4829_scrambler_enable`, `set_demodulator` | MULTI | [S0005 App/radio.c#L1161], [S0046 openocd/fw_annotated.c#L19033], [S0096 src/drivers/bk4829.c#L761], [S0095 v7/board/bk4829.c#L319] |
| 0xCC00 | start-up init table | SINGLE | [S0096 src/drivers/bk4829.c#L211] |

## Notes

- K1 and RT-950 Pro stock write 0x6600 at start-up; FM receive profile 0x7400 and AM profile 0x7434 are written together with REG_42 (see REG_42) [S0005 App/driver/bk4829.c#L189], [S0046 openocd/fw_annotated.c#L19123], [S0046 openocd/fw_annotated.c#L19033]. MULTI
- One RT-950 Pro table instead holds 0xCC00 at start-up [S0096 src/drivers/bk4829.c#L211]. CONFLICT (see [C058](../../conflicts.md#c058), topic "RT-950 init tables")
- Reset inconsistency inside the vendor document: the field table gives bits 13:8 a reset of 0x10, but the full-word default table implies 0x11 for the same bits [S0486 p.11], [S0486 p.38]. CONFLICT (see [C053](../../conflicts.md#c053), topic "REG_2A reset").

