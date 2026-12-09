# Batch 150 — tu_002413E0 from scratch (harness only)

## Summary

- New staging file `staging/tu_002413E0.c`, written from scratch: **41 of 41 functions
  MATCH** in the harness (0x28B8 bytes of code), nothing parked.
- What the unit is: the **fight routines of four officer kinds** (the battle entries
  `D_004E5BE0.e[]`, here the view `T241E` = tu_0020ABD0.c's `T20AE`). tu_0020ABD0's
  func_0020C430 picks the routine by the kind `e->f68->f1C`: kind 3 func_00241480, kind 6
  func_002424A0, kind 0 func_00243720, kind 5 func_00243C80; each switches on the distance
  class `e->f7C` (0..3). In between the shared helpers that other kinds' units call too
  (attack chance func_00242860 with its target test func_00242640, musou start
  func_00242E20, turn to the target func_00242A10, crowd tests func_00242CB0 /
  func_00242D50, guard / jump func_00242FC0 / func_00243150, the close-range routines
  func_00243530 / func_00243600 / func_002436B0), and a "misc" group called from
  tu_0020ABD0 / tu_0020A1F0 (0x241670–0x241DC0).
- No data of its own: it reads only game state owned elsewhere (D_004E18C5, D_004E2DC8,
  D_004E2F70, D_004E2F98, D_004E5BE0, D_004F5C40); floats are immediates, no jump tables
  (`tools/rodata_range.py --staging` → "no .rodata").
- `tools/loop_guards.py --unit tu_002413E0`: no constant-init guards.
- Checks: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_002413E0.c --data` (live
  `include/`) → 41/41 match; `tools/verify.sh staging/tu_002413E0.c` → VERIFY PASS.

## Per-function table

| function | size | what | how |
|---|---|---|---|
| func_002413E0 | 0x94 | kind 3: two chances → func_002B6EB0(e, 0x1C / 0x1B) | rand in tu_001D5740's form (below) |
| func_00241480 | 0x1E8 | kind 3 routine (switch f7C) | `(int)((int)p[0] * f)` |
| func_00241670 | 0x80 | aim beside the target (outer product with the scratchpad's up vector, ×90) | first try |
| func_002416F0 | 0x38 | state 2 + func_002F6170(e, 8) | first try |
| func_00241730 | 0x108 | the attack chances of the misc group | as 0x241480 |
| func_00241840 | 0x200 | misc: by the angle to the target | `0.785f <= x` (constant on the left) |
| func_00241A40 | 0x34 | misc | first try |
| func_00241A80 | 0x1C | misc: func_00210220 | first try |
| func_00241AA0 | 0x184 | misc: stop when the goal is behind / far | no `QVec *` locals for the two points |
| func_00241C30 | 0xDC | map cell of f30 blocked? | first try |
| func_00241D10 | 0xAC | misc routine (switch f7C) | first try |
| func_00241DC0 .. func_00241E90 | 0x3C..0x50 | kind 6 actions | first try |
| func_00241ED0 | 0xEC | kind 6, class 0 | first try |
| func_00241FC0 | 0x164 | kind 6, class 1 | `u32 n = p[0]; n >>= 1;` |
| func_00242130 | 0x364 | kind 6: go to / heal the group leader | `Rec6C *g = &grp[i]` first; `m = MIN(..)` local |
| func_002424A0 | 0xB4 | kind 6 routine | first try |
| func_00242560 | 0x3C | | first try |
| func_002425A0 | 0x98 | count the entries attacking e (**static**) | declaration order `i, o, n` |
| func_00242640 | 0x220 | target test before an attack | if / else for z; `else { EC00; return 0; } return 1;` |
| func_00242860 | 0x1AC | the attack chance factor | nested ternary in the group value; one `*out = f` |
| func_00242A10 | 0x14C | turn to the target or give up | `e->f14` twice, no Chara local |
| func_00242B60 | 0x148 | | first try |
| func_00242CB0 | 0x94 | crowd test (near) | comma expression with pointer locals |
| func_00242D50 | 0xC8 | crowd test (far) | same |
| func_00242E20 | 0x198 | musou start | `t241_act8(Act *)` reads `a->f18` twice |
| func_00242FC0 | 0x18C | guard / jump | first try |
| func_00243150 | 0x248 | jump attacks | first try |
| func_002433A0 | 0x190 | kind 0, class 0 | as 0x241480 |
| func_00243530 / func_00243600 / func_002436B0 | 0xCC / 0xA4 / 0x64 | close-range routines | first try |
| func_00243720 | 0xA0 | kind 0 routine | first try |
| func_002437C0 / func_00243800 / func_00243860 | 0x38 / 0x54 / 0x90 | kind 5 actions | first try |
| func_002438F0 | 0x1A4 | kind 5, class 0 | one shared func_0020EC00 at the end; `n *= n; chance(n * 2)` |
| func_00243AA0 | 0x1D4 | kind 5, class 1 | first try |
| func_00243C80 | 0x128 | kind 5 routine (min.s / max.s clamp of f90) | first try |

## Parked

None.

## New idioms (for the guide at the promotion)

- **Two rolls in a row** (`chance(a) || chance(b)`, func_002413E0): the LCG in
  tu_001D5740.c's form (`SPR = SPR * 0x41C64E6D + 12345; return (SPR >> 16) & 0xFFFF;`)
  — the second roll multiplies the stored value still in a register (`mult v1, a3, t0`);
  the `u32 x` form of tu_0020ABD0 / sc_ctrl reloads the seed (`lw`) for the second roll.
  Together with `t241_chance(u32 n)` (tu_0020ABD0's t20a_chance): n is computed before the
  seed is read. The whole file uses this pair; it took 0x2413E0, 0x241480, 0x241730,
  0x2433A0 from 51–58% to MATCH.
- **`(int)(p[k] * f)` with a u8 p**: the u8 → float conversion goes through the unsigned
  path (`bltz` / `srl; or`); the original converts as int: `(int)((int)p[k] * f)`.
- **`p[0] >> 1` compared unsigned** (func_00241FC0): `u32 n = p[0]; n >>= 1;` in its own
  statements (inline `(u32)p[0] >> 1` keeps the old register order).
- **A static callee lets the caller keep a temp register across the call**: func_00242640
  keeps e in `$t1` across `jal func_002425A0` (frame 0x10, no `$s0`); with func_002425A0
  `static` (defined above) the harness does the same. Strong static evidence.
- **Pointer arguments before a ternary count** (func_00242CB0 / func_00242D50:
  `lw; addiu v1, s0, 0x20; beqz b; addiu a0, v0, 0x40; ... jal; daddu a1, v1`): only a comma
  expression in the `||` with pointer locals gives it:
  `(e->fB8 & 0x10200) || (p = &e->f14->f40, g = &e->f20, func_00173EB0(p, g, 100.0f) < (b ? 10 : 7))`.
  Inline helpers came to 91.9–94.6%.
- **`ori at, 0xCE20; addu` for D_004E5BE0.grp[i]**: take the address first
  (`Rec6C *g = &D_004E5BE0.grp[i]; l = g->u[0];`); a direct `D_004E5BE0.grp[i].u[0]` folds
  0xCE20 into the relocation ("inconsistent: D_004E5BE0").
- **`MIN(x / 2, 100)` with the compared value read in both arms** (`lh` in the `b`'s delay
  slot and after the 100): the MIN in a local first, then `if (!(s->f2 < m))`.
- **A nested ternary keeps an unthreaded `b` → `b` chain** (func_00242860's group value):
  `v = (fl & 0xC) ? (r->u[0]->f79 == 0 ? 350 : 650) : r->f4C;` inside `if (g < 0x70)`;
  an if / else in its place threads the jump.
- **A float store copied into a delay slot** (`mtc1 f1; b; swc1 f1` in the 1.0f arm): one
  `*out = f;` after the if / else; the target's first instruction fills the branch's slot.
- **`z = a && b` materialised by branches** (`beqz; andi; beqz; b; li 1; li 0`): an
  if / else setting z (or an inline with `if (..) return 1; return 0;`); `z = (a) && (b)`
  gives `sltu`.
- **Flags read through the struct, not a u32 local** (t241_act8, 0x242E20): with
  `u32 f = a->f18` the first test becomes `sltu` and the `r` register goes; `a->f18` twice
  (CSE'd to one load) keeps the sc_unit_ok shape.
- One shared `func_0020EC00(e)` at the end of func_002438F0 for both "no" paths (separate
  calls in each arm cost 3 instructions).

## Unit boundary (NEEDS FABLE: yes — boundary)

Result: keep the file map's row **0x2413E0–0x243DB0** as one unit; no neighbouring row
joins it. Evidence:

- **No data in common**: this unit has no `.data` / `.rodata` / `.bss` / `.sbss` of its own;
  everything it reads is game state owned by other units. The neighbours tu_00240CE0,
  tu_00241190 and tu_00243DB0 do not share a private object with it either.
- **Start, tu_00240BA0 (0x240BA0–0x240C90) and tu_00240C90 (–0x240CE0)**: a mode switch on
  D_0039C894..D_0039C8A0 plus four 0x10 stubs returning 0 / 1, and five more stubs; no
  callers at all (no `jal`, no table refs) and nothing in common with this AI code — most
  likely an unused state module. They stay asm rows of their own.
- **tu_00240CE0 (–0x241190, 8 funcs, kind 1), tu_00241190 (–0x2413E0, kind 7:
  0x241190 think, 0x241300 entry) and tu_00243DB0 (–0x243FC0, kind 4: 0x243DB0, 0x243F20)**:
  per-kind routines of the same pattern as this unit's kinds and as tu_002F5C40's kinds
  8 / 9. They call this unit's shared helpers (0x242860, 0x242E20, 0x243600, 0x2436B0)
  exactly as tu_002F5C40 (another file) does, and their own helpers (0x240D20 / 0x240DC0 /
  0x240E20) are also called from tu_002B75C0, tu_0020ABD0 and tu_002F75C0. No register is
  kept across any call between them and this unit (no static evidence), so nothing ties
  them to this file. Probably the original had one file per kind (or a few kinds per
  file); this unit itself may be several such files (kind 3 0x2413E0–0x241670, misc
  0x241670–0x241DC0, kind 6 0x241DC0–0x2425A0, helpers + kind 0 0x2425A0–0x2437C0, kind 5
  0x2437C0–0x243DB0), but there is no evidence for a split either, and with no data the
  split does not change the build.
- **Static inside the unit**: func_002425A0 (see the idioms) — caller func_00242640 is in
  the helpers group, so the helpers block is one file at least from 0x2425A0 to 0x242640.

Rows: no change. `config/units.csv` gets the new row `tu_002413E0,c,0x2413E0-0x243DB0,,,`
(between `tu_0023C8C0` and `SeManager`).

## Promotion list

- `src/tu_002413E0.c` = the staging file; `config/units.csv` row above (no rodata / data
  fields). Nothing parked, no `nonmatching/` files.
- **Linkage**: static — func_002425A0 (evidence: its caller keeps `$t1` across the call).
  Global (other units call them): 0x241480, 0x241670, 0x241AA0, 0x241C30, 0x241D10,
  0x2424A0, 0x242560, 0x242860, 0x242A10, 0x242CB0, 0x242E20, 0x242FC0, 0x243530, 0x243600,
  0x2436B0, 0x243720, 0x243C80. Same-unit callers only (left global, all callers match;
  static candidates without evidence): 0x2413E0, 0x2416F0, 0x241730, 0x241840, 0x241A40,
  0x241A80, 0x241DC0, 0x241E00, 0x241E40, 0x241E90, 0x241ED0, 0x241FC0, 0x242130, 0x242640,
  0x242B60, 0x242D50, 0x243150, 0x2433A0, 0x2437C0, 0x243800, 0x243860, 0x2438F0, 0x243AA0.
- **Prototype conflicts**: tu_0020ABD0.c declares func_00241300 (tu_00241190's), 0x241480,
  0x241670, 0x241C30, 0x241D10, 0x2424A0, 0x242560, 0x243720, 0x243C80 with `T20AE *`; this
  file uses its own view `T241E *` of the same 0xC0 entry. Fine as long as each file
  declares its own prototypes; a shared header for the battle entry (T20AE) would make
  both use one type.
- Prototypes this file declares locally (no header has them): func_00173EB0 (MotionManager.c,
  `Vec *` there = QVec), func_00190890, func_001F96F0 (tu_001F6F20.c, `T1F6E *` there),
  tu_0020ABD0's func_0020D840 .. func_00210220 (`T20AE *` there), func_0024A700,
  func_002561A0 (ItemModel.c), func_00278750, func_002B6EB0, func_002F6170, func_0033A5E0.
  func_0025C020 comes from `include/tu_00258A10.h`.

## What remains

- Nothing of this unit. The neighbouring asm rows (tu_00240BA0, tu_00240C90, tu_00240CE0,
  tu_00241190, tu_00243DB0) are untried; the three per-kind rows use the same idioms and
  could reuse this file's T241E view and helpers (t241_rand / t241_chance / t241_state /
  t241_stop).

## For the next review

- **Boundary**: confirm "no change" (one unit 0x2413E0–0x243DB0) before the promotion.
- The rand / chance pair in tu_001D5740's form is likely the right one for every unit that
  rolls twice in a row; the `u32 x` form only differs there.
- The static-callee register evidence (`$t1` kept across a same-file static call) worked in
  the harness exactly as the guide's "static callee" rule says; worth a line in the guide.
