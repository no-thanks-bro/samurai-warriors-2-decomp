# Batch 112 (harness only): tu_001DB650, the battle unit groups (0x1DB650-0x1DD9B0)

Queue item 112. Staging file `staging/tu_001DB650.c`, parked files in
`staging/nonmatching/tu_001DB650/`.

## Summary

- **29 / 31 functions MATCH** in the harness (0x1BE4 of the 0x2360 bytes of text), checked with
  the live `include/` and `tools/verify.sh staging/tu_001DB650.c` (VERIFY PASS, 29/29).
  **2 parked**: func_001DBC10 (0x430, 97.4%, scheduling of one magic constant and one nop) and
  func_001DD0D0 (0x2A8, 82.9%, parameters coloured first).
- The unit is the **group (squad) module** of the battle: D_004E5BE0.grp[0x70] records of 0x6C
  bytes (13 member slots, 5 enemy slots f34[], strength f48 / f4C, a timer f50, 128 "seen" bits,
  flags at 0x68) over the 0x184 units (0x88 bytes) of D_004E5BE0.unit[]. The wrappers
  0x1DC040-0x1DC640 apply sc_ctrl's unit setters (func_001F5F00 / 5FA0 / 6240 / ...) to every
  member of a group; 0x1DB650 / 0x1DC960 / 0x1DCC30 search groups; 0x1DBC10 dissolves a group
  when its leader leaves; 0x1DD720 is the per-frame group tick.
- No .rodata (`tools/rodata_range.py --staging`: none), no .data / .bss of its own.
  `tools/loop_guards.py --unit tu_001DB650`: no guards.
- The file uses unit-private views `TdbUnit` (0x88) / `TdbGrp` (0x6C) / `TdbE` (0xC0) because
  types.h's `Unit88` lacks most of the members and `Rec6C` is opaque (promotion list below).

## Per-function table

Functions matched before the context compaction of this session have no exact run count
("early"); the ones after it are counted (one run = one harness call, variants included).

| address | size | link | runs | what made it match |
|---|---|---|---|---|
| 1DB650 | 0x2C8 | static? | 7 | tdb_count (below), `n = tdb_count(g) - 1`, tdb_cap (`if (f) return MIN(..., 9); return 7;`), `return g;` after an if / else whose else ends in `continue`, `for (g = .., best = NULL, k = 4; ..)`, decl `u32 k; TdbGrp *g; TdbGrp *best; TdbUnit *l;` |
| 1DB920 | 0x160 | global | early | `u32 k; TdbGrp *g;` + init `g = TDB_GRP(0), k = 0`; `pct * g->f48` |
| 1DBA80 | 0x16C | global | early | the `TdbBool` enum select (below) |
| 1DBBF0 | 0x14 | global | draft | |
| 1DC040-1DC640 | 15 fns | global | draft | member wrappers; int parameters where sc_ctrl.c has u8 |
| 1DC3B0 | 0xA4 | global | draft | tdb_leave inline |
| 1DC6A0 | 0x2C0 | static? | 3 | `u32 j; u32 k;` (k s1), `n = n > 2 ? n - 2 : 0` (`n >= 3` gives `sltiu v1`, not `at`), `if (!(D & 2) \|\| f(p2) == 0xFFF) return 0;` |
| 1DC960 | 0x240 | global | early | p1, p2, c declared in that order (stack slots) |
| 1DCBA0 | 0x84 | global | draft | |
| 1DCC30 | 0x2D4 | global | 2 | tdb_count; cells declared `c, bc, p1, p2` (bc lives in s6 but keeps slot 0x98); `u32 k; int bv; TdbGrp *g; TdbGrp *best;`; `int lim; int lv;`; lv and lim set in both arms |
| 1DCF10 | 0x1C0 | static? | early | tdb_epos inline for e[u->f14]; the direct member for e[0] / e[1] |
| 1DD380 | 0xD4 | static? | early | TdbBool arms + materialised test |
| 1DD460 | 0x2B8 | static? | early | `TdbBool has = t != NULL; if (!has) continue;` |
| 1DD720 | 0x208 | global | early | `u32 k; TdbGrp *g;` + init `g = TDB_GRP(0), k = 0` |
| 1DD930 | 0x80 | global | draft | |
| 1DBC10 | 0x430 | global | 8 | PARKED 97.4% |
| 1DD0D0 | 0x2A8 | static? | 5 (+ early) | PARKED 82.9% |

"static?" = only called from this unit (see Linkage); all match as global functions.

## Parked

- **func_001DBC10** (97.4%, 10 bad, scheduling): everything is exact (stack, registers, branch
  shape) except the /44 magic of `m->info - D_004C7850[0]`: the original builds it `lui v0; ori
  v1, v0` after `lw a1, 8(s1)` and puts `addiu v0, 0x1F9; nop` after the mult; ours `lui v1;
  ori v1, v1` earlier. Plus one dead nop after `beqz at` of the 0x1FA-0x1FD range test. Tried:
  `||`, nested arms (best), `>= && <=`, a switch, inlines for the test and for idx.
- **func_001DD0D0** (82.9%, 29 bad, register colour only): the original gives n / sum the high
  registers (s3 / s2, zeroed first in the prologue) and the parameters g / l s1 / s0; ours
  g s3, l s2, n s1, sum s0. This is batch 96's open case (a parameter coloured first against the
  numbering rule). Tried: local copies of the parameters, decl orders and types, `register`, an
  inline for `sum / n`.

## New idioms (for the guide)

- *Member count without a guard but with an unfolded pointer set-up* (`daddu i, 0; ...; sll v0,
  i, 2; addu a0, g, v0; nop; loop:` - no `sltiu` guard): an inline do-while with a chained zero
  init, `u32 i; int n; i = n = 0; do { if (g->u[i]) n++; } while (++i < 13); return n;`. The
  `for` with `i = n = 0` keeps a guard; plain inits fold the set-up; `int n` declared before
  `u32 i` swaps their registers. Three functions here (0x1DB650, 0x1DCC30, 0x1DBC10).
- *`b END; nop; nop; else: li 7; nop`* (a dead nop after the branch, one after the else):
  an inline `if (f) return TDB_MIN(f->fF * 6 / 5, 9); return 7;`. The if / else written in
  place gives a select without the nops.
- *`n - 1` in the delay slot of the next branch* (not sunk into both arms): `n = tdb_count(g) -
  1;` - a separate `n--;` is duplicated into each use.
- *`return g` placed after the else arm* (`b RET` from the then arm, `b CONT; sw; nop` in the
  else arm): `if (A) { if (n >= lim) continue; *out = ...; } else { ...; continue; } return g;`.
- *A loop's element variable in the lowest register*: reuse a local that is dead by then (here
  the leader `l` of the start, `l = g->u[k];`). Its later web is coloured first; a fresh
  `TdbUnit *m` came out one register higher than the original's (0x1DBC10).
- *`sltiu at` (branch) vs `sltiu v1` (value) for a clamp to zero*: `n > 2 ? n - 2 : 0` gives the
  branch form, `n >= 3 ? n - 2 : 0` the value form.
- *An enum-typed flag keeps if / else arms* (`beqz; b; li 0 / li 1`, as `opt_rebuildconditionals
  off`): `TdbBool k; if (fl & 0x80) k = 0; else k = 1;` - a u8 or int local is if-converted.
  The same enum local holding a test, `TdbBool has = p != NULL; if (has)`, gives the original's
  materialised `sltu v, zero, p; beqz v`.
- *e[k] chara pointer*: for a variable k pass the record pointer into an inline
  (`tdb_epos(TDB_E(k))`), else 0xFD60 + 0x14 fold into one constant; for a constant k the direct
  member `*(Chara **)&D_004E5BE0.e[0].data[0x14]` folds into %lo as the original does.
- *Cells as u16*: the (x, z) byte pair is copied with `lhu / sh`; a 2-byte struct copy gives `lh`,
  so `TdbCell` is a union with `u16 w` and the copies use `.w`.

## Unit boundary

- **Start 0x1DB650 (after StateBattle) kept.** No function of this range calls StateBattle or
  is called by it; no register is kept across a call into a neighbour; no data of its own (the
  .bss order test has nothing to test); no table holds its functions; StateBattle is the state
  machine of the battle, this range is the group module. Nothing joins it to StateBattle's file.
- **End 0x1DD9B0: open.** tu_001DD9B0 (0x1DD9B0-0x1DDC50, 4 functions, asm; called only from
  tu_001C3350) also works on group records (a 0x6C memcpy, flags at 0x68, D_004F2A00) and may be
  the rest of this file, but there is no hard evidence (no static callee across the border, no
  kept registers, no shared data). The file-map row is kept; a later batch can test it.

## Linkage

- Called from outside: 0x1DB920 (sc_ctrl, tu_0017D360), 0x1DBA80 (sc_ctrl, tu_0017D360,
  tu_001BF8E0), 0x1DBC10 (sc_ctrl, tu_001C3350, tu_001D5280, tu_001F2180), 0x1DC040-0x1DC640
  (sc_ctrl), 0x1DC960 / 0x1DCC30 / 0x1DD720 (tu_001BF8E0), 0x1DCBA0 (tu_001BF8E0, tu_001F2180),
  0x1DD930 (tu_001BF8E0).
- Only called inside the unit (static candidates): 0x1DB650 (from 0x1DBC10), 0x1DBBF0 (from
  0x1DD930), 0x1DC6A0 (from 0x1DC960 / 0x1DCC30), 0x1DCF10 / 0x1DD0D0 / 0x1DD460 (from 0x1DD720),
  0x1DD380 (from 0x1DD460). All match as global; 0x1DD930 keeps g in s0 across its call of
  0x1DBBF0, so 0x1DBBF0 at least looks global. Linkage does not change these functions' code.

## Promotion list

1. `config/units.csv`: `tu_001DB650,c,0x1DB650-0x1DD9B0,,,` between StateBattle and tu_001DDC50
   (no data ranges).
2. Types: either keep the unit-private views (TdbUnit / TdbGrp / TdbE, TdbCell, TdbXZ, TdbF04)
   or move them into types.h: Unit88 needs f00 (leader), f04, f14 (index into e[]), f18 (the
   unit it fights), f38, f40 (cell), f44, f79 (side), f7A (state), f7B, f7C; Rec6C becomes the
   group record (u[13], f34[5], f48, f4C, f50, bits[4], flags at 0x68).
3. Prototypes: sc_ctrl.c declares this unit's functions with `Rec6C *`; func_001F5F00 / 5FA0 /
   6240 are declared there with a `u8` parameter, this unit needs `int` (no `andi` at its calls) -
   re-check sc_ctrl's callers before changing. func_00191510 is declared in tu_00300360.c with
   `T302XZ *` (same shape as TdbXZ). func_0021E010 lives in tu_0021DBE0.c and is not in its
   header. func_001DB650's out parameter is used as an `int` by 0x1DBC10 (`bgtz`): declare it
   `int *out` when 0x1DBC10 is promoted. D_00484390 / D_004849C0 are read as
   `D_00484350[0 / 1].f40.x / .z`.
4. Parked files: `staging/nonmatching/tu_001DB650/func_001DBC10.c` and `func_001DD0D0.c` (each
   compiles alone; they carry a copy of the file's types and helpers).

## What remains

- The two parked functions (above). The end boundary (tu_001DD9B0).

## Tool kept in scratch

`scratch_s112/users.py` (container python): lists every user of the given symbols (hi / lo,
gp-relative, `.word` and `jal`) grouped by unit, or with `--unit-funcs <unit>` the callers of
each function of a unit. That is the "who calls whom" check of a boundary in one command, e.g.
`tools/dk.sh python3 scratch_s112/users.py --unit-funcs tu_001DB650`. Worth a place in tools/.

## For the next review

- The do-while count and the `if (f) return MIN(...); return 7;` inline explain the "extra nop"
  shapes of three functions; other parked functions with a stray `nop` before a loop or after
  a `b` may be inline helpers of the original.
- func_001DD0D0 is a clean small sample of the open colouring case (params low, accumulators
  high) for a study.
