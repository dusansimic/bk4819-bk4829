---
reg: 0x3D
chip: bk4819
name: IF selection
access: RW
reset: 0x2AAB
documented_by_vendor: true
---

# REG_3D: IF (intermediate frequency) selection

Selects the digital IF used between the analog mixer and the DSP. 0 = zero-IF; seven other values give IFs between 4.23 and 8.46 kHz. When [REG_43](REG_43.md) bit 5 = 1 the IF value doubles. Reset 0x2AAB (8.46 kHz). [S0466 p.14] [S0463 p.14]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | IF_WORD | RW | 0x2AAB | listed values below; IF x 2 if REG_43[5] = 1 | DS | [S0466 p.14] |

Values (26 MHz crystal): 0x0000 = zero IF; 0x2AAB = 8.46 kHz; 0x4924 = 7.25 kHz; 0x6800 = 6.35 kHz; 0x871C = 5.64 kHz; 0xA666 = 5.08 kHz; 0xC5D1 = 4.62 kHz; 0xE555 = 4.23 kHz. [S0466 p.14] DS

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x2AAB (reset value) for FM/AM, 0x0000 for USB/SSB (zero-IF), restored after SSB | DualTachyon-lineage SSB/AM-fix firmware (fagci mod and descendants) | MULTI | [S0081 driver/bk4819.c#L373], [S0003 radio.c#L847], [S0100 radio.c#L678], [S0235 nicfw/bk4819/bk4819.c#L344] |
| IF table lookup: user-selected IF index | nicFW `ifTable[settings.ifFreq]` | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L344] |
| 0x3555 (13 / 12.8 MHz crystal), 0x2E39 (19.2 MHz), 0x261C or 0x271C (38.4 MHz) | crystal-specific IF word | MULTI | [S0086 src/bk_driver.c#L561-L589], [S0211 reconstructed/radio/bk4819.c#L127-L142] |
| 0x2B45 | "undocumented IF selection" used with REG_37 = 0x160F for SSB in the RT-890 APRS-GPS fork and bricky149's fork | SINGLE | [S0268 driver/bk4819.c#L742-L744], [S0542 driver/bk4819.c#L502] |

## Notes

- The BK4829 K1 firmware of fagci writes the same crystal-dependent IF words (0x3555, 0x2E39, 0x261C) to REG_1D instead of REG_3D (comment "BPF"); K5a covers this. [S0076 src/driver/bk4829.c#L286-L318] SINGLE
- 0 selects the zero-IF mode, in which no image rejection applies; the DualTachyon-lineage SSB firmware uses it for USB. [S0081 driver/bk4819.c#L373]
- The scale of the non-listed words: the table is consistent with IF ~ k / N steps of the crystal-related clock; the exact formula is not given by any source. INFER

See also (source conflicts): [C044](../../conflicts.md#c044) IF selector register on BK4829 (REG_3D vs REG_1D).
