# BK4829 versus BK4819: master difference list

Scope: what changes for a driver author when the same radio design carries a BK4829 instead
of a BK4819. For every area the last column says whether the BK4819 feature page applies
unchanged. BK4819 pages are `docs/bk4819/features/<topic>.md` (topic names provisional);
register pages for BK4829 are `docs/bk4829/registers/REG_XX.md` (worker K5a).

Reading guide: "DS" rows compare the two vendor documents field by field: BK4829 Registers
Table [S0486] against BK4819 Registers V1.1 [S0466] and BK4819 TRM [S0463]. Code rows compare
stock-derived BK4829 firmware (K1 stock S0046, RT-950 stock via S0214/S0084/S0147, K10 Pro
stock S0095) with the BK4819 baseline drivers S0001/S0002. Vendor reset values for both chips
are in [S0486 p.38-40] and [S0466 p.25-26].

Applicability key: **YES** page applies unchanged, **PARTIAL** read the BK4829 feature page
for the listed deltas, **NO** use the BK4829 page only.

## Summary table

| Area | BK4819 | BK4829 | BK4819 page applies? |
|---|---|---|---|
| Bus, protocol | 3-wire, R/W bit + 7-bit address + 16 data bits, SCK max 8 MHz | identical | YES (section 1) |
| Chip ID (REG_00 read) | 0x4819 reset value | 0x4829 | YES (value only) |
| RF coverage | 18-660, 840-1300 MHz | 18-580, 760-1160 MHz | PARTIAL (section 2) |
| TX power range, current, sleep | -24..+7 dBm; RX 42 mA, TX 34 mA, sleep 200 uA | -5..+8 dBm; RX 49 mA, TX 43 mA, sleep 30 uA | PARTIAL |
| REG_37 supplies/DSP bits | DSP enable bit 2, PLL LDO bits | DSP enable bit 15, ANA/RF/VCO LDO enable bits 4/3/2 | NO |
| Stock init values | K5 stock set (REG_37 0x1D0F ...) | different set (REG_37 0x9D1F ...) | NO (section 4) |
| REG_30 TX/RX words | RX 0xBFF1, TX 0xC1FE | same words | YES |
| AGC registers REG_10-14/49/7B/7E | same field layout | same layout, different stock values | PARTIAL |
| RF IF filter REG_43 | 1.7 ... 4.5 kHz table | 2.0 ... 5.5 kHz table | NO |
| REG_3D IF select | documented (0x2AAB = 8.46 kHz IF) | not in table (reset 0x0000) | NO |
| AF filter control REG_2B | bits 15:14 DC-cancel + filter bits | filter bits only | PARTIAL |
| REG_28/29 | compander ratio/point tables | AF noise gate + HPF1 | NO |
| REG_31 bit 3 | compander enable | compander enable | YES (switch only) |
| REG_48 AF gain | gain1 <11:10>, gain2 -26..+5.5 dB | gain2 -28..+3.5 dB, no gain1 field | PARTIAL |
| REG_7D mic/ALC | mic <4:0>, ALC off in REG_4B<5> | mic <5:0>, ALC off in REG_7D<6> | NO |
| Squelch delay REG_4E | <13:11> open, <10:9> close | <15:12> open, <11:8> close | PARTIAL |
| Squelch thresholds REG_4D/4F/78 | same | same | YES |
| CTCSS/CDCSS words REG_07/08/52 | same formulas | same formulas | YES |
| REG_51 bit 13 polarity (DCS TX) | 0 = word as given | 1 = word as given (evidence) | NO for DCS |
| CTCSS scan readout REG_68 | /20.64888 | /20.64888 (DS), about /20.38 (one bench) | PARTIAL, CONFLICT ([C049](../conflicts.md#c049)) |
| RSSI REG_67 | dBm = raw/2 - 160 | same | YES |
| AFC REG_73 | disable bit 4, range <13:11> | same fields | YES |
| AF route REG_47<11:8> | 0,1,2,3,6,8 documented; 9 = BYP (TRM) | 0,1,2,3,6,8 documented; 9 untested | PARTIAL |
| Tone generator REG_70/71/72 | tone words x10.32444 | same words; extra behaviour (swell, shared REG_70) | PARTIAL |
| FSK modem REG_58/59/5A-5F | 1200 baud documented | same registers; FIFO byte order, 2400 and TX AC-coupling findings | PARTIAL |
| TX deviation REG_40 | 0x4D0 reset | 0x4D0 reset; stock writes 0x3516 / 0x050A | YES (formula) |
| TX audio mute REG_50 | 0x3B20/0xBB20 in K5 code | 0x3B18/0xBB18 in all BK4829 stock code | PARTIAL |
| DSB / SSB TX | not a chip feature (closed forks claim DSB) | no usable DSB; none | n/a |
| RAW/BYP receive | route 9 + REG_7E (TRM p.41) | not demonstrated | PARTIAL |
| Sensitivity | -123 dBm typ. | -123 dBm typ.; field reports better below 120 MHz | n/a |

Detailed rows follow, grouped by area.

## 1. Bus and chip identity

| Fact | Conf. | Sources |
|---|---|---|
| Both chips use the same 3-wire interface (SCK, SCN enable, bidirectional SDATA), 8 MHz max SCK, same timing table (tHIGH/tLOW 25 ns, tS 20 ns, tHSDATA 10 ns, tCDV 2-25 ns, tNXT 1 us). A write is R/W bit, A6..A0, then D15..D0 MSB first; a read sets bit 7 of the address byte. | DS | [S0275 p.11] [S0275 p.14-15] [S0455 p.9] [S0463 p.5-6] |
| BK4829 code drives the read with the same `reg|0x80` convention as BK4819 code. A comment in one RT-950 driver claiming "bit 7 is opposite of BK4819" is wrong (see conflicts C6). | MULTI | [S0005 App/driver/bk4829.c#L238] [S0001 driver/bk4819.c#L103] [S0095 v7/board/bk4829.c#L106] |
| REG_00 reads 0x4829 on the BK4829 (BK4819 reset value 0x4819). The vendor BK4829 table prints the REG_00 default as "48x9". | MULTI | [S0084 drivers/bk4829/src/lib.rs#L325-L329] [S0084 drivers/bk4829/src/wire.rs#L35] [S0129 src/drivers/bk48x9/bk4829.c#L17] [S0486 p.38] |
| The BK4829 datasheet does not say whether read data bit 15 is valid before or after the first falling SCK edge; Ferrite probes both alignments (17 samples) and keeps the one where REG_00 = 0x4829. K5-style drivers sample with the BK4819 timing. | SINGLE | [S0084 drivers/bk4829/src/wire.rs#L1-L33] |
| Ferrite measured on its board: reads fail at half-SCK periods under 2.3 us (the data line comes back about 2.25 us late) while writes work down to 1 us; stock drives about 5 us per half period. Board-specific, not a chip limit. | SINGLE | [S0083 manual/33-power-battery.md#L97] [S0083 manual/37-terminal-cps.md#L186] |
| K1 stock and its forks cache REG_30 and REG_47 only to skip redundant writes (avoids audio pops); registers are readable. A "cannot read back" reading of that cache (lead 11) is not supported. | MULTI | [S0005 App/driver/bk4829.c#L226-L268] [S0534 App/driver/bk4829.c#L1162-L1169] [S0083 manual/33-power-battery.md#L101] |

BK4819 bus feature page: **YES**.

## 2. Frequency coverage, power, current

| Fact | BK4819 | BK4829 | Conf. | Sources |
|---|---|---|---|---|
| Operating range, RX and TX | 18-660 MHz and 840-1300 MHz | 18-580 MHz and 760-1160 MHz | DS | [S0455 p.1] [S0455 p.7] [S0275 p.4] [S0275 p.13] |
| TX power programmable | -24 to +7 dBm | -5 to +8 dBm | DS | [S0455 p.8] [S0275 p.8] [S0275 p.14] |
| Supply current RX / TX / sleep | 42 / 34 mA / 200 uA | 49 / 43 mA / 30 uA | DS | [S0455 p.7] [S0275 p.12] |
| Mic sensitivity / TX SINAD | 12 mV / 51 dB | 11 mV / 49 dB | DS | [S0455 p.8] [S0275 p.14] |
| Receiver sensitivity typ. | -123 dBm | -123 dBm (min -124) | DS | [S0455 p.7] [S0275 p.13] |
| Synthesizer settle on channel change | not stated | below 0.3 ms | DS | [S0275 p.8] |
| Crystal | 26 MHz default | 26 MHz default, +-2.5 ppm | DS | [S0455 p.4] [S0275 p.8] |

Software limits do not follow the chip spec:

| Firmware | Limits used | Conf. | Sources |
|---|---|---|---|
| K1 / K5v3 F4HWN (to v7) and K10 Pro stock | 18-630 and 840-1300 MHz (BK4819-style) | MULTI | [S0430] [S0095 v7/board/bk4829.c#L217-L221] |
| K10 Pro stock band calibration table | segments up to 580 MHz (last 470-580) | SINGLE | [S0095 v7/board/bk4829.c#L223-L230] |
| RT-950 Pro nicAI950 | 18-580 and 760-1160 MHz (datasheet) | SINGLE | [S0147 Source/radio.c#L77-L80] |
| Ferrite (RT-950 Pro) | receive 18-630 and 756-1300 MHz; "PLL reported to lock wider"; above 1000 MHz receive only | SINGLE | [S0083 manual/09-vfo.md#L73] |
| D10S spectrum | enforces datasheet windows; rejects 580-760 and above 1160 | SINGLE | [S0237 docs/bk4829-rf-limits.md] |
| uvk6-reborn BK4829 backend | 18-660 and 760-1300 MHz | SINGLE | [S0129 src/drivers/bk48x9/bk4829.c#L6-L12] |

Bench evidence (UV-K1, SINGLE each): the datasheet ranges are accepted by the radio; sensitivity
(MDS) measured -102 dBm at 1000 MHz, -77 dBm at 1160 and 1200 MHz, nothing at 1225 MHz, against
-70 dBm at the same band noted earlier on a BK4819 [S0430]. The 580-760 MHz gap can be
tuned in firmware (spectrum sweep through the gap shows signals) but the datasheet does not
cover it [S0430]. The pages at 1.2 GHz are therefore usable but outside the guaranteed range.

BK4819 feature page: **PARTIAL** (frequency word formula identical, limits differ; set-frequency
page is owned by K1).

## 3. Crystal, IF and frequency words

| Fact | Conf. | Sources |
|---|---|---|
| REG_38/39 frequency word (10 Hz units, low word then high word), REG_3B/3C crystal fields and tone/CTCSS word formulas (x10.32444 and x20.64888 for 26 MHz) are the same in both vendor tables. | DS | [S0486 p.21] [S0486 p.4-5] [S0466 p.14] [S0463 p.8] [S0463 p.13] |
| BK4819 documents REG_3D as the IF selection (reset 0x2AAB = 8.46 kHz IF, 0xE555 = 4.23 kHz, doubled when REG_43<5> = 1). The BK4829 table has no REG_3D text and its default table shows REG_3D = 0x0000 but REG_1D = 0x2AAB (BK4819: REG_1D 0x0000, REG_3D 0x2AAB). BK4829 stock firmware writes REG_1D = 0xE555, the value the BK4819 table names the 4.23 kHz IF. Inferred: the IF-select register moved from REG_3D to REG_1D on BK4829. K1-family firmware additionally still writes REG_3D (0x2AAB for FM, 0 for USB); the stock K1 decompile does not. | INFER | [S0466 p.14] [S0486 p.39] [S0466 p.26] [S0046 openocd/fw_annotated.c#L19420] [S0005 App/driver/bk4829.c#L178] [S0005 App/radio.c#L1207] |
| REG_3E (band-select threshold = VCO max / 96 / 640) is documented the same on both chips; stock init writes 0x94C6 on BK4829 and 0xA037 on K5. | MULTI | [S0486 p.21] [S0466 p.14] [S0046 openocd/fw_annotated.c#L19423] [S0001 driver/bk4819.c#L64] |

BK4819 page: **YES** for words; **NO** for REG_3D semantics.

## 4. Power-up and stock register tables

Full sequences with golden vectors: [sequences/init.md](sequences/init.md).

| Fact | BK4819 (K5 stock / baseline) | BK4829 stock | Conf. | Sources |
|---|---|---|---|---|
| REG_37 start-up | 0x1D0F | 0x9D1F (bit 15 DSP enable, LDO enables 4:2) | MULTI | [S0001 driver/bk4819.c#L41] [S0046 openocd/fw_annotated.c#L19391] [S0214 source/custom/voice_rx.hpp#L16] [S0486 p.20-21] |
| REG_37 receive on | 0x1F0F | 0x9F1F (bit 9 set: RF LDO 2.7 V) | MULTI | [S0001 driver/bk4819.c#L361] [S0005 App/driver/bk4829.c#L871] [S0084 drivers/bk4829/src/lib.rs#L151] |
| REG_37 TX | 0x1D0F | 0x9D1F | MULTI | [S0005 App/driver/bk4829.c#L1203] [S0214 source/custom/voice_tx_registers.hpp#L58-L60] |
| REG_37 sleep (with REG_30 = 0 first) | 0x1D00 | 0x1D00 | MULTI | [S0001 driver/bk4819.c#L474-L475] [S0005 App/driver/bk4829.c#L1075-L1078] [S0214 source/custom/voice_rx.hpp#L33] |
| REG_3F interrupt mask after init | 0 | 0 (K1) or 0x07FE then reprogrammed (RT-950) | MULTI | [S0046 openocd/fw_annotated.c#L19439] [S0214 source/custom/voice_rx.hpp#L19] |
| REG_36 PA | 0x0022 | 0x0022 (K1, K10 Pro); RT-950 writes REG_36 only at key-up (0x007F / 0x0057) | MULTI | [S0001 driver/bk4819.c#L42] [S0046 openocd/fw_annotated.c#L19392] [S0095 v7/board/bk4829.c#L196] [S0214 source/custom/voice_tx_registers.hpp#L90] |
| AGC table REG_10..14 | 0x007A / 0x027B / 0x037B / 0x03BE / 0x0019 (REG_49 0x2A38, REG_7B 0x8420) | 0x0318 / 0x033A / 0x03DB / 0x03DF / 0x0210 (REG_49 0x2AB2, REG_7B 0x73DC) | MULTI | [S0001 driver/bk4819.c#L171-L180] [S0046 openocd/fw_annotated.c#L19393-L19399] [S0214 source/custom/voice_rx.hpp#L16-L17] [S0095 v7/board/bk4829.c#L196-L198] |
| REG_1F (PLL/VCO bits) | 0x5454 | K1/K10 0xC65A, RT-950 0x865A | MULTI | [S0001 driver/bk4819.c#L63] [S0046 openocd/fw_annotated.c#L1912] [S0214 source/custom/voice_rx.hpp#L18] [S0095 v7/board/bk4829.c#L201] |
| REG_7D | 0xE940 (mic in <4:0>) | 0xE920 start-up; K1 runtime `0xE940 | mic(6 bit)`; RT-950 0xE912 | MULTI | [S0001 driver/bk4819.c#L45] [S0005 App/radio.c#L844] [S0214 source/custom/voice_rx.hpp#L26] |
| REG_48 | 0xB3A8 | K1/K10 0x33A8; RT-950 0xB3BF then 0xB3FF | MULTI | [S0001 driver/bk4819.c#L46] [S0046 openocd/fw_annotated.c#L19401] [S0214 source/custom/voice_rx.hpp#L21-L26] |

Other registers that BK4829 stock firmware writes and K5 stock does not (K1 stock list, from
the decompile and the K1 driver, identical in K10 Pro stock): REG_1C 0x07C0, 1D 0xE555, 1E 0x4C58,
73 0x4691, 77 0x88EF, 28 0x0B40, 29 0xAA00, 2A 0x6600, 2C 0x1822, 2F 0x9890, 53 0x2028, 46 0x600A,
4A 0x5430, 07 0x61CE, 40 0x3516. MULTI [S0046 openocd/fw_annotated.c#L19385-L19439]
[S0005 App/driver/bk4829.c#L100-L202] [S0095 v7/board/bk4829.c#L194-L206]. The RT-950 Pro stock
list differs in REG_2C (0x0022), 77 (0xCCEF), 46 (0x6050), 40 (RMW to 0x34D2) and adds
4D/4E/4F (0xA004/0x3815/0x3F3B), 25, 3A, 74, 75, 44, 45, 54, 55 [S0214
source/custom/voice_rx.hpp#L15-L28] [S0084 drivers/bk4829/src/lib.rs#L122-L136]. One older RT-950
driver table (S0096) disagrees on REG_1C and REG_2A (conflict C7).

BK4819 init page: **NO** (values and REG_37 bits differ). The register-write mechanics, soft
reset (REG_00 = 0x8000 then 0) and DTMF coefficient table (REG_09, sixteen words 0x006F ...
0xF09F) are identical on both chips [S0001 driver/bk4819.c#L40-L62] [S0005
App/driver/bk4829.c#L108-L111] MULTI.

## 5. AGC

| Fact | Conf. | Sources |
|---|---|---|
| REG_10-14 (gain tables), REG_49 (AGC thresholds, high/low LO), REG_7E (AGC fix, fix index, DC filter) have the same field layout and meaning in both tables. | DS | [S0486 p.8-9] [S0486 p.37] [S0466 p.6-7] [S0466 p.23-24] |
| BK4829 REG_7E reset 0x302E equals the BK4819 value; K1 stock writes 0x303E. | MULTI | [S0486 p.39] [S0466 p.26] [S0046 openocd/fw_annotated.c#L19433] |
| Fixed AGC index encoding on BK4829: 0..3 map to 0..3, -1..-4 map to 7..4 (REG_7E<14:12>), with REG_7E<15> = 1. | SINGLE | [S0536 App/driver/bk4829.c#L360-L377] [S0486 p.37] |
| The vendor tables list LNA-short gains 0/-11/-16/-19 dB on both chips; community driver code uses 0/-19/-24/-28 on BK4829, and a third measured set "read from spectrum" appears in one K1 comment. Not a chip difference. | SINGLE | [S0486 p.8] [S0466 p.6] [S0005 App/driver/bk4829.c#L396-L426] [S0532 App/driver/bk4829.c] |

BK4819 AGC page: **PARTIAL** (layouts apply; use BK4829 stock values).

## 6. Receive RF filter, REG_43 (substantial difference)

Details and worked decodes: [features/filters-bandwidth.md](features/filters-bandwidth.md).

| Field | BK4819 table | BK4829 table | Conf. | Sources |
|---|---|---|---|---|
| REG_43<14:12> and <11:9> codes 0..7 | 1.7, 2, 2.5, 3, 3.75, 4, 4.25, 4.5 kHz | 2, 2.5, 3, 3.5, 4, 4.5, 5, 5.5 kHz | DS | [S0466 p.16-17] [S0486 p.24-25] |
| <8:6> TX LPF2 codes | 100=4.5, 101=4.25, 110=4, 111=3.75, 000=3, 001=2.5, 010=2.75, 011=3.5 | 100=5.5, 101=5, 110=4.5, 111=4, 000=3, 001=2.5, 010=2.75, 011=3.5 | DS | [S0466 p.17] [S0486 p.25] |
| <5> doubles RF bandwidth, <5:4> BW mode, <2> 6 dB gain after FM demod | same | same | DS | [S0466 p.17] [S0486 p.25] |

The common literal words (0x3028 wide, 0x4048 or 0x4008 narrow) are the same on K5, K1, K10
Pro and RT-950, so the same word selects a slightly wider RF filter on BK4829 [S0001
driver/bk4819.c#L295-L297] [S0095 v7/board/tx_board.c#L122] [S0214
source/custom/voice_tx_registers.hpp#L11] MULTI. BK4819 filter page: **NO** (tables differ).

## 7. AF filters, emphasis, compander, gain stages

| Area | BK4819 | BK4829 | Conf. | Sources |
|---|---|---|---|---|
| REG_2B bits 10:8 and 2:0 (RX HPF300, LPF3K, de-emphasis, TX HPF300, LPF1, pre-emphasis disables) | documented | same bits, same meaning | DS | [S0466 p.8-9] [S0486 p.11-12] |
| REG_2B bits 15:14 (CTCSS/AF DC cancellation after demod), reset 0xC000 | present | absent, reset 0x0000 | DS | [S0466 p.8] [S0486 p.11] [S0466 p.25] [S0486 p.38] |
| REG_28 / REG_29 | expander / compressor ratio, 0 dB point, noise point | REG_28<11:9> RX HPF1, <8> RX AF noise gate enable, <7:0> gate level; REG_29<11:9> TX HPF1 | DS | [S0466 p.8] [S0486 p.10] |
| REG_2A, REG_2C, REG_2E, REG_2F | not documented | noise-gate time constants (2A), pre/de-emphasis DRC and pre-emphasis gain (2C), CTCSS Tx gain2 (2E), de-emphasis gain and TX soft limiter (2F) | DS | [S0486 p.11-14] |
| REG_31 bit 3 compander switch | yes | yes | DS | [S0466 p.10] [S0486 p.15] |
| REG_48 | gain1 <11:10>, gain2 <9:4> -26..+5.5 dB | gain2 <9:4> -28..+3.5 dB (0.5 dB steps), AF DAC gain <3:0> same | DS | [S0466 p.18] [S0486 p.26-27] |
| REG_54/55 and REG_44/45, 74/75 (AF response coefficients) | documented, same reset words | same reset words | DS | [S0466 p.18] [S0486 p.26] [S0486 p.30] |

K1 firmware adds a user-selectable receive audio profile (REG_54/55 pairs 0x9009/0x3200 ... 0x8566/0x3D00,
REG_2B 0x0000...0x0500) [S0005 App/radio.c#L60-L117] SINGLE, and its author states the "RxA"
setting touches only REG_54/55 and the normal FM path keeps HPF300, LPF3K and de-emphasis [S0431]
SINGLE. Compander details: [features/compander.md](features/compander.md). BK4819 compander
page: **NO** (only the REG_31<3> switch carries over). BK4819 AF-filter feature pages:
**PARTIAL** (REG_2B low bits apply).

## 8. Squelch

Details: [features/squelch.md](features/squelch.md).

| Fact | Conf. | Sources |
|---|---|---|
| REG_4E delay fields: BK4819 <13:11> open, <10:9> close (5 ms units text) versus BK4829 <15:12> open, <11:8> close. Reset value 0x6F08 on both chips, so fixed-value drivers (K5 and K1 both write 0x6F00 + glitch) behave alike; only drivers that change the delay must use the chip's own layout. | DS | [S0466 p.18] [S0486 p.27] [S0001 driver/bk4819.c#L332] [S0005 App/driver/bk4829.c#L807-L815] |
| RT-950 stock writes REG_4E = 0x3815 (open delay 3, close delay 8, glitch 0x15); Ferrite wrote the BK4819 bit positions first and had to fix it (a scan step's 0 also cleared part of the close delay). | MULTI | [S0214 source/custom/voice_rx.hpp#L22] [S0083 manual/12-squelch.md#L69] [S0084 drivers/bk4829/src/lib.rs#L440-L453] [S0170 src/drivers/src/bk4829.rs#L446-L449] |
| REG_4D, 4F, 78 thresholds, REG_63/65/67 indicators and REG_0C<1> result: same fields. REG_77 squelch-mode select is documented only for BK4819 (0x88/0xA8, 0xAA, 0xCC, 0xFF); BK4829 stock writes REG_77 0x88EF (K1) / 0xCCEF (RT-950) without documentation. | DS | [S0466 p.23] [S0486 p.27] [S0486 p.33-34] [S0046 openocd/fw_annotated.c#L19425] [S0214 source/custom/voice_rx.hpp#L22] |
| K1-family firmware (S0005 lineage) reads squelch through interrupt events (REG_3F bits 3:2); uvk6-reborn says REG_0C<1> "does not hold a steady state" on K1, while Ferrite reads REG_0C<1> with a 30 ms/100 ms debounce. | CONFLICT ([C045](../conflicts.md#c045)) | [S0129 src/drivers/bk48x9/css.c#L1-L14] [S0005 App/radio.c#L874] [S0083 manual/12-squelch.md#L77] |

BK4819 squelch page: **PARTIAL**.

## 9. CTCSS, CDCSS, tails

Details: [features/ctcss.md](features/ctcss.md).

| Fact | Conf. | Sources |
|---|---|---|
| REG_07 word formulas (CTC1 x20.64888, CTC2 25391/f, CDCSS bit rate), REG_08, REG_52 thresholds and tail phase, REG_0C<15:10>, REG_69/6A: identical text in both tables. | DS | [S0466 p.4-5] [S0466 p.20] [S0486 p.4-5] [S0486 p.29] |
| Tail words are the same on both chips: REG_52 = 0x828F | (phase << 13) for DCS 134.4 Hz or 120/180/240 degree shifts; 55 Hz tail through REG_07 (0x046F in K5 and K1 code, 0x0471 in RT-950 stock). | MULTI | [S0001 driver/bk4819.c#L708-L737] [S0005 App/driver/bk4829.c#L1406-L1456] [S0214 source/custom/voice_tx_registers.hpp#L81-L86] |
| REG_51<13>: on BK4819 K5 code a normal DCS code is sent with bit 13 = 0 and the normal Golay word; on BK4829 a normal code needs bit 13 = 1 (0xA000 | gain) with the same normal word, and with bit 13 = 0 the chip sends the complement. Vendor text says "1 = transmit negative code" for both. | MULTI | [S0001 driver/bk4819.c#L220-L229] [S0005 App/driver/bk4829.c#L496] [S0214 source/custom/voice_tx_registers.hpp#L39-L44] [S0084 drivers/bk4829/src/tx.rs#L20-L25] [S0095 v7/board/bk4829.c#L586-L606] [S0083 manual/16-tones.md#L67] |
| REG_68 CTCSS scan readout scale: vendor /20.64888; K5 and K1 code divide by 20.64888 (x4843/10000); Ferrite bench on a BK4829 read 88.5 Hz as 87.3 Hz and settled on about 20.38 counts/Hz. | CONFLICT ([C049](../conflicts.md#c049)) | [S0486 p.34] [S0001 driver/bk4819.c#L774] [S0005 App/driver/bk4829.c#L1573] [S0084 drivers/bk4829/src/lib.rs#L662-L674] [S0083 manual/22-tone-search-counter.md#L31] |

BK4819 CTCSS page: **PARTIAL** (words and tails apply; DCS polarity bit and scan scale differ).

## 10. RSSI, noise, AFC

| Fact | Conf. | Sources |
|---|---|---|
| RSSI: dBm = REG_67<8:0>/2 - 160 on both chips. | DS | [S0466 p.22] [S0486 p.34] |
| After a retune the first RSSI read may still reflect the previous point: K1 spectrum and scanner code discards one read, with a glitch-count wait before it. | SINGLE | [S0237 docs/bk4829-upstream-evidence.md] [S0129 src/drivers/bk48x9/bk4829.c#L205-L212] |
| REG_62 (signal strength after Rx ADC), REG_66 (upper/lower channel power), REG_6E (AF frequency out, Freq = Nout x 25390.625 / Rout), REG_53 (ALC time constants) are documented only for BK4829. | DS | [S0486 p.29-30] [S0486 p.33-35] |
| AFC: REG_73<4> = 1 disables AFC, REG_73<13:11> range (000 widest), same on both chips; K1 stock REG_73 = 0x4691; K1 forks set the disable bit for AM, RAW and BYP. A user-facing "AFCR 0..7" field has no register in any BK4829 source. | MULTI | [S0466 p.23] [S0486 p.36] [S0237 docs/bk4829-afc-status.md] [S0005 App/radio.c#L1208] |
| BK4819 K6 code also programs an AFC speed field (REG_73 bits 10:5) and a level; the BK4829 back-end of the same project makes both no-ops. | SINGLE | [S0129 src/drivers/bk48x9/bk4819.c] [S0129 src/drivers/bk48x9/bk4829.c#L134-L135] |

BK4819 RSSI page: **YES**; AFC page: **YES** (disable bit), speed field not shown for BK4829.

## 11. AF output routes, bypass and raw modes

| Fact | Conf. | Sources |
|---|---|---|
| REG_47<11:8> documented values are the same on both chips (0 mute, 1 normal, 2 tone out RX, 3 beep out TX with REG_03[9] = 1 [sic], 6 CTCSS/CDCSS out, 8 FSK out). BK4829 stock always writes the low byte as 0x42 (0x6042 | route<<8; 0x6142 while keyed). The BK4819 K5 code writes 0x6040. | MULTI | [S0466 p.17] [S0486 p.26] [S0001 driver/bk4819.c#L343] [S0046 openocd/fw_annotated.c#L18869] [S0084 drivers/bk4829/src/lib.rs#L154-L157] |
| Ferrite found that REG_47 = 0x6040 | route (power-on low byte) gave no receive audio on the RT-950 Pro; the low byte 0x42 must be written. | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L413-L424] |
| BK4819 TRM defines bypass: REG_47 |= 9<<8 | 3 and REG_7E<5:3> = 000. BK4829 K1 firmware builds a BYP profile with route 1, all REG_2B disable bits and REG_73<4> = 0, plus REG_3D 0x2AAB; RAW = RX filters off, AFC off, REG_3D 0. Maintainer reports no BK4829 equivalent of the BK4819 RAW/BYP experiments found. Ferrite bench tried route 9. | CONFLICT ([C050](../conflicts.md#c050)) | [S0463 p.41] [S0005 App/driver/bk4829.c#L1135-L1190] [S0005 App/radio.c#L1104-L1120] [S0433] [S0083 manual/37-terminal-cps.md#L173] |
| K1 uses "baseband" routes 4 and 5 for RAW/USB output on BK4819 community code; BK4829 vendor lists them reserved. | SINGLE | [S0005 App/driver/bk4819.h#L25-L45] [S0486 p.26] |

BK4819 audio-route page: **PARTIAL**.

## 12. Tones, DTMF, scrambler

Details: [features/tone-generator.md](features/tone-generator.md).

| Fact | Conf. | Sources |
|---|---|---|
| REG_70 (tone1 enable/gain, tone2/FSK enable/gain), REG_71 (tone1 and scrambler word), REG_72 (tone2 and FSK rate) have identical definitions and reset words (0x8517, 0x2854); word = Hz x 10.32444 for 26 MHz. | DS | [S0466 p.22-23] [S0486 p.35] |
| BK4829 internal tones go out through REG_30 = 0xC3FA (mic ADC off); local beeps through route 3 with REG_30 = 0x0302. Same words in K5 baseline code. | MULTI | [S0084 drivers/bk4829/src/tx.rs#L11-L12] [S0095 v7/board/tx_signals.c#L350-L366] [S0214 source/custom/voice_tx_registers.hpp#L12] |
| The generator output is phase-continuous; Ferrite sees the first tone after entering tone transmit swell with a time constant of about 80 ms. | SINGLE | [S0048 README.md#L25-L27] [S0083 manual/16-tones.md#L56] |
| REG_70 is shared by tone TX, the DTMF detector (K1/Ferrite write 0xC5C5 for detection) and the FSK modem, so decoders and TX must coordinate ownership. | SINGLE | [S0437] [S0084 drivers/bk4829/src/lib.rs#L562-L576] |
| Scrambler: REG_31<1> and REG_71 frequency word 0x68DC + type x 1032 (K5 uses 0x68DC + type x 0x0408 = 1032): same on K5, K1 and K10 Pro stock. | MULTI | [S0001 driver/bk4819.c#L403-L405] [S0005 App/driver/bk4829.c#L917-L925] [S0095 v7/board/tx_board.c#L68-L72] |

BK4819 tone-generator page: **PARTIAL**.

## 13. FSK modem

Details: [features/fsk.md](features/fsk.md); sequences: [sequences/fsk.md](sequences/fsk.md).

| Fact | Conf. | Sources |
|---|---|---|
| REG_58, 59, 5A-5E, 5F, 0B bit definitions equal in both tables except REG_58<7:6> (BK4819: "11 = FSK enable") which the BK4829 table omits. Every working BK4829 value still has bits 7:6 = 11 (0x00C1, 0x00C8, 0x3FC3, 0x03C4). | DS | [S0466 p.20-21] [S0486 p.31-33] [S0084 drivers/bk4829/src/lib.rs#L258-L262] |
| BK4829 FIFO word carries the first byte off the air in the LOW half (three independent bench reports). Unknown for BK4819. | MULTI | [S0438] [S0083 manual/27-decoders.md#L47] [S0005 App/apps/pocsagrx/pocsagrx_app.c#L27-L30] |
| TX modulator through the FSK FIFO is AC-coupled on UV-K1: levels are not held through long runs of equal bits (NRZ POCSAG data fails, alternating preamble works). Not tested on BK4819. | SINGLE | [S0436] |
| FSK hardware scrambler (REG_59<13>) must be off for non-BK receivers; AirCopy code turns it on (REG_59 = 0x2868 at TX start). | SINGLE | [S0436] [S0005 App/driver/bk4829.c#L1710] |
| Direct 2-FSK 2400 baud receive works on RT-950 stock (REG_58 0x00C8) and on UV-21 on air (0x00E9 + REG_72 0x60CB, 41 of 44 packets); FFSK 1200/1800 never synced on UV-21. TX at 2400 on K1 reported not working ("needs proprietary macros" comment); the same macro remark exists in the BK4819 TRM. | CONFLICT ([C040](../conflicts.md#c040)) | [S0084 drivers/bk4829/src/lib.rs#L258-L262] [S0438] [S0005 App/driver/bk4829.c#L1098-L1107] [S0463 p.17] |
| FSK1200 AirCopy register set (REG_58 0x00C1, REG_72 0x3065, REG_5C 0x5665, REG_5D 0x4700, REG_5E 0x3204, REG_59 0x0068/0x2868/0x3068/0x4068/0x8068) is the same on K5 and K1; REG_70 differs (K5 0x00E0, K1 0x00C3). | MULTI | [S0001 driver/bk4819.c#L497-L508] [S0005 App/driver/bk4829.c#L1108-L1116] [S0095 v7/board/tx_signals.c#L18-L25] |
| ACARS cannot use the modem (needs an alternating preamble ACARS lacks). | SINGLE | [S0083 manual/27b-acars.md#L56] |

BK4819 FSK page: **PARTIAL**.

## 14. TX path: deviation, mic, PA, modulation limits

| Fact | Conf. | Sources |
|---|---|---|
| REG_40 deviation field identical (reset 0x4D0, bit 12 enable). Stock BK4829 firmware writes REG_40 (K1 0x3516 at init; RT-950 read-modify-write 0x4D2, then low 12 bits 0x50A at every key-up; 0x43C while an internal tone plays); K5 baseline writes none. | MULTI | [S0486 p.23] [S0046 openocd/fw_annotated.c#L19402] [S0214 source/custom/voice_tx_registers.hpp#L72-L76] [S0214 source/custom/voice_tx_registers.hpp#L118-L127] |
| REG_7D<5:0> mic sensitivity (0.5 dB/step, 0x00-0x3F; reset 0x1C) and REG_7D<6> ALC disable replace BK4819's 5-bit mic field and REG_4B<5>. K1 writes 0xE940 | mic. | DS | [S0466 p.23] [S0486 p.37] [S0005 App/radio.c#L844] |
| REG_50 TX-mute register: K5 code uses 0x3B20 / 0xBB20, every BK4829 stock code uses 0x3B18 / 0xBB18. | MULTI | [S0001 driver/bk4819.c#L464-L469] [S0005 App/driver/bk4829.c#L1065-L1073] [S0214 source/custom/voice_tx_registers.hpp#L12] [S0095 v7/board/tx_board.c#L134] |
| Microphone path high-passes hard below about 300 Hz; the chip's digital filter loses 2.4 dB at 5 kHz and 11.8 dB at 8 kHz; REG_47<0> = 1 bypasses all AF TX filters (same bit on BK4819). | SINGLE | [S0048 README.md#L62] [S0083 manual/37-terminal-cps.md#L131-L132] [S0486 p.26] |
| DSB TX: the F4HWN maintainer tried DSB on BK4829 and judged the result unusable; no source shows a working DSB or SSB TX. CW via tone generator works (briand, superogira forks). | SINGLE | [S0432] [S0534 App/driver/bk4829.c#L1301-L1316] [S0537 App/driver/bk4829.c#L1431-L1440] |
| Ferrite: BK4829 has no AM modulator (AM is receive only). | SINGLE | [S0083 manual/15-transmitting.md#L102] |
| K10 Pro stock: PA gain sequence uses REG_36 with PACTL bias in the top byte and gain1/gain2 (K1 selects REG_36 gain 0x08 below 280 MHz, 0x22 above). | SINGLE | [S0005 App/driver/bk4829.c#L729-L750] |

BK4819 TX pages: **PARTIAL** (REG_7D, REG_50 values differ).

## 15. Receiver performance (field reports)

| Fact | Conf. | Sources |
|---|---|---|
| Single-operator squelch-open sensitivity sweeps on different radios: BK4829 (RT-920) is at or below -118 dBm from 18 to 240 MHz except a dip near 75 MHz (-115) and 250-300 MHz (-103 to -120); BK4819 (UV-98 Plus) reads -101 dBm at 18 and 50 MHz, -104 at 75 MHz and about -80 near 259 MHz. Front-end filters differ per radio, so this does not isolate the chip. | SINGLE | [S0417] [S0418] |
| A user finds BK4819 channel B of a TK11 more "predictable" than the BK4829 channel A on the same radio; the ranking by sensitivity was K5, TK11 B, TK11 A. | SINGLE | [S0414] |
| Maintainer: BK4829 and BK4819 are FM/FSK-only; no TETRA/phase-modulation decode (the M17 C62 TETRA work targets BK4819). | SINGLE | [S0430] |

## 16. Items from the P2 lead list (disposition)

| # | Lead | Verdict | Where |
|---|---|---|---|
| 1 | Compander is REG_31<3> only; REG_28/29 are gate/HPF1 | CONFIRMED (DS) | [features/compander.md](features/compander.md) |
| 2 | REG_43 layout | CONFIRMED (DS) | [features/filters-bandwidth.md](features/filters-bandwidth.md) |
| 3 | K1 extra init registers | CONFIRMED; same set in K1 stock and K10 Pro stock | [sequences/init.md](sequences/init.md) |
| 4 | CTCSS scan scale | CONFLICT C1 ([C049](../conflicts.md#c049)) | [features/ctcss.md](features/ctcss.md) |
| 5 | REG_4E fields | CONFIRMED (DS); delay fields differ, reset value does not | [features/squelch.md](features/squelch.md) |
| 6 | AFC REG_73<4> | CONFIRMED; AFCR still unidentified | section 10 |
| 7 | RSSI scale and first-sample discard | CONFIRMED | section 10 |
| 8 | RF coverage | CONFIRMED; board/firmware limits wider than datasheet | section 2 |
| 9 | AF route 9 and route 3 beep | route 3 CONFIRMED, route 9 untested | section 11 |
| 10 | Bus pins / MCU | board-level: K1/K5v3 CSN PF9, SCL PB8, SDA PB9; K10 Pro SCK PF5, SDIO PF6, CS PF9 [S0095 v7/board/bk4829.c#L21-L24]; chip bus identical | section 1 SINGLE |
| 11 | Shadow registers | REFUTED as "unreadable"; write-skip only | section 1 |
| 12 | Tone generator behaviour | CONFIRMED (single bench) | [features/tone-generator.md](features/tone-generator.md) |
| 13 | FSK 2400 needs macros | PARTLY REFUTED (works for RX; TX unresolved) | [features/fsk.md](features/fsk.md) |
| 14 | FD6818 clone | CONFIRMED, not a BK4829 fact: FD6818 reset words 0x8517/0x2854/0x9009/0x31A9/0xF50B and REG_30 0xC1FE/0xBFF1 equal BK4819's, REG_37 0x1D0F [S0208 docs/fd6818-registers.md#L3-L4] | related-chips SINGLE |

See also (source conflicts): [C014](../conflicts.md#c014) REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost); [C044](../conflicts.md#c044) IF selector register on BK4829 (REG_3D vs REG_1D); [C046](../conflicts.md#c046) AM profile REG_2B; [C048](../conflicts.md#c048) REG_51[13] DCS transmit polarity; [C057](../conflicts.md#c057) "BK4829 Registers Table is the BK4819 table relabelled".
