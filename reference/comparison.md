# Feature x implementation comparison matrix

Which canonical chip-driver implementations cover which BK4819/BK4829 features, and where in their source the evidence is. Use it to pick sources when writing a feature page, and to see where a `MULTI` tag is honest and where it is not. Facts only, no code.

## How to read it

Cell values:

| Mark | Meaning |
|---|---|
| `F` | full: a dedicated function or sequence that does the job end to end |
| `P` | partial: only part of the job (one direction, one mode, enable bit only, software replacement, or code that looks wrong) |
| `R` | raw: only register pokes, for example values in an init table, or typed register structs with no feature logic |
| `-` | absent: nothing found by reading the driver and a grep of the whole tree |

Citations: each non-absent cell carries the evidence location after the mark. A bare number `n` means line `n` of that column's **primary file** (table below). `file:n` means line `n` of another file of the same source; where that file lives is in the path table below. A range `a-b` is a block. Written in full, `S0001` + `321` is `[S0001 driver/bk4819.c#L321]`. Line numbers were checked with `grep -n` against the pinned checkouts in `.cache/`. Where a cell lists several numbers they are the main functions of the feature (for example enter, play, string). `(typed)` means typed register structs, not feature code. `(SW)` means the feature is done in software on the MCU, not on the chip. `(CONFLICT)` means the cell disagrees with other sources (see Conflicts at the end).

Confidence is not repeated per cell. Use the lineage note below: two columns agreeing is `MULTI` only when they are in different lineages.

### Columns and primary files

| Id | Implementation | Chip | Primary file |
|---|---|---|---|
| S0001 | DualTachyon uv-k5-firmware (stock-derived root) | BK4819 | `driver/bk4819.c` |
| S0002 | OneOfEleven uv-k5-firmware-custom | BK4819 | `driver/bk4819.c` |
| S0003 | egzumer uv-k5-firmware-custom | BK4819 | `driver/bk4819.c` |
| S0004 | armel / F4HWN uv-k5-firmware-custom | BK4819 | `driver/bk4819.c` |
| S0539 | kamilsss655 uv-k5-firmware-custom (fork checkout `.cache/forks/kamilsss655__uv-k5-firmware-custom`) | BK4819 | `driver/bk4819.c` |
| S0128 | losehu uv-k5-firmware-custom | BK4819 | `driver/bk4819.c` |
| S0248 | fagci s0v4 (rewritten driver; S0238 reborn is its parent and shares the driver idea) | BK4819 | `src/driver/bk4819.c` |
| S0086 | gabizro/opensheng (Beken-style reference driver `bk_driver.c` plus a Ghidra decompile of stock `bk4819_ll.c`) | BK4819 | `src/bk_driver.c` |
| S0040 | agrif/uvk5-rust (bus plus typed register map, almost no features) | BK4819 | `bk4819/src/lib.rs` |
| S0116 | Kezii/rQuansheng (Rust port of the K5 C sequencing) | BK4819 | `cross/rquansheng/src/bk4819/driver.rs` |
| S0235 | nicsure nicFW (RT-890, table-driven, own design) | BK4819 | `nicfw/bk4819/bk4819.c` |
| S0225 | DualTachyon RT-890 OEFW (S0268 omegatee is a derived variant, cited in text only) | BK4819 | `driver/bk4819.c` |
| S0005 | armel K1 / K5 V3 firmware | BK4829 | `App/driver/bk4829.c` |
| S0096 | Hertzz58 RT-950 Pro (decompiled stock values, two chips) | BK4829 | `src/drivers/bk4829.c` |
| S0095 | guanzi008 uv-k10pro (independent K10 stack, RX/TX board layer) | BK4829 | `v7/board/bk4829.c` |
| S0084 | FerriteFW (Rust driver, bench-measured, stock-derived values) | BK4829 | `drivers/bk4829/src/lib.rs` |

### Lineage note

Source: [`sources/reports/lineage.md`](../sources/reports/lineage.md).

- **One lineage (DualTachyon root):** S0001 -> S0002 -> S0003 -> S0004 -> S0005, plus S0539 and S0128 (both from S0003 / S0004) and S0248 (fagci branch from S0001; its driver was rewritten but keeps the K5 register choices). S0116 is a Rust port of the same C sequences, so it also counts as this lineage for `MULTI` purposes. Agreement among these columns is never `MULTI`.
- **Independent lineages:** S0086 (Beken reference + stock decompile), S0235 nicFW, S0225 OEFW (same author as S0001 but a separate RT-890 code base), S0040 (own register map), S0096, S0095, S0084. S0096 and S0084 both trace to RT-950 stock firmware reverse engineering, so their init tables agree for that reason and are one stock-derived family; they are independent code.
- **Vendor docs:** S0466 (BK4819 registers), S0463 (BK4819 TRM), S0486 (BK4829 registers). A feature stated there is `DS`.
- **No hardware SPI:** every implementation here drives the chip's 3-wire bus by bit-banging GPIO (see the bus row).

### Where `file:n` files live

| Source | Short name in a cell | Real path (relative to the source repository root) |
|---|---|---|
| S0001, S0002, S0003, S0004, S0539, S0128 | `radio.c`, `settings.c`, `board.c`, `rega.c`, `app/app.c`, `app/spectrum.c` | same names at the repo root (`rega.c` is `app/rega.c` in S0004) |
| S0248 | `apps/scaner.c` | `src/apps/scaner.c` |
| S0086 | `bk_spi.c`, `bk_dtmf.c`, `bk_fsk.c`, `bk_5tone.c`, `bk_scan.c`, `bk4819.c`, `bk4819_ll.c`, `bk4819.h` | `src/` (and `inc/bk4819.h`) |
| S0040 | `k5firmware/src/main.rs` | repo root relative; typed registers in `bk4819/src/registers.rs` |
| S0116 | `bk4819_bitbang.rs`, `radio.rs` | `cross/rquansheng/src/` |
| S0235 | `subtone.c`, `fsk.c`, `dtmf.c`, `rssi.c`, `bk4819.h`, `scan/scan.c` | `nicfw/bk4819/` and `nicfw/scan/scan.c` |
| S0225 | `app/css.c`, `helper/dtmf.c`, `task/rssi.c`, `main.c` | repo root |
| S0005 | `radio.c`, `settings.c`, `app/app.c`, `app/spectrum.c` | `App/` prefix |
| S0096 | `radio.c`, `app/dtmf.c`, `app/aprs.c`, `app/spectrum.c` | `src/app/` (main driver `src/drivers/bk4829.c`) |
| S0095 | `tx_board.c`, `tx_signals.c`, `aprs_page.c` | `v7/board/` |
| S0084 | `tx.rs`, `wire.rs` | `drivers/bk4829/src/`; `chip.rs` is `crates/ferrite-radio/src/chip.rs`; `vox.rs` is `crates/ferrite-core/src/vox.rs` |


## Table 1: BK4819 implementations

| Feature | S0001 | S0002 | S0003 | S0004 | S0539 | S0128 | S0248 | S0086 | S0040 | S0116 | S0235 | S0225 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Bus layer (bit-bang/HW SPI, delays) | F 70,94,115,131,151 | F 176,199,215,229,249 | F 127,151,173,197,220 | F 127,173 | F 125,172 | F 133,178,202 | F 98,115,138,155,174 | F bk_spi.c:53,71,94,113; bk4819_ll.c:2,30,55 | F 53-138,157 | F bk4819_bitbang.rs:62-189 | F 3,13,21,38 | F 75,104,122,171,193 |
| Init sequence | F 33 | F 52 | F 51 | F 51 | F 50 | F 57 | F 47 | F 26; bk4819_ll.c:79 | R 238; k5firmware/src/main.rs:176 | F 113 | F 252,92; bk4819.h:10 | F 211 |
| Set frequency | F 321 | F 580 | F 690 | F 685 | F 618 | F 734 | F 394,993 | F 130 | - | F 334 | F 131,140 | F 294 |
| Band / VCO handling (RF path, VCO cal) | F 377 | F 731 | F 827 | F 822 | F 763 | F 867 | F 499,521 | P bk4819_ll.c:1307 | - | F 344,360 | P 299 | F 352 |
| Filter bandwidth (REG_43) | F 292 | F 457 | F 561 | F 561 | F 597 | F 581 | F 312 | F 108 | - | F 256 | F 173 | F 343 |
| Modulation (FM/AM/USB/LSB/DSB/bypass) | P 339 | P 691,1150 | F radio.c:844-848 | F radio.c:993-1022 | F radio.c:889-890 | F radio.c:901-902 | F 462 | P 164,239 | - | F radio.c:590-620 | F 235 | P 155,289 |
| RX enable | F 346 | F 698 | F 792 | F 787 | F 728 | F 833 | F 484 | F 392,408 | - | F 432 | F 299-351,120 | F 281 |
| TX enable | F 525,532,584 | F 1187,1257 | F 1128,1135,1220 | F 1123 | F 1079 | F 1140 | F 634,640 | F 375,384 | - | F 622,478 | F 360 | F 590 |
| PA / TX power | F 301 | F 556 | F 666 | F 661 | F 602,707 | F 711 | F 387 | P bk4819_ll.c:522; bk4819.c:275 | R 554-580 (typed) | F 312 | F 352 | F 559 |
| Squelch (RSSI/noise/glitch) | F 327 | F 597 | F 696 | F 691 | F 624 | F 739 | F 405,420,424 | F 594; 26 | - | F 371 | P rssi.c:64 | F 302,313,328 |
| RSSI / noise / glitch readout | P 741 | F 1607,1612,1617 | F 1452,1457,1462,360 | F 1447,1452,1457,360 | F 1401,1406,1411 | F 1469,1473,1477,386 | F 823,827,831,835 | F 663,672,681 | - | F 686,696,700 | P 186,193 | P task/rssi.c:36 |
| AGC (auto / fixed tables) | F 171 | F 283,355 | F 243,270,328 | F 243,270 | F 242,269 | F 251,277 | F 190 | F 67 | R 288-368 (typed) | F 203,218 | F 150,158 | P 144 |
| AFC | - | F 268 | P radio.c:848 | P radio.c:1022 | P radio.c:890 | P radio.c:902 | F 442,454 | - | - | P 819 | F 299-338 | - |
| Compander / expander | - | F 775 | F 866 | F 861 | F 802 | F 896 | - | F 224,232 | - | - | P 206 | F 394 |
| Mic gain / TX deviation | R 33 | P 1109,442 | P radio.c:570 | P radio.c:737 | P radio.c:605 | P radio.c:602 | R 47 | R 26 | R 369-402 (typed) | P 191 | F 178,201 | F 571,582 |
| AF output gain (REG_48) / AF route (REG_47) | R 33; 339 | R 52; 691 | F radio.c:595; 777 | F radio.c:762; 772 | F radio.c:630 | F radio.c:626 | R 47; 428 | R 26; 164 | R 662-694 (typed) | P 807 | R bk4819.h:62 | F 473 |
| CTCSS TX | F 241,268 | F 1508,1584 | F 461,517 | F 461,517 | F 452,508 | F 484,538 | F 261,287 | F bk4819_ll.c:410; 252 | - | - | F subtone.c:40 | F app/css.c:144; bk4819.c:542 |
| CTCSS RX / scan | F 241,735,761 | F 1508,1660 | F 461,1489 | F 461,1484 | F 452,1438 | F 484,1499 | F 261,817,906 | F bk4819_ll.c:410,820; bk_scan.c:47 | - | - | F subtone.c:40; bk4819.c:456 | P app/css.c:127-170 |
| CDCSS TX / RX | F 211,729 | F 1463,1567 | F 376,1398 | F 376 | F 367 | F 400 | F 241,812 | F bk_driver.c:149; bk4819_ll.c:384,809 | - | - | F subtone.c:40-68 | F app/css.c:127-129,168-170 |
| DTMF TX | F 553,600,670 | F 1218,1273,1325 | F 1194,1235,1279 | F 1189,1230 | F 1156,1197 | F 1204,1242 | F 649,687 | F bk_dtmf.c:37 | - | - | F 265; dtmf.c:7 | F helper/dtmf.c:38-63 |
| DTMF RX | F 421,818 | F 843,1781 | F 938,1621 | F 933,1616 | F 874,1570 | F 964,1624 | F 557,898 | F bk_dtmf.c:141 | - | - | - | F helper/dtmf.c:38-56 |
| Single / 2-tone / 5-tone selcall | P 434,691 | P 878,923 | P 972,992 | P rega.c:108-169 | P 908,928 | P 997,1017 | P 567,779 | F bk_5tone.c:4,33 | - | P 496,521,562 | P 265 | P 507 |
| Roger beep / MDC1200 | P 890,909 | F 1043,2223,2014 | P 1689,1726,1774 | P 1721,1769 | P 1638,1673 | F 1875,331 | P 910-925 | P bk_driver.c:311,339 | - | P 833 | - | - |
| FSK TX | F 834,495 | F 2223,1825 | F 1641 | F 1636 | F 1590,1028 | F 1640,1875 | P 606-629 | F bk_fsk.c:47 | - | - | F fsk.c:60-86 | P 424,438 |
| FSK RX / FIFO | F 868 | F 1939,2014 | F 1669; app/app.c:700 | F 1664 | F 1618,1023 | F 1667; app/app.c:706 | P 614,619 | F bk_fsk.c:93 | - | - | F fsk.c:5-26 | P 424 |
| Scrambler | F 391,399,947 | F 752 | F 847,853,1794 | F 848 | F 789 | F 885 | F 531,536,542 | F 188,198 | - | - | - | F 379 |
| VOX | F 274,408,942 | F 417,832,2550 | F 539,927,1789 | F 539 | F 530 | F 560 | P 550 | F 205,216,653 | - | - | F 206 | P 406 |
| Interrupts (REG_3F mask, REG_02 ack) | P app/app.c:509-513 | P radio.c:789 | F radio.c:703; app/app.c:566-593 | F radio.c:769; app/app.c:659 | F radio.c:637; app/app.c:594 | F radio.c:633; app/app.c:572-599 | R 74 | P bk4819.c:19-66 | R 171-225 (typed) | F 771-788 | R bk4819.h:62 | R main.c:94 |
| GPIO control (REG_33/34/35) | F 200 | F 407 | F 366 | F 366 | F 357 | F 391 | F 230 | F 690,738 | F 254-289 | F 240 | - | P 352 |
| Sleep / power-down | F 472 | F 1083 | F 1037 | F 1032 | F 973 | F 1058 | F 589 | F 425,431 | - | F 585 | - | - |
| Frequency scan / spectrum sweep | P 746,786,791 | P 1632,1734,1756 | F 1477,1534,1556; app/spectrum.c:445 | F 1472,1529; app/spectrum.c:633 | F 1426,1483; app/spectrum.c:512 | F 1489,1540; app/spectrum.c:553 | F 848,881,889; apps/scaner.c | F bk_scan.c:19 | - | - | F scan/scan.c:340-395 | F 603,609 |
| Crystal trim / crystal selection | - | F settings.c:424 | F settings.c:332 | F settings.c:451 | F board.c:812 | F settings.c:351 | - | F 548 | - | - | F 131-139 (SW) | - |

## Table 2: BK4829 implementations

S0005 is a K5-lineage derivative (same lineage as table 1) running on the BK4829; S0096, S0095, S0084 are independent.

| Feature | S0005 | S0096 | S0095 | S0084 |
|---|---|---|---|---|
| Bus layer (bit-bang/HW SPI, delays) | F 42,54-89,204,310 | F 34,116,129,155,170 | F 79,94,102 | F wire.rs:53,108,116,134 |
| Init sequence | F 100 | F 251 | F 169 | F 332,122,132 |
| Set frequency | F 754 | P 301 | F 249 | F 343 |
| Band / VCO handling (RF path, VCO cal) | F 890 | P radio.c:379-389 | F 249 | P 365 |
| Filter bandwidth (REG_43) | F 634 | - | F 328 | F 408 |
| Modulation (FM/AM/USB/LSB/DSB/bypass) | F radio.c:1102-1125; 1136,1157 | P 458 | F 301,328 | P 412,631 |
| RX enable | F 855 | F 352,301 | F 249 | F 365 |
| TX enable | F 1193,1287 | F 357,458 | F tx_board.c:115 | F tx.rs:66,74,81 |
| PA / TX power | F 729 | F 517 | F tx_board.c:149 | F tx.rs:88 |
| Squelch (RSSI/noise/glitch) | F 760 | F 715,744 | F 741-820 | F 437,448 |
| RSSI / noise / glitch readout | F 1512,1517,1522,428 | P 319 | F 921 | F 453,458,463,468 |
| AGC (auto / fixed tables) | F 333,360,396 | R 251 | R 169 | R 122 |
| AFC | P 1154,1173 | - | R 169 | - |
| Compander / expander | P 933 | R 251 | - | - |
| Mic gain / TX deviation | P radio.c:844 | R 251 | P tx_board.c:124 | F tx.rs:94,101,108 |
| AF output gain (REG_48) / AF route (REG_47) | F 1537; 840 | F 406,412 | P 345 | F 359,426,412 |
| CTCSS TX | F 534,590 | F 566,612 | F tx_board.c:80-90 | F tx.rs:121,140 |
| CTCSS RX / scan | F 534,1557 | P 577,595 | F 577-607 | F 507,540,547 |
| CDCSS TX / RX | F 449 | P 647,662 | F 565-607 | F 519,tx.rs:133 |
| DTMF TX | F 1260,1302,1346 | P app/dtmf.c:78 | F tx_signals.c:45-70 | F tx.rs:176,215 |
| DTMF RX | F 967,1667 | P app/dtmf.c:123 | F 790-805,874 | F 562,578 |
| Single / 2-tone / 5-tone selcall | P 1034 | - | F tx_signals.c:54,322; 790-805 | P tx.rs:158,167 |
| Roger beep / MDC1200 | P 1742,1786,1834 | - | P tx_signals.c:386-443 | - |
| FSK TX | F 1687 | P app/aprs.c:172-216 | P aprs_page.c:56 | F tx.rs:194,206; 588 |
| FSK RX / FIFO | F 1722 | P app/aprs.c:184-193 | - | F 605,613,620,625 |
| Scrambler | F 917 | P 758 (CONFLICT) | F tx_board.c:66 | - |
| VOX | F 612,956,1849 | - | F 608-700 | - (SW VOX, core vox.rs:5) |
| Interrupts (REG_3F mask, REG_02 ack) | F radio.c:874-933; app/app.c:1129 | R 380-404 | F 790-820,838 | F 487,492 |
| GPIO control (REG_33/34/35) | F 434,444 | R radio.c:379-389 | F 145 | - |
| Sleep / power-down | F 1075 | P 362 | F 701 | F 379,386,393 |
| Frequency scan / spectrum sweep | F 1545,1580,1602 | P app/spectrum.c:146 | F 351-389 | F 644,650 |
| Crystal trim / crystal selection | F settings.c:638 | - | - | P chip.rs:491-507 (read-only) |

## Notable variants per feature

Each item: what differs between implementations (register values, ordering, approach). `MULTI`/`SINGLE` follow the lineage note.

1. **Bus layer.** All 16 columns bit-bang the same 3-wire protocol (chip select, clock, bidirectional data; address byte with bit 7 set for reads, then 16 data bits); there is no hardware-SPI driver anywhere. Half-period timing differs a lot: 1 us per half clock in the K5 root [S0001 driver/bk4819.c#L70-L165], in S0040 [S0040 bk4819/src/lib.rs#L157-L159] and S0116 [S0116 cross/rquansheng/src/bk4819_bitbang.rs#L62-L64]; about 2 us in S0095 [S0095 v7/board/bk4829.c#L79-L92]; about 5.2 us in S0096, copied from stock's delay routine [S0096 src/drivers/bk4829.c#L34-L52]. Ferrite measured it: stock 5 us is the default, writes work down to 1 us (1.5 us chosen), reads need at least 2.3 us (3 us chosen), and the read sample point must be auto-detected per board [S0084 drivers/bk4829/src/wire.rs#L40-L49] [S0084 drivers/bk4829/src/wire.rs#L134-L146]. `MULTI` for "bit-bang, 1 us works"; `SINGLE` for the read-alignment finding. S0086 also ships a disabled I2C variant [S0086 src/bk_i2c.c#L147-L202].
2. **Init.** Order always starts with REG_00 = 0x8000 then 0x0000 (soft reset). BK4819 family writes REG_37 = 0x1D0F, REG_36 = 0x0022, AGC tables, REG_19 = 0x1041, REG_7D = 0xE940, REG_48 = 0xB3A8, the 16 REG_09 DTMF coefficients, REG_1F = 0x5454, REG_3E = 0xA037, REG_33 = 0x9000, REG_3F = 0 [S0001 driver/bk4819.c#L33-L67]. nicFW does the same as a byte table with delay entries [S0235 nicfw/bk4819/bk4819.c#L92-L112]; OEFW takes REG_3E from calibration and sets different REG_2A/53/2C/4B values [S0225 driver/bk4819.c#L211-L236]. BK4829 stock-derived init is a different set: REG_37 = 0x9D1F, AGC tables 0x03DF/0x03DB/0x033A/0x0318/0x0210, REG_49 = 0x2AB2, REG_7B = 0x73DC, REG_3E = 0x94C6, REG_3F = 0x07FE, then a read-modify-write of REG_40 (keep top 4 bits, deviation 0x04D2), then REG_7D = 0xE912, REG_48 = 0xB3FF, REG_74/44/45/75/54/55 [S0084 drivers/bk4829/src/lib.rs#L122-L137] [S0096 src/drivers/bk4829.c#L175-L250]. K1 and K10 use similar but not identical BK4829 values (REG_7D 0xE920, REG_48 0x33A8, REG_40 0x3516, REG_07 0x61CE) [S0005 App/driver/bk4829.c#L100-L202] [S0095 v7/board/bk4829.c#L169-L215]. `MULTI` for the BK4829 stock set (S0084 and S0096 are the same stock family, so treat as one source family plus S0005/S0095 near-agreement).
3. **Set frequency.** REG_38 holds the low 16 bits and REG_39 the high bits of the frequency in 10 Hz units [S0001 driver/bk4819.c#L321-L325] [S0095 v7/board/bk4829.c#L249-L282] [S0084 drivers/bk4829/src/lib.rs#L343-L347]. Variants: S0235 writes the high word first, adds a crystal-trim term, and adds 1000 units (10 kHz) when the frequency is an exact multiple of 26 MHz [S0235 nicfw/bk4819/bk4819.c#L131-L139]; S0225 subtracts 32768 and adds a per-band offset [S0225 driver/bk4819.c#L294-L300]; S0095 rounds to nearest and reads back to verify [S0095 v7/board/bk4829.c#L249-L282]; S0096 states "raw Hz" (CONFLICT, see end) [S0096 src/drivers/bk4829.c#L301-L311]. The new frequency only takes effect after the VCO recalibrates (REG_30 bit 15 0 to 1).
4. **Band / VCO.** K5 family selects LNA/filter path with GPIO bits in REG_33 split at 280 MHz [S0001 driver/bk4819.c#L377-L390] [S0003 driver/bk4819.c#L827-L846]; S0095 writes the same VHF/UHF bits (2 and 3) with a full re-tune only when the path or stock band changes [S0095 v7/board/bk4829.c#L249-L282]; OEFW picks among three GPIO bits using the REG_3E calibration value 0xAAAA special case [S0225 driver/bk4819.c#L352-L377]; Ferrite does no path switching in the chip driver. VCO recalibration: REG_30 = 0 then 0xBFF1 (K5), or REG_30 = 0x0200, wait about 50 us, then 0xBFF1 (BK4829 stock: S0084, S0096, S0005 variants) [S0084 drivers/bk4829/src/lib.rs#L365-L370] [S0096 src/drivers/bk4829.c#L301-L311].
5. **Filter bandwidth (REG_43).** Two-value K5 form: 0x3028 wide, 0x4048 narrow [S0001 driver/bk4819.c#L292-L299] [S0225 driver/bk4819.c#L343-L351]. S0086 adds 6.25 kHz 0x205C and 20 kHz 0x2028 [S0086 src/bk_driver.c#L108-L125]; S0248 builds the register from a 10-step table with separate RF and weak-signal fields [S0248 src/driver/bk4819.c#L312-L385]; S0003/S0004 select among many field combinations (RF filter from 1.7 kHz upward, weak-signal field, AF TX LPF2) with an AM-fix argument [S0003 driver/bk4819.c#L561-L665]. BK4829: Ferrite narrow is 0x4008, not 0x4048 [S0084 drivers/bk4829/src/lib.rs#L408-L410]; K10 AM is 0x345C and USB 0x005C [S0095 v7/board/bk4829.c#L328-L343]; nicFW AM is 0x0028 [S0235 nicfw/bk4819/bk4819.c#L173-L176].
6. **Modulation.** K5 family: FM by default; AM and USB by AF route (REG_47), REG_3D = 0x2AAB (IF) or 0 for USB, and REG_73[4] (AFC disable) set for non-FM [S0003 radio.c#L844-L848]. S0248 adds WFM and LSB (LSB shares the USB AF route) by writing REG_3C[7:6] (crystal-mode field: 0 WFM, 2 FM/AM, 3 SSB) and the REG_3D IF word (14223 WFM, 10923 FM/AM, 0 SSB) [S0248 src/driver/bk4819.c#L462-L482]. nicFW uses REG_47 high-byte codes 0x60 mute, 0x61 FM, 0x67 AM, 0x65 USB, 0x63 tones [S0235 nicfw/bk4819/bk4819.c#L235-L250]. BK4829 only: bypass (all AF filters off via REG_2B bits 10:8 and 2:0) and RAW (RX filters off only) [S0005 App/driver/bk4829.c#L1136-L1177]; AM demod is REG_31[0] = 1 plus REG_42 = 0x6F5C, REG_2A = 0x7434, REG_2B = 0x0500 (FM: 0x6B5A, 0x7400, 0) [S0084 drivers/bk4829/src/lib.rs#L631-L640] [S0095 v7/board/bk4829.c#L301-L326]. No implementation has true DSB.
7. **RX enable.** K5: REG_37 = 0x1F0F, REG_30 = 0, REG_30 = 0xBFF1 [S0001 driver/bk4819.c#L346-L375]. BK4829: REG_37 = 0x9F1F (receive) vs 0x9D1F (transmit/wake); REG_30 two-step as above [S0084 drivers/bk4829/src/lib.rs#L144-L152] [S0005 App/driver/bk4829.c#L855-L870]. nicFW gates audio by toggling only the AF DAC bit: 0xBFF1 on, 0xBDF1 off [S0235 nicfw/bk4819/bk4819.c#L115-L128].
8. **TX enable.** REG_30 = 0xC1FE with the microphone, 0xC3FA for internal-tone/AF source [S0001 driver/bk4819.c#L532-L538] [S0225 driver/bk4819.c#L590-L602] [S0084 drivers/bk4829/src/tx.rs#L66-L72]; REG_50 bit 15 mutes the mic (0xBB20 mute, 0x3B20 unmute) [S0001 driver/bk4819.c#L462-L470]. Ordering differs: K10 sets REG_43, REG_24 = 0, REG_7D, the frequency, a prepare table (REG_47 = 0x6042, REG_7E = 0x303E, REG_36 = 0, REG_52 = 0x028F, REG_37 = 0x9D1F, REG_30 = 0), then 0xC1FE, 10 ms, PA-path GPIOs, 5 ms, REG_36 = PA value, 10 ms [S0095 v7/board/bk4829.c#L115-L150 (tx_board.c)]; nicFW runs a table then 10 ms and 0xC1FE then REG_50 = 0x3B20 [S0235 nicfw/bk4819/bk4819.c#L360-L403].
9. **PA / TX power.** REG_36 = bias(15:8), enable (7), gain1 (5:3), gain2 (2:0); K5 uses gain 0x08 below 280 MHz and 0x22 above [S0001 driver/bk4819.c#L301-L319] [S0005 App/driver/bk4829.c#L729-L752]. OEFW packs bias at bit 10 with 0x7F [S0225 driver/bk4819.c#L559-L570]; nicFW uses 0x86 low byte plus an external bias-LDO GPIO [S0235 nicfw/bk4819/bk4819.c#L352-L358]; Hertzz58 writes three raw words 0x8E79/0xA498/0xF016 [S0096 src/drivers/bk4829.c#L517-L540]; K10 writes a caller-supplied PA word [S0095 v7/board/tx_board.c#L149]; Ferrite documents stock values 0x7F High / 0x57 other [S0084 crates/ferrite-radio/src/chip.rs#L514-L517]. Bias-ramp (not a single step) is described in S0096 comments [S0096 src/drivers/bk4829.c#L517-L540].
10. **Squelch.** Core: REG_4D = 0xA000 | glitch-close, REG_4E = 0x6F00 | glitch-open (default delays), REG_4F = noise-close<<8 | noise-open, REG_78 = rssi-open<<8 | rssi-close [S0001 driver/bk4819.c#L327-L337]. S0248 makes the open/close delay fields variable [S0248 src/driver/bk4819.c#L405-L418]; OEFW uses separate narrow/wide offsets and per-level tables [S0225 driver/bk4819.c#L302-L341]; nicFW does squelch in software on RSSI and noise with hysteresis [S0235 nicfw/bk4819/rssi.c#L64-L65]; K10 derives all six thresholds from a SPI-flash calibration base plus per-level step, clamping noise to 7 bits [S0095 v7/board/bk4829.c#L741-L820]. BK4829: the REG_4E delay fields are bits 15:12 (open) and 11:8 (close), not the BK4819 layout, a past Ferrite bug [S0084 drivers/bk4829/src/lib.rs#L440-L451] (vendor table: [S0486]).
11. **Readouts.** RSSI REG_67[8:0] in half dB (dBm = value/2 - 160), noise REG_65[6:0], glitch REG_63[7:0] [S0084 drivers/bk4829/src/lib.rs#L453-L470] [S0248 src/driver/bk4819.c#L823-L838]. nicFW reads RSSI and noise only [S0235 nicfw/bk4819/bk4819.c#L186-L199]. Hertzz58 returns raw REG_0C as "RSSI" (CONFLICT) [S0096 src/drivers/bk4829.c#L319-L350]. `MULTI` for the register map.
12. **AGC.** Auto/fixed is REG_7E[15] and the fixed index in REG_7E[14:12] [S0003 driver/bk4819.c#L243-L260] [S0248 src/driver/bk4819.c#L190-L228]; gain tables are REG_10..REG_14, thresholds REG_49, RSSI table REG_7B/7C. S0001 has two whole table sets, selected by a flag, with the second writing REG_06 eight times [S0001 driver/bk4819.c#L171-L198]. nicFW lets the user edit four table indices [S0235 nicfw/bk4819/bk4819.c#L150-L170]; OEFW-derived S0268 builds the five tables from LNA/mixer/PGA bitfields [S0268 driver/bk4819.c#L600-L670]. BK4829 stock tables differ from the BK4819 ones (0x03DF, 0x03DB, 0x033A, 0x0318, 0x0210) [S0084 drivers/bk4829/src/lib.rs#L122-L125] [S0096 src/drivers/bk4829.c#L192-L196]. No BK4829 driver implements runtime AGC control other than S0005.
13. **AFC.** REG_73[4] = 1 disables AFC; [13:11] is the range [S0002 driver/bk4819.c#L268-L277] [S0248 src/driver/bk4819.c#L442-L460]; level n maps to (8 - n) << 11. nicFW: clear bit 4, mask 0xC7EF, then OR 0x3800 for minimum range [S0235 nicfw/bk4819/bk4819.c#L339-L343]. Most firmwares only toggle the disable bit by modulation [S0003 radio.c#L848]. BK4829: only init values (K10 REG_73 = 0x4691) [S0095 v7/board/bk4829.c#L190-L200].
14. **Compander.** BK4819: REG_31[3] enable plus REG_28 (expander) and REG_29 (compressor) set to ratio, 0 dB point and noise point (compress 2:1, 86, 64; expand 1:2, 86, 56) [S0003 driver/bk4819.c#L866-L925]; OEFW loads calibration words into REG_28/29 [S0225 driver/bk4819.c#L394-L404]; S0086 only toggles REG_31[3] [S0086 src/bk_driver.c#L224-L237]; nicFW writes an expander word only, no TX compressor [S0235 nicfw/bk4819/bk4819.c#L206-L226]. BK4829: S0005 states REG_28/29 are the RX/TX AF noise gate and HPF1, so only REG_31[3] is used (CONFLICT with the BK4819 reading) [S0005 App/driver/bk4829.c#L933-L954].
15. **Mic gain / deviation.** BK4819 mic is REG_7D[4:0] (0xE940 | level, 0.5 dB steps) [S0002 driver/bk4819.c#L1109-L1120]; BK4829 mic field is [5:0] [S0084 drivers/bk4829/src/tx.rs#L108-L112] [S0005 App/radio.c#L844]. TX deviation is REG_40[11:0] with enable at bit 12: OEFW-derived S0268 maps 6.25/12.5/25/125 kHz to 0x2D0/0x4D0/0x540/0x97F [S0268 driver/bk4819.c#L867-L893]; nicFW computes deviation x 19 (minus 1 if narrow) | 0x3000 [S0235 nicfw/bk4819/bk4819.c#L178-L184]; Ferrite keeps REG_40[15:12] and writes 0x050A at key-up and 0x043C for tones [S0084 drivers/bk4829/src/tx.rs#L16-L32]; the K5 chain's deviation setter is an empty stub [S0002 driver/bk4819.c#L442-L455]. Scrambling lowers deviation by 200 [S0225 driver/bk4819.c#L571-L580].
16. **AF output gain.** REG_48: gain1 [11:10], gain2 [9:4], DAC gain [3:0] [S0005 App/driver/bk4829.c#L1537-L1543]. Init values 0xB3A8 (K5), 0xB3BF/0xB3FF (BK4829 init), stock receive 0xB2BF (gain2 -4.5 dB, DAC 15) [S0084 drivers/bk4829/src/lib.rs#L162] [S0096 src/drivers/bk4829.c#L412-L415]; OEFW lowers the low nibble of the written value by 3 or 4 depending on AM and on REG_01 [S0225 driver/bk4819.c#L473-L497]. AF route is REG_47 = 0x6040 | route << 8 on BK4819 and 0x6042 | route << 8 on BK4829 [S0001 driver/bk4819.c#L339-L344] [S0084 drivers/bk4829/src/lib.rs#L412-L424].
17. **CTCSS TX.** REG_07 = freq(Hz) x 20.64888 (13/26 MHz crystals), REG_51 = 0x904A (enable, CTCSS mode, gain 74) [S0001 driver/bk4819.c#L241-L266] [S0096 src/drivers/bk4829.c#L566-L575]; 1050 Hz detect mode uses 0x944A [S0001 driver/bk4819.c#L245-L250]. Integer forms of the 20.65 factor differ (x 413/200, x 2065/1000, 206489/100000) [S0225 app/css.c#L144] [S0095 v7/board/tx_board.c#L90]. 55 Hz tail word: 1135 [S0225 driver/bk4819.c#L542-L557], 0x046F [S0086 src/bk_driver.c#L252-L260], but 0x0471 in Ferrite [S0084 drivers/bk4829/src/tx.rs#L140-L150].
18. **CTCSS RX / scan.** Same REG_07/REG_51 setup then detect via interrupt or REG_0C bits [S0001 driver/bk4819.c#L735-L740]; scan via REG_68 (CTCSS), REG_69/6A (CDCSS) [S0001 driver/bk4819.c#L761-L780]. On BK4829 the scan counter scale is about 20.38 per Hz, not 20.64888 (1.3 % low) [S0084 drivers/bk4829/src/lib.rs#L662-L674]. K10 uses FOUND/LOST/TAIL interrupt events with tone-hold timers [S0095 v7/board/bk4829.c#L577-L607] [S0095 v7/board/bk4829.c#L838-L920].
19. **CDCSS.** REG_07 = 2775 (0x0AD7, 134.4 Hz bit rate), REG_08 written twice (low 12 bits, then 0x8000 | high 12) [S0225 app/css.c#L127-L129] [S0084 drivers/bk4829/src/lib.rs#L524-L530]; nicFW writes 0x2775 to REG_07 [S0235 nicfw/bk4819/subtone.c#L61-L62]. Codeword generation differs: Golay with polynomial 0x0AE3 [S0096 src/drivers/bk4829.c#L632-L645] or 0x8EA with a 0x800 marker [S0095 v7/board/bk4829.c#L565-L575]. Polarity: Ferrite sets REG_51[13] for a normal code and keeps the normal codeword for both polarities [S0084 drivers/bk4829/src/tx.rs#L133-L139]; K10 inverts by XOR of the 23-bit word [S0095 v7/board/bk4829.c#L577-L607]; S0096 uses bit 14 for negative (CONFLICT) [S0096 src/drivers/bk4829.c#L647-L660].
20. **DTMF TX.** REG_70 enables tone1/tone2 and sets gains, REG_71/72 hold Hz x 10.32444 words [S0001 driver/bk4819.c#L553-L690] [S0084 drivers/bk4829/src/tx.rs#L158-L183]. K10 sends raw row/column words (7196..9715, 12482..16860) with REG_50 muting [S0095 v7/board/tx_signals.c#L45-L70]; nicFW is a generic two-tone player [S0235 nicfw/bk4819/bk4819.c#L265-L279].
21. **DTMF RX.** 16 symbol coefficients in REG_09 (index in bits 15:12), enable REG_24[5], mode REG_24[4], symbol REG_0B[11:8] [S0001 driver/bk4819.c#L421-L432] [S0084 drivers/bk4829/src/lib.rs#L562-L584]. Threshold written as 0x807E | thr << 7 in OEFW [S0225 helper/dtmf.c#L55-L56]; K10 uses REG_24 = 0x8C7E for DTMF and 0x8C2E for 5-tone with REG_21 = 0x06D8/0x06FD [S0095 v7/board/bk4829.c#L790-L805]. Hertzz58 reads REG_0D/0E (CONFLICT) [S0096 src/app/dtmf.c#L118-L131].
22. **Selcall tones.** 5-tone RX and TX with a 15-symbol coefficient table, REG_21 = 0x06FD and REG_24 = 0x802E | thr << 7 only in S0086 [S0086 src/bk_5tone.c#L4-L31] and K10 [S0095 v7/board/tx_signals.c#L54-L60]: those two agree on REG_21/REG_24 values (different lineages, `MULTI` for REG_21 = 0x06FD). S0004 only sends fixed ZVEI sequences as single tones [S0004 app/rega.c#L108-L169]. No two-tone (sequential) selcall exists anywhere.
23. **Roger / MDC1200.** Roger beep is a tone sequence from the tone generators [S0001 driver/bk4819.c#L890-L935]. Real MDC1200 data: OneOfEleven TX and RX through the FFSK modem [S0002 driver/bk4819.c#L2223] [S0002 driver/bk4819.c#L2014], losehu TX [S0128 driver/bk4819.c#L1875-L1900] (the same lineage). F4HWN's `PlayRogerMDC` configures REG_58 = 0x37C3 and REG_72 = 0x3065 for a 1200 Hz FFSK burst [S0004 driver/bk4819.c#L1721-L1735].
24. **FSK TX.** K5 aircopy: REG_59 = 0x8068 pulse then 0x0068, 36 words to REG_5F, REG_59 = 0x2868 to start, wait REG_0C bit 0, clear REG_02 [S0001 driver/bk4819.c#L834-L866]; nicFW identical start value [S0235 nicfw/bk4819/fsk.c#L60-L86]. Ferrite is parametric: REG_58 mode, REG_5A/5B sync, REG_5C CRC, REG_5D length-1 split across bits 15:8 and 7:5, REG_59 fields (bit 15 TX FIFO clear, 11 TX start, 13 scramble, 10 RX invert, 7:4 preamble length minus 1, 3 sync length) [S0084 drivers/bk4829/src/lib.rs#L588-L604] [S0084 drivers/bk4829/src/tx.rs#L194-L212]; up to 128 words fit the FIFO at once.
25. **FSK RX / FIFO.** K5: REG_59 = 0x4068 then 0x3068 (clear FIFO, enable RX), interrupts FSK-RX-finished and FIFO-almost-full [S0001 driver/bk4819.c#L868-L888]; nicFW polls REG_0C bit 0, acks via REG_02, reads four words from REG_5F [S0235 nicfw/bk4819/fsk.c#L5-L26]. Ferrite uses REG_59 bits 14 (clear) and 12 (enable) and reports CRC from REG_0B[4] [S0084 drivers/bk4829/src/lib.rs#L605-L627].
26. **Scrambler.** REG_31[1] enable, REG_71 = 0x68DC + type x 1032 [S0225 driver/bk4819.c#L379-L392]. On BK4829 S0005 and S0095 also set REG_2B bit 0 (TX pre-emphasis off) [S0005 App/driver/bk4829.c#L917-L926] [S0095 v7/board/tx_board.c#L66-L77]; S0002 sets REG_71 from 2600 Hz + 50 Hz steps [S0002 driver/bk4819.c#L752-L768]; S0086 uses fixed word 0x8517 [S0086 src/bk_driver.c#L188-L196]. S0096's "scrambler" is really the AM demodulator profile (CONFLICT) [S0096 src/drivers/bk4829.c#L758-L765].
27. **VOX.** REG_46 threshold-open, REG_79 threshold-close and interval, REG_7A delay, REG_31[2] enable [S0086 src/bk_driver.c#L205-L214] [S0003 driver/bk4819.c#L539-L559]. K10 BK4829: REG_46 = 0x6000 | open, REG_79 = 0x1800 | close, REG_7A = 0x289A, with interrupt bits 5:4 (found/lost) and a 200 ms ready gate [S0095 v7/board/bk4829.c#L608-L660]. nicFW computes REG_46/REG_79 from one 1..15 level [S0235 nicfw/bk4819/bk4819.c#L206-L226]. Ferrite and Hertzz58 do VOX in software from the MCU ADC [S0084 crates/ferrite-core/src/vox.rs#L5-L9].
28. **Interrupts.** Mask in REG_3F, flags in REG_02; read REG_0C bit 0 first, write REG_02 = 0 to latch, then read REG_02 [S0001 app/app.c#L509-L513] [S0084 drivers/bk4829/src/lib.rs#L487-L499]. Flag bit positions agree across K5 and Ferrite [S0084 drivers/bk4829/src/lib.rs#L100-L117]. Ferrite masks per feature (modems touch only their own bits); K10 composes the mask per squelch/tone/VOX state [S0095 v7/board/bk4829.c#L790-L820].
29. **GPIO.** REG_33 holds output value bits 6:0 and output-disable bits 14:8; K5 sets or clears one bit at a time [S0001 driver/bk4819.c#L200-L209] [S0095 v7/board/bk4829.c#L145-L151]. Only S0086 writes the GPIO output-function selectors REG_34/REG_35 [S0086 src/bk_driver.c#L690-L737] and reads input state [S0086 src/bk_driver.c#L738].
30. **Sleep.** BK4819: REG_30 = 0 then REG_37 = 0x1D00 [S0001 driver/bk4819.c#L472-L476]; BK4829 Ferrite identical, about 30 uA [S0084 drivers/bk4829/src/lib.rs#L379-L390]; S0086 gives 3 mA idle (REG_30 = 0) and 200 uA with REG_37 cleared [S0086 src/bk_driver.c#L420-L434]. `MULTI`.
31. **Scan.** Frequency counter in REG_32: K5 enable/disable helpers [S0001 driver/bk4819.c#L781-L806]; OEFW 0x0B01 [S0225 driver/bk4819.c#L603-L612]; nicFW 0x4001 [S0235 nicfw/scan/scan.c#L356]; Ferrite 0x8245 on / 0x8244 off, 0.8 s window, result REG_0D[10:0]:REG_0E in 10 Hz units [S0084 drivers/bk4829/src/lib.rs#L164-L166] [S0084 drivers/bk4829/src/lib.rs#L644-L657]. Sweep (spectrum): K5 forks re-tune per step and read RSSI [S0003 app/spectrum.c#L445]; K10 switches to 0x4048 bandwidth and FM demod for the sweep and restores REG_43 [S0095 v7/board/bk4829.c#L351-L389].
32. **Crystal.** K5 chain writes REG_3B = 22656 + trim (low word only, REG_3C untouched) [S0003 settings.c#L332] [S0005 App/settings.c#L638]; nicFW applies a software correction (freq >> 17) x trim >> 9 [S0235 nicfw/bk4819/bk4819.c#L135-L138]; S0086 has register sets for 13, 19.2, 12.8, 25.6 and 38.4 MHz crystals [S0086 src/bk_driver.c#L548-L593]; Ferrite never writes REG_3B and treats a change as a fault [S0084 crates/ferrite-radio/src/chip.rs#L491-L508]. Vendor: REG_3B/REG_3C crystal word, 5 Hz LSB [S0486].


## Features no implementation covers

Candidates for `NOVEL` implementation in `reference/` (the page must say the behaviour comes from the vendor table only). "Covers" means working feature code, not an init-table constant. Vendor chip features come from [S0466], [S0463] (BK4819) and [S0486] (BK4829). Verified by grepping all 17 source trees listed in the lineage note for each register.

| Candidate | Vendor evidence | What exists in code |
|---|---|---|
| RX AF noise gate level (REG_28[7:0]) and attack/release time constants (REG_2A[13:8]) | [S0486] (REG_28, REG_2A) | none; only the enable bit REG_28[8] on BK4829 [S0005 App/radio.c#L1198-L1203]; init constants elsewhere [S0005 App/driver/bk4829.c#L187-L189] |
| TX soft limiter factor/threshold (REG_2F[7:0]), pre-emphasis and de-emphasis gain/DRC (REG_2C, REG_2F[13:8]) | [S0486] | init constants only [S0084 drivers/bk4829/src/lib.rs#L122-L130]; REG_2F is rewritten only inside the AM profile [S0005 App/radio.c#L114] |
| AF amplitude-detection frame length (REG_2C[14:12]) | [S0486] | none |
| DC-removal filter selection, RX/TX HPF1 (REG_28[11:9], REG_29[11:9]) and the REG_7E DC filter fields | [S0486] | init constants; REG_7E[5:3] touched only as a side effect in bypass exit [S0005 App/driver/bk4829.c#L1177-L1190] |
| Mic AGC enable (REG_19[15]) | [S0486] | disabled in every init (0x1041); the one attempt is commented out as not working [S0002 driver/bk4819.c#L1118] |
| CTCSS/CDCSS TX gain stage 2 (REG_2E[9:8]) | [S0486] | none |
| Crystal analogue settings (REG_1A vReg/iBit) and PLL charge-pump bits (REG_1F[3:0]) | [S0486] | init constants only |
| FSK TX FIFO "almost empty" refill for packets longer than the FIFO (REG_3F[14] / REG_02[14]) | [S0486] | flag defined, never used; packets are loaded whole [S0084 drivers/bk4829/src/lib.rs#L100-L104] [S0084 drivers/bk4829/src/tx.rs#L194-L203] |
| Two-tone sequential selcall (for example paging tone pairs) | [S0466] (SelCall mode in REG_24) | none; 5-tone and fixed ZVEI exist, no sequential two-tone |
| Double-sideband (DSB) demodulation | none in vendor docs; asked for in the brief | none (SSB/LSB/USB exist, see rows above) |
| CTCSS phase-shift readout on BK4829 (REG_0C[13:12]) | [S0486] | BK4819 only [S0002 driver/bk4819.c#L1791]; none on BK4829 |
| Tail detection for BK4829 other than the 55 Hz word | [S0486] | 55 Hz and phase-shift only [S0084 drivers/bk4829/src/tx.rs#L140-L156] |

Features with a **single** implementation only (everything else is at least two columns, though often in one lineage):

- BK4829 chip VOX, BK4829 DTMF/5-tone RX and TX, CW key-up: only S0095 [S0095 v7/board/bk4829.c#L608-L700] [S0095 v7/board/tx_signals.c#L45-L70] [S0095 v7/board/tx_board.c#L135].
- 5-tone selcall RX on BK4819: only S0086 [S0086 src/bk_5tone.c#L4-L31].
- GPIO output-function selectors (REG_34/REG_35) and GPIO input read (REG_0A): only S0086 [S0086 src/bk_driver.c#L690-L753].
- Alternative crystal register sets: only S0086 [S0086 src/bk_driver.c#L548-L593].
- Per-board bus read-alignment detection: only S0084 [S0084 drivers/bk4829/src/wire.rs#L134-L146].
- Reference-quality BK4829 sub-tone scan scale correction (20.38/Hz): only S0084 [S0084 drivers/bk4829/src/lib.rs#L662-L674].
- BK4829 scrambler: S0005 and S0095 agree (different lineages, `MULTI`) [S0005 App/driver/bk4829.c#L917-L926] [S0095 v7/board/tx_board.c#L66-L77].

## Conflicts found while building the matrix

These are also in `p3/M2-conflicts.md` for merging into `docs/conflicts.md`.

| Topic | Claim A | Claim B | Looks right |
|---|---|---|---|
| "Scrambler" on RT-950 | REG_42 = 0x6F5C, REG_2A = 0x7434, REG_2B = 0x0500, REG_31[0] [S0096 src/drivers/bk4829.c#L758-L765] | REG_31[1] + REG_71 word + REG_2B[0] [S0005 App/driver/bk4829.c#L917-L926] [S0095 v7/board/tx_board.c#L66-L77]; the S0096 values are the AM demod profile [S0084 drivers/bk4829/src/lib.rs#L631-L640] | B; S0096 mislabels the AM demodulator |
| RSSI register | REG_0C as RSSI [S0096 src/drivers/bk4829.c#L319-L350] | REG_67[8:0] [S0084 drivers/bk4829/src/lib.rs#L453-L456] | B (REG_0C is status) |
| DTMF RX register | REG_0D/REG_0E [S0096 src/app/dtmf.c#L118-L131] | REG_0B[11:8] [S0084 drivers/bk4829/src/lib.rs#L578-L585] [S0001 driver/bk4819.c#L818-L821] | B; REG_0D/0E are the frequency-counter result [S0084 drivers/bk4829/src/lib.rs#L650-L657] |
| DCS TX polarity bit | REG_51[14] = negative [S0096 src/drivers/bk4829.c#L647-L660] | REG_51[13] [S0084 drivers/bk4829/src/tx.rs#L133-L139] | B (bench-tested, matches vendor naming) |
| DCS inversion method | invert the codeword (XOR of 23-bit word) [S0095 v7/board/bk4829.c#L577-L607] | keep codeword, flip REG_51[13] [S0084 drivers/bk4829/src/tx.rs#L133-L139] | unresolved; Ferrite bench result favours B |
| Frequency units | "raw Hz" [S0096 src/drivers/bk4829.c#L301-L311] | 10 Hz units [S0084 drivers/bk4829/src/lib.rs#L343-L347] [S0095 v7/board/bk4829.c#L249-L282] | B; S0096 passes a pre-divided value or its comment is wrong |
| REG_28/REG_29 meaning on BK4829 | compander parameters (BK4819 reading) [S0003 driver/bk4819.c#L866-L925] | noise gate and HPF1 [S0005 App/driver/bk4829.c#L933-L954] [S0486] | B for BK4829 |
| REG_4E delay fields | bits 13:11 open, 10:9 close [S0248 src/driver/bk4819.c#L405-L418] | bits 15:12 open, 11:8 close on BK4829 [S0084 drivers/bk4829/src/lib.rs#L440-L451] | both, per chip |
| Narrow REG_43 | 0x4048 [S0001 driver/bk4819.c#L292-L299] | 0x4008 [S0084 drivers/bk4829/src/lib.rs#L408-L410] | per chip/board; unresolved |
| Mic gain width | REG_7D[4:0] [S0002 driver/bk4819.c#L1109-L1120] | REG_7D[5:0] [S0084 drivers/bk4829/src/tx.rs#L108-L112] | both, per chip |
| CTCSS scan scale | 20.64888 per Hz [S0001 driver/bk4819.c#L761-L780] | about 20.38 per Hz on BK4829 [S0084 drivers/bk4829/src/lib.rs#L662-L674] | B on BK4829 (bench) |
| 55 Hz tail word | 1135 / 0x046F [S0225 driver/bk4819.c#L542-L557] [S0086 src/bk_driver.c#L252-L260] | 0x0471 [S0084 drivers/bk4829/src/tx.rs#L140-L150] | unresolved, 0.1 percent apart |
