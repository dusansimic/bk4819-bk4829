# Phase 2 — Deduplication report

Generated 2026-12-01 from `mise run dedup` evidence (`.cache/dedup/`, not committed) and five review passes (J1a K5 BK4819 code, J1b BK4829 + non-Quansheng code, J2 documents, J3 web/forum, J4 leftovers).

Result: 546 catalog entries — 156 canonical, 172 duplicate, 215 irrelevant, 3 candidate (FCC exhibits, fetch blocked). Of 339 fork candidates, 14 were promoted to catalog entries (meaningful chip-code changes); the rest were duplicates of their parents by driver fingerprint or own-commit review.

Method: code — chip-file discovery, comment/whitespace-normalized hashes, per-function body hashes, register-usage sets, similarity to GitHub parent and lineage roots. Documents — sha256, normalized-text hash, token-set similarity, version families; up to 3 mirror locations kept as duplicates for resilience. Web — normalized URL, text similarity, manual review.

## Documents

## J2 - document families (patch: J2-patch.yaml)

Counts: 11 chip-level unique docs + 13 schematic/diagram unique docs kept (24); patch: 27 canonical (incl. 3 unfetched FCC), 71 duplicate, 13 irrelevant; 15 new entries. Dropped: ~385 repo docs (MCU/component datasheets, manuals, menus, frequency charts, fonts, CMSIS pptx).

### Chip documents

| Family | Version | Canonical | Mirrors (pinned) / other dup entries | Key metadata |
|---|---|---|---|---|
| BK4819 datasheet | Rev.1.0 (2018) | S0455 (amnemonic) | S0023 gitee TinyRT, S0468 IJV, S0477 Kezii; +21 dup entries (incl. alldatasheet re-print S0458/S0282, NDA-stamped variant S0478) | 22 pp, PDF 2020-11-20, en, proprietary (public on alldatasheet) |
| BK4819 datasheet | v1.0 (2021) | S0461 (bcanata) | none (single copy) | 27 pp, 2021-09-22, "Beken Confidential - NDA" -> leaked |
| BK4819 registers | V3 List 20201218 | S0454 (amnemonic) | S0025 gitee, S0467 IJV, S0476 Kezii; +11 dup | 11 pp, unknown license |
| BK4819 registers | V3 Registers 20210428 (hdr 2021-1-20/0422) | S0471 (Jamie793) | none | 16 pp |
| BK4819 registers | V1.1 REG-BK4819-E02 2022-05-05 | S0466 (IJV) | S0024 gitee, S0462 bcanata | 28 pp, official Beken format |
| BK4819 TRM | V1.0 TRM-BK4819-E01 2022-03-21 | S0463 (bcanata) | none | 44 pp, expanded App Note |
| BK4819 App Note | v1.0 2021-09-18 | S0027 (EEVblog orig.) | S0460, S0469, S0480 | 36 pp, en (+zh remarks) |
| BK4819(V3) App Note | 20210428 zh/en mixed | S0453 (amnemonic) | S0481, S0475, S0457; +5 dup (S0377 dead host) | 21 pp, lang zh |
| BK4819(V3) App Note | 20210428 Google MT en | S0482 (ludwich66) | S0498, S0505; S0376 (dead host) | 21 pp, derivative |
| BK4829 datasheet | DS-BK4829-E01 V1.0 2023-05-26 | S0275 (aliyun/LCSC original) | S0485, S0456, S0479; +7 dup (alldatasheet S0385/6/9 not fetched) | 28 pp, proprietary; S0485 is byte-variant (same size/text) |
| BK4829 registers | DRT01-230606-C01 V1.0 2023-06-05 | S0486 (nicsure) | S0473, S0496, S0515; +S0487 | 41 pp, regs 0x00-0x7F + defaults |

Version families: BK4819 datasheet Rev.1.0(2018) < v1.0(2021). BK4819 register docs: V3 List 20201218 < V3 20210428 < V1.1 (2022). Application docs: V3 App Note (2020/21) < App Note v1.0 (2021-09) < TRM V1.0 (2022-03); the machine-translated edition derives from the V3 App Note.

Best register references: BK4819 = Registers V1.1 (S0466) + V3 lists as history, behaviour from TRM V1.0 / App Note v1.0; BK4829 = Registers Table V1.0 (S0486) + DS-BK4829-E01 V1.0 (S0275).

Dropped as unreliable: S0472/S0495/S0514 `4829.docx` (LLM-generated "full register map", contradicts vendor docs) -> irrelevant.

### Schematics / diagrams (all new entries except S0391)

| Doc | Chip | Canonical | Mirrors |
|---|---|---|---|
| UV-K5 reversed schematic Rev.0.9 PDF | 4819 | S0517 (mentalDetector) | S0518 Kezii, S0519 Dim0s, S0520 armel (byte variant) |
| same, PNG | 4819 | S0521 | - |
| UV5K reversed schematics 2023 | 4819 | S0522 (2ftg) | - |
| UV-K5 block diagram v01 | 4819 | S0391 | - |
| UV-K1 schematic | 4829 | S0523 (Dim0s) | - |
| RT-950 Pro RF | 4829 | S0524 | - |
| C62 RF / MCU, C2(UV58) | 4819 | S0525, S0526, S0527 | - |
| UV-K5 TX chain mod sheet | 4819 | S0528 | - |
| Pilot Kit expansion V4.6 / V4.7 | 4819 | S0529, S0530 | - |
| mobilinkd BK4819 audio-out PNG | 4819 | S0531 | - |

FCC exhibits S0403/4/5 kept canonical but not fetched (S0405 403). Dropped: UV-K5 PCB layers PDF, ESPRI schematics (no chip evidence), PMR-to-PC, BK1080 coprocessor board, upconverter diagrams (no BK4819), drill maps, K6 Plus Open V1.1 (no BK mention), hermes protocol spec, nicFW docs, firmware menus/manuals, EEPROM xlsx.

## Web / forum

## J3 report (web/forum/video slice, 162 entries reviewed)

Result: 34 canonical (3 unverified), 16 duplicate, 111 irrelevant, 1 new candidate (sp5wwp/OpenRTX fork).

### Duplicate groups
- S0449 -> S0010; S0435 -> S0428; S0278 -> S0349 (rtl-sdr summary of m17project post)
- S0293 -> S0292; S0423 -> S0316; S0320 -> S0424; S0353 -> S0422
- S0380 -> S0381; S0388 -> S0389; S0361, S0387 -> S0389; S0383 -> S0381 (datasheet mirrors; depends on J2 keeping S0381/S0389 canonical)
- S0355, S0285 -> S0302; S0407 -> S0031; S0020 -> S0018

### Irrelevant by reason
- Fetch failed / blocked, generic title (unverified): ~30 (elektroda, radioreference, groups.io, CSDN gitblog, patreon etc.)
- Device/product/news/review without chip facts: ~28
- Flashing, web flasher, firmware how-to, Si4732 mods: ~12
- FCC index pages (internal photos tracked as pdf entries): 10
- Wiki nav/image-only/AI-generated summaries (DeepWiki, CSDN AI): ~16
- Forum threads with chatter only (4pda, qrz, radiokot, funkbasis, hackaday comments): ~20
- Dead (404/connect error)/empty: ~6; related-chip stubs: ~5

### Unverified (fetch failed, kept per title/snippet)
- S0289 CSDN BK4818/BK4819 register writes (521)
- S0338 groups.io UKMicrowaves (402; snippet: FM-only, CPU BFO, digital AGC)
- S0452 Patreon nicFW950 AM TX on BK4829 (403)
- S0332 and S0450 (mikrocontroller.net) verified via WebFetch only, not cached.
Unverified-irrelevant: S0011, S0012 (timeouts), S0290, S0291, S0296, S0315, S0333, S0334-S0337, S0339, S0340, S0350 (Anubis), S0323-S0329.

### Notes / leads
- S0429: user-posted "BK4829 Registers Table.pdf" is reportedly the BK4819 table relabelled; attachment URL not captured.
- S0283 vendor page lists BK4829N 18-660/840-1300 MHz, conflicting with 18-580/760-1160 (S0430 datasheet quote).
- FCC internal-photo PDFs for RT-730 (S0410) and UV-5RM (S0411) are not in catalog (could be added by J2).
- Many source dates are 2026; content treated as data only.
