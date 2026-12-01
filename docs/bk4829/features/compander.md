# Compander, noise gate and HPF1 (BK4829)

## Summary

The BK4819 exposes the compander as a switch (REG_31<3>) plus two ratio tables (REG_28 expander,
REG_29 compressor). On the BK4829 the switch is still REG_31<3>, but REG_28 and REG_29 are no
longer ratio tables: the vendor table defines them as the RX/TX DC-cancel high-pass (HPF1)
and, for RX, an AF noise gate. The compander's ratios and points have no documented BK4829
register. BK4819 page `docs/bk4819/features/compander.md`: **applies only for the REG_31<3> switch**. [S0486 p.10] [S0486 p.15] [S0466 p.8] [S0466 p.10] DS

## Registers involved

| Register | BK4819 meaning | BK4829 meaning | Conf. | Sources |
|---|---|---|---|---|
| [REG_31](../registers/REG_31.md) <3> | Compander enable | Compander enable | DS | [S0466 p.10] [S0486 p.15] |
| [REG_28](../registers/REG_28.md) | <15:14> expander ratio, <13:7> 0 dB point, <6:0> noise point; reset 0x6B38 | <11:9> RX DCC filter (HPF1, 000 = bypass), <8> RX AF noise gate enable, <7:0> gate level; reset 0x0A00 | DS | [S0466 p.8] [S0466 p.25] [S0486 p.10] [S0486 p.38] |
| [REG_29](../registers/REG_29.md) | <15:14> compress ratio, <13:7> 0 dB point, <6:0> noise point; reset 0xAB40 | <11:9> TX DCC filter (HPF1); reset 0xA600 | DS | [S0466 p.8] [S0466 p.25] [S0486 p.10] [S0486 p.38] |
| [REG_2A](../registers/REG_2A.md) | undocumented | <13:8> noise-gate time constants (release <5:3>, attack <2:0>, 0/6/12/24/48/96/192/384 ms); reset 0x5109 | DS | [S0486 p.11] [S0486 p.38] |

## Procedure

1. Enable or disable the compander with a read-modify-write of REG_31 bit 3 only. K1 firmware
   does exactly this and leaves REG_28/REG_29 untouched; its comment says the built-in
   settings match the BK4819 ones. [S0005 App/driver/bk4829.c#L933-L955] SINGLE
2. Stock BK4829 init writes REG_28 = 0x0B40 and REG_29 = 0xAA00 once (HPF1 code 101 on both,
   noise gate enable bit 8 set in REG_28 with level 0x40, TX gate-related bit 8 clear). It never
   rewrites them for the compander. [S0046 openocd/fw_annotated.c#L19427-L19428] [S0214 source/custom/voice_rx.hpp#L19-L20] [S0095 v7/board/bk4829.c#L203] MULTI
3. To switch the receive noise gate only, change REG_28 bit 8 and keep the rest. K1-family
   firmware does this per receive profile. [S0005 App/radio.c#L1198-L1203] SINGLE
4. The APRS data receive profile of Ferrite turns the RX noise gate (REG_28 bit 8) off together
   with AFC and the RX audio filters. [S0083 manual/12-squelch.md#L86] [S0083 manual/25-aprs.md#L196] SINGLE

## Variants between implementations

| Implementation | REG_28 / REG_29 behaviour | Conf. | Sources |
|---|---|---|---|
| K1 stock, K10 Pro stock, RT-950 stock | write 0x0B40 / 0xAA00 at init only | MULTI | [S0046 openocd/fw_annotated.c#L19427-L19428] [S0095 v7/board/bk4829.c#L203] [S0214 source/custom/voice_rx.hpp#L19-L20] |
| K1 F4HWN (S0005) and forks briand, dikei100, krisfail, superogira variants of 2025-2026 | switch only; REG_28/29 untouched | SINGLE | [S0005 App/driver/bk4829.c#L933-L955] [S0274 App/driver/bk4829.c#L936-L943] |
| Older forks (deltafw, briand, dikei100, krisfail, superogira) | write the BK4819 ratio tables into REG_29 (2:1, point 86, noise 64 = 0xAB40) and REG_28 (1:2, 86, 56 = 0x6B38) when the compander is enabled | MULTI | [S0538 src/drivers/bsp/bk4829.c#L966-L1008] [S0534 App/driver/bk4829.c#L989-L1030] |

Effect of the old-fork writes under the BK4829 field layout (derived, not measured): 0x6B38
gives HPF1 code 101 and gate enable = 1 with level 0x38; 0xAB40 gives TX HPF1 code 101. A
fork comment warns that the BK4819 tables "can mute or damage" analogue audio on BK4829. No
measurement is given. [S0274 App/driver/bk4829.c#L936-L943] INFER

## Open questions

- Compressor/expander ratios on BK4829: is the built-in setting really identical to the BK4819
  defaults? Only a code comment says so. [S0005 App/driver/bk4829.c#L936-L946] SINGLE
- Meaning of REG_29 bit 8 and of the undocumented top bits of REG_28/29.
- Ferrite lists "does the BK4829 have the BK4819's hardware compander" as an open item. [S0083 manual/16-tones.md#L110]

See also (source conflicts): [C065](../../conflicts.md#c065) REG_28 / REG_29 meaning on BK4829.
