# BK4819 / BK4829 documentation

## Navigation

- [Common](common/) - concepts shared by both chips (SPI bus, register conventions, clocking). TBD
- [BK4819](bk4819/) - registers, features, sequences. TBD
- [BK4829](bk4829/) - registers, features, sequences. TBD
- Radios - Quansheng UV-K5 / K6 / K1 and others using these chips. TBD
- Conflicts - places where sources disagree. TBD
- [Related chips](related-chips.md)

## Citation and confidence convention

Every claim cites its source from `sources/catalog.yaml`:

- `[S0007 p.12]` - page 12 of source S0007 (PDF).
- `[S0003 driver/bk4819.c#L410]` - file and line in code source S0003 (at the cataloged commit).

Each claim carries a confidence tag:

| Tag | Meaning |
|---|---|
| DS | Stated in a datasheet |
| MULTI | At least 2 independent implementations agree |
| SINGLE | Only one implementation/source shows it |
| INFER | Inferred, not stated directly |
| CONFLICT | Sources disagree (see conflicts page) |
| NOVEL | New finding not present in any source (e.g. from own testing) |
