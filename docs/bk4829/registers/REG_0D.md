---
reg: 0x0D
chip: bk4829
name: Frequency scan result (high) and busy flag
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0D: Frequency scan result (high) and busy flag

Read-only: bit 15 is the scan busy flag (1 = still measuring, 0 = finished), bits 10:0 are the upper bits of the measured frequency [S0486 p.8]. With REG_0E the frequency is (REG_0D[10:0] << 16 | REG_0E) x 10 Hz [S0486 p.8]. Used with REG_32 (scan control) [S0084 drivers/bk4829/src/lib.rs#L651], [S0084 drivers/bk4829/src/lib.rs#L650-L657].

BK4819 equivalent: same ([REG_0D](../../bk4819/registers/REG_0D.md)). Identical definition [S0466 p.6].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | FREQ_SCAN_BUSY | R | - | Frequency Scan Indicator. 1=Busy; 0=Finished. | DS | [S0486 p.8] |
| 10:0 | FREQ_SCAN_HI | R | - | Frequency Scan High 16 bits. | DS | [S0486 p.8] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Drivers read REG_0D first, return nothing while bit 15 is set, then read REG_0E [S0084 drivers/bk4829/src/lib.rs#L651-L656], [S0005 App/driver/bk4829.c#L1547]. MULTI (S0005 and S0084 read both in this order)

See also (source conflicts): [C064](../../conflicts.md#c064) DTMF receive code register on RT-950 Pro (S0096).
