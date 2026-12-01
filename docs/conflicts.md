# Conflicts

Every place where sources disagree, with the evidence on each side and what the reference drivers in `reference/` do about it. Pages tag a row `CONFLICT` and link here; each entry has a stable id (`C001`...) and an HTML anchor, so pages link as `conflicts.md#c001`. Ids are never reused or renumbered once pages link to them.

How to read an entry: the claims carry their citations ([conventions](CONVENTIONS.md#citations)); "Assessment" says which claim looks right and why; "Reference driver follows" is the decision. Where vendor text and measured behaviour of stock firmware disagree, the measured behaviour wins and the entry says so; where nothing settles it, the option with the most independent evidence is the default and the choice is a documented parameter.

Status values: **resolved** (one reading is clearly right or the difference is naming only), **reference-driver choice** (sources differ, evidence favours one default), **unresolved** (evidence inconclusive, default documented), **needs bench test** (a hardware measurement would settle it).

Counts: 66 entries; resolved 27, reference-driver choice 13, unresolved 23, needs bench test 3.

Conventions for GPIO names: both numbering schemes are given in [C010](#c010); everywhere else pins are identified by physical pin number and register bit.

## Summary

| Id | Chip | Topic | Status | Affected pages |
|---|---|---|---|---|
| [C001](#c001) | BK4829 | SPI read/write bit polarity claim (RT-950 Pro driver) | resolved | [common/serial-bus](common/serial-bus.md), [bk4829/overview](bk4829/overview.md) |
| [C002](#c002) | BK4819, BK4829 | RF coverage (band ranges) | reference-driver choice | [common/frequency-synthesis](common/frequency-synthesis.md), [bk4819/overview](bk4819/overview.md), [bk4829/overview](bk4829/overview.md), [bk4819/electrical](bk4819/electrical.md), [bk4829/electrical](bk4829/electrical.md), [radios](radios.md) |
| [C003](#c003) | BK4829 | Frequency word units on BK4829 | resolved | [bk4829/sequences/set-frequency](bk4829/sequences/set-frequency.md), [common/frequency-synthesis](common/frequency-synthesis.md), [29/REG_38](bk4829/registers/REG_38.md), [29/REG_39](bk4829/registers/REG_39.md) |
| [C004](#c004) | BK4819, BK4829 | Band-pass constant for a 38.4 MHz crystal (0x261C vs 0x271C) | unresolved | [19/REG_3C](bk4819/registers/REG_3C.md), [19/REG_41](bk4819/registers/REG_41.md), [29/REG_3C](bk4829/registers/REG_3C.md), [common/frequency-synthesis](common/frequency-synthesis.md) |
| [C005](#c005) | BK4819, BK4829 | REG_3E value | reference-driver choice | [19/REG_3E](bk4819/registers/REG_3E.md), [29/REG_3E](bk4829/registers/REG_3E.md) |
| [C006](#c006) | BK4819, BK4829 | Supply voltage | resolved | [bk4819/electrical](bk4819/electrical.md), [bk4829/electrical](bk4829/electrical.md), [bk4819/overview](bk4819/overview.md), [bk4819/pinout](bk4819/pinout.md), [common/power-and-reset](common/power-and-reset.md) |
| [C007](#c007) | BK4819, BK4829 | TX output power range | unresolved | [bk4819/electrical](bk4819/electrical.md), [bk4819/overview](bk4819/overview.md), [bk4819/features/tx-power](bk4819/features/tx-power.md), [19/REG_36](bk4819/registers/REG_36.md) |
| [C008](#c008) | BK4819, BK4829 | Power-down current | resolved | [bk4819/electrical](bk4819/electrical.md), [bk4829/electrical](bk4829/electrical.md) |
| [C009](#c009) | BK4819, BK4829 | LNA input DC-block capacitor C1 (4.7 pF vs 100 pF) | resolved | [bk4819/electrical](bk4819/electrical.md), [bk4819/overview](bk4819/overview.md), [bk4829/electrical](bk4829/electrical.md) |
| [C010](#c010) | BK4819, BK4829 | GPIO numbering (pin to GPIOn label and register bits) | resolved | [bk4819/pinout](bk4819/pinout.md), [bk4829/pinout](bk4829/pinout.md), [bk4819/features/interrupts-and-gpio](bk4819/features/interrupts-and-gpio.md), [19/REG_0A](bk4819/registers/REG_0A.md), [19/REG_33](bk4819/registers/REG_33.md), [19/REG_34](bk4819/registers/REG_34.md) +8 |
| [C011](#c011) | BK4819 | LED colours on pin 1 / pin 2 (K5 and K1) | unresolved | [quirks](quirks.md), [radios](radios.md), [common/hardware-integration](common/hardware-integration.md) |
| [C012](#c012) | BK4819 | REG_33 / REG_35 initial state | unresolved | [19/REG_33](bk4819/registers/REG_33.md), [19/REG_35](bk4819/registers/REG_35.md), [bk4819/sequences/init](bk4819/sequences/init.md) |
| [C013](#c013) | BK4819 | Talkpod A36 MCU and RT-950 Pro RF-select polarity | unresolved | [radios](radios.md), [common/hardware-integration](common/hardware-integration.md) |
| [C014](#c014) | BK4819, BK4829 | REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost) | needs bench test | [19/REG_02](bk4819/registers/REG_02.md), [19/REG_0C](bk4819/registers/REG_0C.md), [19/REG_3F](bk4819/registers/REG_3F.md), [29/REG_02](bk4829/registers/REG_02.md), [29/REG_0C](bk4829/registers/REG_0C.md), [bk4819/features/squelch](bk4819/features/squelch.md) +2 |
| [C015](#c015) | BK4819, BK4829 | REG_07 slot for the CDCSS 134.4 Hz baud word | unresolved | [19/REG_07](bk4819/registers/REG_07.md), [29/REG_07](bk4829/registers/REG_07.md), [bk4819/features/cdcss](bk4819/features/cdcss.md), [bk4819/sequences/cdcss](bk4819/sequences/cdcss.md) |
| [C016](#c016) | BK4819, BK4829 | 55 Hz tail words (REG_07 detect, TX tail, CTC2 coexistence) | reference-driver choice | [19/REG_07](bk4819/registers/REG_07.md), [29/REG_07](bk4829/registers/REG_07.md), [bk4819/features/ctcss](bk4819/features/ctcss.md), [bk4829/features/ctcss](bk4829/features/ctcss.md), [bk4819/sequences/ctcss](bk4819/sequences/ctcss.md), [bk4829/sequences/ctcss](bk4829/sequences/ctcss.md) |
| [C017](#c017) | BK4819, BK4829 | REG_0B[4] FSK CRC indicator polarity | unresolved | [19/REG_0B](bk4819/registers/REG_0B.md), [19/REG_5C](bk4819/registers/REG_5C.md), [29/REG_0B](bk4829/registers/REG_0B.md), [bk4819/features/fsk](bk4819/features/fsk.md), [bk4819/sequences/fsk](bk4819/sequences/fsk.md), [bk4829/features/fsk](bk4829/features/fsk.md) |
| [C018](#c018) | BK4819, BK4829 | LNA short gain steps (REG_10..REG_14 bits 9:8) | reference-driver choice | [19/REG_10](bk4819/registers/REG_10.md), [19/REG_11](bk4819/registers/REG_11.md), [19/REG_12](bk4819/registers/REG_12.md), [19/REG_13](bk4819/registers/REG_13.md), [19/REG_14](bk4819/registers/REG_14.md), [29/REG_10](bk4829/registers/REG_10.md) +5 |
| [C019](#c019) | BK4819 | REG_19 MIC AGC at init | reference-driver choice | [19/REG_19](bk4819/registers/REG_19.md), [bk4819/features/audio-tx](bk4819/features/audio-tx.md), [bk4819/sequences/init](bk4819/sequences/init.md) |
| [C020](#c020) | BK4819 | AGC "mode 1" register table | reference-driver choice | [19/REG_10](bk4819/registers/REG_10.md), [19/REG_11](bk4819/registers/REG_11.md), [19/REG_12](bk4819/registers/REG_12.md), [19/REG_14](bk4819/registers/REG_14.md), [bk4819/features/agc](bk4819/features/agc.md), [bk4819/sequences/agc](bk4819/sequences/agc.md) |
| [C021](#c021) | BK4819 | REG_30 bit 8 meaning | resolved | [19/REG_30](bk4819/registers/REG_30.md), [bk4819/sequences/rx](bk4819/sequences/rx.md), [bk4819/features/modulation](bk4819/features/modulation.md) |
| [C022](#c022) | BK4819 | REG_32 undocumented base bits | unresolved | [19/REG_32](bk4819/registers/REG_32.md), [bk4819/features/spectrum-scan](bk4819/features/spectrum-scan.md) |
| [C023](#c023) | BK4819, BK4829 | TX low-pass LPF2 (REG_43<8:6>) selection | unresolved | [19/REG_43](bk4819/registers/REG_43.md), [29/REG_43](bk4829/registers/REG_43.md), [bk4819/features/audio-tx](bk4819/features/audio-tx.md), [bk4819/features/filters-bandwidth](bk4819/features/filters-bandwidth.md) |
| [C024](#c024) | BK4819 | AF response coefficients: 0 dB baseline (REG_44/45, REG_54/55) | unresolved | [19/REG_44](bk4819/registers/REG_44.md), [19/REG_45](bk4819/registers/REG_45.md), [19/REG_54](bk4819/registers/REG_54.md), [19/REG_55](bk4819/registers/REG_55.md), [bk4819/features/audio-rx](bk4819/features/audio-rx.md), [bk4819/features/audio-tx](bk4819/features/audio-tx.md) |
| [C025](#c025) | BK4819, BK4829 | REG_47 AF route 4 / 5 labels | unresolved | [19/REG_47](bk4819/registers/REG_47.md), [29/REG_47](bk4829/registers/REG_47.md), [bk4819/features/modulation](bk4819/features/modulation.md) |
| [C026](#c026) | BK4829 | REG_4E squelch delay field layout (and the vendor "0b111" default) | resolved | [19/REG_4E](bk4819/registers/REG_4E.md), [29/REG_4E](bk4829/registers/REG_4E.md), [bk4819/features/squelch](bk4819/features/squelch.md), [bk4829/features/squelch](bk4829/features/squelch.md) |
| [C027](#c027) | BK4819 | REG_4D / REG_4E glitch thresholds reversed in the vendor demo | resolved | [19/REG_4D](bk4819/registers/REG_4D.md), [19/REG_4E](bk4819/registers/REG_4E.md), [bk4819/features/squelch](bk4819/features/squelch.md), [bk4819/features/rssi-noise-glitch](bk4819/features/rssi-noise-glitch.md) |
| [C028](#c028) | BK4819, BK4829 | REG_58 <7:6> FSK enable field | resolved | [19/REG_58](bk4819/registers/REG_58.md), [29/REG_58](bk4829/registers/REG_58.md), [bk4819/features/fsk](bk4819/features/fsk.md) |
| [C029](#c029) | BK4819, BK4829 | FSK RX mode code for FFSK 1.2k/1.8k and APRS | unresolved | [19/REG_58](bk4819/registers/REG_58.md), [bk4819/features/fsk](bk4819/features/fsk.md), [bk4819/sequences/fsk](bk4819/sequences/fsk.md) |
| [C030](#c030) | BK4819, BK4829 | REG_5D length convention (N or N-1) | resolved | [19/REG_5D](bk4819/registers/REG_5D.md), [29/REG_5D](bk4829/registers/REG_5D.md), [bk4819/features/fsk](bk4819/features/fsk.md), [bk4819/sequences/fsk](bk4819/sequences/fsk.md) |
| [C031](#c031) | BK4819, BK4829 | REG_61 SNR byte | unresolved | [19/REG_61](bk4819/registers/REG_61.md), [29/REG_61](bk4829/registers/REG_61.md), [bk4819/features/rssi-noise-glitch](bk4819/features/rssi-noise-glitch.md) |
| [C032](#c032) | BK4819, BK4829 | REG_62 byte assignment | unresolved | [19/REG_62](bk4819/registers/REG_62.md), [29/REG_62](bk4829/registers/REG_62.md), [bk4819/features/rssi-noise-glitch](bk4819/features/rssi-noise-glitch.md) |
| [C033](#c033) | BK4819, BK4829 | REG_6D AFC read-back scale | unresolved | [19/REG_6D](bk4819/registers/REG_6D.md), [29/REG_6D](bk4829/registers/REG_6D.md), [bk4819/features/afc](bk4819/features/afc.md) |
| [C034](#c034) | BK4819, BK4829 | REG_6F width | reference-driver choice | [19/REG_6F](bk4819/registers/REG_6F.md), [29/REG_6F](bk4829/registers/REG_6F.md) |
| [C035](#c035) | BK4819 | REG_73 range width | resolved | [19/REG_73](bk4819/registers/REG_73.md), [29/REG_73](bk4829/registers/REG_73.md) |
| [C036](#c036) | BK4819 | VOX off-delay unit (REG_7A) | reference-driver choice | [19/REG_7A](bk4819/registers/REG_7A.md), [29/REG_7A](bk4829/registers/REG_7A.md), [bk4819/features/vox](bk4819/features/vox.md) |
| [C037](#c037) | BK4819 | REG_7E signal-strength width | unresolved | [19/REG_7E](bk4819/registers/REG_7E.md), [29/REG_7E](bk4829/registers/REG_7E.md), [bk4819/features/agc](bk4819/features/agc.md) |
| [C038](#c038) | BK4819 | Compander enable on RT-890 | unresolved | [19/REG_31](bk4819/registers/REG_31.md), [19/REG_28](bk4819/registers/REG_28.md), [19/REG_29](bk4819/registers/REG_29.md), [bk4819/features/compander](bk4819/features/compander.md) |
| [C039](#c039) | BK4819, BK4829 | CTC1 word and tone-generator word rounding | resolved | [19/REG_07](bk4819/registers/REG_07.md), [19/REG_71](bk4819/registers/REG_71.md), [19/REG_72](bk4819/registers/REG_72.md), [bk4819/features/tones-selcall](bk4819/features/tones-selcall.md), [bk4819/features/ctcss](bk4819/features/ctcss.md), [bk4819/sequences/tones](bk4819/sequences/tones.md) +1 |
| [C040](#c040) | BK4819, BK4829 | FFSK 1200/2400 (REG_58 mode 011) and 2400 baud FSK | unresolved | [bk4819/features/fsk](bk4819/features/fsk.md), [bk4829/features/fsk](bk4829/features/fsk.md), [bk4819/sequences/fsk](bk4819/sequences/fsk.md), [bk4829/sequences/fsk](bk4829/sequences/fsk.md), [bk4829/diff-vs-bk4819](bk4829/diff-vs-bk4819.md), [29/REG_58](bk4829/registers/REG_58.md) +1 |
| [C041](#c041) | BK4819, BK4829 | DTMF decoder threshold and symbol count (REG_24) | unresolved | [19/REG_24](bk4819/registers/REG_24.md), [29/REG_24](bk4829/registers/REG_24.md), [bk4819/features/dtmf](bk4819/features/dtmf.md), [bk4819/sequences/dtmf](bk4819/sequences/dtmf.md) |
| [C042](#c042) | BK4819 | RSSI to dBm offset | unresolved | [19/REG_67](bk4819/registers/REG_67.md), [29/REG_67](bk4829/registers/REG_67.md), [quirks](quirks.md), [bk4819/features/rssi-noise-glitch](bk4819/features/rssi-noise-glitch.md) |
| [C043](#c043) | BK4819 | AM-fix gain table entry 39 | reference-driver choice | [19/REG_13](bk4819/registers/REG_13.md), [bk4819/features/agc](bk4819/features/agc.md) |
| [C044](#c044) | BK4829 | IF selector register on BK4829 (REG_3D vs REG_1D) | needs bench test | [19/REG_3D](bk4819/registers/REG_3D.md), [19/REG_41](bk4819/registers/REG_41.md), [29/REG_3D](bk4829/registers/REG_3D.md), [29/REG_1D](bk4829/registers/REG_1D.md), [bk4829/diff-vs-bk4819](bk4829/diff-vs-bk4819.md) |
| [C045](#c045) | BK4829 | Squelch state source on K1 (REG_0C<1> vs events) | unresolved | [bk4829/features/squelch](bk4829/features/squelch.md), [bk4829/diff-vs-bk4819](bk4829/diff-vs-bk4819.md), [bk4819/features/squelch](bk4819/features/squelch.md), [29/REG_0C](bk4829/registers/REG_0C.md) |
| [C046](#c046) | BK4829 | AM profile REG_2B | reference-driver choice | [29/REG_2B](bk4829/registers/REG_2B.md), [bk4829/sequences/rx](bk4829/sequences/rx.md), [bk4829/features/filters-bandwidth](bk4829/features/filters-bandwidth.md), [bk4829/diff-vs-bk4819](bk4829/diff-vs-bk4819.md) |
| [C047](#c047) | BK4829 | REG_40 deviation constants | resolved | [29/REG_40](bk4829/registers/REG_40.md), [bk4829/features/fsk](bk4829/features/fsk.md) |
| [C048](#c048) | BK4819, BK4829 | REG_51[13] DCS transmit polarity | resolved | [19/REG_51](bk4819/registers/REG_51.md), [29/REG_51](bk4829/registers/REG_51.md), [bk4819/features/cdcss](bk4819/features/cdcss.md), [bk4819/sequences/cdcss](bk4819/sequences/cdcss.md), [bk4829/diff-vs-bk4819](bk4829/diff-vs-bk4819.md) |
| [C049](#c049) | BK4829 | REG_68 CTCSS scan readout scale | needs bench test | [19/REG_68](bk4819/registers/REG_68.md), [29/REG_68](bk4829/registers/REG_68.md), [29/REG_3B](bk4829/registers/REG_3B.md), [bk4829/features/ctcss](bk4829/features/ctcss.md), [bk4819/features/ctcss](bk4819/features/ctcss.md), [bk4829/diff-vs-bk4819](bk4829/diff-vs-bk4819.md) +2 |
| [C050](#c050) | BK4829 | RAW / BYP receive on BK4829 | unresolved | [bk4829/diff-vs-bk4819](bk4829/diff-vs-bk4819.md), [bk4819/features/modulation](bk4819/features/modulation.md), [29/REG_47](bk4829/registers/REG_47.md), [29/REG_2B](bk4829/registers/REG_2B.md) |
| [C051](#c051) | BK4819 | Bus pin numbers in the 2021 datasheet text | resolved | [common/serial-bus](common/serial-bus.md), [bk4819/pinout](bk4819/pinout.md) |
| [C052](#c052) | BK4819 | REG_1E / REG_1F defaults and the REG_1F VCO comment | reference-driver choice | [19/REG_1E](bk4819/registers/REG_1E.md), [19/REG_1F](bk4819/registers/REG_1F.md), [bk4819/sequences/init](bk4819/sequences/init.md) |
| [C053](#c053) | BK4829 | BK4829 vendor reset values: field table vs full-word default table | unresolved | [29/REG_1F](bk4829/registers/REG_1F.md), [29/REG_2A](bk4829/registers/REG_2A.md), [29/REG_2E](bk4829/registers/REG_2E.md), [29/REG_48](bk4829/registers/REG_48.md), [29/REG_53](bk4829/registers/REG_53.md), [29/REG_5E](bk4829/registers/REG_5E.md) +3 |
| [C054](#c054) | BK4819 | REG_77 low byte default | reference-driver choice | [19/REG_77](bk4819/registers/REG_77.md), [29/REG_77](bk4829/registers/REG_77.md), [bk4819/features/squelch](bk4819/features/squelch.md) |
| [C055](#c055) | BK4829 | ALC disable location (REG_7D<6> vs REG_4B<5>) | reference-driver choice | [19/REG_4B](bk4819/registers/REG_4B.md), [29/REG_7D](bk4829/registers/REG_7D.md), [29/REG_4B](bk4829/registers/REG_4B.md) |
| [C056](#c056) | BK4819 | REG_02 bit labels in the 2020 V3 list | resolved | [19/REG_02](bk4819/registers/REG_02.md) |
| [C057](#c057) | BK4829 | "BK4829 Registers Table is the BK4819 table relabelled" | resolved | [29/README](bk4829/registers/README.md), [bk4829/overview](bk4829/overview.md), [bk4829/diff-vs-bk4819](bk4829/diff-vs-bk4819.md) |
| [C058](#c058) | BK4829 | RT-950 Pro driver (S0096) init tables and REG_47 words | resolved | [29/REG_1C](bk4829/registers/REG_1C.md), [29/REG_2A](bk4829/registers/REG_2A.md), [29/REG_47](bk4829/registers/REG_47.md), [bk4829/sequences/init](bk4829/sequences/init.md) |
| [C059](#c059) | BK4819 | Hermes (S0169) and Ferrite (S0084) internal arithmetic errors | resolved | [29/REG_48](bk4829/registers/REG_48.md), [19/REG_5D](bk4819/registers/REG_5D.md), [19/REG_58](bk4819/registers/REG_58.md) |
| [C060](#c060) | BK4819 | Other incorrect source comments and code behaviour | resolved | [19/REG_0C](bk4819/registers/REG_0C.md), [19/REG_74](bk4819/registers/REG_74.md), [19/REG_75](bk4819/registers/REG_75.md), [19/REG_36](bk4819/registers/REG_36.md), [19/REG_43](bk4819/registers/REG_43.md), [bk4819/features/fsk](bk4819/features/fsk.md) +1 |
| [C061](#c061) | BK4819, BK4829 | Lineage independence corrections (affects MULTI tags) | resolved | [common/serial-bus](common/serial-bus.md), [bk4819/sequences/init](bk4819/sequences/init.md) |
| [C062](#c062) | BK4829 | Scrambler register recipe on RT-950 Pro (S0096) | resolved | [bk4819/features/scrambler](bk4819/features/scrambler.md), [29/REG_31](bk4829/registers/REG_31.md), [29/REG_71](bk4829/registers/REG_71.md), [29/REG_2B](bk4829/registers/REG_2B.md), [29/REG_42](bk4829/registers/REG_42.md) |
| [C063](#c063) | BK4829 | RSSI register on RT-950 Pro (S0096) | resolved | [29/REG_67](bk4829/registers/REG_67.md), [29/REG_0C](bk4829/registers/REG_0C.md) |
| [C064](#c064) | BK4829 | DTMF receive code register on RT-950 Pro (S0096) | resolved | [29/REG_0B](bk4829/registers/REG_0B.md), [29/REG_0D](bk4829/registers/REG_0D.md), [29/REG_0E](bk4829/registers/REG_0E.md), [bk4819/features/dtmf](bk4819/features/dtmf.md) |
| [C065](#c065) | BK4829 | REG_28 / REG_29 meaning on BK4829 | resolved | [29/REG_28](bk4829/registers/REG_28.md), [29/REG_29](bk4829/registers/REG_29.md), [bk4829/features/compander](bk4829/features/compander.md) |
| [C066](#c066) | BK4819, BK4829 | Mic gain field width (REG_7D) | resolved | [19/REG_7D](bk4819/registers/REG_7D.md), [29/REG_7D](bk4829/registers/REG_7D.md) |
| [C067](#c067) | BK4819, BK4829 | DTMF threshold field width (REG_24: bits 12:7 vs 14:7) | unresolved | [19/REG_24](bk4819/registers/REG_24.md), [29/REG_24](bk4829/registers/REG_24.md), [bk4819/features/dtmf](bk4819/features/dtmf.md) |

## Bus and framing

<a id="c001"></a>
### C001: SPI read/write bit polarity claim (RT-950 Pro driver)

Chips: BK4829. Status: **resolved**.

- A: the RT-950 Pro driver comments say write = bit 7 clear, read = bit 7 set, "opposite of BK4819", and that direction is decided by SDA [S0096 src/drivers/bk4829.c#L1-L20] [S0096 src/drivers/bk4829.c#L158-L163].
- B: BK4819 and BK4829 drivers all read with `0x80 | reg` [S0001 driver/bk4819.c#L103] [S0095 v7/board/bk4829.c#L106] [S0005 App/driver/bk4829.c#L238] [S0040] [S0084] [S0147]; the same S0096 helper also sends 0x80 for reads [S0096 src/drivers/bk4829.c#L170-L182]; K10 doc agrees [S0095 docs/pinmap.md#L218-L219].

**Assessment:** B. Read = bit 7 set on both chips; the S0096 comment is wrong and the "SDA decides direction" remark has no support.

**Reference driver follows:** read = register address with bit 7 set, write = bit 7 clear, on both chips.

Affected pages: [common/serial-bus.md](common/serial-bus.md), [bk4829/overview.md](bk4829/overview.md)


## Frequency, bands and clocking

<a id="c002"></a>
### C002: RF coverage (band ranges)

Chips: BK4819, BK4829. Status: **reference-driver choice**.

- A: BK4819 18-660 / 840-1300 MHz [S0455 p.1, p.7-8]; quoted by [S0070 docs/bk4819.md#L159]; the Sunrise page titled "BK4829" repeats it [S0283].
- B: BK4819 2021 datasheet front page 18-620 / 840-1200 MHz, but its RX/TX tables say 840-1240 [S0461 p.2, p.12-13]; "Beken product page" quote [S0132 docs/hardware-evidence.md#L694-L705]. The document is internally inconsistent.
- C: BK4829 18-580 / 760-1160 MHz [S0275 p.4, p.13-14]; enforced by [S0237 docs/bk4829-rf-limits.md].
- D: firmware limits 18-630 / 840-1300 on K5/K1 [S0003 frequencies.c#L22-L28] [S0005 App/frequencies.c#L22-L28] [S0095 v7/board/bk4829.c#L217-L221] (board limits, not chip claims); uvk6-reborn keeps 18-660 / 760-1300 [S0129 src/drivers/bk48x9/bk4829.c#L6-L12].
- Measured: BK4829 MDS -102 dBm at 1000 MHz, -77 at 1160/1200 MHz, nothing at 1225 MHz [S0430].

**Assessment:** BK4829: C (own vendor datasheet, matches the measurement falling off above ~1200 MHz); S0283 is the 2018 BK4819 text under a BK4829 title (body still says BK4819 and 2.6 V). BK4819: A vs B unresolved (B newer; A older and assumed by K5 firmware).

**Reference driver follows:** range limits are driver configuration, not chip enforcement: BK4829 defaults 18-580 / 760-1160 MHz; BK4819 defaults 18-660 / 840-1300 MHz (older, wider; K5 firmware assumption); board layer may narrow.

Affected pages: [common/frequency-synthesis.md](common/frequency-synthesis.md), [bk4819/overview.md](bk4819/overview.md), [bk4829/overview.md](bk4829/overview.md), [bk4819/electrical.md](bk4819/electrical.md), [bk4829/electrical.md](bk4829/electrical.md), [radios.md](radios.md)

<a id="c003"></a>
### C003: Frequency word units on BK4829

Chips: BK4829. Status: **resolved**.

- A: RT-950 Pro driver writes raw Hz into REG_38/39 ("Raw Hz, no scaling") and its app passes Hz [S0096 src/drivers/bk4829.c#L291-L309] [S0096 src/app/vfo.c#L57, L294].
- B: 10 Hz units [S0463 p.28] [S0486 p.21] [S0046 (stock K1)] [S0084] [S0095] [S0147]; another RT-950 app divides by 10 [S0214 source/custom/voice_rx.cpp#L305-L310].

**Assessment:** B. The S0096 comment/app is a bug or untested.

**Reference driver follows:** REG_38/39 carry the frequency in 10 Hz units.

Affected pages: [bk4829/sequences/set-frequency.md](bk4829/sequences/set-frequency.md), [common/frequency-synthesis.md](common/frequency-synthesis.md), [bk4829/registers/REG_38.md](bk4829/registers/REG_38.md), [bk4829/registers/REG_39.md](bk4829/registers/REG_39.md)

<a id="c004"></a>
### C004: Band-pass constant for a 38.4 MHz crystal (0x261C vs 0x271C)

Chips: BK4819, BK4829. Status: **unresolved**.

- A: 0x261C in the Beken reference [S0086 src/bk_driver.c#L589] and fagci K1 (written to REG_1D) [S0076 src/driver/bk4829.c#L316].
- B: 0x271C in the C62 stock reconstruction [S0211 reconstructed/radio/bk4819.c#L142].

**Assessment:** Single-digit difference, probably a transcription error in B; A has two sources.

**Reference driver follows:** 0x261C (A).

Affected pages: [bk4819/registers/REG_3C.md](bk4819/registers/REG_3C.md), [bk4819/registers/REG_41.md](bk4819/registers/REG_41.md), [bk4829/registers/REG_3C.md](bk4829/registers/REG_3C.md), [common/frequency-synthesis.md](common/frequency-synthesis.md)

<a id="c005"></a>
### C005: REG_3E value

Chips: BK4819, BK4829. Status: **reference-driver choice**.

- Vendor default 0x8E6A [S0466 p.26]; firmware 0xA037 (K5 family, stock RT-470X) [S0001 driver/bk4819.c#L64]; Beken reference code 0xAAAA with comment "415~650M" [S0086 src/bk_driver.c#L64]; Beken STM32 demo 0xA037, "must be changed for V3 chip" [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L307].

**Assessment:** A board/VCO-range choice (formula VCO max / 96 / 640); 0xA037 is what working radios use.

**Reference driver follows:** 0xA037 as the default init value, configurable.

Affected pages: [bk4819/registers/REG_3E.md](bk4819/registers/REG_3E.md), [bk4829/registers/REG_3E.md](bk4829/registers/REG_3E.md)


## Electrical

<a id="c006"></a>
### C006: Supply voltage

Chips: BK4819, BK4829. Status: **resolved**.

- A: 2.6-3.6 V [S0455 p.1, p.6]; also [S0283].
- B: 3.0-3.6 V [S0461 p.2, p.11] [S0275 p.4, p.12]; S0461 p.11 keeps the footnote "QFN4x4 24pin VDD 2.6-3.6V".

**Assessment:** 3.0-3.6 V for design (newer documents, BK4829); radios run 3.3 V so practice does not distinguish.

**Reference driver follows:** document 3.0-3.6 V; informational only.

Affected pages: [bk4819/electrical.md](bk4819/electrical.md), [bk4829/electrical.md](bk4829/electrical.md), [bk4819/overview.md](bk4819/overview.md), [bk4819/pinout.md](bk4819/pinout.md), [common/power-and-reset.md](common/power-and-reset.md)

<a id="c007"></a>
### C007: TX output power range

Chips: BK4819, BK4829. Status: **unresolved**.

- A: -24 to +7 dBm [S0455 p.3, p.8]; supported by the TRM PA table (-24.3 to +7.26) [S0463 p.29].
- B: -5 to +8 dBm [S0461 p.7, p.13] [S0275 p.8, p.14].

**Assessment:** Newer documents state a narrower, higher range; the TRM grid (BK4819, 2022) matches the older. Unresolved.

**Reference driver follows:** uses the TRM gain grid (A) for the power table; documents both ranges.

Affected pages: [bk4819/electrical.md](bk4819/electrical.md), [bk4819/overview.md](bk4819/overview.md), [bk4819/features/tx-power.md](bk4819/features/tx-power.md), [bk4819/registers/REG_36.md](bk4819/registers/REG_36.md)

<a id="c008"></a>
### C008: Power-down current

Chips: BK4819, BK4829. Status: **resolved**.

- BK4819 200 uA [S0455 p.7] vs 300 uA [S0461 p.12]; TRM/app note say 200-300 uA [S0463 p.23] [S0027 p.19]; BK4829 30 uA [S0275 p.12].

**Assessment:** Different revisions and chips; keep all values.

**Reference driver follows:** informational only.

Affected pages: [bk4819/electrical.md](bk4819/electrical.md), [bk4829/electrical.md](bk4829/electrical.md)

<a id="c009"></a>
### C009: LNA input DC-block capacitor C1 (4.7 pF vs 100 pF)

Chips: BK4819, BK4829. Status: **resolved**.

- A: 4.7 pF [S0455 p.4].
- B: 100 pF [S0461 p.8] [S0275 p.9].

**Assessment:** Board-level; later documents say 100 pF.

**Reference driver follows:** documents 100 pF (newer, both chips); informational only.

Affected pages: [bk4819/electrical.md](bk4819/electrical.md), [bk4819/overview.md](bk4819/overview.md), [bk4829/electrical.md](bk4829/electrical.md)


## GPIO numbering and board mapping

<a id="c010"></a>
### C010: GPIO numbering (pin to GPIOn label and register bits)

Chips: BK4819, BK4829. Status: **resolved**.

- A (legacy): pin 28 = GPIO0 ... pin 32 = GPIO4, pin 1 = GPIO5, pin 2 = GPIO6 in the 2018 datasheet [S0455 p.10-11], the 2021 V3 register list [S0471 p.3-4, p.7-8], schematics [S0523 p.1] [S0524 p.1] [S0032] [S0531]; REG_33 value bit = 0x40 >> n in stock/K5 firmware [S0001 driver/bk4819.c#L200-L209] [S0086 src/bk4819_ll.c#L487-L498] [S0040 bk4819/src/registers.rs#L402-L465] [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L164-L274] [S0211 stock-firmware-report.md#L177-L180].
- B (reversed): pin 28 = GPIO6 ... pin 32 = GPIO2, pin 1 = GPIO1, pin 2 = GPIO0 in the 2021 datasheet [S0461 p.15-16], TRM [S0463 p.42], V1.1 table [S0466 p.5, p.10-12], BK4829 datasheet and table [S0275 p.16-17] [S0486 p.16-19], app note [S0027 p.27-28]; the V1.1/TRM labels also number REG_34<3:0> = GPIO0 .. REG_35<3:0> = GPIO4 [S0463 p.33-35]. The 2020 V3 list has a third arrangement for REG_34/35 [S0454 p.4-5].
- Same issue on REG_51[14] (CDCSS input pin): "GPIO0" [S0466 p.19] [S0463 p.13] [S0486 p.28 "GPIO0 (PIN2)"] vs "GPIO6 (PIN2)" [S0027 p.8] [S0482 p.7] [S0471 p.11] and K5 constants [S0001 driver/bk4819-regs.h#L307-L332].

**Assessment:** Not a real conflict: legacy_n = 6 - doc_n; the pin-to-bit mapping is identical in every vendor table and in stock firmware (pin 28 = REG_33 bits 14/6, pin 2 = bits 8/0). Only labels differ. REG_51[14] is the same bit and the same pin (PIN2) under both names.

**Reference driver follows:** pin number + REG_33/34/35 bit position (pin 28 first); pages state both labels. Pin 28 = REG_33 bit 14 (out disable) / bit 6 (level); REG_35<11:8> = pin 28 ... REG_34<3:0> = pin 2.

Affected pages: [bk4819/pinout.md](bk4819/pinout.md), [bk4829/pinout.md](bk4829/pinout.md), [bk4819/features/interrupts-and-gpio.md](bk4819/features/interrupts-and-gpio.md), [bk4819/registers/REG_0A.md](bk4819/registers/REG_0A.md), [bk4819/registers/REG_33.md](bk4819/registers/REG_33.md), [bk4819/registers/REG_34.md](bk4819/registers/REG_34.md), [bk4819/registers/REG_35.md](bk4819/registers/REG_35.md), [bk4819/registers/REG_51.md](bk4819/registers/REG_51.md), [bk4829/registers/REG_0A.md](bk4829/registers/REG_0A.md), [bk4829/registers/REG_33.md](bk4829/registers/REG_33.md), [bk4829/registers/REG_34.md](bk4829/registers/REG_34.md), [bk4829/registers/REG_35.md](bk4829/registers/REG_35.md), [bk4829/registers/REG_51.md](bk4829/registers/REG_51.md), [common/hardware-integration.md](common/hardware-integration.md)

<a id="c011"></a>
### C011: LED colours on pin 1 / pin 2 (K5 and K1)

Chips: BK4819. Status: **unresolved**.

- A: pin 1 (legacy GPIO5) = red, pin 2 (GPIO6) = green [S0001 driver/bk4819-regs.h#L102-L103] (also [S0003] [S0004] [S0546 platform/drivers/baseband/BK4819.h#L488-L489]).
- B: pin 1 = green (D15 via Q12), pin 2 = red (D16 via Q13) in the K5 KiCad redraw [S0032] [S0531]; K1 reference firmware swaps the names [S0005 App/driver/bk4819-regs.h#L142-L143]; a K1 owner reported inverted colours [S0129 docs/hardware-uvk1.md#L62].

**Assessment:** Unresolved. The redraw comes from hand tracing (Rev 0.9, errata exist); A comes from stock disassembly; colours are probably board-specific.

**Reference driver follows:** exposes the roles as "pin 1" / "pin 2"; the board layer assigns colours.

Affected pages: [quirks.md](quirks.md), [radios.md](radios.md), [common/hardware-integration.md](common/hardware-integration.md)

<a id="c012"></a>
### C012: REG_33 / REG_35 initial state

Chips: BK4819. Status: **unresolved**.

- A: DualTachyon lineage writes REG_33 = 0x9000 and does not write REG_35 [S0001 driver/bk4819.c#L65-L66].
- B: stock UV-K5 decompile writes REG_33 = 0x8000, then REG_35 = 0x0001 [S0086 src/bk4819_ll.c#L113-L116].

**Assessment:** Possibly different stock versions; only pin 30 (GPIO2 legacy) differs.

**Reference driver follows:** initial GPIO state is a board parameter; default REG_33 = 0x9000 (lineage), alternative documented.

Affected pages: [bk4819/registers/REG_33.md](bk4819/registers/REG_33.md), [bk4819/registers/REG_35.md](bk4819/registers/REG_35.md), [bk4819/sequences/init.md](bk4819/sequences/init.md)

<a id="c013"></a>
### C013: Talkpod A36 MCU and RT-950 Pro RF-select polarity

Chips: BK4819. Status: **unresolved**.

- A36: AT32F421C8T7 with PA2/PA3/PC13 [S0195 docs/hardware.md#L11, #L83] vs GD32F3x0 project files and GD SDK API, same pins [S0108 Core/Inc/gpio.h#L34-L38, gd32f3x0.cfg]. Possibly different revisions (A36plus vs A36SE).
- RT-950 Pro path selects: active-low [S0096 include/rt950_pinmap.h#L259-L280] vs active-high [S0084 firmware/src/board.rs#L8-L11]; both claim binary verification; pin numbers agree.

**Assessment:** Board-level facts outside the chip; both unresolved.

**Reference driver follows:** not chip behaviour; board layer parameter (polarity configurable).

Affected pages: [radios.md](radios.md), [common/hardware-integration.md](common/hardware-integration.md)


## Registers (by address)

<a id="c014"></a>
### C014: REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost)

Chips: BK4819, BK4829. Status: **needs bench test**.

- A: bit 2 ("Squelch Lost") means squelch opened, bit 3 ("Found") means closed [S0095 v7/board/bk4829.c#L72] [S0170 src/drivers/src/bk4829.rs#L473-L478] [S0533 sim/renode/PY32_BK4819.cs#L415-L416]; DualTachyon app uses bit 2 as signal present and bit 4 to start TX [S0001 app/app.c#L545-L568]. CTCSS found = bit 7, CDCSS found = bit 9 [S0170 src/drivers/src/bk4829.rs#L481-L493] [S0084 drivers/bk4829/src/lib.rs#L107-L110].
- B: vendor names bit 3 squelch found, 2 lost, 7 CTCSS found, 6 lost, 9 CDCSS found, 8 lost [S0486 p.3-4] [S0463 p.26, p.30-32]; [S0084 drivers/bk4829/src/lib.rs#L113-L114] names bit 3 SQ_OPEN; [S0095 v7/board/bk4829.c#L72-L73] has CTCSS found = bit 6, lost = bit 7, DCS found = bit 8, lost = bit 9 (swapped against vendor names).

**Assessment:** Squelch: three independent implementations agree that vendor "lost" (noise lost) = squelch open. CTCSS/DCS: S0095 contradicts the vendor names, S0170 and S0084; bench test needed. For state, REG_0C<1>/<2> is preferable to events.

**Reference driver follows:** squelch: bit 2 = open, bit 3 = closed (MULTI); CTCSS/CDCSS: vendor names (bit 7 / 9 = found); event bits are exposed as raw names, state read through REG_0C.

Affected pages: [bk4819/registers/REG_02.md](bk4819/registers/REG_02.md), [bk4819/registers/REG_0C.md](bk4819/registers/REG_0C.md), [bk4819/registers/REG_3F.md](bk4819/registers/REG_3F.md), [bk4829/registers/REG_02.md](bk4829/registers/REG_02.md), [bk4829/registers/REG_0C.md](bk4829/registers/REG_0C.md), [bk4819/features/squelch.md](bk4819/features/squelch.md), [bk4829/features/squelch.md](bk4829/features/squelch.md), [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md)

<a id="c015"></a>
### C015: REG_07 slot for the CDCSS 134.4 Hz baud word

Chips: BK4819, BK4829. Status: **unresolved**.

- A: vendor: mode 2 (`REG_07[15:13] = 2`) is the CDCSS baud word [S0466 p.4-5] [S0463 p.13] [S0486 p.4-5]; older text: mode 0 is "CTC1 or CDCSS 134.4Hz" [S0027 p.9].
- B: DualTachyon, Beken reference, K1 and many others write 0x0AD7 with mode 0 [S0001 driver/bk4819.c#L211-L239] [S0086 src/bk_driver.c#L153] [S0005 App/driver/bk4829.c#L524] [S0046 openocd/fw_annotated.c#L19540] [S0084 drivers/bk4829/src/lib.rs#L526] [S0095 v7/board/bk4829.c#L602]; RT-470X stock writes 0x0AD7 and 0x2AD7 (mode 1) [S0070 docs/bk4819-regwrites.md#L19-L25]; nicFW writes 0x2775 (mode 1) [S0235 nicfw/bk4819/subtone.c#L62]; nicAI950 writes 0x4000 | word (mode 2) [S0147 Source/radio.c#L304].

**Assessment:** Mode 0 works in many shipping firmwares (hardware evidence outweighs the vendor text); whether mode 2 is required is unresolved.

**Reference driver follows:** writes 0x0AD7 with mode 0 for CDCSS (and CDCSS enable via REG_51), per measured stock behaviour.

Affected pages: [bk4819/registers/REG_07.md](bk4819/registers/REG_07.md), [bk4829/registers/REG_07.md](bk4829/registers/REG_07.md), [bk4819/features/cdcss.md](bk4819/features/cdcss.md), [bk4819/sequences/cdcss.md](bk4819/sequences/cdcss.md)

<a id="c016"></a>
### C016: 55 Hz tail words (REG_07 detect, TX tail, CTC2 coexistence)

Chips: BK4819, BK4829. Status: **reference-driver choice**.

- Detect: 0x2000 | 462 (rounded 25391/55) [S0001 driver/bk4819.c#L268-L272] [S0086 src/bk_driver.c#L143-L147]; 0x21CE (462) in K1 stock [S0046 openocd/fw_annotated.c#L19630] and K10 Pro [S0095 v7/board/bk4829.c#L593]; 0x21CD (461) quoted for RT-950 Pro stock [S0084 drivers/bk4829/src/lib.rs#L531-L534] (its code computes 25391/55 = 461 by integer division).
- TX tail word: 0x046F on BK4819 stock-derived sources and the vendor driver vs 0x0471 on a BK4829 stock capture [S0001 driver/bk4819.c#L708-L727] [S0084 drivers/bk4829/src/tx.rs#L140-L151].
- Coexistence: DualTachyon programs CTC1 and CTC2 (REG_07 written twice with different mode bits) [S0001 radio.c#L557-L558]; Ferrite's comment implies the CTC detector "finds the 55 Hz tail instead" after the CTC2 write on BK4829 [S0084 drivers/bk4829/src/lib.rs#L505-L506].

**Assessment:** Both detect words are within detector tolerance (0.2 %); the TX tail words differ by one LSB. Coexistence behaviour on BK4829 is unverified.

**Reference driver follows:** detect word 462 (K1 stock, K10 Pro, vendor example); TX tail 0x046F on BK4819 and 0x0471 on BK4829 (stock capture); CTC1/CTC2 coexistence documented as unverified on BK4829.

Affected pages: [bk4819/registers/REG_07.md](bk4819/registers/REG_07.md), [bk4829/registers/REG_07.md](bk4829/registers/REG_07.md), [bk4819/features/ctcss.md](bk4819/features/ctcss.md), [bk4829/features/ctcss.md](bk4829/features/ctcss.md), [bk4819/sequences/ctcss.md](bk4819/sequences/ctcss.md), [bk4829/sequences/ctcss.md](bk4829/sequences/ctcss.md)

<a id="c017"></a>
### C017: REG_0B[4] FSK CRC indicator polarity

Chips: BK4819, BK4829. Status: **unresolved**.

- A: vendor 1 = CRC pass [S0466 p.6] [S0486 p.7]; vendor RX demo accepts when set [S0086 src/bk_fsk.c#L162-L170]; RT-890 OEFW accepts when 1 [S0225 radio/data.c#L98-L108].
- B: stock-derived AirCopy accepts when bit 4 = 0, comment says the document is opposite [S0001 app/aircopy.c#L68-L71] [S0002 app/aircopy.c#L423-L437]; tsujamin fork has the same remark [tsujamin uv-k5-firmware app/aircopy.c#L68-L72, .cache/forks/tsujamin__uv-k5-firmware].

**Assessment:** Possibly depends on the CRC option bits in REG_5C and the frame layout (stock AirCopy also carries a software CRC).

**Reference driver follows:** the driver exposes the raw bit; the vendor polarity is documented as the default and the K5 AirCopy polarity as an option.

Affected pages: [bk4819/registers/REG_0B.md](bk4819/registers/REG_0B.md), [bk4819/registers/REG_5C.md](bk4819/registers/REG_5C.md), [bk4829/registers/REG_0B.md](bk4829/registers/REG_0B.md), [bk4819/features/fsk.md](bk4819/features/fsk.md), [bk4819/sequences/fsk.md](bk4819/sequences/fsk.md), [bk4829/features/fsk.md](bk4829/features/fsk.md)

<a id="c018"></a>
### C018: LNA short gain steps (REG_10..REG_14 bits 9:8)

Chips: BK4819, BK4829. Status: **reference-driver choice**.

- A: 11 = 0 dB, 10 = -11, 01 = -16, 00 = -19 [S0466 p.6]; the hawk5 manual gain table (all 31 entries equal the vendor-scale sum) [S0075 src/driver/bk4819.c#L37-L72].
- B: 0, -19, -24, -28 dB ("read from spectrum", "corrected'ish") [S0003 driver/bk4819.c#L270-L305] [S0003 am_fix.c#L81-L92]; carried by [S0004] [S0235] [S0201]; an older guess -24/-30/-33 dB.
- Evidence: the ARDF fork's 17 measured gain steps fit the vendor scale far better (sum of absolute errors 31 dB vs 102 dB) [S0109 firmware-v1/app/ardf.c#L68-L85].

**Assessment:** Vendor scale (A) fits the only independent measurement; unresolved until a bench measurement.

**Reference driver follows:** vendor scale (A); the table is a configuration constant.

Affected pages: [bk4819/registers/REG_10.md](bk4819/registers/REG_10.md), [bk4819/registers/REG_11.md](bk4819/registers/REG_11.md), [bk4819/registers/REG_12.md](bk4819/registers/REG_12.md), [bk4819/registers/REG_13.md](bk4819/registers/REG_13.md), [bk4819/registers/REG_14.md](bk4819/registers/REG_14.md), [bk4829/registers/REG_10.md](bk4829/registers/REG_10.md), [bk4829/registers/REG_11.md](bk4829/registers/REG_11.md), [bk4829/registers/REG_12.md](bk4829/registers/REG_12.md), [bk4829/registers/REG_13.md](bk4829/registers/REG_13.md), [bk4829/registers/REG_14.md](bk4829/registers/REG_14.md), [bk4819/features/agc.md](bk4819/features/agc.md)

<a id="c019"></a>
### C019: REG_19 MIC AGC at init

Chips: BK4819. Status: **reference-driver choice**.

- A: vendor reset 0x9041 (AGC off) [S0466 p.25]; stock RT-470X, Talkpod and TD-H3 do not write it [S0070 docs/bk4819.md#L91] [S0125 fw/bk4819.c#L157].
- B: DualTachyon lineage writes 0x1041 (AGC on) [S0001 driver/bk4819.c#L44]; the stock K5 decompile writes a literal inferred as 0x1041 [S0086 src/bk4819_ll.c#L92-L096]. The TRM says to disable it for DMR use.

**Assessment:** Per-radio stock behaviour; both work.

**Reference driver follows:** leaves the vendor reset (AGC off) by default; 0x1041 is a documented option.

Affected pages: [bk4819/registers/REG_19.md](bk4819/registers/REG_19.md), [bk4819/features/audio-tx.md](bk4819/features/audio-tx.md), [bk4819/sequences/init.md](bk4819/sequences/init.md)

<a id="c020"></a>
### C020: AGC "mode 1" register table

Chips: BK4819. Status: **reference-driver choice**.

- A: DualTachyon / Beken reference: REG_14 = 0x0018, REG_12 = 0x037C, REG_11 = 0x027B, REG_10 = 0x007A [S0001 driver/bk4819.c#L184-L190] [S0086 src/bk_driver.c#L83-L91].
- B: C62 stock: 0x0258 / 0x0B7C / 0x035B / 0x031A [S0211 reconstructed/radio/bk4819.c#L109-L113].

**Assessment:** Different per-radio stock tables; both end with REG_20 = 0x8DEF.

**Reference driver follows:** A (two independent sources: lineage and Beken reference).

Affected pages: [bk4819/registers/REG_10.md](bk4819/registers/REG_10.md), [bk4819/registers/REG_11.md](bk4819/registers/REG_11.md), [bk4819/registers/REG_12.md](bk4819/registers/REG_12.md), [bk4819/registers/REG_14.md](bk4819/registers/REG_14.md), [bk4819/features/agc.md](bk4819/features/agc.md), [bk4819/sequences/agc.md](bk4819/sequences/agc.md)

<a id="c021"></a>
### C021: REG_30 bit 8 meaning

Chips: BK4819. Status: **resolved**.

- A: 2020 V3 list and 2021 app note: bit 8 "DISC mode disable" (1 = disable) [S0454 p.4] [S0027 p.20]; V1.1 and TRM omit it [S0466 p.9-10] [S0463 p.25].
- B: DualTachyon names it ENABLE_DISC_MODE and writes 1 in all normal modes [S0001 driver/bk4819-regs.h#L195-L222]; Beken reference RF_Rxon_Disc clears it for baseband RX [S0086 src/bk_driver.c#L408-L418].

**Assessment:** A names it correctly; both write 1 for normal modes (0xBFF1, 0xC1FE), only the name differs.

**Reference driver follows:** the numeric words (bit 8 = 1 in normal RX/TX); name per the application note.

Affected pages: [bk4819/registers/REG_30.md](bk4819/registers/REG_30.md), [bk4819/sequences/rx.md](bk4819/sequences/rx.md), [bk4819/features/modulation.md](bk4819/features/modulation.md)

<a id="c022"></a>
### C022: REG_32 undocumented base bits

Chips: BK4819. Status: **unresolved**.

- 0x0244 (DualTachyon, Beken, RT-470X), 0x0000 (RT-890 stop), 0x0B00 (RT-890 start), 0x4000 (nicFW) [S0001 driver/bk4819.c#L783-L788] [S0225 driver/bk4819.c#L603-L612] [S0235 nicfw/scan/scan.c#L355-L356].

**Assessment:** Undocumented bits appear irrelevant to the counter.

**Reference driver follows:** 0x0244.

Affected pages: [bk4819/registers/REG_32.md](bk4819/registers/REG_32.md), [bk4819/features/spectrum-scan.md](bk4819/features/spectrum-scan.md)

<a id="c023"></a>
### C023: TX low-pass LPF2 (REG_43<8:6>) selection

Chips: BK4819, BK4829. Status: **unresolved**.

- Vendor: 3 kHz for 25 kHz spacing, 2.5 kHz for 12.5 kHz [S0463 p.39]; stock words 0x3028 (code 0) and 0x4048 (code 1) [S0001 driver/bk4819.c#L292-L298]; OneOfEleven uses 4 (4.5 kHz) wide and 6 (4.0 kHz) narrow [S0002 driver/bk4819.c#L457-L553]; egzumer 6 wide, 0 narrow [S0003 driver/bk4819.c#L561-L663]; Ferrite on BK4829 writes 0x3028 wide but 0x4008 narrow (REG_43<8:6> = 000 instead of stock 001, i.e. 0x4048) [S0084 drivers/bk4829/src/lib.rs#L408-L410].

**Assessment:** Affects TX audio bandwidth; unresolved.

**Reference driver follows:** vendor mapping, exposed as a parameter; lineage values listed as alternatives.

Affected pages: [bk4819/registers/REG_43.md](bk4819/registers/REG_43.md), [bk4829/registers/REG_43.md](bk4829/registers/REG_43.md), [bk4819/features/audio-tx.md](bk4819/features/audio-tx.md), [bk4819/features/filters-bandwidth.md](bk4819/features/filters-bandwidth.md)

<a id="c024"></a>
### C024: AF response coefficients: 0 dB baseline (REG_44/45, REG_54/55)

Chips: BK4819. Status: **unresolved**.

- Reset 0x9009/0x31A9 [S0466 p.17]; Beken demo "default" 0x8BE3/0x352D [S0086 src/bk_driver.c#L471-L473] [S0225 driver/bk4819.c#L254-L262]; stock RT-470X init 0x8F88/0x3201 [S0070 docs/core-reference.md#L262-L263]; K5 comment table treats 0x9009 as 0 dB and 0x91C1 as -1 dB [S0002 functions.c#L324-L342] while the demo has -1 dB = 0x8DDE/0x335A.

**Assessment:** Two self-consistent baselines; unresolved which is physically flat.

**Reference driver follows:** writes the vendor reset pair for flat; the demo table only if dB adjustment is needed.

Affected pages: [bk4819/registers/REG_44.md](bk4819/registers/REG_44.md), [bk4819/registers/REG_45.md](bk4819/registers/REG_45.md), [bk4819/registers/REG_54.md](bk4819/registers/REG_54.md), [bk4819/registers/REG_55.md](bk4819/registers/REG_55.md), [bk4819/features/audio-rx.md](bk4819/features/audio-rx.md), [bk4819/features/audio-tx.md](bk4819/features/audio-tx.md)

<a id="c025"></a>
### C025: REG_47 AF route 4 / 5 labels

Chips: BK4819, BK4829. Status: **unresolved**.

- Route 4 = RAW / baseband1 [S0003 driver/bk4819.h#L31] [S0075 src/driver/bk4819.h#L27]; route 4 = LSB, route 5 = USB [S0268 driver/bk4819.c#L106-L121]; hawk5 uses route 5 for both LSB and USB [S0075 src/driver/bk4819.c#L25-L30].

**Assessment:** Unresolved.

**Reference driver follows:** exposes routes as raw numbers.

Affected pages: [bk4819/registers/REG_47.md](bk4819/registers/REG_47.md), [bk4829/registers/REG_47.md](bk4829/registers/REG_47.md), [bk4819/features/modulation.md](bk4819/features/modulation.md)

<a id="c026"></a>
### C026: REG_4E squelch delay field layout (and the vendor "0b111" default)

Chips: BK4829. Status: **resolved**.

- A: BK4819 <13:11> open delay, <10:9> close delay [S0466 p.18]; K1 code comments use it [S0005 App/driver/bk4829.c#L807-L815]; the RT-470X BK4819 firmware writes the same layout (open delay <13:11>, 0-7; close <10:9>, 0-3) [S0248 src/driver/bk4819.c#L405-L418]; the vendor lists the 2-bit close field's reset as "0b111", impossible for 2 bits, while reset word 0x6F08 gives 11 [S0466 p.26].
- B: BK4829 <15:12> open, <11:8> close for the same reset word [S0486 p.27]; Ferrite and kern follow it [S0084 drivers/bk4829/src/lib.rs#L448-L453] [S0170 src/drivers/src/bk4829.rs#L446-L449]. Ferrite's manual SQL-17 (bits 13:11, stock 7) contradicts its later SQL-17.1 (REG_4E[15:12], 3) [S0083 manual/12-squelch.md#L68-L69].

**Assessment:** Chip difference, not an error; fixed K5/K1 write 0x6F00 + glitch so no behavioural conflict. SQL-17.1 is the later correction.

**Reference driver follows:** BK4819: A with a 2-bit close field; BK4829: B.

Affected pages: [bk4819/registers/REG_4E.md](bk4819/registers/REG_4E.md), [bk4829/registers/REG_4E.md](bk4829/registers/REG_4E.md), [bk4819/features/squelch.md](bk4819/features/squelch.md), [bk4829/features/squelch.md](bk4829/features/squelch.md)

<a id="c027"></a>
### C027: REG_4D / REG_4E glitch thresholds reversed in the vendor demo

Chips: BK4819. Status: **resolved**.

- Demo writes TH_GLITCH_SQ_IN (open, 0x04) to REG_4D and TH_GLITCH_SQ_OUT (close, 0x16) to REG_4E [S0086 src/bk_driver.c#L36-L37]; the vendor table says REG_4D = close, REG_4E = open [S0466 p.18].

**Assessment:** Table is consistent with the defaults (close 0x20 > open 0x08); demo is reversed.

**Reference driver follows:** the vendor table.

Affected pages: [bk4819/registers/REG_4D.md](bk4819/registers/REG_4D.md), [bk4819/registers/REG_4E.md](bk4819/registers/REG_4E.md), [bk4819/features/squelch.md](bk4819/features/squelch.md), [bk4819/features/rssi-noise-glitch.md](bk4819/features/rssi-noise-glitch.md)

<a id="c028"></a>
### C028: REG_58 <7:6> FSK enable field

Chips: BK4819, BK4829. Status: **resolved**.

- Absent in [S0454 p.9]; "11 = FSK enable, 00 disable" [S0466 p.20] [S0463 p.17]; "it must be set 11" [S0471 p.12]; every firmware FSK write has 11 [S0001 driver/bk4819.c#L499, #L914].

**Assessment:** Consistent in practice.

**Reference driver follows:** set 11 together with bit 0 (S0471).

Affected pages: [bk4819/registers/REG_58.md](bk4819/registers/REG_58.md), [bk4829/registers/REG_58.md](bk4829/registers/REG_58.md), [bk4819/features/fsk.md](bk4819/features/fsk.md)

<a id="c029"></a>
### C029: FSK RX mode code for FFSK 1.2k/1.8k and APRS

Chips: BK4819, BK4829. Status: **unresolved**.

- Vendor RX mode 111 [S0466 p.20]; stock/K5 0x37C3 uses 101 [S0001 driver/bk4819.c#L914] [S0225 driver/bk4819.c#L429] [S0070 docs/bk4819-regwrites.md#L213]; MDC1200 driver uses 111 [S0128 driver/bk4819.c#L2279].
- APRS: REG_58 = 0x33C3 (RX mode 4, BW 1) [S0154 src/aprs.c#L44] vs Hermes mode 7 (BW 1) [S0051 app/aprs_minimal.c#L381-L387]; both claim on-air results.

**Assessment:** Both seem to work; what RX mode 101 means is unresolved.

**Reference driver follows:** stock word 0x37C3 (101) for FFSK (multiple stock firmwares); mode is a parameter.

Affected pages: [bk4819/registers/REG_58.md](bk4819/registers/REG_58.md), [bk4819/features/fsk.md](bk4819/features/fsk.md), [bk4819/sequences/fsk.md](bk4819/sequences/fsk.md)

<a id="c030"></a>
### C030: REG_5D length convention (N or N-1)

Chips: BK4819, BK4829. Status: **resolved**.

- A: field = bytes - 1 ("0xF means 16 bytes") [S0466 p.21] [S0086 src/bk_fsk.c#L27] [S0001 driver/bk4819.c#L495-L503] [S0084 drivers/bk4829/src/lib.rs#L588-L598]; stock comment "13 bytes" for 0x0D00 contradicts this, vendor rule gives 14 bytes, matching the 7-word roger table [S0001 driver/bk4819.c#L918].
- B: count written as is (tsujamin, Hermes docs, messenger firmware) [S0541 driver/bk4819.c#L1104-L1108] [S0169 src/docs/content/docs/rfc/physical/04-bk4819-registers.mdx] [S0539 app/messenger.c#L569-L760].

- C (BK4829 MDC TX, ApeX): the stock roger burst uses 0x0D00 for a 14-byte table [S0142 App/driver/bk4829.c#L1843] (A), but the MDC bursts write the raw FIFO byte count (0x1A00 for 26 bytes, 0x2E00 for 46 bytes) and the author reports the minus-one / preamble-stripped values (0x1400, 0x2800) gave no audible burst on hardware [S0142 App/driver/mdc.c#L33-L36] [S0142 App/driver/mdc.c#L313-L327]. Same firmware, so one lineage.

**Assessment:** A (vendor plus working stock AirCopy). B sources are unverified; messenger uses N for TX and N+2 for RX, possibly working around an off-by-one. C is unresolved for BK4829 MDC TX: its FIFO holds the preamble inside the data and TX-done is not polled, so the field may act as an upper bound or a one-count difference may be inaudible; a raw capture is needed.

**Reference driver follows:** N - 1.

Affected pages: [bk4819/registers/REG_5D.md](bk4819/registers/REG_5D.md), [bk4829/registers/REG_5D.md](bk4829/registers/REG_5D.md), [bk4819/features/fsk.md](bk4819/features/fsk.md), [bk4819/sequences/fsk.md](bk4819/sequences/fsk.md)

<a id="c031"></a>
### C031: REG_61 SNR byte

Chips: BK4819, BK4829. Status: **unresolved**.

- Low byte <7:0> [S0075 src/driver/bk4819.c#L1095] [S0170 src/drivers/src/bk4829.rs#L544-L545]; high byte <15:8> [S0042 app/spectrum.c#L933] [S0078 src/driver/bk4819.hpp#L182] [S0249 docs/k6-fd6818-audio.md#L48]. Undocumented by Beken.

**Assessment:** Unresolved.

**Reference driver follows:** exposes the raw register; no SNR scaling claimed.

Affected pages: [bk4819/registers/REG_61.md](bk4819/registers/REG_61.md), [bk4829/registers/REG_61.md](bk4829/registers/REG_61.md), [bk4819/features/rssi-noise-glitch.md](bk4819/features/rssi-noise-glitch.md)

<a id="c032"></a>
### C032: REG_62 byte assignment

Chips: BK4819, BK4829. Status: **unresolved**.

- <15:8> AGC RSSI / <7:0> LNA peak [S0002 driver/bk4819.c#L383-L390] [S0075 src/driver/bk4819.c#L1063-L1066]; swapped [S0170 src/drivers/src/bk4829.rs#L593-L600]; BK4829 table <14:8> signal strength after RxADC [S0486 p.33]. S0002 also writes the register.

**Assessment:** Unresolved.

**Reference driver follows:** exposes the raw register; K5-fork assignment documented as variant A.

Affected pages: [bk4819/registers/REG_62.md](bk4819/registers/REG_62.md), [bk4829/registers/REG_62.md](bk4829/registers/REG_62.md), [bk4819/features/rssi-noise-glitch.md](bk4819/features/rssi-noise-glitch.md)

<a id="c033"></a>
### C033: REG_6D AFC read-back scale

Chips: BK4819, BK4829. Status: **unresolved**.

- x 10/3 Hz [S0075 src/driver/bk4819.c#L1089-L1093] [S0100 driver/bk4819.c#L208-L212]; x 1000/291 [S0100 ui/main.c#L190]; x 50/11 (wide) or x 25/11 [S0042 driver/bk4819.c#L794-L801]; x 5/6 on BK4829 [S0076 src/driver/bk4829.c#L1256].

**Assessment:** Bandwidth dependence is plausible; unresolved.

**Reference driver follows:** returns the raw signed value; scale is configurable with 10/3 Hz per count as the documented default.

Affected pages: [bk4819/registers/REG_6D.md](bk4819/registers/REG_6D.md), [bk4829/registers/REG_6D.md](bk4829/registers/REG_6D.md), [bk4819/features/afc.md](bk4819/features/afc.md)

<a id="c034"></a>
### C034: REG_6F width

Chips: BK4819, BK4829. Status: **reference-driver choice**.

- 7 bits [S0466 p.22] [S0170 src/drivers/src/bk4829.rs#L605]; 8 bits <7:0> on BK4829 [S0486 p.35]; 6-bit mask in firmware [S0003 driver/bk4819.c#L1474] [S0075 src/driver/bk4819.c#L1082]; 5:0 (0..63) in the K5V3 emulator [S0533 sim/renode/PY32_BK4819.cs#L405-L406].

**Assessment:** No source shows values above 63; unresolved.

**Reference driver follows:** 7 bits.

Affected pages: [bk4819/registers/REG_6F.md](bk4819/registers/REG_6F.md), [bk4829/registers/REG_6F.md](bk4829/registers/REG_6F.md)

<a id="c035"></a>
### C035: REG_73 range width

Chips: BK4819. Status: **resolved**.

- Vendor 3 bits <13:11> [S0466 p.23]; fagci masks 4 bits <14:11> [S0075 src/driver/bk4819.c#L997].

**Assessment:** Follow the vendor.

**Reference driver follows:** 3 bits.

Affected pages: [bk4819/registers/REG_73.md](bk4819/registers/REG_73.md), [bk4829/registers/REG_73.md](bk4829/registers/REG_73.md)

<a id="c036"></a>
### C036: VOX off-delay unit (REG_7A)

Chips: BK4819. Status: **reference-driver choice**.

- K5 writes 0x289A (field 2) with the comment "128*5 = 640 ms" [S0001 driver/bk4819.c#L287] [S0002 driver/bk4819.c#L435]; Beken demo uses field 5 for 640 ms [S0086 src/bk_driver.c#L211]; vendor: default 8, "about 128 ms" [S0463 p.22], "*128 ms" [S0027 p.18].

**Assessment:** The register value gives 2 x 128 = 256 ms; the comment disagrees. Unresolved for what K5 hardware does.

**Reference driver follows:** field x 128 ms.

Affected pages: [bk4819/registers/REG_7A.md](bk4819/registers/REG_7A.md), [bk4829/registers/REG_7A.md](bk4829/registers/REG_7A.md), [bk4819/features/vox.md](bk4819/features/vox.md)

<a id="c037"></a>
### C037: REG_7E signal-strength width

Chips: BK4819. Status: **unresolved**.

- 7 bits <11:5> [S0003 driver/bk4819.c#L340-L350] vs 6 bits <11:6> [S0075 src/driver/bk4819.c#L1085-L1087] [S0359]; bit 5 overlaps vendor DC_BW_TX (5:3). Undocumented by the vendor.

**Assessment:** Unresolved.

**Reference driver follows:** 6 bits <11:6> (INFER: avoids the documented overlap), configurable.

Affected pages: [bk4819/registers/REG_7E.md](bk4819/registers/REG_7E.md), [bk4829/registers/REG_7E.md](bk4829/registers/REG_7E.md), [bk4819/features/agc.md](bk4819/features/agc.md)

<a id="c038"></a>
### C038: Compander enable on RT-890

Chips: BK4819. Status: **unresolved**.

- RT-890 OEFW clears REG_31<3> and never sets it while writing REG_28/REG_29 [S0225 driver/bk4819.c#L394-L404]; all other BK4819 code sets REG_31<3>.

**Assessment:** Unresolved.

**Reference driver follows:** sets REG_31<3> to enable the compander.

Affected pages: [bk4819/registers/REG_31.md](bk4819/registers/REG_31.md), [bk4819/registers/REG_28.md](bk4819/registers/REG_28.md), [bk4819/registers/REG_29.md](bk4819/registers/REG_29.md), [bk4819/features/compander.md](bk4819/features/compander.md)


<a id="c065"></a>
### C065: REG_28 / REG_29 meaning on BK4829

Chips: BK4829. Status: **resolved**.

- A: BK4819 compander (expander/compressor) coefficients [S0003 driver/bk4819.c#L866-L925]; see [C038](#c038).
- B: on BK4829 the compander is controlled by REG_31[3] alone with built-in settings; REG_28/REG_29 hold the RX/TX AF noise gate (bit 8 enable, bits 7:0 level) and HPF1 (bits 11:9) [S0005 App/driver/bk4829.c#L933-L954].

**Assessment:** B for BK4829 (K1 stock behaviour); A for BK4819.

**Reference driver follows:** BK4829: B (REG_28/29 as noise gate and HPF1, not written by the compander routine); BK4819: A.

Affected pages: [29/REG_28](bk4829/registers/REG_28.md), [29/REG_29](bk4829/registers/REG_29.md), [bk4829/features/compander](bk4829/features/compander.md)

<a id="c066"></a>
### C066: Mic gain field width (REG_7D)

Chips: BK4819, BK4829. Status: **resolved**.

- A: BK4819: gain is REG_7D bits 4:0, 0.5 dB per step, 0-31 [S0002 driver/bk4819.c#L1109-L1120].
- B: BK4829: bits 5:0 are written [S0084 drivers/bk4829/src/tx.rs#L108-L112].

**Assessment:** Per chip: the BK4829 field is one bit wider; values 0-31 are valid on both chips.

**Reference driver follows:** BK4819: 5-bit field; BK4829: 6-bit field.

Affected pages: [19/REG_7D](bk4819/registers/REG_7D.md), [29/REG_7D](bk4829/registers/REG_7D.md)

<a id="c067"></a>
### C067: DTMF threshold field width (REG_24: bits 12:7 vs 14:7)

Chips: BK4819, BK4829. Status: **unresolved**.

- Vendor documents (V3 lists, V1.1 table, TRM, BK4829 table) define only REG_24 bits 5, 4 and 3:0; no threshold field and no width is given [S0466 p.8] [S0463 p.15-16] [S0454 p.3] [S0471 p.3] [S0486 p.10]. The reset value 0x8C5E nevertheless has bits 15, 11, 10 and 6 set [S0466 p.25] [S0486 p.38].
- A: threshold is a 6-bit field, bits 12:7 (maximum 63): the Beken reference driver comments the value range as 0 to 63 and stock uses 24 [S0086 inc/bk_include.h#L112]; the DualTachyon header mask `0x2F << 7` is also at most 6 bits wide (and itself malformed) [S0001 driver/bk4819-regs.h#L179]; the S0002 author reports 0..63 does not work "with A and B" tones [S0002 driver/bk4819.c#L860-L870].
- B: threshold is an 8-bit field, bits 14:7 (0..255): the K1 reference firmware names the field `<14:7>` and comments the range 0 ~ 255 and 128 ~ 247 decoding non-Quansheng radios [S0005 App/driver/bk4829.c#L970-L998], [S0002 driver/bk4819.c#L860-L876]; value 130 = 0x82 needs bit 14 (130 << 7 = 0x4100) [S0002 driver/bk4819.c#L866-L876] (computed). Stock values 24 (0x8C7E) and 15 (0x87FF) fit either width [S0001 driver/bk4819.c#L421-L432] [S0084 drivers/bk4829/src/lib.rs#L567].

**Assessment:** Values of 128 or more cannot be written into a 6-bit field, and two independent firmware authors write them and report them working, so the field is at least 8 bits wide (bits 14:7). The 0..63 range comes from a vendor-derived code comment and is the stock operating range, not a hardware limit. Bit 15 stays an always-1 bit. Not confirmed by a Beken register definition, hence unresolved. Related: [C041](#c041) (best threshold value).

**Reference driver follows:** 8-bit field 14:7.

Affected pages: [bk4819/registers/REG_24.md](bk4819/registers/REG_24.md), [bk4829/registers/REG_24.md](bk4829/registers/REG_24.md), [bk4819/features/dtmf.md](bk4819/features/dtmf.md)

## Signaling

<a id="c039"></a>
### C039: CTC1 word and tone-generator word rounding

Chips: BK4819, BK4829. Status: **resolved**.

- CTC1: truncating `dhz*2065/1000` [S0001 driver/bk4819.c#L241-L266], nicFW `dhz*1032444/500000` [S0235 nicfw/bk4819/subtone.c#L53-L56] vs rounding `(dhz*206488+50000)/100000` [S0002 driver/bk4819.c#L1508-L1565] [S0005 App/driver/bk4829.c#L586] [S0084 drivers/bk4829/src/lib.rs#L279-L282]. They differ by 1 LSB (0.05 Hz) for 19 of 50 tones (computed).
- Tone words REG_71/72: S0001 truncates `(uint16_t)(f * 10.32444)` (1750 Hz -> 18067) [S0001 driver/bk4819.c#L691-L706]; S0002, Ferrite, nicFW and vendor tables round (1750 Hz -> 18068) [S0002 driver/bk4819.c#L46-L50] [S0084 drivers/bk4829/src/lib.rs#L273-L277] [S0086 inc/bk_include.h#L115-L122].

**Assessment:** Rounding is right for tone words (the reset values 0x2854 and 0x8517 are rounded products); for CTC1 the difference is immaterial.

**Reference driver follows:** round to nearest for both; golden vectors use 88.5 Hz (same result either way).

Affected pages: [bk4819/registers/REG_07.md](bk4819/registers/REG_07.md), [bk4819/registers/REG_71.md](bk4819/registers/REG_71.md), [bk4819/registers/REG_72.md](bk4819/registers/REG_72.md), [bk4819/features/tones-selcall.md](bk4819/features/tones-selcall.md), [bk4819/features/ctcss.md](bk4819/features/ctcss.md), [bk4819/sequences/tones.md](bk4819/sequences/tones.md), [bk4819/sequences/ctcss.md](bk4819/sequences/ctcss.md)

<a id="c040"></a>
### C040: FFSK 1200/2400 (REG_58 mode 011) and 2400 baud FSK

Chips: BK4819, BK4829. Status: **unresolved**.

- A: documented TX/RX mode [S0466 p.20]; the TRM says 2400 needs the macro "FSK 2.4K" and MDC 1200/2400 needs MDC2400 [S0463 p.17] (the remark is in the BK4819 TRM, not a BK4829 document).
- B: BK4819 mode 011 measured as unusable (no 2400 Hz tone) [S0051 app/aprs_minimal.c#L186-L199]; BK4829 K1 AirCopy: TX at 2400 failed (REG_72 0x60CA broke modulation, REG_58 0x70C9, nothing transmitted) [S0005 App/driver/bk4829.c#L1098-L1115].
- C: RT-950 Pro stock FSK2400 is REG_58 0x00C8 [S0084 drivers/bk4829/src/lib.rs#L258-L262]; direct 2-FSK 2400 RX worked on UV-21 with REG_58 0x00E9, REG_72 0x60CB, RX HPF off (41/44 packets), while FFSK 1200/1800 never synced [S0438]; Ferrite runs POCSAG 2400 RX [S0083 manual/27-decoders.md#L47].

**Assessment:** Both sets of observations can be true (different register words). RX at 2400 works; TX at 2400 is unresolved.

**Reference driver follows:** documents only the 1200/1800 modes and direct 2-FSK 2400 RX words as supported; 2400 TX marked unsupported.

Affected pages: [bk4819/features/fsk.md](bk4819/features/fsk.md), [bk4829/features/fsk.md](bk4829/features/fsk.md), [bk4819/sequences/fsk.md](bk4819/sequences/fsk.md), [bk4829/sequences/fsk.md](bk4829/sequences/fsk.md), [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md), [bk4829/registers/REG_58.md](bk4829/registers/REG_58.md), [bk4829/registers/REG_72.md](bk4829/registers/REG_72.md)

<a id="c041"></a>
### C041: DTMF decoder threshold and symbol count (REG_24)

Chips: BK4819, BK4829. Status: **unresolved**.

- A: threshold 24 (<= 63), 14 symbols [S0001 driver/bk4819.c#L421-L432] [S0086 inc/bk_include.h#L112].
- B: threshold 130 (8-bit field, "128-247 decodes non-Quansheng radios"), 15 symbols [S0002 driver/bk4819.c#L866-L876]; RT-470X stock 0x8C7F [S0070 docs/bk4819-regwrites.md#L85]; K1/Ferrite 0x87FF [S0084 drivers/bk4829/src/lib.rs#L567].

**Assessment:** The field is at least 8 bits wide; the best threshold is application dependent.

**Reference driver follows:** threshold is a parameter; defaults 0x8C7F (BK4819, stock RT-470X) and 0x87FF (BK4829, K1/Ferrite).

Affected pages: [bk4819/registers/REG_24.md](bk4819/registers/REG_24.md), [bk4829/registers/REG_24.md](bk4829/registers/REG_24.md), [bk4819/features/dtmf.md](bk4819/features/dtmf.md), [bk4819/sequences/dtmf.md](bk4819/sequences/dtmf.md)


## RF and audio behaviour

<a id="c042"></a>
### C042: RSSI to dBm offset

Chips: BK4819. Status: **unresolved**.

- A: dBm = raw/2 - 160 [S0125 docs/HARDWARE.md#L128]; used in the K5 lineage.
- B: half-dB steps above -174 dBm (FD6818B, REG_0x67[8:0]) [S0439 c/common/radio_api.h#L45]; one UV-5RM port uses raw - 170 after halving [S0105 fw/native/app_shared.h#L51].

**Assessment:** Offsets disagree by a few dB.

**Reference driver follows:** raw/2 - 160 dBm (K5 lineage); the offset is configurable.

Affected pages: [bk4819/registers/REG_67.md](bk4819/registers/REG_67.md), [bk4829/registers/REG_67.md](bk4829/registers/REG_67.md), [quirks.md](quirks.md), [bk4819/features/rssi-noise-glitch.md](bk4819/features/rssi-noise-glitch.md)

<a id="c043"></a>
### C043: AM-fix gain table entry 39

Chips: BK4819. Status: **reference-driver choice**.

- Annotated "3 4 3 7, -6 dB" but the word 0x038F decodes to mixer code 1 (-6 dB), 12 dB total attenuation in both scales; probable intended 0x039F [S0003 am_fix.c#L142] [S0235 nicfw/core/codedata.h#L129-L172]. Computed during review.

**Assessment:** Probable source error carried by nicFW.

**Reference driver follows:** documents the decoded word; the intended 0x039F is flagged as unverified.

Affected pages: [bk4819/registers/REG_13.md](bk4819/registers/REG_13.md), [bk4819/features/agc.md](bk4819/features/agc.md)


## BK4829 specifics

<a id="c044"></a>
### C044: IF selector register on BK4829 (REG_3D vs REG_1D)

Chips: BK4829. Status: **needs bench test**.

- A: BK4819 table: REG_3D = IF select, default 0x2AAB [S0466 p.14].
- B: BK4829 table has no REG_3D definition; REG_3D default 0, REG_1D default 0x2AAB [S0486 p.38-39]. Stock K1 init writes REG_1D = 0xE555 (the BK4819 "4.23 kHz IF" code) [S0005 App/driver/bk4829.c#L178] [S0046 openocd/fw_annotated.c#L1911] [S0046 openocd/fw_annotated.c#L19420]; K1/K10 firmware still writes REG_3D (0x2AAB FM/AM, 0 USB) [S0005 App/radio.c#L1207] [S0095 v7/board/bk4829.c#L324]; fagci K1 writes the crystal band-pass constants to REG_1D [S0076 src/driver/bk4829.c#L292-L314] while the Beken reference writes REG_3D [S0086 src/bk_driver.c#L558-L586].
- The move of IF selection to REG_1D is an inference (INFER); no source states it [S0433 notes no BK4829 RAW/BYP equivalent].

**Assessment:** Stock (measured firmware) writes REG_1D on BK4829; REG_3D writes in forks are inherited from BK4819 and unproven.

**Reference driver follows:** BK4829: write REG_1D as stock does (0xE555 at init); REG_3D writes are an optional, documented profile hook; BK4819: REG_3D.

Affected pages: [bk4819/registers/REG_3D.md](bk4819/registers/REG_3D.md), [bk4819/registers/REG_41.md](bk4819/registers/REG_41.md), [bk4829/registers/REG_3D.md](bk4829/registers/REG_3D.md), [bk4829/registers/REG_1D.md](bk4829/registers/REG_1D.md), [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md)

<a id="c045"></a>
### C045: Squelch state source on K1 (REG_0C<1> vs events)

Chips: BK4829. Status: **unresolved**.

- A: uvk6-reborn: REG_0C<1> toggles on strong signal on K1, use squelch events [S0129 src/drivers/bk48x9/css.c#L10-L12].
- B: Ferrite polls REG_0C<1> with debounce on RT-950 [S0083 manual/12-squelch.md#L77]; stock uses it [S0214 source/custom/voice_rx.hpp#L29-L30].

**Assessment:** May be firmware-specific timing (mask/debounce).

**Reference driver follows:** poll REG_0C<1> with a debounce (Ferrite 30/100 ms), events as an optional alternative.

Affected pages: [bk4829/features/squelch.md](bk4829/features/squelch.md), [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md), [bk4819/features/squelch.md](bk4819/features/squelch.md), [bk4829/registers/REG_0C.md](bk4829/registers/REG_0C.md)

<a id="c046"></a>
### C046: AM profile REG_2B

Chips: BK4829. Status: **reference-driver choice**.

- A: AM = 0x0400 (RX HPF300 disabled only) in K1 stock [S0046 openocd/fw_annotated.c#L19034] and K10 Pro [S0095 v7/board/bk4829.c#L319].
- B: AM = 0x0500 in RT-950 Pro stock-derived code [S0084 drivers/bk4829/src/lib.rs#L171-L175, #L634] [S0096 src/drivers/bk4829.c#L762]; K1 F4HWN profiles use 0x0300/0x0500 [S0005 App/radio.c#L100-L117]. FM idle: 0x0000 vs Ferrite 0x0500, K1 stock 0x0400 [S0084 drivers/bk4829/src/lib.rs#L634] [S0046].

**Assessment:** Valid per product; the register is a set of independent disable bits and bit 8 (de-emphasis) is the difference. Ferrite derived 0x0500 from V0.27 FM/AM.

**Reference driver follows:** 0x0400 for AM (K1 stock and K10 Pro, two stock firmwares); 0x0500 documented as the RT-950 variant.

Affected pages: [bk4829/registers/REG_2B.md](bk4829/registers/REG_2B.md), [bk4829/sequences/rx.md](bk4829/sequences/rx.md), [bk4829/features/filters-bandwidth.md](bk4829/features/filters-bandwidth.md), [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md)

<a id="c047"></a>
### C047: REG_40 deviation constants

Chips: BK4829. Status: **resolved**.

- BK4829 FSK-path measurement: 0x1470 (from BK4819/hampager research) gives about half deviation, 0x19FC about 4 kHz [S0436]; the hampager 0x1470 applies to the K5 audio path in wide mode with external audio [S0036].

**Assessment:** Not comparable: different paths.

**Reference driver follows:** 0x19FC only for the BK4829 FSK path; 0x1470 stays an audio-path value.

Affected pages: [bk4829/registers/REG_40.md](bk4829/registers/REG_40.md), [bk4829/features/fsk.md](bk4829/features/fsk.md)

<a id="c048"></a>
### C048: REG_51[13] DCS transmit polarity

Chips: BK4819, BK4829. Status: **resolved**.

- A: vendor 1 = transmit negative CDCSS code on both chips [S0486 p.28] [S0466 p.19]; BK4819 K5 code sends the normal code with bit 13 = 0, complementing the word for reverse [S0001 driver/bk4819.c#L220-L229] [S0001 dcs.c#L81-L91].
- B: BK4829 stock (UV-K1 / RT-950): normal code with bit 13 = 1 and the plain word (`REG_51 = 0xA033` / `0xA000 | gain`), bit 13 = 0 complements the word (K10 Pro stock pre-complements); an SDR read the normal word with bit 13 clear as D047N (inverse of 023) [S0084 drivers/bk4829/src/tx.rs#L20-L25, #L133-L138] [S0083 manual/16-tones.md#L67-L70] [S0005 App/driver/bk4829.c#L496] [S0095 v7/board/bk4829.c#L586-L606] [S0214 source/custom/voice_tx_registers.hpp#L39-L44]. The RT-950 Pro driver instead sets REG_51[14] for negative polarity with base 0xA033 [S0096 src/drivers/bk4829.c#L647-L660] (bit 14 is not the polarity bit in B). The K1 annotated decompile writes REG_51 0x8020 with a word complemented under conditions not mapped (consistent with B, not a clean proof) [S0046 openocd/fw_annotated.c#L4615-L4618, #L19537-L19543].

**Assessment:** B is right for BK4829 (MULTI, SDR-measured); A is right for BK4819.

**Reference driver follows:** BK4829: B (measured); BK4819: A.

Affected pages: [bk4819/registers/REG_51.md](bk4819/registers/REG_51.md), [bk4829/registers/REG_51.md](bk4829/registers/REG_51.md), [bk4819/features/cdcss.md](bk4819/features/cdcss.md), [bk4819/sequences/cdcss.md](bk4819/sequences/cdcss.md), [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md)

<a id="c049"></a>
### C049: REG_68 CTCSS scan readout scale

Chips: BK4829. Status: **needs bench test**.

- A: f = REG_68<12:0> / 20.64888 at 26 MHz [S0486 p.34]; K5 and K1 code multiply by 4843/10000 [S0001 driver/bk4819.c#L774] [S0005 App/driver/bk4829.c#L1569, #L1573] [S0125 docs/HARDWARE.md#L130] [S0129 src/drivers/bk48x9/tone-scan.c#L19]; the K1 code was inherited from K5, not measured on BK4829.
- B: about 20.38 counts/Hz measured on an RT-950 Pro BK4829 (88.5 Hz read as 87.3 Hz), wander of about 1.4 % between readings [S0083 manual/22-tone-search-counter.md#L31] [S0084 drivers/bk4829/src/lib.rs#L662-L674]; kern copies the constant (not independent) [S0170 src/drivers/src/bk4829/subaudible.rs#L23-L27].

**Assessment:** B is the only BK4829 bench measurement; A is vendor plus inherited K5 code. Possible causes: crystal/REG_3B trim (REG_3B resets to 26 MHz per Ferrite). Needs a second radio.

**Reference driver follows:** scan detector: configurable scale, default 20.38 counts/Hz on BK4829 and snap to the nearest standard tone; REG_07 generation uses the vendor constant; BK4819 uses 20.64888.

Affected pages: [bk4819/registers/REG_68.md](bk4819/registers/REG_68.md), [bk4829/registers/REG_68.md](bk4829/registers/REG_68.md), [bk4829/registers/REG_3B.md](bk4829/registers/REG_3B.md), [bk4829/features/ctcss.md](bk4829/features/ctcss.md), [bk4819/features/ctcss.md](bk4819/features/ctcss.md), [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md), [quirks.md](quirks.md), [bk4829/sequences/ctcss.md](bk4829/sequences/ctcss.md)

<a id="c050"></a>
### C050: RAW / BYP receive on BK4829

Chips: BK4829. Status: **unresolved**.

- A: armel finds no BK4829 equivalent of BK4819 RAW/BYP [S0433].
- B: the K1 fork ships BYP/RAW builds (REG_2B bits, REG_73, REG_3D 0x2AAB / 0) [S0005 App/driver/bk4829.c#L1135-L1190] [S0005 App/radio.c#L1104-L1120]; the BK4819 TRM defines BYP via REG_47 route 9 [S0463 p.41].

**Assessment:** Effectiveness of the K1 profiles is not shown; route 9 is not demonstrated on BK4829.

**Reference driver follows:** documents the K1 profiles as SINGLE-source and unproven; no default.

Affected pages: [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md), [bk4819/features/modulation.md](bk4819/features/modulation.md), [bk4829/registers/REG_47.md](bk4829/registers/REG_47.md), [bk4829/registers/REG_2B.md](bk4829/registers/REG_2B.md)


<a id="c062"></a>
### C062: Scrambler register recipe on RT-950 Pro (S0096)

Chips: BK4829. Status: **resolved**.

- A: the RT-950 Pro driver enables its scrambler with REG_42 = 0x6F5C, REG_2A = 0x7434, REG_2B = 0x0500 and REG_31[0] = 1 [S0096 src/drivers/bk4829.c#L758-L765].
- B: K1 stock-derived code and the K10 Pro firmware set REG_31[1] = 1, write REG_71 = 0x68DC + 1032 x step and set REG_2B[0] [S0005 App/driver/bk4829.c#L917-L926] [S0095 v7/board/tx_board.c#L66-L77].

**Assessment:** B. A's three values are exactly the AM demodulator profile (REG_42 0x6F5C, REG_2A 0x7434, REG_2B 0x0500) [S0084 drivers/bk4829/src/lib.rs#L631-L640], so the S0096 routine switches demodulation to AM rather than enabling the scrambler; REG_31[0] is not the scrambler bit.

**Reference driver follows:** B (REG_31[1], REG_71 step word, REG_2B[0]).

Affected pages: [bk4819/features/scrambler](bk4819/features/scrambler.md), [29/REG_31](bk4829/registers/REG_31.md), [29/REG_71](bk4829/registers/REG_71.md), [29/REG_2B](bk4829/registers/REG_2B.md), [29/REG_42](bk4829/registers/REG_42.md)

<a id="c063"></a>
### C063: RSSI register on RT-950 Pro (S0096)

Chips: BK4829. Status: **resolved**.

- A: the RT-950 Pro driver reads RSSI from REG_0C [S0096 src/drivers/bk4829.c#L319-L322].
- B: RSSI is REG_67 bits 8:0 [S0084 drivers/bk4829/src/lib.rs#L453-L456]; vendor and K5/K1 code agree (see [C042](#c042) for the dBm offset).

**Assessment:** B. REG_0C is the status/interrupt flag register; the S0096 read returns the wrong data.

**Reference driver follows:** REG_67[8:0].

Affected pages: [29/REG_67](bk4829/registers/REG_67.md), [29/REG_0C](bk4829/registers/REG_0C.md)

<a id="c064"></a>
### C064: DTMF receive code register on RT-950 Pro (S0096)

Chips: BK4829. Status: **resolved**.

- A: the RT-950 Pro driver takes DTMF detection from REG_0D bit 15 and the digit from REG_0E [S0096 src/app/dtmf.c#L118-L131].
- B: the decoded digit is REG_0B bits 11:8 (index 0-15 into 0-9, A-D, *, #) [S0084 drivers/bk4829/src/lib.rs#L578-L585].

**Assessment:** B. REG_0D and REG_0E are the frequency-counter registers on both chips, not DTMF status; the S0096 reading is unsupported.

**Reference driver follows:** REG_0B[11:8].

Affected pages: [29/REG_0B](bk4829/registers/REG_0B.md), [29/REG_0D](bk4829/registers/REG_0D.md), [29/REG_0E](bk4829/registers/REG_0E.md), [bk4819/features/dtmf](bk4819/features/dtmf.md)

## Vendor-document internal inconsistencies

<a id="c051"></a>
### C051: Bus pin numbers in the 2021 datasheet text

Chips: BK4819. Status: **resolved**.

- A: "SCK(PIN14), SCN(PIN15), SDATA(PIN16)" [S0461 p.10].
- B: pin table and all other documents give pins 25/26/27 [S0461 p.16] [S0455 p.10-11].

**Assessment:** B. Typo in the 2021 text.

**Reference driver follows:** pins 25 (SCK), 26 (SCN), 27 (SDA) by the pin table.

Affected pages: [common/serial-bus.md](common/serial-bus.md), [bk4819/pinout.md](bk4819/pinout.md)

<a id="c052"></a>
### C052: REG_1E / REG_1F defaults and the REG_1F VCO comment

Chips: BK4819. Status: **reference-driver choice**.

- A: V1.1 default table REG_1E = 4C58, REG_1F = A656 (corrected per revision note) [S0466 p.26-27].
- B: 2021 V3 list REG_1E = 4C51, REG_1F = 5454 [S0471 p.16].
- C: V1.1's own REG_1F bit-field list concatenates to 0x8858 [S0466 p.7-8].
- Firmware writes either 0x5454 (K5 family) or 0xA656 (RT-890, RT-470X, Talkpod family); both work on their boards.
- Comment on 0x5454: "rfpll_regvco_vbit=0001 to save current" [S0086 src/bk_driver.c#L63] vs "=0101" (2020.9.5; earlier 0x1454 on 2020.8.24) [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L301-L302].

**Assessment:** The vbit comment: 0x5454 holds 0101 in 15:12, so the demo comment is right and the reference comment is stale. Defaults: V1.1 table for reset values; field list C is inconsistent.

**Reference driver follows:** reset values from the V1.1 table; init writes 0x5454 (K5 family, MULTI across K5 lineages), 0xA656 documented as the alternative.

Affected pages: [bk4819/registers/REG_1E.md](bk4819/registers/REG_1E.md), [bk4819/registers/REG_1F.md](bk4819/registers/REG_1F.md), [bk4819/sequences/init.md](bk4819/sequences/init.md)

<a id="c053"></a>
### C053: BK4829 vendor reset values: field table vs full-word default table

Chips: BK4829. Status: **unresolved**.

- Rows where the field table and the default table disagree [S0486 p.10, 11, 13, 26, 29, 33] vs [S0486 p.38-40]: REG_1F<3:0> 0x8 vs 4 (word 0x5454); REG_2A<13:8> 0b010000 vs 0x11 (0x5109); REG_2E<9:8> 0x10 vs 0b10 (0x9608; vendor also prints "0x10" for a 2-bit field in the BK4819 table [S0466 p.9, p.25]); REG_48<9:4> 0x3C vs 0x38 (0x338F); REG_53<13:0> 0x11 vs 0x1130; REG_5E<9:3> 64 vs 8 (0x3044; the BK4819 word is 0x3204 [S0466 p.26]; all firmware writes 0x3204 or leaves reset).
- [S0532 App/driver/bk4829-regs.h] defines the same 89 registers; its *_RESET macros follow the field-table values for REG_1F (0x0008), REG_2A (0x1000), REG_2E (0x0000), REG_48 (0x03CF), REG_53 (0x0011), REG_5E (0x0204), and REG_00_RESET is 0x0000 vs vendor "48x9" [S0486 p.38]; its REG_43 weak-signal codes 110/111 read 5.0/5.5 kHz while the vendor text has overwritten values (4.25/5.0, 4.5/5.5).

**Assessment:** The default table is the full-word value; the field table carries BK4819 values for several rows. The header derives from the vendor table, so it is not an independent source. Which is silicon truth is unresolved.

**Reference driver follows:** the full-word default table for reset values (REG_5E: 0x3204 as written by firmware); the header is cited only as a vendor derivative.

Affected pages: [bk4829/registers/REG_1F.md](bk4829/registers/REG_1F.md), [bk4829/registers/REG_2A.md](bk4829/registers/REG_2A.md), [bk4829/registers/REG_2E.md](bk4829/registers/REG_2E.md), [bk4829/registers/REG_48.md](bk4829/registers/REG_48.md), [bk4829/registers/REG_53.md](bk4829/registers/REG_53.md), [bk4829/registers/REG_5E.md](bk4829/registers/REG_5E.md), [bk4829/registers/REG_00.md](bk4829/registers/REG_00.md), [bk4829/registers/REG_43.md](bk4829/registers/REG_43.md), [bk4829/registers/README.md](bk4829/registers/README.md)

<a id="c054"></a>
### C054: REG_77 low byte default

Chips: BK4819. Status: **reference-driver choice**.

- Field line 0xEF vs default table A8FF [S0466 p.23, p.25-26]; firmware writes 0x88EF [S0225 driver/bk4819.c#L222-L228], K5 init does not touch it; OneOfEleven warns against writing the mode values [S0002 driver/bk4819.c#L597-L606]; hawk5 uses them [S0075 src/driver/bk4819.c#L537-L539].

**Assessment:** Unresolved; firmware writes 0xEF.

**Reference driver follows:** 0xEF as written by firmware; mode values avoided.

Affected pages: [bk4819/registers/REG_77.md](bk4819/registers/REG_77.md), [bk4829/registers/REG_77.md](bk4829/registers/REG_77.md), [bk4819/features/squelch.md](bk4819/features/squelch.md)

<a id="c055"></a>
### C055: ALC disable location (REG_7D<6> vs REG_4B<5>)

Chips: BK4829. Status: **reference-driver choice**.

- The BK4829 vendor table lists "REG_7D<6> ALC disable" twice: between REG_49 and REG_4D (the BK4819 position of REG_4B<5>) and at its own REG_7D place [S0486 p.27, p.37]; BK4819 uses REG_4B<5> [S0466 p.18]; kernel driver names REG_4B as ALC control [S0170 src/drivers/src/bk4829/registers.rs#L39]; Ferrite writes REG_7D[6] [S0083 manual/25-aprs.md#L119].

**Assessment:** The first vendor row is likely a stray copy; unresolved for REG_4B.

**Reference driver follows:** REG_7D bit 6 on BK4829; REG_4B bit 5 on BK4819.

Affected pages: [bk4819/registers/REG_4B.md](bk4819/registers/REG_4B.md), [bk4829/registers/REG_7D.md](bk4829/registers/REG_7D.md), [bk4829/registers/REG_4B.md](bk4829/registers/REG_4B.md)

<a id="c056"></a>
### C056: REG_02 bit labels in the 2020 V3 list

Chips: BK4819. Status: **resolved**.

- Bits 14 and 13 are labelled "Interrupt Enable" in a status register [S0454 p.1]; corrected in V1.1 [S0466 p.4].

**Assessment:** Status bits, per V1.1.

**Reference driver follows:** status bits.

Affected pages: [bk4819/registers/REG_02.md](bk4819/registers/REG_02.md)


## Source and documentation authenticity

<a id="c057"></a>
### C057: "BK4829 Registers Table is the BK4819 table relabelled"

Chips: BK4829. Status: **resolved**.

- A: a forum user says the attachment is the BK4819 table with another title [S0429]; S0486 prints the REG_00 default as "48x9" [S0486 p.38].
- B: S0486 differs from S0466 in more than twenty registers (REG_28, 29, 2A, 2C, 2F, 37, 43, 48, 4E, 53, 58<7:6>, 62, 66, 6E, 7D and default values) [S0486 p.10-14] [S0466 p.8-9]; BK4829 behaviour (REG_4E, REG_68 scale, compander) also differs in measurements [S0083].

**Assessment:** B: S0486 is a distinct BK4829 document; the user probably had the BK4819 file. Treat S0486 fields with care where reset values disagree (see the vendor-inconsistency entry).

**Reference driver follows:** S0486 as the BK4829 vendor source.

Affected pages: [bk4829/registers/README.md](bk4829/registers/README.md), [bk4829/overview.md](bk4829/overview.md), [bk4829/diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md)

<a id="c058"></a>
### C058: RT-950 Pro driver (S0096) init tables and REG_47 words

Chips: BK4829. Status: **resolved**.

- S0096 init: REG_1C = 0x0F80, REG_2A = 0xCC00, REG_47 = 0xFB67 [S0096 src/drivers/bk4829.c#L190-L240] [S0096 src/drivers/bk4829.c#L200] [S0096 src/drivers/bk4829.c#L211]; REG_47 words 0xEB4F beep / 0xFB67 RX from a 4-entry table 0xDB27, 0xBB94, 0x6616, 0xEB4F OR-ed into 0x6042 [S0096 src/drivers/bk4829.c#L406-L415]; register labels ("AF gain DAC", "TX power bias", "Dual-tone detector") contradict the vendor table.
- Elsewhere: REG_1C = 0x07C0 (decimal 1984), REG_2A = 0x6600, REG_47 = 0x6042 | (route << 8) [S0084 drivers/bk4829/src/lib.rs#L122-L136, #L419-L422] [S0046 openocd/fw_annotated.c#L18869] [S0005 App/driver/bk4829.c#L845] [S0095 v7/board/bk4829.c#L325] [S0214 source/custom/voice_rx.hpp#L18-L27] [S0147 Source/radio.c#L16-L33].

**Assessment:** Four to five independent sources (including the K1 stock decompile) agree against S0096, which probably mis-decoded the table at 0x0802B80C (shifted values).

**Reference driver follows:** 0x07C0, 0x6600, 0x6042 | (route << 8); S0096 values not used.

Affected pages: [bk4829/registers/REG_1C.md](bk4829/registers/REG_1C.md), [bk4829/registers/REG_2A.md](bk4829/registers/REG_2A.md), [bk4829/registers/REG_47.md](bk4829/registers/REG_47.md), [bk4829/sequences/init.md](bk4829/sequences/init.md)

<a id="c059"></a>
### C059: Hermes (S0169) and Ferrite (S0084) internal arithmetic errors

Chips: BK4819. Status: **resolved**.

- Hermes documentation vs its own field tables: REG_58 0x2C01 listed while the composed value is 0x3F03; REG_5D 0x8000 = 128 bytes [S0169 src/docs/content/docs/rfc/physical/04-bk4819-registers.mdx].
- Ferrite quotes 0xB2BF as "Gain2 -4.5 dB" and 0xB3FF as "8 dB hotter" [S0084 drivers/bk4829/src/lib.rs#L158-L162]; vendor BK4829 REG_48<9:4> (-28 to +3.5 dB, 0.5 dB steps) gives 0x2B = -6.5 dB and 0x3F = +3.5 dB, a 10 dB difference [S0486 p.26]; the -4.5 dB figure matches the BK4819 range (-26 to +5.5).

**Assessment:** Hermes treated as unreliable; for Ferrite the vendor arithmetic wins (low impact: the values themselves are bench-chosen).

**Reference driver follows:** vendor arithmetic and tables; Hermes values not used.

Affected pages: [bk4829/registers/REG_48.md](bk4829/registers/REG_48.md), [bk4819/registers/REG_5D.md](bk4819/registers/REG_5D.md), [bk4819/registers/REG_58.md](bk4819/registers/REG_58.md)

<a id="c060"></a>
### C060: Other incorrect source comments and code behaviour

Chips: BK4819. Status: **resolved**.

- Vendor RF_GetCdcss comment says bit 15 = positive, bit 14 = negative, while its code returns bit 14 as positive and the register table says bit 14 = positive [S0086 src/bk_driver.c#L630-L639] [S0466 p.6].
- OneOfEleven comments call REG_75 "TX 3 kHz" [S0002 driver/bk4819.c#L142-L170]; the vendor says REG_74 TX, REG_75 RX [S0466 p.23].
- Vendor demo header: `FSKBUAD 0x1AD518F2` (compiled value, cannot fit 16 bits) vs comment 0x3065 [S0086 inc/bk_include.h#L96-L97]; every working firmware uses 0x3065.
- egzumer narrow preset: the source says the weak-signal field is 0 in the non-"same" case but the preset already holds 3, so both cases write 0x3658 [S0003 driver/bk4819.c#L636-L660] (code behaviour, not a disagreement).
- TRM power table cell Gain2 110 x Gain1 100 reads 6.06 dBm (breaks monotonicity) in the TRM, register-list app note and V3 app note [S0463 p.29] [S0027 p.24] [S0482 p.15] (probable misprint).

**Assessment:** The vendor table/code behaviour is authoritative for each of these.

**Reference driver follows:** vendor tables; 0x3065 for FSK baud; the 6.06 dBm cell is treated as a misprint and not used as a golden vector.

Affected pages: [bk4819/registers/REG_0C.md](bk4819/registers/REG_0C.md), [bk4819/registers/REG_74.md](bk4819/registers/REG_74.md), [bk4819/registers/REG_75.md](bk4819/registers/REG_75.md), [bk4819/registers/REG_36.md](bk4819/registers/REG_36.md), [bk4819/registers/REG_43.md](bk4819/registers/REG_43.md), [bk4819/features/fsk.md](bk4819/features/fsk.md), [bk4819/features/tx-power.md](bk4819/features/tx-power.md)

<a id="c061"></a>
### C061: Lineage independence corrections (affects MULTI tags)

Chips: BK4819, BK4829. Status: **resolved**.

- S0116 Kezii/rQuansheng bk4819_bitbang.rs says it is "a direct Rust port" of uv-k5-firmware-custom; treat as the DualTachyon lineage for bus behaviour although CONVENTIONS.md lists it as independent.
- S0086 gabizro/opensheng: bk_driver.c/bk_spi.c are Beken vendor reference code (identical to the TRM/app-note snippets) and bk4819_ll.c is a Ghidra decompilation of stock K5 firmware; independent of DualTachyon source but not of the vendor documents.
- S0532 header is derived from the vendor table; S0170 kern copies Ferrite's REG_68 constant; the K1 firmware inherits K5 constants.

**Assessment:** Affects which agreements may be tagged MULTI.

**Reference driver follows:** tags follow these corrections.

Affected pages: [common/serial-bus.md](common/serial-bus.md), [bk4819/sequences/init.md](bk4819/sequences/init.md)

