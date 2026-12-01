---
reg: 0x3D
chip: bk4829
name: IF selection / baseband bypass
access: unknown
reset: 0x0000
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_3D: IF selection / baseband bypass

Not in the BK4829 table (reset 0x0000 [S0486 p.39]), but every examined K1 firmware uses it as on the BK4819: 0x2AAB for the normal IF (8.46 kHz) and 0x0000 for zero-IF, used for USB and RAW demodulation [S0005 App/radio.c#L1207], [S0129 src/drivers/bk48x9/bk4829.c#L166], [S0170 src/drivers/src/bk4829.rs#L966-L967].

BK4819 equivalent: same ([REG_3D](../../bk4819/registers/REG_3D.md)). Same use as the BK4819 IF selection (0 = zero IF, 0x2AAB = 8.46 kHz IF; other codes down to 4.23 kHz) [S0466 p.14]; the BK4829 table omits the row and the reset value differs (0x0000 vs 0x2AAB). Reset differs: BK4829 0x0000 [S0486 p.39] vs BK4819 0x2AAB [S0466 p.26].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | IF_SELECT | RW | 0x0000 | IF selection by BK4819 coding: 0 = zero IF, 0x2AAB = 8.46 kHz IF; K1 firmware writes 0x2AAB (normal) or 0x0000 (USB/RAW) | INFER | [S0005 App/radio.c#L1207], [S0466 p.14] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x2AAB | Normal IF (FM/AM/BYP) | MULTI | [S0005 App/radio.c#L1207], [S0129 src/drivers/bk48x9/bk4829.c#L166], [S0095 v7/board/bk4829.c#L324] |
| 0x0000 | Zero IF (USB, RAW) | MULTI | [S0005 App/radio.c#L1207], [S0095 v7/board/bk4829.c#L324] |

## Notes

- Other IF codes of the BK4819 table (0x4924 = 7.25 kHz ... 0xE555 = 4.23 kHz) are not tested on the BK4829; if REG_43 bit 5 is set the IF doubles [S0466 p.14]. INFER
- The vendor reset 0x0000 with firmware writing 0x2AAB at mode changes suggests the BK4829 comes up in zero-IF. INFER
- A broadcast-FM experiment saves/restores REG_3D and tries 0x2AAB with raw modes [S0274 App/driver/bk4829.c#L1288-L1289]. SINGLE

See also (source conflicts): [C044](../../conflicts.md#c044) IF selector register on BK4829 (REG_3D vs REG_1D).
