# Related chips

| Chip | What it is | Links |
|---|---|---|
| BK4802N | Toy walkie-talkie / remote-control FM+ASK transceiver; runs without MCU, 16 pin-selected channels, EEPROM, ~10 dBm PA | https://mikrocontroller.net/attachment/492567/BK4802N_Datasheet_V1.1_EN.pdf |
| BK4811B | Half-duplex FM transceiver, 127–250 / 266–333 / 400–500 MHz; tone gen/detect, compander, scrambler, RSSI, CDCSS, VOX | https://www.scribd.com/document/434465748/BK4811B-Datasheet-V1-2-pdf |
| BK4813 | Half-duplex FM transceiver ≈134–490 MHz, 12.5/25 kHz channel spacing | https://datasheetspdf.com/datasheet/BK4813.html |
| BK4815N | Half-duplex FM transceiver 124–560 MHz; seen in FRS handheld FCC filings | https://oemdrivers.com/beken-bk4815n , https://fcc.report/FCC-ID/2AOXESK12V6/3777461.pdf |
| BK4818 | Low-power half-duplex FM, on-chip 5 dBm PA, CTCSS, 23/24-bit DCS, DTMF, 3.0–3.6 V | https://oemdrivers.com/beken-bk4818 |
| FD6818 / FD6818B | BK4819-compatible clone (FD6818: same register reset values as the BK4819) and a different, incompatible FD6818B; firmware tells them apart by the chip ID read from REG_00 (0x4819 = FD6818, 0x4829 = FD6818B). Not a BK4829. | [S0190 README.md#L17-L23], [S0208 docs/fd6818-registers.md#L3-L4] SINGLE |
| BK1080 | FM broadcast receiver (≈64/76–108 MHz), low-IF, AGC/AFC/seek, 3-wire or I²C; broadcast-FM chip on UV-K5 board | https://w2.electrodragon.com/Chip-cn-dat/Beken-dat/BK1080-dat/BK1080-dat.md , https://www.datasheetcafe.com/bk1080-datasheet-fm-stereo-receiver/ |

Listed for context only; specs from distributor/aggregator summaries, unverified. This project documents only BK4819 and BK4829.
