---
reg: 0x70
chip: bk4819
name: Tone1/Tone2 enable and gain
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_70: Tone1 and Tone2/FSK enable and gain

Enables the two internal tone generators and sets their gains. Tone1 (frequency in [REG_71](REG_71.md)) serves DTMF row/column, beeps, roger, scrambler; Tone2 (frequency/baud in [REG_72](REG_72.md)) serves DTMF second tone and FSK. Reset 0x0000 [S0466 p.22][S0466 p.26] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | TONE1_EN | RW | 0 | 1 = enable Tone1 | DS | [S0466 p.22], [S0463 p.16] |
| 14:8 | TONE1_GAIN | RW | 0 | Tone1 tuning gain (0..127) | DS | [S0466 p.22] |
| 7 | TONE2_EN | RW | 0 | 1 = enable Tone2 | DS | [S0466 p.22] |
| 6:0 | TONE2_GAIN | RW | 0 | Tone2 / FSK tuning gain (0..127) | DS | [S0466 p.22] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xE0E0 | DTMF TX: both tones on, gain 0x60 each (stock RT-470X) | SINGLE | [S0070 docs/bk4819-regwrites.md#L256-L258] |
| 0xE000 | Tone1 only, gain 0x60 (roger beep, K5 and vendor 5-tone) | MULTI | [S0001 driver/bk4819.c#L894], [S0086 src/bk_5tone.c#L58] |
| (83<<8)\|(83)\|0x8080 | K5 DTMF TX with both gains 83 (0xD3D3) | SINGLE | [S0001 driver/bk4819.c#L961], [S0001 driver/bk4819.c#L562-L565] |
| 0x00E0 | Tone2 only, gain 0x60 (FSK/aircopy, roger sequence); vendor says "gain 48" in a comment but 0x60 = 96 | MULTI | [S0001 driver/bk4819.c#L497], [S0086 src/bk_fsk.c#L17], [S0128 driver/bk4819.c#L2029] |
| 0x00B4 / 0x00AC | FSK TX gain variants: stock RT-470X 0xB4, stock K1 FSK 2400 0xAC | SINGLE | [S0070 docs/bk4819-regwrites.md#L257], [S0084 crates/ferrite-core/src/fskbench.rs#L12] |
| TONE1_EN \| (gain<<8) | Beep/tone: gains 96 (normal) or 28 (low) at init; DTMF test 66; K5 audio beep 1 | MULTI | [S0001 driver/bk4819.c#L440-L450], [S0003 driver/bk4819.c#L1326] |
| 0x0000 | Disable both tones | MULTI | [S0001 driver/bk4819.c#L480], [S0086 src/bk_driver.c#L334], [S0070 docs/bk4819-regwrites.md#L259] |
| 0 | Squelch set-up writes 0 first | SINGLE | [S0001 driver/bk4819.c#L329] |

## Notes

- Tone gain 0xBC00-type writes in stock RT-470X: `(REG_70 & 0xFFFF70FF) | 0xBC00`, i.e. Tone1 enable with gain field 0x3C [S0070 docs/bk4819-regwrites.md#L262-L263] SINGLE.
- Related: [REG_47](REG_47.md) code 2/3 (tone out), [REG_50](REG_50.md) (mute), [REG_58](REG_58.md) FSK.
- Retevis C62 stock (reverse-engineered): the DTMF encoder is started with REG_70 = 0x8A82, with REG_71/REG_72 set to tone Hz x 10.32444; the decoder uses the REG_09 coefficient table, REG_21 = 0x06D8 and REG_24 = 0x8C7E. [S0211 stock-firmware-report.md#L205-L206] SINGLE
