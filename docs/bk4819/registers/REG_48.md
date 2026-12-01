---
reg: 0x48
chip: bk4819
name: AF RX gain and DAC gain
access: RW
reset: 0x33CF
documented_by_vendor: true
---

# REG_48: AF RX gain 1/2 and AF DAC gain

Receive-audio level: a coarse attenuator (Gain1), a fine 0.5 dB/step gain (Gain2, 0 = mute) and a DAC gain (about 2 dB/step). Reset 0x33CF [S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:10 | AF_RX_GAIN1 | RW | 0b00 | 00 = 0 dB, 01 = -6 dB, 10 = -12 dB, 11 = -18 dB | DS | [S0466 p.18], [S0463 p.10] |
| 9:4 | AF_RX_GAIN2 | RW | 0x3C | -26 dB to +5.5 dB in 0.5 dB steps; 0x00 = mute (0x3F = max) | DS | [S0466 p.18], [S0003 driver/bk4819.c#L70-L90] |
| 3:0 | AF_DAC_GAIN | RW | 0xF | DAC gain applied after Gain1 and Gain2, about 2 dB/step; 0xF = max, 0x0 = min | DS | [S0466 p.18] |
| 15:12 | (undocumented) | RW | 0x3 | Firmware writes 0xB (11) here: "unknown 0..15" | MULTI | [S0003 driver/bk4819.c#L70-L90], [S0040 bk4819/src/registers.rs#L1041-L1060] |

BK4829 differs: Gain2 range is -28 dB to +3.5 dB [S0486 p.26-27] DS.

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xB3A8 | K5 init and AM receive: top nibble 0xB, Gain1 0, Gain2 58 (0x3A), DAC 8 | MULTI | [S0001 driver/bk4819.c#L46], [S0001 app/app.c#L351], [S0003 driver/bk4819.c#L88] |
| 0xB000 \| (volume<<4) \| dac | FM receive: user volume as Gain2, user DAC gain | SINGLE | [S0001 app/app.c#L354-L357] |
| 0xB3FF | Stock RT-470X init (Gain2 0x3F, DAC 0xF), replaced when audio output is selected | SINGLE | [S0070 docs/core-reference.md#L245] |
| 0xB3B4 | Stock Retevis C62 AF RX gain | SINGLE | [S0211 reconstructed/radio/bk4819.c#L172] |
| 0xB000 \| VOL_GAIN<<4 \| DAC_GAIN | Vendor demo: VOL_GAIN 59 (0x3B), DAC 15, 0xB000 base | SINGLE | [S0086 src/bk_driver.c#L57], [S0086 inc/bk_include.h#L86] |
| 0 | Muting (all gains minimum) used by scan/live-seek code | SINGLE | [S0080 src/driver/bk4819.cpp#L852] |
| 0xB2BF | Stock RT-950 Pro (BK4829) receive level: Gain2 -4.5 dB, DAC 15 | SINGLE | [S0084 crates/ferrite-radio/src/chip.rs#L59] |
| 0x820F | RT-470X custom firmware: received audio (Gain1 0, Gain2 0x20, DAC 0xF; the volume is the analog knob); top nibble 0x8 instead of 0xB | SINGLE | [S0069 core/drivers/bk4819.c#L131-L134] |
| 0xB8F5 | RT-470X custom firmware: alert beeps and local tones on the speaker (Gain1 0b10 = -12 dB, Gain2 0x0F, DAC 5) | SINGLE | [S0069 core/drivers/bk4819.c#L131-L134] |

## Notes

- Spectrum code reads and restores REG_48 together with REG_47/7E/43 [S0003 app/spectrum.c#L217-L231].
- Related: [REG_47](REG_47.md) (output select), [REG_7D](REG_7D.md).
- agrif/uvk5-rust types the same fields (DAC gain 3:0 reset 0xF, Gain2 9:4 reset 0x3C, Gain1 11:10 reset 0, bits 15:12 "unknown" reset 0x3; whole register reset 0x33CF) and builds 0xB3A8 (DAC 8, Gain2 58, Gain1 0, top nibble 11) in its test. Independent lineage, agrees. [S0040 bk4819/src/registers.rs#L661-L691], [S0040 bk4819/src/registers.rs#L1041-L1060] MULTI
- Kezii/rQuansheng types the same fields from the vendor SVD (not independent); it leaves bits 15:12 as undocumented. [S0116 cross/rquansheng/src/bk4819/regs.rs#L1288-L1303] DS
- Talkpod stock (BK4819) writes REG_48 = 0xB00F | (gain << 4) with the gain taken from calibration data (separate wide and narrow values); a gain set too high clips at any volume setting because the volume control follows this stage. [S0195 docs/hardware.md#L131-L133] SINGLE
