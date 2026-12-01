---
reg: 0x77
chip: bk4829
name: Squelch mode select (by BK4819 analogy)
access: unknown
reset: 0xA8FF
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_77: Squelch mode select (by BK4819 analogy)

Not described in the BK4829 table; reset 0xA8FF [S0486 p.39], identical to the BK4819 reset. Firmware writes 0x88EF (K1 stock and derivatives) or 0xCCEF (RT-950 Pro stock) at start-up [S0005 App/driver/bk4829.c#L185], [S0046 openocd/fw_annotated.c#L19425], [S0096 src/drivers/bk4829.c#L224], [S0084 drivers/bk4829/src/lib.rs#L127].

BK4819 equivalent: same ([REG_77](../../bk4819/registers/REG_77.md)). Same reset value; the BK4819 manual defines bits 15:8 as squelch mode (0x88/0xA8 = RSSI + noise + glitch, 0xAA = RSSI + glitch, 0xCC = RSSI + noise, 0xFF = RSSI only) [S0466 p.23].

Reset value (whole word): 0xA8FF [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | SQUELCH_MODE | RW | 0xA8 | By BK4819 coding: 0x88/0xA8 RSSI + noise + glitch, 0xAA RSSI + glitch, 0xCC RSSI + noise, 0xFF RSSI only; K1 stock writes 0x88, RT-950 Pro stock 0xCC | INFER | [S0466 p.23], [S0046 openocd/fw_annotated.c#L19425], [S0084 drivers/bk4829/src/lib.rs#L127] |
| 7:0 | UNDOC_77_LOW | RW | 0xFF | Start-up writes 0xEF in the low byte | MULTI | [S0046 openocd/fw_annotated.c#L19425], [S0084 drivers/bk4829/src/lib.rs#L127] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x88EF | `BK4819_Init`, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L185], [S0046 openocd/fw_annotated.c#L19425], [S0095 v7/board/bk4829.c#L202] |
| 0xCCEF | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L224], [S0084 drivers/bk4829/src/lib.rs#L127] |

## Notes

- If the BK4819 meaning applies, K1 stock selects RSSI + noise + glitch squelch and RT-950 Pro stock selects RSSI + noise only. INFER (analogy, not stated for the BK4829)
- The two stock firmwares differ in bits 15:8 (0x88 vs 0xCC) and agree on 0xEF in bits 7:0. MULTI

See also (source conflicts): [C054](../../conflicts.md#c054) REG_77 low byte default.
