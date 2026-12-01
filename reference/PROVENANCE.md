# Provenance

Maps every public function of the reference drivers to the knowledge-base pages it was written
from and, through those pages' citations, to source ids in
[`sources/catalog.yaml`](../sources/catalog.yaml) (rendered list: [docs/sources.md](../docs/sources.md)).

Process (clean room, see [DESIGN.md](DESIGN.md#clean-room-process)):

1. Team A read the sources and wrote facts with citations into [`docs/`](../docs/).
2. Team B (different workers) wrote `include/`, `src/` and `tests/` from `docs/` and `DESIGN.md`
   only, without opening the cache, the sources or their URLs. The source ids below were copied
   from KB citations; they were not opened by the driver authors.
3. Phase 5 audits: [clean-room similarity audit](../sources/reports/clean-room-audit.md),
   [copy audit](../sources/reports/copy-audit.md).

`NOVEL` = no source implements it; built from vendor register descriptions or composed from
documented steps. Confidence tags as in [docs/CONVENTIONS.md](../docs/CONVENTIONS.md).

Golden vectors that a driver deliberately does not reproduce are listed with reasons in
`tests/test_golden_bk4819.c` and `tests/test_golden_bk4829.c` (`divergences[]`).

## Provenance: BK4819 driver and bus layer

Files: `src/bk4819.c`, `include/bk4819.h`, `include/bk4819_regs.h`, `src/bk48xx_bus.c`,
`include/bk48xx_bus.h`, `include/bk48xx_hal.h`.

Written clean-room by worker B1 from `docs/` and `reference/DESIGN.md` only. Source ids in the
last column are copied from the citations on the KB pages named in the second column; they were
not opened. `NOVEL` marks code composed or derived without a procedure in any source. Function
names are given without the `bk4819_` prefix. Paths are relative to `docs/`.

`include/bk4819_regs.h`: generated from the field tables of `bk4819/registers/REG_XX.md` (all
register pages; only upper-case-named fields; undocumented bits omitted) plus `_RESET` values from
the page front matter. Sources: S0466 (vendor register table), S0463 (TRM), S0454, S0001 (names).
Note on GPIO macros: `REG_33_GPIOn_*` and `REG_34/35_GPIOn_TYPE` carry the labels of the register
pages; the driver API addresses pins by REG_33 bit position instead (conflict C010).

### Bus layer (`bk48xx_bus.c`, `bk48xx_hal.h`)

| Function(s) | KB pages | Conf. | NOVEL? | Notes | Main source ids |
|---|---|---|---|---|---|
| `bk48xx_bus_write` (bit-bang and `xfer`) | common/serial-bus.md (Frame format, Write sequence) | MULTI | no | 24 clocks, R/W = 0 in bit 7, MSB first, chip latches on SCK rising; SCK idles low during a frame, SCN lowered while SCK low; idle state SCN/SCK/SDA high | S0455, S0001, S0040, S0116, S0086 |
| `bk48xx_bus_read` | common/serial-bus.md (Read sequence and SDATA turnaround) | MULTI / DS | no | R/W = 1; SDA released after the last address bit, >= 1 us (tNXT, DS) before the first rising edge; sampled just after SCK rising ("sample late", the style that tolerates slow traces, RT-950 note); no 17-sample probing; conflict C001 (same polarity on both chips, so no chip parameter) | S0455, S0001, S0040, S0086, S0070, S0084 |
| phase delay `BK48XX_BUS_PHASE_US` (default 1 us) | common/serial-bus.md (Timing used in practice) | MULTI | no | every working firmware used 1-5 us per phase (about 100-500 kHz) | S0001, S0040, S0005, S0070 |
| `bk48xx_delay_us`, `bk48xx_delay_ms` | common/serial-bus.md | n/a | no | HAL helpers | |

### Driver

| Function(s) | KB pages | Conf. | NOVEL? | Notes | Main source ids |
|---|---|---|---|---|---|
| `ctx_init`, `read_reg`, `write_reg`, `modify_reg` | common/serial-bus.md | MULTI | no | context holds the HAL and the crystal family only; no register shadows needed (all used registers are readable) | S0455, S0001 |
| `reset`, `probe_id` | sequences/set-frequency.md (Reset and power vectors), common/power-and-reset.md | MULTI / SINGLE | no | REG_00 = 0x8000, 0x0000; id 0x4819 | S0466, S0001, S0086, S0040, S0225, S0079 |
| `init_cfg_default`, `init_ex`, `init`, `dtmf_load_coefficients`, `agc_load_defaults` | sequences/init.md (Canonical stock-style init), sequences/agc.md | SINGLE (init list), MULTI (AGC words, DTMF table) | no | chosen because it is corroborated by the K5 stock decompile, Kezii and egzumer, lists only values with KB register pages, and matches the golden "init_dualtachyon_stock" (34 writes); conflicts C005, C012, C019 (`cfg.mic_agc = false` leaves the chip default), C052 | S0001, S0086, S0003, S0116, S0040 |
| `init_profile` (BEKEN, NICFW, RT470X) | sequences/init.md (Beken reference, nicFW, RT-470X) | SINGLE | no | data tables, masked read-modify-write rows for REG_40 / REG_31 (RT-470X); delay 50 ms for nicFW | S0086, S0235, S0070, S0195, S0125 |
| `idle`, `sleep`, `wake` | sequences/set-frequency.md, sequences/rx.md, common/power-and-reset.md | MULTI | no | REG_30 = 0; REG_37 = 0x1D00; REG_37 = 0x1D0F | S0001, S0086, S0070, S0463 |
| `rx_on`, `rx_on_af_dac_first`, `tx_on`, `tx_on_af_dac_first`, `enable_tx_link`, `enable_tx_voice`, `prepare_transmit`, `turn_off_tones_turn_on_rx` | sequences/rx.md, sequences/tx.md, sequences/set-frequency.md | MULTI (rx_on, tx_on, prepare_transmit), SINGLE (turn_off_tones_turn_on_rx, tx_on_af_dac_first) | no | REG_37 words 0x1F0F RX / 0x1D0F TX, REG_30 words 0xBFF1 / 0xC1FE / 0xC3FA; RT-890 10 ms wait after REG_37 left to the caller | S0001, S0086, S0225, S0070, S0235, S0546, S0075 |
| `freq_to_word`, `word_to_freq`, `word_is_uhf`, `set_frequency_word`, `set_frequency`, `get_frequency_word`, `tune_rx` | sequences/set-frequency.md, common/frequency-synthesis.md | DS / MULTI | no | word = hz / 10 truncating; low word first; UHF boundary 28 000 000 words; limits per C002 are board policy, not enforced | S0463, S0027, S0466, S0001, S0086 |
| `retune_vco_toggle`, `set_frequency_retrigger` | sequences/set-frequency.md, sequences/rx.md (retune) | SINGLE | no | REG_30 -> 0 -> saved, or bit 15 cleared -> saved; settle left to the caller (< 0.3 ms DS) | S0116, S0003, S0002, S0075 |
| `xtal_trim_word`, `set_crystal_trim` | sequences/set-frequency.md (Crystal trim vectors), registers/REG_3B.md | MULTI | no | 22656 + trim; range +-1000 enforced as EINVAL (stock silently uses 0) | S0466, S0001, S0003 |
| `set_crystal` | registers/REG_3C.md, common/frequency-synthesis.md | SINGLE (non-26 MHz) | no | REG_3B/3C (+ 3D, 41); 38.4 MHz REG_3D = 0x261C (C004); REG_40 deviation hints not written | S0086, S0211, S0076 |
| `set_band_threshold`, `band_threshold_from_vco_hz` | registers/REG_3E.md | DS / MULTI | no | vco / 96 / 640; default 0xA037 (C005) | S0466, S0001, S0070 |
| `reg43_word`, `set_filter_word`, `set_filter_bandwidth`, `set_bandwidth_mode`, `reg43_for_step` | features/filters-bandwidth.md, sequences/filters.md | MULTI (0x3028 / 0x4048), DS (fields), SINGLE (step words) | no | bit 3 always set; LPF2 per C023 as parameter | S0466, S0001, S0225, S0235, S0546, S0003 |
| `af_route_word`, `set_af_route`, `af_mute` | sequences/modulation.md, features/modulation.md | MULTI | no | 0x6040 \| route << 8; routes as numbers (C025) | S0466, S0463, S0001, S0225, S0235, S0003 |
| `set_af_dac` | features/audio-rx.md | MULTI | no | REG_30 bit 9 read-modify-write | S0225, S0235 |
| `set_modulation` | sequences/modulation.md (Procedure: select a mode) | SINGLE / MULTI | no | AGC policy and REG_2B AM profile (C046) intentionally not applied here | S0081, S0003, S0235 |
| `enter_bypass`, `exit_bypass` | sequences/modulation.md | DS (enter), MULTI (exit) | no | TRM sequence | S0463, S0001, S0075 |
| `set_flat_audio` | sequences/filters.md (flat audio) | SINGLE | no | restore values for `enable = false` are the FM-column values of the table | S0546 |
| `set_if_word` | registers/REG_3D.md | DS | no | raw write | S0466 |
| `set_af_gain`, `af_gain2_code_from_db_x2` | features/audio-rx.md (REG_48) | MULTI (K5 0/58/8), INFER (dB formula) | no | gain2 dB = (code - 52) / 2 | S0001, S0002, S0466 |
| `set_rx_af_filters`, `set_tx_af_filters` | features/audio-rx.md, audio-tx.md | DS | no | REG_2B disable bits | S0466 |
| `set_af_response` | features/audio-tx.md (AF response coefficients) | SINGLE (300 Hz), MULTI (3 kHz) | no | -3..+4 dB; vendor reset words for 0 dB (C024) | S0225, S0001, S0546 |
| `set_mic_gain`, `set_mic_agc`, `set_alc` | features/audio-tx.md | MULTI / DS | no | 0xE940 \| level; REG_19 bit 15; REG_4B bit 5 (C019, C055) | S0001, S0002, S0225, S0546 |
| `set_tx_deviation` | features/audio-tx.md (REG_40) | SINGLE | no | scale unknown (C047); bits 15:13 preserved | S0075, S0544, S0235 |
| `tx_audio_mute` | sequences/tones.md, features/audio-tx.md | MULTI | no | 0xBB20 / 0x3B20 | S0001, S0086, S0546 |
| `compander_word`, `set_compander` | features/compander.md | MULTI (values), SINGLE (procedure) | no | egzumer procedure (off only clears REG_31 bit 3); conflict C038 | S0002, S0003, S0235, S0546 |
| `pa_word`, `pa_gain_for_word`, `set_pa`, `set_pa_raw` | features/tx-power.md, sequences/tx.md | MULTI | no | gain 0x08 below 280 MHz else 0x22; REG_36 = bias << 8 \| 0x80 \| gain | S0001, S0003, S0075, S0086, S0116 |
| `pa_power_cdbm` | features/tx-power.md (power table), registers/REG_36.md | DS (numbers), INFER (orientation) | no | 6.06 dBm cell kept as printed (C060) | S0463, S0466, S0116 |
| `pa_bias_interpolate` | features/tx-power.md (bias from calibration) | NOVEL | yes | the stock formula has a quirk (mid - low below the middle); this is plain piecewise-linear, written without the quirk | S0001 (description only) |
| `squelch_cfg_default`, `squelch_cfg_off`, `set_squelch_thresholds`, `setup_squelch` | sequences/squelch.md, features/squelch.md | MULTI | no | K5 order; REG_4E 0x6F00 constant byte (C026); off = 0 / 127 / 255 | S0001, S0081, S0086, S0075, S0466 |
| `set_squelch_delays` | features/squelch.md (REG_4E) | DS (fields) | no | BK4819 layout 13:11 / 10:9; unit unknown | S0466 |
| `set_squelch_mode`, `squelch_is_open`, `read_status` | sequences/squelch.md, features/squelch.md | SINGLE / MULTI | no | REG_77<15:8> RMW (C054); REG_0C bit 1 (C014) | S0075, S0466, S0001 |
| `read_rssi`, `read_noise`, `read_glitch`, `read_voice_amplitude`, `read_af_level`, `rssi_to_dbm_x2`, `rssi_to_dbm`, `dbm_x2_to_rssi` | features/rssi-noise-glitch.md | MULTI / DS | no | dBm = raw / 2 - 160 (C042); masks 0x1FF / 0x7F / 0xFF / 0x7FFF / 0x7F | S0466, S0001, S0003 |
| `wait_settled` | features/rssi-noise-glitch.md, spectrum-scan.md | SINGLE | no | REG_63 low byte < 255, 100 us polls (egzumer) | S0003 |
| `agc_gain_word`, `agc_word_attenuation_db`, `agc_set_table_entry`, `agc_set_thresholds` | features/agc.md, registers/REG_10.md..REG_14.md, REG_49.md | DS | no | vendor dB scale (C018) | S0466 |
| `agc_load_am` | sequences/agc.md | SINGLE | no | REG_14 = 0, REG_49 = 0x1920 | S0003 |
| `set_agc`, `set_agc_fixed_index` | sequences/agc.md | SINGLE | no | egzumer / krisfail procedures | S0003, S0545 |
| `set_agc_manual_gain`, `agc_manual_gain_db` | sequences/agc.md, features/agc.md (manual gain table) | SINGLE | no | 31-entry table; index 0 = auto; REG_12 = 0x037C as hawk5 | S0075 |
| `am_fix_reset`, `am_fix_step`, `am_fix_tick` | features/agc.md (AM fix), sequences/agc.md | SINGLE | no | 43-entry table as published, entry 39 unchanged (C043); averaging, hold 30 ticks | S0003, S0002 |
| `set_afc_enable`, `set_afc_range`, `read_afc_offset`, `afc_offset_hz` | features/afc.md | MULTI (enable), SINGLE (range, readback) | no | 3-bit range (C035); scale 10/3 Hz (C033) | S0466, S0003, S0075, S0002 |
| `tone_word_dhz`, `tone_word_hz` | sequences/tones.md, features/tones-selcall.md | DS | no | round to nearest (C039); 12.8/19.2/25.6/38.4 MHz family constant | S0463, S0027, S0466, S0001, S0086 |
| `ctcss_word_dhz`, `ctcss_tail_detect_word`, `ctcss_counts_to_dhz`, `ctcss_snap_dhz`, `ctcss_tones_dhz` | features/ctcss.md (Formulas, standard tone table) | DS / MULTI | no | round to nearest (C039); counts * 0.484289 dHz (C049) | S0463, S0001, S0235 |
| `ctcss_tx_setup`, `ctcss_rx_setup`, `ctcss_rx_setup_no_tone`, `ctcss_1050_detect_setup`, `subtone_disable`, `set_ctcss_thresholds`, `tail_clear` | sequences/ctcss.md, features/ctcss.md | MULTI / SINGLE | no | REG_51 0x9000 \| level; CTC2 55 Hz word 462 (C016) | S0001, S0086, S0235, S0225, S0002, S0463 |
| `tail_tx` | sequences/ctcss.md (Tail elimination), sequences/cdcss.md | MULTI | no | 55 Hz TX word 0x046F not rounded (C016); phase shift REG_52 words; DCS 134.4 Hz tail | S0001, S0086, S0225, S0005 |
| `subtone_scan_arm`, `ctcss_scan_result` | sequences/ctcss.md (Scan readback) | MULTI / DS | no | REG_51 = 0x0300; REG_68 bit 15 busy | S0001, S0225, S0070, S0235, S0466 |
| `dcs_code9_from_octal`, `dcs_codeword`, `dcs_decode_word` | features/cdcss.md (Code word construction, Scan readback), sequences/cdcss.md | MULTI | no | K5 stock Golay form (generator 0x08EA); decode rotates up to 23 times and checks the code table | S0001, S0086, S0235, S0084 |
| `dcs_setup`, `dcs_scan_result`, `dcs_rx_polarity` | sequences/cdcss.md | MULTI | no | polarity bit 13 stays 0 on BK4819 (C048); baud word in slot 0 (C015) | S0001, S0086, S0002, S0466 |
| `irq_set_mask`, `irq_rx_mask`, `irq_pending`, `irq_read`, `irq_clear`, `irq_service` | features/interrupts-and-gpio.md | MULTI / SINGLE | no | clear request before reading flags; masks 0x04CC / 0x070C | S0001, S0466 |
| `gpio_set_output`, `gpio_set_input`, `gpio_set_function`, `gpio_read_inputs` | features/interrupts-and-gpio.md | DS | no | pin addressing by REG_33 bit (C010); type nibbles REG_34 for bits 0..3, REG_35 for 4..6 | S0466, S0486 |
| `dtmf_tone_words`, `dtmf_code_to_char`, `dtmf_set_symbol` | features/dtmf.md, sequences/dtmf.md | MULTI | no | row words on REG_71, column on REG_72 | S0001, S0086 |
| `dtmf_rx_enable`, `dtmf_rx_disable`, `dtmf_rx_symbol` | features/dtmf.md, sequences/dtmf.md | MULTI | no | REG_21 = 0x06D8; REG_24 composed; threshold is a parameter (C041) | S0086, S0001, S0070 |
| `dtmf_play_digit`, `dtmf_tx_end` | sequences/dtmf.md (Transmit one digit) | SINGLE | no | K5 stock order | S0001, S0086 |
| `tone1_set`, `tones_off`, `tx_single_tone` | sequences/tones.md, features/tones-selcall.md | SINGLE / MULTI | no | | S0001 |
| `roger_beep` | sequences/tones.md (Roger beep) | SINGLE | no | 50 ms lead-in as K5 stock | S0001 |
| `beep_local_start`, `beep_local_stop` | features/tones-selcall.md (Local-only tone) | MULTI / DS | no | vendor key tone | S0086, S0001 |
| `five_tone_word`, `five_tone_tx`, `five_tone_rx_enable` | sequences/tones.md (5-tone), features/tones-selcall.md | SINGLE | no | vendor plan, not ZVEI/CCIR | S0086 |
| `scrambler_word_step`, `scrambler_word_hz`, `scrambler_enable_word`, `scrambler_enable_step`, `scrambler_enable_hz`, `scrambler_disable` | sequences/scrambler.md, features/scrambler.md | MULTI / DS | no | 0x68DC + n * 0x408; hz form range 2600-3500 | S0001, S0005, S0246, S0086, S0463 |
| `vox_enable`, `vox_disable`, `vox_set_delay_ms`, `vox_active` | features/vox.md | MULTI / DS | no | K5 constants 0xA000, 0x1800, 0x289A; delay unit x 128 ms (C036) | S0001, S0002, S0003, S0075, S0466 |
| `fsk_configure`, `fsk_reset`, `fsk_stop`, `fsk_set_sync`, `fsk_set_framing`, `fsk_set_fifo_thresholds`, `fsk_clear_tx_fifo`, `fsk_clear_rx_fifo`, `fsk_fifo_write`, `fsk_fifo_read` | features/fsk.md, sequences/fsk.md | MULTI / DS | no | length N - 1 (C030); REG_58 = 0x00C1 (C028); REG_5D split 15:8 / 7:5 | S0001, S0086, S0235, S0466, S0471 |
| `fsk_tx_packet`, `fsk_rx_start`, `fsk_rx_service`, `fsk_crc_ok` | sequences/fsk.md | MULTI | no | polling 5 ms x 200; CRC polarity option (C017) | S0001, S0086, S0235 |
| `fsk_roger_burst` | sequences/fsk.md (Roger MDC burst) | MULTI | no | REG_58 = 0x37C3 (C029) | S0001, S0004, S0539 |
| `mdc1200_rx_setup`, `mdc1200_tx_setup`, `aprs_rx_setup` | sequences/fsk.md, features/fsk.md | SINGLE | no | MDC1200 framing (CRC, convolutional code, bit differential coding) not implemented: not specified in the KB | S0128, S0002, S0154 |
| `freqcount_start`, `freqcount_stop`, `freqcount_read` | features/spectrum-scan.md | MULTI / DS | no | REG_32 = 0x0245 \| time << 14; stop 0x0244 (C022) | S0001, S0086, S0463 |
| `rssi_sweep` | features/spectrum-scan.md (RSSI sweep) | SINGLE | yes | composes retune, VCO retrigger, dwell, glitch poll and RSSI read into one loop; no source has this exact function | S0003, S0075, S0116, S0237 |

### Coverage of KB feature pages

All 19 pages in `bk4819/features/` and all 14 in `bk4819/sequences/` have at least one function
above. Not implemented (no procedure in the KB): MDC1200 frame construction; BK4829-only items;
board GPIO policy (PA enable, LNA path, LED); `REG_31<0>`, REG_42, REG_2A, REG_2F AM tweaks
(single-source undocumented words); hawk5 WFM / SSB crystal-mode tricks; software squelch
variants; K5 calibration-EEPROM threshold derivation.

## Provenance: BK4829 driver (`src/bk4829.c`, `include/bk4829.h`, `include/bk4829_regs.h`)

Written clean-room by worker B2 from `docs/` and `reference/DESIGN.md` only. Source ids in the
last column are copied from the citations on the KB pages named in the second column; they
were not opened. `NOVEL` marks code built from vendor register descriptions with no procedure
in any source.

`include/bk4829_regs.h`: generated from `docs/bk4829/registers/REG_XX.md` field tables (all
120 pages; DS/MULTI/SINGLE as on the pages), value words appended by hand from
`docs/bk4829/sequences/*.md`. Sources: S0486 (vendor table, whole register set), S0046, S0005, S0084, S0214.

| Function(s) | KB pages | Conf. | NOVEL? | Notes | Main source ids |
|---|---|---|---|---|---|
| `read_reg`, `write_reg`, `modify_reg`, `attach` | common/serial-bus.md, bk4829/diff-vs-bk4819.md (1) | MULTI | no | RMW helper is plain mask/value | S0275, S0455, S0463, S0005, S0095 |
| `read_chip_id`, `probe` | bk4829/sequences/init.md (1) | MULTI | no | id 0x4829 | S0084, S0129, S0486 |
| `reset` | sequences/set-frequency.md | MULTI | no | REG_00 = 0x8000 then 0 | S0486, S0005, S0046, S0084, S0095 |
| `init` (K1, RT-950) | sequences/init.md (2, 3, 5) | MULTI | no | K1 table is the recommended default (3 independent sources); K10 Pro variant not implemented; REG_19 = 0x1041 as in stock (conflict C019 default is the reset value); REG_1D = 0xE555 per C044 | S0046, S0005, S0095, S0214, S0084, S0147 |
| `idle`, `sleep`, `wake` | sequences/init.md (4), set-frequency.md | MULTI | no | wake settle is a parameter (stock 0, Ferrite 2 ms) | S0084, S0005, S0046, S0095, S0083 |
| `freq_to_word`, `set_frequency*`, `freq_valid` | sequences/set-frequency.md, overview.md, common/frequency-synthesis.md | DS | no | truncating 10 Hz units; limits per C002 are driver config, `set_frequency_unchecked` bypasses | S0486, S0275, S0084, S0095 |
| `xtal_trim_word`, `set_xtal_trim` | common/frequency-synthesis.md | MULTI | no | REG_3B = 0x5880 + trim | S0003, S0005 |
| `bw_word`, `rf_filter_hz`, `set_bandwidth*` | features/filters-bandwidth.md, registers/REG_43.md | DS / MULTI | no | BK4829 tables (2.0-5.5 kHz), not BK4819 | S0486, S0001, S0095, S0214 |
| `set_demodulator` | sequences/rx.md (3) | MULTI | no | AM REG_2B 0x0400 (K1) / 0x0500 (RT-950), C046; REG_2F only for K1 profile | S0046, S0005, S0084, S0214 |
| `set_af_route*` | sequences/rx.md (4), registers/REG_47.md | MULTI | no | low byte 0x42 always | S0486, S0001, S0046, S0084 |
| `af_gain2_db_x2`, `set_rx_audio_level` | registers/REG_48.md, sequences/rx.md (4) | DS / SINGLE | no | gain2 range -28..+3.5 dB | S0486, S0214 |
| `set_af_filters` | features/filters-bandwidth.md | DS | no | only REG_2B disable bits 10:8 and 2:0 | S0466, S0486 |
| `rx_on`, `rx_off`, `tune_rx` | sequences/rx.md (1), set-frequency.md | MULTI | no | three styles: K1, K1_FAST, RT950 | S0005, S0046, S0095, S0084, S0096 |
| `program_squelch`, `sql_delay_word`, `set_squelch_*_delay` | features/squelch.md, sequences/rx.md (5) | DS / MULTI / SINGLE | no | REG_4E layout 15:12 / 11:8 (BK4829) | S0486, S0214, S0005, S0083 |
| `set_squelch_mode` | features/squelch.md (REG_77) | INFER | no | by BK4819 analogy, C054 | S0466, S0046 |
| `squelch_is_open`, `sql_debounce_*` | features/squelch.md (detection) | SINGLE | no | Ferrite 30/100 ms, C045 | S0083 |
| `rssi_to_dbm*`, `read_rssi_*`, `read_noise`, `read_glitch`, `read_adc_strength`, `read_adjacent_power`, `read_af_amplitude`, `read_af_freq_dhz` | sequences/rx.md (6), bk4819 rssi-noise-glitch.md, diff-vs-bk4819.md (10) | DS | no | dBm = raw/2 - 160, offset fixed (C042) | S0466, S0486 |
| `read_rssi_settled` | bk4819 rssi-noise-glitch.md, bk4829 features/squelch.md | SINGLE | no | glitch wait + one discarded read | S0237, S0129, S0001 |
| `agc_*`, `set_manual_gain`, `set_dc_filters` | bk4819 agc.md, diff-vs-bk4819.md (5), sequences/init.md | DS / MULTI | no | BK4829 stock tables; vendor gain scale (C018); AM-fix software loop not implemented | S0486, S0466, S0046, S0214, S0095, S0536 |
| `afc_set`, `afc_read_raw`, `afc_offset_hz` | bk4819 afc.md, diff-vs-bk4829 (10) | DS / SINGLE | no | 10/3 Hz per count default (C033) | S0466, S0486, S0237, S0005 |
| `set_compander` | features/compander.md | DS | no | REG_31<3> only | S0486, S0005 |
| `set_hpf1` | features/compander.md, REG_28/29 | DS | no | BK4829 REG_28/29 meaning (C065) | S0486 |
| `set_noise_gate`, `set_emphasis_gain`, `set_soft_limiter` | features/compander.md, REG_28/2A/2C/2F | DS (register) | yes | NOVEL: register descriptions only; comparison.md lists as uncovered | S0486 |
| `mic_word`, `set_mic_gain`, `set_alc` | sequences/tx.md (4), registers/REG_7D.md, REG_19.md | DS / MULTI | no | REG_7D<5:0>, <6>; C055, C066 | S0486, S0005, S0084 |
| `set_tx_deviation`, `tx_audio_mute` | sequences/tx.md (4) | MULTI | no | REG_50 0x3B18 / 0xBB18 (not BK4819 0x3B20) | S0214, S0046, S0001, S0095 |
| `pa_word`, `pa_gain_for_hz`, `set_pa`, `pa_off` | sequences/tx.md (4), bk4819 tx-power.md | MULTI | no | split at 280 MHz, bias from board calibration | S0001, S0005, S0075, S0214 |
| `tx_on` | sequences/tx.md (2), set-frequency.md | SINGLE | no | K1 stock order | S0005, S0046 |
| `tx_key_up` | sequences/tx.md (1) | MULTI | no | RT-950 stock order, PA word excluded | S0214, S0084, S0083 |
| `tx_off` | sequences/tx.md (3) | SINGLE | no | RT-950 / K10 Pro styles | S0214, S0095, S0083 |
| `ctc1_word`, `ctc2_word`, `ctcss_rx`, `ctcss_tx`, `tail_detect`, `tail_tx` | features/ctcss.md, sequences/ctcss.md (1, 2) | MULTI / SINGLE | no | detect word 462, TX tail 0x0471 (C016) | S0486, S0214, S0005, S0084, S0001 |
| `dcs_word`, `dcs_code_is_standard`, `ctcss_nearest_dhz` | bk4819 cdcss.md, ctcss.md; bk4829 ctcss.md | MULTI | no | Golay by generator 0xC75, tables from the pages | S0001, S0084, S0214, S0235 |
| `dcs_set` | features/ctcss.md, sequences/ctcss.md (3) | MULTI | no | BK4829 polarity (bit 13 = 1 normal), C048 | S0084, S0214, S0095, S0083 |
| `ctcss_scan_to_dhz`, `subtone_scan_*` | features/ctcss.md, sequences/ctcss.md (4) | DS / CONFLICT | no | scale is a parameter, default constants for 20.38 and 20.64888 (C049) | S0486, S0084, S0083, S0001 |
| `tone_word*`, `tone_gain_word`, `tones_*`, `tone_tx` | features/tone-generator.md, sequences/tx.md (5) | DS / MULTI | no | rounded words (C039) | S0486, S0214, S0095, S0084 |
| `dtmf_freqs`, `dtmf_code`, `dtmf_char`, `dtmf_tx_symbol` | bk4819 dtmf.md, features/tone-generator.md | MULTI | no | gains 0x45 | S0001, S0086, S0214 |
| `tx_switch_to_tones`, `tx_switch_to_voice` | sequences/tx.md (5) | MULTI | no | RT-950 modulation switch | S0214, S0084 |
| `beep_on`, `beep_off` | sequences/tx.md (6) | SINGLE | no | REG_03<9> not written (vendor asks, stock does not) | S0095, S0083 |
| `dtmf_load_coefficients`, `reg24_word`, `dtmf_rx_*`, `dtmf_read_code` | bk4819 dtmf.md, sequences/rx.md (8) | MULTI / SINGLE | no | REG_24 word is a parameter (C041) | S0486, S0001, S0086, S0046, S0083 |
| `selcall_rx_enable` | bk4819/bk4829 REG_24, REG_21 | INFER | yes | NOVEL: SelCall mode bit + REG_21 = 0x06FD (one stock value) | S0486, S0095 |
| `scrambler_word`, `set_scrambler` | bk4819 scrambler.md, diff-vs-bk4819.md (12) | MULTI | no | 2600-3500 Hz range check | S0001, S0005, S0095 |
| `fsk_baud_word`, `fsk_length_word`, `fsk_mode_word`, `fsk_ctrl_word` | features/fsk.md, sequences/fsk.md | DS / MULTI | no | REG_58 bits 7:6 = 11 kept (C028); length - 1 (C030) | S0486, S0084, S0005 |
| `fsk_word_to_bytes`, `fsk_read_*` | features/fsk.md (behaviour) | MULTI | no | low half = first byte on air | S0438, S0083, S0005 |
| `fsk_off`, `fsk_configure`, `fsk_rx_arm`, `fsk_rx_clear`, `fsk_status`, `fsk_cfg_pocsag` | sequences/fsk.md (1, 2) | SINGLE | no | single order for K1/Ferrite; 2400 RX works via cfg | S0005, S0084, S0083 |
| `fsk_tx_configure`, `fsk_send`, `fsk_tx_end`, `fsk_cfg_aircopy` | sequences/fsk.md (3), features/fsk.md | MULTI / SINGLE | no | TX 2400 refused (C040); AC-coupled modulator caveat in header; REG_40 0x19FC constant (C047) | S0001, S0005, S0095, S0436, S0084 |
| `irq_*` | bk4819 interrupts-and-gpio.md, sequences/rx.md (6) | DS / MULTI | no | clear line before reading REG_02 | S0001, S0486 |
| `gpio_*` | bk4819 interrupts-and-gpio.md | DS | no | bit position numbering (C010) | S0486, S0086 |
| `vox_*` | bk4819 vox.md, diff-vs-bk4829 (14) | DS / MULTI | no | K5 constants via fields, delay x 128 ms (C036) | S0466, S0486, S0001, S0075 |
| `freq_scan_*` | sequences/rx.md (7), bk4819 spectrum-scan.md | DS / MULTI | no | 0x0245/0x0244 with time bits | S0466, S0001, S0084 |
| `sweep_point` | bk4819 spectrum-scan.md, set-frequency.md | SINGLE | no | RT-950 style retune keeps AF DAC | S0095, S0129, S0237 |

### Known deviations from golden vectors

- `fsk_rx_arm` uses one canonical order (modem off, configure, REG_59 base, clear, enable, REG_02 = 0, REG_3F RMW) that
  covers both the K1 and Ferrite vectors in content but not byte-for-byte write order.
- `program_squelch` K1 order writes whole words as the K1 vector; RT950 order uses read-modify-write like Ferrite.
- `tone_word` rounds; the K10 Pro truncated 1750 Hz vector (18067) differs by one count (C039).
- `init` for the K10 Pro variant (REG_30 = 0 after reset, REG_3F before REG_33 = 0x8000) is not provided.
| `subtone_off`, `read_status` | features/ctcss.md, registers/REG_0C.md, registers/REG_51.md | DS | no | added at merge: disable sub-tone (REG_51), read REG_0C status word | S0486 |