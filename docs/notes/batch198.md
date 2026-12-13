# Batch 198 (harness only): the new unit tu_001BF8E0 from scratch (staging)

## Summary

- **tu_001BF8E0** (`staging/tu_001BF8E0.c`, 0x1BF8E0-0x1C3350, 20 functions): **14 of the 15
  functions under 0x400 match**, plus the large func_001C1470 (0x570, a gen_variants template,
  MATCH in 5 runs) - **15 C functions**. 2 parked: func_001BFC90 (0x3C4, 95.4%) and the
  template func_001C0380 (0x4F4, 93.1%). func_001C0930 (0xB40), func_001C1F90 (0x7E0) and
  func_001C2770 (0xAF0) stay asm placeholders for the promotion batch, as the queue said.
- The battle's unit / entry pool: the 0x184 unit slots `D_004E5BE0.unit` (types.h Unit88, here
  the view T1BFU), the 0x70 groups `D_004E5BE0.grp` (Rec6C) and the 143 battle entries
  `D_004E5BE0.e` = D_004F5940 (Obj4F5940, 0xC0, here T1BFE; the last 15 from D_004FB4C0 are a
  separate pool). Counting / taking free entries (func_001BF8E0, func_001BF920, func_001BF960),
  finding a unit (func_001BF9C0), creating a unit next to another one (func_001BFAD0,
  func_001C0060), making an entry from a template (func_001BFC90), giving a unit its soldiers
  (func_001C1470: up to ten entries, func_001C0930 sets each one up, func_001C0380 its stats),
  joining a group (func_001C1E70), the scratchpad view distance (func_001C3260) and the
  battle-start set-up (func_001C32E0).
- The 0x4E5BE0 `.bss` row (`unknown_004E5BE0`) is this unit's (see "Unit boundary").
- Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001BF8E0.c --data` - 15/15 match,
  against a copy of include/ (`-I scratch_b198/inc`) and against the live include/; both
  parked files re-run (95.4% / 93.1%) against the live include/ too.
- `tools/loop_guards.py --unit tu_001BF8E0`: 0 guards.

## Per-function table

Runs = compile runs of that function (a run compiles all its variants at once).

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| func_001BF920, BF960, C0880, C1E70, C32D0, C32E0 | 0x10-0x120 | 1 | first form |
| func_001BF8E0 | 0x40 | 2 | `u32 i;` declared before `int n` and the pool pointer; `for (i = 0; i < 15; i++, e++)` |
| func_001C3260 | 0x70 | 2 | `if (c > x) x = fmax(x, c - 50.0f); else if (c < x) x = fmin(x, c + 50.0f);` (min.s / max.s inlines) |
| func_001BF9C0 | 0x110 | 2 | `u32 i;` before `u32 n = D_004E5BE0.n; u32 r;`, the compare `side == u->f79` |
| func_001C02B0 | 0xD0 | 3 | the entry pointer at the top; `T1BFBool has = e->f0C != NULL; p = has ? e->f0C : NULL;` (a materialised bool for the `sltu; beqz` select) |
| func_001BFAD0 | 0x1C0 | 4 | a separate `T1BFU *n` for func_001BF960's result declared before `T1BFW *w`; `u = *p;` as a statement; the counter `k = ++D_004FC4C0[side + 3]; if (D_004FC4C0[side] < k) D_004FC4C0[side] = k;` (one array, tu_001F5F00.c's idiom) |
| func_001C19E0 | 0x220 | 4 | the flag chain `u32 f = 0x280; f |= (...) ? 0x20 : 0x40; e->fB8 |= f | 0x100000;`; the life clamps `T1BF_MAX((s16)MIN(l->f0, D), 0)`; the last one through `int h = D_004E2FD2[0];` |
| func_001C1C00 | 0x270 | 4 | the same chain with `if (u->flags & 0x40) f |= 0x10;`; block locals `s16 a, b, x;` with `x = l->f6; b = MIN(x, D_004E2FCE[0]);` |
| func_001C0060 | 0x250 | 4 | `(int)c.x * 1000.0f + 500.0f` (signed `cvt.s.w`, guide); `int id;` declared before `T1BFU *u;`; the two per-player stores through one array: `D_004FC4D8[side + 2] = u - T1BF_U(0); D_004FC4D8[side] = 0x708;` |
| func_001C1470 (template) | 0x570 | 5 | see "New idioms": a function-scope `T1BFE *e` used by both loops, the clean-up loop through `e = list[j]`, `f |= 0x10000` (not 0x12000), `if (sol > 0) a = ...; else a = b;`, `(s32)cur > 0` |
| func_001BFC90 | 0x3C4 | 8 + pragmas | parked 95.4% |
| func_001C0380 (template) | 0x4F4 | 6 + pragmas | parked 93.1% |

## Parked functions (`staging/nonmatching/tu_001BF8E0/`)

- **func_001BFC90** (95.4%, 11 bad): registers only. The original keeps the position pointer in
  s5 and both flag values in s0; ours puts the pointer in s0. The pointer is numbered last
  whatever its declaration place (720 orders: <= 90%); a second flag variable `g` for the
  0x401 | 0x800 value took it from 90.0% to 95.4%. The call of func_001659B0 needs an int third
  parameter (see "Type conflicts").
- **func_001C0380** (93.1%, 23 bad): two places. (1) The current-life clamp
  `l->f2 = MAX(MIN(f0, MAX(MIN(f0, b), 1)), 0)`: the original selects the raw parameter
  register in the inner MIN and compares a re-extended copy in the outer one - the parameter
  `a` in the inner MIN gives that but renumbers all s-registers (72.9%); (2) `l->f4 =
  MAX(MIN(f0, f2), 0)` loads f2 before f0 in the original.
- Both headers list what was tried and the next idea.

## New idioms (for the guide)

- *Two per-player arrays 8 bytes apart, stored one after the other* (0x1C0060: D_004FC4E0[side]
  and D_004FC4D8[side], one `sll` and one base): write both through the lower array -
  `D_004FC4D8[side + 2] = ...; D_004FC4D8[side] = ...;` (the two-array form computes the index
  twice: 12 bad). The same shape as tu_001F5F00.c's counter (`++D_004FC4C0[side + 3]`).
- *The disassembler's `lui reg, (0x12000 >> 16)` is 0x10000*: the annotation shows the full
  constant of a later `ori ... (0x12000 & 0xFFFF)` elsewhere, but this `lui` stands alone and
  ORs 0x10000 (0x1C1470: `f |= 0x10000`; the 0x2000 / 0x800 `ori`s further down are separate
  flags). Read the immediate, not the comment.
- *A later web beats the compiler's pointer IV, also for a loop's element pointer* (0x1C1470):
  the soldiers loop has `i` (s2), the list pointer IV (s3) and the entry `e` (s1); `e` declared
  inside the loop got s3. One function-scope `T1BFE *e` assigned in the first loop
  (`e = func_00181970()`) and again in the second (`e = list[i]`) makes the second a later web
  (guide "Register numbering", rule 4) - 66.9% -> 76.8% with the slot order below.
- *Stack slots of two spilled locals*: `int big; T1BFRec *orig;` in this order put them at 0x120 /
  0x110 as the original (the reverse order swaps them; guide "stack slots follow the
  declaration order in reverse").
- *Clearing two words of each list element*: one `lw` per element = `e = list[j]; e->fBC = 0;
  e->fB8 = 0;` (`list[j]->fBC = 0; list[j]->fB8 = 0;` loads twice; the 8-fold unrolling is the
  same in both).
- *An s16 select with a fallback*: `if (sol > 0) a = x / sol; else a = b;` (s16 a, b) - the
  `?:` form extends the fallback twice (`dsll32/dsra32` into v1, then into a3; 96.5% -> 100%).
- *An int spilled with `sw` instead of `sq`* (0x1C1470's troops count): `int cur` tested as
  `(s32)cur > 0` matched; plain `cur > 0` spilled it with `sq` (92.3% vs 93.4% before the other
  fixes). Unclear why; noted as observed.
- *Values read before the first store* (0x1C0380): the original loads r->f14 / f16 / f18 and
  forms `0.1f * f16` / `0.1f * f18` before `l->f0 = a` - locals assigned there (88.7% -> 90.9%);
  float-to-s16 results kept as int locals with `(s16)` at the clamp (the original truncates
  without extending at the assignment; 90.9% -> 93.1%).

## Promotion list

- `config/units.csv`: a new row **after `tu_001B5390` (line 48) and before `ModelManager`
  (line 49)**: `tu_001BF8E0,c,0x1BF8E0-0x1C3350,,,`
  No `.rodata` column yet: the unit's `.rodata` 0x377DD0-0x377DF0 is jtbl_00377DD0, the jump
  table of the asm func_001C0930; D_003772B0 (asm func_001C2770) and D_0038C9F0 (asm
  func_001C0930) are the asm's too. None of the 15 C functions uses `.rodata` (checked in the
  unit's asm: the three references are at 0x1C0930-0x1C1470 and 0x1C2770-0x1C3260;
  `tools/rodata_range.py --staging` stopped on a missing `asm/matchings/tu_00250FD0/...` file of
  another unit during the concurrent real-build batch). When func_001C0930 becomes C the column
  is `0x377DD0-0x377DF0`.
- *Data the C functions use as externs*: types.h's D_004E5BE0 (`Big4E5BE0`, macros `T1BF_U(k)`
  / `T1BF_E(k)`), D_004F5940 (as `T1BFE[]`), D_004F2A00 (`Rec6C[]`), D_004FB4C0 (the 15-entry
  pool, `u8[]` + `T1BF_EPOOL`), D_004FC480 (u32[]), D_004CA8C0, D_004E2F70, D_004C7850
  (sc_ubase.h); tu_001A1EB0.c's D_004E2FCC / CE / D0 / D2 (s16[]); tu_001C3350's `.bss`
  words D_004FC4C0 / D_004FC4CC (counters, int[]), D_004FC4D8 / D_004FC4E0 (per-player timer /
  unit index, int[]). No `.data` / `.bss` column (everything stays extern).
- *Linkage* (`tools/users.py --unit-funcs`, `tools/refs.py`): called from other units, stay
  global: func_001BF9C0 (tu_00245B90), func_001BFAD0 (tu_0017D360), func_001BFC90 (parked;
  tu_001C3350, tu_001D5740), func_001C0060 (tu_001D5740), func_001C02B0 (tu_0017DAE0,
  tu_001F2180, tu_001F5F00), func_001C1470 (tu_0017DAE0, tu_001C3350, tu_001F5F00), func_001C19E0 /
  func_001C1C00 (sc_ctrl.c, asm callers), func_001C1E70 (tu_0019BA20, tu_001DB650, tu_001F2180),
  func_001C2770 (asm; tu_0019BA20), func_001C3260 (tu_0017DAE0, tu_001C3350), func_001C32D0
  (tu_001F2180, tu_0020ABD0 as a callback), func_001C32E0 (StateBattle.c). Only called inside
  the unit (`static` candidates): func_001BF8E0, func_001BF920, func_001BF960, func_001C0380
  (parked), func_001C0880, func_001C0930 (asm), func_001C1F90 (asm, only from func_001C32E0).
  The file keeps them global for now (all match that way).
- *Type conflicts*:
  - tu_001D5740.c declares `T57E *func_001BFC90(T57Tmpl *t, int k)`; the definition takes
    `(T1BFU *t, T1BFE *src)` - the second parameter is an entry pointer (tu_001D5740 passes 0).
  - tu_001DB650.c declares func_001C1E70's first parameter `void *`; here `T1BFW *` (the 0x20
    unit template), tu_001F2180.c `T1F2W *`.
  - func_001659B0 (tu_001652F0's definition `(Chara *o, u32 f, u8 v)`): func_001BFC90's call
    passes the kind byte without `andi 0xFF`, so the third parameter is int at this call; the
    parked file uses a local int prototype (`func_001659B0_i` + #define). The u8 form costs
    one `andi`. Decide at the promotion of func_001BFC90 (an int parameter in tu_001652F0 if its
    own code allows it).
  - func_001F45D0 (tu_001F2180.c, `T1F2U *`) and func_001F9230 (tu_001F6F20.c) are declared
    here with this file's unit view `T1BFU *`.
  - func_001BF8E0 is defined `int`; func_001C1470 compares it as `(u32)func_001BF8E0() < n + 1`
    (the original `sltu`).

## Unit boundary

- **Start (tu_001B5390, 0x1B5390-0x1BF8E0): the row start stands** (batch 192 already checked
  it from the other side): no call in either direction, no shared data (tu_001B5390's `.bss`
  ends at 0x4E5BE0), different subjects (message windows vs. the unit pool).
- **End (tu_001C3350, 0x1C3350-0x1C40D0, 4 functions): the row end stands - a unit of its
  own.** tu_001C3350 calls this unit's func_001BFC90, func_001C1470 and func_001C3260, but all
  three are called from other units too (global anyway); this unit calls nothing in
  tu_001C3350; no static function crosses the line (tu_001C3350's 0x1C39D0 has no caller, so
  it is its own static). The `.bss` agrees: tu_001C3350's 7 private words start at 0x4FC4B4.
- **The `.bss` after 0x4E5BE0 (row `unknown_004E5BE0`, 0x4E5BE0-0x4FC4B4) is this unit's** -
  recommend renaming the row to `tu_001BF8E0`:
  - `.bss` follows the link order here: tu_001B5390's ends at 0x4E5BE0, tu_001C3350's starts at
    0x4FC4B4, ModelManager.c's at 0x4FC500. The unit between them in the text is
    tu_001BF8E0, and it is the unit that manages this block (it takes free entries from the
    pool D_004FB4C0 and the slots of D_004FC480, walks the unit list by `n`, creates units and
    entries, links soldiers).
  - What is in it, by address: **one object, `D_004E5BE0` (types.h `Big4E5BE0`)**, 0x4E5BE0-
    0x4FC4AC: units `unit[0x184]` 0x4E5BE0, groups `grp[0x70]` 0x4F2A00 (= D_004F2A00), the
    143 entries 0x4F5940-0x4FC480 (= D_004F5940; the last 15 from 0x4FB4C0 = D_004FB4C0, the
    pool of func_001BF8E0 / func_001BF920), D_004FC480 / 484 / 488 / 48C (inside the struct's
    pad), `list[6]` 0x4FC490, `n` 0x4FC4A8. Then **D_004FC4AC / D_004FC4B0** (8 bytes up to
    0x4FC4B4): used by ScenePreBattle, this unit's asm func_001C0930, tu_001C3350's 0x1C3DB0 and
    tu_001D5740 - they may be this unit's last two words or tu_001C3350's first two; nothing
    decides it, so keep the split at 0x4FC4B4.
  - Order against the text: the addresses do not follow the order of first use in the text
    (the first function, 0x1BF8E0, uses the pool at 0x4FB4C0; 0x1BF960 uses 0x4FC480; 0x1BF9C0
    the list count 0x4FC4A8 and the units at 0x4E5BE0) - which fits one struct object laid out
    by its members (sc_ctrl.c's 0x1884E0 addresses `list` and `n` from the block's base
    register, types.h), not separate variables.
  - Other users of the block: sc_ctrl.c (units, list, n, D_004FB4C0), tu_0019BA20, tu_00180FF0,
    tu_00181970, tu_001C3350, tu_001DB650, tu_001F2180, tu_001F5F00, tu_0020ABD0 and more - it
    stays extern in every C file; only the map / docs change.
- `.rodata` 0x377DD0-0x377DF0 (the map's row `tu_001BF8E0`): jtbl_00377DD0 of func_001C0930 -
  this unit's, as the map says.

## What remains

- Asm: func_001C0930 (0xB40, the soldier set-up with the jump table), func_001C1F90 (0x7E0,
  the battle-start set-up called by func_001C32E0), func_001C2770 (0xAF0, makes a unit from a
  template) - for the promotion batch.
- Parked: func_001BFC90 (95.4%), func_001C0380 (93.1%).

## For the next review

- Boundary answers: both row ends stand; the `.bss` row `unknown_004E5BE0` (0x4E5BE0-0x4FC4B4)
  is tu_001BF8E0's (rename it), D_004FC4AC / 4B0 undecided, split kept at 0x4FC4B4 - NEEDS
  FABLE: boundary.
- Prototype decisions at promotion: func_001BFC90 in tu_001D5740.c, func_001C1E70 in
  tu_001DB650.c, func_001659B0's third parameter (int at this unit's call).
- Guide candidates: the `lui (0x12000 >> 16)` annotation trap; the later-web element pointer of
  a loop; the two-arrays-one-base store.
