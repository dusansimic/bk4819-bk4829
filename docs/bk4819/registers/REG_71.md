---
reg: 0x71
chip: bk4819
name: Tone1 / scramble frequency control word
access: RW
reset: 0x8517
documented_by_vendor: true
---

# REG_71: Tone1 / scramble frequency control word

16-bit frequency word for Tone1 and for the voice-inversion scrambler mix frequency. Reset 0x8517 (= 3300 Hz at 13/26 MHz, scramble default) [S0466 p.22][S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | TONE1_FREQ_WORD | RW | 0x8517 | `word = freq_Hz * 10.32444` for 13M/26M crystal, `freq_Hz * 10.48576` for 12.8M/19.2M/25.6M/38.4M | DS | [S0466 p.22], [S0463 p.16] |

## Formulas

- `REG_71 = round(f_Hz * 10.32444)` (13/26 MHz) [S0466 p.22] DS; K5 firmware uses a truncating multiply in the root driver [S0001 driver/bk4819.c#L459] and a rounded integer form `(f * 1353245 + 65536) >> 17` in egzumer [S0003 driver/bk4819.c#L45-L49], (1353245 / 131072 = 10.32444).
- The scrambler mix frequency should be between 2.6 and 3.5 kHz; the application note uses 3300 Hz (0x8517) [S0463 p.8] DS.

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x68DC + type*0x408 | Scrambler frequency steps (K5): type 0 = 0x68DC, each step +0x408 (= 100 Hz) | MULTI | [S0001 driver/bk4819.c#L405], [S0003 driver/bk4819.c#L858] |
| 0x8517 | Vendor demo scrambler frequency (3300 Hz) | SINGLE | [S0086 src/bk_driver.c#L194] |
| 0x1C1C / 0x1F0E / 0x225C / 0x25F3 | DTMF row frequencies 697 / 770 / 852 / 941 Hz | MULTI | [S0001 driver/bk4819.c#L604-L665], [S0086 inc/bk_include.h#L113-L116] |
| 0x142A, 0x1C3B | Roger tone pair (K5) | SINGLE | [S0001 driver/bk4819.c#L897], [S0001 driver/bk4819.c#L901] |
| (f*103244+5000)/10000 | DTMF / selcall tone word via rounding in egzumer | SINGLE | [S0003 driver/bk4819.c#L1274] |
| hz_x10 * 0xFC0FC / 10000 | Stock RT-470X tone1 in 0.1 Hz units (0xFC0FC = 1032444) | SINGLE | [S0070 docs/bk4819-regwrites.md#L266-L268] |

## Notes

- For crystals 12.8/19.2/25.6/38.4 MHz use 10.48576. Related: [REG_70](REG_70.md), [REG_72](REG_72.md), [REG_31](REG_31.md) (scramble enable).
- The stock RT-860 firmware writes REG_71 = band x 1032 + 26844 (0x68DC), taking the band index from its configuration: the same step as the scrambler table above (1032 = 0x408), applied per RF band. A port of this radio keeps the fixed 0x68DC plus REG_31 bit 1 = 0 and notes that the per-band form is the fallback if the PLL does not lock on some band. [S0079 AGENTS.md#L28-L40] SINGLE

See also (source conflicts): [C039](../../conflicts.md#c039) CTC1 word and tone-generator word rounding.
