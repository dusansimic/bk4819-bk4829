# Phase 3 reading queue

Ranked per reviewer slice. Phase 3 workers are split by topic and read every relevant source; this list orders reading within topics.

## J2

## J2 - Phase 3 reading queue (canonical docs)

1. S0466 BK4819 Registers V1.1 (2022-05-05, 28 pp) - newest official BK4819 register definitions + defaults.
2. S0486 BK4829 Registers Table V1.0 (2023-06-05, 41 pp) - only vendor BK4829 register map, 0x00-0x7F.
3. S0463 BK4819 TRM V1.0 (2022-03-21, 44 pp) - programming behaviour per function, the best explanatory text.
4. S0275 BK4829 Datasheet DS-BK4829-E01 V1.0 - BK4829 pins, electrical, block diagram, SPI.
5. S0027 BK4819 App Note v1.0 (2021-09) - same chapters as TRM with code snippets; diff against TRM.
6. S0455 BK4819 Datasheet Rev.1.0 (2018) - pins/electrical for BK4819.
7. S0461 BK4819 Datasheet v1.0 (2021, NDA) - newer datasheet; compare limits (620/1200 MHz, 3.0-3.6 V) with Rev.1.0.
8. S0454 V3 Registers List 20201218 and S0471 V3 Registers 20210428 - historical register differences; cross-check vs V1.1.
9. S0453 V3 App Note 20210428 (zh) and S0482 MT English - earliest procedures; read only for divergences.
10. S0517 UV-K5 reversed schematic (and S0391 block diagram) - BK4819 wiring in the reference radio.
11. S0523 UV-K1 schematic, S0524 RT-950 Pro - BK4829 wiring.
12. S0525/S0526/S0527 C62/C2 schematics, S0531 audio-out excerpt, S0522 early reversing - supplementary wiring.
13. S0528, S0529, S0530 - low value (TX mod, third-party RX board).
Not queued: S0403-S0405 FCC exhibits (unfetched), irrelevant `4829.docx`.

## J1b

## J1b Phase 3 reading queue (ranked by expected value)

Priority: BK4829 register knowledge and independent implementations first.

| # | id | source | why |
|--|--|--|--|
| 1 | S0083 | FerriteFW/docs | Bench-confirmed BK4829 vs BK4819 differences (REG_68 CTCSS 20.38/Hz, REG_4E[15:12], AF route 9 bypass, tone-gen swell) with stock-RE references |
| 2 | S0084 | FerriteFW/ferrite drivers/bk4829 | Cleanest independent BK4829 driver (Rust), regs from Beken table + stock values, tests as executable spec (PolyForm-NC: facts only) |
| 3 | S0046 | armel/k1-teardown fw_annotated.c | Annotated stock UV-K1 firmware = ground truth of BK4829 init/RX/TX writes |
| 4 | S0005 | armel/uv-k1-k5v3-firmware-custom | K1 BK4829 driver root; init values, REG_43 BK4829 layout, compander note, bkreg tool |
| 5 | mentanah fork (new) | bk4829-regs.h | Machine-readable field table of the BK4829 register PDF (272 regs); cross-check against J2 PDF |
| 6 | S0170 | qshosfw/kern bk4829/* | Commented BK4829 register map and split driver (GPL-3.0: facts only) |
| 7 | S0096 | Hertzz58 RT-950 Pro | Stock init table (61 ops) and dual-chip bus on a different MCU (GPL-3.0) |
| 8 | S0070 | dusansimic/rt470x-firmware docs | BK4819 register-write catalogue from stock RT-470X |
| 9 | S0274 | Gogu K1 messenger | Explicit BK4829 notes + RDS/FM-broadcast probe profiles, FSK messenger |
| 10 | S0040 | agrif/uvk5-rust bk4819 | Independent typed BK4819 register map (Rust) |
| 11 | S0116 | Kezii/rQuansheng | Register proc-macro + typed regs, bitbang timing |
| 12 | S0235 | nicsure/nicFW890 | Independent BK4819 driver for RT-890 (AT32), rssi/subtone/fsk/dtmf modules |
| 13 | S0173 | RadioFoundry | Vendor power-on tables, dual BK4819 superhet, digital-mode register set |
| 14 | S0129 | uvk6-reborn bk48x9 | Side-by-side BK4819/BK4829 back-ends + capture regression tests (AGPL: facts only) |
| 15 | S0095 | uv-k10pro | Minimal verified BK4829 RX/TX set, different bus pins (MIT) |
| 16 | S0132 | afik radio-bk4819 | Evidence-labelled command ordering REG_30/38/39 |
| 17 | S0237 | D10S docs | AFC bit REG_73<4>, settle/discard RSSI, datasheet RF windows |
| 18 | S0136 / Elwimen | QEMU / Renode chip models | Executable behavioural models; test vectors for reference driver |
| 19 | S0225 -> S0269 -> S0268 | RT-890 OEFW chain | BK4819 on AT32 (older BK4819 usage, AGC/gain tables, TX deviation) |
| 20 | S0147 / S0048 | nicAI950 / sotto | Alternative RT-950 BK4829 sequences; empirical audio/tone measurements |
| 21 | S0068 / S0069 | k5core / RT-470X | Portable C driver design + bench notes |
| 22 | S0068 docs, S0142, briand, dikei100, krisfail, superogira, S0124, S0135 | feature forks | Register recipes: MDC1200 FIFO, CW, AFSK, digital mode, fixed AGC, APRS RX |
| 23 | S0076 / S0077 / S0080 / S0079 | fagci K1/RT-880/RT-860 | Independent C/C++ drivers incl. AGC and scan helpers |
| 24 | S0195 / S0065 / S0108 / S0211 / S0157 | Talkpod, RT-1000, A36Plus, C62 | Other-MCU BK4819 implementations |
| 25 | S0208 / S0189 / S0439 / S0249 / S0190 / S0105 | FD6818 clones | Compatibility and deviations from BK4819 (context, related) |
| 26 | S0009, S0144, S0224, S0125 | MCU-agnostic bits | Arduino/ESP32/STM32 plain-register examples |

## J1a

## J1a Phase 3 reading queue (register knowledge first)

1. S0002 OneOfEleven - best commented BK4819 driver: AGC tables, AFC, sub-audible tails, MDC1200, TX deviation.
2. S0001 DualTachyon - baseline register set and init; reference for what is "stock".
3. S0081 fagci-mod - SetModulation/REG_3D (AM/USB), OOK, scan, am_fix.
4. S0086 gabizro/opensheng - independent driver; cross-checks the DualTachyon-derived facts.
5. S0248 / S0075 / S0238 fagci s0v4, hawk5, reborn - newest clean C drivers, AFC and FSK FIFO helpers.
6. tsujamin/uv-k5-firmware (new) - FSK modem with named REG_58/59/5A-5D/70/72 bitfields.
7. S0169 qshosfw/hermes - written register map and init flow for FFSK AFSK1200 (verify against code).
8. mobilinkd/uv-k5-firmware-custom (new) + S0131 M0LTE - digital TX path (REG_47/7E/2B/7D/40), named bitfields.
9. S0128 losehu - MDC1200 TX/RX register values (REG_30/47/51/58-5E/70/7E).
10. kamilsss655/uv-k5-firmware-custom (new) - messenger FSK, AGC gain values, BK1080.
11. S0003 egzumer - AM fix, spectrum, REG_7E AGC helpers.
12. S0004 armel F4HWN - REGA ZVEI register values, current AGC/filter handling.
13. S0100 igimalek SU75-K5V1 - Robzyl AGC tables, REG_32/54/55/75.
14. krisfail uv-k5-firmware-custom-jp (new) - REG_7E fixed-index encoding documented.
15. S0042 PUNKTRACKER - REG_6D AFC offset scaling.
16. S0049 linear-k6-ft4 - FT4 symbol TX via REG_71/70/30.
17. hoanb1 (new) - RS41 radiosonde RX raw register setup (REG_13/30/4E/5B).
18. S0155 nsnw uv-k5-minimal + S0154 nsnw aprs - compact driver and APRS AFSK config.
19. S0185 rzwcl K6-LBJ-RX - BK4819 FIFO adapter research notes (docs).
20. S0201 vuurwerk - REG_13 gain staging.
21. S0051 / S0052 - additional APRS AFSK variants for cross-checking FSK values.
22. S0257 joaquimorg, S0233 joaquimorg UV-KX, S0044 V2 bus layer, S0163 phdlee HS access, S0191 MCFW TX-mute, sfotis SSB TX, bricky149 MDC1200, S0078 fazotron - lower priority specifics.

## J3

## J3 Phase-3 reading queue (web/forum/video canonical)

Register knowledge first, BK4829 first.

1. S0436 GH PR armel #822 - BK4829 REG_40/REG_59/REG_5C/REG_5F FSK values, AC-coupled modulator, SDR-measured vs BK4819
2. S0438 blowfang PR #312 - BK4829 FIFO byte order, REG_58 0x00E9 / REG_72 0x60CB 2-FSK RX config
3. S0437 FerriteFW PR #338 - REG_70 / REG_30 / REG_47 usage and write-conflict rules on BK4829
4. S0430 armel discussion #805 - BK4829 band ranges (18-580/760-1160), measured MDS, no-TETRA/FM-FSK-only claims
5. S0431 armel discussion #532 - REG_2B, REG_54/55 audio/IF profile, BK4829 vs BK4819 audio
6. S0359 egzumer wiki Development notes - AGC regs REG_7E/10-14/49/7B/7C with gain tables (BK4819)
7. S0429 armel discussion #36 - BK4829 register-list question; relabelled-BK4819 table warning
8. S0036 hampager UV-K5 POCSAG - REG_40 0x1470 deviation (BK4819)
9. S0349 m17project C62 TETRA - 25 kHz RX bandwidth register (BK4819)
10. S0433 armel #433 / S0432 #316 / S0428 egzumer #643 - BK4829 RAW/BYP absence, DSB limits, no-register-doc evidence
11. S0417, S0418, S0414 4pda sensitivity measurements BK4829 vs BK4819 (RT-920, RT-880, TK11)
12. S0450 mikrocontroller.net 581121 (IQ mixer/ADC block diagram claim, 0.3 ms TX settle); S0332 (RT-890 undocumented BK4819 init regs)
13. S0440 jh4vaj teardown - BK4829 pin 17 PAOUT / pin 15 RF_IN, 26 MHz clock
14. S0424 (+S0321) cqham 23 cm / 27 MHz - deviation/power calibration, DSP filter changes
15. S0351, S0341 trm-radio - band/filter analysis
Device-uses-chip evidence (low): S0398, S0272, S0273, S0313, S0310, S0421, S0029, S0276, S0283 (note chip-range conflict), S0452 (unverified), S0289 (unverified), S0338 (unverified)

## J4

## J4 Phase 3 queue (new canonicals)

1. S0214 wizado7/Radtel950 - BK4829 dual-chip RT-950 Pro: SPI frame, init, REG_30/47/37/44-46, TX voice/CTCSS words (GPL-3.0; OEM RE).
2. S0198 suleyman-kaya/asurak - stock serial protocol RE (REG_3B xtal write, REG_67/65/63 reads), AM-range and mic-sensitivity notes.
3. S0546 sp5wwp/OpenRTX c62/tetra - BK4819 25 kHz/TETRA baseband driver on Retevis C62 (pair with S0349).
4. S0032 mentalDetector PCB R51-V1.4 - full schematic/PCB, BK4819 pin wiring.
5. S0258 ludwich66 wiki repo - KiCad RX/TX/audio sheets, BK4819 symbol, block diagram (pair with S0391, S0528).
6. S0151 nicsure/QuanshengDock - PC-side register-level tuning/scan sequences (0x38/0x39/0x33/0x30, gain 0x10-0x13).
7. S0109 jewelux ARDF - narrow RX filter words (2.5/1.7 kHz), REG_7E GetAGC. Low.
8. S0246 SP9TKN descrambler - REG_71 scramble frequency formula. Low.

## Observed BK4819 → BK4829 code differences (P2, unverified leads)

## Observed BK4819 -> BK4829 code differences (facts; verify in Phase 3)

Paths are relative to the cloned repo; commit = HEAD in `.cache`.

1. **Compander**: on BK4829 the only compander control is REG_31<3>; REG_28/REG_29 are RX/TX AF noise gate (<8> enable, <7:0> level) and HPF1 (<11:9>), not compander tables as in BK4819 drivers. armel/uv-k1-k5v3-firmware-custom `App/driver/bk4829.c` BK4819_SetCompander (~l.933) @83bb4dc; same wording in Gogu `App/driver/bk4829.c` @2d8e015 (explicit "BK4829 differs from BK4819 here"). Older forks (e.g. sugarfree90 CAT) still write BK4819 ratio tables into REG_28/29.
2. **REG_43 filter layout** is re-documented "on BK4829, per BK4829 Registers Table": <14:12> RF BW 2.0-5.5 kHz in 0.5 steps, <11:9> weak-signal RF BW, <8:6> AF TX LPF2, <5> doubles BW; K5 driver uses different literal bandwidth tables. `App/driver/bk4829.c` ~l.636 @83bb4dc.
3. **Init sequence** differs from K5 BK4819_Init (diff of K5 `App/driver/bk4819.c` init vs K1 bk4829.c): K1 additionally writes REG_07=0x61CE, REG_10..14 AGC=0x0318/033A/03DB/03DF/0210, REG_1C/1D/1E=0x07C0/E555/4C58, REG_1F=0xC65A (K5 0x5454), REG_28=0x0B40, REG_29=0xAA00, REG_2A=0x6600, REG_2C=0x1822, REG_2F=0x9890, REG_37=0x9D1F (K5 0x1D0F), REG_3E=0x94C6 (K5 0xA037), REG_40=0x3516, REG_46=0x600A, REG_49=0x2AB2, REG_4A=0x5430, REG_53=0x2028, REG_73=0x4691, REG_77=0x88EF, REG_7B=0x73DC, REG_7D=0xE920 (K5 0xE940), REG_7E=0x303E, REG_33=0x9000. Source: `App/driver/bk4829.c` @83bb4dc (comment: "aligned with stock BK4829 firmware"). Delta tree `src/drivers/bsp/bk4829.c` @086b8ca (new entry, qshosfw) shows another variant.
4. **CTCSS scan readout scale**: K1/K5 code uses REG_68&0x1FFF * 4843/10000 (= /20.64888); Ferrite measured BK4829 at ~20.38 counts/Hz (88.5 Hz read as 87.3): `drivers/bk4829/src/lib.rs` scan_dhz @18e7959 and `manual/22-tone-search-counter.md` TSRCH-3 @9d0ff13. Conflict with S0005 `bk4829.c` ~l.1573 to be resolved.
5. **Squelch open delay**: REG_4E[15:12] (open) and [11:8] (close) on BK4829, not bits 13:11/10:9 as in BK4819 drivers; start-up value 0x3815. Ferrite `drivers/bk4829/src/lib.rs` open_delay @18e7959; `manual/12-squelch.md` SQL-17.1 @9d0ff13.
6. **AFC**: REG_73<4> = AFC disable (1 = disabled); also used by K5 code. D10S `docs/bk4829-afc-status.md` @2febd37; field AFCR 0..7 still unidentified.
7. **RSSI**: REG_67 & 0x1FF, half-dB units, dBm = raw/2 - 160 (Ferrite `rssi_dbm`); first sample after tune should be discarded (D10S `docs/bk4829-upstream-evidence.md`).
8. **RF coverage (datasheet)**: 18-580 MHz and 760-1160 MHz per D10S `docs/bk4829-rf-limits.md` @2febd37; K1 stock-style firmware limits are 18-630 / 840-1300 MHz (`App/frequencies.c` per D10S review) - differences between chip spec and board are open.
9. **AF route REG_47<11:8>**: value 9 = Beken bypass (`RF_EnterBypass` in the BK4819 ref manual); route 3 = tone to speaker while transmitting (Ferrite `POWER_BEEP`=0x0302, `AF_OUT_BEEP`=0x6342, REG_48=0xB0A3 in Cyndaquil @7d143b4).
10. **Bus pins/MCU**: K1/K5v3: CSN PF9, SCL PB8, SDA PB9 (`App/driver/bk4829.c` @83bb4dc); UV-K10 Pro: SCK PF5, SDIO PF6, CS PF9 (`v7/board/bk4829.c` @0ab1d08); RT-950 Pro: two chips on GPIOE PE10/PE11, SEN PE8/PE15 (`src/drivers/bk4829.c` @6c4d419, 24-bit frame, direction decided by SDA after the command byte).
11. **Register cache**: K1 driver keeps shadow copies of REG_30/REG_47 (`reg_30_cache`, `reg_47_cache`) - suggests those regs are not reliably readable/costly to read (verify).
12. **BK4829 tone generator**: phase-continuous (sotto `README.md`), first tone after TX entry swells with ~80 ms time constant (Ferrite manual); mic path high-passes hard below ~300 Hz.
13. **FSK 2400 / MDC2400 require "proprietary macros"** per BK4829 application note (comment in `App/driver/bk4829.c` ~l.1104 @83bb4dc); only 1200 baud documented.
14. **Compatibility clones**: FD6818(B) reset defaults equal BK4819's (REG_71=0x8517, 72=0x2854, 44=0x9009, 45=0x31A9, 74/75=0xF50B; REG_30 TX 0xC1FE/RX 0xBFF1): va3bpf/OpenDMR `docs/fd6818-registers.md` @e5608bc.
