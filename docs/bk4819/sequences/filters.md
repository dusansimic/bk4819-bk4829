# Filter and bandwidth sequences (BK4819)

Register-level recipes for the channel filter ([REG_43](../registers/REG_43.md)) and the speech-filter disables
([REG_2B](../registers/REG_2B.md)). Field meanings and all presets: [filters-bandwidth](../features/filters-bandwidth.md),
[audio-rx](../features/audio-rx.md), [audio-tx](../features/audio-tx.md).

## Procedure: set channel bandwidth

Write the complete `REG_43` word for the chosen preset in one write; no read-modify-write is used by the K5 drivers. The same
word is written before TX (with the TX channel's bandwidth) and before RX [S0001 driver/bk4819.c#L292-L298],
[S0001 radio.c#L494], [S0001 radio.c#L671]. MULTI for the K5 stock words (0x3028 wide, 0x4048 narrow) across DualTachyon,
RT-890 OEFW and nicFW [S0225 driver/bk4819.c#L343-L350], [S0235 nicfw/bk4819/bk4819.c#L173-L176].

OpenRTX instead keeps the other bits and replaces only the bandwidth-mode field: `REG_43 = (REG_43 & ~0x30) | 0x20` for 25 kHz
and `(REG_43 & ~0x30)` for 12.5 kHz [S0546 platform/drivers/baseband/BK4819.c#L188-L196]. SINGLE.

## Procedure: select a "flat audio" profile (digital / M17)

For each of the following fields, read the register, clear the mask, set the "flat" value, write back (in this order):

| Register | Mask | Flat value | FM value | Meaning |
|---|---|---|---|---|
| REG_2B | 0x0707 | 0x0707 | 0x0000 | all six speech filters off (RX HPF300, LPF3K, de-emphasis; TX HPF300, LPF1, pre-emphasis) |
| REG_31 | 0x000C | 0x0000 | 0x0000 | compander and VOX off |
| REG_47 | 0x0001 | 0x0001 | 0x0000 | TX AF filter bypass |
| REG_4B | 0x0020 | 0x0020 | 0x0000 | ALC disabled |
| REG_50 | 0x8000 | 0x0000 | 0x0000 | TX AF mute off |
| REG_70 | 0x8080 | 0x0000 | 0x0000 | tone generators off |
| REG_7E | 0x003F | 0x0000 | 0x002E | both DC filters bypassed |

[S0546 platform/drivers/baseband/BK4819.c#L334-L352]. SINGLE. Then the M17 fields and bypass AF route (see
[modulation](../features/modulation.md)).

## Golden vectors

```yaml golden
- name: rfa_bandwidth_k5_wide
  op: set_filter_bandwidth
  args: {bandwidth: wide}
  writes:
    - [0x43, 0x3028]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L294-L296", "S0225 driver/bk4819.c#L343-L350", "S0235 nicfw/bk4819/bk4819.c#L173-L176", "S0005 App/driver/bk4829.c#L687-L726"]
- name: rfa_bandwidth_k5_narrow
  op: set_filter_bandwidth
  args: {bandwidth: narrow}
  writes:
    - [0x43, 0x4048]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L296-L298", "S0225 driver/bk4819.c#L343-L350", "S0235 nicfw/bk4819/bk4819.c#L173-L176", "S0005 App/driver/bk4829.c#L687-L726"]
- name: rfa_bandwidth_oneofeleven_wide
  op: set_filter_bandwidth_1o11
  args: {bandwidth: wide}
  # (4<<12)|(2<<9)|(4<<6)|(2<<4)|(1<<3) = 0x4000|0x0400|0x0100|0x0020|0x0008 = 0x4528
  writes:
    - [0x43, 0x4528]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0002 driver/bk4819.c#L457-L553"]
- name: rfa_bandwidth_oneofeleven_narrow
  op: set_filter_bandwidth_1o11
  args: {bandwidth: narrow}
  # (4<<12)|(2<<9)|(6<<6)|(0<<4)|(1<<3) = 0x4588
  writes:
    - [0x43, 0x4588]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0002 driver/bk4819.c#L457-L553"]
- name: rfa_bandwidth_oneofeleven_narrower
  op: set_filter_bandwidth_1o11
  args: {bandwidth: narrower}
  # (3<<12)|(2<<9)|(1<<6)|(1<<4)|(1<<3) = 0x3458
  writes:
    - [0x43, 0x3458]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0002 driver/bk4819.c#L457-L553"]
- name: rfa_bandwidth_egzumer_wide_weak_same
  op: set_filter_bandwidth_egz
  args: {bandwidth: wide, weak_no_different: true}
  # (4<<12)|(6<<6)|(2<<4)|(1<<3)|(4<<9) = 0x4000|0x180|0x20|0x8|0x800 = 0x49A8
  writes:
    - [0x43, 0x49A8]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 driver/bk4819.c#L561-L663"]
- name: rfa_bandwidth_egzumer_narrow_weak_differs
  op: set_filter_bandwidth_egz
  args: {bandwidth: narrow, weak_no_different: false}
  # (4<<12)|(0<<6)|(0<<4)|(1<<3)|(2<<9) = 0x4000|0x8|0x400 = 0x4408
  writes:
    - [0x43, 0x4408]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 driver/bk4819.c#L561-L663"]
- name: rfa_bandwidth_ladder_hawk5_6k
  op: set_filter_bandwidth_ladder
  args: {chip: hawk5, step_khz: 6}
  # arrays are indexed by 9 - UI index; UI index 0 (6k) -> array index 9:
  # rf[9]=0 af[9]=1 bs[9]=1 -> (0<<12)|(0<<9)|(1<<6)|(1<<4)|(1<<3) = 0x40|0x10|0x08 = 0x0058
  writes:
    - [0x43, 0x0058]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0075 src/driver/bk4819.c#L378-L400"]
- name: rfa_bandwidth_ladder_hawk5_12k
  op: set_filter_bandwidth_ladder
  args: {chip: hawk5, step_khz: 12}
  # UI index 4 -> bw index 5: rf=1 af=0 bs=2 -> (1<<12)|(1<<9)|(0<<6)|(2<<4)|(1<<3) = 0x1000|0x200|0x20|0x8 = 0x1228
  writes:
    - [0x43, 0x1228]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0075 src/driver/bk4819.c#L378-L400"]
- name: rfa_bandwidth_ladder_hawk5_26k
  op: set_filter_bandwidth_ladder
  args: {chip: hawk5, step_khz: 26}
  # UI index 9 -> bw index 0: rf=7 af=4 bs=2 -> (7<<12)|(7<<9)|(4<<6)|(2<<4)|(1<<3) = 0x7000|0xE00|0x100|0x20|0x8 = 0x7F28
  writes:
    - [0x43, 0x7F28]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0075 src/driver/bk4819.c#L378-L400"]
- name: rfa_bandwidth_ladder_s0v4_7k
  op: set_filter_bandwidth_ladder
  args: {chip: s0v4, step_khz: 7}
  # UI index 1 -> bw index 8: rf=1 weak=0 af=2 bs=1 -> (1<<12)|(0<<9)|(2<<6)|(1<<4)|(1<<3) = 0x1000|0x80|0x10|0x8 = 0x1098
  writes:
    - [0x43, 0x1098]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0248 src/driver/bk4819.c#L312-L384"]
- name: rfa_bandwidth_nicfw_am
  op: set_filter_bandwidth_nicfw
  args: {modulation: am, narrow: false}
  writes:
    - [0x43, 0x0028]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0235 nicfw/bk4819/bk4819.c#L173-L176"]
- name: rfa_bandwidth_spectrum_step_12k5
  op: set_filter_bandwidth_spectrum
  args: {step_10hz: 1250}
  writes:
    - [0x43, 0x7F08]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 app/spectrum.h#L52-L85"]
- name: rfa_flat_audio_profile_c62
  op: set_flat_audio
  args: {enable: true}
  # each field: value = (read & ~mask) | flat. Mock reads give the FM-profile register contents.
  # REG_2B (0xC000 & ~0x0707) | 0x0707 = 0xC707 ; REG_31 -> 0 ; REG_47 (0x6140 & ~1) | 1 = 0x6141 ;
  # REG_4B (0x7100 & ~0x20) | 0x20 = 0x7120 ; REG_50 (0x3B20 & ~0x8000) = 0x3B20 ; REG_70 0 ; REG_7E (0x302E & ~0x3F) = 0x3000
  writes:
    - [0x2B, 0xC707]
    - [0x31, 0x0000]
    - [0x47, 0x6141]
    - [0x4B, 0x7120]
    - [0x50, 0x3B20]
    - [0x70, 0x0000]
    - [0x7E, 0x3000]
  reads:
    - [0x2B, 0xC000]
    - [0x31, 0x0000]
    - [0x47, 0x6140]
    - [0x4B, 0x7100]
    - [0x50, 0x3B20]
    - [0x70, 0x0000]
    - [0x7E, 0x302E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0546 platform/drivers/baseband/BK4819.c#L334-L352"]
```

## Open questions

- Which of the divergent narrow/wide TX LPF2 choices is best for a given deviation (see feature page).
