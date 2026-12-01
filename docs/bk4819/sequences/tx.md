# Transmit sequences (BK4819)

Register-level recipes for entering and leaving transmit. Feature background: [tx-power](../features/tx-power.md),
[audio-tx](../features/audio-tx.md), [modulation](../features/modulation.md). REG_30 bit patterns and REG_37 words
are in [rx](rx.md). Board-specific GPIO writes ([REG_33](../registers/REG_33.md): RX enable, PA enable, LNA path) are
outside the chip operations below; the K5 board order is described in prose.

## Procedure: voice TX (K5 board, DualTachyon)

`RADIO_SetTxParameters` in order [S0001 radio.c#L658-L693]: SINGLE

1. Drive the audio path off; clear the GPIO0 "RX enable" output.
2. Write the TX filter bandwidth ([filters](filters.md)): `REG_43`.
3. Write the TX frequency (`REG_38`, `REG_39`).
4. `PrepareTransmit`:
   1. `REG_47 = 0x6040` (AF route muted, "exit bypass"), `REG_7E = 0x302E`.
   2. `REG_50 = 0x3B20` (TX audio unmuted).
   3. `REG_37 = 0x1D0F`, `REG_52 = 0x028F`, `REG_30 = 0x0000`, `REG_30 = 0xC1FE`.
5. Wait 10 ms.
6. Select the TX RF path (GPIO3/GPIO4) and raise the PA-enable GPIO1.
7. Wait 5 ms.
8. `REG_36 = (bias << 8) | 0x80 | gain` (see [tx-power](../features/tx-power.md)).
9. Wait 10 ms.
10. Program sub-audio (CTCSS/CDCSS) or clear it (`REG_51 = 0`), optional deviation write.

MULTI for the chip order of step 4 and for 0xC1FE: DualTachyon, hawk5, and the stock-decompiled `RF_ExitBypass_TxOn`/`RF_TxOn`
pair use the same order (mute route, restore `REG_7E`, unmute `REG_50`, power words, `REG_30` neutral then TX word)
[S0001 driver/bk4819.c#L519-L538], [S0075 src/driver/bk4819.c#L858-L869], [S0086 src/bk4819_ll.c#L983-L992],
[S0086 src/bk4819_ll.c#L1132-L1141]. The numeric constants are hidden behind data labels in the stock decompile, so for the
numbers MULTI rests on the other drivers (RT-890, OpenRTX, nicFW all use 0xC1FE and 0x1D0F) [S0225 driver/bk4819.c#L590-L601],
[S0546 platform/drivers/baseband/BK4819.c#L171-L180], [S0235 nicfw/bk4819/bk4819.c#L388].

Why `REG_52 = 0x028F`: it is the reset value (CTCSS/CDCSS tail mode and detection thresholds, [REG_52](../registers/REG_52.md)); firmware
restores it before TX because tail-tone generation modifies it [S0466 p.25], [S0001 driver/bk4819.c#L535]. INFER.

### RT-890 variant

`EnableTX(useMic)`: `REG_37 = 0x1D0F`, wait 10 ms, `REG_52 = 0x028F`, `REG_30 = 0x0200`, then `REG_30 = 0xC1FE` (mic) or `0xC3FA` (tone)
[S0225 driver/bk4819.c#L590-L601]. SINGLE. nicFW applies `transSeq` first (`REG_37 0x1D0F`, `REG_24 0`, `REG_47 0x6140`, `REG_13 0x03BE`,
`REG_4A 0x5450`, `REG_31 0`, `REG_28 0x6B00`, `REG_29 0xAB24`, `REG_74 0xE102`, `REG_44 0x9109`, `REG_45 0x32A9`, `REG_37`, `REG_52 0x0310`,
`REG_30 0`, tones off), then frequency, mic gain, deviation, bias, 10 ms, `REG_30 = 0xC1FE`, `REG_50 = 0x3B20` [S0235 nicfw/bk4819/bk4819.h#L77-L96],
[S0235 nicfw/bk4819/bk4819.c#L360-L400]. SINGLE. OpenRTX: `REG_30 = 0` then `0xC1FE` [S0546 platform/drivers/baseband/BK4819.c#L171-L180].

### BK4829 note

K1 stock: `REG_37 0x9D1F` first, `REG_47 0x6142`, bandwidth, sub-tone, `REG_7D`, `REG_40 = (REG_40 & 0xF000) | 0x50A`, then
`REG_30 = 0x0200` (wide) or 0 (narrow), about 50 us, `REG_30 = 0xC1FE`, `REG_50 = 0x3B18` [S0083 manual/15-transmitting.md#L158-L159]. Details in BK4829 pages. SINGLE

## Procedure: tone / DTMF TX link

`EnterDTMF_TX(loopback)` mutes TX audio, selects AF route 3 (beep) or 0, enables tone generators (`REG_70 = 0xD3D3` in
`PlayDTMFEx`) and writes `REG_30 = 0xC3FA` ("TX link": no mic ADC, AF DAC on). End: mute `REG_50 = 0xBB20`, route 0,
`REG_70 = 0`, `REG_30 = 0xC1FE`, unmute `REG_50 = 0x3B20` unless the caller keeps the mute
[S0001 driver/bk4819.c#L553-L598], [S0001 driver/bk4819.c#L952-L967]. SINGLE lineage. (DTMF tone register values belong to the
DTMF/FSK pages.)

## Procedure: leave TX

1. Stop tones: `REG_50 = 0xBB20`, `REG_47 = 0x6040`, `REG_70 = 0` (EOT tone optionally before).
2. `TurnsOffTones_TurnsOnRX` (see [rx](rx.md): `REG_70`, `REG_47`, `REG_50 = 0x3B20`, `REG_30 = 0`, `REG_30 = 0xBFF1`).
3. `REG_36` with bias 0 (K5: `SetupPowerAmplifier(0, 0)` = `0x0088`), drop PA-enable GPIO, raise RX-enable GPIO, reselect RX filter path,
   retune to the RX frequency.

[S0075 src/radio.c#L1347-L1368], [S0001 radio.c#L478-L500]. SINGLE lineage. Ferrite (K1): PA drive 0, wait 100 ms, then `REG_36` off
and `REG_30 = 0` [S0083 manual/15-transmitting.md#L148]. SINGLE.

## Timing

10 ms after the TX word, 5 ms after PA enable, 10 ms after setting bias [S0001 radio.c#L673-L681]; OpenRTX waits 250 ms with only MIC ADC
on at init so mic bias settles [S0546 platform/drivers/baseband/BK4819.c#L121-L130].

## Golden vectors

```yaml golden
- name: rfa_prepare_transmit_k5
  op: prepare_transmit
  args: {}
  # PrepareTransmit = ExitBypass (REG_47 mute, REG_7E 0x302E), ExitTxMute (REG_50 0x3B20), TxOn_Beep
  # (REG_37 0x1D0F, REG_52 0x028F, REG_30 neutral, REG_30 0xC1FE). 0xC1FE = bits 15,14,8,7:4,3,2,1.
  writes:
    - [0x47, 0x6040]
    - [0x7E, 0x302E]
    - [0x50, 0x3B20]
    - [0x37, 0x1D0F]
    - [0x52, 0x028F]
    - [0x30, 0x0000]
    - [0x30, 0xC1FE]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L519-L538", "S0075 src/driver/bk4819.c#L858-L869", "S0086 src/bk4819_ll.c#L983-L992", "S0086 src/bk4819_ll.c#L1132-L1141"]
- name: rfa_tx_enable_rt890_mic
  op: tx_enable_mic
  args: {}
  writes:
    - [0x37, 0x1D0F]
    - [0x52, 0x028F]
    - [0x30, 0x0200]
    - [0x30, 0xC1FE]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0225 driver/bk4819.c#L590-L601"]
- name: rfa_tx_link_tone_k5
  op: enable_tx_link
  args: {}
  # BK4819_EnableTXLink: VCO cal | unknown(14) | RX link off | AF DAC | DISC | PLL/VCO | PA gain | MIC ADC off | TX DSP | RX DSP off
  # = 0x8000 | 0x4000 | 0x0200 | 0x0100 | 0x00F0 | 0x0008 | 0x0002 = 0xC3FA
  writes:
    - [0x30, 0xC3FA]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L584-L598", "S0225 driver/bk4819.c#L507-L535", "S0235 nicfw/bk4819/bk4819.c#L276"]
- name: rfa_tx_mute_on
  op: enter_tx_mute
  args: {}
  writes:
    - [0x50, 0xBB20]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L462-L465", "S0003 driver/bk4819.c#L1027-L1030", "S0546 platform/drivers/baseband/BK4819.c#L379"]
- name: rfa_tx_mute_off
  op: exit_tx_mute
  args: {}
  writes:
    - [0x50, 0x3B20]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L467-L470", "S0003 driver/bk4819.c#L1032-L1035", "S0546 platform/drivers/baseband/BK4819.c#L363"]
- name: rfa_set_pa_k5_rx_idle
  op: set_power_amplifier
  args: {bias: 0, freq_10hz: 0}
  # REG_36 = (bias << 8) | 0x80 | gain; freq 0 < 28000000 so gain = 0x08 -> 0x0088
  writes:
    - [0x36, 0x0088]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L301-L319", "S0001 radio.c#L497", "S0132 crates/radio-bk4819/src/transmit.rs#L347"]
- name: rfa_set_pa_k5_vhf_bias_0x80
  op: set_power_amplifier
  args: {bias: 128, freq_10hz: 14550000}
  # 145.5 MHz = 14550000 (10 Hz units) < 28000000 -> gain 0x08: (0x80 << 8) | 0x80 | 0x08 = 0x8088
  writes:
    - [0x36, 0x8088]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L301-L319", "S0003 driver/bk4819.c#L666-L688", "S0075 src/driver/bk4819.c#L883-L886"]
- name: rfa_set_pa_k5_uhf_bias_0x80
  op: set_power_amplifier
  args: {bias: 128, freq_10hz: 43300000}
  # 433 MHz >= 28000000 units -> gain 0x22: (0x80 << 8) | 0x80 | 0x22 = 0x80A2
  writes:
    - [0x36, 0x80A2]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L301-L319", "S0003 driver/bk4819.c#L666-L688", "S0075 src/driver/bk4819.c#L883-L886"]
- name: rfa_set_mic_gain_31
  op: set_mic_gain
  args: {level: 31}
  # REG_7D = 0xE940 | level
  writes:
    - [0x7D, 0xE95F]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0002 driver/bk4819.c#L1109-L1116", "S0001 radio.c#L509"]
- name: rfa_set_tx_deviation_scaled_x91
  op: set_tx_deviation_scaled
  args: {deviation: 8}
  # sfotis: hw = ((dev > 0) << 12) | dev with dev = deviation * 0x5B = 728 = 0x2D8 -> 0x12D8
  writes:
    - [0x40, 0x12D8]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0544 driver/bk4819.c#L698-L702", "S0544 radio.c#L894-L900"]
- name: rfa_set_tx_deviation_hawk5
  op: set_tx_deviation_rmw
  args: {deviation: 50}
  # hawk5 init: REG_40 = (REG_40 & ~0x7FF) | (deviation * 10) | (1 << 12); mock REG_40 = 0x34D0 (reset)
  # 0x34D0 & 0xF800 = 0x3000; 500 = 0x1F4; 0x3000 | 0x1F4 | 0x1000 = 0x31F4
  writes:
    - [0x40, 0x31F4]
  reads:
    - [0x40, 0x34D0]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0075 src/driver/bk4819.c#L1274-L1276"]
- name: rfa_set_tx_deviation_nicfw_wide
  op: set_tx_deviation_nicfw
  args: {deviation: 40, narrow: false}
  # nicFW: dev * 19 | 0x3000 (narrow: minus 1 first) -> 760 = 0x2F8 -> 0x32F8
  writes:
    - [0x40, 0x32F8]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0235 nicfw/bk4819/bk4819.c#L178-L184"]
- name: rfa_set_tx_deviation_nicfw_narrow
  op: set_tx_deviation_nicfw
  args: {deviation: 40, narrow: true}
  # 760 - 1 = 759 = 0x2F7 -> 0x32F7
  writes:
    - [0x40, 0x32F7]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0235 nicfw/bk4819/bk4819.c#L178-L184"]
```

## Open questions

- Purpose of the 0x0200 write in front of the TX word (RT-890, K1) versus 0 (K5).
- Whether `REG_37` must be written before `REG_36` when entering TX.
- Safe order for PA bias relative to the TX word (nicFW writes bias first, K5 after).
