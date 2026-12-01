# AGC sequences (BK4819)

Register-level recipes for the receive AGC. Fields, tables and the dB scale conflict are in [agc](../features/agc.md).
BK4829 tables differ (see BK4829 pages).

## Procedure: load the default gain tables and thresholds (K5 stock-derived)

Write, in this order: `REG_13 = 0x03BE`, `REG_12 = 0x037B`, `REG_11 = 0x027B`, `REG_10 = 0x007A`, `REG_14 = 0x0019`,
`REG_49 = 0x2A38`, `REG_7B = 0x8420`. The same seven constants appear in DualTachyon (`SetAGC(0)`), the RT-890 stock driver
(`DisableAGC`), OpenRTX, and the decompiled stock `RF_SetAgc(0)` order (REG_13, REG_12, REG_11, REG_10, REG_14, REG_49, REG_7B)
[S0001 driver/bk4819.c#L171-L179], [S0225 driver/bk4819.c#L144-L152], [S0546 platform/drivers/baseband/BK4819.c#L59-L66],
[S0086 src/bk4819_ll.c#L1099-L1110]. MULTI. egzumer's `InitAGC(false)` is identical; `InitAGC(true)` (AM, no AM fix) writes
`REG_14 = 0x0000` and `REG_49 = 0x1920` [S0003 driver/bk4819.c#L270-L325]. SINGLE.

## Procedure: AGC auto / fixed (egzumer)

`SetAGC(enable)`: read `REG_7E`; return without a write if the AGC is already in the requested mode (bit 15 equal to `!enable`);
otherwise write `(REG_7E & ~0x8000 & ~0x7000) | ((!enable) << 15) | (3 << 12)` [S0003 driver/bk4819.c#L243-L255]. SINGLE lineage.

## Procedure: fix the gain index (krisfail)

Encode the index (3..0 as is, -1..-4 as 7..4), read `REG_7E`, write `(REG_7E & ~0x8000 & ~0x7000) | 0x8000 | (encoded << 12)`
[S0545 driver/bk4819.c#L270-L289]. SINGLE.

## Procedure: manual gain by table word (hawk5)

`SetAGC(useDefault, gainIndex)`: read `REG_7E`; write `(reg & ~0x8000 & ~0x7000) | ((gainIndex != 0) << 15) | (3 << 12) | (5 << 3) | 6`;
write `REG_13` = `0x03BE` for auto or `GAIN_TABLE[gainIndex]` for manual; write `REG_12 = 0x037C`, `REG_11 = 0x027B`,
`REG_10 = 0x007A`, `REG_14 = 0x0019`; `REG_49 = 0x2A38`; `REG_7B = 0x8420` [S0075 src/driver/bk4819.c#L276-L345]. SINGLE.

## Procedure: AM fix tick (egzumer)

Every 10 ms in AM receive, see the algorithm in [agc](../features/agc.md#am-fix-software-agc-for-am). The state is the table index
(0 at boot), the previous RSSI and the hold counter; each tick ends with `REG_13 = table[index]` [S0003 am_fix.c#L261-L376]. SINGLE

## Golden vectors

```yaml golden
- name: rfa_agc_default_tables_k5
  op: init_agc_default
  args: {}
  writes:
    - [0x13, 0x03BE]
    - [0x12, 0x037B]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L171-L179", "S0225 driver/bk4819.c#L144-L152", "S0546 platform/drivers/baseband/BK4819.c#L59-L66"]
- name: rfa_agc_default_tables_am_egzumer
  op: init_agc_am
  args: {}
  # REG_49 = (0 << 14) | (50 << 7) | 32 = 0x1900 | 0x20 = 0x1920
  writes:
    - [0x13, 0x03BE]
    - [0x12, 0x037B]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0000]
    - [0x49, 0x1920]
    - [0x7B, 0x8420]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 driver/bk4819.c#L270-L325"]
- name: rfa_agc_set_fixed_egzumer
  op: set_agc
  args: {enable: false}
  # mock REG_7E = 0x302E (auto). (0x302E & ~0x8000 & ~0x7000) = 0x002E ; | (1 << 15) | (3 << 12) = 0xB02E
  writes:
    - [0x7E, 0xB02E]
  reads:
    - [0x7E, 0x302E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 driver/bk4819.c#L243-L255"]
- name: rfa_agc_set_auto_egzumer
  op: set_agc
  args: {enable: true}
  # mock REG_7E = 0xB02E (fixed). (0xB02E & ~0x8000 & ~0x7000) = 0x002E ; | 0 | (3 << 12) = 0x302E
  writes:
    - [0x7E, 0x302E]
  reads:
    - [0x7E, 0xB02E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 driver/bk4819.c#L243-L255"]
- name: rfa_agc_fixed_index_plus3
  op: set_agc_fixed_index
  args: {index: 3}
  # encoded 3: 0x002E | 0x8000 | (3 << 12) = 0xB02E
  writes:
    - [0x7E, 0xB02E]
  reads:
    - [0x7E, 0x302E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0545 driver/bk4819.c#L270-L289"]
- name: rfa_agc_fixed_index_0
  op: set_agc_fixed_index
  args: {index: 0}
  # encoded 0: 0x002E | 0x8000 = 0x802E
  writes:
    - [0x7E, 0x802E]
  reads:
    - [0x7E, 0x302E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0545 driver/bk4819.c#L270-L289"]
- name: rfa_agc_fixed_index_minus1
  op: set_agc_fixed_index
  args: {index: -1}
  # encoded 8 + (-1) = 7: 0x002E | 0x8000 | (7 << 12) = 0xF02E
  writes:
    - [0x7E, 0xF02E]
  reads:
    - [0x7E, 0x302E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0545 driver/bk4819.c#L270-L289"]
- name: rfa_agc_fixed_index_minus4
  op: set_agc_fixed_index
  args: {index: -4}
  # encoded 8 + (-4) = 4: 0x002E | 0x8000 | (4 << 12) = 0xC02E
  writes:
    - [0x7E, 0xC02E]
  reads:
    - [0x7E, 0x302E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0545 driver/bk4819.c#L270-L289"]
- name: rfa_agc_manual_gain_hawk5_index5
  op: set_agc_manual_gain
  args: {gain_index: 5}
  # GAIN_TABLE[5] = 0x3E6 (11 dB). REG_7E: (0x302E & ~0x8000 & ~0x7000) | (1 << 15) | (3 << 12) | (5 << 3) | 6 = 0x002E | 0x8000 | 0x3000 | 0x28 | 0x6 = 0xB02E
  writes:
    - [0x7E, 0xB02E]
    - [0x13, 0x03E6]
    - [0x12, 0x037C]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
  reads:
    - [0x7E, 0x302E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0075 src/driver/bk4819.c#L37-L72", "S0075 src/driver/bk4819.c#L276-L345"]
- name: rfa_agc_manual_gain_hawk5_auto
  op: set_agc_manual_gain
  args: {gain_index: 0}
  # gain index 0 = AUTO: REG_7E keeps bit 15 clear -> 0x002E | 0x3000 | 0x2E = 0x302E ; REG_13 = 0x03BE
  writes:
    - [0x7E, 0x302E]
    - [0x13, 0x03BE]
    - [0x12, 0x037C]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
  reads:
    - [0x7E, 0x302E]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0075 src/driver/bk4819.c#L276-L345"]
- name: rfa_am_fix_tick_strong_from_stock
  op: am_fix_tick
  args: {table_index: 0, prev_rssi: 0, rssi_raw: 200, hold_counter: 0}
  # diff_dB = (200 - 142) / 2 = 29 >= 10; index 0 -> while (index > 1) is skipped; index = max(1, 0) = 1
  # hold = 30, so no increase; REG_13 = table[1] = 0x0000 (-93 dB in the table's scale)
  writes:
    - [0x13, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 am_fix.c#L261-L376"]
- name: rfa_am_fix_tick_strong_from_index20
  op: am_fix_tick
  args: {table_index: 20, prev_rssi: 0, rssi_raw: 170, hold_counter: 0}
  # diff_dB = (170 - 142) / 2 = 14 >= 10; desired = table[20] (-50) - 14 + 8 = -56;
  # scan down: 19 (-52) no, 18 (-55) no, 17 (-58) <= -56 stop -> index 17, REG_13 = 0x001D
  writes:
    - [0x13, 0x001D]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 am_fix.c#L100-L146", "S0003 am_fix.c#L261-L376"]
```

## Open questions

- Behaviour for indices -2 to -4 in hardware auto mode.
- Whether REG_7B/REG_7C need to follow when software changes the table entries.

See also (source conflicts): [C020](../../conflicts.md#c020) AGC "mode 1" register table.
