# BK4829 sequences: set frequency, reset, power states

Golden vectors for the BK4829. The frequency word and its write order are the same as on the BK4819 ([bk4819 vectors](../../bk4819/sequences/set-frequency.md));
what changes is coverage (18-580 and 760-1160 MHz), the REG_37 values, and the two receive-start variants used by K1-family and RT-950-family firmware.
Background: [frequency-synthesis](../../common/frequency-synthesis.md), [power-and-reset](../../common/power-and-reset.md), [serial-bus](../../common/serial-bus.md).

## Summary

- `set_frequency(hz)`: `REG_38 = (hz/10) & 0xFFFF`, then `REG_39 = (hz/10) >> 16`. [S0486 p.21] [S0046 openocd/fw_annotated.c#L19601-L19602] (DS / stock RE)
- Derivation for each vector: `word = hz / 10`; `lo = word mod 65536`; `hi = word div 65536`. The 145.5 MHz and 446.00625 MHz vectors are the same pairs
  that the Ferrite driver test asserts on a mock bus. [S0084 drivers/bk4829/tests/driver.rs#L56-L68] (SINGLE, executable spec)
- Receive start has two stock forms: `REG_37 = 0x9F1F`, `REG_30 = 0`, `REG_30 = 0xBFF1` (K1 / K5v3 / K10 Pro) and `REG_30 = 0x0200`, ~50 us, `REG_30 = 0xBFF1` (RT-950 Pro).
  Both are listed. [S0005 App/driver/bk4829.c#L855-L880] [S0084 drivers/bk4829/src/lib.rs#L356-L369] (SINGLE each; the RT-950 form is MULTI across two stock-derived drivers)
- Sleep/wake use REG_37 values different from the BK4819: `0x1D00` / `0x9D1F`. [S0084 drivers/bk4829/src/lib.rs#L146-L152] (MULTI)

## Frequency word vectors

Frequencies are chosen inside the datasheet windows (edges included: 18, 580, 760, 1160 MHz). [S0275 p.4, p.13] (DS)

```yaml golden
- name: set_frequency_18MHz
  op: set_frequency
  args: {hz: 18000000}
  writes:
    - [0x38, 0x7740]
    - [0x39, 0x001B]
  reads: []
  result: null
  order_matters: false
  confidence: DS
  sources: ["S0486 p.21", "S0275 p.4"]
  notes: "word 1800000 = 0x001B7740; lower edge of the BK4829 low band"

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
  sources: ["S0486 p.21", "S0084 drivers/bk4829/tests/driver.rs#L56-L68", "S0084 drivers/bk4829/src/lib.rs#L343-L347", "S0046 openocd/fw_annotated.c#L19601-L19602"]
  notes: "word 14550000 = 0x00DE03F0; Ferrite test asserts this exact write pair"

- name: set_frequency_409_75MHz
  op: set_frequency
  args: {hz: 409750000}
  writes:
    - [0x38, 0x3A98]
    - [0x39, 0x0271]
  reads: []
  result: null
  order_matters: false
  confidence: DS
  sources: ["S0486 p.21", "S0463 p.28"]
  notes: "register reset value (409.75 MHz); BK4829 table repeats the BK4819 formula and reset values"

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
  sources: ["S0486 p.21", "S0084 drivers/bk4829/src/lib.rs#L343-L347", "S0095 v7/board/bk4829.c#L254-L265"]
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
  sources: ["S0486 p.21", "S0084 drivers/bk4829/tests/driver.rs#L235", "S0084 drivers/bk4829/src/lib.rs#L343-L347"]
  notes: "word 44600625 = 0x02A88D31; PMR446 channel 1 used by the Ferrite test"

- name: set_frequency_580MHz
  op: set_frequency
  args: {hz: 580000000}
  writes:
    - [0x38, 0x0280]
    - [0x39, 0x0375]
  reads: []
  result: null
  order_matters: false
  confidence: DS
  sources: ["S0486 p.21", "S0275 p.4, p.13"]
  notes: "word 58000000 = 0x03750280; upper edge of the BK4829 low band"

- name: set_frequency_760MHz
  op: set_frequency
  args: {hz: 760000000}
  writes:
    - [0x38, 0xAB00]
    - [0x39, 0x0487]
  reads: []
  result: null
  order_matters: false
  confidence: DS
  sources: ["S0486 p.21", "S0275 p.4, p.13"]
  notes: "word 76000000 = 0x0487AB00; lower edge of the BK4829 high band"

- name: set_frequency_1160MHz
  op: set_frequency
  args: {hz: 1160000000}
  writes:
    - [0x38, 0x0500]
    - [0x39, 0x06EA]
  reads: []
  result: null
  order_matters: false
  confidence: DS
  sources: ["S0486 p.21", "S0275 p.4, p.13"]
  notes: "word 116000000 = 0x06EA0500; upper edge of the BK4829 high band"
```

Frequencies in the 580-760 MHz gap and above 1160 MHz are not vectors: the chip's behaviour there is undocumented (K1 firmware gates them with its own limits). [S0430] (SINGLE)
Rounding in one firmware: `(hz + 5) / 10`; the vectors use exact multiples of 10 Hz, where both roundings agree. [S0095 v7/board/bk4829.c#L254-L256] (SINGLE)

## Reset and power vectors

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
  sources: ["S0486 p.3", "S0005 App/driver/bk4829.c#L106-L107", "S0046 openocd/fw_annotated.c#L19389-L19390", "S0084 drivers/bk4829/src/lib.rs#L122", "S0095 v7/board/bk4829.c#L195", "S0096 src/drivers/bk4829.c#L190-L191"]
  notes: "soft reset then release; the first write of every stock init table"

- name: probe_id
  op: probe_id
  args: {}
  writes: []
  reads:
    - [0x00, 0x4829]
  result: true
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/wire.rs#L34-L35", "S0095 v7/board/bk4829.c#L180", "S0147 Source/radio.c#L172-L181"]
  notes: "REG_00 reads 0x4829 on BK4829 hardware; the register table prints 48x9 (S0486 p.38)"

- name: rx_on_k1_style
  op: rx_on
  args: {}
  writes:
    - [0x37, 0x9F1F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L855-L880", "S0046 openocd/fw_annotated.c#L19522-L19524", "S0095 v7/board/bk4829.c#L267-L270"]
  notes: "REG_37 0x9F1F = all enables on, RF LDO select 2.7 V; REG_30 0 then 0xBFF1 retriggers VCO calibration"

- name: rx_on_rt950_style
  op: rx_on
  args: {}
  writes:
    - [0x30, 0x0200]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L356-L369", "S0084 drivers/bk4829/tests/driver.rs#L56-L68", "S0096 src/drivers/bk4829.c#L301-L309"]
  notes: "about 50 us between the two writes (stock delay, S0084 lib.rs#L45-L47; S0096 pll_settle_delay); 0x0200 = AF DAC enable only; REG_37 is left at 0x9D1F"

- name: tune_rx_k1_style_145_5MHz
  op: tune_rx
  args: {hz: 145500000}
  writes:
    - [0x38, 0x03F0]
    - [0x39, 0x00DE]
    - [0x37, 0x9F1F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0095 v7/board/bk4829.c#L251-L282"]
  notes: "full tune of the K10 Pro (before its read-back of REG_38/39); same order the K1 stock flow produces (S0046 openocd/fw_annotated.c#L19594-L19603 then L19522-L19524)"

- name: tune_rx_fast_sweep_145_5MHz
  op: tune_rx_fast
  args: {hz: 145500000}
  writes:
    - [0x38, 0x03F0]
    - [0x39, 0x00DE]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0095 v7/board/bk4829.c#L251-L282", "S0129 src/drivers/bk48x9/common.c#L147-L162"]
  notes: "same band, receiver already on: REG_37 not rewritten; also the uvk6-reborn 'precise' path with the BK4829 restart value 0"

- name: tune_rx_rt950_style_145_5MHz
  op: tune_rx
  args: {hz: 145500000}
  writes:
    - [0x38, 0x03F0]
    - [0x39, 0x00DE]
    - [0x30, 0x0200]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/tests/driver.rs#L56-L68", "S0096 src/drivers/bk4829.c#L301-L309"]
  notes: "Ferrite test asserts writes[0..5] = 38, 39, 30=0x0200, delay 50 us, 30=0xBFF1"

- name: idle
  op: idle
  args: {}
  writes:
    - [0x30, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L372-L374", "S0129 src/drivers/bk48x9/common.c#L52"]
  notes: "REG_37 stays at its on value"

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
  sources: ["S0084 drivers/bk4829/tests/driver.rs#L204-L212", "S0005 App/driver/bk4829.c#L1075-L1078", "S0046 openocd/fw_annotated.c#L19677-L19678", "S0095 v7/board/bk4829.c#L706-L710", "S0083 manual/33-power-battery.md#L43"]
  notes: "about 30 uA (datasheet power-down); registers kept; Ferrite optionally waits 1 ms between the two writes (S0083 manual/33-power-battery.md#L49-L52)"

- name: wake
  op: wake
  args: {}
  writes:
    - [0x37, 0x9D1F]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L393-L395", "S0083 manual/33-power-battery.md#L43", "S0095 v7/board/bk4829.c#L711-L715"]
  notes: "then the receive sequence; Ferrite defaults to a 2 ms wake settle (S0083 manual/33-power-battery.md#L52), stock none"

- name: tx_on
  op: tx_on
  args: {}
  writes:
    - [0x37, 0x9D1F]
    - [0x52, 0x028F]
    - [0x30, 0x0000]
    - [0x30, 0xC1FE]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0005 App/driver/bk4829.c#L1200-L1208", "S0046 openocd/fw_annotated.c#L19969-L19971"]
  notes: "armel K1 TxOn_Beep also writes REG_36 = 0 first; stock K1 writes REG_37 0x9D1F, REG_30 0, REG_30 0xC1FE (REG_52 not shown in that excerpt)"
```

## Open questions

- Which of the two receive-start forms (REG_37 write + 0 then 0xBFF1, or 0x0200 then 0xBFF1) is better for fast scanning on BK4829: both are stock.
- Behaviour when tuned in the 580-760 MHz gap: undocumented.

## Notes on rounding

- The K10 Pro firmware converts the requested frequency in Hz to the 10 Hz word with rounding, word = (Hz + 5) / 10 (integer division), instead of truncating; it also switches the VHF/UHF filter GPIO bits in REG_33 when the frequency crosses 280 MHz. Whole-10-Hz channels give identical words either way. [S0095 v7/board/bk4829.c#L248-L260] SINGLE

See also (source conflicts): [C003](../../conflicts.md#c003) Frequency word units on BK4829.
