# Power, reset and power states

Covers reset, REG_37 (supplies/LDOs), the power states a driver can put the chip in, supply voltage and current
figures, and the wake/settle timing that firmware actually uses. Applies to both chips; differences are marked.
Electrical limits per chip: [bk4819/electrical.md](../bk4819/electrical.md), [bk4829/electrical.md](../bk4829/electrical.md).
Frequency/VCO side of tuning: [frequency-synthesis.md](frequency-synthesis.md).

## Summary

- **Soft reset** is REG_00[15]: write 1 to reset, write 0 to run. All drivers write `REG_00 = 0x8000` then
  `REG_00 = 0x0000` back to back at start-up. [S0466 p.4] [S0486 p.3] (DS); [S0001 driver/bk4819.c#L39-L40] [S0086 src/bk_driver.c#L29-L30] (MULTI)
- **Power state is controlled by two registers**: REG_37 (supplies, crystal, band gap; plus DSP enable on BK4829) and REG_30
  (RX/TX chains). Sleep = `REG_30 = 0` then REG_37 with its enable bits cleared (`0x1D00`). [S0463 p.23-25] (DS) [S0001 driver/bk4819.c#L472-L476] [S0084 drivers/bk4829/src/lib.rs#L379-L383] (MULTI)
- **Idle** (REG_30 = 0 with REG_37 still on) draws about 3 mA; **sleep** draws about 200-300 uA on BK4819 and about 30 uA on BK4829. [S0463 p.23] [S0027 p.19] [S0275 p.12] (DS)
- Supply 3.0-3.6 V (BK4829, BK4819 2021 DS) or 2.6-3.6 V (BK4819 2018 DS). See [Supply voltage](#supply-voltage-and-internal-regulators).

## Reset

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Soft-reset bit | REG_00[15]: 1 = reset, 0 = normal | DS | [S0466 p.4] [S0486 p.3] |
| Start-up statement | "after power on the chip performs soft reset, internal power up and other initialization", then the MCU runs its own init (squelch, volume, AGC, MIC, VOX, deviation, power, sub-audio) | DS | [S0463 p.7] [S0027 p.4] |
| Reset sequence used by drivers | write 0x8000 then 0x0000 to REG_00 | MULTI | [S0001 driver/bk4819.c#L39-L40] [S0040 bk4819/src/lib.rs#L238-L251] [S0086 src/bk_driver.c#L29-L30] [S0225 driver/bk4819.c#L213-L214] [S0046 openocd/fw_annotated.c#L19389-L19390] [S0084 drivers/bk4829/src/lib.rs#L122] [S0095 v7/board/bk4829.c#L195] |
| Bit stays set until cleared | all drivers release it explicitly; the datasheet defines no auto-clear | INFER (every implementation writes 0, none relies on auto-clear) | same as above |
| Soft reset can be repeated at run time | RT-470X stock sends its init table twice (REG_00 reset each time) | SINGLE | [S0070 docs/bk4819.md#L45-L57] |
| Wait after reset | none in most drivers; nicFW890 waits 50 ms (5 x 10 ms) between the reset pair and the REG_37 write | SINGLE | [S0235 nicfw/bk4819/bk4819.h#L10-L15] [S0235 nicfw/bk4819/bk4819.c#L92-L106] |
| Bus idle before reset | SCN, SCK, SDATA all driven high | MULTI | [S0001 driver/bk4819.c#L33-L37] [S0040 bk4819/src/lib.rs#L238-L245] [S0116 cross/rquansheng/src/bk4819_bitbang.rs#L63-L69] |
| Reset values | REG_00 = 0x4819 (BK4819 table); REG_30 = 0x0000; REG_37 = 0x1F00; REG_38 = 0x3A98; REG_39 = 0x0271; REG_3B = 0x5880; REG_3C = 0x4F88; REG_3E = 0x8E6A. BK4829 table prints identical values for these (REG_00 shown as "48x9") | DS | [S0466 p.25-26] [S0486 p.38-39] |
| Chip ID after reset | BK4819: 0x4819; BK4829: 0x4829 | DS (table) / MULTI (reads) | [S0466 p.25] [S0084 drivers/bk4829/src/wire.rs#L34-L35] [S0095 v7/board/bk4829.c#L180] [S0079 src/main.c#L1790] |

Golden vectors: [BK4819](../bk4819/sequences/set-frequency.md#reset-and-power-vectors), [BK4829](../bk4829/sequences/set-frequency.md#reset-and-power-vectors).

## REG_37: supplies, crystal, band gap

### BK4819 layout

| Bits | Name | Reset | Meaning | Conf. | Sources |
|---|---|---|---|---|---|
| 15 | (not defined) | 0 | firmware never sets it on BK4819 | INFER | [S0466 p.13-14] [S0001 driver/bk4819.c#L346-L362] |
| 14:12 | DSP voltage setting | 0b001 | | DS | [S0466 p.13] [S0463 p.23] |
| 11 | ANA LDO select | 1 | 1 = 2.7 V, 0 = 2.4 V | DS | [S0466 p.13] |
| 10 | VCO LDO select | 1 | 1 = 2.7 V, 0 = 2.4 V | DS | [S0466 p.13] |
| 9 | RF LDO select | 1 | 1 = 2.7 V, 0 = 2.4 V; firmware uses 0 in TX, 1 in RX | DS / MULTI | [S0466 p.13] [S0086 src/bk_driver.c#L377-L394] [S0001 driver/bk4819.c#L346-L361, L534] |
| 8 | PLL LDO select | 1 | 1 = 2.7 V, 0 = 2.4 V | DS | [S0466 p.13] |
| 7 | ANA LDO bypass | 0 | 1 = bypass, 0 = enabled | DS | [S0466 p.13] |
| 6 | VCO LDO bypass | 0 | same | DS | [S0466 p.13] |
| 5 | RF LDO bypass | 0 | same | DS | [S0466 p.13] |
| 4 | PLL LDO bypass | 0 | same | DS | [S0466 p.13] |
| 3 | reserved | 0 | stock firmware sets it to 1 (power-on value 0x...0F) | DS / SINGLE | [S0466 p.14] [S0001 driver/bk4819.c#L346-L360] |
| 2 | DSP enable | 0 | 1 = enable | DS | [S0466 p.14] |
| 1 | XTAL enable | 0 | 1 = enable | DS | [S0466 p.14] |
| 0 | band-gap enable | 0 | 1 = enable | DS | [S0466 p.14] |

Reset value of the whole register is 0x1F00 (DSP voltage 001 and all four LDO selects 2.7 V; everything disabled). [S0466 p.25] (DS)

### BK4829 layout

The BK4829 register table redefines the low bits: PLL-LDO fields are gone, a DSP enable moved to bit 15, and three LDO
enables appear. [S0486 p.20-21] (DS)

| Bits | Name | Reset | Meaning | Conf. | Sources |
|---|---|---|---|---|---|
| 15 | DSP enable | 0 | | DS | [S0486 p.20] |
| 14:12 | DSP voltage setting | 0b001 | | DS | [S0486 p.20] |
| 11 | ANA LDO select | 1 | 1 = 2.7 V, 0 = 2.4 V | DS | [S0486 p.20] |
| 10 | VCO LDO select | 1 | same | DS | [S0486 p.20] |
| 9 | RF LDO select | 1 | same; stock uses 0 in start-up/TX value, 1 in RX value | DS / MULTI | [S0486 p.20] [S0084 drivers/bk4829/src/lib.rs#L146-L152] [S0046 openocd/fw_annotated.c#L19391, L19522] |
| 8 | "dac_drv2_en" (vendor name) | 1 | undefined in prose | DS | [S0486 p.20] |
| 7 | ANA LDO bypass | 0 | | DS | [S0486 p.20] |
| 6 | VCO LDO bypass | 0 | | DS | [S0486 p.20] |
| 5 | RF LDO bypass | 0 | | DS | [S0486 p.20] |
| 4 | ANA LDO enable | 0 | 1 = enable | DS | [S0486 p.20] |
| 3 | RF LDO enable | 0 | | DS | [S0486 p.21] |
| 2 | VCO LDO enable | 0 | | DS | [S0486 p.21] |
| 1 | XTAL enable | 0 | | DS | [S0486 p.21] |
| 0 | band-gap enable | 0 | | DS | [S0486 p.21] |

The BK4829 table's reset value column is shared with the BK4819 table (0x1F00); the table is a re-badged BK4819 table in
places (the REG_00 reset is printed as "48x9"), so reset values there are weak evidence. (INFER from [S0486 p.38] REG_00 "48x9")

### Values firmware writes

| Value | Chip | Meaning (decoded from the layouts above) | Used for | Conf. | Sources |
|---|---|---|---|---|---|
| 0x1D0F | BK4819 | DSP volt 001; ANA 2.7, VCO 2.7, RF **2.4**, PLL 2.7 V; no bypass; bit3 = 1, DSP, XTAL, BG on | init, TX | MULTI | [S0001 driver/bk4819.c#L41, L534] [S0086 src/bk_driver.c#L33, L386] [S0070 docs/bk4819-regwrites.md#L135-L141] [S0225 driver/bk4819.c#L215] |
| 0x1F0F | BK4819 | as 0x1D0F with RF LDO **2.7 V** | RX / scan | MULTI | [S0001 driver/bk4819.c#L361] [S0086 src/bk_driver.c#L394] [S0070 docs/bk4819-regwrites.md#L139-L140] |
| 0x1D00 | BK4819 | enables (bits 3:0) cleared, selects unchanged | sleep | MULTI | [S0001 driver/bk4819.c#L475] [S0086 src/bk_driver.c#L428] [S0070 docs/bk4819.md#L142] |
| 0x9D1F | BK4829 | DSP, ANA/RF/VCO LDO enables, XTAL, BG all on; RF LDO select 2.4 V | init, TX, wake | MULTI | [S0005 App/driver/bk4829.c#L109] [S0046 openocd/fw_annotated.c#L19391, L19969] [S0084 drivers/bk4829/src/lib.rs#L148] [S0095 v7/board/bk4829.c#L196] |
| 0x9F1F | BK4829 | as 0x9D1F with RF LDO select 2.7 V | RX | MULTI | [S0005 App/driver/bk4829.c#L871] [S0046 openocd/fw_annotated.c#L19522] [S0095 v7/board/bk4829.c#L267] [S0084 drivers/bk4829/src/lib.rs#L151] |
| 0x1D00 | BK4829 | DSP enable and all enables cleared, selects kept | sleep | MULTI | [S0005 App/driver/bk4829.c#L1075-L1078] [S0046 openocd/fw_annotated.c#L19678] [S0084 drivers/bk4829/src/lib.rs#L152] [S0095 v7/board/bk4829.c#L709] |

The RF-LDO-select difference (2.4 V in TX, 2.7 V in RX) is stated in vendor-style reference code comments:
"ldo_rf_vsel = 0 when TX on, 1 when RX on". [S0086 src/bk_driver.c#L377-L394] (SINGLE)

## Power states

| State | REG_37 | REG_30 | Typical current | Conf. | Sources |
|---|---|---|---|---|---|
| Sleep / power down | enables cleared (BK4819 0x1D00; BK4829 0x1D00) | 0x0000 | BK4819 about 200-300 uA (DS: 200 uA 2018, 300 uA 2021); BK4829 about 30 uA | DS | [S0463 p.23] [S0455 p.7] [S0461 p.12] [S0275 p.12] |
| Idle (awake, nothing enabled) | on | 0x0000 | about 3 mA | DS | [S0463 p.23] [S0027 p.19] [S0086 src/bk_driver.c#L420-L423] |
| RX | on (BK4819 0x1F0F; BK4829 0x9F1F) | 0xBFF1 | BK4819 42 mA (2018) / 46 mA (2021); BK4829 49 mA | DS | [S0455 p.7] [S0461 p.12] [S0275 p.12] |
| TX | on (BK4819 0x1D0F; BK4829 0x9D1F) | 0xC1FE | BK4819 34 mA (2018) / 38 mA (2021); BK4829 43 mA | DS | [S0455 p.7] [S0461 p.12] [S0275 p.12] |

Datasheet test-condition names for the current table: "RF_Rxon", "RF_Txon", "RF_Sleep" (BK4819); "RX on", "TX on", "Sleep" (BK4829). [S0455 p.7] [S0275 p.12] (DS)
The mode functions called by the TRM are `RF_Sleep`, `RF_WakeUp`, `RF_Txon`, `RF_Rxon`; wake can also go straight to TX or RX. [S0463 p.23] [S0027 p.19] (DS)

### Sequences

| Operation | Writes | Conf. | Sources |
|---|---|---|---|
| Sleep | REG_30 = 0x0000, REG_37 = 0x1D00 (the Beken reference code treats REG_37 reset-state value as "sleep") | MULTI | [S0001 driver/bk4819.c#L472-L476] [S0086 src/bk_driver.c#L425-L429] [S0070 docs/bk4819.md#L142] [S0084 drivers/bk4829/src/lib.rs#L379-L383] [S0046 openocd/fw_annotated.c#L19677-L19678] [S0095 v7/board/bk4829.c#L706-L710] |
| Wake (BK4819) | REG_37 = 0x1D0F, then RX/TX start | MULTI | [S0086 src/bk_driver.c#L431-L434] [S0070 docs/bk4819.md#L142] |
| Wake (BK4829) | REG_37 = 0x9D1F, then the RX sequence (which writes 0x9F1F) | MULTI | [S0084 drivers/bk4829/src/lib.rs#L393-L395] [S0095 v7/board/bk4829.c#L711-L715] [S0083 manual/33-power-battery.md#L43] |
| Idle | REG_30 = 0x0000 | MULTI | [S0001 driver/bk4819.c#L452] [S0086 src/bk_driver.c#L420-L423] [S0129 src/drivers/bk48x9/common.c#L52] |
| RX on (BK4819) | REG_37 = 0x1F0F, REG_30 = 0, REG_30 = 0xBFF1 | MULTI | [S0001 driver/bk4819.c#L346-L375] [S0086 src/bk_driver.c#L392-L406] [S0070 docs/bk4819.md#L120] |
| RX on (BK4829) | REG_37 = 0x9F1F, REG_30 = 0, REG_30 = 0xBFF1; or (RT-950 Pro) REG_30 = 0x0200, ~50 us, REG_30 = 0xBFF1 | MULTI | [S0005 App/driver/bk4829.c#L855-L880] [S0046 openocd/fw_annotated.c#L19522-L19524] [S0084 drivers/bk4829/src/lib.rs#L356-L369] [S0096 src/drivers/bk4829.c#L460-L470] |
| TX on | REG_37 = 0x1D0F (BK4819) / 0x9D1F (BK4829), REG_30 = 0, REG_30 = 0xC1FE; K5 stock also writes REG_52 = 0x028F first | MULTI | [S0086 src/bk_driver.c#L384-L390] [S0001 driver/bk4819.c#L526-L538] [S0046 openocd/fw_annotated.c#L19969-L19971] [S0147 Source/radio.c#L359-L361] |

Notes:

- Registers keep their values through the sleep above; K5 firmware wakes with REG_37 plus the RX sequence and never
  re-runs the init table. [S0001 functions.c#L83-L84, L117-L119] [S0001 app/app.c#L761-L779] [S0001 driver/bk4819.c#L545-L551] (SINGLE lineage)
  Ferrite states the same for the BK4829 ("Registers are kept"). [S0084 drivers/bk4829/src/lib.rs#L376-L378] (SINGLE)
- Datasheet wording in the register table: REG_37 bits 3:0 / 1 / 0 enable XTAL and band gap; sleep therefore also stops the
  crystal oscillator, which also clocks the digital part. [S0466 p.14] [S0455 p.5] (DS). Why the register contents survive sleep is not documented.
- When both chips of an RT-950 Pro are present, firmware keeps one awake and sleeps the other. [S0083 manual/33-power-battery.md#L45] (SINGLE)
- AF route muting before sleep: RT-950 OEM writes REG_47 = 0x6042 (route off), REG_30 = 0, waits 1 ms, then REG_37 = 0x1D00. [S0214 source/custom/voice_rx.cpp#L57-L62] [S0083 manual/33-power-battery.md#L49] (SINGLE)

### Wake and sleep settle times

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 2 ms | wake settle after REG_37 before the rest of the RX setup (Ferrite default, "to be tuned on the bench"; 0 = stock) | SINGLE | [S0083 manual/33-power-battery.md#L49-L52] |
| 1 ms | sleep settle between REG_30 = 0 and REG_37 sleep (Ferrite default; OEM 1 ms) | SINGLE | [S0083 manual/33-power-battery.md#L49-L52] [S0214 source/custom/voice_rx.cpp#L57-L62] |
| 2 ms (`RfWakeMs`) | RT-950 OEM-based firmware after REG_37 on | SINGLE | [S0214 source/custom/voice_rx.hpp#L33-L34] |
| none | K5 / K1 / K10 Pro stock: REG_37, then immediately the RX sequence | MULTI | [S0001 driver/bk4819.c#L346-L375] [S0095 v7/board/bk4829.c#L711-L715] [S0084 drivers/bk4829/src/lib.rs#L393-L395] |
| < 0.3 ms | synthesizer settle on power-up | DS | [S0455 p.4] [S0275 p.8] |

Crystal start-up time and band-gap start-up time are not documented.

## Supply voltage and internal regulators

| Parameter | BK4819 (2018 DS) | BK4819 (2021 DS) | BK4829 (2023 DS) | Conf. | Sources |
|---|---|---|---|---|---|
| Supply VDD (min / max) | 2.6 / 3.6 V | 3.0 / 3.6 V | 3.0 / 3.6 V | DS | [S0455 p.1, p.6] [S0461 p.2, p.11] [S0275 p.4, p.12] |
| Absolute max VDD | -0.3 / +3.6 V | same | same | DS | [S0455 p.6] [S0461 p.11] [S0275 p.12] |
| Absolute max I/O pin | -0.3 / VDD + 0.3 V | same | same | DS | same |
| Supply pins | pin 3 digital VCC, pin 11 analog VCC | same | same | DS | [S0455 p.10] [S0461 p.15-16] [S0275 p.16-17] |
| Note | "for the 24-pin QFN4x4, VDD range is 2.6-3.6 V" appears under the table although the package is 32-pin | same sentence present | absent | DS | [S0455 p.7] [S0461 p.11] |
| Internal LDOs | ANA, VCO, RF, PLL (BK4819) / ANA, RF, VCO (BK4829); each 2.4 V or 2.7 V selectable; each can be bypassed | | | DS | [S0463 p.23] [S0486 p.20-21] |
| GPIO pull-downs | internal pull-down on all GPIO pins | same | same | DS | [S0455 p.10-11] [S0275 p.16-17] |

Conflict: minimum supply 2.6 V (2018 BK4819 DS, and the Sunrise BK4829 page copy [S0283]) vs 3.0 V (2021 BK4819 DS, BK4829 DS).
Radios power the chip from a 3.3 V regulator (e.g. an LN1118-type 3V3 part and 7.4 V battery on the K5v3/K1 board), so
the practical value is 3.3 V; see [conflicts.md](../conflicts.md#c006) "Supply voltage". [S0523 p.1] (SINGLE)

External PA stages in the radios run from the battery (7.4 V nominal on the K1 and K5v3 boards), not from the chip supply. [S0440] [S0523 p.1] (SINGLE)

## Current consumption: sources side by side

| Condition | BK4819 2018 DS | BK4819 2021 DS | BK4829 DS | TRM / app note | Conf. |
|---|---|---|---|---|---|
| RX | 42 mA | 46 mA | 49 mA | - | DS |
| TX | 34 mA | 38 mA | 43 mA | - | DS |
| Power down / sleep | 200 uA | 300 uA | 30 uA | 200-300 uA (BK4819) | DS |
| Idle after wake | - | - | - | about 3 mA | DS |

Sources: [S0455 p.7] [S0461 p.12] [S0275 p.12] [S0463 p.23] [S0027 p.19]. Typical values at VDD = 3.3 V, 25 C; TX current depends on PA gain
settings (REG_36). [S0455 p.7] (DS)

## Open questions

- Whether REG_00 soft reset self-clears (no source relies on it).
- Whether any register content is lost in the BK4829 sleep state (only Ferrite states it is kept).
- Crystal oscillator start-up time after REG_37[1] is set.
- Meaning of REG_37[8] "dac_drv2_en" on BK4829 and whether REG_37[3] (reserved on BK4819, set by stock) has the same role there.
