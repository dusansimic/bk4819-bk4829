# BK4829 CTCSS, DCS and tail sequences

Atomic sub-tone operations with golden vectors. Field meaning, formulas, the REG_51<13>
polarity finding and the REG_68 scale conflict are in [../features/ctcss.md](../features/ctcss.md).
All words use the 26 MHz crystal constants (CTC1 x20.64888, tone words x10.32444).

Common derivations used below:

- CTC1 word for 88.5 Hz (885 in 0.1 Hz): (885 x 2,064,888 + 500,000) / 1,000,000 = 1827 = 0x0723; the K1 formula (885 x 206,488 + 50,000) / 100,000 = 1827 gives the same word. [S0084 drivers/bk4829/src/lib.rs#L279-L282] [S0005 App/driver/bk4829.c#L534-L588]
- DCS code 023 (octal = 19 = 0x13): data = 0x800 | 0x13 = 0x813, 11 parity bits by the generator 0xC75 give codeword 0x763813 (three implementations computed it independently: Ferrite, RT-950 OEM 0.29 and the DualTachyon Golay routine); low 12 bits = 0x813, high 12 bits = 0x763, so REG_08 is written 0x0813 then 0x8763. The inverse word is 0x763813 xor 0x7FFFFF = 0x09C7EC, split 0x7EC / 0x09C (REG_08 = 0x07EC then 0x809C). [S0084 drivers/bk4829/src/lib.rs#L286-L302] [S0214 source/custom/voice_tx_registers.hpp#L27-L35] [S0005 App/dcs.c#L65-L84]
- CDCSS bit rate word 134.4 x 20.64888 = 2775 = 0x0AD7. [S0084 drivers/bk4829/src/lib.rs#L524-L530] SINGLE

## 1. CTCSS receive and transmit

```yaml golden
- name: ctcss_rx_88_5_ferrite
  op: ctcss_rx
  args: {variant: ferrite, dhz: 885}
  writes:
    - [0x51, 0x104A]
    - [0x07, 0x0723]
    - [0x52, 0x0292]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L507-L513"]
- name: ctcss_rx_88_5_k1
  op: ctcss_rx
  args: {variant: k1, dhz: 885}
  writes:
    - [0x51, 0x9040]
    - [0x07, 0x0723]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L534-L588", "S0095 v7/board/bk4829.c#L586-L592"]
- name: ctcss_tx_config_88_5_rt950
  op: ctcss_tx_config
  args: {variant: rt950, dhz: 885, level: 0x40}
  writes:
    - [0x51, 0x9040]
    - [0x07, 0x0723]
    - [0x07, 0x21CD]
    - [0x52, 0x0292]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0214 source/custom/voice_tx_registers.hpp#L17-L25"]
- name: ctcss_tx_88_5_ferrite
  op: ctcss_tx
  args: {variant: ferrite, dhz: 885}
  writes:
    - [0x51, 0x104A]
    - [0x07, 0x0723]
    - [0x52, 0x0292]
    - [0x51, 0x904A]
  reads:
    - [0x51, 0x104A]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/tx.rs#L120-L125"]
```

Derivation: RT-950 stock level 0x40 is a mock factory byte (REG_51 = 0x9000 | level); the second REG_07 write sets mode 1 (CTC2, tail detector) with 25391 / 55 = 461 = 0x1CD. Ferrite's transmit variant reads REG_51 back and sets bit 15.

## 2. Tail detection (receive) and tail generation (transmit)

```yaml golden
- name: tail_detect_55hz_ferrite
  op: tail_detect
  args: {variant: ferrite}
  writes:
    - [0x07, 0x21CD]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L532-L534", "S0214 source/custom/voice_tx_registers.hpp#L24"]
- name: tail_detect_55hz_k1
  op: tail_detect
  args: {variant: k1_stock}
  writes:
    - [0x07, 0x21CE]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L590-L610", "S0046 openocd/fw_annotated.c#L1932", "S0095 v7/board/bk4829.c#L592"]
- name: tail_tx_55hz_tone
  op: tail_tx
  args: {variant: rt950, kind: tone55, dev: 0x40}
  writes:
    - [0x51, 0x9040]
    - [0x07, 0x0471]
    - [0x52, 0x0292]
  reads:
    - [0x52, 0x0292]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/tx.rs#L140-L146", "S0214 source/custom/voice_tx_registers.hpp#L81-L87"]
- name: tail_tx_ctcss_phase_180
  op: tail_tx
  args: {variant: ferrite, kind: shift, phase: 2}
  writes:
    - [0x52, 0xC292]
  reads:
    - [0x52, 0x0292]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/tx.rs#L147-L148"]
- name: tail_tx_dcs_134_4hz_k1
  op: tail_tx
  args: {variant: k1, kind: dcs_134}
  writes:
    - [0x52, 0x828F]
    - [0x51, 0x8040]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L1406-L1462", "S0001 driver/bk4819.c#L708-L713"]
- name: tail_tx_ctcss_55hz_k1
  op: tail_tx
  args: {variant: k1, kind: tone55}
  writes:
    - [0x07, 0x046F]
    - [0x51, 0x9040]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0005 App/driver/bk4829.c#L1455", "S0005 App/driver/bk4829.c#L1464-L1509"]
```

Derivation: K1 55 Hz tail detect word = 0x2000 | (253910 + 275) / 550 = 0x2000 | 462; Ferrite and RT-950 stock use
the floor 25391 / 55 = 461. Ferrite shift value = low 13 bits of the read REG_52 (0x0292) | 0x8000 | (phase << 13) = 0xC292 for 180 degrees (K1/K5 use the base 0x028F: 0xC28F).
The K1 DCS tail writes REG_52 = 0x828F | (0 << 13). Stock holds the carrier 400 ms with the tail active. [S0083 manual/16-tones.md#L74] SINGLE

## 3. DCS receive and transmit

```yaml golden
- name: dcs_023n_ferrite
  op: dcs_set
  args: {variant: ferrite, code_octal: "023", inverted: false}
  writes:
    - [0x51, 0xA033]
    - [0x07, 0x0AD7]
    - [0x08, 0x0813]
    - [0x08, 0x8763]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L216-L217", "S0084 drivers/bk4829/src/lib.rs#L519-L530", "S0214 source/custom/voice_tx_registers.hpp#L39-L44", "S0005 App/driver/bk4829.c#L449-L504"]
- name: dcs_023i_ferrite
  op: dcs_set
  args: {variant: ferrite, code_octal: "023", inverted: true}
  writes:
    - [0x51, 0x8033]
    - [0x07, 0x0AD7]
    - [0x08, 0x0813]
    - [0x08, 0x8763]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/tx.rs#L127-L138", "S0214 source/custom/voice_tx_registers.hpp#L39-L44"]
- name: dcs_023i_k1
  op: dcs_set
  args: {variant: k1, code_octal: "023", inverted: true}
  writes:
    - [0x51, 0xA033]
    - [0x07, 0x0AD7]
    - [0x08, 0x07EC]
    - [0x08, 0x809C]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0005 App/driver/bk4829.c#L449-L504", "S0005 App/dcs.c#L78-L84"]
- name: dcs_023n_k10pro
  op: dcs_set
  args: {variant: k10pro, code_octal: "023", inverted: false}
  writes:
    - [0x51, 0x8020]
    - [0x07, 0x0AD7]
    - [0x08, 0x07EC]
    - [0x08, 0x809C]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0095 v7/board/tx_board.c#L80-L104"]
```

Derivation: gain 51 (0x33) is Ferrite's and K1's detect/TX default; RT-950 stock substitutes the calibrated level (0xA000 | level, same for
level 51). On BK4829 bit 13 set sends the word as given, bit 13 clear sends its complement, so the three
forms D023N = (0xA033, normal word), D023I = (0x8033, normal word) = (0xA033, complemented word) and the K10 Pro form D023N = (0x8020, complemented word) are
equivalent on the air for those sources. K10 Pro uses gain 0x20. [S0083 manual/16-tones.md#L67] [S0095 v7/board/bk4829.c#L586-L606]

The K5 (BK4819) equivalent writes REG_51 = 0x8033 (bit 13 = 0) with the normal word for D023N, i.e. the polarity bit has the opposite sense;
do not reuse the BK4819 value on a BK4829. [S0001 driver/bk4819.c#L220-L229] SINGLE

## 4. Detect flags and scan decode

Detect flags (REG_0C): bit 10 CTC1 received, bit 11 CTC2 tail received, bits 13:12 tail phase, bit 14 DCS normal
code received, bit 15 DCS inverted code received. [S0486 p.7-8] DS

```yaml golden
- name: subtone_scan_start
  op: subtone_scan_on
  args: {variant: ferrite}
  writes:
    - [0x51, 0x0033]
    - [0x07, 0x0AD7]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L540-L545"]
- name: subtone_scan_decode_dcs
  op: subtone_scan_read
  args: {}
  writes: []
  reads:
    - [0x68, 0x8000]
    - [0x69, 0x0763]
    - [0x6A, 0x0813]
  result: {ctcss_dhz: null, dcs_word: 0x763813}
  order_matters: true
  confidence: DS
  sources: ["S0486 p.34", "S0084 drivers/bk4829/src/lib.rs#L546-L560"]
- name: subtone_scan_decode_ctcss_ferrite_scale
  op: subtone_scan_read
  args: {scale: ferrite_20_38}
  writes: []
  reads:
    - [0x68, 0x070B]
    - [0x69, 0x8000]
  result: {ctcss_dhz: 885, dcs_word: null}
  order_matters: true
  confidence: CONFLICT  # see ../../conflicts.md#c049
  sources: ["S0084 drivers/bk4829/src/lib.rs#L662-L674", "S0083 manual/22-tone-search-counter.md#L31"]
- name: subtone_scan_decode_ctcss_vendor_scale
  op: subtone_scan_read
  args: {scale: vendor_20_64888}
  writes: []
  reads:
    - [0x68, 0x0723]
    - [0x69, 0x8000]
  result: {ctcss_dhz: 885, dcs_word: null}
  order_matters: true
  confidence: CONFLICT  # see ../../conflicts.md#c049
  sources: ["S0486 p.34", "S0005 App/driver/bk4829.c#L1573"]
```

Derivation: DCS result = (0x0763 << 12) | 0x0813 = 0x763813. Ferrite scale: count 0x070B = 1803; (1803 x 10,000 + 10,190) / 20,380 = 885; the radio read 88.5 Hz as 87.3 Hz at the vendor scale,
1803 / 20.64888 = 87.3 Hz. Vendor scale: count 0x0723 = 1827; 1827 / 20.64888 = 88.48 Hz, rounded to 885 tenths. The K5/K1 integer
form (count x 4843 / 10000) truncates 1827 to 884. The register read order in Ferrite is REG_68, then REG_69 (and REG_6A only if REG_69 bit 15 is 0). Which scale a given board needs is unresolved (conflict C1 in conflicts.md).

See also (source conflicts): [C016](../../conflicts.md#c016) 55 Hz tail words (REG_07 detect, TX tail, CTC2 coexistence).
