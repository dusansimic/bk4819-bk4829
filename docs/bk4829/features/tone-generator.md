# Tone generator, beeps and DTMF (BK4829)

## Summary

REG_70/71/72 and the tone word formulas are the same as on the BK4819. What differs in
practice is how stock BK4829 firmware drives them: tones on air use REG_30 = 0xC3FA, the
deviation of a generated tone is set by REG_40 (not by the tone gain), the first tone after
entering tone transmit swells with an about 80 ms time constant, and REG_70 is a shared
resource between tone TX, the DTMF detector and the FSK modem. BK4819 page
`docs/bk4829/features/tone-generator.md`: **applies for registers and formulas**, read this page
for behaviour. [S0486 p.35] [S0466 p.22-23] DS

## Registers involved

[REG_70](../registers/REG_70.md), [REG_71](../registers/REG_71.md), [REG_72](../registers/REG_72.md),
[REG_30](../registers/REG_30.md), [REG_40](../registers/REG_40.md), [REG_47](../registers/REG_47.md),
[REG_50](../registers/REG_50.md), [REG_24](../registers/REG_24.md), [REG_09](../registers/REG_09.md),
[REG_0B](../registers/REG_0B.md), [REG_3F](../registers/REG_3F.md).

| Register | Field | Meaning | Conf. | Sources |
|---|---|---|---|---|
| REG_70 | <15> / <14:8> | tone 1 enable / gain | DS | [S0486 p.35] |
| REG_70 | <7> / <6:0> | tone 2 enable / gain (the same generator and gain drive FSK) | DS | [S0486 p.35] |
| REG_71 | <15:0> | tone 1 and scrambler frequency word = f x 10.32444 (26 MHz) | DS | [S0486 p.35] |
| REG_72 | <15:0> | tone 2 and FSK rate word = f x 10.32444 | DS | [S0486 p.35] |
| REG_47 | <11:8> | 2 = tone out for RX (enable tone 1 first), 3 = beep out for TX (enable tone 1 first, REG_03[9] = 1) | DS | [S0486 p.26] |

Frequency words: Hz x 1.032444 x 10, rounded: 697 -> 7196 (0x1C1C), 770, 852, 941, 1209 -> 12482
(0x30C2), 1336, 1477, 1633; 1000 Hz -> 10324 (0x2854, the reset value of REG_72), 1200 -> 12389 (0x3065),
1750 -> 18068, 2200 -> 22714, 2400 -> 24779 (0x60CB; truncation gives 24778 = 0x60CA). [S0084 drivers/bk4829/src/lib.rs#L271-L277] [S0214 source/custom/voice_tx_registers.hpp#L112-L114] [S0438] MULTI
K10 Pro stock truncates (1750 Hz -> 18067). [S0095 v7/board/tx_signals.c#L322-L340] SINGLE

## Procedure: send tones on air (stock RT-950 order)

1. Enter tone transmit: REG_30 = 0x0200 (wide) or 0x0000 (narrow), wait about 50 us. [S0214 source/custom/voice_tx_registers.hpp#L120-L121] [S0084 drivers/bk4829/src/tx.rs#L66-L70] MULTI
2. REG_71 = word(f1) and REG_72 = word(f2) (for a single tone f2 may be 0). [S0214 source/custom/voice_tx_registers.hpp#L122-L123] SINGLE
3. REG_70 = 0xC5C5 for a DTMF pair (both gains 0x45) or 0x9700 for a single tone (tone 1 gain 0x17, stock V0.29; V0.27 used 0xBC00 = gain 0x3C, about 8 dB louder). [S0214 source/custom/voice_tx_registers.hpp#L124] [S0084 drivers/bk4829/src/tx.rs#L34-L39] MULTI
4. REG_40 = (REG_40 & 0xF000) | 0x043C while the tone plays; back to 0x050A when it ends. [S0214 source/custom/voice_tx_registers.hpp#L124] [S0084 drivers/bk4829/src/tx.rs#L28-L32] MULTI
5. REG_47 = 0x6042 (tone mode: sidetone route 0 not used; Ferrite uses 0x6342 = route 3 to hear it) or 0x6142 for normal voice. [S0214 source/custom/voice_tx_registers.hpp#L126] [S0084 drivers/bk4829/src/tx.rs#L41] SINGLE
6. REG_30 = 0xC3FA (mic ADC off, AF DAC on); voice uses 0xC1FE. [S0214 source/custom/voice_tx_registers.hpp#L12] [S0214 source/custom/voice_tx_registers.hpp#L127] [S0084 drivers/bk4829/src/tx.rs#L11-L12] MULTI

Ending the tone: REG_70 = 0, deviation back, REG_30 back to 0xC1FE. A cut in mid-tone left the
generator running after unkey in Ferrite until the unkey wrote REG_70 = 0 and the modem off. [S0437] [S0084 drivers/bk4829/src/tx.rs#L175-L180] SINGLE

Golden: [../sequences/tx.md](../sequences/tx.md).

## Behaviour facts

| Fact | Conf. | Sources |
|---|---|---|
| The deviation of a generated tone is set by REG_40, not by REG_70 gain. Measured on wide FM (Ferrite black radio): with REG_40 low bits 0x50A, 800 Hz 1.82 kHz, 1000 Hz 2.43, 1200 Hz 3.04, 1500 Hz 3.89, 2475 Hz 4.30 kHz; 0x43C is 0.595 of 0x50A; narrow halves. Deviation follows about REG_40^2.8 and rises with frequency through the voice path's pre-emphasis. | SINGLE | [S0083 manual/16-tones.md#L62-L63] [S0084 drivers/bk4829/src/tx.rs#L27-L32] [S0083 manual/37-terminal-cps.md#L132] |
| After entering tone transmit the first tone swells (time constant about 80 ms, 90 % at about 190 ms); later tones are steady. Ferrite starts tone sequences with 200 ms of silence in tone transmit so the first step is at full level. | SINGLE | [S0083 manual/16-tones.md#L56] |
| The tone generator is phase continuous: AFSK/CPFSK made from it has constant carrier phase across tone changes. | SINGLE | [S0048 README.md#L25-L27] |
| Mic path: the BK4829 mic path high-passes hard below about 300 Hz (an EQ boosting up to 24 dB below 300 Hz was fitted for digital voice). | SINGLE | [S0048 README.md#L62] |
| REG_70 shared: tone transmit, DTMF detection (REG_70 = 0xC5C5 written for detection) and the FSK modem use the same register; Ferrite introduced an owner table so a decoder's set-up never lands on a keyed chip (an unwanted 1000 Hz and 3300 Hz pair under voice was found before). | SINGLE | [S0437] [S0083 manual/15-transmitting.md#L156] [S0084 drivers/bk4829/src/lib.rs#L562-L576] |
| REG_30 bit 9 is the AF DAC: clearing it clicks in the shared speaker amplifier even through a muted chip, so a retune must not write REG_30 = 0 while audio is open. K1 CW code keeps AF DAC on for the same reason ("toggling it causes the BK4829 pop"). | SINGLE | [S0437] [S0534 App/driver/bk4829.c#L1162-L1169] |
| CW on K1 (briand fork): key-down writes REG_30 = AF DAC + disc + PLL (VCO calibration off) then 0xC1FE-derived TX word with mic ADC off so VCO_CALIB goes 0 to 1 and the PLL relocks; sidetone suppression writes REG_71 = 0 rather than REG_70 = 0 to avoid a pop. | SINGLE | [S0534 App/driver/bk4829.c#L1301-L1316] [S0534 App/driver/bk4829.c#L794-L800] |
| 2/3-tone CW experiment (superogira): REG_70 = 0xFFFF with REG_71 = f x 3 x 10.3 and REG_72 = third of it. | SINGLE | [S0537 App/driver/bk4829.c#L1431-L1440] |
| AFSK from the tone generator (K6v3/K1 APRS firmware): begin = mute TX audio, route AF to mute (or to beep for a local monitor), REG_70 = 0x8000 \| (gain << 8) with gain 66 (0xC200), REG_71 = tone word for the first tone, enable the TX link, unmute; each bit then only rewrites REG_71 (1200 Hz mark, 2200 Hz space, 833 us per bit by blocking delay); end = mute, REG_70 = 0, REG_30 = 0xC1FE, unmute. Defaults: 500 ms settle before the preamble, 200 flag bytes preamble, 16 trailer flags. The author lists "no phase-continuous AFSK" as a limitation (direct tone switching may distort edges); this is a caveat, not a measurement, and the vendor says the tone generator is phase continuous. | SINGLE | [S0124 App/driver/bk4829.c#L1436-L1458], [S0124 APRS_TX_ONLY_IMPROVEMENTS.md] |
| True-CW firmware origin (NR7Y): the CW build skips REG_30 = 0 on RX turn-on and TX turn-on, keeping AF DAC, discriminator and PLL on, and writes REG_71 = 0 instead of REG_70 = 0 to silence the sidetone; it also skips repeated REG_47 writes when the route would change only between sidetone and mute (the firmware's route-2 "ALAM" sidetone is, per its comment, internally muted when tones are off). VCO calibration must still go 0 to 1 across the two TX writes or the PLL keeps the old (RX-shifted) frequency. Same facts as the briand fork rows above. | SINGLE | [S0135 App/driver/bk4829.c#L794-L800], [S0135 App/driver/bk4829.c#L862-L870], [S0135 App/driver/bk4829.c#L901-L912], [S0135 App/driver/bk4829.c#L1160-L1167], [S0135 App/driver/bk4829.c#L1287-L1304] |

## DTMF

| Fact | Conf. | Sources |
|---|---|---|
| DTMF pairs: rows 697, 770, 852, 941 Hz; columns 1209, 1336, 1477, 1633 Hz; row tone in REG_71, column tone in REG_72 (K5/K1 order for digits: 1 = 697/1209 ... 0 = 941/1336). | MULTI | [S0084 drivers/bk4829/src/tx.rs#L211-L218] [S0005 App/driver/bk4829.c#L1302-L1344] |
| Detector set-up: REG_09 written sixteen times (index in bits 15:12, coefficients 0x6F 0x6B 0x67 0x62 0x50 0x47 0x3A 0x2C 0x41 0x37 0x25 0x17 0xE4 0xCB 0xB5 0x9F), then REG_24 and REG_70. REG_24 value differs: Ferrite 0x87FF (detect), K1 EnableDTMF 0x8C7E with REG_21 = 0x06D8, RT-950 TX paths 0x87DF, K10 Pro 0x8C2E with REG_21 = 0x06FD. | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L138-L141] [S0084 drivers/bk4829/src/lib.rs#L562-L576] [S0046 openocd/fw_annotated.c#L19046-L19050] [S0095 v7/board/tx_signals.c#L13-L15] |
| Symbol received: REG_0B<11:8> (0..15 = 0-9, A-D, *, # in the order "0123456789ABCD*#"); interrupt REG_02/REG_3F bit 11. DTMF and SAME cannot share a chip (same tone register and interrupt flags). | MULTI | [S0486 p.6-7] [S0084 drivers/bk4829/src/lib.rs#L578-L586] [S0083 manual/27-decoders.md#L33] [S0083 manual/27-decoders.md#L41] |
| DTMF detection is turned off (REG_70 = 0) before every key-up and re-armed by the receive tick after retune. | SINGLE | [S0083 manual/15-transmitting.md#L156] |

## Variants between implementations

| Item | K5 baseline | K1 | RT-950 stock | Conf. | Sources |
|---|---|---|---|---|---|
| Single TX tone gain (REG_70) | 96 (TransmitTone), 96 / 28 (beep) | 66 | 0x17 (V0.29), 0x3C (V0.27) | SINGLE | [S0001 driver/bk4819.c#L443-L450] [S0001 driver/bk4819.c#L694-L697] [S0005 App/driver/bk4829.c#L1371-L1395] [S0214 source/custom/voice_tx_registers.hpp#L124] |
| DTMF TX gains | 83 each (0xD3D3) | 0x43 each (0xC3C3) | 0x45 each (0xC5C5) | SINGLE | [S0001 driver/bk4819.c#L961] [S0005 App/driver/bk4829.c#L1266] [S0214 source/custom/voice_tx_registers.hpp#L124] |
| Local beep (tone to speaker) | REG_30 0x0302 | same | K10 Pro: REG_30 = 0 then 0x0302, REG_47 0x6342, REG_70 0xE000, REG_71 = 5162 | SINGLE | [S0001 driver/bk4819.c#L452-L456] [S0095 v7/board/tx_signals.c#L350-L362] |

## Open questions

- Is the first-tone swell a chip property or a property of the tone path ramp (not seen on BK4819 in these sources)?
- The deviation law for tones against REG_40 on other boards.
