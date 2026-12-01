---
reg: 0x32
chip: bk4829
name: Frequency scan control
access: RW
reset: 0x0244
documented_by_vendor: true
---

# REG_32: Frequency scan control

Bit 0 starts the frequency scan (frequency counter), bits 15:14 set the scan time: 00 = 0.2 s, 01 = 0.4 s, 10 = 0.8 s, 11 = 1.6 s [S0486 p.15]. Reset 0x0244 [S0486 p.39]. Result in REG_0D/REG_0E.

BK4819 equivalent: same ([REG_32](../../bk4819/registers/REG_32.md)). Identical definition and reset value [S0466 p.10].

Reset value (whole word): 0x0244 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:14 | FREQ_SCAN_TIME | RW | 0b00 | Frequency Scan Time. 00=0.2 Sec; 01=0.4 Sec; 10=0.8 Sec; 11=1.6 Sec | DS | [S0486 p.15] |
| 0 | FREQ_SCAN_EN | RW | 0 | Frequency Scan Enable. 1=Enable; 0=Disable. | DS | [S0486 p.15] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0245 / 0x0244 | Scan enable / disable, scan time 00 (0.2 s), undocumented bits 9, 6, 2 = 0x0244 kept (K1 stock, K1 armel writes 290 << 1 / enable) | MULTI | [S0046 openocd/fw_annotated.c#L18599], [S0046 openocd/fw_annotated.c#L18629], [S0005 App/driver/bk4829.c#L1596-L1599] |
| 0x8245 / 0x8244 | Scan enable / disable with scan time 10 (0.8 s), RT-950 Pro stock | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L163-L166], [S0084 drivers/bk4829/src/lib.rs#L645] |

## Notes

- Receive must be on while the counter runs; read REG_0D bit 15 for completion [S0084 drivers/bk4829/src/lib.rs#L642-L657]. SINGLE

