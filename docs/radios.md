# Radios, modules and boards that use the BK4819 / BK4829

Hardware context only. Register meanings live in `docs/bk4819/` and `docs/bk4829/`; how the chip is
wired in practice is in [common/hardware-integration.md](common/hardware-integration.md); odd chip
behaviour is in [quirks.md](quirks.md).

Conventions used here:

- "Legacy GPIO n" = the numbering of the 2018 BK4819 datasheet, the community schematics and nearly
  every firmware (pin 28 = GPIO0 ... pin 32 = GPIO4, pin 1 = GPIO5, pin 2 = GPIO6). "Doc GPIO n" = the
  numbering of the 2021+ vendor documents (pin 28 = GPIO6 ... pin 2 = GPIO0). The conversion is
  `doc = 6 - legacy`. See [hardware-integration.md section 3](common/hardware-integration.md#3-gpio-pins-and-reg_33).
- "(SCH)" = read from a schematic; "(FW)" = read from firmware source or a firmware disassembly note.
- Schematic page numbers are 1-based PDF pages. KiCad sources were evaluated by extracting the net
  list with our own throw-away script (not a tool from the repository), so cite them by file.

## 1. Summary matrix

| Radio / board | Maker | RF chip(s) | MCU | Bus pins (CS/SCN, SCK/SCL, SDA) | FM-broadcast / extra receiver | Firmware projects (catalog) | Schematic / teardown sources | Conf. |
|---|---|---|---|---|---|---|---|---|
| UV-K5 (V1), UV-K5(8), UV-K6, UV-5R Plus | Quansheng | 1x BK4819 (some units reportedly a pin-compatible clone, "Qinlong 3601A") | DP32G030 | PC0, PC1, PC2 (SCN, SCL, SDA), 1 kohm series resistors | BK1080 | S0001, S0002, S0003, S0004, S0040, S0086, S0116, S0129 (K6 target) | S0032 (KiCad), S0517/S0521 (render), S0522, S0531, S0258 (wiki) | MULTI |
| UV-K5 "V2" | Quansheng | BK4819 | PY32F030 (per forum and a fagci port) | GPIOB bits 3, 4, 5 (SCN, SCK, SDA) | BK1080 | S0044 | none | SINGLE |
| UV-K5 V3, UV-K1 (all variants) | Quansheng | 1x BK4829 | PY32F071 | PF9 (CS), PB8 (SCL), PB9 (SDA) | BK1080 (SI4732 retrofit possible) | S0005 and its forks, S0046, S0076, S0129, S0132, S0136, S0170, S0237 | S0523 (vendor-style print), S0440 (teardown), S0398 (wiki) | MULTI |
| UV-K10 Pro | Quansheng | BK4829 (owner-reported part identity) | PY32F071 | PF9 (CS), PF5 (SCK), PF6 (SDIO) | SI4732 or BK1080 board variants | S0095 | none | SINGLE |
| TK11 | Quansheng | forum: channel A on BK4829, channel B on BK4819 (two chips) | not stated | not stated | none stated | S0414 (thread) | none | SINGLE |
| RT-890 | Radtel | 1x BK4819 | AT32F421 | PB8 (CS), PB9 (SCL), PB5 (SDA) | BK1080 | S0225, S0269, S0235 | none | SINGLE |
| RT-880 / iRadio UV-98 | Radtel | 2x BK4819 | AT32F423 | chip 1: SCN PA8, SCK PF6, SDA PC9; chip 2: SCN PC7, SCK PC8, SDA PC6 | SI4732 | S0080 | none | SINGLE |
| RT-860 / iRadio UV-88 | Radtel | BK4819 | PY32F040 | not extracted | SI4732 | S0079 | S0421 (thread) | SINGLE |
| RT-470X, Talkpod A36SE/A36plus (same stock family) | Radtel / Talkpod | 1x BK4819 | AT32F421C8T7 | PA2 (SCK), PA3 (SDA), PC13 (CS) | BK1080 (SDA shared with BK4819 SDA on PA3) | S0070, S0195 | none | SINGLE |
| A36Plus (alt. firmware project) | Talkpod | 1x BK4819 | GD32F3x0 (project files) | PA2 (SCK), PA3 (SDA), PC13 (CS) | BK1080 | S0108 | none | CONFLICT ([C013](conflicts.md#c013)) (MCU) |
| RT-1000 Pro | Radtel | 1x BK4819 | AT32F435 (inferred) | PC9 (SCK), PC8 (SCN), PC7 (SDA) | SI47xx on I2C2 (PB10/PB11) | S0065 | none | SINGLE |
| RT-950 / RT-950 Pro | Radtel | 2x BK4829 (chip 0 VHF, chip 1 UHF + HF path) | AT32F403A | shared SCK PE10, SDA PE11; CS PE8 (chip 0), PE15 (chip 1) | SI4732 (I2C PB6/PB7) | S0096, S0214, S0084, S0083, S0147, S0048 | S0524 (RF sheet) | MULTI |
| RT-920 | Radtel | BK4829 | not stated | not stated | SI4732 | none (forum only: S0313, S0414, S0417) | none | SINGLE |
| C62, C2, UV58 | Retevis / Radtel | 1x BK4819 | ListenAI CSK6011B (C62) | SCK PA13, SDA PA7, SCN PA8 | BK1080 | S0157, S0211, S0546 | S0525, S0526 (C62), S0527 (C2/UV58) | MULTI |
| TD-H3 | TIDRADIO | 1x BK4819 | CMS8S6990-family 8051 (marked TA3782F) | P5.4 (SCK), P5.3 (SCN), P5.2 (SDA) | RDA5807M (not BK1080) | S0125 | schematic read by S0125 (not in the cache) | SINGLE |
| DB25-D PRO (batch DBB) | Radioddity | 2x BK4819 (main + local oscillator of a superhet, IF 51.550 MHz) | HR_C7000 | not extracted | none | S0173 | none | SINGLE |
| Pilot Kit expansion board V4.6 / V4.7 / V4.9 | Pilot Kit (hobby) | 1x BK4819, RX only (PAOUT unused) | RP2040 base (V4.6/V4.7), ESP32-P4 (V4.9) | V4.9: SCN GPIO29, SCK GPIO30, SDATA GPIO47 | PCM1808 I2S ADC on EARO | S0144 | S0529, S0530 | SINGLE |
| Bare chip modules / dev | n/a | BK4819 or BK4829 | Arduino, ESP32, STM32F103 | board dependent | n/a | S0009, S0224, S0144 | S0029 (JLCPCB part listing for BK4829, QFN-32 4x4 mm) | SINGLE |

Chip package and supply (vendor): QFN-32 4x4 mm for both chips [S0275 p.16]; BK4829 VDD 3.0-3.6 V
[S0275 p.12] (BK4819 Rev.1.0: 2.6-3.6 V [S0455 p.6]; BK4819 v1.0 2021: 3.0-3.6 V [S0461 p.11]). DS

## 2. Radio by radio

### 2.1 Quansheng UV-K5 family (BK4819, DP32G030)

- Chip count 1, MCU DP32G030 (U2 in the KiCad file) [S0032 Quansheng_UV-K5_PCB_R51-V1.4.kicad_sch]. MULTI
- Bus (SCH): BK4819 SCN pin 26 -> DP32G030 PC0 (pin 26), SCK pin 25 -> PC1 (pin 27), SDATA pin 27 -> PC2
  (pin 28), each through a 1 kohm series resistor (R52, R51, R53) [S0032, S0531]. (FW) the same pins
  [S0001 driver/gpio.h#L52-L54], [S0040 k5firmware/src/main.rs#L129-L133], [S0116 cross/rquansheng/src/bin/app.rs#L141]. MULTI
- Revision note: the V2 board (PY32F030) uses GPIOB bits 3/4/5 for SCN/SCK/SDA [S0044 bus/bk4819-bus.c#L5-L7]. SINGLE
- GPIO map (legacy numbering, see hardware-integration.md): GPIO0 RX path enable, GPIO1 PA enable (switches the
  PA supply rail), GPIO2 to MCU PB14 with a 10 kohm pull-up, GPIO3 UHF LNA path, GPIO4 VHF LNA path, GPIO5 and GPIO6
  LEDs [S0001 driver/bk4819-regs.h#L98-L103], [S0032], [S0531]. MULTI. LED colours are disputed, see
  [conflicts](#5-conflicts-and-unresolved-points).
- Clock: a 4-pin SMD oscillator part (Kyocera KC2520Z footprint, pins CLK/INH/VCC) is wired through a 1 nF coupling
  capacitor to XI; XO is only decoupled; the frequency is not printed in the KiCad file [S0032]. The 26 MHz value follows
  from the chip's own crystal registers and tone scale factors, see [hardware-integration.md section 6](common/hardware-integration.md#6-clock-and-supply). SINGLE
- Audio out (SCH): EARO (pin 8) -> 680 ohm -> 100 nF -> 1 kohm -> volume potentiometer -> LN4898 audio amplifier;
  amplifier shutdown from MCU PC4 [S0032 R62, C71, R63, RV1, U4, R38]. SINGLE
- Audio in (SCH): the microphone path enters MICN (pin 13) through a 0 ohm resistor; MICP (pin 14) is AC-grounded
  by 1 uF [S0032 R69, C86, C87, S0531]. SINGLE
- FM broadcast: BK1080 (U7) on its own two-wire bus; LOUT/ROUT mixed to the amplifier [S0032 U7]. Fitted chips beyond the BK1080 are
  not present. SINGLE
- Reported variants: a 512 KB two-EEPROM build of UV-K5(8)/UV-K6; a clone chip in some UV-K5(8) [S0310].
  SINGLE (forum).
- Firmware lineage and ids: see [sources/reports/lineage.md](../sources/reports/lineage.md) (DualTachyon root S0001, OneOfEleven
  S0002, egzumer S0003, F4HWN S0004).

### 2.2 Quansheng UV-K5 V3 and UV-K1 (BK4829, PY32F071)

- Teardown: BK4829, PY32F071, PY25Q16 SPI flash, BK1080 (FM broadcast only, unrelated to TX), LM4898 audio amplifier,
  26 MHz clock source, one common PA chain for VHF and UHF [S0440], [S0398]. SINGLE (the 26 MHz value is the author's
  presumption, "probably 26 MHz")
- The BK4829 PAOUT (pin 17) goes through a capacitor into a through-hole to the underside; underneath, a 2SC3356 buffer (marking
  R25), a 2SK3078 driver (marking UW) and an RD02LUS2 final (marking KC 484) are used, identical to the K5 [S0440]. SINGLE
- Receive: V/U independent paths, an RF transistor 2SC3356 in the UHF/VHF arm, switched by KDS114-class diodes into
  LNAIN (pin 15) [S0440]. SINGLE
- Schematic print "K1_схема" [S0523 p.1]: BK4829 U1 (symbol uses legacy GPIO names), PY32F071C1 U402, PY25Q16 U400, BK1080 U2,
  LN4898 U14 (net AUDIO_PA_EN), a 4-pin 26M oscillator module (VR, GND, FOUT, VCC), net names 4819_cs, 4819_clk, 4819_sda,
  4829_AF, 5R_EN, 5T_EN, RF_5UC, RF_5VC and RF rails 144TXV, 430TXV, 430RXV, 150RXV, RXV, TXV switched by UMC4N digital
  transistors Q301-Q307; the BK4829 GPIO0-4 symbol pins carry RF/LNA switching in the firmware, see below. SINGLE
- Bus (FW): CSN PF9, SCL PB8, SDA PB9 [S0005 App/driver/bk4829.c#L31-L33]; corroborated by three independent code bases
  [S0129 docs/hardware-uvk1.md#L55], [S0136 qemu/py32f071.c#L1150], [S0170 src/board/uv-k1/src/board.rs#L112-L126], [S0068 docs/research/15-k5v3-hal-reference.md#L55-L56]. MULTI
- GPIO map (FW, legacy numbering): GPIO0 RX enable, GPIO1 PA enable, GPIO3 UHF LNA path, GPIO4 VHF LNA path, split at
  280 MHz [S0005 App/driver/bk4829.c#L892-L906], [S0005 App/driver/bk4819-regs.h#L138-L143]. SINGLE (one lineage; same as K5)
- LED mapping is reversed against the K5 in the K1 reference firmware (REG_33 bit 0 red, bit 1 green) and the owner of a
  real radio reported inverted colours with that mapping [S0129 docs/hardware-uvk1.md#L62], [S0005 App/driver/bk4819-regs.h#L142-L143]. SINGLE
- Chip ranges: see [chip limits note](#6-chip-limits-quoted-by-sources).

### 2.3 Quansheng UV-K10 Pro (BK4829, PY32F071)

- Bus (FW): SCK PF5, SDIO PF6, CS PF9, bit-banged on GPIOF [S0095 v7/board/bk4829.c#L18-L20], [S0095 docs/pinmap.md#L207-L220]. SINGLE
- REG_33 usage (FW): bit 2 VHF filter path, bit 3 UHF filter path (split 280 MHz), bit 4 an RX indicator, bit 6 an external gate; the
  BK1080 broadcast path is selected with the same REG_33 bit 2 [S0095 v7/board/bk4829.c#L37-L40], [S0095 v7/board/bk1080.c#L111]. SINGLE
- The part identity BK4829 came from the owner, not from measurement [S0095 docs/pinmap.md#L222-L226]. SINGLE

### 2.4 Radtel RT-890 (BK4819, AT32F421)

- Bus: PB8 CS, PB9 SCL, PB5 SDA; BK1080 on PB4 (SDA shared with the serial-flash clock) [S0225 driver/pins.h#L44-L52], [S0235 nicfw/gpio/pins.h#L29-L31]. MULTI (two independent firmware lineages)
- RF filter selects are REG_33 bits 5, 6, 7 driven low to enable (the init value 0x1F00 disables outputs for doc GPIO0-4) [S0225 driver/bk4819.c#L28-L30], [S0225 driver/bk4819.c#L217], [S0225 driver/bk4819.c#L352-L377]. SINGLE
- TX path control is on MCU pins PB10 (TX bias LDO) and PB11 (TX amplifier select: high for UHF) [S0225 driver/pins.h#L54-L55], [S0225 app/radio.c#L55-L64]. SINGLE

- Forum reverse engineering of the stock RT-890 firmware (Wayback copy of a mikrocontroller.net thread): the filter split between a low and a high receive path is near 240 MHz and is switched by BK4819 GPIO outputs, as on the UV-K5; the firmware uses 100-520 MHz of the chip range; per-band tables for squelch and PA bias live in SPI flash. [S0332] SINGLE (see [quirks.md](quirks.md#10-forum-and-blog-field-notes-band-extension-tx-limits))

### 2.5 Radtel RT-880 / iRadio UV-98 (two BK4819, AT32F423, SI4732)

- Two chips on separate soft-SPI buses: chip 1 SCN PA8, SCK PF6, SDA PC9; chip 2 SCN PC7, SCK PC8, SDA PC6 [S0080 src/driver/bk4819.cpp#L13-L26]. SINGLE
- Chip 1 carries the RF-path switches (REG_33): legacy GPIO0 DCS-detect input, GPIO1 UHF RX, GPIO2 VHF RX, GPIO3 VHF TX,
  GPIO4 UHF TX, GPIO5 UHF-800 RX, GPIO6 HF RX [S0080 src/driver/bk4819-regs.h#L112-L118]. Chip 2 is used for the second receiver and its GPIO2 toggle ("select B")
  [S0080 src/driver/bk4819.cpp#L955-L960]. SINGLE
- Forum receive measurements on RT-880 with BK4819 against RT-920 with BK4829 [S0418], [S0417]; see [quirks.md](quirks.md#8-forum-measurements-bk4819-versus-bk4829). SINGLE

### 2.6 Radtel RT-860 / iRadio UV-88 (BK4819, PY32F040, SI4732)

- MCU PY32F040, receivers BK4819 and SI4732, W25Q32 flash [S0079 README.md#L3-L5]. SINGLE
- A forum thread describes it as the first Beken-4819 radio with an SI4732-A10 and quotes chip ranges 18-620 / 840-1200 MHz [S0421]. SINGLE

### 2.7 RT-470X and the Talkpod A36 family (BK4819, AT32F421)

- Bus: PA2 SCK, PA3 SDA (bidirectional), PC13 CS. PA3 is shared with the BK1080 SDA, so the BK1080 clock line stays low whenever the
  BK4819 is used [S0195 docs/hardware.md#L83], [S0070 docs/hardware.md#L34], [S0070 docs/bk1080.md#L18-L21]. MULTI (two independent measurements, hardware vs. disassembly)
- RF-path switches: A36 HWVER02 uses MCU PB0, PB1, PC14, PC15 for RX and, for TX, REG_33 bit 2 (0 = VHF path, 1 = UHF path) together with MCU PC15
  (high for VHF, low for UHF); RT-470X uses MCU PA4, PA15, PB1 for RX and REG_33 bits 3 (UHF) and 2 (VHF) (legacy GPIO3/GPIO4) for TX [S0195 docs/hardware.md#L137-L147], [S0070 docs/hardware.md#L94-L105]. SINGLE per radio
- LEDs: PA13 red (TX), PA14 green (RX) on both [S0195 docs/hardware.md#L89], [S0070 docs/hardware.md#L44-L45]. SINGLE
- Speaker amplifier enable: PA12 (A36) vs PB7 (RT-470X). SINGLE

### 2.8 Radtel RT-1000 Pro (BK4819, AT32F435)

- Bus: PC9 SCK, PC8 SCN, PC7 SDA, ~10-iteration busy-loop delays, data latched on the rising edge [S0065 docs/hardware.md#L106-L108], [S0065 docs/rf.md#L21-L30]. SINGLE
- RF paths via REG_33 low byte (read-modify-write): RX bit 0 for 18-64 MHz, bit 4 for 64-240 MHz, bit 5 for 320-660 MHz, bit 1 for
  240-320 and 840-1300 MHz; TX bit 3 for VHF (64-260 MHz), bit 2 for UHF (260-660 and 840+); MCU PC15 for the 18-64 MHz PA path
  [S0065 docs/rf.md#L117-L137]. SINGLE
- The same bit assignment (bit 0 HF RX, bit 1 UHF-800 RX, bit 4 VHF RX, bit 5 UHF RX, bit 3 VHF TX, bit 2 UHF TX) appears in the RT-880 firmware, i.e.
  across two independent Radtel code bases [S0080 src/driver/bk4819-regs.h#L112-L118]. MULTI

### 2.9 Radtel RT-950 / RT-950 Pro (two BK4829, AT32F403A, SI4732)

- Two BK4829 (U11, U12) with one shared 26 MHz oscillator module (CY1, pins EN/GND/OUT/VDD), shared SCK/SDATA lines and separate SEN
  lines named RDA_SEN and RDA_SEN2 (legacy net names from an earlier RDA design) [S0524 p.1]. SINGLE
- Bus: shared SCK PE10, SDA PE11; chip-select PE8 (chip 0, VHF) and PE15 (chip 1, UHF and HF path); frame is 24 bits: register byte then 16 data bits
  [S0096 include/rt950_pinmap.h#L73-L79], [S0084 firmware/src/board.rs#L23-L25]. MULTI (two independent firmware lineages)
- RF path selects are MCU GPIO, not BK GPIO: VHF RX PB0, VHF TX PB1, UHF RX PE12, UHF TX PE7, HF RX PE13, HF TX PE14, PA drive
  PA5, band relay PC4 (Omron G6K, chip 1 HF path below 64 MHz), SI4732 input select PA7+PC5 [S0084 firmware/src/board.rs#L11-L22], [S0084 firmware/src/board.rs#L61]; older
  pin names for the same lines: U3R/U6R/SW3T/U3T/V3R/V3T [S0096 include/rt950_pinmap.h#L272-L282]. MULTI (names differ, pins agree, active-low in S0096 vs. active-high in S0084: unresolved)
- The printed RF sheet has no visible wire on the BK4829 GPIO0-GPIO6 pins of either chip at the available render resolution; both chips' APC bias is built from
  LM2904 op-amps and UMC4N switches (nets U_APC, V_APC, SW_APC) [S0524 p.1]. INFER
- Chip 0 receives below 300 MHz, chip 1 from 300 MHz (630-756 MHz gap excepted) and through the relay 18-64 MHz [S0083 manual/22-tone-search-counter.md#L50], [S0083 manual/20a-hf-mode.md#L66-L69]. SINGLE
- Tone/FSK audio: the board's coupling capacitors cut the low end of the FM demodulator output, long runs of one bit are decoded wrongly in POCSAG
  [S0083 manual/27-decoders.md#L47]. SINGLE

### 2.10 Retevis C62, Radtel C2, UV58 (BK4819, CSK6011B)

- C62 RF sheet: BK4819 U9, a 4-pin 26M oscillator X1 (VCC, VC, OUT, GND) with a 50 kohm trimmer on VC, BK1080 U8 with a power switch (FMPOWER),
  APC from LM2904 U1A/U1B and UMC4N U21/U41 into APCV/APCU, and RF-path control nets on BK4819 pins 28-31 [S0525 p.1]. SINGLE
- MCU sheet: CSK6011B-class M3-QFN64 U6, XM25QU32C flash, LM4898 amplifier, ST7735-type LCD signals, nets BKSCN, BKCLK, BKSDA [S0526 p.1]. SINGLE
- Bus: SCK PA13, SDA PA7, SCN PA8 (bit-banged) [S0157 boards/arm/c62/c62.dts#L30-L32], [S0211 stock-firmware-report.md#L168-L169]. MULTI
- RF-path via BK GPIO (REG_33, legacy numbering): GPIO0 VHF RX (active low), GPIO1 UHF RX (active low), GPIO2 VHF TX, GPIO3 UHF TX, GPIO4 PA enable, GPIO5 pulsed
  in every switch-off sequence; split at 300 MHz [S0211 stock-firmware-report.md#L177-L180], [S0211 reconstructed/radio/bk4819.h#L19-L26]. SINGLE
- TX power is an APC voltage from a 100 kHz PWM on MCU PA3, not REG_36 levels [S0211 stock-firmware-report.md#L186-L195]. SINGLE
- C2/UV58 main-board schematic draws only BK4819 GPIO0 and GPIO1 (RX path controls 3RVC, 3RUC), with TX path controls (3TV, 3TU) from the MCU [S0527 p.1]. SINGLE

### 2.11 TIDRADIO TD-H3 (BK4819, 8051-class MCU)

- MCU is a Cmsemicon CMS8S6990-family 1T 8051, 48 MHz; the board has an RDA5807M FM receiver, an AT24C64 EEPROM and a font ROM [S0125 docs/HARDWARE.md#L11], [S0125 docs/HARDWARE.md#L147]. SINGLE
- Bus: P5.4 SCK, P5.3 SCN, P5.2 SDA; P5.1 wired to the BK4819 interrupt line (unused) [S0125 docs/HARDWARE.md#L45-L48]. SINGLE
- RF-path selects are MCU lines, active low: URX_CTRL P5.5 (UHF RX), TXU_C P4.7 (UHF TX), TXV_C P4.5 (VHF TX), VRX_CTRL P4.4 (VHF RX) [S0125 docs/HARDWARE.md#L49-L53]. SINGLE
- Audio: EARO -> 2.7 kohm -> 47 nF to ground (low-pass near 1.25 kHz) -> 2.2 kohm -> volume pot -> TDA2822L [S0125 docs/HARDWARE.md#L143]. SINGLE

### 2.12 Radioddity DB25-D PRO (two BK4819 superhet)

- Batch DBB: two BK4819; older batches D64/D66/D6T use an FD6818 main transceiver [S0173 docs/spec/hardware-db25d.md#L33]. SINGLE
- Superheterodyne with a 51.550 MHz IF: main chip receives/transmits, LO chip synthesises f + 51.550 MHz; REG_33 band flag on LO pin 1 (RX band) and main pin 2 (TX band)
  [S0173 docs/spec/hardware-db25d.md#L186-L194], [S0173 docs/spec/hardware-db25d.md#L221]. SINGLE
- Chip-ID readback: register 0x00 reads 0x4819 on a BK4819 and 0x6818 on the older FD6818 [S0173 docs/spec/hardware-db25d.md#L196-L206]. SINGLE

### 2.13 Boards that do not use the BK GPIO outputs for RF switching

TD-H3 (section 2.11) and RT-950 Pro (section 2.9) route all band/TX selects through MCU pins; the BK GPIO outputs are not used for it. SINGLE per radio.

### 2.14 Hobby boards

- Pilot Kit expansion V4.6/V4.7: BK4819QN32SC U21 as a VHF air-band receiver, 26 MHz TCXO of at most 2.5 ppm (Y4), EARO feeding a PCM1808 I2S capture ADC
  (U22), RP2040 base board, SPI nets VHF_SCN, VHF_SCK, VHF_SDATA [S0529 p.8], [S0530 p.8]. SINGLE
- V4.9 (ESP32-P4): SCN GPIO29, SCK GPIO30, SDATA GPIO47; PAOUT has no net and the firmware also disables the TX path in REG_36 and REG_30 [S0144 firmware/main/airband_task.c#L5-L11]. SINGLE
- 70 MHz TX-chain modification and its schematic (UVK5_reversing-70MHz mod): a PA chain 2SC3356 -> 2SK3078 -> RD02LUS2 fed from the BK4819 TX net
  [S0528 p.1], [S0522 p.3]. SINGLE

## 3. Reversed K5 RF front-end (schematic evidence)

Community redraw of the receive and transmit paths, "yet to be verified" by its author: two independent 2SC3356 pre-amplifiers (UHF, VHF), band-pass/low-pass filters,
PIN diodes (UD marking) steering with DC return resistor into the single BK4819 receive pin [S0522 p.2]. TX: BK4819_TX -> 2SC3356 -> 2SK3078 (pre-driver) ->
RD02LUS2 final, UHF and VHF low-pass filters with PIN-diode steering, and a suspected 800-900 MHz trap [S0522 p.3]. SINGLE

## 4. Schematic and teardown sources used

| Id | What it is | Pages | Used for |
|---|---|---|---|
| S0032 | KiCad reverse of the UV-K5 PCB R51-V1.4 (Rev 0.9) | n/a (KiCad) | net-level wiring of the K5 BK4819 |
| S0517, S0521 | rendered PDF/PNG of the same schematic | 1 | overview only (too small to read) |
| S0531 | crop of the K5 BK4819 area | 1 image | pin-to-net labels |
| S0522 | ftg redraw of K5 RX path and TX chain | 3 | RF front end |
| S0523 | UV-K1 schematic and two PCB layers | 3 (p.1 schematic) | K1 part list |
| S0524 | RT-950 Pro RF sheet (BT_9000_RF) | 1 | dual BK4829, oscillator, APC |
| S0525, S0526 | Retevis C62 RF and MCU sheets | 1 each | C62 wiring |
| S0527 | Radtel C2 / UV58 main board | 2 | C2 wiring |
| S0528 | K5 TX chain / 70 MHz mod | 1 | TX chain |
| S0529, S0530 | Pilot Kit expansion board V4.6 / V4.7 | 8 each | RX-only board |
| S0258, S0398 | ludwich66 wiki (hardware list, K1 PCB) | web | parts per model |
| S0440 | jh4vaj teardown of the UV-K1 | web | K1 parts |

## 5. Conflicts and unresolved points

- K5 LED colours: legacy GPIO5 (pin 1) is called RED in the DualTachyon lineage [S0001 driver/bk4819-regs.h#L102], called GREEN in the KiCad
  redraw [S0032 nets LED_green on pin 1, LED_red on pin 2] and in the K1 reference firmware [S0005 App/driver/bk4819-regs.h#L142-L143]. CONFLICT (see [C011](conflicts.md#c011)).
- Talkpod A36plus MCU: AT32F421C8T7 in the A36SE firmware notes [S0195 docs/hardware.md#L11] against a GD32F3x0 project for the A36Plus [S0108]. Possible hardware revision difference; unresolved.
- TK11 uses two different chips according to one forum thread [S0414]; no schematic seen. SINGLE
- Active level of the RT-950 Pro RF path selects: active-low "relays" in S0096 [S0096 include/rt950_pinmap.h#L260-L270], active-high selects in S0084 [S0084 firmware/src/board.rs#L8-L10]. Unresolved.

## 6. Chip limits quoted by sources

| Source | Receive/TX range | Conf. |
|---|---|---|
| BK4819 datasheet Rev.1.0 (2018) | 18-660 and 840-1300 MHz | DS [S0455 p.1] |
| BK4819 datasheet v1.0 (2021) | 18-620 and 840-1200 MHz, electrical table 840-1240 | DS [S0461 p.2], [S0461 p.13] |
| BK4829 datasheet DS-BK4829-E01 | 18-580 and 760-1160 MHz | DS [S0275 p.13] |
| Sunrise Digit listing titled "BK4829" but with BK4819 text | 18-660 and 840-1300 MHz | SINGLE [S0283] |
| K1 reference firmware | 18-630 and 840-1300 MHz (630-840 MHz rejected) | SINGLE [S0237 docs/bk4829-upstream-evidence.md] |
| K1 maintainers' discussion | BK4829 datasheet range differs from the code range; 620-840 MHz may not be blocked in hardware | SINGLE [S0430] |
| TK11 forum page | receive 0.15-1160 MHz (with auxiliary receiver) | SINGLE [S0414] |

## 7. Open questions

- Which RF path switch lines each BK4829 GPIO drives on the UV-K1: only the K5 firmware roles are proven, not K1 continuity [S0237 docs/uvk1-v3-board-map-evidence.md].
- 26 MHz is the documented default crystal; none of the board sources prove the oscillator part number or frequency on the K5/K1 [S0275 p.8].
- UV-5RM/UV-5RH "BK4819 variants" and the Baofeng/FD6818 relatives are covered in [common/hardware-integration.md](common/hardware-integration.md) only as far as they touch BK4819 register compatibility.

See also (source conflicts): [C002](conflicts.md#c002) RF coverage (band ranges).
