---
reg: 0x07
chip: bk4819
name: CTCSS/CDCSS frequency control word
access: RW
reset: unknown
documented_by_vendor: true
---

# REG_07: CTCSS / CDCSS frequency control word

One register, three roles selected by bits 15:13: CTC1 (main CTCSS tone, used for both RX detection and TX generation), CTC2 (second detector, used for the ~55 Hz tail) and the CDCSS baud-rate word (134.4 Hz). The 13-bit control word depends on the crystal. [S0466 p.4] [S0463 p.13]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:13 | MODE | RW | - | 0 = CTC1, 1 = CTC2 (tail 55 Hz RX detection), 2 = CDCSS 134.4 Hz baud word | DS | [S0466 p.4-5], [S0463 p.13] |
| 12:0 | FREQ_WORD | RW | - | mode 0: freq(Hz) x 20.64888 (13/26 MHz XTAL) or x 20.97152 (12.8/19.2/25.6/38.4 MHz XTAL); mode 1: 25391 / freq(Hz) (13/26 MHz) or 25000 / freq(Hz) (others), freq must be < 100 Hz; mode 2: 134.4 x the mode-0 factor | DS | [S0466 p.4-5], [S0463 p.13] |

Reset value: not listed in V1.1 ("-"). The V3 documents say the mode is selected by bit 13 (typo) in the 2020 list and by bits 15:13 in the 2021 list. [S0454 p.1] [S0471 p.3]

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (freq_in_0.1Hz x 2065) / 1000 | CTCSS tone for 26 MHz crystal (2.065 = rounded 20.64888 / 10) | MULTI | [S0001 driver/bk4819.c#L263-L265], [S0125 fw/bk4819.c#L234], [S0108 Drivers/BK4819/bk4819.c#L303] |
| ((freq_0.1Hz x 206488) + 50000) / 100000 | same, rounded (OneOfEleven and later forks) | SINGLE | [S0002 driver/bk4819.c#L1389] |
| 0x0AD7 (2775) mode 0 | CDCSS baud word: 134.4 Hz x 20.64888 = 2775 | MULTI | [S0001 driver/bk4819.c#L231-L234], [S0086 src/bk_driver.c#L153], [S0070 docs/bk4819.md#L216], [S0195 drivers/bk4819.c#L497] |
| (1<<13) \| 462 = 0x21CE | 55 Hz tail detector: 25391 / 55 = 461.6 -> 462 | SINGLE | [S0001 driver/bk4819.c#L268-L272], [S0086 src/bk_driver.c#L143-L147] |
| 0x046F (1135 = 55 Hz x 20.64888), mode 0 | 55 Hz tail tone to generate at the end of TX (or 55 Hz CTC1) | MULTI | [S0001 driver/bk4819.c#L723-L725], [S0086 src/bk_driver.c#L256-L258], [S0225 driver/bk4819.c#L551] |
| 0x14E4 (259 Hz), 0x03A1 (45 Hz) | extra tail tones in the Beken reference code | SINGLE | [S0086 src/bk_driver.c#L259-L263] |
| 0x0471 then 0x21CD | stock RT-470X / Talkpod: dummy 55.1 Hz CTC1 word then CTC2 word, on channels without tone | SINGLE | [S0070 docs/bk4819.md#L201], [S0195 docs/stock-firmware.md#L79] |
| 0x050B | 62.5 Hz tail tone, RT-470X stock | SINGLE | [S0070 docs/bk4819.md#L224] |
| 2625 words x 2.065 | 1050 Hz detection mode: word 2625 (= 262.5 Hz in 0.1 Hz units) is passed to the CTCSS routine, which also sets REG_51 bit 10 | SINGLE | [S0001 driver/bk4819.c#L245-L252] |

## Notes

- The register is also used as the CDCSS baud-rate source: DualTachyon, the Beken reference code and the RT-470X stock firmware all write 0x0AD7 with MODE = 0 (CTC1) when a CDCSS code is set, while the vendor table describes a dedicated MODE = 2 for the 134.4 Hz word. See [conflicts](../../conflicts.md#c015) (REG_07 CDCSS mode). CONFLICT
- A mode-1 copy 0x2AD7 of the CDCSS word is also written by the RT-470X stock firmware. [S0070 docs/bk4819.md#L217] SINGLE
- Tail-tone writes (CTC2/phase shift) interact with [REG_52](REG_52.md) and [REG_51](REG_51.md); those pages belong to another slice.
- Read-back of the scan result uses [REG_68](REG_68.md), not this register.
- agrif/uvk5-rust types this register as MODE[15:13] + WORD[12:0] with modes 0 = CTC1, 1 = CTC2 and 2 = CDCSS, and documents the same word formulas (x 20.64888 or x 20.97152 depending on crystal; 25391 or 25000 divided by the tone for CTC2). Independent lineage, agrees with the vendor table. Rust-side reset value 0x0000. [S0040 bk4819/src/registers.rs#L225-L278], [S0040 bk4819/src/registers.rs#L871-L877] MULTI
- Kezii/rQuansheng types the same layout, but its register file is generated from the vendor SVD/datasheet (its header says best effort, LLM-touched), so it is not independent evidence. [S0116 cross/rquansheng/src/bk4819/regs.rs#L601-L611] DS

See also (source conflicts): [C016](../../conflicts.md#c016) 55 Hz tail words (REG_07 detect, TX tail, CTC2 coexistence); [C039](../../conflicts.md#c039) CTC1 word and tone-generator word rounding.
