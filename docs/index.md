# BK4819 / BK4829 documentation

Knowledge base for the Beken BK4819 and BK4829 half-duplex RF transceiver chips, built from
vendor documents, open-source firmware and reverse-engineering work. Every fact is cited and
tagged with a confidence level; see [CONVENTIONS.md](CONVENTIONS.md). Sources are linked,
never copied: [sources.md](sources.md).

## Start here

- [BK4819 overview](bk4819/overview.md) and [BK4829 overview](bk4829/overview.md)
- [BK4829 vs BK4819 differences](bk4829/diff-vs-bk4819.md)
- [Conflicts between sources](conflicts.md)
- [Quirks, magic values and undocumented behaviour](quirks.md)
- [Radios and boards using these chips](radios.md)

## Common to both chips

- [Three-wire serial bus](common/serial-bus.md)
- [Frequency synthesis and tuning](common/frequency-synthesis.md)
- [Power, reset and power states](common/power-and-reset.md)
- [Hardware integration (wiring in practice)](common/hardware-integration.md)

## BK4819

- Datasheet level: [overview](bk4819/overview.md), [pinout](bk4819/pinout.md), [electrical](bk4819/electrical.md)
- [Register map](bk4819/registers/README.md) (one page per register)
- Features
  - RF and audio: [modulation](bk4819/features/modulation.md),
    [filters and bandwidth](bk4819/features/filters-bandwidth.md),
    [AGC](bk4819/features/agc.md), [AFC](bk4819/features/afc.md),
    [compander](bk4819/features/compander.md),
    [TX audio](bk4819/features/audio-tx.md), [RX audio](bk4819/features/audio-rx.md),
    [TX power](bk4819/features/tx-power.md), [squelch](bk4819/features/squelch.md),
    [VOX](bk4819/features/vox.md),
    [RSSI, noise and glitch](bk4819/features/rssi-noise-glitch.md),
    [frequency scan / spectrum](bk4819/features/spectrum-scan.md)
  - Signaling: [CTCSS](bk4819/features/ctcss.md), [CDCSS](bk4819/features/cdcss.md),
    [DTMF](bk4819/features/dtmf.md), [tones and SelCall](bk4819/features/tones-selcall.md),
    [FSK modem](bk4819/features/fsk.md), [scrambler](bk4819/features/scrambler.md),
    [interrupts and GPIO](bk4819/features/interrupts-and-gpio.md)
- Sequences with golden vectors: [init](bk4819/sequences/init.md),
  [set frequency and power states](bk4819/sequences/set-frequency.md),
  [RX](bk4819/sequences/rx.md), [TX](bk4819/sequences/tx.md),
  [modulation](bk4819/sequences/modulation.md), [filters](bk4819/sequences/filters.md),
  [AGC](bk4819/sequences/agc.md), [squelch](bk4819/sequences/squelch.md),
  [CTCSS](bk4819/sequences/ctcss.md), [CDCSS](bk4819/sequences/cdcss.md),
  [DTMF](bk4819/sequences/dtmf.md), [tones](bk4819/sequences/tones.md),
  [FSK](bk4819/sequences/fsk.md), [scrambler](bk4819/sequences/scrambler.md)

## BK4829

The BK4819 pages apply to the BK4829 unless [diff-vs-bk4819.md](bk4829/diff-vs-bk4819.md)
says otherwise.

- Datasheet level: [overview](bk4829/overview.md), [pinout](bk4829/pinout.md), [electrical](bk4829/electrical.md)
- [Register map](bk4829/registers/README.md)
- Features that differ: [compander, noise gate, HPF](bk4829/features/compander.md),
  [filters and bandwidth](bk4829/features/filters-bandwidth.md),
  [squelch](bk4829/features/squelch.md), [CTCSS / CDCSS](bk4829/features/ctcss.md),
  [tone generator and DTMF](bk4829/features/tone-generator.md), [FSK modem](bk4829/features/fsk.md)
- Sequences with golden vectors: [init, sleep, wake](bk4829/sequences/init.md),
  [set frequency and power states](bk4829/sequences/set-frequency.md),
  [RX](bk4829/sequences/rx.md), [TX](bk4829/sequences/tx.md),
  [CTCSS / CDCSS](bk4829/sequences/ctcss.md), [FSK](bk4829/sequences/fsk.md)

## Other

- [Related Beken chips](related-chips.md) (listed for context only)
- Reference drivers built from this knowledge base: [`reference/`](../reference/)
  ([implementation comparison](../reference/comparison.md))
