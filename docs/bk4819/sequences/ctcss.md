# Sequences: CTCSS

Register-write sequences for CTCSS transmit, receive, tail and scan readback. Feature background: [../features/ctcss.md](../features/ctcss.md).
Frequencies are given in 0.1 Hz units (`dhz`, 88.5 Hz = 885). Conversions used: `word = (dhz * 2065) / 1000` (integer truncation, K5 stock form) = 1827 = 0x0723 for 88.5 Hz;
this agrees with the documented formula `f * 20.64888` (1827.4) and with the rounding forms. Writes marked "stock level" use the K5 stock sub-tone level 74 (`0x4A`); other boards use calibration values.

## TX tone

Derivation: REG_51 = enable (bit 15) | CTCSS mode (bit 12) | level 0x4A = 0x904A; REG_07 = CTC1 word. Written in that order by the stock-derived firmware (`SetCTCSSFrequency`).

```yaml golden
- name: ctcss_tx_setup_88_5Hz
  op: ctcss_tx_setup
  args: {dhz: 885, level: 0x4A}
  writes:
    - [0x51, 0x904A]
    - [0x07, 0x0723]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L241-L266", "S0086 src/bk_driver.c#L137-L141", "S0235 nicfw/bk4819/subtone.c#L40-L57"]
```

## RX detection

Derivation: stock RX programs CTC1 like TX (`0x904A`, word 0x0723) and then the 55 Hz tail detector: REG_07 = (1 << 13) | 462 = 0x21CE (462 = round(25391/55)).
Ferrite's BK4829 stock capture uses 461 (0x21CD); see conflicts.

```yaml golden
- name: ctcss_rx_setup_88_5Hz
  op: ctcss_rx_setup
  args: {dhz: 885, level: 0x4A}
  writes:
    - [0x51, 0x904A]
    - [0x07, 0x0723]
    - [0x07, 0x21CE]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 radio.c#L553-L558", "S0001 driver/bk4819.c#L241-L272"]
```

Derivation: channel with no sub-tone: stock sets CTC1 to 67.0 Hz (670 -> 670*2065/1000 = 1383 = 0x0567, which is also nicFW's measured raw REG_68 value for 67.0 Hz)
and the tail detector, enabling only the tail and squelch interrupts.

```yaml golden
- name: ctcss_rx_setup_no_tone_tail_only
  op: ctcss_rx_setup_no_tone
  args: {level: 0x4A}
  writes:
    - [0x51, 0x904A]
    - [0x07, 0x0567]
    - [0x07, 0x21CE]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 radio.c#L566-L574", "S0002 radio.c#L866-L873"]
```

Derivation: interrupt mask for a CTCSS channel = tail (bit 10, 0x0400) + CTCSS found (0x0080) + CTCSS lost (0x0040) + squelch found (0x0008) + squelch lost (0x0004) = 0x04CC.

```yaml golden
- name: ctcss_rx_interrupt_mask
  op: set_interrupt_mask_ctcss_rx
  args: {vox: false, dtmf: false}
  writes:
    - [0x3F, 0x04CC]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 radio.c#L556-L565", "S0001 radio.c#L612"]
```

Derivation: NOAA 1050 Hz detection: REG_51 bit 10 set (0x944A), CTC1 word for 262.5 Hz: 2625 * 2065 / 1000 = 5420 = 0x152C.

```yaml golden
- name: ctcss_1050hz_detect_setup
  op: ctcss_rx_setup
  args: {dhz: 2625, level: 0x4A, mode_1050: true}
  writes:
    - [0x51, 0x944A]
    - [0x07, 0x152C]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 driver/bk4819.c#L241-L266", "S0001 radio.c#L583-L591", "S0463 p.13"]
```

## Tail elimination

Derivation: `GenTail(CTC55)` writes REG_07 = 55 Hz x 20.64888 = 1135 = 0x046F, then the CTCSS config is rewritten (0x904A), as in stock `EnableCTCSS`.

```yaml golden
- name: ctcss_tail_tx_55Hz
  op: ctcss_tail_tx
  args: {kind: tone55, level: 0x4A}
  writes:
    - [0x07, 0x046F]
    - [0x51, 0x904A]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L708-L739", "S0086 src/bk_driver.c#L252-L261", "S0225 driver/bk4819.c#L542-L558"]
```

Derivation: phase-shift tails set REG_52 = 0x028F | 0x8000 | (mode << 13): 120 deg -> 0xA28F, 180 deg -> 0xC28F, 240 deg -> 0xE28F (vendor `REG_52 | 5/6/7 << 13`).

```yaml golden
- name: ctcss_tail_tx_phase_180
  op: ctcss_tail_tx
  args: {kind: phase_shift, degrees: 180}
  writes:
    - [0x52, 0xC28F]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L708-L727", "S0086 src/bk_driver.c#L252-L282"]
```

```yaml golden
- name: ctcss_tail_tx_phase_120
  op: ctcss_tail_tx
  args: {kind: phase_shift, degrees: 120}
  writes:
    - [0x52, 0xA28F]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L708-L727", "S0086 src/bk_driver.c#L252-L282"]

- name: ctcss_tail_tx_phase_240
  op: ctcss_tail_tx
  args: {kind: phase_shift, degrees: 240}
  writes:
    - [0x52, 0xE28F]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L708-L727", "S0086 src/bk_driver.c#L252-L282"]
```

Derivation: at each TX start the stock firmware rewrites REG_52 to its base value so no tail request is left over (vendor comment: "set bit 15 = 0 to clear ctcss/cdcss tail").

```yaml golden
- name: tail_state_clear_at_tx_start
  op: tail_clear
  args: {}
  writes:
    - [0x52, 0x028F]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L532-L538", "S0086 src/bk_driver.c#L384-L390", "S0225 driver/bk4819.c#L590-L599"]

- name: subtone_disable
  op: subtone_disable
  args: {}
  writes:
    - [0x51, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L540-L543", "S0086 src/bk_driver.c#L159-L162"]
```

## Scan readback

Derivation: scan arming writes REG_51 = 0x0300 (CDCSS mode, auto-bandwidth bits 9:8 = 1, TX off); the caller tunes and turns RX on separately.

```yaml golden
- name: subtone_scan_arm
  op: subtone_scan_arm
  args: {}
  writes:
    - [0x51, 0x0300]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L791-L805", "S0225 driver/bk4819.c#L614-L618", "S0070 docs/bk4819-regwrites.md#L203"]
```

Derivation: REG_68 = 0x0723 (1827 counts; nicFW's measured raw value for 88.5 Hz): 1827 / 20.64888 = 88.48 Hz; snapping to the nearest standard tone gives 88.5 Hz (885). The K5 formula `counts * 4843 / 10000` gives 884 before snapping.
REG_68[15] = 1 means busy / nothing found (result null).

```yaml golden
- name: ctcss_scan_read_88_5Hz
  op: ctcss_scan_result
  args: {snap_to_standard: true}
  writes: []
  reads:
    - [0x68, 0x0723]
  result: {dhz: 885}
  order_matters: true
  confidence: MULTI
  sources: ["S0235 nicfw/bk4819/subtone.h#L25-L30", "S0001 driver/bk4819.c#L761-L779", "S0466 p.22"]

- name: ctcss_scan_not_found
  op: ctcss_scan_result
  args: {snap_to_standard: true}
  writes: []
  reads:
    - [0x68, 0x8000]
  result: null
  order_matters: true
  confidence: DS
  sources: ["S0466 p.22"]
```

See also (source conflicts): [C016](../../conflicts.md#c016) 55 Hz tail words (REG_07 detect, TX tail, CTC2 coexistence); [C039](../../conflicts.md#c039) CTC1 word and tone-generator word rounding.
