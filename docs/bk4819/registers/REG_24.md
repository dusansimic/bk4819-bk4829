---
reg: 0x24
chip: bk4819
name: DTMF / SelCall detection control
access: RW
reset: 0x8C5E
documented_by_vendor: true
---

# REG_24: DTMF / SelCall (5-tone) detection control

Enables the DTMF or SelCall decoder, selects which one, and sets the maximum SelCall symbol count. The Beken reference driver and every firmware also write a detection threshold in bits 14:7 (8-bit field, see [C067](../../conflicts.md#c067)) and two undocumented bits. [S0466 p.8] [S0463 p.15-16]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | (undocumented) | RW | 1 | always written as 1 | SINGLE | [S0001 driver/bk4819.c#L425], [S0466 p.25] |
| 14:7 | THRESHOLD | RW | 0x18 (from reset 0x8C5E) | detection threshold, 8 bits wide; stock writes 24, one firmware writes 130 (128..247 reported to decode non-Quansheng DTMF), the K1 reference firmware names the field `<14:7>`; the Beken reference code comment says 0..63 | CONFLICT ([C067](../../conflicts.md#c067)) | [S0086 src/bk_dtmf.c#L29], [S0001 driver/bk4819.c#L426], [S0005 App/driver/bk4829.c#L970-L998], [S0002 driver/bk4819.c#L860-L876] |
| 6 | (undocumented) | RW | 1 | written as 1 | SINGLE | [S0001 driver/bk4819.c#L427] |
| 5 | ENABLE | RW | 0 (reset value has 0) | 1 = DTMF/SelCall detection enabled | DS | [S0466 p.8] |
| 4 | MODE | RW | 1 | 1 = DTMF, 0 = SelCall (5-tone) | DS | [S0466 p.8] |
| 3:0 | MAX_SYMBOLS | RW | 0xE | max. symbol number for SelCall detection | DS | [S0466 p.8] |

Reset 0x8C5E = bits 15, 11, 10, 6, 4 and 3:1 set; it decodes as threshold 0x18 (bits 14:7 = 0b00011000 = 24), bit 6 = 1, enable = 0, mode DTMF, max symbols 14. [S0466 p.25] (computed)

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x8C7E | DTMF decoder enable: bit15, threshold 24, bit 6, enable, DTMF, 14 symbols (= 0x807E \| 24 << 7) | MULTI | [S0001 driver/bk4819.c#L424-L431], [S0086 src/bk_dtmf.c#L29], [S0211 reconstructed/radio/bk4819.c#L478] |
| 0x802E \| (threshold << 7) | SelCall (5-tone) decoder enable (mode bit 0, 14 symbols) | SINGLE | [S0086 src/bk_5tone.c#L28] |
| 0x8C7F | RT-470X stock DTMF set-up (maximum symbols 15 instead of 14) | SINGLE | [S0070 docs/bk4819.md#L247] |
| 0x0000 | decoder off | MULTI | [S0001 driver/bk4819.c#L418], [S0086 src/bk_dtmf.c#L34], [S0070 docs/bk4819-regwrites.md] |
| 0xC17E | TD-H3 variant | SINGLE | [S0125 fw/bk4819.c#L284] |
| read, clear bit 5 only | RT-470X stock disables detection by clearing the enable bit |SINGLE | [S0070 docs/bk4819.md#L249] |

## Notes

- The interrupt for a decoded symbol is [REG_02](REG_02.md) bit 11 (enable in [REG_3F](REG_3F.md) bit 11); the symbol is read from [REG_0B](REG_0B.md) bits 11:8.
- Companion setup registers: [REG_09](REG_09.md) (coefficients) and [REG_21](REG_21.md).
- DualTachyon's header defines a threshold mask of 0x2F << 7, which does not match the field (a bug in a constant only); the written values are correct. [S0001 driver/bk4819-regs.h#L179] INFER

See also (source conflicts): [C067](../../conflicts.md#c067) threshold field width; [C041](../../conflicts.md#c041) DTMF decoder threshold and symbol count (REG_24).
