---
reg: 0x3B
chip: bk4829
name: Crystal frequency, low 16 bits
access: RW
reset: 0x5880
documented_by_vendor: true
---

# REG_3B: Crystal frequency, low 16 bits

Low 16 bits of the crystal-frequency word, 5 Hz per LSB [S0486 p.21]. Reset 0x5880 [S0486 p.39]. The crystal frequency is ((REG_3C[15:8] << 16) | REG_3B) x 5 Hz; with the reset values 0x4F and 0x5880 that is 5 200 000 x 5 = 26 MHz (our arithmetic, matches the 26 MHz mode in REG_3C[7:6]). Firmware trims the crystal by writing 22656 + trim, where 22656 = 0x5880 [S0129 src/drivers/bk48x9/common.c#L201], [S0046 openocd/fw_annotated.c#L3903], [S0005 App/settings.c#L638].

BK4819 equivalent: same ([REG_3B](../../bk4819/registers/REG_3B.md)). Identical definition and reset value [S0466 p.14].

Reset value (whole word): 0x5880 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | XTAL_FREQ_LO | RW | 0x5880 | Crystal Frequency Low-16bits. LSB->5Hz | DS | [S0486 p.21] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 22656 + trim (0x5880 + trim) | Crystal trim from calibration / settings | MULTI | [S0005 App/settings.c#L638], [S0129 src/drivers/bk48x9/common.c#L201], [S0046 openocd/fw_annotated.c#L3903], [S0170 src/drivers/src/bk4829.rs#L235-L236] |

## Notes

- The calibration trim is written at start-up and after trim changes in the menu [S0005 App/app/menu.c#L158]. SINGLE

See also (source conflicts): [C049](../../conflicts.md#c049) REG_68 CTCSS scan readout scale.
