# BK4829 initialisation, sleep and wake sequences

Scope: soft reset and the stock register tables that BK4829 firmware writes at start-up, plus the
power-down / power-up pair. Values are what stock firmware (K1, K10 Pro, RT-950 Pro) writes; none
come from the vendor datasheet (which gives only reset values). Differences to the BK4819
start-up are in [../diff-vs-bk4819.md](../diff-vs-bk4819.md) section 4. Field meaning of the
registers is on the register pages (`../registers/REG_XX.md`).

## 1. Detect the chip

Read REG_00; a BK4829 returns 0x4829 (BK4819: 0x4819). The read protocol is the ordinary
3-wire read (address byte with bit 7 set, then 16 data bits). [S0084 drivers/bk4829/src/wire.rs#L35] [S0084 drivers/bk4829/src/lib.rs#L325-L329] [S0129 src/drivers/bk48x9/bk4829.c#L17] MULTI

```yaml golden
- name: read_chip_id
  op: read_chip_id
  args: {}
  writes: []
  reads:
    - [0x00, 0x4829]
  result: 0x4829
  order_matters: true
  confidence: MULTI
  sources: ["S0084 drivers/bk4829/src/lib.rs#L325-L329", "S0129 src/drivers/bk48x9/bk4829.c#L17"]
```

## 2. Stock init, K1 / K5v3 / K10 Pro family

Order (all MULTI between the annotated stock K1 decompile, the K1 driver and K10 Pro stock):

1. Soft reset: REG_00 = 0x8000, then REG_00 = 0x0000.
2. REG_37 = 0x9D1F (supplies, XTAL, band-gap and DSP on), REG_36 = 0x0022 (PA off).
3. AGC gain tables REG_10 = 0x0318, 11 = 0x033A, 12 = 0x03DB, 13 = 0x03DF, 14 = 0x0210, then REG_49 = 0x2AB2, REG_7B = 0x73DC.
4. REG_7D = 0xE920, REG_48 = 0x33A8, REG_40 = 0x3516.
5. DTMF/SelCall coefficient table: REG_09 sixteen times, word = (index << 12) | coefficient, coefficients 0x6F 0x6B 0x67 0x62 0x50 0x47 0x3A 0x2C 0x41 0x37 0x25 0x17 0xE4 0xCB 0xB5 0x9F.
6. REG_1C = 0x07C0, REG_1D = 0xE555, REG_1E = 0x4C58, REG_1F = 0xC65A, REG_3E = 0x94C6.
7. REG_73 = 0x4691, REG_77 = 0x88EF, REG_19 = 0x1041.
8. REG_28 = 0x0B40, REG_29 = 0xAA00, REG_2A = 0x6600, REG_2C = 0x1822, REG_2F = 0x9890, REG_53 = 0x2028.
9. REG_7E = 0x303E, REG_46 = 0x600A, REG_4A = 0x5430, REG_07 = 0x61CE.
10. GPIO: REG_33 = 0x9000 (K1; K10 Pro uses 0x8000 after REG_3F), REG_3F = 0x0000.

The K10 Pro stock list is identical except it writes REG_30 = 0 right after the soft reset, writes
REG_3F = 0 before REG_33 and uses REG_33 = 0x8000. [S0095 v7/board/bk4829.c#L194-L211] SINGLE
The gain of REG_10-14 and REG_49/7B are BK4829-specific values (BK4819 K5: 0x007A/0x027B/0x037B/0x03BE/0x0019, 0x2A38, 0x8420). [S0001 driver/bk4819.c#L171-L180] [S0046 openocd/fw_annotated.c#L19393-L19399] MULTI

Derivation: the annotated K1 stock decompile prints register numbers in decimal and constants as
named globals; each decimal register was converted and each global looked up (REG_36 = 54 = 0x36, REG_48 = 72, REG_73 = 115, REG_77 = 119 ...).
The K1 driver and the K10 Pro stock table list the same values in the same order. [S0046 openocd/fw_annotated.c#L19385-L19439] [S0046 openocd/fw_annotated.c#L1893-L1917] [S0005 App/driver/bk4829.c#L100-L202] [S0095 v7/board/bk4829.c#L194-L211]

```yaml golden
- name: init_stock_k1
  op: init
  args: {variant: k1_stock}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x9D1F]
    - [0x36, 0x0022]
    - [0x10, 0x0318]
    - [0x11, 0x033A]
    - [0x12, 0x03DB]
    - [0x13, 0x03DF]
    - [0x14, 0x0210]
    - [0x49, 0x2AB2]
    - [0x7B, 0x73DC]
    - [0x7D, 0xE920]
    - [0x48, 0x33A8]
    - [0x40, 0x3516]
    - [0x09, 0x006F]
    - [0x09, 0x106B]
    - [0x09, 0x2067]
    - [0x09, 0x3062]
    - [0x09, 0x4050]
    - [0x09, 0x5047]
    - [0x09, 0x603A]
    - [0x09, 0x702C]
    - [0x09, 0x8041]
    - [0x09, 0x9037]
    - [0x09, 0xA025]
    - [0x09, 0xB017]
    - [0x09, 0xC0E4]
    - [0x09, 0xD0CB]
    - [0x09, 0xE0B5]
    - [0x09, 0xF09F]
    - [0x1C, 0x07C0]
    - [0x1D, 0xE555]
    - [0x1E, 0x4C58]
    - [0x1F, 0xC65A]
    - [0x3E, 0x94C6]
    - [0x73, 0x4691]
    - [0x77, 0x88EF]
    - [0x19, 0x1041]
    - [0x28, 0x0B40]
    - [0x29, 0xAA00]
    - [0x2A, 0x6600]
    - [0x2C, 0x1822]
    - [0x2F, 0x9890]
    - [0x53, 0x2028]
    - [0x7E, 0x303E]
    - [0x46, 0x600A]
    - [0x4A, 0x5430]
    - [0x07, 0x61CE]
    - [0x33, 0x9000]
    - [0x3F, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0046 openocd/fw_annotated.c#L19385-L19439", "S0005 App/driver/bk4829.c#L100-L202", "S0095 v7/board/bk4829.c#L194-L211"]
```

## 3. Stock init, RT-950 Pro family

Order (MULTI between the OEM 0.29 reverse engineering, Ferrite's driver and nicAI950's captured
baseline; the three differ only in what follows):

1. REG_00 = 0x8000, 0x0000.
2. REG_37 = 0x9D1F.
3. AGC tables written in the order REG_13 = 0x03DF, 12 = 0x03DB, 11 = 0x033A, 10 = 0x0318, 14 = 0x0210; REG_49 = 0x2AB2; REG_7B = 0x73DC.
4. REG_1C = 0x07C0, 1D = 0xE555, 1E = 0x4C58, 1F = 0x865A, 3E = 0x94C6, 3F = 0x07FE (interrupt mask reprogrammed later).
5. REG_25 = 0xC1BA, 3A = 0x9A7C, 19 = 0x1041, 28 = 0x0B40, 29 = 0xAA00, 2A = 0x6600, 2C = 0x0022, 2F = 0x9890, 53 = 0x2028.
6. REG_7E = 0x303E, 46 = 0x6050, 4A = 0x5430, 48 = 0xB3BF, 49 = 0x2AB2, 4A = 0x5430 (repeated), 4D = 0xA004, 4E = 0x3815, 4F = 0x3F3B, 77 = 0xCCEF, 7E = 0x303E (repeated).
7. REG_40 read-modify-write: keep bits 15:12, set low 12 bits to 0x4D2 (nicAI950 writes the constant 0x34D2 for a default 0x34D0 read).
8. REG_7D = 0xE912, 48 = 0xB3FF, 74 = 0xDF22, 44 = 0x91C1, 45 = 0x3040, 75 = 0xE61C, 54 = 0x91C1, 55 = 0x3040, 47 = 0x6042.

[S0214 source/custom/voice_rx.hpp#L15-L28] [S0084 drivers/bk4829/src/lib.rs#L122-L136] [S0084 drivers/bk4829/src/lib.rs#L331-L341] [S0147 Source/radio.c#L16-L33] MULTI

Ferrite does not write REG_09 here (it writes the DTMF coefficients only when DTMF detection is
turned on, see [features/tone-generator.md](../features/tone-generator.md)); nicAI950 writes
the sixteen REG_09 words after REG_48 = 0xB3FF and ends with REG_47 = 0x6042, REG_48 = 0xB2BF, REG_30 = 0. The older RT-950 driver S0096
lists REG_1C = 0x0F80, REG_2A = 0xCC00 and REG_47 = 0xFB67 for the same OEM version (conflict C7); the majority values are used here. [S0147 Source/radio.c#L16-L33] [S0096 src/drivers/bk4829.c#L190-L240] CONFLICT ([C058](../../conflicts.md#c058))

```yaml golden
- name: init_stock_rt950
  op: init
  args: {variant: rt950_stock}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x9D1F]
    - [0x13, 0x03DF]
    - [0x12, 0x03DB]
    - [0x11, 0x033A]
    - [0x10, 0x0318]
    - [0x14, 0x0210]
    - [0x49, 0x2AB2]
    - [0x7B, 0x73DC]
    - [0x1C, 0x07C0]
    - [0x1D, 0xE555]
    - [0x1E, 0x4C58]
    - [0x1F, 0x865A]
    - [0x3E, 0x94C6]
    - [0x3F, 0x07FE]
    - [0x25, 0xC1BA]
    - [0x3A, 0x9A7C]
    - [0x19, 0x1041]
    - [0x28, 0x0B40]
    - [0x29, 0xAA00]
    - [0x2A, 0x6600]
    - [0x2C, 0x0022]
    - [0x2F, 0x9890]
    - [0x53, 0x2028]
    - [0x7E, 0x303E]
    - [0x46, 0x6050]
    - [0x4A, 0x5430]
    - [0x48, 0xB3BF]
    - [0x49, 0x2AB2]
    - [0x4A, 0x5430]
    - [0x4D, 0xA004]
    - [0x4E, 0x3815]
    - [0x4F, 0x3F3B]
    - [0x77, 0xCCEF]
    - [0x7E, 0x303E]
    - [0x40, 0x34D2]
    - [0x7D, 0xE912]
    - [0x48, 0xB3FF]
    - [0x74, 0xDF22]
    - [0x44, 0x91C1]
    - [0x45, 0x3040]
    - [0x75, 0xE61C]
    - [0x54, 0x91C1]
    - [0x55, 0x3040]
    - [0x47, 0x6042]
  reads:
    - [0x40, 0x34D0]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0214 source/custom/voice_rx.hpp#L15-L28", "S0084 drivers/bk4829/src/lib.rs#L122-L136", "S0147 Source/radio.c#L16-L33"]
```

Derivation of the REG_40 write: read value 0x34D0 (the vendor reset value, REG_40 default [S0486 p.38]); (0x34D0 & 0xF000) | 0x04D2 = 0x34D2, equal to the constant nicAI950 writes. [S0084 drivers/bk4829/src/lib.rs#L331-L341] [S0147 Source/radio.c#L26-L28]

## 4. Sleep and wake

Deep sleep (Beken: about 30 uA): everything off in REG_30, then REG_37 with the crystal,
band-gap, LDO and DSP enables cleared (0x1D00 keeps the LDO voltage selections). Registers are
kept through sleep. Wake: REG_37 = 0x9D1F, then the receive sequence (which writes 0x9F1F). Stock
Battery Save writes the two sleep registers back to back; Ferrite waits a settle time (2 ms wake, 1 ms sleep at boot values) between them. [S0084 drivers/bk4829/src/lib.rs#L376-L402] [S0005 App/driver/bk4829.c#L1075-L1078] [S0214 source/custom/voice_rx.hpp#L33-L34] [S0083 manual/33-power-battery.md#L43-L54] [S0275 p.12] MULTI

Golden vectors `sleep` and `wake` for this sequence are in [set-frequency.md](set-frequency.md) (same writes).

REG_30 and REG_47 are write-skipped by some drivers when the value is unchanged (they remember
the last written word). A soft reset forgets the remembered values. The chips keep their registers through sleep. [S0005 App/driver/bk4829.c#L254-L268] [S0083 manual/33-power-battery.md#L101] SINGLE

## 5. Variation notes

| Item | K1 | RT-950 | Conf. | Sources |
|---|---|---|---|---|
| REG_1F | 0xC65A | 0x865A | MULTI | [S0046 openocd/fw_annotated.c#L1912] [S0214 source/custom/voice_rx.hpp#L18] |
| REG_2C | 0x1822 | 0x0022 | MULTI | [S0046 openocd/fw_annotated.c#L1916] [S0214 source/custom/voice_rx.hpp#L20] |
| REG_77 | 0x88EF | 0xCCEF | MULTI | [S0046 openocd/fw_annotated.c#L1915] [S0214 source/custom/voice_rx.hpp#L22] |
| REG_48 | 0x33A8 | 0xB3BF then 0xB3FF (receive audio later forced to 0xB2BF) | MULTI | [S0046 openocd/fw_annotated.c#L19401] [S0084 drivers/bk4829/src/lib.rs#L162] |
| REG_46 | 0x600A | 0x6050 | MULTI | [S0046 openocd/fw_annotated.c#L19434] [S0214 source/custom/voice_rx.hpp#L21] |
| REG_73 AFC | 0x4691 | not written | SINGLE | [S0046 openocd/fw_annotated.c#L19424] |
| REG_07 | 0x61CE | not written | SINGLE | [S0046 openocd/fw_annotated.c#L19436] |
| REG_40 | 0x3516 | read-modify-write 0x4D2 | MULTI | [S0046 openocd/fw_annotated.c#L19402] [S0084 drivers/bk4829/src/lib.rs#L331-L341] |

K1 forks diverge from stock in two registers only in the sources read here: REG_19 = 0x104E
in older revisions, and REG_28/REG_29 rewritten by old compander code (see
[features/compander.md](../features/compander.md)). [S0532 App/driver/bk4829.c#L180-L190] SINGLE
