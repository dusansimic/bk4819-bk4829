---
reg: 0x7B
chip: bk4819
name: RSSI table (AGC-related)
access: RW
reset: 0xAE34
documented_by_vendor: true
---

# REG_7B: RSSI table

Named "RSSI Table" in the vendor list with no field breakdown; reset 0xAE34 [S0466 p.23][S0466 p.26] DS. Documented in V1.1 and S0471, absent from S0454.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | RSSI_TABLE_A | RW | 0xAE34 | "RSSI table" (no detail) | DS | [S0466 p.23] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x8420 | K5 "AGC on" preset (with REG_49 = 0x2A38); also stock init | MULTI | [S0001 driver/bk4819.c#L180], [S0070 docs/core-reference.md#L243], [S0211 reconstructed/radio/bk4819.c#L107], [S0225 driver/bk4819.c#L152], [S0086 src/bk_driver.c#L78], [S0040 bk4819/src/registers.rs#L1083-L1092] |
| 0x318C (+ REG_7C = 0x595E, REG_20 = 0x8DEF) | K5 alternative AGC preset (K5 "AGC off" mode 1) | MULTI | [S0001 driver/bk4819.c#L190-L192], [S0211 reconstructed/radio/bk4819.c#L115-L116], [S0086 src/bk_driver.c#L90-L91] |
| 0x73DC | BK4829 K1 / K5-V3 init (with REG_49 = 0x2AB2) | SINGLE | [S0005 App/driver/bk4829.c#L120] |

## Notes

- Related: [REG_7C](REG_7C.md), [REG_49](REG_49.md), [REG_7E](REG_7E.md).
- agrif/uvk5-rust types REG_7B as one opaque 16-bit field with reset 0xAE34 (matches the vendor value) and uses 0x8420 in its test. Independent lineage, agrees. [S0040 bk4819/src/registers.rs#L713-L726], [S0040 bk4819/src/registers.rs#L1083-L1092] MULTI
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_7B = 0x8420 next to the post-reset value 0xAE34; also written by the UV-K5 init; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)
