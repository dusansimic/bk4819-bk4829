# BK4829: pinout (QFN32, 4 x 4 mm)

Same 32-pin QFN and the same pin positions as the BK4819; pin names follow the BK4819 **2021** datasheet numbering. Full discussion of the
GPIO numbering conflict and stock-radio GPIO roles: [bk4819/pinout.md](../bk4819/pinout.md). Overview: [overview.md](overview.md).

## Summary

- The BK4829 datasheet pin table is identical to the BK4819 2021 table (same pin order, same descriptions). [S0275 p.16-17] [S0461 p.15-16] (DS)
- The BK4829 datasheet and register table use label B (pin 28 = GPIO6 ... pin 32 = GPIO2, pin 1 = GPIO1, pin 2 = GPIO0) and the register table annotates every GPIO bit with its pin, e.g. REG_33[14] = GPIO6 (PIN28). [S0275 p.5, p.16-18] [S0486 p.6, p.16-19] (DS)
- Third-party schematics of K5v3/K1 and RT-950 Pro that label the BK4829 symbol still use the 2018 labels (pin 1 = GPIO5, pin 28 = GPIO0); the pin-to-bit mapping is unaffected. [S0523 p.1] [S0524 p.1] (SINGLE each; label CONFLICT ([C010](../conflicts.md#c010)), see conflicts)

## Pin table

| Pin | Name (BK4829 DS) | Dir | Function | Conf. | Sources |
|---|---|---|---|---|---|
| 1 | GPIO1 | I/O | general purpose, internal pull-down | DS | [S0275 p.16] |
| 2 | GPIO0 | I/O | general purpose, internal pull-down | DS | [S0275 p.16] |
| 3 | VCC | in | digital supply, 3.0-3.6 V (schematic symbol names it VCCXTAL) | DS / SINGLE | [S0275 p.16] [S0523 p.1] |
| 4 | XO | out | crystal oscillator output | DS | [S0275 p.16] |
| 5 | XI | in | crystal oscillator input | DS | [S0275 p.16] |
| 6, 7 | NC | - | | DS | [S0275 p.16] |
| 8 | EARO | out | earpiece (audio) output | DS | [S0275 p.16] |
| 9, 10 | NC | - | | DS | [S0275 p.16-17] |
| 11 | VCC | in | analog supply, 3.0-3.6 V (symbol: VCCPLL) | DS / SINGLE | [S0275 p.17] [S0523 p.1] |
| 12 | NC | - | | DS | [S0275 p.17] |
| 13 | MICN | in | microphone input, negative | DS | [S0275 p.17] |
| 14 | MICP | in | microphone input, positive (table text: "output, positive", typo) | DS | [S0275 p.17] |
| 15 | LNAIN | in | RF input; K1 teardown calls it RF_IN | DS / SINGLE | [S0275 p.17] [S0440] |
| 16 | NC | - | | DS | [S0275 p.17] |
| 17 | PAOUT | out | PA output (leaves through a series capacitor to the external driver on the K1) | DS / SINGLE | [S0275 p.17] [S0440] |
| 18 | VRAMP | out | programmable PA bias, 0-3.2 V | DS | [S0275 p.17] |
| 19-24 | NC | - | | DS | [S0275 p.17] |
| 25 | SCK | in | serial clock | DS | [S0275 p.11, p.17] |
| 26 | SCN | in | serial enable (active low) | DS | [S0275 p.11, p.17] |
| 27 | SDATA | I/O | serial data | DS | [S0275 p.11, p.17] |
| 28 | GPIO6 | I/O | general purpose | DS | [S0275 p.17] |
| 29 | GPIO5 | I/O | general purpose | DS | [S0275 p.17] |
| 30 | GPIO4 | I/O | general purpose | DS | [S0275 p.17] |
| 31 | GPIO3 | I/O | general purpose | DS | [S0275 p.17] |
| 32 | GPIO2 | I/O | general purpose | DS | [S0275 p.17] |
| exposed pad | GND | - | pins 33-36 drawn as GND in the K5v3/K1 schematic | SINGLE | [S0523 p.1] |

## GPIO roles seen in BK4829 firmware

K1/K5v3 firmware reuses the K5 enumeration ("GPIO0 = pin 28 RX enable, GPIO1 = pin 29 PA enable, GPIO3 = pin 31 UHF LNA, GPIO4 = pin 32 VHF LNA"
in firmware numbering, REG_33 bit = 0x40 >> n) and writes REG_33 = 0x9000 at init. [S0005 App/driver/bk4819-regs.h#L138-L141] [S0005 App/driver/bk4829.c#L200] (SINGLE)
UV-K10 Pro uses REG_33 bit 2 = VHF filter, bit 3 = UHF filter, bit 4 = "RX indicator"; the VHF/UHF split is 280 MHz. [S0095 v7/board/bk4829.c#L37-L40, L254-L257] (SINGLE)
REG_33/34/35 bit meanings are the same as BK4819: output-disable bits 14:8 and value bits 6:0 are GPIO6..GPIO0, with the pin written next to each field (REG_33[14]/[6] = pin 28, [13]/[5] = pin 29, [12]/[4] = pin 30, [11]/[3] = pin 31, [10]/[2] = pin 32, [9]/[1] = pin 1, [8]/[0] = pin 2; REG_34[15:12] = pin 31, [11:8] = pin 32, [7:4] = pin 1, [3:0] = pin 2; REG_35[11:8] = pin 28, [7:4] = pin 29, [3:0] = pin 30; REG_0A[6:0] = pins 28, 29, 30, 31, 32, 1, 2). [S0486 p.6, p.16-19] (DS)

| Pin | REG_33 bit | K1 / K5v3 role (firmware) | Conf. | Sources |
|---|---|---|---|---|
| 28 | 6 | RX path enable | SINGLE | [S0005 App/driver/bk4819-regs.h#L138] |
| 29 | 5 | PA enable | SINGLE | [S0005 App/driver/bk4819-regs.h#L139] |
| 31 | 3 | UHF LNA / filter | SINGLE | [S0005 App/driver/bk4819-regs.h#L140] [S0005 App/driver/bk4829.c#L890-L905] |
| 32 | 2 | VHF LNA / filter (below 280 MHz) | SINGLE | [S0005 App/driver/bk4819-regs.h#L141] [S0005 App/driver/bk4829.c#L890-L905] |

## Other pin facts

- The BK4829 DS has no pin-level changes relative to BK4819 apart from the 2021-style GPIO numbering. [S0275 p.16-17] [S0461 p.15-16] (DS)
- Typical application schematic (BK4829 DS): crystal across XO/XI, 100 pF and 1 uF decoupling, 6.8 pF in the RX and TX ports, MIC and EARO pins brought out; 3.3 V "VDD" on both VCC pins. [S0275 p.18] (DS)
- Exposed pad is not described in the pin table.

## Open questions

- Whether any GPIO has a fixed alternate function on BK4829 beyond the output types listed in REG_34/REG_35.
- Pin 30 (GPIO4) role on K1/K5v3 (not used by firmware).
