# Batch 324 - study: the largest parked functions, one a part (harness-only)

## Part A

**Summary.** func_0022DAF0 (StatePostBattle, 0x1AD0, the update of the post-battle state) **MATCH** (was 74.6%, 1702 of 1714
instructions). One fix file, `staging/fixes/StatePostBattle__func_0022DAF0.c`; no parked file left behind, nothing in the build changed.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0022DAF0 | 0x22DAF0 | 0x1AD0 | about 25 variants runs (over the item's ten; the score rose from step to step) | see below |

Check: `tools/check_fixes.py staging/fixes/StatePostBattle__func_0022DAF0.c` -> `MATCH 1714/1714`, `unit StatePostBattle: 18/18 MATCH, data OK`
(run against the live `include/` before the commit). The three jump tables compare equal too (0x37BFA0, 0x37BFC0, 0x37BFF0).

### What was wrong, in the order it was found

- 74.6 -> 84.1%: pages 2 and 3 put an item into the character's slot in three places, and the original keeps `W.p` in a register there while it reads `W.p` again only for
  `&W.pl[W.p]`. So the player number is a local, the "give" block one macro. Also in this step: `D_005C50D0 = W.f847` stands before `W.f00 = 2`; the price is
  subtracted in 64 bits (StateShop's `MAX((u64)..) - ..`); page 8 reads the floor `D_004E2FA8` once, before its switch.
- -> 87.2% (all 1714 instructions there): the character `SPOGS->pl[p].chara` is read three times and its address computed each time. MWCC merges equal spellings, so the
  three have three spellings: `[(u32)W.p]`, `[p]`, `[(s32)p]`.
- -> 94.2%: the head's order (b, a, pl, sel), page 0's `return 1`, `r > 1` for `r >= 2`, and the destination as a local of the function (see the idioms).
- -> 98.1%: the "next item" block starts with `W.f0C = 4; W.f846++;` (parked file: the other way round).
- -> 98.8%: page 8's message: the quotient, then the money, then the limit (`int g = fl / 10; u32 m = ..; .. SPO_MIN(g, 5)`).
- -> 99.9%: the character number `c` and the source `src` as locals of the function, set in every use of the macro, the destination written out.
- -> MATCH: page 0 ends with `break`, not `return 1` (the last two instructions were 0x500 bytes further on, in page 3: "Which branch to a shared `return 1` gets its delay
  slot filled").

Taken out of the final version one at a time: without the casts of the seen bit 93.8%, `(s32)p` 89.4%, `(u32)W.p` 95.2%, `(u32)` as `(s32)` 96.1%, `W.f00` first 98.9%,
`r >= 2` 99.9%, the quotient not in its own local 94.9%.

### Idioms

- `[order]` / `[regs]` in a struct copy `chara[c].r[k] = *src` (the original reads the index and forms the character before the source, ours the source first), and no
  order of block locals changes anything -> locals of the FUNCTION that are set again at each use (a second definition: MWCC does not substitute them), in the wanted
  order: `c = ..; src = ..; copy` (func_0022DAF0, 87% -> 99.9% together with the next one).
- `[code]` an address computed three times from one kept index -> three spellings of the index (`[(u32)i]`, `[i]`, `[(s32)i]`); a cast used twice is merged again.
- `[flow]` one `b L; nop` of the original is `b L+4; li v0, 1` in ours -> not that branch: an EARLIER path to `return 1` has its own `return 1` in ours and
  falls to the end by `break` in the original (the first branch in layout order takes the fill).
- `[code]` a load of a global in the delay slot of a switch's range check, the value used in two cases -> a local read before the switch.

### For the apply part

- `check_fixes.py --apply` with the one file. The head adds `#include "SeManager.h"` (func_00244890), six local prototypes and three externs.
- `config/units.csv`: no change; the unit's range 0x37BEA0-0x37C060 already holds the three tables.
- By hand: the unit's head comment (18 of 19 functions MATCH, func_0022DAF0 no longer parked, "the other jump tables belong to one asm function each").
- `func_002C5250` and `func_002C68A0` are declared with this unit's `SpoC *` / `SpoD *`; `src/tu_002C2160.c` defines them with `T2C2C *` / `T2C2D *`. Same as the unit's
  other local prototypes of that file.
- Linkage: global (the state table at 0x374594 holds the address). func_0022BEA0 is then the unit's only asm function; its prototype comes with the head.

### For the next review

- An item for the real-build lane is needed to apply the fix file.
- The full build was not run (harness-only).
- Lead, not tried: func_0022BEA0 (46.7%, the unit's last one) and other parked functions with record copies could take the function-level locals.

## Part B

**Summary.** func_00167AD0 (tu_00167600, 0x1000, a character's per-frame matrix update) **MATCH** (was 71.3%). One fix file,
`staging/fixes/tu_00167600__func_00167AD0.c`; nothing in the build changed. The function needs one pragma, `opt_propagation off`.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00167AD0 | 0x167AD0 | 0x1000 | 11 variants runs and 2 pragma sweeps (one over the item's ten; the score rose from step to step) | see below |

Check: `tools/check_fixes.py staging/fixes/tu_00167600__func_00167AD0.c` -> `MATCH 1022/1022`, `unit tu_00167600: 29/29 MATCH, data OK`
(against the live `include/` before the commit).

### What was wrong, in the order it was found

- 69.7 -> 79.5%: the parked file's open question "how is `m` real with one web". The colouring trace with the spill scores showed that ours picks
  `m` first to be pushed over the limit, because every use inside the weapon loop weighs 16 (2 outside a loop) and `m` is hardly used in loops. The
  original's order only comes out when the weapon loop's uses weigh 2, and that loop is also the one whose labels have no padding `nop`: it holds
  dead code that MWCC removes late, `if (0) { func_0014E750(w->f44); }` (what the original's statement was is not known; three forms and places gave the same).
  In the same step `atk` is set after `m`.
- -> 88.9%: `w->f44` and the results of func_00169350 in different variables (one variable for all: 89.5% in the final version).
- -> 96.0%: a counter of its own for each of the three blade loops.
- -> 98.1%: the call of func_001676C0: the bit, the mask, the slot's base `(u8 *)o + i * 0x70` and the compare each in a local, in this order;
  func_0014D760 with a u8 flag (a1 loaded first, a0 in the delay slot).
- -> 99.6%: `#pragma opt_propagation off`: the flag `hit` of the ten effects then stays in a3 and the `&&` value is copied to it.
- -> 99.9%: the second call of func_0016DCC0: the matrix and the 1.0f in locals, the constant set after the call.
- -> MATCH: `part = i * 0x70; part += (int)o;` for the kind test (operand order of the `addu`).

Taken out of the final version one at a time: no pragma 98.5%, no `if (0)` 86.5%, the unit's prototype of func_0014D760 99.8%, `atk` before `m` 97.8%,
one blade counter 93.0%, one pointer variable 89.5%, 1.0f written in the call 99.7%, `T167W(o)[i].f48` 99.9%.
Not needed: the enum counters of the parked file (`int` gives the same).
Tried for the pragma's place, without effect: the flag assigned again, a second variable, u8 / u16 / s8 / s16 / long / enum types, an inline for the
`&&` or for the whole call, `? 1 : 0`, `!!`, `!= 0`, `for (;;) { .. break; }`, `do .. while (0)`, `if (0)` blocks around it.

### Idioms

- `[regs]` a rotation of the s-registers around a value used mostly outside the loops (ours gives it the last one), and one loop of the original has no
  padding `nop` before its labels while the others have -> an `if (0) { .. }` block in that loop: its uses then count as straight code in the colouring
  too, not only for the padding (func_00167AD0, 69.7 -> 79.5%; 86.5% without it at the end).
- `[regs]` one loop counter in different registers in look-alike inner loops (a2 / v0 / a2, ours one register for all) -> a counter variable for each loop
  (88.9 -> 96.0%).
- `[order]` an address argument's `sll; subu; sll; addu` before a float compare that is another argument, its last `addiu` after it -> the record's base
  without the member offset in a local (`cw = (View *)((u8 *)o + i * 0x70)`), then the compare in a local, `cw->w` in the call.
- `[order]` a call's bitfield argument loaded after a float constant's `lui; mtc1`, both through v1 -> the nested call's result and the constant in locals,
  the constant set after the nested call.
- `[order]` `addu a0, a0, s0` for `o->w[i].f48`, every one-expression spelling gives `s0, a0` -> two statements on an int: `t = i * 0x70; t += (int)o;`.
- `[regs]` a flag kept in the argument register a3, the `&&` value computed in v1 and copied to a3 (`daddu a3, v1`), ours the `&&` value in a3 itself ->
  `#pragma opt_propagation off` (no plain form found).

### Method

`regwhatif.py --passes` shows only the neighbours left; the value pushed over the limit is the one with the lowest spill score / neighbours. A copy of the tool
whose `show()` in `print_passes` prints `m._spill[i]` beside each value answered the question in one run. In these traces a definition counted 1 and
a use 2, both times 8 per loop level.

### For the apply part

- `check_fixes.py --apply` with the one file. The head adds seven inlines and one macro; no include, extern or prototype.
- `config/units.csv`: no change; D_00363010 (.data) stays asm.
- By hand: the unit's head comment (29 of 30 in C; only func_00168AD0 left, parked 84.8%).
- func_0014D760 is declared again inside the function as `(void *, u8)`. The unit's other prototype can be changed to that and the inner line removed
  (checked: MATCH too).
- Linkage: global (MotionManager.c and tu_00161620.c call it).

### For the next review

- An item for the real-build lane is needed to apply the fix file.
- The full build was not run (harness-only).
- Lead, tried once in a scratch copy: with `u8 flag` in the definitions of both func_0014D760 and func_00149B00 (tu_00147B30.c) that unit keeps 63 of 64
  functions; only func_0014D930 changes (6 bad, 96.5%). If that one matches with u8 as well, the prototypes agree everywhere.
- The spill score is worth printing in `tools/regwhatif.py --passes` itself (one line in `show()`).
- Lead: a parked function whose s-registers are rotated and whose loops differ in padding should be tried with the `if (0)` block first; func_00168AD0 (the
  unit's last one) was not looked at.

## Part C

**Summary.** SceneCharaSel: func_002AD970 (0x570, the character list of the select screen; was 99.4%) and func_002AABA0 (0xB00, the character
panel; was 97.7%) **MATCH**. Two fix files, `staging/fixes/SceneCharaSel__func_002AD970.c` and `staging/fixes/SceneCharaSel__func_002AABA0.c`; the
unit is complete with them (25 of 25). Nothing in the build changed.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_002AD970 | 0x2AD970 | 0x570 | 3 (2 variants runs, 1 pragma sweep) | the plain form (D_0039C710 written in both calls of `cs_slot`) with `#pragma opt_dead_assignments off` |
| func_002AABA0 | 0x2AABA0 | 0xB00 | about 20 variants runs, 5 pragma sweeps | the index set again before the second call, two spellings of the subscript, `opt_dead_assignments` and `opt_pulloutconstants` off |

Check: `tools/check_fixes.py staging/fixes/SceneCharaSel__func_002AABA0.c staging/fixes/SceneCharaSel__func_002AD970.c` -> both MATCH (701/701, 347/347),
`unit SceneCharaSel: 25/25 MATCH, data OK`.

### func_002AD970

The parked file read D_0039C710 before the slot test: right registers, but the load went into the delay slot (99.4%). The plain form has the
load at its place and the two registers swapped (89.6%), which looked worse. On the plain form `opt_dead_assignments off` matches at once. With
D_0039C710 in a local the pragma does nothing (89.6%).

### func_002AABA0

- 97.7 -> 99.1% (all 701 instructions): the two extra `lhu`. The message index in a local, and D_00388EC0 read with two spellings of it, `[k]` and `[(u32)k]`.
  One spelling keeps the message pointer (96.4%). Batch 311 had cast the index only with the table entry written out.
- The last `CS_COL(save)` has its stores in the order A8, A4, B0, AC: the parked file had swapped labels there (the "inconsistent" line of the score).
- Left were two registers: `id * 4` in s2 and the first index in s5, ours swapped. `regwhatif.py --passes 424=427` gives the original's registers
  everywhere, so only the number of one of the two values was wrong: the index had to keep a number of its own. It does when a copy of it is still
  there in a later block: `k = D_0038D870[id][sel];` a second time before the second call (the table const), with `opt_dead_assignments off`.
- That pragma alone gives 96.6%: the copies of the float constants stay too, and three calls load 16.0f / 1.0f / 14.0f before their coordinates.
  `opt_pulloutconstants off` as the second pragma (a sweep on top of the first) -> MATCH.

Taken out of the final version one at a time: `opt_dead_assignments` 99.1%, `opt_pulloutconstants` 96.6%, the second assignment 99.1%, the `(u32)` 96.4%, the
const 97.7%, the last stores as `CS_COL(save)` MATCH* (swapped labels).
Tried without effect (all 99.1% or less): the index in other locals (col, lv, id, the switch value), through inlines, volatile, a struct / flat / byte view of the
table, `id * 4` in a local or in id, types and places of `id` and `k`, if (0) uses, the two texts as a loop (MWCC does not unroll a loop with calls), 300 statement orders.

### Idioms

- `[regs]` a value loaded after a test and the test's constant swapped, regwhatif says "renumber", no order or local helps -> the plain form (the
  global written out at each use) with `#pragma opt_dead_assignments off` (func_002AD970).
- `[code]` a table index kept across a call and the element address computed again after it, ours keeps the pointer or reads the index again -> the
  index in a local and two spellings of the subscript, `T[k]` and `T[(u32)k]` (func_002AABA0; as func_0022DAF0's three spellings).
- `[regs]` that index and an earlier value (`id * 4`) swapped, `--passes N=M` right for "the earlier value numbered after the index" -> set the index again
  from its const table before the second use, `opt_dead_assignments off` (func_002AABA0).
- `[order]` with `opt_dead_assignments off` a call loads its float constant before the other arguments, the original after them -> `opt_pulloutconstants off` as well.
- Method: run the pragma sweep on the plainest form too, also when it scores 10% below the tuned one, and a second sweep on top of the first pragma when that
  one repairs the registers and breaks an order elsewhere.
- Numbering, seen in the PCode stages (`--keep`): a local only used in expressions loses its own number (the load's temporary takes its place, numbered in
  code order). It keeps it when a later block copies it: a call there that takes it as a plain argument, a loop that changes it, or a kept dead assignment.

### For the apply part

- `check_fixes.py --apply` with the two files. The heads add two struct views, three macros, two prototypes (func_0019D370, also in
  `tu_0019D020.h`; func_00311B60, local in ScenePreBattle.c, tu_002BBF00.c and tu_002F9D10.c too) and two externs (D_0038D8D8, D_0038D870).
- `config/units.csv`: no change, the unit's `.rodata` range 0x38D8F0-0x38DB90 already holds the three tables 0x38D9D0 / 0x38DA40 / 0x38DAB0.
- By hand: the unit's head comment (25 of 25 in C, no parked file, two functions with pragmas; the tables come from C) and the "(asm, parked)" behind the
  prototype of func_002AD970.
- Linkage: func_002AD970's only caller is func_002ADEE0 of the same unit (`tools/refs.py`): a static candidate, not tried. func_002AABA0 stays global
  (SceneMugenSel.c calls it).
- The full build was not run (harness-only).

### For the next review

- `opt_dead_assignments off` was behind both last registers of this unit: parked functions at 99% with a "renumber" verdict could get the sweep on their plain
  form, and a sweep of pragma pairs.

## Part D

**Summary.** tu_001BF8E0: func_001C2770 (0xAF0, sets up a unit from its W record; was 99.1%) and func_001C0380 (0x500, a battle
entry's life block; was 93.1%) **MATCH**. Two fix files, `staging/fixes/tu_001BF8E0__func_001C2770.c` and
`staging/fixes/tu_001BF8E0__func_001C0380.c`; the unit is complete with them (24 of 24). Nothing in the build changed.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001C2770 | 0x1C2770 | 0xAF0 | 1 | the number of soldiers as one nested ternary into an `int` (func_001F5A90's form, `src/tu_001F2180.c`), the angle wrap as `wrap_h` of `vu0.h` |
| func_001C0380 | 0x1C0380 | 0x500 | 3 | the maximum in an `int` local that the store goes through, compared as `(s16)max` and selected as `max`; f2 read into a local before the f4 clamp |

Check: `tools/check_fixes.py staging/fixes/tu_001BF8E0__func_001C0380.c staging/fixes/tu_001BF8E0__func_001C2770.c` -> both MATCH (317/317,
697/697), `unit tu_001BF8E0: 24/24 MATCH, data OK`.

### func_001C2770

- `n = (flags & 8) ? (D_004E2DC8[0] == 0 ? r->f1E : 0) : r->f1E;` gives the original's block (`b L; addiu v0, 0x184`) and the registers at once; the
  same as an `if` around the inner ternary matches too. With `u8 n` 98.1%.
- `wrap_h` gives the `b .+1` before the `2pi + a` add; the parked file's own three-return inline did not.
- The lead "the record table through a view type" was already in the parked file.

### func_001C0380

- 93.1 -> 96.2%: `int max; l->f0 = max = a;`, the outer clamp on `max`, the inner one on the parameter `a`. With `l->f0` in the outer clamp the
  inner `a` moves every s-register (73.5%, "parked: renumbers every s-register"); as an `s16` local at most 93.1%.
- -> 98.7%: `v = l->f2;` before `MIN(l->f0, v)`: the original loads f2 before f0, every form with both members in the macro loads f0 first or swaps the registers.
- -> MATCH: `(s16)max < cur ? max : cur`; the original extends the value for the compare a second time and selects the unextended one.

### Idioms

- `[code]` a clamp compares a value extended once more (`dsll32; dsra32` of an already extended register) and selects the register before that extension ->
  the value in an `int` local, `(s16)x < y ? x : y` (func_001C0380).
- `[regs]` a parameter used raw in one MIN and as an extended copy in the next, the members written instead move all s-registers -> the stored member set
  through an `int` local (`l->f0 = max = a;`) that the second MIN reads (func_001C0380, 73.5 -> 96.2%).
- `[order]` `MIN(p->a, p->b)` loads a first, the original b -> b in a local before the statement.

### For the apply part

- `check_fixes.py --apply` with the two files. One head adds the macro T1BF_LIFE_CUR; no include, extern, prototype or `config/units.csv` change.
- By hand: the unit's head comment, if it names parked functions, after the apply (24 of 24 in C).
- Linkage: func_001C2770 is global (tu_0019BA20.c calls it). func_001C0380's only caller is func_001C0930 of the same unit (`tools/refs.py`): a static
  candidate, not tried.
- The full build was not run (harness-only).

### For the next review

- Leads for others: a parked function with a life block or another clamp chain of s16 members (class `[code]`, two instructions `dsll32; dsra32` short) should
  get the `int` local form above (a guess from this one function, not checked elsewhere).

## Part E

**Summary.** tu_00257480: func_00257A50 (0xB20, the effects of a hit or weapon id; was 99.4%) and tu_002AF810: func_002AF950 (0xA70, a character's
light set-up; was 81.1%) **MATCH**. Two fix files, `staging/fixes/tu_00257480__func_00257A50.c` and `staging/fixes/tu_002AF810__func_002AF950.c`
(the second needs two callees made static, see "For the apply part"). Both units are complete with them (11 of 11, 7 of 7). Nothing in the build changed.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00257A50 | 0x257A50 | 0xB20 | 2 variants runs, 1 pragma sweep | a local `q` set to the parameter `pb` in BOTH arms of the first if / else and used in its place |
| func_002AF950 | 0x2AF950 | 0xA70 | about 25 variants runs, 2 pragma sweeps | the blend's locals in its own block, inlines for the tests, a second name for the bit 7 value |

Checks: `tools/check_fixes.py staging/fixes/tu_00257480__func_00257A50.c` -> MATCH 710/710, unit 11/11, data OK. `tools/check_fixes.py
staging/fixes/tu_002AF810__func_002AF950.c` -> 98.9% (8 bad) while the two callees are global; in a copy of the unit with the header's `sed` line
`tools/mwcc_try.py --data` -> 7/7 MATCH (666/666).

### func_002AF950, in the order it was found

- 82.1 (callees static) -> 87.4%: the blend's locals declared in the else block, x before step, j before the flags; `on` as one variable. Then
  92.0%: the flags fa, fb, fc, fd in this order and a counter of its own (`ii`) for the weight loop.
- -> 93.5%: `&D_00369B80` through a small inline (`t2af_dir_col()`), or a pointer local in the innermost block. Written in the call: 98.5% in the final version.
- The `sltu` before the bit 1 test comes from an inline `if (bit) return 1; return 0;`; `!= 0` in an inline drops it. "Any buff colour" is such an inline too.
- -> MATCH: `--passes` showed the bit 7 value c coloured before the flags word `e->fBC`, because c is folded into the late temporary of its sign
  extension. `int c2 = t2af_b7(o);` and in the else block `int c3 = c2;`, read by the second test, keep c2 a declared local.
- Tried for c without effect: const, `s8 c3 = c`, casts at the uses, two definitions in both arms, dead uses under `if (0)`, inline parameters of six
  types, `opt_dead_assignments off` with a dead copy, 105 pragma pairs, the light blend as whole inlines (then vu0ScaleVector becomes a `jal`).

### Idioms

- `[order]` a spilled parameter's 4-byte home at +0xC of its 16-byte area, the original at +0 (research1 section 8, open since batch 6) -> a local that
  takes the parameter in both arms of an early if / else (`q = pb;` twice) and is used in its place. One copy, a `const` copy, `if (0) q = pa;`,
  `q = NULL` first, `pb = pb` and a second definition of pb itself do nothing (func_00257A50).
- `[regs]` an s8 bitfield value and a word loaded later swapped (v0 / v1), the s8 local folded into its sign extension -> an `int` (or u32, enum, long)
  local set from an s8 getter inline, and a second name of it (`int c3 = c2;`) read in a later block. An s8 first name or an s8 second name does
  nothing (func_002AF950).
- `[code]` `sltu v0, zero, v1; beqz v0` on a flag that is tested again later -> the test as an inline that returns 1 / 0 by `if`, not by `!= 0`.
- `[order]` a global's address computed before a stack address in a vu0 helper call, ours the other way -> the address through an inline
  `static inline QVec *f(void) { return &D; }` or a pointer local in the innermost block.

### For the apply part

- func_00257A50: `check_fixes.py --apply`; no edit outside the function.
- func_002AF950: first the `sed` line of its header (func_002AF8E0 and func_002AF920 static: `tools/refs.py` and a grep over `src/` show no other user),
  then `--apply`. The head brings the types, externs and inlines; no include or `config/units.csv` change. The head comments of both units name
  parked functions: by hand.
- Linkage of the two functions: global (Bullet.c; tu_00167600's func_00168AD0).
- The full build was not run (harness-only).

### Leads for others

- func_002B9B40 (ObjAction, 98.8%): the same spill slot. Batch 309 tried its copy in both arms with worse scores; its list names no try where
  the copy is made in an if / else that comes before the loops (not checked here).
- A `[regs]` miss around a value read from an s8 or u8 bitfield: the int local and second name above.

## Part F

**Summary.** ScenePreBattle: func_002D0970 (0xA70, a team's name row; was 98.2%), func_002D9EA0 (0x3E0, a player's item records; was 92.3%),
func_002CF4C0 (0x3A0, the two unit lists of a side; was 78.0%) and func_002D1A40 (0x4B0, the background tiles; was 33.9%) **MATCH**. Four fix
files, `staging/fixes/ScenePreBattle__func_<address>.c`; the unit is complete with them (51 of 51). Nothing in the build changed by this study.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_002D0970 | 0x2D0970 | 0xA70 | 1 | the kind of the one-name branch in an `int` (or `u32`) local, on top of batch 139's two pragmas (each alone does not match; a `u8` local 98.5%) |
| func_002D9EA0 | 0x2D9EA0 | 0x3E0 | 4 | the cursor in an `int` local set after the character number's local, both read by the record copy, the cursor also by the compare |
| func_002CF4C0 | 0x2CF4C0 | 0x3A0 | 4 | one search counter of the function in all four loops, one counter for the clear and the group loops, the kind in its own variable; no pragma |
| func_002D1A40 | 0x2D1A40 | 0x4B0 | 2 | the tile inline's parameters: the texel rectangle (u, v, uw, vh) before the screen rectangle (x, y, w, h) |

Checks: `tools/check_fixes.py` on each fix file -> MATCH 668/668, 246/246, 232/232, 298/298. The last run (func_002D1A40, against the live unit
with the other three already in it) -> `unit ScenePreBattle: 51/51 MATCH, data OK`.

### How it went

- func_002D9EA0: `int c = cur;` gives all 246 instructions (a `u8` copy is dropped and the spilled parameter is loaded again: 248). As the
  index only: 86.6%, order; with a pointer to the character set first: 96.3%, one register (regwhatif: number the copy between the load of the
  character number and its multiplication); `ch = pl->chara; c = cur;` -> MATCH. `u8 c` stays at 91.9%.
- func_002CF4C0: the parked version's `opt_lifetimes off` hid the right form. In the original the first search loop has its counter / pointer in
  a3 / a2 and the other three in a2 / a3: one variable whose first web keeps the declared number while its later webs are numbered after the
  pointers. With block-local counters all four loops look alike, and the pragma removes the split. The same rule gave the s-registers: `--passes` showed
  that the kind has to be a declared variable of its own and the group loops' counter one variable (first web in the first loop).
- func_002D1A40: 48 parameter orders x forms in one file. The same order with `uw - 1`, `vh - 1` passed in: 68.5%; the screen rectangle first: 34-51%.

### Idioms

- `[regs]` look-alike loops where the first has two registers one way round and all later ones the other way (a3 / a2, then a2 / a3) -> one counter
  variable of the function for all of them, no pragma: only its first web keeps the declared number (func_002CF4C0, 78.0% -> MATCH). The opposite of
  func_00167AD0's "a counter variable for each loop" (Part B).
- `[code]` a spilled `u8` parameter loaded again after a loop, the original keeps a copy of it in a register -> the parameter in an `int` local
  (a `u8` local is propagated away) (func_002D9EA0).
- `[order]` / `[flow]` a sprite block with the right instructions but another order of the record's loads, up to 60% off -> sweep the parameter order of its
  inline before anything else; texels before the screen position here (func_002D1A40, 33.9% -> MATCH).
- `[code]` with `opt_dead_assignments off` one member read twice in a branch where the original reads it once -> the member in an `int` local of that branch (func_002D0970).

### For the apply part

- `check_fixes.py --apply` with func_002D1A40's file; the other three were taken in by the real-build agent while this part ran. The head adds one inline; no
  include, extern, prototype or `config/units.csv` change.
- By hand: the unit's head comment (51 of 51 in C, "No pragmas" is no longer true: func_002D0970 has two) and the "(parked)" remarks at the four prototypes
  in `include/ScenePreBattle.h`.
- Linkage: func_002D0970, func_002CF4C0 and func_002D1A40 stay global (callers in other units). func_002D9EA0's callers were not looked up.
- The full build was not run (harness-only).

### Leads for others

Guesses from these four functions, not checked elsewhere:

- A parked file that carries `#pragma opt_lifetimes off` should be tried without it, with its loop counters shared between the loops.
- A parked function with an inline sprite or packet block at a low score: the parameter order sweep first.

## Part G

**Summary.** tu_001E2F60: func_001E7040 (0x360, a model's bones from its key stream; was 84.7%), func_001E8BE0 (0x5E0, the event's
side models; was 93.9%), func_001E3290 (0x2F0, a link object's vectors kept off a model's segment; was 94.7%) and func_001E4730 (0x1F0,
a model gets a resource id; was 95.9%) **MATCH**. Four fix files, `staging/fixes/tu_001E2F60__func_<address>.c`; nothing in the build changed.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001E7040 | 0x1E7040 | 0x360 | 4 | the key loop as the inline of its twin func_00166FC0 (t165_pose), the time read before the key stream inside it; the valid test as `n > k` |
| func_001E4730 | 0x1E4730 | 0x1F0 | 1 | the third parameter `u16`, the model stored through a setter inline with its own `u16 k` |
| func_001E8BE0 | 0x1E8BE0 | 0x5E0 | 1 | that `u16` in the prototype, `w = lk` before the model count's store, `if ((bit = 1 << k) & fF0)` |
| func_001E3290 | 0x1E3290 | 0x2F0 | 1 | the work vector t reached only through a pointer local (`tp = &t`) set at the top of the loop body, before v |

Check: `tools/check_fixes.py staging/fixes/tu_001E2F60__*.c` -> MATCH 188/188, 123/123, 216/216, 376/376, `unit tu_001E2F60: 68/68 MATCH, data OK`
(live unit, all four together). func_001E8BE0's file also matches with func_001E4730 still in asm.

### Idioms

- `[order]` `lw n; ..; sll k, 2; lw table; addu` in a "model k exists" test, ours loads the table before the `sll` and has n / k in each other's registers -> the
  count on the left, `n > k ? t[k] != NULL : 0`, or the count in a local first (func_001E7040, 96.8% -> MATCH; ten other spellings did nothing).
- `[order]` values derived from an index (`k * 4`, `k * 8`) computed before a call in ours, after it in the original -> the store of the call's result
  through a setter inline with its own `u16 k`, `set(k, f(k, id))` (func_001E4730).
- `[regs]` / `[order]` a mask `bit = 1 << k` used in three tests, the record's address built in other registers -> the assignment inside the first test,
  `if ((bit = 1 << k) & rec->mask)`; the operands the other way round leave one swapped `and` (func_001E8BE0).
- `[regs]` a hoisted stack address (`addiu a3, sp, 0x50`) and an index temp of the loop body swapped, regwhatif "number the address before the temp" -> a
  pointer local to the vector as the first statement of the body, used for every access in it (func_001E3290).
- `[regs]` the s-registers of values passed to a callee differ in one loop only -> look at the callee's parameter width first: `u16` for `int` (func_001E8BE0).

### For the apply part

- `check_fixes.py --apply` with the four files; no `sed` line. func_001E7040's jump table is C data now: its range 0x37AFA0-0x37AFC0 is already in the unit's
  `config/units.csv` row. func_001E8BE0's head declares func_001E4150 (still asm), func_001E4730 and func_001DE9D0; the last also has a local prototype in
  `src/tu_001DEA00.c` (a header move, if wanted).
- Linkage: func_001E8BE0 stays global (func_001E1210 of tu_001DEA00 calls it). func_001E4730 (called by func_001E8BE0) and func_001E3290 (called by
  func_001E3580, asm) are named in no other unit (grep over `asm/`, `src/`, `include/`; so is func_001E7040): static candidates, not tried.
- The full build was not run (harness-only).

### Leads for others

Not checked elsewhere:

- Part H, same unit: `n > k` in the valid tests, setter / getter inlines with their own `u16 k`, `u16` for `int` parameters. func_001E3580 calls func_001E3290
  `(E2Link *l, E2Obj *o)`; func_001E4150 is `u16 (u16 id)` for its matched caller.
- Any parked function with a `k < n ? t[k] != NULL : 0` test and its `sll` after the table's load: the count on the left.

## Part H

**Summary.** All five functions of the part **MATCH**, tu_001E2F60: func_001E9A80 (0x600, the event's draw; was 85.2%), func_001E5D60 (0x2B0, the
command that joins a link to a horse model; was 89.5%), func_001E3580 (0x270, a link object's callback; was 84.4%), func_001E4150 (0x150, the
record id for a model id; was 85.4%) and func_001E4370 (0x160, a weapon's part table; was 79.8%). Fix files
`staging/fixes/tu_001E2F60__func_<address>.c`; nothing in the build changed. With them and func_001E3290 (Part G) in, the unit is all C.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001E4150 | 0x1E4150 | 0x150 | 2 | the side's id through a `u16` local with if / else, the loop's pointer set before the record is read, the record through a pointer local |
| func_001E4370 | 0x1E4370 | 0x160 | 1 | the parts read as `w->e[j][i]` in both loops (no entry pointer), `== 2 \|\| == 3` for the range test, the record through a pointer local; the parked pragma is not needed |
| func_001E5D60 | 0x1E5D60 | 0x2B0 | 3 | the bone models through `e2_mi` (`u16` index); the kind test an inline with both tables in pointer locals, the count through the macro, the tables through the record local |
| func_001E3580 | 0x1E3580 | 0x270 | 3 | the first bone number in a local declared before the three template vectors (`int bone = 0x15;`), the link read after them; the tables through `u16` index inlines |
| func_001E9A80 | 0x1E9A80 | 0x600 | 5 | the id range as an inline of three `==` tests; the count in a local before the vector is set; the model read before the kind test; no local for the resource index |

Check: `tools/check_fixes.py staging/fixes/tu_001E2F60__*.c` -> MATCH 188/188 (func_001E3290, Part G), 154/154, 82/82, 88/88, 171/171, 384/384,
`unit tu_001E2F60: 73/73 MATCH, data OK` (live unit, all six together).

### Idioms

- `[order]` a table read's index scaled before a loop's start values (`lui` / `li`) in ours, after them in the original -> the loop's pointer assigned before
  the statement that reads the table, the record through a pointer local (func_001E4150; without the pointer local one register differs).
- `[code]` a constant pair returned by if / else is masked (`andi v0, 0xFFFF`) in ours -> a `u16` local set in both arms (or a `u16` inline with two returns);
  a `?:` or an `int` local keeps the mask (func_001E4150).
- `[code]` `addiu -N; sltiu at, M; beqz / bnez` -> a chain of `== a || == b` tests, not `(u8)(x - a) < M` or `x - a >= M` (func_001E4370). A negated chain is not
  folded: put the chain into an inline that returns it and negate the call (func_001E9A80).
- `[regs]` / `[code]` an entry pointer kept beside the record in ours -> index the record in every access, `w->e[j][i]` (func_001E4370).
- `[regs]` table and index swapped in `cond ? t[k] == x : 0` tests, the count read again in the next test -> an inline with the table in a pointer local taken from
  the record local, and the count through the macro in one of the two tests, through the record local in the other (func_001E5D60).
- `[order]` template vector copies that match only with a later load hoisted above them -> a constant argument in a local declared first, `int bone = 0x15;`: it takes
  a slot in the first scheduling pass and leaves no other trace (func_001E3580; ~230 forms of declaration order did not find it).
- `[code]` a loop test's count loaded again at the top of the body in ours -> stores to a local vector stand between: read the count into a local before them (func_001E9A80).
- `[code]` one `daddu` more: a scaled index copied for later reads of the same tables -> drop the local that holds the first read, `t[k]` written out each time
  (func_001E9A80; ten forms of the later reads did nothing).

### For the apply part

- `check_fixes.py --apply` with the six files; no `sed` line, no data range. func_001E3580's file declares func_001E3290, so it does not depend on that file.
- Linkage: func_001E9A80 stays global (func_001E1490 of tu_001DEA00 calls it); func_001E5D60 is in a `.data` command table. func_001E3580, func_001E4150 and
  func_001E4370 are named in no other unit (grep over `src/`, `include/`, `asm/`): static candidates, not tried.
- The parked files' pragma for func_001E4370 is not needed. The full build was not run (harness-only).

### Leads for others

Not checked elsewhere:

- Parked functions with `.data` template copies whose only miss is a load hoisted above them: the constant argument in a local declared first.
- Parked functions with a range test (`addiu -N; sltiu at`) against our `sltiu v`: the `==` chain, through an inline when negated.

## Part I

**Summary.** func_0022BEA0 (StatePostBattle, 0x540, the list of new pick-ups; was 46.7%) and func_00168AD0 (tu_00167600, 0x7E0, a character's
model draw set-up; was 84.8%) **MATCH**. Fix files `staging/fixes/StatePostBattle__func_0022BEA0.c` and `staging/fixes/tu_00167600__func_00168AD0.c`;
with them both units are all C. No pragma, no parked file left behind; nothing in the build changed. The item is done.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0022BEA0 | 0x22BEA0 | 0x540 | 6 variants runs (about 600 versions) | see below |
| func_00168AD0 | 0x168AD0 | 0x7E0 | 10 variants runs (about 390 versions) | see below |

Check: `tools/check_fixes.py staging/fixes/StatePostBattle__func_0022BEA0.c` -> `MATCH 333/333`, `unit StatePostBattle: 19/19 MATCH, data OK` (live unit);
`tools/check_fixes.py staging/fixes/tu_00167600__func_00168AD0.c` -> `MATCH 504/504`, `unit tu_00167600: 30/30 MATCH, data OK` (live unit).

### func_0022BEA0, in the order it was found

- 46.7 -> 74.5%: the search walks a pointer (`q = W.b[p].e; for (j = 0;; j++) { .. q++; }`), not `e[j]`; one more `b->n = 0;` after the first loop; both sides of the
  shift loop's copy through an inline that returns the element's address, `*get(p, m) = *get(p, m - 1)`: then the eight copies share one pointer.
- -> 86.8% (all instructions there): the destination through a second inline that takes the array into a local first (`SpoGet *l = W.b[p].e; return &l[i];`): it
  keeps the array's address as a base of its own, as the original does; the final store through the same inline.
- -> MATCH: the declaration order `i, j, id, m, q, e` (the entry pointer last). The last loop's counter may be `i` or one of its own.

### func_00168AD0, in the order it was found

- 84.8 -> 86.9%: the clamp as `1.0f > f ? f : 1.0f`, then `0.0f > f ? 0.0f : f`; the side test an inline that keeps the first compare in a local
  (`u32 k = c; int r = k >= 2; if (r) { r = k < 4; } return r;`).
- -> 96.0%: the open question of the parked file (o / counter / slot pointer in s3 / s2 / s0, ours s2 / s0 / s3). The colouring passes showed that the
  slot pointer must be numbered before the values kept across the calls. So those are not locals: the three calls of func_00169350 stand in the
  argument list (91.9%), and `i` is declared before `a`.
- -> MATCH: one `andi` too many in `a > 0x20`: the first value of `a` from an inline that returns u8. The one-word pad nop went right with it.

Tried on the way: a slot pointer stepped by hand (72.8%), the calls in an inline (86.9%), `if (0)` blocks in the loop (no effect), 27 forms of the 0x20 limit
while the first value was written in place (none better).

### Idioms

- `[regs]` a loop counter in a higher register than the compiler-made pointer of `o->w[i]` (a class of guide section 8 without a fix), and the loop body keeps call
  results across calls -> no locals for the results, the calls nested in the argument list (`f(w, g(o, 1), g(o, 2), g(o, 3))`): their temporaries are then numbered
  after the pointer; then the counter's declaration before the other long-lived locals (func_00168AD0, 86.9 -> 96.0%).
- `[code]` one compare of a u8 local without the `andi 0xFF` that ours has, its other compares with it -> the local's first value from an inline that returns u8 (or
  through a second u8 local) (func_00168AD0).
- `[order]` / `[flow]` `andi v1, a0, 0xFF; sltiu v0, v1, 2; xori v0, v0, 1; beqz v0, J; nop; sltiu v0, v1, 4; J: bnez v0` (a range test as a value) -> an inline with a u8
  parameter copied to a u32 local and the result built in two steps, `int r = k >= 2; if (r) { r = k < 4; } return r;`; `&&` and `?:` give branches (func_00168AD0).
- `[code]` an 8x unrolled struct copy loop `a[m] = a[m - 1]` steps one pointer per copy (s0-s7) in ours, one or two in all in the original -> each element
  through an inline that returns its address, `*get(p, m) = *get(p, m - 1)` (func_0022BEA0).
- `[code]` in that loop the source is `W + p * size + folded offset`, the destination goes through a hoisted `addiu t5, t4, 0x21C` -> the destination's inline takes
  the array into a pointer local (`T *l = W.b[p].e; return &l[i];`), the source's returns `&W.b[p].e[i]`. `l[m]` with `l` a local of the function gives eight pointers.

### For the apply part

- `check_fixes.py --apply` with the two files; no `sed` line, no data range, no `config/units.csv` change.
- By hand: the head comments of both units (StatePostBattle.c: "18 of 19 functions", func_0022BEA0 parked; tu_00167600.c: func_00168AD0 parked, and the remark at
  func_00150F80 about it).
- func_00168AD0's head declares seven callees of other units with `void *` views (as the parked file did); func_002AF950 is `(Chara *)` here, `(T2AFChr *)` in its definition.
- Linkage: func_00168AD0 is global (MotionManager and tu_0025CDA0 call it). func_0022BEA0 is only called by func_0022DAF0 of its unit: a static candidate, not tried.
- The full build was not run (harness-only).

### Leads for others

Not checked elsewhere:

- Parked functions with call results in locals inside a loop, and a counter / pointer swap: nest the calls.
- Parked functions with an unrolled struct copy loop that steps many pointers: the address inlines above.
- Guide section 8 lists "a loop counter that the original keeps in the higher register against our pointer IV" as open: the first idiom above is one fix for it.
