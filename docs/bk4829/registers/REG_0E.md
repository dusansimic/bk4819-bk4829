---
reg: 0x0E
chip: bk4829
name: Frequency scan result (low)
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0E: Frequency scan result (low)

Read-only low 16 bits of the frequency counter result; frequency = (REG_0D[10:0] << 16 | REG_0E) x 10 Hz [S0486 p.8].

BK4819 equivalent: same ([REG_0E](../../bk4819/registers/REG_0E.md)). Identical definition [S0466 p.6].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FREQ_SCAN_LO | R | - | Frequency scan result, low 16 bits; with REG_0D[10:0] it forms the frequency in 10 Hz units | DS | [S0486 p.8] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- See REG_0D and REG_32 for the scan procedure. [S0005 App/driver/bk4829.c#L1551] SINGLE

See also (source conflicts): [C064](../../conflicts.md#c064) DTMF receive code register on RT-950 Pro (S0096).
