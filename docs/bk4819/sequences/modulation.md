# Modulation mode sequences (BK4819)

Register-level recipes for selecting the receive demodulator. Background and sources for every value:
[modulation](../features/modulation.md). AGC side effects are in [agc](agc.md), bandwidth words in [filters](filters.md).

## AF route words

`REG_47 = 0x6040 | (route << 8)`: mute 0x6040, FM 0x6140, tone-in-RX 0x6240, beep-in-TX 0x6340, raw (4) 0x6440, USB (5) 0x6540,
CTCSS test (6) 0x6640, AM (7) 0x6740, FSK test (8) 0x6840, bypass (9) 0x6940. The route numbers are DS for 0 to 3, 6, 8, 9 and
a firmware convention for 4, 5, 7 [S0466 p.17], [S0463 p.41], [S0003 driver/bk4819.h#L25-L43]. MULTI for 0x6040/0x6140/0x6740
across K5 lineage, RT-890 and OpenRTX [S0001 driver/bk4819.c#L343], [S0225 driver/bk4819.c#L289], [S0235 nicfw/bk4819/bk4819.c#L235-L250].

## Procedure: select a mode (fagci / egzumer)

1. `REG_47 = 0x6040 | (route << 8)` (FM 1, AM 7, USB 5, BYP 9, RAW 4).
2. Read `REG_48`, set bits 3:0 to 0xF, write back.
3. `REG_3D = 0x0000` for USB, `0x2AAB` otherwise.
4. Read `REG_73`, set bit 4 when the mode is not FM (clear it for FM), write back.

The egzumer variant afterwards runs `RADIO_SetupAGC` (see [agc](agc.md)). [S0081 driver/bk4819.c#L349-L355],
[S0003 radio.c#L819-L851]. SINGLE lineage, partly MULTI (see feature page).

## Procedure: enter and leave the vendor bypass (digital) mode

Enter (TRM): `REG_47 = REG_47 | (9 << 8) | 3` (route 9, bit 1 and bit 0), `REG_7E = REG_7E & 0xFFC7` (TX DC filter bypassed).
Leave: `REG_47` route 0 (mute), `REG_7E` back to its saved value; K5 firmware writes 0x302E [S0463 p.41], [S0001 driver/bk4819.c#L519-L523].
The TRM code uses a firmware shadow of `REG_47` and `REG_7E`.

## Golden vectors

Reads are the values the mock bus returns when the operation reads a register (in order).

```yaml golden
- name: rfa_set_af_route_fm
  op: set_af
  args: {route: 1}
  writes:
    - [0x47, 0x6140]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L339-L344", "S0225 driver/bk4819.c#L289-L292", "S0235 nicfw/bk4819/bk4819.c#L235-L250"]
- name: rfa_set_af_route_mute
  op: set_af
  args: {route: 0}
  writes:
    - [0x47, 0x6040]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L339-L344", "S0225 driver/bk4819.c#L289-L292", "S0235 nicfw/bk4819/bk4819.c#L235-L250"]
- name: rfa_set_af_route_am
  op: set_af
  args: {route: 7}
  writes:
    - [0x47, 0x6740]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0003 driver/bk4819.h#L34", "S0225 driver/bk4819.h#L29", "S0235 nicfw/bk4819/bk4819.c#L245", "S0546 platform/drivers/baseband/BK4819.h#L160"]
- name: rfa_set_af_route_usb
  op: set_af
  args: {route: 5}
  writes:
    - [0x47, 0x6540]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0003 driver/bk4819.h#L32", "S0081 driver/bk4819.c#L350", "S0235 nicfw/bk4819/bk4819.c#L235-L250"]
- name: rfa_set_af_route_bypass
  op: set_af
  args: {route: 9}
  writes:
    - [0x47, 0x6940]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0463 p.41", "S0081 driver/bk4819.c#L350", "S0546 platform/drivers/baseband/BK4819.h#L161"]
- name: rfa_set_af_route_raw
  op: set_af
  args: {route: 4}
  writes:
    - [0x47, 0x6440]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0003 driver/bk4819.h#L31", "S0081 driver/bk4819.c#L350"]
- name: rfa_set_modulation_fm_fagci
  op: set_modulation
  args: {mode: FM}
  # reads: REG_48 (mock 0xB3A8) then REG_73 (mock 0x4682, bit 4 clear). REG_48 low nibble forced to 0xF -> 0xB3AF.
  # FM: REG_3D = 0x2AAB, AFC bit cleared -> REG_73 unchanged 0x4682.
  writes:
    - [0x47, 0x6140]
    - [0x48, 0xB3AF]
    - [0x3D, 0x2AAB]
    - [0x73, 0x4682]
  reads:
    - [0x48, 0xB3A8]
    - [0x73, 0x4682]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0081 driver/bk4819.c#L349-L355", "S0003 radio.c#L819-L851"]
- name: rfa_set_modulation_am_fagci
  op: set_modulation
  args: {mode: AM}
  # AM: route 7, IF 0x2AAB, AFC disabled -> REG_73 = 0x4682 | 0x0010 = 0x4692
  writes:
    - [0x47, 0x6740]
    - [0x48, 0xB3AF]
    - [0x3D, 0x2AAB]
    - [0x73, 0x4692]
  reads:
    - [0x48, 0xB3A8]
    - [0x73, 0x4682]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0081 driver/bk4819.c#L349-L355", "S0235 nicfw/bk4819/bk4819.c#L339-L347"]
- name: rfa_set_modulation_usb_fagci
  op: set_modulation
  args: {mode: USB}
  # USB: route 5, zero IF (REG_3D = 0), AFC disabled -> 0x4692
  writes:
    - [0x47, 0x6540]
    - [0x48, 0xB3AF]
    - [0x3D, 0x0000]
    - [0x73, 0x4692]
  reads:
    - [0x48, 0xB3A8]
    - [0x73, 0x4682]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0081 driver/bk4819.c#L349-L355", "S0235 nicfw/bk4819/bk4819.c#L344"]
- name: rfa_enter_bypass_trm
  op: enter_bypass
  args: {reg47_shadow: 0x6140, reg7e_shadow: 0x302E}
  # TRM RF_EnterBypass: REG_47 |= 9<<8 | 3 -> 0x6140 | 0x0903 = 0x6943 ; REG_7E &= 0xFFC7 -> 0x302E & 0xFFC7 = 0x3006
  writes:
    - [0x47, 0x6943]
    - [0x7E, 0x3006]
  reads: []
  result: null
  order_matters: true
  confidence: DS
  sources: ["S0463 p.41"]
- name: rfa_exit_bypass_k5
  op: exit_bypass
  args: {}
  writes:
    - [0x47, 0x6040]
    - [0x7E, 0x302E]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L519-L523", "S0075 src/driver/bk4819.c#L897-L900", "S0463 p.41"]
```

## Open questions

- Routes 10 to 15 and the sideband produced by routes 4 and 5.
- Whether the TRM bypass sets `REG_47<1>` for a gain reason (the table does not document it).
