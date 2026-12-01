# BK4819: pinout (QFN32, 4 x 4 mm)

Pin table from the datasheets, with the GPIO numbering conflict between datasheet revisions resolved from register and
firmware evidence. The BK4829 uses the same package and pin order: [bk4829/pinout.md](../bk4829/pinout.md).
Signal-level and electrical limits: [electrical.md](electrical.md). Bus protocol: [serial-bus](../common/serial-bus.md).

## Summary

- 32-pin QFN, most pins NC; real signals are RF in/out, mic, earpiece, crystal, two supplies, three bus pins and seven GPIOs. [S0455 p.10-11] [S0461 p.15-16] (DS)
- All GPIO pins have an internal pull-down. [S0455 p.10-11] (DS)
- The **GPIO labels on pins 1, 2, 28-32 differ between the 2018 datasheet and the 2021 datasheet**; the pin-to-register-bit mapping does not (vendor register tables
  annotate each GPIO bit with its pin). [S0455 p.10-11] [S0461 p.15-16] [S0471 p.7] [S0486 p.16-19] (label CONFLICT ([C010](../conflicts.md#c010)); mapping DS)

## Pin table

| Pin | Datasheet 2021 / TRM name | Datasheet 2018 name | Dir | Function | Conf. | Sources |
|---|---|---|---|---|---|---|
| 1 | GPIO1 | GPIO5 | I/O | general purpose, internal pull-down | DS / CONFLICT ([C010](../conflicts.md#c010)) | [S0461 p.15] [S0455 p.10] |
| 2 | GPIO0 | GPIO6 | I/O | general purpose, internal pull-down | DS / CONFLICT ([C010](../conflicts.md#c010)) | [S0461 p.15] [S0455 p.10] |
| 3 | VCC | VCC | in | digital supply (3.0-3.6 V in 2021 DS; 2.6-3.6 V in 2018 DS) | DS / CONFLICT ([C006](../conflicts.md#c006)) | [S0461 p.15] [S0455 p.10] |
| 4 | XO | XO | out | crystal oscillator output | DS | [S0455 p.10] [S0461 p.15] |
| 5 | XI | XI | in | crystal oscillator input | DS | [S0455 p.10] [S0461 p.15] |
| 6, 7 | NC | NC | - | | DS | [S0455 p.10] |
| 8 | EARO | EARO | out | earpiece (audio) output, about 146 mVrms | DS | [S0455 p.7, p.10] |
| 9, 10 | NC | NC | - | | DS | [S0455 p.10] |
| 11 | VCC | VCC | in | analog supply (same range as pin 3) | DS | [S0455 p.10] [S0461 p.15] |
| 12 | NC | NC | - | | DS | [S0455 p.10] |
| 13 | MICN | MICN | in | microphone input, negative | DS | [S0455 p.10] [S0461 p.15] |
| 14 | MICP | MICP | in | microphone input, positive (vendor table text says "output, positive": typo) | DS | [S0455 p.10] [S0461 p.15] |
| 15 | LNAIN | LNAIN | in | RF input to the LNA; about 0 V DC in RX | DS | [S0455 p.4, p.10] [S0461 p.8] |
| 16 | NC | NC | - | | DS | [S0455 p.10] |
| 17 | PAOUT | PAOUT | out | PA output | DS | [S0455 p.10] [S0461 p.15] |
| 18 | VRAMP | VRAMP | out | programmable PA bias, 0-3.2 V (2018 DS: "PA regulator output"); set by REG_36[15:8], enable REG_36[7] | DS | [S0455 p.10] [S0461 p.15] [S0463 p.29] |
| 19-24 | NC | NC | - | | DS | [S0455 p.10-11] |
| 25 | SCK | SCK | in | serial clock | DS | [S0455 p.11] |
| 26 | SCN | SCN | in | serial enable (chip select, active low) | DS | [S0455 p.11] |
| 27 | SDATA | SDATA | I/O | serial data | DS | [S0455 p.11] |
| 28 | GPIO6 | GPIO0 | I/O | general purpose | DS / CONFLICT ([C010](../conflicts.md#c010)) | [S0461 p.16] [S0455 p.11] |
| 29 | GPIO5 | GPIO1 | I/O | general purpose | DS / CONFLICT ([C010](../conflicts.md#c010)) | [S0461 p.16] [S0455 p.11] |
| 30 | GPIO4 | GPIO2 | I/O | general purpose | DS / CONFLICT ([C010](../conflicts.md#c010)) | [S0461 p.16] [S0455 p.11] |
| 31 | GPIO3 | GPIO3 | I/O | general purpose | DS | [S0461 p.16] [S0455 p.11] |
| 32 | GPIO2 | GPIO4 | I/O | general purpose | DS / CONFLICT ([C010](../conflicts.md#c010)) | [S0461 p.16] [S0455 p.11] |
| exposed pad | GND | GND | - | schematics draw pins 33-36 as GND (thermal pad) | SINGLE | [S0523 p.1] |

The TRM's own application schematic uses the 2021 numbering (GPIO1/GPIO0 on pins 1/2 and GPIO6...GPIO2 on 28-32). [S0463 p.42] (DS)
Third-party schematics of K5v3/K1 and RT-950 Pro still draw the 2018 numbering. [S0523 p.1] [S0524 p.1] (SINGLE each)

## GPIO numbering conflict

Only the **labels** conflict. The mapping between physical pin and register bit is stated identically by the vendor register tables.

Label claim A: pin 28 = GPIO0, 29 = GPIO1, 30 = GPIO2, 31 = GPIO3, 32 = GPIO4, 1 = GPIO5, 2 = GPIO6.
Used by: BK4819 Datasheet Rev.1.0 (2018) [S0455 p.10-11]; "BK4819 V3" register list, which annotates every GPIO register field with its pin [S0471 p.3-4, p.7-8, p.11]; K5v3/K1 and RT-950 Pro third-party schematics [S0523 p.1] [S0524 p.1]; stock-derived firmware names [S0001 driver/bk4819-regs.h#L98-L103].

Label claim B: pin 28 = GPIO6, 29 = GPIO5, 30 = GPIO4, 31 = GPIO3, 32 = GPIO2, 1 = GPIO1, 2 = GPIO0.
Used by: BK4819 Datasheet v1.0 (2021) [S0461 p.15-16]; TRM schematic [S0463 p.42]; Registers V1.1 (names, no pins) [S0466 p.10-12]; BK4829 Datasheet and BK4829 register table, which annotates every GPIO field with its pin [S0275 p.16-17] [S0486 p.6, p.16-19].

Pin to register-bit mapping (identical in the BK4819-V3 table and the BK4829 table, and matching stock firmware):

| Pin | Label A / label B | REG_0A input bit | REG_33 output-disable bit | REG_33 output-value bit | Output-type field | Conf. | Sources |
|---|---|---|---|---|---|---|---|
| 28 | GPIO0 / GPIO6 | 6 | 14 | 6 | REG_35[11:8] | DS | [S0471 p.3, p.7-8] [S0486 p.6, p.16, p.19] |
| 29 | GPIO1 / GPIO5 | 5 | 13 | 5 | REG_35[7:4] | DS | [S0471 p.4, p.7-8] [S0486 p.6, p.16-17, p.19] |
| 30 | GPIO2 / GPIO4 | 4 | 12 | 4 | REG_35[3:0] | DS | [S0471 p.4, p.7-8] [S0486 p.6, p.16-17, p.19] |
| 31 | GPIO3 / GPIO3 | 3 | 11 | 3 | REG_34[15:12] | DS | [S0471 p.4, p.7] [S0486 p.6, p.16-18] |
| 32 | GPIO4 / GPIO2 | 2 | 10 | 2 | REG_34[11:8] | DS | [S0471 p.4, p.7] [S0486 p.6, p.16-18] |
| 1 | GPIO5 / GPIO1 | 1 | 9 | 1 | REG_34[7:4] | DS | [S0471 p.4, p.7] [S0486 p.6, p.16-18] |
| 2 | GPIO6 / GPIO0 | 0 | 8 | 0 | REG_34[3:0] | DS | [S0471 p.4, p.7] [S0486 p.6, p.16-18] |

Firmware cross-check: stock K5 sets "GPIO0 (pin 28)" with mask 0x40 >> 0 (REG_33 bit 6), "GPIO1 (pin 29)" bit 5, "GPIO3 (pin 31)" bit 3,
"GPIO4 (pin 32)" bit 2, "GPIO5 (pin 1)" bit 1, "GPIO6 (pin 2)" bit 0, i.e. exactly the table above with label A names. [S0001 driver/bk4819.c#L200-L209] [S0001 driver/bk4819-regs.h#L98-L103] (SINGLE)
K10 Pro (BK4829) uses REG_33 bit 2 for the VHF filter and bit 3 for the UHF filter, the same bits as K5 stock. [S0095 v7/board/bk4829.c#L37-L40] (SINGLE)

**Convention used in this knowledge base:** name a GPIO by its **pin number**, and give the REG_33 bit (label-independent). When a
GPIO number is unavoidable, use label B (the 2021 datasheet, TRM, V1.1 table, BK4829 documents: GPIOn = REG_33 bit n).
The BK4819-V3 register list's field names (GPIO0 on REG_33 bit 14) therefore read as "GPIO0 = pin 28 = bit 14" there, not as bit 0.

### Stock radio use of the GPIO pins (UV-K5, BK4819)

| Pin | Label B GPIO (REG_33 bit) | Role in K5 stock | Conf. | Sources |
|---|---|---|---|---|
| 28 | GPIO6 (bit 6) | RX path enable | SINGLE | [S0001 driver/bk4819-regs.h#L98] |
| 29 | GPIO5 (bit 5) | PA enable (TX) | SINGLE | [S0001 driver/bk4819-regs.h#L99] |
| 31 | GPIO3 (bit 3) | UHF LNA / filter select | SINGLE | [S0001 driver/bk4819-regs.h#L100] [S0001 driver/bk4819.c#L377-L389] |
| 32 | GPIO2 (bit 2) | VHF LNA / filter select (selected below 280 MHz) | SINGLE | [S0001 driver/bk4819-regs.h#L101] [S0001 driver/bk4819.c#L377-L389] |
| 1 | GPIO1 (bit 1) | red LED | SINGLE | [S0001 driver/bk4819-regs.h#L102] |
| 2 | GPIO0 (bit 0) | green LED | SINGLE | [S0001 driver/bk4819-regs.h#L103] |
| 30 | GPIO4 (bit 4) | not used by stock K5 firmware; K10 Pro calls bit 4 an "RX indicator" | SINGLE | [S0095 v7/board/bk4829.c#L39] |

## GPIO control summary (REG_33 / REG_34 / REG_35, DS)

| Item | Bits | Notes | Conf. | Sources |
|---|---|---|---|---|
| Input state | REG_0A[6:0] = GPIO6..GPIO0 level (read only) | | DS | [S0463 p.33] [S0466 p.5-6] |
| Output disable | REG_33[14:8] = GPIO6..GPIO0, 1 = output disabled (reset 1) | reset REG_33 = 0xFF00 | DS | [S0463 p.33-34] [S0466 p.10, p.25] |
| Output value | REG_33[6:0] = GPIO6..GPIO0 | | DS | [S0463 p.34-35] |
| Output type | REG_34[15:12] GPIO3, [11:8] GPIO2, [7:4] GPIO1, [3:0] GPIO0; REG_35[11:8] GPIO6, [7:4] GPIO5, [3:0] GPIO4. 0 = high/low, 1 = interrupt, 2 = squelch, 3 = VOX, 4 = CTCSS/CDCSS result, 5 = CTCSS, 6 = CDCSS, 7 = tail detect, 8 = DTMF/5-tone symbol flag, 9 = CTCSS/CDCSS digital wave | | DS | [S0463 p.35] [S0466 p.12] |
| Firmware init value | stock firmware writes REG_33 = 0x9000: bit 15 set (undefined bit) and GPIO4's output-disable bit set, so GPIO0-3, 5, 6 are outputs driven low and GPIO4 stays an input | | SINGLE | [S0001 driver/bk4819.c#L65-L66] |

REG_33 bits 15 and 7 are not defined in the table, yet the reset value 0xFF00 has bit 15 set and stock firmware keeps it set. [S0466 p.10-11, p.25] [S0001 driver/bk4819.c#L65-L66] (DS; INFER that bit 15 is an undocumented control)

## Other pin facts

- Pins 6, 7, 9, 10, 12, 16, 19-24 are NC. [S0455 p.10-11] (DS)
- External matching: input at pin 15 via DC-block capacitor, output at pin 17 via DC-block capacitor, L1 no-fit. [S0455 p.4] [S0461 p.8] (DS)
- In the radios' RX chain, an external LNA transistor (2SC3356-type) and PIN-diode switches feed pin 15; the PA path is buffer 2SC3356, driver 2SK3078, final RD02LUS2 fed from pin 17 (K1 teardown). [S0440] (SINGLE)
- Package outline (QFN 4 x 4, 32 pins) and reflow/ESD notes are in [electrical.md](electrical.md#package-and-handling). [S0455 p.13-14, p.18] (DS)

- The community KiCad symbol for the BK4819 (ludwich66 wiki) uses the 2018-datasheet labels: pin 1 GPIO5, pin 2 GPIO6, pins 28-32 GPIO0-GPIO4, pin 33 GND, pin 4 "Xo" as output and pin 5 "Xi" as input, pins 6, 7, 9, 10, 12, 16, 19-24 no-connect. [S0258 hardware/KiCad/bk4819.kicad_sym] SINGLE (agrees with the 2018 column above)

## Open questions

- None for the GPIO mapping; only the labels differ between documents.
- Function of the GPIO pin 30 on the K5 board.

See also (source conflicts): [C051](../conflicts.md#c051) Bus pin numbers in the 2021 datasheet text.
