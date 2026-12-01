# Sequences: tone generator, roger beep, 5-tone

Feature background: [../features/tones-selcall.md](../features/tones-selcall.md).

## Tone words

Derivation: `word = round(f_Hz * 10.32444)` for a 26 MHz crystal. 1000 Hz = 10324.44 -> 10324 = 0x2854, which is also the REG_72 reset value; 1200 Hz = 12389.3 -> 0x3065;
2400 Hz = 24778.7 -> 0x60CB; 3300 Hz = 34070.65 -> 34071 = 0x8517, the REG_71 reset value.

```yaml golden
- name: tone_word_1000Hz
  op: tone_word
  args: {hz: 1000}
  writes: []
  reads: []
  result: 0x2854
  order_matters: false
  confidence: DS
  sources: ["S0463 p.16", "S0466 p.25-26"]

- name: tone_word_1200Hz
  op: tone_word
  args: {hz: 1200}
  writes: []
  reads: []
  result: 0x3065
  order_matters: false
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L495-L503", "S0086 inc/bk_include.h#L96", "S0539 app/messenger.c#L595-L598"]

- name: tone_word_2400Hz
  op: tone_word
  args: {hz: 2400}
  writes: []
  reads: []
  result: 0x60CB
  order_matters: false
  confidence: SINGLE
  sources: ["S0438"]

- name: tone_word_3300Hz
  op: tone_word
  args: {hz: 3300}
  writes: []
  reads: []
  result: 0x8517
  order_matters: false
  confidence: DS
  sources: ["S0463 p.8", "S0466 p.25-26"]
```

## TX mute

```yaml golden
- name: tx_audio_mute
  op: tx_audio_mute
  args: {mute: true}
  writes:
    - [0x50, 0xBB20]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L462-L470", "S0086 inc/bk_include.h#L89", "S0086 src/bk_driver.c#L177-L185"]

- name: tx_audio_unmute
  op: tx_audio_mute
  args: {mute: false}
  writes:
    - [0x50, 0x3B20]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L462-L470", "S0086 inc/bk_include.h#L89", "S0086 src/bk_driver.c#L177-L185"]
```

## Single tone on air (K5 stock `TransmitTone`, no local loopback)

Derivation: mute (0xBB20), Tone1 enabled with gain 96 (0x8000 | 96 << 8 = 0xE000), REG_71 = tone word (1000 Hz: 0x2854), AF route mute (0x6040), TX path with tone source (0xC3FA),
50 ms wait, unmute (0x3B20).

```yaml golden
- name: tx_single_tone_1000Hz_k5
  op: tx_single_tone
  args: {hz: 1000, gain: 96, loopback: false}
  writes:
    - [0x50, 0xBB20]
    - [0x70, 0xE000]
    - [0x71, 0x2854]
    - [0x47, 0x6040]
    - [0x30, 0xC3FA]
    - [0x50, 0x3B20]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 driver/bk4819.c#L691-L706", "S0001 driver/bk4819.c#L584-L598"]
```

## Roger beep (K5 stock)

Derivation: lead-in with the generator muted, 500 Hz (0x142A) for 80 ms, 700 Hz (0x1C3B) for 80 ms, then tones off and the voice TX path restored.

```yaml golden
- name: roger_beep_k5
  op: roger_beep
  args: {tone1_hz: 500, tone2_hz: 700, ms_each: 80}
  writes:
    - [0x50, 0xBB20]
    - [0x47, 0x6040]
    - [0x70, 0xE000]
    - [0x30, 0xC3FA]
    - [0x71, 0x142A]
    - [0x50, 0x3B20]
    - [0x50, 0xBB20]
    - [0x71, 0x1C3B]
    - [0x50, 0x3B20]
    - [0x50, 0xBB20]
    - [0x70, 0x0000]
    - [0x30, 0xC1FE]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 driver/bk4819.c#L890-L907"]
```

## 5-tone / SelCall (vendor reference)

Derivation: symbol 0 = 600 Hz -> 6194.7 -> 6195 = 0x1833; symbol 1 = 741 Hz -> 7650 = 0x1DE2; symbol E = 495 Hz -> 5111 = 0x13F7 (vendor table).

```yaml golden
- name: five_tone_symbol_word_0
  op: five_tone_word
  args: {symbol: 0}
  writes: []
  reads: []
  result: 0x1833
  order_matters: false
  confidence: SINGLE
  sources: ["S0086 src/bk_5tone.c#L38-L55"]

- name: five_tone_symbol_word_E
  op: five_tone_word
  args: {symbol: 14}
  writes: []
  reads: []
  result: 0x13F7
  order_matters: false
  confidence: SINGLE
  sources: ["S0086 src/bk_5tone.c#L38-L55"]
```

Derivation: vendor `RF_5toneTransmit` for symbols 0 then 1: AF route beep (REG_47 = 0x6040 | 3 << 8 = 0x6340), Tone1 enabled (REG_70 = 0xE000), mute, `RF_Txon_Beep`
(REG_37 = 0x1D00 | 0xF, REG_52 base 0x028F, REG_30 = 0 then 0xC3FA), 50 ms, per symbol REG_71 and unmute (50 ms each), then mute, 50 ms, idle (REG_30 = 0), AF route open (0x6140), unmute, tones off.

```yaml golden
- name: five_tone_tx_symbols_0_1_vendor
  op: five_tone_tx
  args: {symbols: [0, 1], tone_ms: 50}
  writes:
    - [0x47, 0x6340]
    - [0x70, 0xE000]
    - [0x50, 0xBB20]
    - [0x37, 0x1D0F]
    - [0x52, 0x028F]
    - [0x30, 0x0000]
    - [0x30, 0xC3FA]
    - [0x71, 0x1833]
    - [0x50, 0x3B20]
    - [0x71, 0x1DE2]
    - [0x50, 0x3B20]
    - [0x50, 0xBB20]
    - [0x30, 0x0000]
    - [0x47, 0x6140]
    - [0x50, 0x3B20]
    - [0x70, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0086 src/bk_5tone.c#L36-L76", "S0086 src/bk_driver.c#L164-L186", "S0086 src/bk_driver.c#L375-L382", "S0086 inc/bk_include.h#L82-L90"]
```

Derivation: 5-tone receive enable: fifteen coefficients `REG_09 = (n << 12) | c[n]`, c = 74 6E 66 5C 53 49 3E 30 24 18 FB E2 0B EF 77; REG_21 = 0x06FD;
REG_24 = 0x802E | (24 << 7) = 0x8C2E (SelCall mode, bit 4 = 0).

```yaml golden
- name: five_tone_rx_enable_vendor
  op: five_tone_rx_enable
  args: {threshold: 24}
  writes:
    - [0x09, 0x0074]
    - [0x09, 0x106E]
    - [0x09, 0x2066]
    - [0x09, 0x305C]
    - [0x09, 0x4053]
    - [0x09, 0x5049]
    - [0x09, 0x603E]
    - [0x09, 0x7030]
    - [0x09, 0x8024]
    - [0x09, 0x9018]
    - [0x09, 0xA0FB]
    - [0x09, 0xB0E2]
    - [0x09, 0xC00B]
    - [0x09, 0xD0EF]
    - [0x09, 0xE077]
    - [0x21, 0x06FD]
    - [0x24, 0x8C2E]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0086 src/bk_5tone.c#L6-L29"]
```

See also (source conflicts): [C039](../../conflicts.md#c039) CTC1 word and tone-generator word rounding.
