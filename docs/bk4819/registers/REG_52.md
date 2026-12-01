---
reg: 0x52
chip: bk4819
name: CTCSS tail mode and detection thresholds
access: RW
reset: 0x028F
documented_by_vendor: true
---

# REG_52: CTCSS tail generation, detect thresholds

Controls the phase-shift or 134.4 Hz CTCSS tail transmitted at end of TX, the CTCSS detection threshold mode, and the found/lost detection thresholds. Reset 0x028F [S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | TAIL_EN | RW | 0 | Enable 120/180/240 degree shifted CTCSS tail, or a 134.4 Hz tail when CDCSS mode is on. BK4829 adds: on RX, setting 1 clears the CTCSS phase-shift detect | DS | [S0466 p.19], [S0486 p.29] |
| 14:13 | TAIL_MODE | RW | 0b00 | Only valid when bit 15 = 1: 00 = 134.4 Hz tail (CDCSS mode), 01 = CTCSS0 120 degree, 10 = 180 degree, 11 = 240 degree phase shift | DS | [S0466 p.19] |
| 12 | THR_MODE | RW | 0 | CTCSS detection threshold mode: 1 = about 0.1 percent, 0 = 0.1 Hz | DS | [S0466 p.20] |
| 11:6 | CTC_FOUND_THR | RW | 0x0A | CTCSS found detection threshold | DS | [S0466 p.20] |
| 5:0 | CTC_LOST_THR | RW | 0x0F | CTCSS lost detection threshold | DS | [S0466 p.20] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x828F | Generate 134.4 Hz tail (CDCSS): bit 15 set, mode 00 | SINGLE | [S0001 driver/bk4819.c#L712] |
| 0xA28F | 120 degree shift tail | MULTI | [S0001 driver/bk4819.c#L715], [S0211 reconstructed/radio/bk4819.c#L312] |
| 0xC28F | 180 degree shift tail | MULTI | [S0001 driver/bk4819.c#L718], [S0211 reconstructed/radio/bk4819.c#L313] |
| 0xE28F | 240 degree shift tail | MULTI | [S0001 driver/bk4819.c#L721], [S0211 reconstructed/radio/bk4819.c#L314] |
| 0x028F | Reset/TX-start value, written to clear any tail request | MULTI | [S0001 driver/bk4819.c#L535], [S0211 reconstructed/radio/bk4819.c#L337] |
| CTC_ERR<<12 \| CTC_IN<<6 \| CTC_OUT, plus tail mode << 13 | Vendor demo composes the register; tail written as REG_52 \| (4..7)<<13 | SINGLE | [S0086 inc/bk_include.h#L90], [S0086 src/bk_driver.c#L266-L278] |
| 0x0292 | RT-470X custom firmware base value written at every set-up and to undo tails (found threshold 0x0A, lost threshold 0x12); same low bits as Ferrite's BK4829 write | SINGLE | [S0069 core/drivers/bk4819.c#L170] |
| 0x8292 | RT-470X: CDCSS 134.4 Hz turn-off tail (bit 15 set, mode 00) on the 0x0292 base | SINGLE | [S0069 core/drivers/bk4819.c#L171] |
| 0xC292 | RT-470X: CTCSS 180 degree phase-shift tail (reverse burst) on the 0x0292 base | SINGLE | [S0069 core/drivers/bk4819.c#L172] |

## Notes

- Receive-side detection of phase tails is read from REG_0C<13:12> (K2a pages) [S0463 p.14].
- CTCSS 55 Hz tail uses REG_07 CTC2 mode, not this register [S0001 driver/bk4819.c#L723-L724].
- Vendor demo clears bit 15 to stop tail generation [S0086 src/bk_driver.c#L378].
