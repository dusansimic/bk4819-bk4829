# BK4819 sequences: set frequency, reset, power states

Golden vectors for the frequency word and the power/reset sequences. Background and per-implementation variants:
[frequency-synthesis](../../common/frequency-synthesis.md), [power-and-reset](../../common/power-and-reset.md),
[serial-bus](../../common/serial-bus.md). BK4829 counterpart: [bk4829/sequences/set-frequency.md](../../bk4829/sequences/set-frequency.md).

## Summary

- `set_frequency(hz)` writes two registers: `REG_38 = (hz/10) & 0xFFFF` then `REG_39 = (hz/10) >> 16` (10 Hz units). [S0463 p.28] (DS)
- Derivation used for every frequency vector below: `word = hz / 10`; `lo = word mod 65536`; `hi = word div 65536`. The first vector is the datasheet's own
  example (409.75 MHz -> 0x0271 / 0x3A98); the others are computed with the same formula and agree with what
  [S0001], [S0086], [S0070] and [S0225] write for the same word (they take 10 Hz units directly).
- Write order low-then-high is used by most implementations; two (nicFW890, nicAI950) write high first. The golden lists low-then-high with
  `order_matters: false` because both orders work on hardware when a REG_30 retrigger follows. [S0235 nicfw/bk4819/bk4819.c#L131-L138] (SINGLE)
- Rounding is outside the word format: vectors use multiples of 10 Hz only.
- Frequencies listed as range edges are computed values, **not** statements that the chip tunes there: BK4819 coverage claims differ (see
  [frequency-synthesis](../../common/frequency-synthesis.md#band-ranges-and-conflicts)).

## Frequency word vectors

```yaml golden
- name: set_frequency_409_75MHz_datasheet_example
  op: set_frequency
  args: {hz: 409750000}
  writes:
    - [0x38, 0x3A98]
    - [0x39, 0x0271]
  reads: []
  result: null
  order_matters: false
  confidence: DS
  sources: ["S0463 p.28", "S0027 p.22", "S0466 p.14"]
  notes: "word 40975000 = 0x02713A98; equals the register reset value; datasheet example"

- name: set_frequency_18MHz
  op: set_frequency
  args: {hz: 18000000}
  writes:
    - [0x38, 0x7740]
    - [0x39, 0x001B]
  reads: []
  result: null
  order_matters: false
  confidence: MULTI
  sources: ["S0463 p.28", "S0001 driver/bk4819.c#L321-L325", "S0086 src/bk_driver.c#L130-L135"]
  notes: "word 1800000 = 0x001B7740; lower coverage edge in all documents"

- name: set_frequency_136MHz
  op: set_frequency
  args: {hz: 136000000}
  writes:
    - [0x38, 0x8500]
    - [0x39, 0x00CF]
  reads: []
  result: null
  order_matters: false
  confidence: MULTI
  sources: ["S0463 p.28", "S0001 driver/bk4819.c#L321-L325", "S0086 src/bk_driver.c#L130-L135"]
  notes: "word 13600000 = 0x00CF8500"

- name: set_frequency_145_5MHz
  op: set_frequency
  args: {hz: 145500000}
  writes:
    - [0x38, 0x03F0]
    - [0x39, 0x00DE]
  reads: []
  result: null
  order_matters: false
  confidence: MULTI
  sources: ["S0463 p.28", "S0001 driver/bk4819.c#L321-L325", "S0084 drivers/bk4829/tests/driver.rs#L56-L68"]
  notes: "word 14550000 = 0x00DE03F0; the S0084 test asserts the same pair on a BK4829 mock"

- name: set_frequency_433_5MHz
  op: set_frequency
  args: {hz: 433500000}
  writes:
    - [0x38, 0x77F0]
    - [0x39, 0x0295]
  reads: []
  result: null
  order_matters: false
  confidence: MULTI
  sources: ["S0463 p.28", "S0001 driver/bk4819.c#L321-L325", "S0070 docs/bk4819.md#L145-L152"]
  notes: "word 43350000 = 0x029577F0"

- name: set_frequency_446_00625MHz
  op: set_frequency
  args: {hz: 446006250}
  writes:
    - [0x38, 0x8D31]
    - [0x39, 0x02A8]
  reads: []
  result: null
  order_matters: false
  confidence: MULTI
  sources: ["S0463 p.28", "S0001 driver/bk4819.c#L321-L325", "S0084 drivers/bk4829/tests/driver.rs#L235"]
  notes: "word 44600625 = 0x02A88D31; PMR446 channel 1; multiple of 10 Hz (6.25 kHz grid)"

- name: set_frequency_630MHz
  op: set_frequency
  args: {hz: 630000000}
  writes:
    - [0x38, 0x4DC0]
    - [0x39, 0x03C1]
  reads: []
  result: null
  order_matters: false
  confidence: MULTI
  sources: ["S0463 p.28", "S0001 driver/bk4819.c#L321-L325"]
  notes: "word 63000000 = 0x03C14DC0; K5 firmware upper edge of the low band (S0003 frequencies.c#L27)"

- name: set_frequency_840MHz
  op: set_frequency
  args: {hz: 840000000}
  writes:
    - [0x38, 0xBD00]
    - [0x39, 0x0501]
  reads: []
  result: null
  order_matters: false
  confidence: MULTI
  sources: ["S0463 p.28", "S0001 driver/bk4819.c#L321-L325"]
  notes: "word 84000000 = 0x0501BD00; lower edge of the high band in all BK4819 documents"

- name: set_frequency_1000MHz
  op: set_frequency
  args: {hz: 1000000000}
  writes:
    - [0x38, 0xE100]
    - [0x39, 0x05F5]
  reads: []
  result: null
  order_matters: false
  confidence: MULTI
  sources: ["S0463 p.28", "S0070 docs/bk4819.md#L159"]
  notes: "word 100000000 = 0x05F5E100"

- name: set_frequency_1300MHz
  op: set_frequency
  args: {hz: 1300000000}
  writes:
    - [0x38, 0xA480]
    - [0x39, 0x07BF]
  reads: []
  result: null
  order_matters: false
  confidence: DS
  sources: ["S0463 p.28", "S0455 p.1"]
  notes: "word 130000000 = 0x07BFA480; upper edge of the high band in the 2018 datasheet; largest word any document needs"
```

Edge frequencies from the other datasheet claims, for test coverage of the arithmetic only: 620 MHz = word 62000000 -> REG_38 = 0x0B80, REG_39 = 0x03B2;
660 MHz -> 0x1480 / 0x03EF; 1200 MHz -> 0x0E00 / 0x0727; 1240 MHz -> 0x1700 / 0x0764. (Derived with the same formula; no firmware writes them.)

## Crystal trim vectors

REG_3B = 22656 + trim (5 Hz per step); stock accepts a signed trim in -1000..+1000, else 0. [S0001 board.c#L735-L752] [S0003 settings.c#L315-L333] (SINGLE lineage; consistent with the register definition [S0466 p.14])

```yaml golden
- name: set_crystal_trim_zero
  op: set_crystal_trim
  args: {trim_steps: 0}
  writes:
    - [0x3B, 0x5880]
  reads: []
  result: null
  order_matters: false
  confidence: DS
  sources: ["S0466 p.14", "S0001 board.c#L752"]
  notes: "reset value of REG_3B; 5 Hz per LSB; REG_3C not written"

- name: set_crystal_trim_plus10
  op: set_crystal_trim
  args: {trim_steps: 10}
  writes:
    - [0x3B, 0x588A]
  reads: []
  result: null
  order_matters: false
  confidence: SINGLE
  sources: ["S0001 board.c#L752", "S0003 settings.c#L332"]
  notes: "22656 + 10 = 22666 = 0x588A"

- name: set_crystal_trim_minus10
  op: set_crystal_trim
  args: {trim_steps: -10}
  writes:
    - [0x3B, 0x5876]
  reads: []
  result: null
  order_matters: false
  confidence: SINGLE
  sources: ["S0001 board.c#L752", "S0003 settings.c#L332"]
  notes: "22656 - 10 = 22646 = 0x5876"

- name: set_crystal_trim_plus1000_limit
  op: set_crystal_trim
  args: {trim_steps: 1000}
  writes:
    - [0x3B, 0x5C68]
  reads: []
  result: null
  order_matters: false
  confidence: SINGLE
  sources: ["S0001 board.c#L744-L752", "S0003 settings.c#L326-L332"]
  notes: "22656 + 1000 = 23656 = 0x5C68; firmware accepts at most +1000 (about +5 kHz at 26 MHz)"

- name: set_crystal_trim_minus1000_limit
  op: set_crystal_trim
  args: {trim_steps: -1000}
  writes:
    - [0x3B, 0x5498]
  reads: []
  result: null
  order_matters: false
  confidence: SINGLE
  sources: ["S0001 board.c#L744-L752", "S0003 settings.c#L326-L332"]
  notes: "22656 - 1000 = 21656 = 0x5498"
```

## Reset and power vectors

Sequences and rationale: [power-and-reset](../../common/power-and-reset.md). Delays are listed in `notes` (the golden format records only register writes).

```yaml golden
- name: reset
  op: reset
  args: {}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0466 p.4", "S0001 driver/bk4819.c#L39-L40", "S0086 src/bk_driver.c#L29-L30", "S0040 bk4819/src/lib.rs#L247-L248", "S0225 driver/bk4819.c#L213-L214", "S0070 docs/bk4819-regwrites.md#L12-L14"]
  notes: "soft reset then release; nicFW890 waits 50 ms after this pair (S0235 nicfw/bk4819/bk4819.h#L12-L15)"

- name: probe_id
  op: probe_id
  args: {}
  writes: []
  reads:
    - [0x00, 0x4819]
  result: true
  order_matters: true
  confidence: SINGLE
  sources: ["S0466 p.25", "S0079 src/main.c#L1783-L1790"]
  notes: "REG_00 default 0x4819 in the register table; one firmware uses it as a presence check"

- name: rx_on
  op: rx_on
  args: {}
  writes:
    - [0x37, 0x1F0F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L346-L375", "S0086 src/bk_driver.c#L392-L406", "S0070 docs/bk4819.md#L120"]
  notes: "REG_37 0x1F0F = supplies on, RF LDO 2.7 V; REG_30 0 then 0xBFF1 retriggers VCO calibration. RT-470X stock inserts REG_30 = 0x0200 before 0xBFF1 on wide channels"

- name: tune_rx_145_5MHz
  op: tune_rx
  args: {hz: 145500000}
  writes:
    - [0x38, 0x03F0]
    - [0x39, 0x00DE]
    - [0x37, 0x1F0F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0086 src/bk_driver.c#L130-L135", "S0086 src/bk_driver.c#L392-L406", "S0001 driver/bk4819.c#L321-L325", "S0001 driver/bk4819.c#L346-L375"]
  notes: "frequency pair followed by the RX-on sequence; stock K5 interleaves squelch setup writes between the pair and REG_37"

- name: retune_vco_toggle_145_5MHz
  op: retune_vco_toggle
  args: {hz: 145500000}
  writes:
    - [0x38, 0x03F0]
    - [0x39, 0x00DE]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads:
    - [0x30, 0xBFF1]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0116 cross/rquansheng/src/spectrum.rs#L100-L118", "S0003 app/spectrum.c#L257-L265"]
  notes: "fast retune while receiving: read REG_30, set the pair, write 0, write the saved value back; Kezii waits 200 us afterwards, egzumer polls REG_63 (S0003 app/spectrum.c#L315-L322)"

- name: idle
  op: idle
  args: {}
  writes:
    - [0x30, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L452", "S0086 src/bk_driver.c#L420-L423", "S0463 p.23"]
  notes: "REG_37 stays on; about 3 mA"

- name: sleep
  op: sleep
  args: {}
  writes:
    - [0x30, 0x0000]
    - [0x37, 0x1D00]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L472-L476", "S0086 src/bk_driver.c#L425-L429", "S0070 docs/bk4819.md#L142", "S0463 p.23"]
  notes: "about 200-300 uA; registers keep their values (K5 wakes without re-init)"

- name: wake
  op: wake
  args: {}
  writes:
    - [0x37, 0x1D0F]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0086 src/bk_driver.c#L431-L434", "S0070 docs/bk4819.md#L142"]
  notes: "followed by rx_on (REG_37 = 0x1F0F) or tx_on; no settle wait in stock"

- name: tx_on
  op: tx_on
  args: {}
  writes:
    - [0x37, 0x1D0F]
    - [0x52, 0x028F]
    - [0x30, 0x0000]
    - [0x30, 0xC1FE]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0086 src/bk_driver.c#L384-L390", "S0001 driver/bk4819.c#L534-L538"]
  notes: "REG_37 0x1D0F = RF LDO 2.4 V for TX; REG_52 0x028F clears the CTCSS/CDCSS tail flag and holds the CTCSS thresholds; PA bias (REG_36) is set elsewhere. RT-470X stock writes REG_30 = 0x0200 before 0xC1FE"
```

## Variants not turned into vectors

| Variant | Why not a vector | Sources |
|---|---|---|
| REG_39 before REG_38 | works, but only two implementations; no extra writes | [S0235 nicfw/bk4819/bk4819.c#L131-L138] SINGLE |
| REG_30 two-step through 0x0200 (RT-470X stock) | affects only the first REG_30 write before 0xBFF1/0xC1FE | [S0070 docs/bk4819.md#L95-L109] SINGLE |
| Frequency trim by scaling the word (RT-470X, nicFW890) | needs calibration values | [S0070 docs/bk4819.md#L145-L158] [S0235 nicfw/bk4819/bk4819.c#L131-L138] |
| AF DAC off retune (REG_30 = 0xBDF1) | nicFW890-specific | [S0235 nicfw/bk4819/bk4819.c#L115-L149] SINGLE |

## Open questions

- Whether the pair write needs a minimum gap or can be a single bus transaction (no source tries).
- Lock/settle time to wait before trusting RSSI: datasheet only says < 0.3 ms; see settling table in the synthesis page.
