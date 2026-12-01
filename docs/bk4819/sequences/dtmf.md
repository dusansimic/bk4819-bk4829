# Sequences: DTMF

Feature background: [../features/dtmf.md](../features/dtmf.md). Tone words use `round(f * 10.32444)`.

## Tone words

Derivation: row 770 Hz -> 0x1F0E, column 1336 Hz -> 0x35E1 for digit 5 (vendor constants FREQ_770, FREQ_1336); `*` = 941/1209 = 0x25F3/0x30C2; `#` = 941/1477 = 0x25F3/0x3B91.
Tone1 (REG_71) carries the row, Tone2 (REG_72) the column.

```yaml golden
- name: dtmf_tone_words_5
  op: dtmf_set_symbol
  args: {symbol: "5"}
  writes:
    - [0x71, 0x1F0E]
    - [0x72, 0x35E1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L600-L668", "S0086 src/bk_dtmf.c#L74-L77", "S0086 inc/bk_include.h#L115-L122"]

- name: dtmf_tone_words_star
  op: dtmf_set_symbol
  args: {symbol: "*"}
  writes:
    - [0x71, 0x25F3]
    - [0x72, 0x30C2]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L600-L668", "S0086 src/bk_dtmf.c#L119-L122"]

- name: dtmf_tone_words_hash
  op: dtmf_set_symbol
  args: {symbol: "#"}
  writes:
    - [0x71, 0x25F3]
    - [0x72, 0x3B91]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L600-L668", "S0086 src/bk_dtmf.c#L124-L127"]
```

## Transmit one digit (K5 stock order)

Derivation: `PlayDTMFEx(loopback=false, '5')` = enable decoder config (REG_21 0x06D8, REG_24 0x8C7E), TX mute (REG_50 0xBB20), AF route mute (REG_47 0x6040),
tones enabled with gain 83 each (REG_70 0xD3D3), TX path with tone source (REG_30 0xC3FA), 50 ms wait, digit words, unmute (REG_50 0x3B20).

```yaml golden
- name: dtmf_play_digit_5_k5
  op: dtmf_play_digit
  args: {symbol: "5", loopback: false, gain: 83}
  writes:
    - [0x21, 0x06D8]
    - [0x24, 0x8C7E]
    - [0x50, 0xBB20]
    - [0x47, 0x6040]
    - [0x70, 0xD3D3]
    - [0x30, 0xC3FA]
    - [0x71, 0x1F0E]
    - [0x72, 0x35E1]
    - [0x50, 0x3B20]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 driver/bk4819.c#L952-L964", "S0001 driver/bk4819.c#L421-L432", "S0001 driver/bk4819.c#L584-L598"]
```

Derivation: end of DTMF (`ExitDTMF_TX(false)`): TX mute, AF mute, tones off, decoder disable (REG_24 = 0), voice TX path (REG_30 0xC1FE), unmute.

```yaml golden
- name: dtmf_tx_end_k5
  op: dtmf_tx_end
  args: {}
  writes:
    - [0x50, 0xBB20]
    - [0x47, 0x6040]
    - [0x70, 0x0000]
    - [0x24, 0x0000]
    - [0x30, 0xC1FE]
    - [0x50, 0x3B20]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 driver/bk4819.c#L572-L582", "S0086 src/bk_dtmf.c#L134-L138"]
```

## Receive

Derivation: coefficient table written at init: `REG_09 = (n << 12) | c[n]` for n = 0..15 with c = 6F 6B 67 62 50 47 3A 2C 41 37 25 17 E4 CB B5 9F.

```yaml golden
- name: dtmf_rx_coefficients_init
  op: dtmf_load_coefficients
  args: {}
  writes:
    - [0x09, 0x006F]
    - [0x09, 0x106B]
    - [0x09, 0x2067]
    - [0x09, 0x3062]
    - [0x09, 0x4050]
    - [0x09, 0x5047]
    - [0x09, 0x603A]
    - [0x09, 0x702C]
    - [0x09, 0x8041]
    - [0x09, 0x9037]
    - [0x09, 0xA025]
    - [0x09, 0xB017]
    - [0x09, 0xC0E4]
    - [0x09, 0xD0CB]
    - [0x09, 0xE0B5]
    - [0x09, 0xF09F]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0086 src/bk_dtmf.c#L11-L26", "S0001 driver/bk4819.c#L47-L62", "S0070 docs/bk4819-regwrites.md#L32-L49", "S0084 drivers/bk4829/src/lib.rs#L138-L141"]
```

Derivation: enable decoder: REG_21 0x06D8; REG_24 = 0x8000 | (24 << 7) | 0x40 | 0x20 (enable) | 0x10 (DTMF) | 14 = 0x8C7E (vendor threshold 24 -> `0x807E | 24 << 7`).

```yaml golden
- name: dtmf_rx_enable
  op: dtmf_rx_enable
  args: {threshold: 24, max_symbols: 14}
  writes:
    - [0x21, 0x06D8]
    - [0x24, 0x8C7E]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0086 src/bk_dtmf.c#L28-L29", "S0001 driver/bk4819.c#L421-L432"]

- name: dtmf_rx_disable
  op: dtmf_rx_disable
  args: {}
  writes:
    - [0x24, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0086 src/bk_dtmf.c#L32-L35", "S0001 driver/bk4819.c#L416-L419"]
```

Derivation: decoded symbol = REG_0B[11:8]; 0-9 digits, 10-13 = A-D, 14 = `*`, 15 = `#`.

```yaml golden
- name: dtmf_rx_decode_5
  op: dtmf_rx_symbol
  args: {}
  writes: []
  reads:
    - [0x0B, 0x0500]
  result: "5"
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L818-L821", "S0001 app/dtmf.c#L112-L134", "S0086 src/bk_dtmf.c#L172"]

- name: dtmf_rx_decode_star
  op: dtmf_rx_symbol
  args: {}
  writes: []
  reads:
    - [0x0B, 0x0E00]
  result: "*"
  order_matters: true
  confidence: MULTI
  sources: ["S0001 app/dtmf.c#L112-L134", "S0086 inc/bk_include.h#L124"]
```

See also (source conflicts): [C041](../../conflicts.md#c041) DTMF decoder threshold and symbol count (REG_24).
