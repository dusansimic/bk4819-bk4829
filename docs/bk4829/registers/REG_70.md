---
reg: 0x70
chip: bk4829
name: Tone generator enables and gains
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_70: Tone generator enables and gains

Tone generator control [S0486 p.35]: bit 15 enables TONE1, bits 14:8 TONE1 gain, bit 7 enables TONE2, bits 6:0 TONE2 / FSK gain. Reset 0x0000 [S0486 p.39]. Also the DTMF detector's second control: DTMF detection is armed by REG_70 = 0xC5C5 together with REG_24 [S0084 drivers/bk4829/src/lib.rs#L567-L568], so detection and tone generation share this register.

BK4819 equivalent: same ([REG_70](../../bk4819/registers/REG_70.md)). Identical definition and reset value [S0466 p.22].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | TONE1_EN | RW | 0 | Enable TONE1 1=Enable; 0=Disable. | DS | [S0486 p.35] |
| 14:8 | TONE1_GAIN | RW | 0 | TONE1 tuning gain | DS | [S0486 p.35] |
| 7 | TONE2_EN | RW | 0 | Enable TONE2 1=Enable; 0=Disable. | DS | [S0486 p.35] |
| 6:0 | TONE2_FSK_GAIN | RW | 0 | TONE2/FSK tuning gain | DS | [S0486 p.35] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xC5C5 | Both tones on at gain 0x45: DTMF pair transmit and DTMF detection arming (RT-950 Pro) | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L567-L568], [S0083 manual/16-tones.md#L61] |
| 0xC3C3 | Both tones at gain 0x43: K1 DTMF transmit | MULTI | [S0005 App/driver/bk4829.c#L1266], [S0046 openocd/fw_annotated.c#L19915] |
| 0x9700 / 0xBC00 | Single tone 1 at gain 0x17 (stock V0.29) / 0x3C (stock V0.27) | SINGLE | [S0083 manual/16-tones.md#L61], [S0084 drivers/bk4829/src/tx.rs#L34-L37] |
| 0x00C3 / 0x80 + gain | Tone 2 enabled for FSK (gain field 0x43 / chosen gain): AFSK/FSK transmit generator | MULTI | [S0005 App/driver/bk4829.c#L1110], [S0046 openocd/fw_annotated.c#L19062], [S0084 drivers/bk4829/src/lib.rs#L590] |
| 0x0000 | Tones off; written at every key-up before the frequency, and before the squelch check | MULTI | [S0005 App/driver/bk4829.c#L784], [S0046 openocd/fw_annotated.c#L18443], [S0084 drivers/bk4829/src/lib.rs#L661], [S0083 manual/15-transmitting.md#L156] |

## Notes

- REG_70 is shared by DTMF detection, FSK TX, SAME, the pager and the tone generator; firmware that runs several of them must give one owner per chip (writes conflicting values otherwise) [S0437]. SINGLE
- REG_47 route must be set to 2/3 for the tone to be audible; the generator's deviation is set by REG_40, not by the gain [S0083 manual/16-tones.md#L62]. SINGLE

