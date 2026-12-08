# Batch 134 - tu_00197AB0 from scratch (harness only)

## Summary

- New `staging/tu_00197AB0.c`: text 0x197AB0-0x19A520 (0x2A70 bytes, 43 functions), the script
  condition evaluator of sc_ctrl.c (a tree of 0x12-byte nodes, 32 leaf tests, "any" / "all"
  groups, the entry func_0019A470).
- **39 of 43 MATCH** (0x2510 of 0x2A70 bytes), `--data` OK (7 C jump tables), rodata range
  0x3777D0-0x3779E0 all `ok`, `tools/verify.sh staging/tu_00197AB0.c` PASS against the live
  `include/` (header snapshot refreshed at the end; batch 127 was editing headers).
- **4 parked** in `staging/nonmatching/tu_00197AB0/` (each header: score, diff class, tries,
  re-run command): func_00197C10 97.5%, func_00199120 98.5%, func_00199510 55.6%, and
  func_00198C20, which MATCHES as long as func_00197C10 is static C (see Parked).
- Unit boundary: its own file (evidence below). `NEEDS FABLE: no` for the boundary.
- Runs: about 10 full-file compiles plus about 30 `--variants` runs (templates with
  `gen_variants.py`; up to 144 versions in one run).

## Functions

Every function's "what decided it" beyond the first draft. "Draft" = matched in the first
full-file runs (after the unit-wide fixes of the next section).

| addr | size | result | what decided it |
|---|---|---|---|
| 197AB0 | 0x160 | MATCH | range test with the bound on the left of the lower tests: `lo[0] <= x && x <= hi[0] && lo[1] <= z && z <= hi[1]` (`x >= lo[0]` gives a materialized `slt v0`); `u8 z; u8 x;` order |
| 197C10 | 0x140 | parked 97.5% | case 0 before case 1; case 1 as `return func_00197AB0(...)` |
| 197D50 | 0xD0 | MATCH | draft |
| 197E20 | 0x1F0 | MATCH | declaration order u, v, r, n, g, m (48-version perm: the group pointer / group index pair in s0 / s1) |
| 198010 | 0x80 | MATCH | draft (the compare helper: op 0..5 on two ints) |
| 198090 | 0x80 | MATCH | draft |
| 198110 | 0x60 | MATCH | draft |
| 198170 | 0x180 | MATCH | `int c = (u32)a[1] == T197_GS->pl[k].chara;` (the u32 cast swaps the two registers of the xor) |
| 1982F0 | 0x150 | MATCH | `case 0: k = 0; break;` (own block), `T197_GS->f2548[k][3]` |
| 198440 | 0x90 | MATCH | case order 0, 1, 3, 2 |
| 1984D0 | 0x30 | MATCH | draft |
| 198500 | 0x110 | MATCH | group through `T197_UB->grp[..]` (base register shared with the unit) |
| 198610 | 0x1F0 | MATCH | `T197_UB` in case 11 |
| 198800 | 0x340 | MATCH | `t197_pos` as `if (..) return f30; return f28;` (call argument order), `(u32)i` loop index, declaration perm, one `return r;` |
| 198B40 | 0xE0 | MATCH | `u32 i;` declared before `T197Unit *u = T197_U(0);` |
| 198C20 | 0x1F0 | parked (MATCH with static 197C10) | declarations id, i, r, u; one `return r;` with if / else; `(u32)i` |
| 198E10 | 0xB0 | MATCH | draft |
| 198EC0 | 0x120 | MATCH | declarations id, i, j, r; `r = 0;` before `j = ...`; `else if (func_00197E20(...)) r = 3;`; one return |
| 198FE0 | 0x70 | MATCH | draft |
| 199050 | 0x80 | MATCH | draft |
| 1990D0 | 0x50 | MATCH | draft |
| 199120 | 0x220 | parked 98.5% | `lo <= n && n <= hi` range form |
| 199340 | 0xC0 | MATCH | `T197_GS->pl[a[2]].f08` for the variable index |
| 199400 | 0x80 | MATCH | draft |
| 199480 | 0x90 | MATCH | `T197_UB->grp[u->f10].flags` |
| 199510 | 0x90 | parked 55.6% | `int v = pl.f04; v -= blk;` as two statements |
| 1995A0 | 0x1C0 | MATCH | one `return r;` (if / else instead of returns), `(u32)i` in both loops, `r = 0;` before the unit block |
| 199760 | 0x80 | MATCH | draft |
| 1997E0 | 0x100 | MATCH | hp halfwords through `(T197Hp *)(D_004E5BE0.e[u->f14].data + 0x80)` |
| 1998E0 | 0x120 | MATCH | declarations k, id, r, t, i; `{ u8 z = t != 0x184; if (!z) return 0; }` |
| 199A00 | 0x100 | MATCH | dispatcher r-form (below) |
| 199B00 | 0x70 | MATCH | draft |
| 199B70 | 0xB0 | MATCH | draft |
| 199C20 | 0xE0 | MATCH | draft |
| 199D00 | 0x80 | MATCH | draft |
| 199D80 | 0xA0 | MATCH | dispatcher r-form |
| 199E20 | 0x110 | MATCH | dispatcher r-form |
| 199F30 | 0x120 | MATCH | dispatcher r-form |
| 19A050 | 0xA0 | MATCH | draft |
| 19A0F0 | 0x1E0 | MATCH | `if (t < 0xE \|\| t >= 0x1A) { return; }` before the switch |
| 19A2D0 | 0xF0 | MATCH | loop tail `c += k; sum += k;` (in that order) |
| 19A3C0 | 0xB0 | MATCH | loop tail `n->res &= c->res; c += k; sum += k;` |
| 19A470 | 0xB0 | MATCH | case 0xFF before 0xFE |

Unit-wide fixes (runs 1-4, 17 -> 30 MATCH): leaves return `u8`; the dispatchers keep a `u8 r`
(`switch (..) { case X: r = f(n->a); break; ... default: r = 0; break; } return r;`, which gives
the `andi v0, v0, 0xFF` in the delay slot); switch cases ordered by the original's compare chain
(MWCC compares in reverse source order and lays the bodies out in source order); the game state
through the cast view `T197_GS` for a variable index; static same-file callees.

## Parked

- **func_00197C10** (0x140) 97.5%, 2 bad: the loop exit `b` - the original fills its delay slot
  with the epilogue's `ld ra` and branches to `jr ra`; ours branches to `ld ra` with a nop. Tried
  (about 7 runs): break / return forms in and after the loop, `return 0` at the end, int r
  without initializer, explicit default, the loop as while / indexed / with a member local /
  `goto`. Next: a do-while, or the outer `u->f10 < 0x70` test as an early `break`.
- **func_00198C20** (0x1F0): MATCHES with func_00197C10 as static C (it keeps t4-t6 across that
  call). Against the extern prototype of the parked func_00197C10 it gives 71.4% (s-registers,
  frame 0x40 -> 0x60). Un-park the two together, both static again.
- **func_00199120** (0x220) 98.5%, 3 bad, scheduling only: before the switch the original does
  `lui v0; lui v1; lw v0, D_004E2DF0; lw a0, D_004E2DC4` (the switch value first); ours loads
  D_004E2DC4 first and reuses v0. About 10 runs; tries in the file's header.
- **func_00199510** (0x90) 55.6%, 16 bad: the original reads a[0], a[3], a[1], a[2] and keeps the
  0x4C7840 block's base in a1, the game state's in v0; ours reads a[1] before a[3] and swaps the
  bases. Every operand form of the difference as a call argument gives the same 26 bad (MWCC
  canonicalizes it); only `v -= blk;` as a statement moved it (to 16). Tries in the header.

The four are not static in the staging file (prototypes at the top) while they are asm.

## New idioms (for the guide)

1. **Range test, lower bound on the left.** `lo <= x && x <= hi` gives two branch-form tests
   (`slt at, x, lo; bnez at` and `slt at, hi, x; bnez at`). `x >= lo` gives a materialized
   `slt v0, x, lo; bnez v0` for the lower test only (197AB0, 199120; also with `(s16)` bounds).
2. **Range guard before a switch as an early return.** `if (t < 0xE || t >= 0x1A) return;` then
   the switch gives `sltiu v1, 0xE; bnez v1, end; sltiu v1, 0x1A; bnez v1, body; b end`. The
   `if (t >= 0xE && t < 0x1A) { switch }` form is two instructions shorter (19A0F0).
3. **Loop tail order is kept.** `c += k; sum += k;` and `sum += k; c += k;` schedule
   differently (19A2D0, 19A3C0: 144- and 48-version perms, the declaration order did not matter).
4. **A static same-file callee's registers are known to its callers.** MWCC keeps t-registers
   across a call to a static C function compiled earlier in the file. A caller that matches
   that way fails when the callee is parked (extern prototype): park caller and callee together
   (198C20 / 197C10).
5. **Inline written with if / return evaluates call arguments in the other order.** A helper
   `if (c) return a; return b;` vs `c ? a : b` inside a call's argument list changed the order in
   which the two arguments of func_0018C890 are computed (198800).
6. **`(u32)` on a u16 operand of `==` against an int member** changed only the register
   colouring of the xor (198170) - try it when the two operands' registers are swapped.
7. **Obj4F5940 entries by their bytes.** `(T *)(D_004E5BE0.e[i].data + 0x80)` gives the
   original's `base + i * 0xC0 + 0xFDE0` (`ori at, 0xFDE0`, base register shared with the unit
   address); a 0xC0 struct view of `e` makes `&e[0]` a separate address (1997E0).
8. **`v -= x;` as its own statement** is not folded back into the expression: it changes the
   load order where every operand form of `v - x` inside a call argument gives the same code
   (199510).
9. **Single `return r;`.** Functions that end in one `daddu v0, sN` need if / else with one
   return; early returns in the branches give separate exits (1995A0, 198C20, 198EC0, 198800).

## Unit boundary

tu_00197AB0 is its own source file (the evidence types of `docs/notes/batch106.md`):

- No calls in either direction with tu_00196E60 (before it) or sc_ubase (after it).
- It uses none of their data: tu_00196E60's .bss is 0x4DDFC0-0x4E02AA, sc_ubase's D_004C7850 /
  D_004C784C; this unit reads only sc_ctrl.c's .bss (D_004C7840 block, D_004C7954, the 0x4CA8xx
  bytes, D_004CA8AC), the game state and the unit block.
- Its own .rodata 0x3777D0-0x3779E0 holds only its 8 jump tables, in function order (1982F0,
  198610, 199120, 199A00, 199D80, 199E20, 199F30, 19A0F0); the neighbours' rows (Stage.c before,
  sc_ubase.c after) are separate.
- The only outside caller is sc_ctrl.c (func_0019A470, 3 calls). No static callee or kept
  register crosses either border, while inside the unit callers keep t-registers across
  func_00197AB0 / 197C10 / 198010 (one file).

## Linkage

- Static: everything except func_0019A470 (called by sc_ctrl.c) and, while parked,
  func_00197C10 / 198C20 / 199120 / 199510. With static callees func_00198C20 keeps t4-t6
  across func_00197C10, and others keep t-registers across func_00197AB0 / 198010.
- func_0019A470 returns the number of nodes it consumed (`int`); sc_ctrl.c declares it
  `void func_0019A470(u8 *p, int a);` and ignores the result.

## Promotion list (for the merge)

1. `config/units.csv`: add `tu_00197AB0,c,0x197AB0-0x19A520,0x3777D0-0x3779E0,,` between the
   `tu_00196E60` row and `sc_ubase`. `config/file_map.csv` already has the rows (.text
   0x197AB0-0x19A520 and .rodata 0x3777D0-0x3779E0, both tu_00197AB0). The parked func_00199120's
   jump table 0x377880 is "a jump table of exactly one asm function" (rodata_range `ok`): splat
   moves it into that function's INCLUDE_ASM file.
2. configure, then `promote.py` (placeholders `/* func_X: asm -- PARKED ... */` for the 4 parked
   functions); move `staging/nonmatching/tu_00197AB0/*.c` to `nonmatching/tu_00197AB0/`.
3. The parked four need their prototypes (already in the file, not static) - keep them
   non-static until each matches.
4. Headers, optional (the file has local copies): a `tu_00197AB0.h` with
   `int func_0019A470(T197Node *n, int mode);` and sc_ctrl.c's local `void func_0019A470(u8 *p,
   int a)` replaced by it (the callers ignore the result: same code - check). types.h: Unit88
   lacks f4A (u16 0x4A), f4C (s16 0x4C) and f60 (int 0x60) (pads now); Obj4F5940's
   halfwords at 0x80 / 0x82; GsPlayer.f04 is read with `lw` here (s16 `lh` in sc_ctrl.c).
   D_004E2F84 is `u32` here (int in sc_ctrl.c, u32 in ScenePreBattle.c); D_004E2F88 =
   GameState + 0x44D8. func_001F4960 / func_001F4A20 are declared locally with T197Unit.
5. Check with the real build: sha1 and progress.

## What remains

- The 4 parked functions (re-run commands in their headers). func_00197C10 first: it brings
  func_00198C20 back with it.

## For the next review

- 39/43 C at the first pass, 4 parked; boundary settled as one file. The promotion is a plain
  units.csv row (file_map rows exist).
- Idioms 1, 4 and 8 are the ones worth adding to the guide.
