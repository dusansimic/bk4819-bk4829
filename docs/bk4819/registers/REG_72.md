---
reg: 0x72
chip: bk4819
name: Tone2 / FSK frequency (baud) control word
access: RW
reset: 0x2854
documented_by_vendor: true
---

# REG_72: Tone2 / FSK frequency word

Frequency word for Tone2 (second DTMF tone) and, in FSK mode, the FSK rate word (the FSK rate register is shared with Tone2). Reset 0x2854 [S0466 p.22-23][S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | TONE2_FREQ_WORD | RW | 0x2854 | `word = freq_Hz * 10.32444` for 13M/26M; `freq_Hz * 10.48576` for 12.8M/19.2M/25.6M/38.4M | DS | [S0466 p.22-23], [S0463 p.17] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3065 | FSK 1200 baud (1200 * 10.32444 = 12389 = 0x3065) | MULTI | [S0001 driver/bk4819.c#L498], [S0070 docs/bk4819-regwrites.md#L272], [S0128 driver/bk4819.c#L2010] |
| 0x60CA | FSK 2400 baud on stock UV-K1 (0x30 65 doubled gives 0x60CA); doubling the word alone broke modulation on BK4829 K1 firmware | SINGLE | [S0084 crates/ferrite-core/src/fskbench.rs#L12], [S0005 App/driver/bk4829.c#L1100] |
| FSKBUAD<<1 | Vendor demo 2400 bps (word doubled) | SINGLE | [S0086 src/bk_fsk.c#L20] |
| 0x30C2 / 0x35E1 / 0x3B91 / 0x41DC | DTMF column frequencies 1209 / 1336 / 1477 / 1633 Hz | MULTI | [S0001 driver/bk4819.c#L605-L657], [S0086 inc/bk_include.h#L117-L120] |

## Notes

- The 1200 Hz value 0x3065 = 12389 is our arithmetic (1200 * 10.32444 = 12389.3). Related: [REG_70](REG_70.md), [REG_58](REG_58.md).

See also (source conflicts): [C039](../../conflicts.md#c039) CTC1 word and tone-generator word rounding.
