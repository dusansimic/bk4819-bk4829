# How the BK4819 / BK4829 is wired in practice

Applies to both chips unless stated. Radios and board data: [../radios.md](../radios.md). Odd behaviour: [../quirks.md](../quirks.md).
Tags: DS = Beken document; MULTI = two independent sources; SINGLE = one; INFER = reasoning given.

## 1. Pins that are actually used

Both chips are QFN-32 4x4 mm with an exposed pad; every other pin is NC [S0275 p.16-18], [S0455 p.10]. DS

| Pin | Function | Notes (vendor) | Typical board use | Conf. |
|---|---|---|---|---|
| 3 | VCC (digital) | BK4829 3.0-3.6 V [S0275 p.12] | 3.3 V through a ferrite bead, 10 uF + 120 nF (K5) [S0032 FB3, C62, C63, C88] | DS / SINGLE |
| 11 | VCC (analog) | same | same net as pin 3 on the K5 [S0032] | DS / SINGLE |
| 4, 5 | XO, XI | 26 MHz crystal oscillator ports | K5: XI fed from an external oscillator through 1 nF, XO decoupled only [S0032 C69, C72] | DS / SINGLE |
| 8 | EARO | earpiece output | to the audio chain (section 5) | DS |
| 13, 14 | MICN, MICP | microphone inputs | MICN fed through 0 ohm, MICP AC-grounded by 1 uF (K5) [S0032 R69, C86] | DS / SINGLE |
| 15 | LNAIN | LNA input, single-ended | 100 pF DC block (K5 [S0531]); datasheets recommend 4.7 pF (BK4819 Rev.1.0 [S0455 p.4]) or 100 pF (BK4829 [S0275 p.9]); DC level at the pin is about 0 V in RX [S0455 p.4] | DS |
| 17 | PAOUT | PA output, single-ended, -5 to +8 dBm programmable | 16 pF (K5 [S0032 C96]) into an external 3-stage PA chain (section 4) | DS / SINGLE |
| 18 | VRAMP | programmable PA bias output 0-3.2 V | RC filter 880 nF to ground (K5 [S0531]) | DS / SINGLE |
| 25, 26, 27 | SCK, SCN, SDATA | 3-wire control interface | MCU via 1 kohm series resistors (K5 [S0531]) | DS / SINGLE |
| 28-32, 1, 2 | GPIO0-GPIO6 | internal pull-down on each; names differ between documents (section 3) | RF path switches, LEDs, interrupt out | DS |
| 33 | exposed pad | ground | | DS |

The BK4829 datasheet quotes RX 18-580 / 760-1160 MHz and a supply current of 49 mA (RX), 43 mA (TX), 30 uA power-down [S0275 p.12-13]. DS.
Output power -5 to +8 dBm "depends on output matching and register settings" [S0275 p.14]. DS

## 2. Control bus (3-wire SPI) as wired

- Lines: SCK, SCN (chip select, active low), SDATA (bidirectional) [S0275 p.17]. DS
- Frame: SCN low; 8-bit command (bit 7 = 1 for read, address in 6:0); then 16 data bits MSB first; SCN high [S0275 p.15 timing diagrams];
  K5 driver: write is address byte then two data bytes, read sets 0x80 on the address and then clocks 16 bits with SDA switched to input
  [S0001 driver/bk4819.c#L96-L125]. MULTI (also [S0095 docs/pinmap.md#L216-L219], [S0125 docs/HARDWARE.md#L120])
- Timing limits (BK4829): SCK up to 8 MHz, high/low >= 25 ns, SDATA setup to SCK rising 20 ns, hold 10 ns, SCK falling to output valid 2-25 ns,
  1 us between the end of the address and the next rising edge, rise/fall <= 10 ns [S0275 p.14-15]. DS
- Data is sampled on the rising SCK edge by the chip; reads are driven by the chip after the address byte [S0275 p.15], [S0065 docs/rf.md#L30]. MULTI
- In the field the bus is bit-banged with MCU GPIO at very different rates: about 250 kHz on the Talkpod [S0195 docs/hardware.md#L101],
  about 100 kHz (5 us half periods) in the RT-950 Pro stock firmware while a replacement firmware uses 3.0 us for reads and 1.5 us for writes
  [S0083 manual/37-terminal-cps.md#L186], 1 us half periods on the K5 [S0001 driver/bk4819.c#L77-L86], 2 us half periods on the K10 Pro
  [S0095 v7/board/bk4829.c#L80-L119]. SINGLE per radio
- Two chips on one radio: either a shared clock/data bus with separate SCN lines (RT-950 Pro [S0096 include/rt950_pinmap.h#L73-L79]) or fully separate buses
  (RT-880 [S0080 src/driver/bk4819.cpp#L13-L26]). SINGLE per radio
- The BK1080 FM chip may share the BK4819 SDA pin when its clock line idles low (RT-470X, Talkpod A36) [S0070 docs/bk1080.md#L18-L21]. SINGLE
- The BK4829 frame in the RT-950 Pro driver is described as 24 bits with direction "decided by SDA after the command byte" while its own helper writes bit 7 = 0 for write
  and 1 for read; the comment contradicts the helper [S0096 src/drivers/bk4829.c#L6-L9], [S0096 src/drivers/bk4829.c#L159-L175]. The helper behaviour matches the K5 convention; treat the comment as inaccurate. INFER

## 3. GPIO pins and REG_33

### 3.1 Two numbering schemes

The chip has seven GPIO pins. Documents number them in opposite directions:

| Pin | Legacy name (BK4819 datasheet Rev.1.0 2018, KiCad/real schematics, all open firmware) | Doc name (BK4819 datasheet 2021, BK4819 Registers V1.1, BK4829 datasheet and Registers Table) | REG_33 output value bit | REG_33 output disable bit | Function-select nibble (0 = plain high/low) |
|---|---|---|---|---|---|
| 28 | GPIO0 | GPIO6 | 6 | 14 | REG_35[11:8] |
| 29 | GPIO1 | GPIO5 | 5 | 13 | REG_35[7:4] |
| 30 | GPIO2 | GPIO4 | 4 | 12 | REG_35[3:0] |
| 31 | GPIO3 | GPIO3 | 3 | 11 | REG_34[15:12] |
| 32 | GPIO4 | GPIO2 | 2 | 10 | REG_34[11:8] |
| 1 | GPIO5 | GPIO1 | 1 | 9 | REG_34[7:4] |
| 2 | GPIO6 | GPIO0 | 0 | 8 | REG_34[3:0] |

Evidence for the pin names: legacy [S0455 p.10]; doc names [S0461 p.15-16], [S0275 p.16-17], [S0486 p.16-19], [S0466 p.5, p.10-12]. DS
Evidence that firmware uses the legacy names with output bit = 0x40 >> legacy_n: [S0001 driver/bk4819.c#L203-L205], [S0001 driver/bk4819-regs.h#L98-L103],
[S0095 v7/board/bk4829.c#L148], [S0080 src/driver/bk4819.cpp#L860], [S0546 platform/drivers/GPIO/gpio_bk4819.c#L17-L19] (also uses output-disable mask 0x4000 >> n and reads inputs from REG_0A with 0x0040 >> n [S0546 platform/drivers/GPIO/gpio_bk4819.c#L87]). MULTI
Firmware that writes the function-select nibbles uses the same pin-to-nibble relation: legacy 0..2 to REG_35[11:8], [7:4], [3:0]; legacy 3..6 to REG_34[15:12], [11:8], [7:4], [3:0]
[S0211 reconstructed/radio/bk4819.c#L355-L371]. SINGLE, consistent with DS
REG_51 bit 14 ("GPIO0 input for CDCSS" in the doc numbering) is named GPIO6/PIN2 in the DualTachyon lineage, again legacy [S0466 p.19], [S0001 driver/bk4819-regs.h#L289]. MULTI
A developer of a BK4829 firmware noticed "the order of the PIOs" differs from the BK4819 documents [S0428]. SINGLE
Convert with `doc_n = 6 - legacy_n`. Everything below the table uses legacy names for pin roles and gives the REG_33 bit explicitly.

### 3.2 REG_33 semantics and init values

- Reset value: output-disable bits 14:8 all 1 (outputs off) and value bits 6:0 all 0 [S0466 p.10-12]. DS
- Reading back: GPIO input levels are in REG_0A bits 6:0 (doc numbering) [S0466 p.5]. DS
- K5 init writes 0x9000: this enables outputs for pins 28, 29, 31, 32, 1, 2 and keeps pin 30 (legacy GPIO2) output-disabled; the same 0x9000 is used by the K1
  [S0001 driver/bk4819.c#L65-L66], [S0005 App/driver/bk4829.c#L198-L200]. MULTI (same lineage; also the K10 uses 0x8000 [S0095 v7/board/bk4829.c#L210]).
- The K1 vs K10 vs RT-890 init values differ: RT-890 writes 0x1F00 (outputs disabled for pins 30, 31, 32, 1, 2; pins 28, 29 enabled) [S0225 driver/bk4819.c#L217],
  the DB25-D PRO writes 0x0003 on the main chip then 0x0000 [S0173 docs/spec/hardware-db25d.md#L229]. SINGLE each
- Firmware keeps a software copy of the output levels (a global 16-bit state) and rewrites the whole register for every change instead of reading it back
  [S0001 driver/bk4819.c#L200-L209], [S0080 src/driver/bk4819.cpp#L859-L869]; some drivers read-modify-write REG_33 instead [S0225 driver/bk4819.c#L356-L376],
  [S0065 docs/rf.md#L117-L119], [S0211 reconstructed/radio/bk4819.c#L357-L361]. Both work, so REG_33 is readable. MULTI
- REG_33 bit 7 is undocumented but used by the RT-890 as a third filter-select line [S0225 driver/bk4819.c#L28-L30]; the vendor tables list only bits 14:8 and 6:0. SINGLE
- A firmware writing `REG_33[15:14]` as a modulation selector is reported in the RT-950 Pro code base [S0096 src/app/radio.c#L379-L389]; those bits are not a modulation selector
  in the vendor table (bit 14 is "GPIO6 output disable", bit 15 is undocumented). INFER, treat as unverified. See [../quirks.md](../quirks.md#3-quirks-in-gpio-and-reg_33-handling).

### 3.3 GPIO roles by radio

| Radio | Legacy GPIO0 (pin 28) | GPIO1 (29) | GPIO2 (30) | GPIO3 (31) | GPIO4 (32) | GPIO5 (1) | GPIO6 (2) | Conf. |
|---|---|---|---|---|---|---|---|---|
| UV-K5 / K6 | RX path enable | PA enable (PA supply rail switch) | to MCU PB14, pull-up 10 kohm | UHF path (LNA) | VHF path (LNA) | LED (see conflict) | LED | MULTI [S0001 driver/bk4819-regs.h#L98-L103], [S0032], [S0531] |
| UV-K1 / K5 V3 | RX enable | PA enable | n/a | UHF LNA | VHF LNA | LED | LED (colours reversed) | SINGLE [S0005 App/driver/bk4819-regs.h#L138-L143] |
| UV-K10 Pro | RX enable | TX path enable | n/a | UHF filter (REG_33 bit 3) | VHF filter (bit 2) | LED/aux (bit 5) | module enable (bit 0) | SINGLE [S0095 v7/board/tx_board.c#L107-L145], [S0095 v7/board/bk4829.c#L37-L40], [S0095 v7/board/bk4829.c#L946] |
| RT-890 | not used | not used | not used | not used | not used | UHF filter select (bit 5, low = on) | VHF filter select (bit 6, low = on); bit 7 third select | SINGLE [S0225 driver/bk4819.c#L28-L30] |
| RT-880 chip 1 | DCS-detect input | UHF RX | VHF RX | VHF TX | UHF TX | UHF-800 RX | HF RX | SINGLE [S0080 src/driver/bk4819-regs.h#L112-L118] |
| RT-1000 Pro | HF RX (bit 0 in value bits) | UHF-800 RX (bit 1) | UHF TX (bit 2) | VHF TX (bit 3) | VHF RX (bit 4) | UHF RX (bit 5) | n/a | SINGLE [S0065 docs/rf.md#L119-L137] |
| RT-470X | n/a | n/a | n/a | UHF TX (mask 0x08) | VHF TX (mask 0x04) | n/a | n/a | SINGLE [S0070 docs/hardware.md#L100-L105] |
| Talkpod A36 (HWVER02) | n/a | n/a | n/a | n/a | TX UHF (REG_33 bit 2 high) | n/a | n/a | SINGLE [S0195 docs/hardware.md#L137-L147] |
| Retevis C62 | VHF RX (low = on) | UHF RX (low = on) | VHF TX | UHF TX | PA enable | pulsed during switch-off | n/a | SINGLE [S0211 reconstructed/radio/bk4819.h#L19-L26] |
| DB25-D PRO | LO chip pin 1 = RX band flag; main chip pin 2 = TX band flag (high = VHF) | | | | | | | SINGLE [S0173 docs/spec/hardware-db25d.md#L221] |
| TD-H3, RT-950 Pro | not used for RF switching | | | | | | | SINGLE [S0125 docs/HARDWARE.md#L49-L53], [S0084 firmware/src/board.rs#L11-L22] |

Notes: RT-1000 and RT-880 use the same bit-to-role assignment, which makes the pair MULTI for that assignment [S0065 docs/rf.md#L119-L137], [S0080 src/driver/bk4819-regs.h#L112-L118].
The RT-470X source itself warns that an earlier reading used 1<<n instead of 0x40>>n [S0070 docs/hardware.md#L105]. SINGLE

### 3.4 Functions the GPIO pins can output instead of a level

REG_34/REG_35 nibbles select: 0 high/low (REG_33), 1 interrupt, 2 squelch, 3 VOX, 4 CTCSS/CDCSS comparison result, 5 CTCSS result, 6 CDCSS result,
7 tail detection, 8 DTMF/5-tone symbol received, 9 CTCSS/CDCSS digital wave [S0466 p.12]. DS
Used in practice: RT-880 reads GPIO0 as DCS detect [S0080 src/driver/bk4819-regs.h#L112]; the TD-H3 wires the interrupt pin to the MCU but never uses it
[S0125 docs/HARDWARE.md#L45]; the K5 wires pin 30 to the MCU through a pull-up [S0531]. SINGLE

## 4. RF front end

### 4.1 Band switching

- The chip has a single RX input (LNAIN) and a single TX output (PAOUT); VHF and UHF paths are external and selected by the host [S0275 p.9]. DS
- Split frequency used to select paths: 280 MHz on the K5/K1/K10 family (frequency in 10 Hz units compared with 28,000,000), 300 MHz on the C62, Talkpod A36,
  RT-470X (294.9 MHz in one note) and RT-950 Pro, 64 MHz or 18 MHz for HF paths on the Radtel multi-band radios
  [S0001 driver/bk4819.c#L379-L387], [S0095 v7/board/bk4829.c#L256], [S0211 stock-firmware-report.md#L177-L180], [S0195 docs/hardware.md#L137-L138],
  [S0070 docs/hardware.md#L96-L98], [S0083 manual/13-multi-slot.md#L53]. MULTI that the split is somewhere in 280-300 MHz; the exact value is a board choice
- K5 receive path: one 2SC3356-class LNA per band, filters, PIN diodes steering into LNAIN; the GPIO3/GPIO4 outputs bias the band switches through UMC4N
  digital-transistor pairs (Q19 with Q14, Q21 with Q17) [S0032], [S0522 p.2]. SINGLE (the exact diode network was not traced)
- With the legacy GPIO3 and GPIO4 both low no receive path is selected; the K5 code writes this state for "no path" [S0001 driver/bk4819.c#L383-L387]. SINGLE
- The K5 PA enable (legacy GPIO1) also switches the P-FET Q15 that powers the PA bias op-amp rail (net U8C_V+) [S0032 R108, Q16, R107, Q15]. SINGLE
- Two-chip radios: the RT-950 Pro uses chip 0 for VHF and chip 1 for UHF plus an HF path via a mechanical relay [S0084 firmware/src/board.rs#L22-L23]; the RT-880 uses
  chip 1 for the primary receive and TX [S0080 src/driver/bk4819.cpp#L891-L912]. SINGLE per radio

### 4.2 Transmit chain and power control

- Chain on the K5/K1: BK4819/BK4829 PAOUT -> small-signal RF transistor (2SC3356 / 2SC4226 class) -> 2SK3078 driver -> RD02LUS2 final -> low-pass filters with
  PIN-diode steering -> antenna [S0522 p.3], [S0440], [S0032 Q4, Q5, Q8]. SINGLE (three independent descriptions of the same parts: MULTI for the part list)
- Power is set by REG_36: bits 15:8 PA bias output 0-3.2 V (VRAMP), bit 7 PA control enable, remaining bits gain fields [S0466 p.12-13], [S0486 p.19]. DS
  The K5 writes bias << 8 | 0x80 | gain with gain 0x08 below 280 MHz and 0x22 above; idle value is 0x0022 [S0001 driver/bk4819.c#L301-L318], [S0001 driver/bk4819.c#L42].
  The Talkpod uses gain 0xFF (high) / 0xD7 (low) with bias from calibration; 0x007F means PA off [S0195 docs/hardware.md#L164-L174]. SINGLE
- Some radios do not use REG_36 for power: the C62 sets an APC voltage with a 100 kHz PWM on a MCU pin [S0211 stock-firmware-report.md#L186-L195]; the TD-H3 uses a PWM bias
  on P4.1 and never writes REG_36 [S0125 docs/HARDWARE.md#L56], [S0125 docs/HARDWARE.md#L120]; the RT-950 Pro and the RT-890 use extra MCU outputs for a DAC drive and a bias LDO
  [S0084 firmware/src/board.rs#L11-L21], [S0225 driver/pins.h#L54-L55]; the DB25-D PRO keeps REG_36 at 0xBF and sets power elsewhere [S0173 docs/spec/hardware-db25d.md#L222]. SINGLE per radio
- Order of enables at key-up, K5: RX path disabled, set frequency, TX prepare (REG_37 = 0x1D0F, REG_52 = 0x028F, REG_30 = 0 then REG_30 = 0xC1FE), wait 10 ms,
  select band path (GPIO3/GPIO4), PA enable high, wait 5 ms, write REG_36 bias, wait 10 ms, then sub-audio [S0001 radio.c#L666-L681]. SINGLE; the K10 uses the same order with the same
  delays [S0095 v7/board/tx_board.c#L139-L150]. MULTI (not independent of the K5 lineage in intent, written from a stock disassembly)
- Order at key-up, Talkpod: path to TX before the chip keys up, PA power written last [S0195 docs/hardware.md#L161-L162]. Order at key-up, RT-950 Pro replacement firmware: PA drive 0, all path pins
  clear, relay and settle, TX path, BK4829 TX, register read-back, PA ramp [S0083 manual/15-transmitting.md#L135]. SINGLE per radio
- At key-down: PA off first, then REG_30 = 0, then path off [S0195 docs/hardware.md#L159]; K10: REG_36 = 0, PA enable off, REG_30 = 0 / REG_50 / REG_36 = 0x0022, then RX path back
  [S0095 v7/board/tx_board.c#L105-L113]. SINGLE per radio

### 4.3 Components named by teardowns (informational)

PIN diodes: KDS114, 1SS381 (K5), BA592, BA277, HSC277 (C62, RT-950); RF transistors: 2SC4226, 2SC3356 (K5 stages), 2SC3357 (RT-950 driver); MOSFETs: 2SK3078, RD02LUS2, HTL7G06 (RT-950)
[S0032], [S0524 p.1], [S0525 p.1], [S0440]. SINGLE

## 5. Audio path

- Speaker: EARO (pin 8) is a line-level output (146 mVrms typ. in the BK4829 table [S0275 p.13]); boards add an RC network and a volume pot before a class-AB/BTL amplifier
  (LM4898/LN4898 on K5, K1, C62; TDA2822L on TD-H3; two amplifier enables on RT-950 Pro) [S0032 U4], [S0523 p.1], [S0526 p.1], [S0125 docs/HARDWARE.md#L143], [S0084 firmware/src/board.rs#L28]. SINGLE per radio
- K5 values: 680 ohm + 100 nF + 1 kohm into the volume pot, amplifier shutdown from MCU PC4 through 1 kohm [S0032 R62, C71, R63, R38]. The MCU-controlled amplifier enable is PC4 on the K6 (DP32G030) and
  PA8 on the K1 [S0129 docs/hardware-uvk1.md#L61]. SINGLE
- Microphone: electret (K5 MK1) or headset jack into MICN/MICP; MICP AC-grounded [S0032], [S0531]. SINGLE
- FM broadcast chip (BK1080, RDA5807M) audio is mixed into the amplifier chain, not through the BK4819 [S0211 fm-audio-path.md], [S0125 docs/HARDWARE.md#L143]; on the K10 Pro the broadcast path
  is selected with a REG_33 bit [S0095 v7/board/bk1080.c#L111]. SINGLE per radio
- K5 "audio-out mod": a 100 nF capacitor in the EARO branch to give a raw audio tap for digital modes [S0531]. SINGLE
- On the RT-950 Pro, the DAC on the MCU (PA4) feeds the speaker amplifier directly for key beeps, with REG_47 muting the chip while the beep plays [S0083 manual/32-sound.md#L41]. SINGLE
- AC coupling between the FM demodulator output and the modem/audio network on the RT-950 Pro removes low-frequency content: POCSAG with long runs of one bit failed through the audio path
  [S0083 manual/27-decoders.md#L47]. SINGLE
- The K1 FSK modem output is AC-coupled in the BK4829 itself: transmitted FSK with long runs of the same bit loses deviation, so NRZ POCSAG cannot be sent with the FSK modem [S0436]. SINGLE (SDR measurement)

## 6. Clock and supply

- Crystal: default 26 MHz, tolerance +/-2.5 ppm over all conditions, parallel resonant; C1 and C2 to ground with a trimmer Cvar; Cpar about 1 pF; the same oscillator clocks the digital part
  [S0275 p.8-10], [S0455 p.4-5]. DS
- Registers describe the oscillator: REG_3B[15:0] default 0x5880 (5 Hz per LSB), REG_3C[15:8] default 0x4F, REG_3C[7:6] mode 00 = 13 MHz, 01 = 19.2 MHz, 10 = 26 MHz; 0x4F5880 x 5 Hz = 26 MHz
  [S0466 p.14], [S0486 p.21]. DS (the arithmetic is ours: 0x4F5880 = 5,200,000)
- The C62 firmware probes REG_3B and expects 0x5880 as a chip-present check [S0211 stock-firmware-report.md#L173-L175]. SINGLE
- Tone frequency words are scaled for 26 MHz (Hz x 10.32444 for REG_71/72), CTCSS words by 20.64888 [S0001 driver/bk4819.c#L459], [S0208 docs/fd6818-registers.md#L13]. MULTI
- Board implementations of the 26 MHz source:
  - active 4-pin oscillator module coupled to XI through 1 nF (K5 [S0032 U10, C69]; K1 "26M" module [S0523 p.1]; C62 with 50 kohm control trimmer on VC [S0525 p.1]; RT-950 Pro single module shared by two chips with 50 kohm trimmer [S0524 p.1]);
  - TCXO of 2.5 ppm or better on the Pilot Kit board [S0529 p.8]. SINGLE per board
- Radio supply: the chip supply is a 3.3 V rail; no board source shows operation from 2.6 V, which only the 2018 datasheet permits [S0455 p.6], [S0275 p.12]. DS
- Decoupling seen on the K5: ferrite bead into VCC, 1.2 uF near the bead, 120 nF + 10 uF + 10 uF on the chip supply, 120 nF on one NC pin, 18 nF and 1 uF on the microphone pins [S0531]. SINGLE
- No clock output: no source describes a BK4819/BK4829 clock-out pin; XO is not used as an output on any board examined. SINGLE (absence of evidence)

## 6a. Cross-checks of the K5 board (block diagram and schematic render)

- Block diagram v0.1 (Sept 2022, "draft"): the DP32G030 MCU controls the BK4819 (one control link), the BK4819 sends speaker audio to the LN4898 amplifier and takes microphone audio from the microphone path; the TX output of the BK4819 goes through three transistor stages (buffer, driver, final), a V/U switch to separate UHF and VHF low-pass filter branches, a second V/U switch and the RX/TX switch to the antenna jack; the receive path runs antenna, RX/TX switch, V/U switch, per band filter-transistor-filter-diode chain, V/U switch and back into the BK4819 RX pin; the BK1080 FM receiver is tapped from the receive chain after the first filter of the VHF branch, is controlled by the MCU and sends its audio to the audio amplifier. Other blocks: BL24C64 EEPROM on the MCU, USB jack through the XS5822 charger to the battery. [S0391 p.1] SINGLE
- The PNG render of the PCB R51-V1.4 reversal (Rev. 0.9, April 2024) shows the same topology as the KiCad project used in sections 1-6: the BK4819 is labelled a half-duplex TDD FM transceiver, with a pre-driver, driver and final RF amplifier on PAOUT, diode-switched band filters driven from BK4819 GPIO nets, and an MCU labelled as the 32G030 part. Pin-level facts in this document come from the KiCad netlist [S0032] rather than the image. [S0521] SINGLE (image-only; consistency check)

## 7. Variations at a glance

| Aspect | K5 / K6 | K1 / K5 V3 | RT-950 Pro | RT-880 | C62 | TD-H3 |
|---|---|---|---|---|---|---|
| RF chips | 1 x BK4819 | 1 x BK4829 | 2 x BK4829 | 2 x BK4819 | 1 x BK4819 | 1 x BK4819 |
| Band-switch driver | BK GPIO3/4 | BK GPIO3/4 | MCU pins | BK GPIO (chip 1) | BK GPIO0/1/2/3 | MCU pins |
| PA control | REG_36 bias, BK GPIO1 | same | MCU DAC + selects | not extracted | MCU PWM APC | MCU PWM APC |
| Clock | oscillator module | oscillator module | shared module | not extracted | oscillator module | not extracted |
| FM chip | BK1080 | BK1080 | none (SI4732 for HF) | SI4732 | BK1080 | RDA5807M |
| LED outputs | BK GPIO5/6 | BK GPIO5/6 | MCU | MCU | MCU | MCU |

See also (source conflicts): [C010](../conflicts.md#c010) GPIO numbering (pin to GPIOn label and register bits); [C011](../conflicts.md#c011) LED colours on pin 1 / pin 2 (K5 and K1); [C013](../conflicts.md#c013) Talkpod A36 MCU and RT-950 Pro RF-select polarity.
