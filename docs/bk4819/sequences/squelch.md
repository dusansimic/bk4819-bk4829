# Squelch sequences (BK4819)

Register-level recipes for programming the hardware squelch. Fields, polarity, calibration schemes and the status read-back are in
[squelch](../features/squelch.md); measurements in [rssi-noise-glitch](../features/rssi-noise-glitch.md).

## Procedure: program thresholds and start receive (K5 order)

With six threshold values (open and close for RSSI, noise, glitch):

1. `REG_70 = 0x0000` (tone generators off).
2. `REG_4D = 0xA000 | close_glitch`.
3. `REG_4E = 0x6F00 | open_glitch`.
4. `REG_4F = (close_noise << 8) | open_noise`.
5. `REG_78 = (open_rssi << 8) | close_rssi`.
6. `REG_47 = 0x6040` (AF muted).
7. Receive turn-on: `REG_37 = 0x1F0F`, `REG_30 = 0x0000`, `REG_30 = 0xBFF1` (see [rx](rx.md)).

MULTI (DualTachyon, fagci, and the stock-decompiled `RadioSetSqlAndRxOn` use this exact order and constants)
[S0001 driver/bk4819.c#L327-L337], [S0081 driver/bk4819.c#L316-L331], [S0086 src/bk4819_ll.c#L369-L381]. With the vendor reset thresholds
(open RSSI 72, close RSSI 70, open noise 46, close noise 47, close glitch 32, open glitch 8) the four threshold words equal the vendor
reset values 0xA020, 0x6F08, 0x2F2E, 0x4846 [S0466 p.25-26]. DS for the values.

Squelch off: open RSSI 0, close RSSI 0, open and close noise 127, open and close glitch 255 [S0001 radio.c#L381-L387]. SINGLE

## Procedure: choose which measurements gate the squelch

`REG_77<15:8>` = 0x88 or 0xA8 (RSSI + noise + glitch), 0xAA (RSSI + glitch), 0xCC (RSSI + noise), 0xFF (RSSI only); read-modify-write
preserving `<7:0>` [S0466 p.23], [S0075 src/driver/bk4819.c#L537-L539]. SINGLE usage (hawk5). OneOfEleven warns that these writes "mess up
the squelch" on the K5 [S0002 driver/bk4819.c#L597-L606].

## Procedure: read the squelch state

Read `REG_0C` and test bit 1 (1 = open). With interrupts: enable `REG_3F<3:2>`, read `REG_02` after `REG_0C<0>` is set, then write
`REG_02 = 0` to clear [S0001 app/app.c#L503-L570]. Do not infer polarity from the interrupt names; see [squelch](../features/squelch.md). SINGLE

## Golden vectors

```yaml golden
- name: rfa_squelch_setup_vendor_defaults
  op: setup_squelch
  args: {open_rssi: 72, close_rssi: 70, open_noise: 46, close_noise: 47, close_glitch: 32, open_glitch: 8}
  # REG_4D = 0xA000|32 = 0xA020 ; REG_4E = 0x6F00|8 = 0x6F08 ; REG_4F = (47<<8)|46 = 0x2F2E ; REG_78 = (72<<8)|70 = 0x4846
  writes:
    - [0x70, 0x0000]
    - [0x4D, 0xA020]
    - [0x4E, 0x6F08]
    - [0x4F, 0x2F2E]
    - [0x78, 0x4846]
    - [0x47, 0x6040]
    - [0x37, 0x1F0F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L327-L337", "S0081 driver/bk4819.c#L316-L331", "S0086 src/bk4819_ll.c#L369-L381", "S0466 p.25"]
- name: rfa_squelch_setup_off
  op: setup_squelch
  args: {open_rssi: 0, close_rssi: 0, open_noise: 127, close_noise: 127, close_glitch: 255, open_glitch: 255}
  # REG_4D = 0xA0FF ; REG_4E = 0x6FFF ; REG_4F = (127<<8)|127 = 0x7F7F ; REG_78 = 0
  writes:
    - [0x70, 0x0000]
    - [0x4D, 0xA0FF]
    - [0x4E, 0x6FFF]
    - [0x4F, 0x7F7F]
    - [0x78, 0x0000]
    - [0x47, 0x6040]
    - [0x37, 0x1F0F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 radio.c#L381-L387", "S0001 driver/bk4819.c#L327-L337", "S0075 src/helper/measurements.c#L119-L123"]
- name: rfa_squelch_setup_hawk5_level5
  op: setup_squelch_hawk5
  args: {level: 5, delay_open: 1, delay_close: 1}
  # GetSql(5): ro 120, rc 116, no 39, nc 43, go 51, gc 55 (ConvertDomain with C integer truncation).
  # REG_4D = 0xA000|55 = 0xA037 ; REG_4E = (1<<14)|(1<<11)|(1<<9)|51 = 0x4A33 ; REG_4F = (43<<8)|39 = 0x2B27 ; REG_78 = (120<<8)|116 = 0x7874
  writes:
    - [0x4D, 0xA037]
    - [0x4E, 0x4A33]
    - [0x4F, 0x2B27]
    - [0x78, 0x7874]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0075 src/driver/bk4819.c#L522-L531", "S0075 src/helper/measurements.c#L8-L13", "S0075 src/helper/measurements.c#L119-L134"]
- name: rfa_squelch_mode_rssi_glitch
  op: set_squelch_mode
  args: {mode: rssi_glitch}
  # read-modify-write of REG_77<15:8>: (0xA8FF & ~0xFF00) | 0xAA00 = 0xAAFF
  writes:
    - [0x77, 0xAAFF]
  reads:
    - [0x77, 0xA8FF]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0075 src/driver/bk4819.c#L537-L539", "S0075 src/driver/bk4819.c#L32", "S0466 p.23"]
```

## Open questions

- Correct REG_77 low byte (0xEF in text, 0xFF in the default table) and why K5 firmware avoids changing REG_77.
- Units of the REG_4E delay fields.
