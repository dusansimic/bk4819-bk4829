# Sequences: voice scrambler

Feature background: [../features/scrambler.md](../features/scrambler.md).

Derivation: enable = read REG_31, set bit 1, write; then REG_71 = `0x68DC + n * 0x408` (K5 stock, n = 0 -> 2600 Hz, n = 9 -> 3500 Hz).

```yaml golden
- name: scrambler_enable_step0_2600Hz
  op: scrambler_enable
  args: {step: 0}
  writes:
    - [0x31, 0x0002]
    - [0x71, 0x68DC]
  reads:
    - [0x31, 0x0000]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L399-L406", "S0005 App/driver/bk4829.c#L917-L923", "S0246 README.md#L15-L16"]

- name: scrambler_enable_step9_3500Hz
  op: scrambler_enable
  args: {step: 9}
  writes:
    - [0x31, 0x0002]
    - [0x71, 0x8D24]
  reads:
    - [0x31, 0x0000]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L399-L406", "S0246 README.md#L15-L16"]
```

Derivation: vendor reference enable uses the register default 3300 Hz word (3300 * 10.32444 = 34071 = 0x8517); bits other than bit 1 of REG_31 are preserved
(here a compander bit, bit 3, is set in the mock read).

```yaml golden
- name: scrambler_enable_3300Hz_vendor
  op: scrambler_enable_hz
  args: {hz: 3300}
  writes:
    - [0x31, 0x000A]
    - [0x71, 0x8517]
  reads:
    - [0x31, 0x0008]
  result: null
  order_matters: true
  confidence: DS
  sources: ["S0086 src/bk_driver.c#L188-L196", "S0463 p.8"]

- name: scrambler_disable
  op: scrambler_disable
  args: {}
  writes:
    - [0x31, 0x0008]
  reads:
    - [0x31, 0x000A]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L391-L397", "S0086 src/bk_driver.c#L198-L203"]

- name: scrambler_word_3300Hz
  op: scrambler_word
  args: {hz: 3300}
  writes: []
  reads: []
  result: 0x8517
  order_matters: false
  confidence: DS
  sources: ["S0463 p.8", "S0466 p.25-26"]
```
