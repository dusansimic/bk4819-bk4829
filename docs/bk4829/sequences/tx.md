# BK4829 transmit sequences

Key-up, key-down, tone transmit, mute and PA control as written by stock-derived BK4829 firmware.
The PA path, relay and external power control are board-specific and not covered. For BK4819
differences see [../diff-vs-bk4819.md](../diff-vs-bk4819.md) sections 7, 12 and 14. Sub-tone setup
that rides on the key-up is in [ctcss.md](ctcss.md).

## 1. Voice key-up, RT-950 Pro stock order

Reverse-engineered from the OEM 0.29 firmware, with matching values in Ferrite and in the captured
baseline of nicAI950. Steps in order: [S0214 source/custom/voice_tx_registers.hpp#L56-L77] MULTI

1. REG_37 = 0x9D1F; REG_30 = 0x0000; wait about 50 us.
2. REG_47 = 0x6142 (normal AF route while keyed).
3. REG_38 = frequency low word, REG_39 = high word (10 Hz units).
4. REG_43 = 0x4008 (narrow) or 0x3028 (wide).
5. REG_50 = 0x3B18 (TX audio unmuted).
6. Read REG_52; REG_51 = 0; REG_52 = read value masked with 0x0FFF (narrow) or 0x1FFF (wide); REG_51 = 0. (Sub-tone setup, if any, follows here.)
7. REG_7D = mic word (factory value; 0xE93F in nicAI950's capture: gain field <5:0> = 0x3F).
8. Read REG_31; REG_31 = value with bit 1 cleared (scrambler off).
9. Read REG_40; REG_40 = (value & 0xF000) | 0x050A (deviation).
10. REG_30 = 0x0000 (narrow) or 0x0200 (wide); wait about 50 us; REG_30 = 0xC1FE (VCO calibration, PLL, PA gain, TX DSP, mic ADC).
11. The PA control word REG_36 follows on this board (0x007F or 0x0057 by selector); then the PA is ramped. [S0214 source/custom/voice_tx_registers.hpp#L90-L94] SINGLE

Ferrite's order (TX-46) matches except the mute word: REG_30 = 0 (50 us), REG_47 = 0x6142, frequency, REG_43,
sub-tone with the calibrated gain, REG_7D gain, REG_40 = (REG_40 & 0xF000) | 0x50A, then REG_50 = 0x3B18 (stock V0.29 writes it here), then REG_30 =
0x0200 or 0 (wide or narrow), about 50 us, 0xC1FE. [S0083 manual/15-transmitting.md#L145-L159] [S0084 drivers/bk4829/src/tx.rs#L66-L103] MULTI

Ferrite also reads back REG_38/39, REG_30, REG_36 and REG_3B from the TX chip before driving the PA
(a deliberate addition; stock reads nothing back). [S0083 manual/15-transmitting.md#L67] SINGLE

Derivation of the golden: frequency 446.000 MHz = 44,600,000 in 10 Hz units = 0x02A88AC0 (high 0x02A8, low 0x8AC0). Mock reads: REG_52 = 0x0292 (value written by the RX set-up), REG_31 = 0x0000, REG_40 = 0x34D2 (value after init). (0x34D2 & 0xF000) | 0x050A = 0x350A, the value nicAI950's capture writes. [S0147 Source/radio.c#L41-L53] SINGLE

```yaml golden
- name: tx_key_up_voice_rt950_narrow
  op: tx_key_up_voice
  args: {variant: rt950, hz: 446000000, narrow: true, reg7d: 0xE93F, tone: none, delay_us_after_first_reg30: 50}
  writes:
    - [0x37, 0x9D1F]
    - [0x30, 0x0000]
    - [0x47, 0x6142]
    - [0x38, 0x8AC0]
    - [0x39, 0x02A8]
    - [0x43, 0x4008]
    - [0x50, 0x3B18]
    - [0x51, 0x0000]
    - [0x52, 0x0292]
    - [0x51, 0x0000]
    - [0x7D, 0xE93F]
    - [0x31, 0x0000]
    - [0x40, 0x350A]
    - [0x30, 0x0000]
    - [0x30, 0xC1FE]
  reads:
    - [0x52, 0x0292]
    - [0x31, 0x0000]
    - [0x40, 0x34D2]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0214 source/custom/voice_tx_registers.hpp#L56-L77", "S0083 manual/15-transmitting.md#L145-L159", "S0147 Source/radio.c#L41-L53"]
- name: tx_key_up_voice_rt950_wide
  op: tx_key_up_voice
  args: {variant: rt950, hz: 446000000, narrow: false, reg7d: 0xE93F, tone: none, delay_us_after_first_reg30: 50}
  writes:
    - [0x37, 0x9D1F]
    - [0x30, 0x0000]
    - [0x47, 0x6142]
    - [0x38, 0x8AC0]
    - [0x39, 0x02A8]
    - [0x43, 0x3028]
    - [0x50, 0x3B18]
    - [0x51, 0x0000]
    - [0x52, 0x0292]
    - [0x51, 0x0000]
    - [0x7D, 0xE93F]
    - [0x31, 0x0000]
    - [0x40, 0x350A]
    - [0x30, 0x0200]
    - [0x30, 0xC1FE]
  reads:
    - [0x52, 0x0292]
    - [0x31, 0x0000]
    - [0x40, 0x34D2]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0214 source/custom/voice_tx_registers.hpp#L56-L77", "S0083 manual/15-transmitting.md#L145-L159"]
```

Derivation (wide): REG_43 word 0x3028; REG_52 mask 0x1FFF keeps 0x0292; start word 0x0200 (wide).

## 2. Voice key-up, K10 Pro stock and K1 family

K10 Pro stock chip-level order (board outputs between steps omitted): REG_43 (0x4048 narrow / 0x3028 wide), REG_24 = 0, REG_7D = 0xE940 | mic gain, REG_38, REG_39 (read back and compared),
REG_47 = 0x6042, REG_7E = 0x303E, REG_50 = 0x3B18 (0xBB18 for CW), REG_36 = 0, REG_52 = 0x028F, REG_37 = 0x9D1F, REG_30 = 0, REG_30 = 0xC1FE; then 10 ms, board outputs, 5 ms, REG_36 = PA word, 10 ms, sub-tone. [S0095 v7/board/tx_board.c#L115-L151] SINGLE
K1 firmware's TX turn-on (BK4819_TxOn_Beep) is REG_36 = 0, REG_37 = 0x9D1F, REG_52 = 0x028F, REG_30 = 0, REG_30 = 0xC1FE, preceded by REG_47 mute (0x6042), REG_7E DC filter field = 5 and REG_50 = 0x3B18. [S0005 App/driver/bk4829.c#L1177-L1208] SINGLE

```yaml golden
- name: tx_prepare_chip_k10pro
  op: tx_prepare_chip
  args: {variant: k10pro, hz: 446000000, narrow: true, mic_gain: 0x1F, cw: false}
  writes:
    - [0x43, 0x4048]
    - [0x24, 0x0000]
    - [0x7D, 0xE95F]
    - [0x38, 0x8AC0]
    - [0x39, 0x02A8]
    - [0x47, 0x6042]
    - [0x7E, 0x303E]
    - [0x50, 0x3B18]
    - [0x36, 0x0000]
    - [0x52, 0x028F]
    - [0x37, 0x9D1F]
    - [0x30, 0x0000]
    - [0x30, 0xC1FE]
  reads:
    - [0x38, 0x8AC0]
    - [0x39, 0x02A8]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0095 v7/board/tx_board.c#L115-L151"]
```

Derivation: 0xE940 | 0x1F = 0xE95F; frequency as above; the two readback values equal the written words (the source aborts on a mismatch).

## 3. Key-down

Ferrite / RT-950 stock: PA control off (clear REG_36 bit 7), then REG_30 = 0. Receive is set up by the next tune after the
unkey wait and paths. Stock holds the carrier 400 ms for tail elimination before this, waits 100 ms after PA drive 0, then writes REG_30 = 0. [S0084 drivers/bk4829/src/tx.rs#L76-L86] [S0083 manual/15-transmitting.md#L148] MULTI
K10 Pro stock: REG_36 = 0, then REG_30 = 0, REG_50 = 0xBB18, REG_36 = 0x0022. [S0095 v7/board/tx_board.c#L103-L113] SINGLE

```yaml golden
- name: tx_off_rt950
  op: tx_off
  args: {variant: rt950}
  writes:
    - [0x36, 0x007F]
    - [0x30, 0x0000]
  reads:
    - [0x36, 0x00FF]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/tx.rs#L76-L86"]
- name: tx_off_k10pro
  op: tx_off
  args: {variant: k10pro}
  writes:
    - [0x36, 0x0000]
    - [0x30, 0x0000]
    - [0x50, 0xBB18]
    - [0x36, 0x0022]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0095 v7/board/tx_board.c#L103-L113"]
```

Derivation: Ferrite clears bit 7 of the value read from REG_36 (0x00FF & ~0x0080 = 0x007F).

## 4. TX audio mute (REG_50), mic gain, deviation, PA word

| Item | Write | Conf. | Sources |
|---|---|---|---|
| Mute TX audio | REG_50 = 0xBB18 (bit 15 = AF TX mute) | MULTI | [S0005 App/driver/bk4829.c#L1065-L1068] [S0095 v7/board/tx_signals.c#L33] [S0486 p.27-28] |
| Unmute | REG_50 = 0x3B18 | MULTI | [S0005 App/driver/bk4829.c#L1070-L1073] [S0214 source/custom/voice_tx_registers.hpp#L12] |
| Mic sensitivity | REG_7D <5:0> (0.5 dB steps, 0x3F max; <6> ALC disable; reset 0x1C); K1 writes 0xE940 or the 6-bit gain (K5 writes `0xE940 | 5-bit gain`) | MULTI | [S0486 p.37] [S0005 App/radio.c#L844] [S0001 radio.c#L509] |
| Mic gain 10-12 beyond REG_7D top | REG_2C <5:0> pre-emphasis gain 37/39/42 instead of 34 | SINGLE | [S0083 manual/18-vox-mic.md#L52] |
| Deviation | REG_40 low 12 bits: 0x050A at key-up (RT-950), 0x3516 init (K1), 0x043C while an internal tone plays | MULTI | [S0214 source/custom/voice_tx_registers.hpp#L73] [S0046 openocd/fw_annotated.c#L19402] [S0084 drivers/bk4829/src/tx.rs#L28-L32] |
| PA word REG_36 | (PACTL bias << 8) \| (enable << 7) \| (gain1 << 3) \| gain2; K1 selects gain 0x08 below 280 MHz and 0x22 above; RT-950 stock writes 0x007F or 0x0057 | MULTI | [S0486 p.19-20] [S0005 App/driver/bk4829.c#L729-L750] [S0214 source/custom/voice_tx_registers.hpp#L90] [S0084 drivers/bk4829/src/tx.rs#L88-L90] |
| Data key-up audio set-up (Ferrite, for AFSK into the mic input) | REG_2B[2:0] = 100, REG_19<15> = 1 (MIC AGC off), REG_7D<6> = 1 (ALC off), REG_7D<5:0> = 0x34, REG_50<15> = 0 | SINGLE | [S0083 manual/25-aprs.md#L119] [S0083 manual/37-terminal-cps.md#L125-L128] |

```yaml golden
- name: tx_audio_mute
  op: tx_audio_mute
  args: {mute: true}
  writes:
    - [0x50, 0xBB18]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L1065-L1068", "S0095 v7/board/tx_signals.c#L36-L37"]
- name: tx_audio_unmute
  op: tx_audio_mute
  args: {mute: false}
  writes:
    - [0x50, 0x3B18]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L1070-L1073", "S0214 source/custom/voice_tx_registers.hpp#L12"]
- name: set_mic_gain_max
  op: set_mic_gain
  args: {gain: 0x3F}
  writes:
    - [0x7D, 0xE93F]
  reads:
    - [0x7D, 0xE912]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/tx.rs#L108-L112", "S0147 Source/radio.c#L51"]
- name: set_tx_deviation_stock
  op: set_tx_deviation
  args: {}
  writes:
    - [0x40, 0x350A]
  reads:
    - [0x40, 0x3516]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/tx.rs#L94-L97", "S0214 source/custom/voice_tx_registers.hpp#L73"]
- name: pa_word_k1_vhf
  op: pa_word
  args: {variant: k1, bias: 0x80, freq_10hz: 14500000}
  writes:
    - [0x36, 0x8088]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0005 App/driver/bk4829.c#L729-L750"]
- name: pa_word_k1_uhf
  op: pa_word
  args: {variant: k1, bias: 0x80, freq_10hz: 43300000}
  writes:
    - [0x36, 0x80A2]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0005 App/driver/bk4829.c#L729-L750"]
```

Derivation: mic gain RMW (0xE912 & ~0x3F) | 0x3F = 0xE93F; deviation (0x3516 & 0xF000) | 0x050A = 0x350A; K1 PA
word = (bias << 8) | 0x80 | gain with gain 0x08 for frequencies below 28,000,000 (280 MHz in 10 Hz units) and 0x22
above: 0x8000 | 0x80 | 0x08 = 0x8088, 0x8000 | 0x80 | 0x22 = 0x80A2. Sub-280 MHz threshold [S0005 App/driver/bk4829.c#L746-L748] SINGLE.

## 5. Tone and DTMF transmit

Procedure and facts: [../features/tone-generator.md](../features/tone-generator.md). Stock RT-950 modulation switch (voice to tone and back): [S0214 source/custom/voice_tx_registers.hpp#L118-L128] MULTI.

```yaml golden
- name: tx_switch_to_dtmf_1_wide
  op: tx_modulation_switch
  args: {variant: rt950, wide: true, f1: 697, f2: 1209}
  writes:
    - [0x30, 0x0200]
    - [0x71, 0x1C1C]
    - [0x72, 0x30C2]
    - [0x70, 0xC5C5]
    - [0x40, 0x343C]
    - [0x47, 0x6042]
    - [0x30, 0xC3FA]
  reads:
    - [0x40, 0x350A]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0214 source/custom/voice_tx_registers.hpp#L118-L128", "S0084 drivers/bk4829/src/tx.rs#L28-L41"]
- name: tx_switch_back_to_voice_wide
  op: tx_modulation_switch
  args: {variant: rt950, wide: true}
  writes:
    - [0x30, 0x0200]
    - [0x70, 0x0000]
    - [0x40, 0x350A]
    - [0x47, 0x6142]
    - [0x30, 0xC1FE]
  reads:
    - [0x40, 0x343C]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0214 source/custom/voice_tx_registers.hpp#L118-L128"]
- name: tone_pair_dtmf_5
  op: tones
  args: {f1: 770, g1: 0x45, f2: 1336, g2: 0x45}
  writes:
    - [0x71, 0x1F0E]
    - [0x72, 0x35E1]
    - [0x70, 0xC5C5]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/tx.rs#L158-L164", "S0001 driver/bk4819.c#L612-L616"]
- name: tone_single_1750
  op: tone_tx
  args: {hz: 1750}
  writes:
    - [0x71, 0x4694]
    - [0x72, 0x0000]
    - [0x70, 0x9700]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/tx.rs#L158-L172"]
- name: tone_burst_1750_k10pro
  op: tone_burst_prepare
  args: {variant: k10pro, word: 18067}
  writes:
    - [0x21, 0x06FD]
    - [0x24, 0x8C2E]
    - [0x50, 0xBB18]
    - [0x70, 0xC300]
    - [0x71, 0x4693]
    - [0x47, 0x6342]
    - [0x30, 0xC3FA]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0095 v7/board/tx_signals.c#L322-L335"]
```

Derivation: word(f) = (f x 1032444 + 50000) / 100000 (integer): 697 -> 7196 = 0x1C1C, 1209 -> 12482 = 0x30C2, 770 -> 7950 = 0x1F0E, 1336 -> 13793 = 0x35E1, 1750 -> 18068 = 0x4694. REG_70 = (1<<15) | (gain1 << 8) | (1<<7) | gain2: 0x8000 + 0x4500 + 0x80 + 0x45 = 0xC5C5; single tone 0x8000 + (0x17 << 8) = 0x9700. REG_40: (0x350A & 0xF000) | 0x043C = 0x343C. K10 Pro truncates, 1750 x 10.32444 = 18067.77 -> 18067 = 0x4693. The DTMF words for 770/1336 appear in the BK4819 K5 table (REG_71 0x1F0E, REG_72 0x35E1).

## 6. Local beep and sidetone

Local beep through the chip: REG_70 = 0xE000 (tone 1 gain 0x60), REG_47 = 0x6342 (route 3, tone to speaker), REG_30 = 0 then
0x0302 (AF DAC, TX DSP); REG_71 = word. [S0095 v7/board/tx_signals.c#L350-L366] SINGLE
Ferrite sidetone while sending tones: REG_47 = 0x6342; off: route 0. Ferrite no longer uses chip beeps for key beeps (they come from the MCU DAC) to avoid chip-side clicks. [S0084 drivers/bk4829/src/tx.rs#L183-L190] [S0437] SINGLE
