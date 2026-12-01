# Quirks, magic values and undocumented behaviour

Observations from implementations and community measurements that are not (or not fully) in the Beken documents. Each item says where it was seen and how sure we are.
Tags: DS Beken document; MULTI two independent lineages; SINGLE one source; INFER reasoning given; CONFLICT see [conflicts.md](conflicts.md).
Register meanings are in `docs/bk4819/registers/` and `docs/bk4829/registers/`; hardware wiring is in [common/hardware-integration.md](common/hardware-integration.md).

S0332 (RT-890 undocumented init registers) and S0450 (AM/SSB TX topic) are Cloudflare challenge pages in the cache; their content was read from a Wayback Machine copy (untrusted forum text, section 11). S0289 (CSDN), S0338 (groups.io) and S0452 (Patreon) could not be read (anti-bot or rate-limit pages).

## 1. Sequencing

| # | Observation | Where seen | Conf. |
|---|---|---|---|
| 1.1 | Entering TX: write REG_30 = 0 first, then REG_30 = 0xC1FE; the register is not written directly from the RX value to the TX value. | [S0001 driver/bk4819.c#L534-L537], [S0095 v7/board/tx_board.c#L121-L139], [S0125 docs/HARDWARE.md#L120], [S0195 docs/hardware.md#L155] | MULTI (different lineages, stock-derived) |
| 1.2 | Entering RX: REG_30 = 0 then the RX value (0xBFF1: VCO calibration, RX link, AF DAC, discriminator, PLL/VCO, RX DSP). | [S0001 driver/bk4819.c#L478-L491], [S0001 driver/bk4819.c#L374] | MULTI [S0211 stock-firmware-report.md#L183] |
| 1.3 | A retune of a running receiver needs REG_30 = 0x0200 then 0xBFF1 (not just writing REG_38/39): "without it the chip stays on the old frequency"; the sequence recalibrates the VCO and leaves the AF DAC bit (bit 9) set so audio does not click. | [S0125 docs/HARDWARE.md#L129], [S0195 docs/hardware.md#L130], [S0083 manual/21-scope.md#L41], [S0083 manual/33-power-battery.md#L53] | MULTI (TD-H3, Talkpod, Ferrite lineages) |
| 1.4 | About 50 us between the REG_30 = 0x0200 step and the next REG_30 value; stock writes REG_30 = 0 followed by about 50 us at key-up. | [S0083 manual/33-power-battery.md#L53], [S0083 manual/15-transmitting.md#L158] | SINGLE |
| 1.5 | A scan hop that never writes REG_30 = 0 is silent; writing 0 powers the AF DAC down and the shared audio amplifier pops. Both a UV-5R Mini firmware and the RT-950 Pro firmware encode this as a rule ("never REG_30 = 0 nor REG_37 while audio is open"). | [S0105 fw/native/mini_rf.c#L242-L244], [S0437] | MULTI (two lineages, plus a hardware click report in [S0083 manual/20-fm-broadcast.md#L60]) |
| 1.6 | REG_37 is the supply/bandgap/crystal enable: 0x1D0F on (BK4819 stock), 0x1D00 off; the BK4829 stock values are 0x9D1F (transmit and start-up) and 0x9F1F (receive); sleep writes 0x1D00; wake writes 0x9D1F then settles before enabling REG_30. A chip awake and receiving reads 0x9F1F. | [S0001 driver/bk4819.c#L534], [S0005 App/driver/bk4829.c#L109], [S0005 App/driver/bk4829.c#L871], [S0095 v7/board/bk4829.c#L267], [S0095 v7/board/bk4829.c#L709-L713], [S0083 manual/33-power-battery.md#L43], [S0083 manual/12-squelch.md#L79] | MULTI |
| 1.7 | FSK TX FIFO load: before writing the FIFO words, pulse REG_59 = 0x8068 then 0x0068 (clear TX FIFO pointers), wait 20 ms; after the data wait 20 ms and enable TX with REG_59 = 0x2868; poll REG_0C bit 0 every 5 ms up to 200 times; then REG_02 = 0, wait 20 ms, reset FSK. | [S0001 driver/bk4819.c#L836-L866] | SINGLE (one lineage; the fields are owned by the FSK page) |
| 1.8 | Order of enables at key-up has timing: 10 ms after the TX value in REG_30 before selecting the band path, 5 ms after the PA-enable GPIO, 10 ms after writing REG_36. | [S0001 radio.c#L666-L681], [S0095 v7/board/tx_board.c#L139-L150] | SINGLE |
| 1.9 | Soft reset: REG_00 = 0x8000 then REG_00 = 0x0000; used as the first two init writes by every driver examined; some wait 50 ms afterwards. | [S0001 driver/bk4819.c#L39-L40], [S0096 src/drivers/bk4829.c#L190-L191], [S0125 docs/HARDWARE.md#L120] | MULTI |
| 1.10 | The REG_09 AGC table (16 indexed words 0x006F ... 0xF09F with the index in the top nibble) is written in a fixed order in the init sequence; the same 16 words appear in the TD-H3 stock firmware. | [S0001 driver/bk4819.c#L47-L62], [S0125 docs/HARDWARE.md#L120] | MULTI |

## 2. Shadow caches and read-back

| # | Observation | Where seen | Conf. |
|---|---|---|---|
| 2.1 | Some drivers keep a software copy of REG_30 and REG_47 and skip a write of an identical value; the K1 driver initialises the cache to 0xFFFF and updates it on reads. REG_30 is toggled with different values so the skip only affects repeated identical writes. | [S0005 App/driver/bk4829.c#L226-L267], [S0083 manual/33-power-battery.md#L101] | MULTI in intent (K1 lineage and Ferrite) |
| 2.2 | Registers that "trigger something" are excluded from such caches and must be written every time. | [S0083 manual/33-power-battery.md#L101] | SINGLE |
| 2.3 | REG_50 reads back 0 although the firmware wrote 0x3B18 at key-up and it keeps working; REG_3B is never written by Ferrite and compared as a chip-present check. | [S0083 manual/15-transmitting.md#L67], [S0083 manual/15-transmitting.md#L159] | SINGLE |
| 2.4 | REG_3B reads 0x5880 on a healthy BK4819 (crystal frequency low word) and the C62 firmware uses it as a presence probe; if different the C62 firmware blinks an LED forever. | [S0211 stock-firmware-report.md#L173-L175], [S0466 p.14] | SINGLE / DS for the default |
| 2.5 | REG_00 default reads 0x4819 on the BK4819; the BK4829 Registers Table prints "48x9" for the same register. FD6818B-based radios report 0x4829 and FD6818 report 0x4819; an old FD6818 reports 0x6818 in the DB25-D. | [S0466 p.25], [S0486 p.38], [S0190 README.md#L19-L22], [S0189 src/main.rs#L279], [S0173 docs/spec/hardware-db25d.md#L196-L206] | SINGLE each; DS for the BK4819 default |
| 2.6 | The BK4829 Registers Table PDF circulated in the K1 community looks like the BK4819 table with a changed title; a user asked for "the real document". | [S0429] | SINGLE |
| 2.7 | REG_33 is read-modify-write capable (several drivers do it); firmware also keeps a software copy of the written value. | [S0225 driver/bk4819.c#L356-L376], [S0001 driver/bk4819.c#L200-L209] | MULTI |
| 2.8 | The TX DSP bit (REG_30 bit 1) without any PLL/VCO bit (7:4) produces no carrier ("the transmit DSP alone, with no synthesizer, makes no carrier"); Ferrite also treats REG_33/REG_34 as never writable from its debug terminal because the GPIO wiring is unknown. | [S0083 manual/37-terminal-cps.md#L100] | SINGLE |

## 3. Quirks in GPIO and REG_33 handling

| # | Observation | Where seen | Conf. |
|---|---|---|---|
| 3.1 | Two incompatible GPIO numbering schemes exist (2018 datasheet vs 2021+ vendor documents); firmware values like 0x40 >> n use the old scheme. | [hardware-integration.md section 3.1](common/hardware-integration.md#31-two-numbering-schemes) | MULTI |
| 3.2 | The init value 0x9000 enables outputs on every GPIO but pin 30; 0x1F00 (RT-890) and 0x8000 (K10) differ; the reset value 0x7F00 has every output disabled so a driver must enable the pins it uses. | [S0001 driver/bk4819.c#L65-L66], [S0225 driver/bk4819.c#L217], [S0095 v7/board/bk4829.c#L210], [S0466 p.10-12] | MULTI |
| 3.3 | REG_33 bit 7 is a working output on the RT-890 although absent from the vendor tables. | [S0225 driver/bk4819.c#L28-L30] | SINGLE |
| 3.4 | RT-950 Pro firmware describes REG_33[15:14] as a demodulation selector (01 AM, 10 USB, 11 LSB); that contradicts the vendor table where bit 14 is "GPIO6 output disable"; the claim is unverified and likely wrong (setting it silently disables an output instead). | [S0096 src/app/radio.c#L379-L389], [S0466 p.10] | INFER |
| 3.5 | LED colours: the DualTachyon lineage says pin 1 = red, pin 2 = green; the K5 schematic redraw and the K1 reference firmware swap them; a K1 owner reported inverted colours. | [S0001 driver/bk4819-regs.h#L102-L103], [S0005 App/driver/bk4819-regs.h#L142-L143], [S0129 docs/hardware-uvk1.md#L62], [S0032 nets LED_green, LED_red] | CONFLICT ([C011](conflicts.md#c011)) |

## 4. Settling and timing

| # | Observation | Where seen | Conf. |
|---|---|---|---|
| 4.1 | Datasheet: the synthesizer settles in under 0.3 ms after power-up or channel change. | [S0275 p.8] | DS |
| 4.2 | After a fast retune the first RSSI read may be stale (AGC still moving): the K1 firmware discards it in channel scan and in the 3-D spectrum; an independent spectrum project mirrors the rule in its hardware adapter. | [S0005 App/app/chFrScanner.c#L380], [S0005 App/apps/spectrum3d/spectrum3d_app.c#L269], [S0237 docs/bk4829-upstream-evidence.md#L22] | MULTI (K1 lineage plus a re-review by a second project; same observation) |
| 4.3 | After REG_30 0x0200 -> 0xBFF1 the RSSI "climbs for about 20 ms"; one scope reads at 7.5 ms and adds 19 dB to compensate; Ferrite's stock scope dwell is about 10 ms per point. | [S0125 docs/HARDWARE.md#L129], [S0083 manual/21-scope.md#L41] | MULTI |
| 4.4 | A retuned chip's squelch "opens" in the first 30 ms after the retune are ignored by Ferrite (a shared chip retuned for each turn). | [S0083 manual/12-squelch.md#L83] | SINGLE |
| 4.5 | Squelch open delay set to its longest value (7) means a scan never stops on a carrier within a 50 ms step; with 0 it stopped on a 2 m carrier. | [S0083 manual/12-squelch.md#L116] | SINGLE |
| 4.6 | Tone search detectors need "a few hundred ms" on the BK4819; the Ferrite probe waits up to 1.2 s; the BK4829's first tone after entering tone transmit swells in level (time constant about 80 ms, 90 % at about 190 ms), later tones are steady. | [S0083 manual/22-tone-search-counter.md#L61], [S0083 manual/16-tones.md#L56] | SINGLE |
| 4.7 | Chip wake from sleep: supplies first, then "at least the wake settle" before the receive set-up. | [S0083 manual/33-power-battery.md#L49] | SINGLE |
| 4.8 | The RT-950 Pro stock firmware spends 5.17 us per bit-banged half-clock (155 loop iterations at 120 MHz); a replacement firmware found 1.5-3 us usable. | [S0096 src/drivers/bk4829.c#L34-L46], [S0083 manual/37-terminal-cps.md#L186] | SINGLE |
| 4.9 | The K5 stock-derived delays after tone/FSK start: 30 ms after FSK reset, 50 ms after enabling the DTMF TX link. | [S0001 driver/bk4819.c#L509], [S0001 driver/bk4819.c#L704] | SINGLE |

## 5. Interference between features

| # | Observation | Where seen | Conf. |
|---|---|---|---|
| 5.1 | The tone generator (REG_70) is shared by DTMF detection, the FSK pager, SAME decoding, key-up tones and test modes; whichever turns it off wipes another's set-up. Ferrite solved it with a per-chip owner table after finding: a DTMF "off" wiped the pager; SAME and the pager went deaf after a satellite key-up; a cut in a tone burst left the generator on. | [S0437] | SINGLE |
| 5.2 | Left-over DTMF detection (REG_70 set) at key-up put 1000 Hz and 3300 Hz tones under the voice on air at about 1.5 kHz and 1.2 kHz deviation; Ferrite writes REG_70 = 0 before every key-up. | [S0083 manual/15-transmitting.md#L156] | SINGLE |
| 5.3 | A receive retune must not write REG_30 = 0 while the audio is open (bit 9 is the AF DAC): it clicks even through a muted chip. | [S0437], [S0083 manual/20-fm-broadcast.md#L60] | SINGLE |
| 5.4 | A local beep must write only REG_47 (route mute/unmute) and leave the decoders set up. | [S0437] | SINGLE |
| 5.5 | REG_40's low 12 bits set the TX deviation for voice and for generated tones; tones use 0x43C while stock's voice value is 0x50A (BK4829 radio); stock voice is restored after tones end. | [S0083 manual/16-tones.md#L62-L63], [S0083 manual/15-transmitting.md#L158] | SINGLE |
| 5.6 | TX filter register REG_2B[2:0] selects HPF300/LPF/pre-emphasis; "data" (100) and "flat" (111) settings also need MIC AGC off (REG_19[15] = 1), ALC off (REG_7D[6] = 1) and the TX mute (REG_50[15]) clear; they are put back at unkey. | [S0083 manual/37-terminal-cps.md#L125-L128] | SINGLE |
| 5.7 | Receive AF filtering: REG_2B[10:8] disable the 300 Hz high-pass (bit 10), 3 kHz low-pass (bit 9) and de-emphasis (bit 8); REG_47[11:8] = 9 is Beken's bypass route. | [S0083 manual/37-terminal-cps.md#L172-L173] | SINGLE |
| 5.8 | AFC (REG_73 bit 4 = 1 disables it) is disabled for non-FM modes, for spectrum sweeps and for the BK4829 "RAW audio" applications; other REG_73 bits differ between radios (0x4681 vs 0x6681 on two FD6818B/BK4829 radios). | [S0237 docs/bk4829-upstream-evidence.md#L25], [S0105 fw/native/mini_app.c#L1968-L1972] | MULTI that AFC is disabled for non-FM; SINGLE for the value differences |
| 5.9 | The BK4829 has no AM modulator: PTT on an AM channel is refused; AM transmit is not available. | [S0083 manual/15-transmitting.md#L102] | SINGLE |
| 5.10 | Writing the BK4819 compander ratio tables into REG_28/REG_29 on a BK4829 misprograms the RX/TX AF noise gate and HPF1; on the BK4829 the compander has only REG_31<3>. | [S0005 App/driver/bk4829.c#L933-L940] (K1 comment), [S0274 App/driver/bk4829.c] | SINGLE (two forks of the same lineage) |

## 6. AM demodulator saturation and AGC workarounds

- The OneOfEleven/egzumer lineage has a software "AM fix" that dynamically adjusts the front-end gains (the REG_10 fields: LNA short, LNA, mixer, PGA) in AM mode to avoid AM demodulator saturation; the author states this is only an attempt "until someone works out how to properly configure the BK chip". [S0003 am_fix.c#L19-L21], [S0003 am_fix.c#L48-L80], [S0003 README.md#L111] SINGLE
- K1 sources fix the AGC at a given gain index with REG_7E; the field layouts differ between BK4819 and BK4829 drivers. See the AGC page; here only the existence of the workaround is recorded. [S0005 App/driver/bk4829.c] SINGLE
- A BK4829 radio forum report says SSB receive works on BK4819 radios but "SSB is not implemented on the BK4829" in the RT-920/RT-950 Pro; the Ferrite manual says chip 1 hears both sidebands through its baseband route and therefore offers no SSB. [S0414], [S0313], [S0083 manual/20a-hf-mode.md#L67] SINGLE each

## 7. BK4829-versus-BK4819 behavioural observations

| # | Observation | Where seen | Conf. |
|---|---|---|---|
| 7.1 | REG_40 deviation: the BK4819 value 0x1470 gave only about +/-2.0 kHz on a BK4829 (UV-K1); 0x19FC gave about +/-4 kHz, a bit more gives +/-4.5 kHz. | [S0436] | SINGLE (SDR measurement) |
| 7.2 | REG_59 bit 13 enables a hardware FSK scrambler: copying the BK4819 AirCopy value 0x2868 makes the preamble pseudo-random on air; 0x0868 sends clean 1010. | [S0436] | SINGLE |
| 7.3 | The FSK modulator behaves AC-coupled: deviation is present only on bit transitions, so runs of identical bits flatten to zero deviation; a standard POCSAG pager cannot decode it. | [S0436] | SINGLE (SDR measurement) |
| 7.4 | FSK 2400 / MDC2400 / FFSK 2400 reportedly need Beken's proprietary macros per the BK4829 application note; documented mode bits alone do nothing; transmission of FFSK1200/2400 (REG_58 mode 011) produced nothing. | [S0005 App/driver/bk4829.c#L1099-L1110] | SINGLE |
| 7.5 | Squelch open/close delay fields are REG_4E[15:12] and [11:8] on the BK4829 (start-up 0x3815), not bits 13:11 / 10:9 of the BK4819 drivers; a BK4819-style write cleared the close delay. | [S0083 manual/12-squelch.md#L69] | SINGLE (BK4829 register table) |
| 7.6 | CTCSS scan read-back scale: the BK4829 reads about 20.38 counts per Hz (88.5 Hz read as 87.3) whereas BK4819 firmware divides by 20.64888 (multiplies by 4843/10000). | [S0083 manual/22-tone-search-counter.md#L31], [S0005 App/driver/bk4829.c#L1573] | CONFLICT (see [C049](conflicts.md#c049)) |
| 7.7 | DCS: on the BK4829 REG_51 bit 13 means "transmit negative code"; with the bit clear a normal code is sent inverted, so a normal code needs it set; receive polarity is reported in REG_0C bits 14 (positive) and 15 (negative). | [S0083 manual/16-tones.md#L67-L70] | SINGLE |
| 7.8 | The chip's default receive audio level (REG_48 = 0xB3FF) is "8 dB hotter and distorted" in a real radio; stock writes 0xB2BF. | [S0083 manual/32-sound.md#L32] | SINGLE |
| 7.9 | REG_64 (mic level) reads before the gain stages: it showed 108-112 silent at several mic-gain settings with a speaker mic while noise on air rose by 22 dB. | [S0083 manual/15-transmitting.md#L87] | SINGLE |
| 7.10 | Mic gain steps REG_7D[5:0] are 0.5 dB each (0x00-0x3F); extra gain beyond the field comes from the pre-emphasis gain REG_2C[5:0] (about 1 dB per count on the bench). | [S0083 manual/18-vox-mic.md#L49-L52] | SINGLE |
| 7.11 | The K1 firmware writes extra init registers "aligned with stock BK4829 firmware" (REG_07 0x61CE, REG_10-14 AGC 0x0318/0x033A/0x03DB/0x03DF/0x0210, REG_1C/1D/1E/1F, REG_28 0x0B40, REG_29 0xAA00, REG_2A 0x6600, REG_2C 0x1822, REG_2F 0x9890, REG_37 0x9D1F, REG_3E 0x94C6 ...); several differ from the K5 values. | [S0005 App/driver/bk4829.c#L109-L200] | SINGLE (values), see the init sequence page |
| 7.12 | The BK4829 RF table gaps: a K1 maintainer notes the code excludes 630-840 MHz while the datasheet gives 580/760 limits; 620-840 MHz can be reached by stepping across the gap in the spectrum view. | [S0430], [S0275 p.13] | SINGLE |
| 7.13 | A BK4829 K1 maintainer: the RAW/BYP experiments on the BK4819 relied on undocumented settings; no equivalent behaviour was found on the BK4829. | [S0433] | SINGLE |

## 8. Forum measurements, BK4819 versus BK4829

Receive sensitivity tables posted on 4pda for radios built on the two chips (dBm values at a stated SINAD-less "squelch 1" opening, typed by the posters; no calibration details).

- RT-920 (BK4829): 18 MHz -120, 21 MHz -121, 27 MHz -123, 30 MHz -125, 50 MHz -118, 75 MHz -115, 100 MHz -122, 145 MHz -125, 155-175 MHz -130, 200-225 MHz -130, then a weaker region at 275-299 MHz (about -105 to -103 dBm) with recovery to -130 dBm at 301 MHz and above [S0417]. SINGLE
- RT-880 / UV-98 Plus (BK4819): 18 MHz -101, 21 -113, 27 -122, 30 -125, 50 -101, 75 -104, 100 -114, 145 -124, 175 -123, 200 -119, then a deep dip 225-259 MHz (-108 to -80) and recovery from 265 MHz (-106 up to -122 at 350 MHz) [S0418]. SINGLE
- The poster attributes the dip to a filter for the 2 m band followed by the 70 cm band filter, and concludes that BK4819 is behind the BK4829 radios; no register measurement is involved [S0418]. SINGLE
- TK11 thread: a user finds channel A (BK4829) less predictable than channel B (BK4819) for squelch on the same frequency, a K5 receiving weak signals better than either; cause unclear (software or board) [S0414]. SINGLE
- An RT-860 thread answer says the Beken chip does not support the missing 620-840 MHz band, hence the receive hole [S0421]. SINGLE (hearsay)

## 9. FD6818 / FD6818B compatible clones (register-compatibility notes only)

Scope: only what bears on BK4819/BK4829 register compatibility. Hardware roles are not repeated here.

| # | Observation | Where seen | Conf. |
|---|---|---|---|
| 9.1 | A Baofeng DM-32/DM-32UV firmware verified on a real unit that FD6818 reset defaults equal the BK4819's: REG_71 0x8517, REG_72 0x2854, REG_44 0x9009, REG_45 0x31A9, REG_74/75 0xF50B; REG_30 TX 0xC1FE and RX 0xBFF1, REG_37 0x1D0F and the AGC table REG_10-14 are the BK4819's typical values; register meanings follow the BK4819 manual. | [S0208 docs/fd6818-registers.md#L3-L5] | SINGLE |
| 9.2 | The FD6818 CTCSS scale equals 20.64888 as in the BK4819 (crystal taken as 13 or 26 MHz). | [S0208 docs/fd6818-registers.md#L13], [S0173 docs/spec/hardware-dm32.md#L1035] | MULTI |
| 9.3 | The FD6818 and the FD6818B are not register-compatible with each other; chip IDs 0x4819 (FD6818) and 0x4829 (FD6818B) are readable. The UV-K6/K61 and UV-5RM/5RH families use either. | [S0190 README.md#L12-L25], [S0249 README.md#L41-L42], [S0189 src/main.rs#L279] | MULTI |
| 9.4 | The FD6818B is close to the BK4829: a UV-5R Mini firmware calls its driver "FD6818B/BK4829 port" and reuses it for the BK4829; it notes FM receive registers differ from the Mini's stock init: REG_73 0x4681 against 0x6681, REG_3D 0x2AAB, REG_46 0x600A against 0x6050, REG_4F 0x2F2E against 0x2A28, REG_26 0x13A0, REG_4A 0x5430, REG_2C 0x1822 against 0x0022; none is a PLL/VCO or board setting. | [S0105 fw/native/mini_rf.c#L1], [S0105 fw/native/mini_app.c#L1968-L1972] | SINGLE |
| 9.5 | FD6818 uses its own microphone path and does not need the BK4819 FM-PTT; its REG_47 high bits differ: DM-32 firmware writes 0x7840/0x7040 for tone start/stop in one capture but its own build uses 0x6042/0x6142 and changes only bits 11:8. | [S0208 docs/fd6818-registers.md#L35-L37] | SINGLE |
| 9.6 | FD6818B RSSI (REG_0x67[8:0]) is described as half-dB steps above -174 dBm, while the K5-lineage conversion is raw/2 - 160 dBm and one UV-5RM port uses raw - 170 after halving; the offsets disagree by a few dB. | [S0439 c/common/radio_api.h#L45], [S0105 fw/native/app_shared.h#L51], [S0125 docs/HARDWARE.md#L128] | CONFLICT ([C042](conflicts.md#c042)) (unresolved; RSSI topic) |
| 9.7 | The BK4829/FD6818B native 4800-baud FSK FIFO (REG_5F) and live mid-TX REG_70 gain changes are proven separately on FD6818B but not combined. | [S0249 external_findings.md#L20] | SINGLE |
| 9.8 | The DB25-D PRO uses BK4819 where older batches used FD6818; one firmware image identifies each by reading register 0. | [S0173 docs/spec/hardware-db25d.md#L33], [S0173 docs/spec/hardware-db25d.md#L196-L206] | SINGLE |

## 10. Forum and blog field notes (band extension, TX limits)

All SINGLE: one post or one article each, measurements typed by the poster, no calibration details.

| # | Observation | Source | Conf. |
|---|---|---|---|
| 10.1 | A forum poster working from the RT-890 firmware lists the chip's coverage as 18-660 MHz and 840-1300 MHz; the RT-890 firmware uses only 100-520 MHz of it, with extra software limits on transmit. | [S0332] | SINGLE |
| 10.2 | RT-890 splits receive into a "low" and a "high" path at about 240 MHz; the path is switched by BK4819 GPIO outputs, as on the UV-K5, not by six filters as first guessed. The RT-890 keeps band-dependent tables for squelch and PA bias in its SPI flash; the UV-K5 has only an 8 KB EEPROM. | [S0332] | SINGLE |
| 10.3 | After an RT-890 firmware patch to widen the range, a poster reports that receive works up to the new edges except exactly 630 MHz, which did not work (he guesses a hard chip limit); frequencies just below it did. The stock synthesiser constant equals 4 x 630 MHz ([common/frequency-synthesis.md](common/frequency-synthesis.md)), which would fit a limit there, but nothing proves it (INFER). | [S0332] | INFER |
| 10.4 | The same thread notes that the UV-K5 init writes two undocumented registers, REG_49 = 0x2A38 (reset 0x2830) and REG_7B = 0x8420 (reset 0xAE34), also written by RT-890; the RT-890 additionally rewrites REG_1E (0x4C58 from 0x4C51), REG_2A (0x4F18 from 0x4711), REG_53 (0xE678 from 0xE66C), REG_2C (0x5705 from 0x5B05), REG_4B (0x7102 from 0x7100), REG_77 (0x88EF from 0xA8FF), REG_26 (0x13A0 from 0x33B0). The poster observes that REG_4B differs only in a single bit (bit 1). The reset values quoted agree with the vendor default table (see the register pages). | [S0332] | SINGLE |
| 10.5 | A UV-K5 modified for 27 MHz CB (25.165-30.105 MHz) reports that stock transmit at 27 MHz is at most about 2 mW with strong harmonics; the modified firmware raises the chip's PA output for that band, changes FM deviation for narrow and wide, changes the DSP audio filter settings for RX and TX and removes the squelch tail. Receive "AM/DSB" is a workaround on the FM chip and a transmit shift of 3.5 kHz lets the far end hear it on AM. With RF-path changes the poster quotes 5-5.5 W at 7.8 V, sensitivity about -120 dBm (stock about 0.9 uV, modified about 0.15 uV), squelch level 1 opening at -125 dBm. Calibration power bytes (LOW 0.5 W / MID 2.5 W / HI 5 W targets) are edited in the calibration file. | [S0321] | SINGLE |
| 10.6 | A UV-K5 modified for 23 cm (firmware 1260-1300 MHz): the poster removed the first (driver) transistor of the PA chain because the firmware raises the chip's output power for the band; deviation is stored in the calibration as a value 0-3800 with 1450-1500 as default; about 20 kHz deviation was used; the ExtMOD variant widens the receive audio path to about 5.5 kHz. Reported: receive about -122 dBm, up to 30 dBm out with careful tuning (1 W at the HI menu setting); another builder reports 1.48 W at 8 V and squelch opening at -122 to -123 dBm, 12 W after an external PA. Stock sensitivity at 23 cm is about 50 uV before the receive-path retune. | [S0424] | SINGLE |
| 10.7 | In the same thread: "AM/FM/SSB/RAW/BYP" modes are claimed to work across 15-1338 MHz in one firmware; another poster says the SSB there is really double-sideband on both receive and transmit and that no true SSB exists; wide broadcast FM reception in the menu uses a separate receiver chip (BK1080), while typing the same frequency in the normal receiver uses the narrow FM channel of the BK4819, whose design target is narrow-band walkie-talkie FM (hardware cap, not firmware). | [S0424] | SINGLE |
| 10.8 | A user reports that firmware with the spectrum feature is slow to switch between RX and TX (turn-around figures for K6 firmware: [bk4819/features/modulation.md](bk4819/features/modulation.md)). New UV-K5 batches reportedly ship with a PY32F030 microcontroller instead of the DP32G030. | [S0424] | SINGLE |
| 10.9 | A hobby blog states the BK4819 as 18-660 MHz and 840-1300 MHz with 6.25/12.5/20/25 kHz channel spacing and notes the UV-K5 uses a single untuned driver and PA into diode-switched filters; the chip itself has high integration so only the front-end parts change for a band retune. | [S0341], [S0351] | SINGLE |
| 10.10 | A forum poster states AM and SSB transmit does not work on the BK4819/BK4829 even with hardware changes (FM transmitter only), and another quotes the BK4829 short-form datasheet as needing about 0.3 ms to set a transmit frequency, so slow FSK-style modes (such as FT8 tones) are feasible from the host; no register evidence given. | [S0450] | SINGLE (opinion) |

## 11. Open items

- The Chinese 2400 baud macros (7.4), REG_33 bit 7 (3.3) and the REG_33[15:14] claim (3.4) have no vendor explanation.
- Settling times (4.2, 4.3) are measured on different radios and AGC settings; no source gives a datasheet figure for RSSI settling.
- Whether the BK4829 "RAW/BYP" routes exist is unanswered (7.13).
