# Voice scrambler (spectrum inversion)

## Summary

The BK4819 has a hardware voice scrambler: one enable bit, REG_31[1], and one frequency word, REG_71 (shared with the Tone1 generator). When
enabled, the audio is inverted in the spectrum (a component at frequency f is moved to `f_inv - f`), on TX and on RX; both radios must use the same
inversion frequency. The vendor documents the inversion ("mixing") frequency range as 2.6 kHz to 3.5 kHz. [S0463 p.8] DS

The descrambler written for UV-K5 recordings describes the same behaviour: a plain spectrum inversion `f -> tone - f` with the tone set from the radio menu
between 2600 and 3500 Hz in 100 Hz steps (`REG_71 = 0x68DC + n * 1032`). [S0246 README.md#L15-L16] SINGLE

Related: [tones-selcall.md](tones-selcall.md) (REG_71 tone word), sequences: [../sequences/scrambler.md](../sequences/scrambler.md).

## Registers involved

| Register | Role |
|---|---|
| [REG_31](../registers/REG_31.md) | Bit 1 = scrambler enable (bit 3 = compander, bit 2 = VOX; keep them: read-modify-write) |
| [REG_71](../registers/REG_71.md) | Scrambler frequency word (shared with Tone1) |
| [REG_40](../registers/REG_40.md) | TX deviation (RT-890 firmware lowers it by 200 counts while scrambling) |

## Fields and formula

| Item | Value | Conf. | Sources |
|---|---|---|---|
| REG_31[1] | 1 = enable scramble, 0 = disable (reset 0) | DS | [S0466 p.10], [S0463 p.8] |
| REG_71 reset | 0x8517 = 3300 Hz | DS | [S0466 p.25-26], [S0463 p.9] |
| Word, 13/26 MHz crystal | `word = f_Hz * 10.32444` (3300 Hz -> 34071 = 0x8517) | DS | [S0463 p.9] |
| Word, 12.8/19.2/25.6/38.4 MHz | `word = f_Hz * 10.48576` | DS | [S0463 p.9] |
| Frequency range | keep the inversion frequency between 2.6 and 3.5 kHz | DS | [S0463 p.9] |

## Procedure

Enable:
1. Read REG_31, set bit 1, write back. [S0001 driver/bk4819.c#L399-L406], [S0086 src/bk_driver.c#L188-L196] MULTI
2. Write REG_71 with the frequency word (vendor demo: `0x8517`; K5 stock: `0x68DC + n * 0x408`, n = 0..9). [S0086 src/bk_driver.c#L188-L196], [S0001 driver/bk4819.c#L399-L406] MULTI

Disable: read REG_31, clear bit 1 (`& 0xFFFD`), write back. [S0001 driver/bk4819.c#L391-L397], [S0086 src/bk_driver.c#L198-L203] MULTI

The firmware enables the scrambler for both RX and TX when the channel has a scramble setting and the radio-wide enable is on: stock K5 does it in its RX
register setup and again at PTT; it disables it for DTMF and tone transmission and re-enables it afterwards. [S0001 radio.c#L575-L581], [S0001 functions.c#L176-L181], [S0001 app/app.c#L1465-L1480] SINGLE

## Words for the K5 steps

`word(n) = 0x68DC + 0x408 * n` = (2600 + 100 n) Hz x 10.32444 truncated/approximated (1032 = 0x408 counts = 99.96 Hz):

| n | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|---|
| Hz | 2600 | 2700 | 2800 | 2900 | 3000 | 3100 | 3200 | 3300 | 3400 | 3500 |
| `0x68DC + n*0x408` | 0x68DC | 0x6CE4 | 0x70EC | 0x74F4 | 0x78FC | 0x7D04 | 0x810C | 0x8514 | 0x891C | 0x8D24 |
| exact `round(f * 10.32444)` | 0x68DC | 0x6CE4 | 0x70EC | 0x74F5 | 0x78FD | 0x7D06 | 0x810E | 0x8517 | 0x891F | 0x8D28 |

The step table is arithmetic over the S0001 formula; the "exact" row is the vendor formula. They differ by up to 4 counts (0.4 Hz) at 3500 Hz. [S0001 driver/bk4819.c#L399-L406], [S0463 p.9] INFER

## Variants

| Topic | Variant | Sources |
|---|---|---|
| Step set | S0001/S0005/S0246: 10 steps, 100 Hz apart (`0x68DC + n*1032`, n counted from 0); S0002: `2600 + 50*(index-1)` Hz up to 12000 Hz, word via a rounding helper; RT-890: `0x68DC | (n * 1032)` with n >= 1 (bitwise OR) and REG_31[1] set/cleared by n | [S0001 driver/bk4819.c#L399-L406], [S0005 App/driver/bk4829.c#L917-L923], [S0002 driver/bk4819.c#L752-L768], [S0225 driver/bk4819.c#L379-L392] |
| REG_31 handling | read-modify-write everywhere except nicFW (writes VOX/expander bits as a whole and has no scrambler setting) | [S0235 nicfw/bk4819/bk4819.c#L206-L224] SINGLE |
| TX deviation | RT-890 firmware subtracts 200 from REG_40's deviation while scrambling | [S0225 driver/bk4819.c#L573-L580] SINGLE |
| FSK scrambler | A separate bit, REG_59[13], whitens FSK data; unrelated to voice scrambling | [S0466 p.21] DS |
| BK4829 | REG_31[1] and REG_71 unchanged in the BK4829 register table | [S0486 p.15], [S0486 p.35] DS |

## Open questions

- Behaviour for inversion frequencies outside 2.6-3.5 kHz (S0002 allows up to 12 kHz; no measurement cited).
- Whether TX and RX scrambling can be enabled independently (single bit; stock toggles it per mode in software).

See also (source conflicts): [C062](../../conflicts.md#c062) Scrambler register recipe on RT-950 Pro (S0096).
