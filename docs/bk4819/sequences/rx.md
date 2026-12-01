# Receive sequences (BK4819)

Register-level recipes for entering and leaving receive. Feature background:
[modulation](../features/modulation.md), [squelch](../features/squelch.md), [audio-rx](../features/audio-rx.md),
[agc](../features/agc.md), [spectrum-scan](../features/spectrum-scan.md). BK4829 values differ (REG_37, REG_30 words and
others); see the BK4829 sequence pages.

## REG_30 mode word bit patterns

[REG_30](../registers/REG_30.md) enables the blocks of the transceiver. Bits (vendor, BK4819) [S0463 p.25], [S0466 p.9-10]. DS:

| Bit(s) | Function | Conf. | Sources |
|---|---|---|---|
| 15 | VCO calibration enable (pulsing it clear then set re-calibrates the VCO) | DS | [S0463 p.25], [S0466 p.9] |
| 14 | undocumented, 1 in all TX words; 0 in RX words | MULTI | [S0001 driver/bk4819.c#L537], [S0546 platform/drivers/baseband/BK4819.h#L31] |
| 13:10 | RX link enable (LNA, mixer, PGA, ADC): 1111 enable | DS | [S0463 p.25], [S0466 p.9] |
| 9 | AF DAC enable | DS | [S0463 p.25], [S0466 p.9] |
| 8 | per application note "DISC mode disable" (1 = disabled = normal demodulator); firmware names it "enable disc mode" | CONFLICT ([C021](../../conflicts.md#c021)) | [S0027 p.20], [S0001 driver/bk4819-regs.h#L222] |
| 7:4 | PLL/VCO enable: 1111 | DS | [S0463 p.25], [S0466 p.9] |
| 3 | PA gain enable | DS | [S0463 p.25], [S0466 p.9] |
| 2 | MIC ADC enable | DS | [S0463 p.25], [S0466 p.10] |
| 1 | TX DSP enable | DS | [S0463 p.25], [S0466 p.10] |
| 0 | RX DSP enable | DS | [S0463 p.25], [S0466 p.10] |

Words in use (all computed from the bit list; sources confirm the numeric values):

| Word | Bits set | Use | Conf. | Sources |
|---|---|---|---|---|
| 0x0000 | none | idle / sleep (write before changing mode) | MULTI | [S0001 driver/bk4819.c#L514-L517], [S0132 docs/bk4819.md#L26] |
| 0xBFF1 | 15, 13:10, 9, 8, 7:4, 0 | FM receive (VCO cal, RX link, AF DAC, PLL/VCO, RX DSP) | MULTI | [S0001 driver/bk4819.c#L374], [S0225 driver/bk4819.c#L281-L285], [S0546 platform/drivers/baseband/BK4819.c#L163], [S0083 manual/21-scope.md#L41] |
| 0xBDF1 | as 0xBFF1 with bit 9 clear | receive with AF DAC off | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L125-L128] |
| 0x0200 | 9 | AF DAC on only; used as the first write of the RX word or to "re-trigger" before | MULTI | [S0225 driver/bk4819.c#L281-L285], [S0546 platform/drivers/baseband/BK4819.c#L162], [S0075 src/driver/bk4819.c#L433-L450] |
| 0xC1FE | 15, 14, 8, 7:4, 3, 2, 1 | voice TX (VCO cal, PLL/VCO, PA gain, MIC ADC, TX DSP) | MULTI | [S0001 driver/bk4819.c#L537], [S0225 driver/bk4819.c#L590-L601], [S0235 nicfw/bk4819/bk4819.c#L388], [S0546 platform/drivers/baseband/BK4819.c#L171-L178] |
| 0xC3FA | as 0xC1FE with bit 9 set and bit 2 clear | TX with tone / DTMF (no mic ADC, AF DAC on) | MULTI | [S0225 driver/bk4819.c#L507-L535], [S0235 nicfw/bk4819/bk4819.c#L276] |
| 0x0302 | 9, 8, 1 | tone output in RX / "AF DAC + DISC + TX DSP" | MULTI | [S0001 driver/bk4819.c#L936-L940], [S0225 driver/bk4819.c#L507-L520] |
| 0xBEF1 | as 0xBFF1 with bit 8 clear | AFIK inference for receive | SINGLE | [S0132 docs/bk4819.md#L31] |

## REG_37 power blocks

| Word | Meaning | Conf. | Sources |
|---|---|---|---|
| 0x1D0F | init and TX: DSP voltage 001, all LDO selects 2.7 V except RF LDO select 2.4 V (bit 9 = 0), reserved bit 3 = 1, DSP, XTAL, band gap on | MULTI | [S0001 driver/bk4819.c#L41], [S0001 driver/bk4819.c#L534], [S0225 driver/bk4819.c#L590-L594], [S0546 platform/drivers/baseband/BK4819.c#L56] |
| 0x1F0F | receive: as above with RF LDO select 2.7 V (bit 9 = 1) | MULTI | [S0001 driver/bk4819.c#L361], [S0225 driver/bk4819.c#L281-L284], [S0546 platform/drivers/baseband/BK4819.c#L160] |
| 0x1D00 | sleep (blocks off, LDO selects kept) | MULTI | [S0001 driver/bk4819.c#L475], [S0086 src/bk4819_ll.c#L437-L444] |

Field meaning from [S0466 p.13-14]; the vendor lists `<3>` as reserved and the firmware sets it. DS for fields, MULTI for values.

## Procedure: enter receive (K5)

1. Program squelch thresholds, mute AF route (see [squelch](../features/squelch.md)).
2. `REG_37 = 0x1F0F`.
3. `REG_30 = 0x0000`.
4. `REG_30 = 0xBFF1`.

Variant used by RT-890 OEFW, OpenRTX, hawk5 and Ferrite (K1): after `REG_37`, write `REG_30 = 0x0200`, then `0xBFF1`
(RT-890 inserts 10 ms before the 0x0200 write) [S0225 driver/bk4819.c#L281-L285], [S0546 platform/drivers/baseband/BK4819.c#L158-L164].
Receive is complete when `REG_30 = 0xBFF1`; the VCO calibration runs because bit 15 goes high with the PLL enabled. The first
write to `REG_38/39` must precede the final `REG_30` write (AFIK: frequency words are written between the neutral and the mode
write) [S0132 docs/bk4819.md#L24-L30]. Order established for BK4819 by DualTachyon, `RADIO_SetupRegisters`: set bandwidth,
mic gain, frequency, squelch (which ends in receive turn-on), RF filter GPIO, `REG_48`, then sub-audio and interrupts
[S0001 radio.c#L478-L600].

## Procedure: retune while receiving

Write `REG_38/39`, then retrigger the VCO: clear `REG_30<15>` and write the original word back (OneOfEleven
`set_rf_frequency(trigger_update)`), or write `REG_30 = 0x0000` and then the saved word (spectrum code), or
`0x0200` then the saved word ("precise") [S0002 driver/bk4819.c#L580-L592], [S0003 app/spectrum.c#L257-L265],
[S0075 src/driver/bk4819.c#L433-L450]. SINGLE each. On the BK4829 a retune must not write `REG_30 = 0` while audio is
open (click in the shared amplifier) [S0437].

## Procedure: leave receive / go idle

- Idle: `REG_30 = 0` [S0001 driver/bk4819.c#L514-L517]. SINGLE
- Sleep: `REG_30 = 0`, then `REG_37 = 0x1D00` (about 200-300 uA vendor figure) [S0001 driver/bk4819.c#L472-L476], [S0463 p.23], [S0455 p.7].
- Resume receive after a TX or tone: `REG_70 = 0` (tones off), `REG_47 = 0x6040` (AF muted), `REG_50 = 0x3B20` (TX unmute),
  `REG_30 = 0`, `REG_30 = 0xBFF1` [S0001 driver/bk4819.c#L478-L493]. SINGLE

## Golden vectors

Vectors list the register writes the operation must produce, in order. `reads` are values the mock bus returns for
register reads, in order of use.

```yaml golden
- name: rfa_rx_turn_on_k5
  op: rx_turn_on
  args: {}
  writes:
    - [0x37, 0x1F0F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 driver/bk4819.c#L346-L376", "S0003 driver/bk4819.c#L792-L811"]
- name: rfa_rx_turn_on_af_dac_first
  op: rx_turn_on_af_dac_first
  args: {}
  writes:
    - [0x37, 0x1F0F]
    - [0x30, 0x0200]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0225 driver/bk4819.c#L281-L285", "S0546 platform/drivers/baseband/BK4819.c#L158-L164", "S0083 manual/21-scope.md#L41"]
- name: rfa_idle
  op: idle
  args: {}
  writes:
    - [0x30, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L514-L517", "S0086 src/bk4819_ll.c#L162-L168"]
- name: rfa_sleep
  op: sleep
  args: {}
  writes:
    - [0x30, 0x0000]
    - [0x37, 0x1D00]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L472-L476", "S0086 src/bk4819_ll.c#L437-L444"]
- name: rfa_resume_rx_after_tx_or_tone
  op: turn_off_tones_turn_on_rx
  args: {}
  writes:
    - [0x70, 0x0000]
    - [0x47, 0x6040]
    - [0x50, 0x3B20]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0001 driver/bk4819.c#L478-L493", "S0003 driver/bk4819.c#L1043-L1059"]
- name: rfa_retune_with_vco_retrigger_145_5MHz
  op: set_frequency_retrigger
  args: {hz: 145500000}
  # freq word = 145500000 / 10 = 14550000 = 0x00DE03F0 -> REG_38 = 0x03F0, REG_39 = 0x00DE.
  # Procedure (OneOfEleven set_rf_frequency with trigger): write low, write high, read REG_30,
  # write it back with bit 15 cleared, write the original value back. Mock REG_30 = 0xBFF1.
  writes:
    - [0x38, 0x03F0]
    - [0x39, 0x00DE]
    - [0x30, 0x3FF1]
    - [0x30, 0xBFF1]
  reads:
    - [0x30, 0xBFF1]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0002 driver/bk4819.c#L580-L592", "S0003 app/spectrum.c#L257-L265"]
- name: rfa_set_af_gain_k5_stock_defaults
  op: set_af_gain
  args: {gain1: 0, gain2: 58, dac: 8}
  # REG_48 = 0xB000 | (gain2 << 4) | dac = 0xB000 | 0x3A0 | 0x8 = 0xB3A8 (calibration defaults 58 and 8).
  writes:
    - [0x48, 0xB3A8]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 app/app.c#L351-L358", "S0001 board.c#L749-L750", "S0002 driver/bk4819.c#L93-L96", "S0075 src/driver/bk4819.c#L1228-L1235"]
```

## Open questions

- Which bit combination is the true minimum for receive (the 0x0200 pre-write purpose)?
- Meaning of REG_30<14> and <8> (vendor and firmware names disagree).
