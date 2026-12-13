# Batch 193 (real build): large functions of the units promoted in batches 189 / 191

## Summary

- tu_002C2160: func_002C2160 (0x6B0, the page dispatcher with the jump table jtbl_0038E860) and
  func_002CC9B0 (0x770, the W.f360 frame sequence) matched; the unit's `.rodata` range grew to
  0x38E860-0x38E900 (main session's decision in the queue item: `tools/rodata_range.py
  tu_002C2160 --also func_002C2160` gave every item of 0x38E860-0x38E8A0 as used only by this
  unit's C: the table by func_002C2160, "%d" D_0038E898 by func_002C3610).

## Per-function table

| unit | function | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| tu_002C2160 | func_002C2160 | 0x6B0 | 1 | the unit's t2c_at / t2c_to in record order, a new t2c_put (pb_put's form) for the loop's record pairs with `i * 0x16` arguments (two IV locals: 89%); cases 6 and 7 written out twice (the original has two equal copies) |
| tu_002C2160 | func_002CC9B0 | 0x770 | 3 | func_002C3E80's frame-sequence form; the r[] copy-back at frames 9 / 0xE as `t2c_put` + `t2c_to` (at + to: 91.8%, the loads of r[] in another order); static (only func_002CD5D0 calls it) |

## The rodata range of tu_002C2160

- `config/units.csv`: `tu_002C2160,c,0x2C2160-0x2CDB80,0x38E860-0x38E900,,` (was 0x38E8A0).
- `extern char D_0038E898[]` ("%d", func_002C3610's) is gone: func_002C3610 passes the literal
  `"%d"`. MWCC emits the jump table of func_002C2160, then the literal, then the two tables of
  func_002C4BC0 / 0x2C4CB0 - `--data` 4/4 items OK, ninja sha1 OK at the first build.
- Prototype change inside the unit: `int func_002CC9B0(void *a, int b)` -> `static int
  func_002CC9B0(CpBuf *pk, int k)` (no other unit declares it).
