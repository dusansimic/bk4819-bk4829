# Phase 2 — Code lineage

Canonical code sources and their derivation. Duplicate clusters list how many repos/forks share an equivalent chip driver.

## Quansheng UV-K5/K6 (BK4819, DP32G030) lineage

## J1a lineage: Quansheng UV-K5/K6 (DP32G030 + BK4819) code sources

Canonical repos only. `[Sxxxx]` = existing catalog id; `[new]` = fork candidate added by this patch.

```
DualTachyon/uv-k5-firmware [S0001] - root: stock-derived BK4819 driver, DTMF, AIRCOPY FSK, scramble, VOX
|- OneOfEleven/uv-k5-firmware-custom [S0002] - AFC/AGC tables, CTCSS/CDCSS tails, TX deviation, MDC1200 FSK, panadapter
|  `- egzumer/uv-k5-firmware-custom [S0003] - merge with fagci spectrum; AM fix, spectrum, REG_7E AGC helpers
|     |- armel/uv-k5-firmware-custom (F4HWN) [S0004] - REGA ZVEI precomputed reg values, filter/AGC tweaks
|     |  |- joaquimorg/uv-k5-firmware-custom [S0257] - messenger FSK, roger/CW-ID/Apollo tone sequences
|     |  |- nsnw/uv-k5-minimal [S0155] - from-scratch RX-only firmware, compact driver
|     |  |  `- nsnw/uv-k5-aprs [S0154] - APRS AFSK1200 via FSK regs
|     |  |- igimalek/FW-SU75-K5V1 [S0100] - Robzyl-style AGC tables, REG_32/54/55/75
|     |  |- bcanata/uv-k5-firmware-ta1js [S0051] - minimal APRS AFSK + mic OOK probe
|     |  `- krisfail/uv-k5-firmware-custom-jp [new] - REG_7E AGC fixed-index encoding
|     |- kamilsss655/uv-k5-firmware-custom [new] - FSK messenger, AGC table tweaks, BK1080 tuning
|     |- losehu/uv-k5-firmware-custom [S0128] - MDC1200 TX/RX regs, messenger FSK, reg-group init
|     |  `- hoanb1/uv-k5-firmware-custom [new] - RS41 radiosonde RX register setup
|     |- phdlee/uvk5cec [S0163] - HS register access, CDCSS/CTCSS enable, CEC digital
|     |  `- atsunatsu/linear-k6-ft4 [S0049] - FT4 TX via REG_71 symbol frequency words
|     |- mobilinkd/uv-k5-firmware-custom [new] - digital-TX path (REG_47/7E/2B/40, ALC/MIC AGC off)
|     |  `- M0LTE/quansheng-packet [S0131] - named-bitfield digital TX, TxOn sequence
|     |- sfotis/uv-k5-firmware-ssbtx [new] - SSB TX deviation via REG_40
|     |- bg7nzl/uv-k5-v1-firmware [S0052] - APRS/CAT/digital modes, FSK regs
|     `- Tokeloshe/vuurwerk-firmware [S0201] - REG_13 gain staging heartbeat
|- fagci/uv-k5-firmware-fagci-mod [S0081] - spectrum, OOK, SetModulation (REG_3D), am_fix
|  |- Alexuresp/PUNKTRACKER_2.5 [S0042] - REG_6D AFC offset readout
|  |- angelllive/uv-k5-v2-fagci-port [S0044] - K5 V2 (PY32F030) bk4819-bus layer
|  |- spm81/MCFW_UV-K5_Open_Source_Firmware [S0191] - TX-mute sequence variants, messenger
|  `- fagci/uvk5-fagci-reborn [S0238] - rewritten C driver + C++ ijv-bk-driver
|     `- fagci/s0v4 [S0248] - REG_36/51/74 changes, AFC, FSK FIFO helpers
|        `- fagci/hawk5 [S0075] - s0v4 successor, fresh init variants
|- fagci/quansheng-uv-k5-fazotron-fw [S0078] - C++ rewrite, symbolic regs
|- joaquimorg/UV-KX [S0233] - FreeRTOS C++ rewrite, new reg header
|- tsujamin/uv-k5-firmware [new] - FSK modem with named REG_58/59 bitfields
`- bricky149/uv-k5-firmware [new] - early MDC1200, adopts mobilinkd digital TX

Independent / non-derived:
- gabizro/opensheng [S0086] - from-scratch bk_* driver (fsk/5tone/dtmf/scan/spi)
- qshosfw/hermes [S0169] - Hermes Link AFSK1200 register map docs (MDX), no driver
- rzwcl/K6-LBJ-RX [S0185] - K6 BK4819 FIFO adapter / FSK research notes
```

Parent corrections: S0003 S0001 -> S0002 (README: merge of OneOfEleven + fagci mod); S0004 S0001 -> S0003; S0081/S0078 set to S0001; S0238/S0248/S0075 chain set (reborn -> s0v4 -> hawk5).

### Duplicate clusters

Existing catalog entries marked duplicate: 39. Fork candidates skipped (K5 slice, not catalogued): 252. Added as canonical: 7.

| Canonical | Catalog dups | Skipped forks | Notes |
|---|---|---|---|
| S0003 egzumer | 12 (S0056, S0090, S0091, S0171, S0094, S0113, S0118, S0121, S0138, S0161, S0210, S0222) | 82 | includes the f7fea5 cluster (phdlee/nicsure dock: only EnableCDCSS/CTCSS added) |
| S0004 armel | 7 (S0067, S0074, S0137, S0143, S0146, S0199, S0209) | 45 | mostly BK1080 limit tweaks / translations |
| S0128 losehu | 6 (S0054, S0097, S0102, S0126, S0188, S0253) | 38 | Chinese forks (register-group refactor only); S0102 = MDC1200 post-ID software features |
| kamilsss655 | 2 (S0062, S0250) | 32 | joaquimorg messenger/PMR cluster (237ab1) |
| S0002 OneOfEleven | 4 (S0178, S0181, S0219, S0220) | 22 | S0181 / pdrbsts = older 1o11 snapshots |
| S0001 DualTachyon | 2 (S0087, S0241) | 18 | ArtrixTech, chfour, manujedi etc. add no new register writes |
| S0081 fagci-mod | 3 (S0103, S0213, S0251) | 14 | DTMF coeff literal forms only |
| S0257 joaquimorg | 0 | 1 | |
| S0191 MCFW | 1 (S0252 matoz) | 0 | |
| S0163 phdlee | 1 (S0203) | 0 | |
| S0248 s0v4 | 1 (S0072) | 0 | |

Irrelevant (13): S0006, S0007, S0008 (binary collections), S0120, S0127, S0164, S0179, S0194, S0231, S0239, S0243, S0244, S0260.

Left untouched (not mine / unsure): S0109 jewelux K5 ARDF (bk4829.c + PY32, likely J1b), S0215 Delta-Firmware (K1+K5, GPL, likely J1b), S0163-like K1 forks, S0197 NUSA APRS (binaries + app files, no driver diff available), S0200 Tempest (Retevis HA1G), S0089 tp69-lvgl (reuses opensheng driver on another device), S0116/S0246 (Rust), S0009/S0101 (standalone library), S0228/S0229/S0258/S0259/S0254 (tools/wiki).

## BK4829 and non-Quansheng devices

## J1b lineage (non-DP32G030 code sources)

Ids S05xx = new fork entries (S0517-S0523 once applied; order as in patch: mentanah, Elwimen, briand, dikei100, krisfail, superogira, deltafw).
[C] canonical, [D] duplicate. Licenses in parentheses; GPL/AGPL/PolyForm flagged.

### 1. UV-K1 / UV-K5 V3 (PY32F071 + BK4829) family
```
S0004 armel/uv-k5-firmware-custom (K5, J1a)
 └─ S0005 armel/uv-k1-k5v3-firmware-custom [C] (Apache-2.0) K1 root: bk4829.c, bkreg explorer
     ├─ S0274 Gogu-Qs/GOGUFW-UV-K1-Messenger [C]  BK4829-vs-BK4819 compander note, RDS probe
     ├─ S0142 N7SIX/ApeX-Edition [C]  MDC1200 TX/RX via FIFO regs
     ├─ S0124 LerwinB/uv-k6v3-aprs [C]  AFSK via tone regs
     ├─ S0135 MCKero6423/..-cw-sat [C]  true-CW TX path
     │    └─ (briand/..custom [C, new]  CW modulator + 6.25k/1.7k filters)
     ├─ mentanah/..custom [C, new]  bk4829-regs.h (272 regs, fields) from Beken table
     ├─ Elwimen/quansheng-k5v3-firmware [C, new]  Renode PY32+BK4819 model
     ├─ dikei100/F4HWN-Fusion-Digital-test [C, new]  digital-mode setup
     ├─ krisfail/..-jp [C, new]  SetAGCFixedIndex (REG_7E)
     ├─ superogira/..custom [C, new]  APRS RX mode, CW tones REG_70/71/72
     └─ qshosfw/deltafw-k1-k5v3 [C, new] (GPL-3.0)  restructured tree, different init values
          └─ S0215 x3n01d/Delta-Firmware-Custom [D] (multiboot only)
```
Independent K1 stacks (not forks of S0005): S0076 fagci/k1-fw [C] -> S0077 fagci/k1-scaner [C]; S0170 qshosfw/kern [C] (GPL-3.0, Rust); S0132 machshev/afik [C] (Rust, K1+K5 adapters); S0095 uv-k10pro [C] (MIT); S0237 D10S spectrum [C]; S0129 lsongdev/uvk6-reborn [C] (AGPL-3.0, from fagci/hawk5 S0075 which is J1a); S0136 uv-k5-v3-emulator [C] (QEMU model); S0068 dusansimic/k5core [C] (+S0069 RT-470X fork [C]).
Teardown/RE: S0046 armel/k1-teardown [C] (annotated stock K1 firmware).

### 2. Radtel RT-950 / RT-950 Pro (AT32F403A, dual BK4829)
```
S0096 Hertzz58/Radtel-RT950-Pro-Firmware [C] (GPL-3.0)  61-op stock init table
 ├─ S0214 wizado7/Radtel950 [D] (GPL-3.0, UI over S0096 driver)
 ├─ S0147 nicsure/nicAI950 [C] (GPL-2.0)  independent compact tables
 │    └─ S0148 nicAI950_gcc [D]
 ├─ S0084 FerriteFW/ferrite [C] (PolyForm-NC)  Rust bk4829 driver + stock-derived values
 │    └─ S0088 galenoferreira/cyndaquil [C] (PolyForm-NC)  local-beep registers
 │    S0083 FerriteFW/docs [C]  bench findings (REG_68 scale, REG_4E)
 └─ S0048 arodland/radtel950-sotto [C]  AFSK DV measurements
```
### 3. Radtel RT-890 / RT-880 / RT-860 / RT-470X / RT-1000 Pro
```
S0225 DualTachyon/radtel-rt-890-oefw [C] (Apache-2.0)
 └─ S0269 OEFW-community/RT-890-custom-firmware [C]
     ├─ S0268 omegatee/RT-890-APRS-GPS-Feat [C]  gain tables, RF path, TX deviation
     └─ [D] S0265 xawen, S0123 LCiccio, S0140 motorello, S0180 reppad, S0145 naskogb, S0177 rampa069, S0206 tschloeter
S0235 nicsure/nicFW890 [C]  independent driver (AT32)
S0080 fagci/rt880-fw [C];  S0079 fagci/rt860-fw [C]
S0070 dusansimic/rt470x-firmware [C] (stock RE docs) ;  S0068 k5core -> S0069 rt470x-custom-firmware [C]
S0065 Radtel-rt-1000-pro [C] <-> S0195 ssjrocks/talkpod-super-firmware [C] (sibling drivers)
```
### 4. Talkpod / Retevis / DM32 / others
```
S0108 Jamie793/A36Plus_Radio [C] (MIT, Talkpod A36Plus)
S0211 visionik/c62-analysis [C] ; S0157 OE3ANC/oe3anc-ht [C] (GPL-3.0, Retevis C62)
S0173 RadioFoundry/RadioFoundry [C] (MIT, DB25-D / DM-32UV)
 └─ [D] S0093 DM32Plus, S0186 DM32Mayhem, S0187 P32, S0174 dm32-m17, S0064 DM32-nxdn-p25
S0274 -> [D] S0217 xsystemgr/RFastic (FSK modem copy)
S0125 limehawk/td-h3-fw [C] (TD-H3)
```
### 5. Standalone libraries / MCU-agnostic / RE
S0009 TinyRT BK4819 Arduino [C] (+[D] S0101 INDIAJULIETVICTOR/BK4819); S0040 agrif/uvk5-rust bk4819 crate [C]; S0116 Kezii/rQuansheng [C] (GPL-3.0); S0144 Pilot-Kit-Box ESP32-P4 airband [C]; S0224 STM32F103 demo [C]; S0136 / S0092 emulators [C]; S0059 Dennisman219/cfw [D] -> S0005; S0234 [C low] (K6 notes, maybe J1a).

### 6. FD6818 / BK4819-compatible clones (chips: related)
```
S0189 sophiel-meow/bf-5rh-firmware-open [C] (GPL-3.0)
 └─ [D] S0107 UV-5RM-Radio-Mod, S0106 PLUS, S0277 pkkshadow, S0114 k5njm/uv-5rm-research
S0190 sophiel-meow/bf-k61-firmware-aura [C];  S0439 baitisj/blowfang [C];  S0249 tcarwash/flux_radio [C];  S0208 va3bpf/OpenDMR [C];  S0105 UV-5R_MINI_RADIO_MOD [C] (BK4829 variant)
```

### Duplicate clusters
| duplicate_of | members |
|---|---|
| S0005 | S0050, S0066, S0071, S0073, S0082, S0098, S0099, S0104, S0112, S0115, S0134, S0162, S0167, S0183, S0216, S0221, S0059 (+69 uncatalogued forks of armel K1 skipped: only cosmetic/stale diffs, e.g. cluster fb1b87f28a x17, 3036c3ae9e x11, b9ddf99b8a x7, 6f7cd440a6 x6, ea848fa1be x5) |
| S0142 | S0038, S0141 |
| S0269 | S0265, S0123, S0140, S0180, S0145, S0177, S0206 |
| S0173 | S0093, S0186, S0187, S0174, S0064 |
| S0189 | S0106, S0107, S0277, S0114 |
| S0009 | S0101 |
| S0147 | S0148 |
| S0096 | S0214 |
| S0274 | S0217 |
| S0234 | S0444 |
| qshosfw/deltafw (new) | S0215 |

Irrelevant (38): hardware-only, apps, user manuals, binary packs, web tools. Left untouched (K5/DP32G030 tooling, assumed J1a): S0117 S0119 S0122 S0158 S0163 S0164 S0168 S0179 S0193 S0197 S0198 S0200 S0205 S0223 S0226 S0227 S0229 S0231 S0232 S0240 S0242 S0243 S0244 S0246 S0247 S0254 S0255 S0261 S0262 S0263 S0264 S0075 S0238 S0248.
