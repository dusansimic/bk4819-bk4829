---
reg: 0x71
chip: bk4829
name: Tone 1 / scramble frequency word
access: RW
reset: 0x8517
documented_by_vendor: true
---

# REG_71: Tone 1 / scramble frequency word

Tone 1 and voice-scrambler frequency control word: frequency (Hz) x 10.32444 for 13/26 MHz crystals, or x 10.48576 for 12.8/19.2/25.6/38.4 MHz [S0486 p.35]. Reset 0x8517 [S0486 p.39]. Firmware computes the word as (Hz x 103244 + 5000) / 10000 [S0005 App/driver/bk4829.c#L1341] [S0084 drivers/bk4829/src/lib.rs#L275-L277].

BK4819 equivalent: same ([REG_71](../../bk4819/registers/REG_71.md)). Identical definition and reset value [S0466 p.22].

Reset value (whole word): 0x8517 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | TONE1_FREQ_WORD | RW | 0x8517 | TONE1/Scramble frequency control word. =freq(Hz)* 10.32444 for XTAL 13M/26M or =freq(Hz)* 10.48576 for XTAL 12.8M/19.2M/25.6M/38.4M. | DS | [S0486 p.35] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x68DC + type x 1032 | Scrambler frequency word (K1): 0x68DC for type 0, then +1032 per step | SINGLE | [S0005 App/driver/bk4829.c#L922] |
| 4542 / 5162 / 10324 | Key-beep tone words (UV-K10 Pro): 440 Hz ring, 500 Hz second, 1000 Hz | SINGLE | [S0095 v7/board/bk4829.c#L480] |

## Notes

- Roger beep and sidetone tones use the same word with the generator gain in REG_70 [S0005 App/driver/bk4829.c#L1762]. SINGLE

See also (source conflicts): [C062](../../conflicts.md#c062) Scrambler register recipe on RT-950 Pro (S0096).
