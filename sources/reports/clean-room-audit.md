# Clean-room similarity audit

- reference files: 9
- third-party corpus files scanned (unique content): 633
- thresholds: exact >= 40 tokens, structural >= 60 tokens
- code runs over threshold: 0
- data-table runs over threshold (facts, e.g. register tables): 0

Tokens ignore comments and whitespace; numbers are normalised to integer values.
A run is a *data table* when >= 80% of its tokens are numbers or punctuation.
Exact mode keeps identifiers; structural mode replaces them with `ID`.

## Summary: longest run per reference file

| reference file | longest code run (exact) | longest code run (structural) | longest data run |
|---|---|---|---|
| bk4819.h | - | - | - |
| bk4819_regs.h | - | - | - |
| bk4829.h | - | - | - |
| bk4829_regs.h | - | - | - |
| bk48xx_bus.h | - | - | - |
| bk48xx_hal.h | - | - | - |
| bk4819.c | - | - | - |
| bk4829.c | - | - | - |
| bk48xx_bus.c | - | - | - |

## Code runs (top 5 per reference file)

None.


## Data-table runs (top 5 per reference file)

None.

