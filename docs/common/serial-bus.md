# Three-wire serial bus (SCN / SCK / SDATA)

Applies to BK4819 and BK4829 alike: both datasheets carry identical bus text, figures and timing tables
[S0455 p.6, p.9] [S0461 p.10, p.14] [S0275 p.11, p.14-15] [S0463 p.5-6] [S0027 p.3] (DS). The bus is a bit-banged
three-wire interface; neither chip needs a hardware SPI peripheral and every implementation in the corpus
drives it with plain GPIO.

Vendor names vs. firmware names: the datasheets call the lines **SCK** (clock), **SCN** (enable, active low) and
**SDATA** (bidirectional data). Firmware calls the same lines SCL, SCN/CS/CSN/SEN and SDA/SDIO.

## Summary

- One transaction = SCN low, **8 address clocks** (1 R/W bit + 7 address bits `A6..A0`), then **16 data clocks**
  (`D15..D0`), then SCN high. Total 24 clocks. All fields MSB first. [S0455 p.6] (DS)
- The chip **latches input on the rising edge of SCK** and **changes its output on the falling edge**. [S0455 p.6] (DS)
- Maximum clock 8 MHz; real firmware runs 100 kHz - 500 kHz. See [Timing used in practice](#timing-used-in-practice).
- Register space is 7-bit (0x00-0x7F), registers are 16 bits wide. [S0455 p.6] (DS)
- Polarity of the R/W bit is **not stated in the vendor text**; every implementation uses `1` = read and `0` = write,
  i.e. the first byte is `reg` for a write and `reg | 0x80` for a read. (MULTI, see [Frame format](#frame-format))

## Pins

| Signal | Pin (both chips, QFN32) | Direction (chip view) | Conf. | Sources |
|---|---|---|---|---|
| SCK | 25 | input | DS | [S0455 p.10-11] [S0461 p.15-16] [S0275 p.16-17] |
| SCN | 26 | input, "SPI enable", active low | DS | [S0455 p.11] [S0461 p.16] [S0275 p.17] |
| SDATA | 27 | bidirectional | DS | [S0455 p.6, p.11] [S0461 p.16] [S0275 p.17] |

The BK4819 2021 datasheet text names the pins as 14/15/16 in section 1.8 but its pin table (and every other
document) says 25/26/27; treat 14/15/16 as a typo. [S0461 p.10, p.16] (DS)

## Frame format

```
          |<------- address byte ------->|<---------------- data word ---------------->|
SCN  ‾‾‾‾‾\_____________________________________________________________________________/‾‾‾‾‾
SCK        0 1 2 3 4 5 6 7  8 9 ...                                                  23
SDATA      R/W A6 ... A0    D15 D14 ...                                              D0
```

| Field | Position | Notes | Conf. | Sources |
|---|---|---|---|---|
| R/W | first bit clocked (bit 7 of the address byte) | `0` = write, `1` = read in all implementations; the vendor figure only labels the bit "R/W" | MULTI | [S0455 p.6] [S0001 driver/bk4819.c#L103] [S0040 bk4819/src/lib.rs#L193] [S0086 src/bk_spi.c#L121] [S0095 v7/board/bk4829.c#L106] [S0084 drivers/bk4829/src/wire.rs#L90] |
| A6..A0 | next 7 bits, MSB first | register number 0x00-0x7F | DS | [S0455 p.6] |
| D15..D0 | next 16 bits, MSB first | write: MCU drives; read: chip drives | DS | [S0455 p.6] |
| Clocks per transaction | 24 | no extra "turnaround" clock: after A0 the host stops driving SDATA and clocks 16 more bits | MULTI | [S0001 driver/bk4819.c#L94-L113] [S0040 bk4819/src/lib.rs#L191-L196] [S0086 src/bk_spi.c#L113-L130] |

Write sequence as the three-byte form used by byte-oriented firmware: byte 0 = `reg & 0x7F`, byte 1 = `value >> 8`,
byte 2 = `value & 0xFF`, each MSB first. [S0235 nicfw/bk4819/bk4819.c#L71-L80] [S0086 src/bk_spi.c#L94-L111] (MULTI)
Read: byte 0 = `reg | 0x80`, then 16 data bits from the chip. [S0235 nicfw/bk4819/bk4819.c#L58-L69] (SINGLE form,
consistent with the rows above)

### BK4829: "24-bit frame" and R/W polarity

The BK4829 uses exactly the same frame as the BK4819; the "24-bit" description in some BK4829 drivers is just the
8 + 16 clocks sent as one shift. [S0275 p.11] (DS) [S0096 src/drivers/bk4829.c#L155-L168] [S0147 Source/radio.c#L113-L136] (SINGLE)

The RT-950 Pro driver comment claims the R/W bit is "opposite of BK4819" and that direction is decided "by SDA state
after the command byte, not bit 7". The same file sends `0x80 | reg` for reads and `reg` for writes, which is the
BK4819 convention, and all other BK4829 drivers do the same. The comment is wrong or at least misleading.
[S0096 src/drivers/bk4829.c#L1-L20] [S0096 src/drivers/bk4829.c#L158-L180] [S0214 source/custom/voice_bus.hpp#L12-L34] (CONFLICT, see [conflicts.md](../conflicts.md#c001): "BK4829 R/W bit polarity")

Chip ID readback (useful as a bus sanity check): REG_00 reads `0x4829` on BK4829 hardware [S0084 drivers/bk4829/src/wire.rs#L34-L35] [S0095 v7/board/bk4829.c#L180] [S0147 Source/radio.c#L172-L180] (MULTI);
the BK4819 register file lists REG_00 default `0x4819` [S0466 p.25] (DS), and a K5-family firmware checks `0x4819`
[S0079 src/main.c#L1790] (SINGLE). The BK4829 table prints "48x9" for the same register. [S0486 p.38] (DS)

## Clocking and level conventions

| Item | Rule | Conf. | Sources |
|---|---|---|---|
| SDATA setup before SCK rising | >= 20 ns (tS, measured from SCN or data to SCK rising) | DS | [S0455 p.9] [S0275 p.15] |
| SDATA hold after SCK rising | >= 10 ns (tHSDATA) | DS | [S0455 p.9] |
| SCN hold after SCK falling | >= 10 ns (tHSCN) | DS | [S0455 p.9] |
| SCK high / low time | >= 25 ns each | DS | [S0455 p.9] |
| SCK frequency | 0 - 8 MHz | DS | [S0455 p.1, p.9] [S0275 p.4, p.14] |
| Rise/fall time of SCK, SCN, SDATA | <= 10 ns | DS | [S0455 p.9] |
| SCK idle level | not specified by the datasheets | - | - |
| SCN idle level | high (inactive) | MULTI | [S0001 driver/bk4819.c#L35-L37] [S0040 bk4819/src/lib.rs#L238-L245] [S0116 cross/rquansheng/src/bk4819_bitbang.rs#L63-L69] |

Observed idle state between transactions in the DualTachyon-lineage and agrif/Kezii drivers: SCN = 1, SCK = 1,
SDATA = 1 (driven). During a transaction SCK is low whenever the chip is not being clocked, and SCN is lowered while SCK is low.
[S0001 driver/bk4819.c#L94-L129] [S0040 bk4819/src/lib.rs#L162-L188] (SINGLE lineage each; they agree)
Other drivers (Beken reference code, RT-470X stock, RT-950 stock) leave SCK low after a transaction or raise SCN
while SCK is still high; the chip evidently tolerates both. [S0086 src/bk_spi.c#L94-L111] [S0070 docs/bk4819.md#L26-L28] [S0096 src/drivers/bk4829.c#L115-L126] (MULTI)

## Write sequence

1. SCN high, SCK low, wait one bit time.
2. SCN low.
3. For each of the 8 address bits (R/W = 0 first, then A6..A0): put the bit on SDATA while SCK is low, wait, raise SCK
   (chip latches), wait, lower SCK.
4. For each of the 16 data bits D15..D0: same bit procedure.
5. Wait, SCN high; return SCK and SDATA to idle (high in K5-style drivers).

[S0001 driver/bk4819.c#L115-L169] [S0040 bk4819/src/lib.rs#L58-L72, L199-L204] [S0116 cross/rquansheng/src/bk4819_bitbang.rs#L99-L207] (MULTI, same electrical sequence)

## Read sequence and SDATA turnaround

1. As write steps 1-3 but with R/W = 1 (first byte `reg | 0x80`).
2. After the last address bit's falling edge, release SDATA: switch the MCU pin to input (enable the input buffer on
   MCUs that have one). The chip starts driving D15 from this falling edge (`tCDV` = 2-25 ns after SCK falling).
3. Wait at least tNXT = 1 us from that falling edge before the next SCK rising edge. [S0455 p.9] (DS)
4. For each of 16 bits: sample SDATA while SCK is low or just after SCK rises (the value only changes on falling edges),
   then pulse SCK high and low.
5. SCN high; switch SDATA back to output and drive it high.

[S0001 driver/bk4819.c#L70-L113] [S0040 bk4819/src/lib.rs#L75-L93, L116-L124] [S0116 cross/rquansheng/src/bk4819_bitbang.rs#L142-L184] (MULTI)

Two sampling styles exist and give identical data on a healthy board:

| Style | Where bit k is sampled | Used by | Sources |
|---|---|---|---|
| Sample before raising SCK | SCK low, after the preceding falling edge | DualTachyon lineage, agrif, Kezii, K1 stock-derived | [S0001 driver/bk4819.c#L70-L92] [S0040 bk4819/src/lib.rs#L75-L93] [S0116 cross/rquansheng/src/bk4819_bitbang.rs#L142-L161] |
| Sample while SCK high | right after the rising edge | Beken reference code, RT-470X stock, RT-890 OEFW, RT-950 stock | [S0086 src/bk_spi.c#L71-L92] [S0070 docs/bk4819.md#L28] [S0225 driver/bk4819.c#L122-L141] [S0096 src/drivers/bk4829.c#L129-L149] |

RT-950 Pro special case: on that board the data line reaches the MCU about 2.25 us late, so reads with a half period
of 2.1-2.2 us were all wrong and 2.3 us was right; two drivers therefore read 17 samples (one before the first
falling edge plus one after each of the 16 falling edges) and pick the alignment where REG_00 returns `0x4829`.
The 17-sample probe exists because the authors treat the vendor text as ambiguous about whether D15 is valid before or after the first falling edge.
[S0084 drivers/bk4829/src/wire.rs#L1-L8, L37-L49, L85-L145] [S0147 Source/radio.c#L138-L186] (SINGLE: both are RT-950 Pro firmware; the Ferrite note says
"all three radios measured")

Observations that follow: a driver should not assume the chip answers faster than ~2.3 us per half period on a
board with long or loaded SDATA traces; sample late (right after the rising edge) or measure. (INFER from the RT-950 data above; DS only guarantees tCDV <= 25 ns at the pin.)

## Timing used in practice

"Half period" = delay between SCK edges. Datasheet minimum is 25 ns (8 MHz); nobody comes close.

| Firmware (lineage) | MCU, clock | Pins | Delay per phase | Effective SCK | Conf. | Sources |
|---|---|---|---|---|---|---|
| DualTachyon S0001 (K5, BK4819) | DP32G030, 48 MHz | SCN PC0, SCL PC1, SDA PC2 | 1 us before/after each edge (3 delays per bit) | ~330 kHz | SINGLE | [S0001 driver/gpio.h#L52-L54] [S0001 driver/bk4819.c#L131-L149] [S0001 board.c#L53] |
| agrif uvk5-rust (K5) | DP32G030 | SCN, SCL, SDA | 1 us "half clock" x2 per bit | ~500 kHz | SINGLE | [S0040 bk4819/src/lib.rs#L51-L69, L155-L159] |
| Kezii rQuansheng (K5) - states it is a port of the C reference | DP32G030 | SCN, SCL, SDA | 1 us default, adjustable | ~330 kHz | SINGLE (same wire sequence as S0001) | [S0116 cross/rquansheng/src/bk4819_bitbang.rs#L1-L8, L60-L86] |
| armel K1/K5v3 (BK4829) | PY32F071 | CSN PF9, SCL PB8, SDA PB9 | 40 NOPs per phase (about 0.8 us at 48 MHz) | ~400 kHz | SINGLE | [S0005 App/driver/bk4829.c#L31-L50] |
| K10 Pro (BK4829) | PY32F071 | SCK PF5, SDIO PF6, CS PF9 | 2 us per phase | ~250 kHz | SINGLE | [S0095 v7/board/bk4829.c#L10-L20, L79-L119] [S0095 docs/pinmap.md#L207-L220] |
| RT-470X stock (BK4819, RE) | AT32F4, 108 MHz | SCK PA2, SDA PA3, SCN PC13 | delay(5) = ~5 us per phase | ~100 kHz | SINGLE | [S0070 docs/bk4819.md#L14-L29] |
| RT-950 Pro stock (BK4829 x2, RE) | AT32F403A, 120 MHz | SCK PE10, SDA PE11, SEN1 PE8, SEN2 PE15 | ~5.17 us per phase | ~97 kHz | SINGLE | [S0096 src/drivers/bk4829.c#L34-L51] [S0084 drivers/bk4829/src/wire.rs#L37-L40] |
| Ferrite (RT-950 Pro) tuned | AT32F403A | as above | writes 1.5 us, reads 3 us per phase | ~330 kHz write | SINGLE | [S0084 drivers/bk4829/src/wire.rs#L42-L49] |
| nicAI950 (RT-950 Pro) | AT32A403A | SCK/SDATA on GPIOE, per-chip select | writes 1 us, reads 5 us per phase | ~500 kHz write | SINGLE | [S0147 Source/radio.c#L113-L168] |
| RT-890 OEFW (BK4819) | AT32F421 | SCL/SDA/CS on GPIOB | `Delay(10)` busy loop (empty counted loop, ~1 us order) | n/a | SINGLE | [S0225 driver/bk4819.c#L75-L79, L104-L141] |
| nicFW890 (BK4819, RT-890) | AT32F421 | SCL/SDA/CS on GPIOB | volatile loop of 10 iterations | n/a | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L13-L19] |
| Beken reference code (S0086 `bk_spi.c`) | unspecified (Quectel-style RTOS) | gpio_set_bk_scl / scn / sda | none in the bit loop; 2 us busy wait before a read | MCU-limited | SINGLE | [S0086 src/bk_spi.c#L14-L51, L113-L130] |

All of these worked on real hardware per their authors. SCK frequency is therefore **not** a limit in practice: the
slowest working rate seen is ~100 kHz, the fastest ~500 kHz, the datasheet maximum 8 MHz. (INFER from the table.)

MCU-specific notes (not chip behaviour):

| Note | Conf. | Sources |
|---|---|---|
| DP32G030 needs the pin's input-enable bit (PORTCON IE) set before reading SDATA and cleared afterwards; the direction register is switched for the read | SINGLE | [S0001 driver/bk4819.c#L70-L92] |
| K1-family radios shadow REG_30 and REG_47 writes (skip an identical write) | SINGLE | [S0005 App/driver/bk4829.c#L226-L262] |
| On RT-470X the BK4819 SDATA is shared with the FM-chip SDA; keep the FM chip's SCL low while talking to the BK4819 | SINGLE | [S0070 docs/bk4819.md#L18-L21, L367] |
| Two BK4829 on one bus share SCK and SDATA, each has its own select line | SINGLE | [S0096 src/drivers/bk4829.c#L10-L13] [S0147 Source/radio.c#L113-L136] |

## Bus not guaranteed by the datasheets

- Whether D15 is valid before the first SCK rising edge after the address byte, and exact SCK idle level: not stated. (see sampling table)
- No documented timeout, CRC or acknowledge. Drivers use `0xFFFF` as their own "no answer" marker (an absent chip or unverified read alignment), which is a software convention, not chip behaviour. [S0095 v7/board/bk4829.c#L140-L143] [S0147 Source/radio.c#L183-L189] (SINGLE)
- The Beken reference code also declares an I2C-style 8-bit device ID `0x5C` and an (inactive) I2C implementation; no datasheet
  mentions an I2C mode for BK4819/BK4829. [S0086 inc/bk_include.h#L10] [S0086 src/bk_i2c.c#L1-L55] (SINGLE; treat as dead code)

## Open questions

- Required wait after SCN rises before the next SCN fall (a minimum SCN-high time is not in the datasheets; implementations wait >= 1 half period).
- Whether the chip tolerates SCK being high while SCN falls (all K5-style drivers lower SCK first).

See also (source conflicts): [C051](../conflicts.md#c051) Bus pin numbers in the 2021 datasheet text; [C061](../conflicts.md#c061) Lineage independence corrections (affects MULTI tags).
