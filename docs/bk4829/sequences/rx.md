# BK4829 receive sequences

Atomic receive operations with golden vectors, taken from stock-derived BK4829 firmware. The
frequency write (REG_38 low word, then REG_39 high word, 10 Hz units) is owned by the
set-frequency page; this page covers everything around it. Differences to BK4819 receive:
[../diff-vs-bk4819.md](../diff-vs-bk4819.md) sections 4-8.

## 1. Turn receive on and off

Two stock orders exist, both MULTI-sourced for the final register state REG_30 = 0xBFF1
(VCO calibration, RX link, AF DAC, PLL/VCO, RX DSP on; the bit 15 0-to-1 transition recalibrates
the VCO):

- K1 / K10 Pro family: REG_37 = 0x9F1F, REG_30 = 0x0000, REG_30 = 0xBFF1. [S0046 openocd/fw_annotated.c#L19520-L19527] [S0005 App/driver/bk4829.c#L855-L878] [S0237 docs/bk4829-uvk1-v3-profile.md] MULTI
- RT-950 Pro: REG_37 = 0x9F1F first (during the receive set-up), REG_30 = 0x0200 (AF DAC only), wait about 50 us, REG_30 = 0xBFF1. [S0084 drivers/bk4829/src/lib.rs#L363-L372] [S0083 manual/12-squelch.md#L79-L80] [S0083 manual/33-power-battery.md#L53] [S0096 src/drivers/bk4829.c#L297-L308] MULTI

The BK4819 K5 receive turn-on is the same except REG_37 = 0x1F0F. [S0001 driver/bk4819.c#L361-L374] SINGLE

Ferrite's full order for a tune (SQL-18.9): REG_37 = 0x9F1F, REG_30 = 0, frequency, bandwidth
(REG_43), squelch thresholds if changed, demodulator, sub-tone, then receive on. A receiving chip
retuned with only the frequency changed gets the frequency, changed thresholds, the sub-tone
detector, then REG_30 = 0x0200 / 0xBFF1 and never REG_30 = 0 or REG_37, because clearing REG_30
bit 9 (AF DAC) clicks in the shared speaker amplifier. [S0083 manual/12-squelch.md#L79-L80] [S0437] SINGLE

```yaml golden
- name: rx_on_k1
  op: rx_on
  args: {variant: k1}
  writes:
    - [0x37, 0x9F1F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0046 openocd/fw_annotated.c#L19520-L19527", "S0005 App/driver/bk4829.c#L855-L878"]
- name: rx_on_rt950
  op: rx_on
  args: {variant: rt950, delay_us_between: 50}
  writes:
    - [0x30, 0x0200]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L363-L372", "S0096 src/drivers/bk4829.c#L255-L262", "S0083 manual/33-power-battery.md#L53"]
- name: rx_off
  op: rx_off
  args: {}
  writes:
    - [0x30, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L404-L406", "S0005 App/driver/bk4829.c#L1130-L1134"]
```

## 2. Channel bandwidth (REG_43)

Words and their meaning on BK4829: [../features/filters-bandwidth.md](../features/filters-bandwidth.md).

```yaml golden
- name: set_bandwidth_wide
  op: set_bandwidth
  args: {width: wide}
  writes:
    - [0x43, 0x3028]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L408-L409", "S0005 App/driver/bk4829.c#L686-L694", "S0214 source/custom/voice_tx_registers.hpp#L11"]
- name: set_bandwidth_narrow_rt950
  op: set_bandwidth
  args: {width: narrow, variant: rt950}
  writes:
    - [0x43, 0x4008]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L408-L409", "S0214 source/custom/voice_tx_registers.hpp#L11"]
- name: set_bandwidth_narrow_k1
  op: set_bandwidth
  args: {width: narrow, variant: k1}
  writes:
    - [0x43, 0x4048]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L695-L702", "S0095 v7/board/tx_board.c#L122"]
```

## 3. Demodulator selection

FM and AM differ in REG_31 bit 0, REG_42, REG_2A, REG_2B and (K1 stock) REG_2F. REG_42 is not in
the BK4829 vendor table. Ferrite sets these after any AF filter change because the demodulator
write rewrites REG_2B.

| Item | FM | AM | Conf. | Sources |
|---|---|---|---|---|
| REG_31 bit 0 | cleared | set | MULTI | [S0084 drivers/bk4829/src/lib.rs#L631-L639] [S0046 openocd/fw_annotated.c#L19028-L19036] [S0046 openocd/fw_annotated.c#L19118-L19126] |
| REG_42 | 0x6B5A | 0x6F5C | MULTI | same |
| REG_2A | 0x7400 | 0x7434 | MULTI | same |
| REG_2B | 0x0000 | Ferrite 0x0500, K1 stock 0x0400 | CONFLICT ([C046](../../conflicts.md#c046)) | [S0084 drivers/bk4829/src/lib.rs#L634] [S0046 openocd/fw_annotated.c#L19034] |
| REG_2F (K1 stock) | 0x9890 | 0x9990 | SINGLE | [S0046 openocd/fw_annotated.c#L19035] [S0046 openocd/fw_annotated.c#L19125] [S0046 openocd/fw_annotated.c#L1885-L1890] |
| REG_43 | wide/narrow words | stock AM keeps 0x3028 (RT-950) or 0x345C (K1 preset) | SINGLE | [S0083 manual/09-vfo.md#L39] [S0005 App/driver/bk4829.c#L711-L720] |

```yaml golden
- name: demod_fm_rt950
  op: set_demodulator
  args: {mode: fm, variant: rt950}
  writes:
    - [0x31, 0x0000]
    - [0x42, 0x6B5A]
    - [0x2A, 0x7400]
    - [0x2B, 0x0000]
  reads:
    - [0x31, 0x0000]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L631-L639", "S0046 openocd/fw_annotated.c#L19118-L19126"]
- name: demod_am_rt950
  op: set_demodulator
  args: {mode: am, variant: rt950}
  writes:
    - [0x31, 0x0001]
    - [0x42, 0x6F5C]
    - [0x2A, 0x7434]
    - [0x2B, 0x0500]
  reads:
    - [0x31, 0x0000]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L631-L639", "S0046 openocd/fw_annotated.c#L19028-L19036"]
- name: demod_am_k1_stock
  op: set_demodulator
  args: {mode: am, variant: k1_stock}
  writes:
    - [0x31, 0x0001]
    - [0x42, 0x6F5C]
    - [0x2A, 0x7434]
    - [0x2B, 0x0400]
    - [0x2F, 0x9990]
  reads:
    - [0x31, 0x0000]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0046 openocd/fw_annotated.c#L19028-L19036", "S0046 openocd/fw_annotated.c#L1885-L1890"]
- name: demod_fm_k1_stock
  op: set_demodulator
  args: {mode: fm, variant: k1_stock}
  writes:
    - [0x31, 0x0000]
    - [0x42, 0x6B5A]
    - [0x2A, 0x7400]
    - [0x2B, 0x0000]
    - [0x2F, 0x9890]
  reads:
    - [0x31, 0x0001]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0046 openocd/fw_annotated.c#L19118-L19126", "S0046 openocd/fw_annotated.c#L1885-L1890"]
```

Derivation: the read value of REG_31 in each vector is a mock; the write value is (read & ~1) for FM
and (read | 1) for AM. REG_31 bit 3 (compander) is untouched by these operations.

## 4. AF route, receive level

REG_47 = 0x6042 | (route << 8); stock always writes the low byte 0x42 (route 1 = normal AF out,
2 = tone out, 0 = mute; keyed voice uses 0x6142). With only the route field changed (keeping the
power-on 0x6040) no receive audio reached the speaker on the RT-950 Pro. REG_48 for receive:
RT-950 stock uses 0xB2BF (gain1 0, gain2 field 0x2B, DAC gain 15; the start-up 0xB3FF is hotter and
distorted). K1 stock leaves 0x33A8 from init and lets the user set REG_48 <9:4> and <3:0>. [S0084 drivers/bk4829/src/lib.rs#L154-L162] [S0084 drivers/bk4829/src/lib.rs#L412-L424] [S0083 manual/32-sound.md#L32] [S0046 openocd/fw_annotated.c#L18869] [S0005 App/driver/bk4829.c#L1537-L1543] MULTI

```yaml golden
- name: af_route_normal
  op: set_af_route
  args: {route: normal}
  writes:
    - [0x47, 0x6142]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L412-L424", "S0046 openocd/fw_annotated.c#L18869"]
- name: af_route_mute
  op: set_af_route
  args: {route: mute}
  writes:
    - [0x47, 0x6042]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L412-L424", "S0005 App/driver/bk4829.c#L840-L846"]
- name: af_route_tone_rx
  op: set_af_route
  args: {route: tone}
  writes:
    - [0x47, 0x6242]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L412-L424"]
- name: af_gain_rx_rt950
  op: set_rx_audio_level
  args: {variant: rt950}
  writes:
    - [0x48, 0xB2BF]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L162", "S0083 manual/32-sound.md#L32"]
```

Derivation: route values come from 0x6042 | (route << 8) with route 1, 0, 2.

## 5. Squelch thresholds and delay

Feature page: [../features/squelch.md](../features/squelch.md). The arguments below are the vendor reset
values (RSSI open 0x48 / close 0x46, ex-noise open 0x2E / close 0x2F, glitch open 0x08 / close 0x20). [S0486 p.39] DS

```yaml golden
- name: squelch_program_k1_order
  op: program_squelch
  args: {variant: k1, rssi_open: 0x48, rssi_close: 0x46, noise_open: 0x2E, noise_close: 0x2F, glitch_open: 0x08, glitch_close: 0x20}
  writes:
    - [0x70, 0x0000]
    - [0x4D, 0xA020]
    - [0x4E, 0x6F08]
    - [0x4F, 0x2F2E]
    - [0x78, 0x4846]
    - [0x47, 0x6042]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L760-L840", "S0046 openocd/fw_annotated.c#L19499-L19506"]
- name: squelch_program_rt950_order
  op: program_squelch
  args: {variant: rt950, rssi_open: 0x48, rssi_close: 0x46, noise_open: 0x2E, noise_close: 0x2F, glitch_open: 0x08, glitch_close: 0x20}
  writes:
    - [0x78, 0x4846]
    - [0x4F, 0x2F2E]
    - [0x4D, 0xA020]
    - [0x4E, 0x3808]
  reads:
    - [0x4D, 0xA004]
    - [0x4E, 0x3815]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L437-L442"]
- name: squelch_open_delay_0
  op: set_squelch_open_delay
  args: {delay: 0}
  writes:
    - [0x4E, 0x0815]
  reads:
    - [0x4E, 0x3815]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L448-L453", "S0083 manual/12-squelch.md#L69"]
- name: squelch_open_delay_3
  op: set_squelch_open_delay
  args: {delay: 3}
  writes:
    - [0x4E, 0x3815]
  reads:
    - [0x4E, 0x0815]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L448-L453", "S0214 source/custom/voice_rx.hpp#L22"]
```

Derivation: K1 words = 0xA000 | glitch_close, 0x6F00 | glitch_open, (noise_close << 8) | noise_open,
(rssi_open << 8) | rssi_close. Ferrite RMW: (read & ~0x00FF) | glitch for REG_4D and REG_4E; the delay is
(read & ~0xF000) | (d << 12). The K1 REG_4E word 0x6F08 equals the vendor reset value.

## 6. Readouts

RSSI: dBm = REG_67<8:0> / 2 - 160 (same on BK4819). Ex-noise REG_65<6:0>, glitch REG_63<7:0>. Interrupts:
read REG_0C; when bit 0 is set write REG_02 = 0 (acknowledge) and read REG_02 for the flags. [S0486 p.34] [S0084 drivers/bk4829/src/lib.rs#L457-L498] [S0005 App/driver/bk4829.c#L1512-L1520] MULTI
Discard the first RSSI read after a retune on K1 spectrum and scanner code. [S0237 docs/bk4829-upstream-evidence.md] SINGLE

```yaml golden
- name: read_rssi_dbm
  op: read_rssi_dbm
  args: {}
  writes: []
  reads:
    - [0x67, 0x0050]
  result: -120
  order_matters: true
  confidence: DS
  sources: ["S0486 p.34", "S0084 drivers/bk4829/src/lib.rs#L457-L460"]
- name: read_interrupt_flags
  op: read_interrupts
  args: {}
  writes:
    - [0x02, 0x0000]
  reads:
    - [0x0C, 0x0001]
    - [0x02, 0x0008]
  result: 0x0008
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L491-L498"]
```

Derivation: raw 0x0050 = 80, 80 / 2 - 160 = -120 dBm. Flag value 0x0008 = bit 3 "squelch found".

## 7. Frequency counter scan (REG_32, REG_0D, REG_0E)

Frequency scan (counter): REG_32 <15:14> scan time (00 0.2 s, 01 0.4 s, 10 0.8 s, 11 1.6 s), <0> enable;
REG_0D<15> busy, REG_0D<10:0> and REG_0E<15:0> give the frequency in 10 Hz units; the input must be
above about -40 dBm per the BK4819 TRM. BK4829 stock writes 0x8245 (0.8 s) to start and 0x8244 to stop; K1 and K5 code write 0x0245 / 0x0244. [S0486 p.8] [S0486 p.15] [S0463 p.37] [S0084 drivers/bk4829/src/lib.rs#L165-L166] [S0005 App/driver/bk4829.c#L1580-L1600] [S0001 driver/bk4819.c#L783-L788] MULTI

```yaml golden
- name: freq_scan_start_rt950
  op: freq_scan
  args: {on: true, variant: rt950}
  writes:
    - [0x32, 0x8245]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L165-L166", "S0084 drivers/bk4829/src/lib.rs#L644-L646"]
- name: freq_scan_start_k1
  op: freq_scan
  args: {on: true, variant: k1}
  writes:
    - [0x32, 0x0245]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L1580-L1600", "S0001 driver/bk4819.c#L783-L788"]
- name: freq_scan_read
  op: freq_scan_result
  args: {}
  writes: []
  reads:
    - [0x0D, 0x0001]
    - [0x0E, 0x2345]
  result: 745650
  order_matters: true
  confidence: DS
  sources: ["S0486 p.8", "S0084 drivers/bk4829/src/lib.rs#L650-L657"]
```

Derivation: result Hz = ((0x0001 & 0x7FF) << 16 | 0x2345) x 10 = 74565 x 10 = 745650 Hz.

## 8. DTMF decoder enable

Set up with sixteen REG_09 writes (see [init.md](init.md) coefficient list), REG_24 = 0x87FF (Ferrite), REG_70 = 0xC5C5 and REG_3F bit 11. The detector shares REG_70 with tone TX and the FSK modem; DTMF and SAME cannot share a chip. [S0084 drivers/bk4829/src/lib.rs#L562-L576] [S0083 manual/27-decoders.md#L33] SINGLE
