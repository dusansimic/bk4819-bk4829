# Sequences: CDCSS (DCS)

Feature background: [../features/cdcss.md](../features/cdcss.md).

## Code word

Derivation: 023 (octal) -> data 0x013; with the fixed `100` marker `d = 0x813`; (23,12) Golay parity (K5 stock LFSR form or generator 0xC75) gives word 0x763813;
the vendor reference example states the same two halves (low 0x813, high 0x763). Inverted code: word XOR 0x7FFFFF = 0x09C7EC.

```yaml golden
- name: dcs_codeword_023_normal
  op: dcs_codeword
  args: {code_octal: "023", inverted: false}
  writes: []
  reads: []
  result: 0x763813
  order_matters: false
  confidence: MULTI
  sources: ["S0001 dcs.c#L66-L91", "S0086 src/bk_driver.c#L149-L157", "S0235 nicfw/bk4819/subtone.c#L1-L18", "S0084 drivers/bk4829/src/lib.rs#L284-L300"]

- name: dcs_codeword_023_inverted
  op: dcs_codeword
  args: {code_octal: "023", inverted: true}
  writes: []
  reads: []
  result: 0x09C7EC
  order_matters: false
  confidence: MULTI
  sources: ["S0001 dcs.c#L81-L91", "S0235 nicfw/bk4819/subtone.c#L1-L18"]
```

## TX / RX programming

Derivation: REG_51 = enable | CDCSS mode | 23-bit | auto bandwidth on | level 51 (0x33) = 0x8033 (stock); REG_07 = 134.4 Hz x 20.64888 = 2775 = 0x0AD7;
REG_08 low half first (`0x0000 | low12`), then high half (`0x8000 | high12`). For 023N: low = 0x813, high = 0x763 -> 0x8763. For 023I: low = 0x7EC, high = 0x09C -> 0x809C.
(BK4829 firmware differs in the REG_51 polarity bit; see the BK4829 diff pages.)

```yaml golden
- name: dcs_setup_023N
  op: dcs_setup
  args: {code_octal: "023", inverted: false, level: 0x33}
  writes:
    - [0x51, 0x8033]
    - [0x07, 0x0AD7]
    - [0x08, 0x0813]
    - [0x08, 0x8763]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L211-L239", "S0086 src/bk_driver.c#L149-L157", "S0002 driver/bk4819.c#L1463-L1505"]

- name: dcs_setup_023I
  op: dcs_setup
  args: {code_octal: "023", inverted: true, level: 0x33}
  writes:
    - [0x51, 0x8033]
    - [0x07, 0x0AD7]
    - [0x08, 0x07EC]
    - [0x08, 0x809C]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L211-L239", "S0001 dcs.c#L81-L91"]
```

Derivation: RX interrupt mask for a DCS channel = tail 0x0400 + CDCSS found 0x0200 + CDCSS lost 0x0100 + squelch 0x000C = 0x070C.

```yaml golden
- name: dcs_rx_interrupt_mask
  op: set_interrupt_mask_dcs_rx
  args: {vox: false, dtmf: false}
  writes:
    - [0x3F, 0x070C]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 radio.c#L545-L554", "S0001 radio.c#L612"]
```

## 134.4 Hz tail (CDCSS channel)

Derivation: REG_52 = 0x028F | 0x8000 (tail mode 00) = 0x828F; stock then rewrites REG_51 = 0x804A (CDCSS mode, level 74).

```yaml golden
- name: dcs_tail_tx_134_4Hz
  op: dcs_tail_tx
  args: {level: 0x4A}
  writes:
    - [0x52, 0x828F]
    - [0x51, 0x804A]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L708-L733", "S0086 src/bk_driver.c#L252-L267"]
```

## RX status and scan readback

Derivation: the K5 handler reads `(REG_0C >> 14) & 3` when CDCSS is lost (1 = positive code, 2 = negative code); the scan result is `(REG_69[11:0] << 12) | REG_6A[11:0]` when REG_69[15] = 0.
A transmitted 023N word 0x763813 reads back as REG_69 = 0x0763, REG_6A = 0x0813 (REG_69[15] = 0 found, [14] = 0 -> 23-bit).

```yaml golden
- name: dcs_scan_read_023N
  op: dcs_scan_result
  args: {}
  writes: []
  reads:
    - [0x69, 0x0763]
    - [0x6A, 0x0813]
  result: {word: 0x763813, bits24: false, code_octal: "023"}
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L761-L779", "S0001 dcs.c#L93-L119", "S0086 src/bk4819_ll.c#L180-L210", "S0466 p.22"]

- name: dcs_scan_not_found
  op: dcs_scan_result
  args: {}
  writes: []
  reads:
    - [0x69, 0x8000]
  result: null
  order_matters: true
  confidence: DS
  sources: ["S0466 p.22"]

- name: dcs_rx_polarity_positive
  op: dcs_rx_polarity
  args: {}
  writes: []
  reads:
    - [0x0C, 0x4000]
  result: positive
  order_matters: true
  confidence: DS
  sources: ["S0466 p.6", "S0001 driver/bk4819.c#L823-L826"]
```

See also (source conflicts): [C015](../../conflicts.md#c015) REG_07 slot for the CDCSS 134.4 Hz baud word; [C048](../../conflicts.md#c048) REG_51[13] DCS transmit polarity.
