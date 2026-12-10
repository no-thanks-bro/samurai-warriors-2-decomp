# Batch 173 (real build): tu_00343F40 and tu_00342260 promoted

## Summary

Step 1 done: both staging units of batch 174 promoted as C units, sha1 OK at the first build
each. tu_00343F40: 23 of 24 C, its whole `.data` row (24 initialised-local templates) and its
three jump tables from the C object. tu_00342260: 11 of 15 C, its two `.sdata` words from C.
Progress 45.656% (3053) -> 46.170% (3087 functions), 96 C units. Two new headers.
`tools/rodata_range.py` now stops when `asm/` lacks a tagged function (the cause of batch
174's "no .rodata").

(Steps 2 / 3: see below - this file is updated as the batch goes on.)

## Step 1: the promotions

- `config/units.csv` (the main session's decision, the file map's rows unchanged):
  `tu_00342260,c,0x342260-0x343710,,,0x39C2F0-0x39C2F8` before RelayCamera and
  `tu_00343F40,c,0x343F40-0x346AD0,0x399650-0x3996B0,0x36F610-0x36FA90,` after it.
- One unit at a time: configure, `tools/promote.py <Unit>`, the parked files moved
  (`git mv`) from `staging/nonmatching/<Unit>/` to `nonmatching/<Unit>/` with their check line
  pointing at `src/`, `--data` clean (23/23 and 11/11, every data item `data OK`), `ninja`
  sha1 OK at the first build for both. tu_00343F40 is the first unit whose `.data` row comes
  from function-local initialised arrays (batch 174's idiom 1): the 24 templates (0x24 bytes,
  0x30 apart) and the jump tables @976 / @975 (emitted in that order, at 0x399670 / 0x399690)
  all land where the original has them - no spacing problem.
- Progress: 45.656% (3053) -> 46.098% (3076, tu_00343F40) -> 46.170% (3087, tu_00342260).
- `staging/tu_00343F40.c` and `staging/tu_00342260.c` deleted (the units are verified in the
  build; no other agent was running).
- RelayCamera's parked 0x343710 (96.6%) / 0x343800 (92.1%): unchanged after both promotions
  (`tools/check_parked.sh`); the three moved parked files keep their scores (91.2%, 65.1%,
  85.0%).

### Shared declarations

- `include/tu_00342260.h` (new; tu_00342260.c, StateBattle.c, StgAmbient.c, tu_001DDC50.c,
  tu_001DEA00.c include it): `func_00343410(int)`, `func_003434B0(void)`,
  `func_00343530(f32)`, `func_003435A0(int, int)`, `func_00343660(void)`. The last two moved
  from types.h (batch 123); StateBattle.c dropped three local copies, tu_001DEA00.c one.
- `include/tu_00343F40.h` (new; tu_00343F40.c, ItemModel.c, sc_ctrl.c include it):
  `func_00346390(int i, int n)`, `func_00346750(int first)`; ItemModel.c and sc_ctrl.c dropped
  their copies (same types, other parameter names).
- `tools/harness_all.py`: 96 units, 0 bad; `tools/check_parked.sh`: 157 OK, none moved;
  ninja sha1 OK.

### `tools/rodata_range.py` and batch 174's "no .rodata"

On the same staging file (unchanged since batch 174) the tool now gives the right answer
(`rodata 0x399650-0x3996B0`, three jump tables `ok`). The tool had not changed since batch 89,
and nothing it reads besides `asm/` can hide the jump tables (symbol and function addresses
fall back to their names when the build map lacks them). So batch 174 ran it while a
real-build agent's configure.py was rewriting `asm/` (batches 169 / 171 ran at the same time):
the unit's functions had no asm, so no C function used anything. The fix: the tool now checks
that every `//@`-tagged function of the file has its code in `asm/` (C functions are under
`asm/matchings/`) and stops with "configure.py is probably rewriting asm/ ... run this again in
a minute" otherwise (tested with a fake tag). The brief's batch-92 rule (re-run an odd answer)
is now enforced for this tool.
