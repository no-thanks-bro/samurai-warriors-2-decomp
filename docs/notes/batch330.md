# Batch 330 (harness-only study): fast lane, 25 parked functions in 12 units

## Part A - StateShop: func_002E18F0, func_002E3720

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_002E18F0 | 0x2F0 | MATCH (was 92.0%) | the big table D_00378680 read as a member of a `const` struct object; a plain `for`; the level in a local |

Fix file: `staging/fixes/StateShop__func_002E18F0.c`. It needs one line in `config/symbol_addrs.txt`:
`// ld: D_00378680_CT = 0x378680;` (until it is there `check_fixes.py` warns about the undefined symbol).

### Idioms

- `[regs]` / `[order]` a loop's preheader loads a table value once (`lbu a3`), yet the same byte is read again through a hoisted address inside the
  loop (`lbu 0(t0)`); ours has the preheader in another order -> the table is a `const` struct **object**: `extern const Tbl T;` and `T.r[id].f0` written
  in the loop. A cast of an array (`((const Tbl *)D_X)->r[id]`) hoists only half of it, a `const u8 D_X[]` with a cast nothing.
- `[regs]` a value kept across a loop in another t-register -> `(int)id > e2` with the cast although `id` is an int (func_002E18F0: 87.7% without it).
- `[regs]` two bytes compared twice (`<`, then `==`) in swapped registers -> the left one in a local set just before the first compare.
