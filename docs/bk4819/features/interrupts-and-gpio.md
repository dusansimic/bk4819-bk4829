# Interrupts (REG_3F / REG_02 / REG_0C) and GPIO (REG_33 / REG_34 / REG_35 / REG_0A)

## Summary

The chip has one interrupt output line built from 14 maskable events. REG_3F enables events, REG_02 holds the event flags (read-only), REG_0C[0] is the
"interrupt request" level (active high), and the same signal can be routed to any GPIO pin (output type 1). The interrupt line is cleared by writing any value
to REG_02, and the vendor requires the line to be cleared *before* REG_02 is read. [S0463 p.30-32] DS

Seven GPIO pins can be driven high/low, or can output internal status signals (interrupt, squelch, VOX, sub-tone results, DTMF flag, sub-tone waveform), or be read as inputs
through REG_0A. Boards use them for LNA/PA switching and LEDs. [S0463 p.33-36] DS

Related: [ctcss.md](ctcss.md), [cdcss.md](cdcss.md), [dtmf.md](dtmf.md), [fsk.md](fsk.md), sequences index: [../sequences/fsk.md](../sequences/fsk.md).

## Registers involved

| Register | Role |
|---|---|
| [REG_3F](../registers/REG_3F.md) | Interrupt enables (reset 0x0000) |
| [REG_02](../registers/REG_02.md) | Interrupt flags (read-only); write any value to clear the interrupt request |
| [REG_0C](../registers/REG_0C.md) | Live status: bit 0 interrupt request, bit 1 squelch, bit 2 VOX, bits 15:10 sub-tone results |
| [REG_0B](../registers/REG_0B.md) | DTMF/5-tone code and FSK sync/CRC flags |
| [REG_33](../registers/REG_33.md) | GPIO output disable (14:8) and output value (6:0) |
| [REG_34](../registers/REG_34.md), [REG_35](../registers/REG_35.md) | GPIO output type, 4 bits per pin |
| [REG_0A](../registers/REG_0A.md) | GPIO input levels (6:0) |

## Interrupt bits

REG_3F enable bit n and REG_02 flag bit n have the same meaning (bit 0 unused):

| Bit | Event | Typical use | Conf. | Sources |
|---|---|---|---|---|
| 15 | FSK TX finished | end of packet | DS | [S0466 p.14], [S0466 p.4] |
| 14 | FSK TX FIFO almost empty | refill long packets | DS | [S0466 p.15] |
| 13 | FSK RX finished | whole packet received (REG_5D length) | DS | [S0466 p.15] |
| 12 | FSK RX FIFO almost full | read REG_5E[2:0] words | DS | [S0466 p.15] |
| 11 | DTMF / 5-tone found | read REG_0B[11:8] | DS | [S0466 p.15] |
| 10 | CTCSS/CDCSS tail found | squelch tail eliminated | DS | [S0466 p.15] |
| 9 | CDCSS found | | DS | [S0466 p.15] |
| 8 | CDCSS lost | | DS | [S0466 p.15] |
| 7 | CTCSS found | | DS | [S0466 p.15] |
| 6 | CTCSS lost | | DS | [S0466 p.15] |
| 5 | VOX found | | DS | [S0466 p.15] |
| 4 | VOX lost | | DS | [S0466 p.15] |
| 3 | Squelch found | | DS | [S0466 p.16] |
| 2 | Squelch lost | | DS | [S0466 p.16] |
| 1 | FSK RX sync | start of packet | DS | [S0466 p.16] |

The same table, for BK4829: [S0486 p.21-23]. DS

REG_0C live status: [15] CDCSS negative received, [14] CDCSS positive received, [13:12] CTCSS phase shift (00/01/10/11 = none/120/180/240 deg), [11] CTC2 (55 Hz) received, [10] CTC1
received, [2] VOX, [1] squelch (1 = link/open), [0] interrupt pending; BK4829 adds [4] CTC3 (62 Hz) received. [S0466 p.6], [S0486 p.7] DS

## Handling procedure (as used by all firmware)

1. Enable only the events needed: write REG_3F. Stock K5 init writes `REG_3F = 0`. Examples: squelch found + lost = `0x000C`; CTCSS channel RX adds tail (bit 10), found (7), lost (6) = `0x04CC`; CDCSS RX
   adds tail, CDCSS found (9) / lost (8) = `0x070C`; VOX adds `0x0030`; DTMF adds `0x0800`; FSK RX `0x3000`; FSK TX done `0x8000`; vendor DTMF/5-tone receive `0x0800` alone.
   [S0001 radio.c#L508-L612], [S0001 driver/bk4819.c#L33-L68], [S0086 src/bk_dtmf.c#L144], [S0086 src/bk_fsk.c#L51], [S0086 src/bk_fsk.c#L97] MULTI
   BK4829 stock K1 init writes `REG_3F = 0x07FE` (bits 10..1: tail, CDCSS, CTCSS, VOX, squelch, FSK sync). [S0084 drivers/bk4829/src/lib.rs#L125] SINGLE
2. Detect: read REG_0C and test bit 0. [S0463 p.30], [S0001 app/app.c#L509] MULTI
3. Clear: write `REG_02 = 0x0000`. [S0463 p.30] DS
4. Read REG_02 to get the flags that fired and handle them in a loop until REG_0C[0] is clear. [S0001 app/app.c#L503-L580], [S0235 nicfw/bk4819/fsk.c#L9-L13], [S0086 src/bk_5tone.c#L91-L110] MULTI
5. Clear stale flags before arming a new operation: write `REG_02 = 0` when starting an RX cycle (FSK, DTMF). [S0001 driver/bk4819.c#L868-L888], [S0169 src/docs/content/docs/rfc/physical/04-bk4819-registers.mdx] MULTI
6. When RX state flags overlap (found/lost), firmware tracks state itself; e.g. on CDCSS-lost it re-reads REG_0C[15:14] for the polarity. [S0001 app/app.c#L532-L535] SINGLE

How firmware polls: no stock firmware routes the chip's interrupt line to an MCU pin; the K5 main loop calls the interrupt handler every 10 ms; vendor demos poll REG_0C every 5 ms; nicFW every 10 ms.
[S0001 app/app.c#L865-L883], [S0086 src/bk_fsk.c#L66-L78], [S0235 nicfw/bk4819/fsk.c#L1-L25] MULTI

## GPIO

| Item | Definition | Conf. | Sources |
|---|---|---|---|
| REG_33[14:8] | Output **disable** for GPIO6..GPIO0 (1 = disabled, reset all 1) | DS | [S0466 p.10-11], [S0463 p.33-35] |
| REG_33[6:0] | Output value for GPIO6..GPIO0 when enabled | DS | [S0466 p.11-12] |
| REG_33 reset | `0xFF00` | DS | [S0466 p.25] |
| REG_34[3:0] / [7:4] / [11:8] / [15:12] | Output type of GPIO0 / 1 / 2 / 3 | DS | [S0466 p.12], [S0463 p.35] |
| REG_35[3:0] / [7:4] / [11:8] | Output type of GPIO4 / 5 / 6 | DS | [S0466 p.12], [S0463 p.35] |
| Output types | 0 = high/low (REG_33 value), 1 = interrupt, 2 = squelch, 3 = VOX, 4 = CTCSS/CDCSS compare result, 5 = CTCSS result, 6 = CDCSS result, 7 = tail detection result, 8 = DTMF/5-tone symbol received flag, 9 = CTCSS/CDCSS digital wave, others reserved | DS | [S0463 p.35], [S0486 p.18-19] |
| REG_0A[6:0] | GPIO6..GPIO0 input level | DS | [S0466 p.5] |
| REG_51[14] | 1 = a GPIO is used as external CDCSS input | DS | [S0466 p.19] |

Type semantics from the vendor driver comments: type 4 includes the sub-tone turn-on and the tail turn-off (compare result); type 5 equals REG_0C[10]; type 6 equals REG_0C[14] | REG_0C[15]; type 7 equals REG_0C[11] | [12] | [13];
type 8 equals REG_0B[12]; type 9 is the received sub-tone as a square wave. [S0086 src/bk_driver.c#L690-L710] SINGLE

Reference procedure (vendor): set output: `REG_33 &= ~(0x0101 << n)` then `|= value << n`; then write the type nibble in REG_34/REG_35 (clear the nibble, OR the type). Read input: set the disable
bit (`REG_33 |= 0x100 << n`), then read REG_0A. [S0086 src/bk_driver.c#L690-L752] DS

### Pin numbering

- BK4829 register table (2023): GPIO0 = PIN2, GPIO1 = PIN1, GPIO2 = PIN32, GPIO3 = PIN31, GPIO4 = PIN30, GPIO5 = PIN29, GPIO6 = PIN28. [S0486 p.6], [S0486 p.16-19] DS
- The 2021 BK4819 V3 documents number the same pins the other way (GPIO6 = PIN2: "GPIO6 (PIN2) Input for CDCSS"); the 2022 BK4819 documents renumber to GPIO0 for the same bit. The register bit positions did not change:
  the REG_51[14] bit is "GPIO6 input" in the old notes and "GPIO0 input" in the new ones. [S0482 p.7], [S0027 p.8], [S0466 p.19], [S0486 p.28] CONFLICT ([C010](../../conflicts.md#c010))
- K5 firmware names pins in the old way (`GPIOn_PINxx`) but drives them with the new bit positions: `REG_33` value bit = `6 - n` (the shadow word is updated with `0x40 >> n`). Pin-to-bit: PIN28 -> bit 6 (K5: RX enable),
  PIN29 -> bit 5 (PA enable), PIN31 -> bit 3 (UHF LNA select), PIN32 -> bit 2 (VHF LNA select), PIN1 -> bit 1 (red LED), PIN2 -> bit 0 (green LED). [S0001 driver/bk4819.c#L200-L209], [S0001 driver/bk4819-regs.h#L97-L104] SINGLE
- Initial K5 value `REG_33 = 0x9000` (output disable set for GPIO4 only, bit 15 unknown; all others enabled, all low). [S0001 driver/bk4819.c#L65-L66] SINGLE

Board wiring (LNA switching, PA enable, LEDs) is board specific and not part of the chip interface.

## Variants

| Topic | Variant | Sources |
|---|---|---|
| Vendor pin comments | the vendor driver's `num` argument comment lists PIN17..PIN20/PIN1 (a different package); treat the register bit as the interface | [S0086 src/bk_driver.c#L690-L700] SINGLE |
| Interrupt use | no firmware uses the hardware interrupt pin; all poll REG_0C[0] | [S0001 app/app.c#L865-L883] SINGLE |
| REG_3F at BK4829 init | 0x07FE (K1 stock capture) vs 0 (K5) | [S0084 drivers/bk4829/src/lib.rs#L125] SINGLE |

## Open questions

- Why a CDCSS-lost handler needs a fresh REG_0C read: whether REG_0C bits 15:14 are valid after the flag has been cleared.
- Meaning of REG_33[15] (set in stock init) and whether GPIO output type 4 requires the sub-tone engine to be armed.
