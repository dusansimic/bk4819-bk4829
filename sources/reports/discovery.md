# Phase 1 — Discovery report

Generated 2026-12-01. Workers W1–W7 (parallel subagents). Fragments merged into `sources/catalog.yaml` (URL-normalized dedup); 339 fork-network leftovers in `fork-candidates.yaml`.

Known limitations: web search tool ignored `site:`/`OR` operators; GitHub code search capped at 100 hits/query and rate-limited; reddit.com blocked for crawler; fccid.io / fcc.report returned 403; aggregator PDFs (alldatasheet, datasheet4u) behind captcha; prkele.prk.tky.fi offline.

## W1

## W1 (GitHub) queries

Code search returns max 100 hits/query, dominated by large repos (phdlee/uvk5cec, armel/uv-k1-k5v3-firmware-custom); unique-repo counts are therefore lower bounds. Code search is flaky for long loops (background shell died once; re-run).

### Round 1 (93 unique code-hit repos)
Repo search (`gh search repos --limit 100`, results: count): bk4819 9, bk4829 2, uv-k5 100, uvk5 53, uv-k6 47, uv-k1 82, uv-k5v3 22, quansheng 100, rt-890 31, rt890 5, "uv-k5 firmware" 27, tk11 61, "k5 spectrum" 0, "bk4819 driver" 0, "uv-k5 reverse" 0.
Code search (all hit 100 cap unless noted): BK4819, BK4829, bk4819.h, BK4819_WriteRegister, BK4819_ReadRegister, BK4829_WriteRegister (1), BK4819_REG_, bk4819-regs, BK4819_SetFrequency, BK4829_ (reported as bk4829 hits).
New unique: 93.

### Round 2 (+99 -> 192 code repos; >100% growth)
Code: bk4829 (100), bk4819.c (100), bk4829.c (100), bk4829.h (54), BK4829_SetFrequency (1), BK4829_ReadRegister (1), BK4819_SetAF, BK4819_Init, "BK4819 language:{Python,Rust,Markdown,JSON,C++,Go(0),JavaScript(16),Text(41)}", "BK4819 filename:README.md", "BK4819 filename:.pdf" (0), CHIRP (0), FSK (53), ghidra (0), emulator (0), datasheet (23), "register map" (3), SPI (10), Arduino, ESP32/STM32/PY32/SDR (0), "BK4829 language:{Markdown,Rust,Python,C}", REG_30/3F.
Fork networks (`repos/X/forks`): DualTachyon/uv-k5-firmware 66, OneOfEleven 53, egzumer 414, armel/uv-k5-firmware-custom 168, armel/uv-k1-k5v3-firmware-custom 207, losehu 180, kamilsss655 58, RE3CON 2, fagci/uv-k5-firmware-fagci-mod 48; DualTachyon/rt-890-firmware 404 (repo is radtel-rt-890-oefw; no forks pulled). 1196 forks -> 340 with pushed-created >1 day (339 after removing ones that are full entries).
README link harvesting (egzumer, armel, OneOfEleven, losehu, kamilsss655, fagci/k1-fw, spm81 MCFW, qshosfw/kern, FerriteFW/ferrite, DualTachyon): 29 links -> ~15 extra repos (curated).
Owner listings: fagci, kamilsss655, DualTachyon (descriptions only).
Extra repo searches: rt-950 36, "radtel rt950" 5, uv-k10 5, uvk5cec 5, "k5 firmware custom" 9, dp32g030 7, ruyage 3, "uv-k5 aprs" 1, rt-890 firmware 2 (rest 0).

### Round 3 (+27 -> 219 code repos, ~12% but ~15 of the 27 were noise/blacklisted)
Code: BK4819 extension:{ino 7, cpp, py, rs, md (100 each), txt 56, json 42, html 35, ts 1, xml 4, yaml 4, csv 22, s 2, ld 0, sch 0, kicad_sch 6}, BK4819_GetRSSI, _SetFilterBandwidth, _PrepareFSKReceive, _SetCDCSSCodeWord, _EnableTXLink, _RX_TurnOn (100 each), size:<1000, size:1000..3000, BK4829 extension:{c, md, py 100; h 61; json 14; txt 35; toml 9; yaml 0}.

### Round 4 (stopped; discovery via other methods)
Topic searches: bk4819 4, bk4829 0, quansheng 54, uv-k5 40, uvk5 9, uv-k1 15, radtel 11.
Issues search BK4819 (100) / BK4829 (58): notable repos fagci/s0v4 (BK4819_GetRSSI issue), tcarwash/flux_radio (FD6818B/BK4819-clone TX FIFO/REG40), amoxu/Baofeng-UV-5RM-5RH-RE, piotr022/UV_K5_playground.
Final: 235 entries in W1.yaml (21 curated from repo/README/topic discovery marked "unverified"), 339 fork leftovers in W1-forks.yaml. Noise filtered by hand from code hits (medical/finance/etc., BK9531).
Note: FD6818B (BK4819-compatible clone, used in DM-32UV, TD-H3, UV-5RM etc.) hits are included with chips [bk4819] and noted.

## W2

## W2 queries (WebSearch standard unless noted; counts approximate, relevant = BK4819/4829-related)
Round 1 (total 23 unique relevant new)
- BK4819 驱动 寄存器: 9 results, 0 relevant
- site:gitee.com BK4819: 15 results, 0 relevant
- BK4829 对讲机 寄存器 驱动: 9, 4 new (damodev csdn x2, code.popov.link bk4819.c)
- BK4819 规格书 数据手册 博通: 9, 1 new (szlcsc pdf)
- BK4819 gitlab OR codeberg OR sr.ht OR gitea: 16, 0 relevant
Round 2
- Quansheng UV-K5 BK4819 CSDN: ~20, 6 new (cnx, spectrum, oarc, alldatasheet...)
- BK4819 对讲机 方案 单片机 STM32 驱动: 9, 2 new (aliexpress wiki, csdn)
- code.popov.link uv-k5-firmware bk4819: ~18, 2 new (rtl-sdr tag, hackaday)
- BK4829 UV-K1 UV-K5 V3 radio chip: ~20, 0 new; no BK4829 source found
- BK4819 bilibili/oshwhub/amobbs/elecfans: 10, 0 new
- (extended) BK4819 寄存器 对讲机 逆向 UV-K5 博客: 9, 6 new (csdn x3, pttcn, bg7bag, mastodon, jasonsblog)
- BK4819 datasheet pdf register description Beken: ~18, 0 relevant (other Beken chips)
- BK4829 Beken transceiver datasheet: ~18, 0 relevant
Round 3
- BK4819 编程应用笔记 V3 中文: 9, 0
- BK4819 BK4829 对讲机 cnblogs/zhihu/21ic/eeworld: 9, 0
- BK4829 UV-K5 V3 泉盛 UV-K1 射频芯片: 8, 1 new (zhihu)
- BK4819 gitee 开源 对讲机 固件 UV-K5: 9, 1 new (gitee TinyRT/BK4819)
Round 4 (<5% new -> stop)
- gitcode BK4819 ... PCB reverse engineering: 18, 0 new non-GitHub
- BK4819 Arduino library ... gitee/gitcode/codeberg: ~16, 1 new (popov bk4819.h)
Notes: WebSearch ignores site:/OR operators; no BK4829-specific page found anywhere; no gitlab/codeberg/sr.ht/bitbucket hits.

## W3

## W3 queries (search engine weak on exact part numbers; ~16 searches + ~12 fetches)
Counts: results returned / new unique relevant URLs added.
### Round 1
- BK4819 datasheet pdf: 16 / 0
- BK4819 programming guide register: 16 / 1 (EEVblog thread)
- BK4829 datasheet: 16 / 0 (BK4802N, BK4818 only; dropped)
- BK4819 规格书 数据手册 寄存器: 9 / 0 (BK4811B scribd dropped)
- UV-K5 schematic pdf BK4819: 15 / 1 (Hackaday)
### Round 2
- "BK4819" Beken datasheet V1 register leaked pdf github: 18 / 1 (hobbielektronika)
- "BK4829" Quansheng UV-K5 V3 OR UV-K1: 20 / 0
- BK4819 lcsc Beken BK4819 QFN-32: 20 / 1 (JLCPCB BK4829)
- Quansheng UV-K5 FCC ID internal photos: 16 / 3 (fcc.report XBPUV-K5, mentalDetector repo)
- RT-890 schematic BK4819 Radtel: 18 / 0
- Fetches: eevblog thread -> attachment (+2), gitee TinyRT repo -> 3 PDFs + folder (+4), hackaday -> repo (+1)
### Round 3
- "BK4819" Application Note v1.0 pdf: 15 / 0
- BK4819 datasheet github ... docs: 18 / 0
- BK4819 RF transceiver ... aggregators: 18 / 2 (gitee repo found here)
- "BK4819 Registers" OR "BK4819_Datasheet"...: 16 / 0
- BK4819 寄存器 说明 博通集成: 10 / 0
- fccid Quansheng XBP internal photos: 18 / 1 (fccid.io XBPTK11)
- qsl.net g0ftd ...: 18 / 2 (101010.pl, g0ftd sites)
- UV-K5 V3 / UV-K1 BK4829 schematic/teardown: 20 / 0
### Round 4
- prkele.prk.tky.fi BK4819 application note: 15 / 0
- BK4819 application note machine translated 101010.pl: 15 / 1 (hampager)
Stop: round 4 added <5% new. Not done: gh code search (rate-limited, 403), doc88/docin/wenku/scribd direct, bekencorp.com, octopart, alldatasheet direct fetch (WebSearch is US-only, poor on these).
Dead/blocked: fcc.report and fccid.io 403 to fetch; sites.google.com/g0ftd 404; Scribd only had BK4811B (out of scope).

## W4

## W4 queries
Search engine ignores site: operators and OR; domain filtering via allowed_domains was used. reddit.com blocked for crawler (API 400).
- Round 1 (12 queries incl. eevblog, elektroda, BK4829, 4pda/radiokot/cqham, mikrocontroller/funkbasis, reddit, domain-filtered variants): ~26 unique URLs
- Round 2 (6 queries: eevblog registers, elektroda Quansheng, hackaday.io/qrz, Chinese, RT-890, ES/IT/HU): ~10 new
- Round 3 (3 queries: multi-forum AM/spectrum, BK4829/K1 multi-forum, RU forums): ~6 new (about 15%); stopped due to diminishing returns/tool budget
Totals: 38 records. Not covered: reddit (blocked), Telegram, amobbs/eeworld/21ic, radioaficion, radiopassione, hobbielektronika (no hits), hamradio.me, dxzone, hackaday.io (no hits).

## W5

## W5 queries
Search tool returned few chip-specific hits; many rounds yielded repetitive results.
| Round | Queries | URLs gathered | New unique |
|---|---|---|---|
| 1 | BK4819 walkie talkie radio; RT-890 BK4819 firmware open source; BK4829 radio UV-K5 V3 PY32F071; UV-K1 teardown BK4829 | ~45 (mostly noise) | 14 |
| 2 | Baofeng/Senhaix/Retevis/Abbree/TIDRADIO/Zastone BK4819; BK4829 chip radio; BK4819 module arduino/ESP32/STM32; Chinese BK4819/BK4829 对讲机; fetches aklradio, hamradio.my, IU0VYT | ~40 | 10 |
| 3 | RT-880/890/470/950 teardown; Retevis C62; RT-880 firmware; fcc.report internal photos; Quansheng variants | ~55 | 7 |
| 4 | TK11 hardware; BK4819 Baofeng/Hamgeek/Socotran/Ruyage/Talkpod RE; fetches hackaday, talkpod, UV-5RM repos | ~35 | 5 (<5% threshold approached; stopped) |
Not found: Senhaix, Abbree, TIDRADIO, Zastone, Hamgeek, Socotran, Ruyage with BK4819 (no evidence); FCC internal photos with visible chip marking.

## W6

## W6 queries
### Round 1 (standard): 10 queries -> ~30 URLs
### Round 2 (extended): 4 queries -> ~10 new
### Round 3 (standard): 3 queries -> ~5 new (<15 pct)
Stopped after 3 rounds: few BK4819-specific pages; no YouTube URLs surfaced; no Ghidra/SVD found.
Total entries: 44

## W7

## W7 queries (gap-fill)

Gap 1 datasheets/registers (~105 entries, mostly per-repo file URLs)
- gitee api v5 git/trees recursive (TinyRT/BK4819): 3 PDFs + examples demo_v3/v7/v9/v10 (.ino)
- Downloaded+md5: gitee x3, qsl.net g0ftd BK4819.PDF (2195241 B, differs from gitee 2184266), aliyun BK4829 (1141650), EEVblog attach 2469533 (= App Note v1.0, md5 08ce9509), hobbielektronika 291458 (= BK2491 spec, irrelevant), ludwich66 wiki hardware/ (6 BK48xx PDFs)
- ludwich66 repo tree -> 6 docs incl. BK4829 DS-BK4829-E01, V3 app note Chinese + machine-translated
- gh api search/code: "filename:BK4819" (329), "filename:BK4829" (43), "BK4819 extension:pdf" etc (0: PDFs not code-indexed), doc-name phrase queries (BK4819_Datasheet_V1.0.pdf 4, DS-BK4829-E01 6, BK4819V3Registers_List 16, ...)
- git trees API scan of ~1150 repos (252 known + gh search repos for bk4819/bk4829/uv-k5/uv-k1/quansheng/beken/rt-890/rt-950/talkpod/a36/uv-5rm/tk11/uv-k6/radtel): ~64 PDF/doc copies of BK48xx docs
- Distinct blobs found (by git sha): Datasheet V1.0 22pp (8cad94b9), Datasheet variants 2010145/2195155/2195241 B, Datasheet v1.0 BEKEN 27pp 2021-09-22 (73c1eac6), Registers V1.1 (570710da), V3 Registers List 20201218 (735e2e9b), V3 Registers 20210428 (ab9cd6ff), App Note v1.0 (7fa0007d), V3 App Note Chinese (32a6f1a4) + EN MT (9639843c), Technical Reference Manual V1.0 44pp (b2bb78e7), BK4829 DS (cf2e5afc / f785f754 same size, diff bytes), BK4829 Registers Table 41pp (25ce9a39), 4829.docx (a05f77c7, AI-looking)
- prkele.prk.tky.fi (via mastodon.radio/@ftg + OpenRTX docRepository.md): host dead; Wayback has V1.01 = gitee V1.0 bytes
- alldatasheet / datasheet4u BK4819 + BK4829 pages found (PDF links captcha/403)
- Dead ends: 101010.pl and sites.google.com G0FTD (no new doc links), qsl.net g0nhf Chip Spec (404), bekencorp.com (not found), BK4829 DS on other mirrors beyond listed

Gap 2 FCC: web search w/ allowed_domains fccid.io/fcc.report: ~11 URLs. fccid.io/fcc.report/WebFetch return 403/Cloudflare, so exhibits not opened (chip naming unverified).
Gap 3 4pda/cqham/radiokot: 3 searches (ru): ~12 URLs, no register tables found.
Gap 4 Telegram: 3 searches + t.me/s scans of 8 channels: no chip docs (only fagci firmware/help PDFs, G106 manuals).
Gap 5 BK4829 anything: 4 searches + GraphQL Discussions search (4 queries): ~15 URLs (GH discussions/PRs, jh4vaj teardown, blowfang).

## W5 — device table

# W5 devices (BK4819 / BK4829)

| Device | Manufacturer | Chip | MCU | Other ICs | Source URL(s) | Confidence |
|---|---|---|---|---|---|---|
| UV-K5 (V1/V2) | Quansheng | BK4819 | DP32G030 (Puya-class M0; per secondary summaries) | 64KB EEPROM | https://hackaday.com/2024/04/23/reverse-engineering-the-quansheng-hardware/ ; https://hamradio.my/gogufw-uv-k1-messenger-quansheng-text-messaging-firmware/ | schematic RE (high) |
| UV-K5(8) / UV-K6 | Quansheng | BK4819 | DP32G030 (likely) | - | https://github.com/egzumer/uv-k5-firmware-custom (family) | claim, med |
| UV-K5(99) | Quansheng | BK4819 (assumed) | unverified | - | none found | low |
| UV-5R Plus | Quansheng | BK4819 | DP32G030 (likely) | - | https://github.com/egzumer/uv-k5-firmware-custom | claim, med |
| UV-K5 V3 | Quansheng | BK4829 | PY32F071 | - | https://hamradio.my/gogufw-uv-k1-messenger-quansheng-text-messaging-firmware/ ; https://github.com/armel/uv-k1-k5v3-firmware-custom | claim from firmware article, med-high |
| UV-K1 | Quansheng | BK4829 | PY32F071 | - | same as above | claim, med-high |
| TK11 | Quansheng | BK4819 (unverified) | unknown | - | https://fccid.io/XBPTK11 (no chip confirmation) | low |
| RT-890 | Radtel | BK4819 | AT32F421 (inferred from header file) | SPI flash | https://github.com/xawen/RT-890-custom-firmware ; https://github.com/M7OCM/890 ; https://github.com/DualTachyon/radtel-rt-890-oefw | firmware code (med-high) |
| RT-880 / RT-880G / iRadio UV-98 Pro | Radtel | BK4819 (unconfirmed) | unknown | - | https://community.allstarlink.org/t/radtel-rt-880-development/23813 | low |
| RT-950 Pro | Radtel | BK4829 x2 | AT32F403A | SI4732, ST7789V, MX25L1606E | https://github.com/Hertzz58/Radtel-RT950-Pro-Firmware ; https://hamradio.my/ferrite-firmware-radtel-rt-950-pro/ | firmware code (high) |
| C62 | Retevis | BK4819 | CSK6011B | - | https://www.rtl-sdr.com/decoding-tetra-voice-on-a-retevis-c62-handheld-with-custom-openrtx-firmware/ | claim, med |
| RA89 | Retevis | BK4819 | unknown | - | https://www.radioranked.com/radios/retevis-ra89 | review claim, low |
| UV-5RM / UV-5RH (BK4819 variants) | Baofeng | BK4819 | AT32F421C8T7 (SYN2A-000) | XMC 25QH16 flash | https://github.com/amoxu/Baofeng-UV-5RM-5RH-RE | RE project, high |
| A36SE / A36plus | Talkpod | BK4819 | AT32F421 | BK1080, 2MB flash | https://github.com/ssjrocks/talkpod-super-firmware | firmware+notes, high |
