---
reg: 0x41
chip: bk4819
name: Crystal-dependent TX setting (undocumented)
access: RW
reset: 0x81C3
documented_by_vendor: false
---

# REG_41: Crystal-dependent setting (undocumented)

Not described in any Beken BK4819 register table; only its reset value 0x81C3 is listed [S0466 p.25] DS. Beken's reference code writes it, together with REG_40, REG_3B, REG_3C and REG_3D, when selecting a crystal other than 26 MHz, so it belongs to the crystal/modulation profile [S0086 src/bk_driver.c#L556-L586] SINGLE.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0x81C3 | Only the low three bits differ between profiles below (0x81C1, 0x81C2, 0x81C5); bits 15:3 constant 0x81C0 | INFER | [S0466 p.25], [S0086 src/bk_driver.c#L557-L586] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x81C1 | Crystal 13 MHz profile, and 12.8 MHz profile | MULTI | [S0086 src/bk_driver.c#L557], [S0086 src/bk_driver.c#L573], [S0211 reconstructed/radio/bk4819.c#L126], [S0076 src/driver/bk4829.c#L288] |
| 0x81C2 | Crystal 19.2 MHz profile | MULTI | [S0086 src/bk_driver.c#L565], [S0211 reconstructed/radio/bk4819.c#L130], [S0076 src/driver/bk4829.c#L295] |
| 0x81C5 | Crystal 38.4 MHz profile | MULTI | [S0086 src/bk_driver.c#L586], [S0211 reconstructed/radio/bk4819.c#L141], [S0076 src/driver/bk4829.c#L313] |
| (not written) | 26 MHz profile (reset 0x81C3 kept) and 25.6 MHz profile write only REG_3B/3C | MULTI | [S0086 src/bk_driver.c#L550-L553], [S0076 src/driver/bk4829.c#L270-L315] |

## Notes

- The S0086 vendor-style profile writes REG_3D for the band-pass filter value, whereas S0076 writes REG_1D for the same constant (0x3555 / 0x2E39 / 0x261C); see conflicts file. The REG_3B/3C/3D side belongs to the REG_3x pages.
- The deviation levels paired with these profiles in the vendor demo (REG_40 = 0x5D0 for 13/12.8 MHz, 0x53A for 19.2 MHz, 0x43A for 38.4 MHz) are example values in comments [S0086 src/bk_driver.c#L556-L585] SINGLE.
- Stock UV-K5 firmware uses a 13/26 MHz crystal profile; the BK4819 K5 lineage never writes REG_41 [S0001 driver/bk4819.c] (no write found) SINGLE.

See also (source conflicts): [C004](../../conflicts.md#c004) Band-pass constant for a 38.4 MHz crystal (0x261C vs 0x271C); [C044](../../conflicts.md#c044) IF selector register on BK4829 (REG_3D vs REG_1D).
