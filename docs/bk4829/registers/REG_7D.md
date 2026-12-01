---
reg: 0x7D
chip: bk4829
name: MIC sensitivity and ALC disable
access: RW
reset: 0xE51C
documented_by_vendor: true
---

# REG_7D: MIC sensitivity and ALC disable

Bits 5:0 = microphone sensitivity (0x00 = minimum ... 0x3F = maximum, 0.5 dB per step), bit 6 = AF level controller (ALC) disable (1 = disable, 0 = enable) [S0486 p.27, S0486 p.37]. Reset 0xE51C (sensitivity 0x1C, ALC enabled) [S0486 p.39]. K1 writes 0xE940 + sensitivity before transmit (bit 6 set, i.e. ALC disabled by the vendor field), and the start-up values are 0xE920 (K1, bit 6 clear) or 0xE912 (RT-950 Pro) [S0005 App/radio.c#L844], [S0005 App/driver/bk4829.c#L124], [S0084 drivers/bk4829/src/lib.rs#L133].

BK4819 equivalent: differs (see below) ([REG_7D](../../bk4819/registers/REG_7D.md)). BK4819 has a 5-bit sensitivity field (bits 4:0, reset 0x10) and the ALC disable at REG_4B bit 5 [S0466 p.18], [S0466 p.23]; the BK4829 table has a 6-bit field and the ALC disable at REG_7D bit 6. Reset differs: BK4829 0xE51C [S0486 p.39] vs BK4819 0xE550 [S0466 p.26].

Reset value (whole word): 0xE51C [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 6 | ALC_DISABLE | RW | 0 | AF level controller (ALC) disable: 1 = disable, 0 = enable | DS | [S0486 p.27, S0486 p.37] |
| 5:0 | MIC_SENSITIVITY | RW | 0x1C | Microphone sensitivity: 0x00 = minimum, 0x3F = maximum, 0.5 dB per step | DS | [S0486 p.27, S0486 p.37] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xE940 + gain (0..0x3F) | Mic gain set before every transmit: bits 15:6 = 0xE940 (includes the ALC-disable bit 6) | MULTI | [S0005 App/radio.c#L844], [S0046 openocd/fw_annotated.c#L5896], [S0084 drivers/bk4829/src/tx.rs#L110] |
| 0xE920 / 0xE912 | Start-up values: K1 stock 0xE920 (sensitivity 0x20), RT-950 Pro stock 0xE912 (0x12) | MULTI | [S0005 App/driver/bk4829.c#L124], [S0046 openocd/fw_annotated.c#L19400], [S0084 drivers/bk4829/src/lib.rs#L133], [S0096 src/drivers/bk4829.c#L230] |

## Notes

- The ALC row appears twice in the vendor table: once between the REG_49 and REG_4D rows (where BK4819 would put REG_4B bit 5) and once at its REG_7D position; both are labelled REG_7D<6> [S0486 p.27], [S0486 p.37]. A kernel driver still lists the ALC control at REG_4B [S0170 src/drivers/src/bk4829/registers.rs#L39]. Firmware that switches the ALC off for data transmit writes REG_7D bit 6 [S0083 manual/25-aprs.md#L119]. CONFLICT (see [C055](../../conflicts.md#c055), topic "ALC disable location")
- Stock mic gain default is sensitivity 0x24 at the radio level; a firmware range of 0x17 to 0x3F steps 2.5 dB [S0083 manual/18-vox-mic.md#L49]. SINGLE
- Data transmit uses 0x34 sensitivity with the ALC off [S0083 manual/25-aprs.md#L119], [S0083 manual/37-terminal-cps.md#L124]. SINGLE

See also (source conflicts): [C066](../../conflicts.md#c066) Mic gain field width (REG_7D).
