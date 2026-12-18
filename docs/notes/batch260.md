# Batch 260 (harness only): the small rows before sc_ctrl.c (0x17C2F0-0x17DAE0, 0x180FF0-0x181EC0)

## Summary

Queue item 260: seven file map rows between `src/tu_0017BFE0.c` and `src/sc_ctrl.c`, 19
functions, none in config/units.csv. Six staging files (the rows tu_0017CF00 and tu_0017D0C0
are one file with the tail of tu_0017C2F0, see the boundary sections), **17 of 19 MATCH**
(`tools/mwcc_try.py --data`, written against a snapshot of include/ and checked again against
the live include/ before the commit; no LABELS lines, no warnings), two parked:

| file | rows | functions | MATCH | parked | data from C |
|---|---|---|---|---|---|
| staging/tu_0017C2F0.c | tu_0017C2F0 (0x17C2F0-0x17CEA0) | 1 | 1 | 0 | .rodata jtbl_003771C0 (0x3771C0-0x377220), `data OK` |
| staging/tu_0017CEA0.c | tail of tu_0017C2F0 + tu_0017CF00 + tu_0017D0C0 (0x17CEA0-0x17D360) | 5 | 4 | 1 (func_0017CFA0, 66.7%) | none |
| staging/tu_0017D360.c | tu_0017D360 (0x17D360-0x17DAE0) | 1 | 1 | 0 | none |
| staging/tu_00180FF0.c | tu_00180FF0 (0x180FF0-0x181470) | 4 | 4 | 0 | none |
| staging/tu_00181470.c | tu_00181470 (0x181470-0x181970) | 2 | 1 | 1 (func_00181470, 89.6%) | none (.sbss D_0039C4E0 extern) |
| staging/tu_00181970.c | tu_00181970 (0x181970-0x181EC0) | 6 | 6 | 0 | none |

`tools/rodata_range.py --staging` on all six: tu_0017C2F0 `0x3771C0-0x377220` (jtbl_003771C0,
ok), the other five "its C functions use no .rodata". `tools/loop_guards.py --unit` on all six
names: 0 guards. Each parked function had one `tools/pragma_variants.py` sweep (`--set all`,
58 versions): no pragma helps. `tools/check_parked.sh` on both parked dirs: OK.

The queue's order was kept: the sixteen under 0x400 first, then 0x181470, 0x17D360, 0x17C2F0
as templates. **tu_0017DAE0** (the 0x3510 row between, not part of this item): my rows are
neither its head nor its tail by evidence - see "Unit boundary: tu_0017D360" and
"tu_00180FF0" (tu_00180FF0 calls one function of it).

## Per-function table

Runs = compile runs of that function (the first full-file compile included; variant files
count once). The early small ones are from the run log, roughly.

### staging/tu_0017C2F0.c (the stage-clear tune)

| function | size | runs | note |
|---|---|---|---|
| func_0017C2F0 | 0xBA8 | 1 | a 24-case switch with an else-if chain on c and a per case, written out from the asm by a script (scratch only); the `c == 0x4E` tests that use v1 (the result's start value) and the a3 / a1 constant registers come by themselves |

### staging/tu_0017CEA0.c (the quad tree of MotionManager.c's characters)

| function | size | runs | note |
|---|---|---|---|
| func_0017CEA0 | 0x58 | 3 | the child loop nested (`for (j < 4) n->c[j] = NULL;`): written-out stores unroll the outer loop (19.3%); `T17Node *n;` declared before `int i;` |
| func_0017CF00 | 0x98 | 1 | quadrant from two compares, tail recursion into the child |
| func_0017CFA0 | 0x114 | 7 + sweep | **parked**, 66.7% (registers, below) |
| func_0017D0C0 | 0x1FC | 2 | the item load before the count test = an inline `t17_add(l, n->item)` (98.4% -> MATCH) |
| func_0017D2C0 | 0x98 | 1 | returns u32 l->n (MotionManager.c declares it void) |

### staging/tu_0017D360.c (kills and the fall of a unit)

| function | size | runs | note |
|---|---|---|---|
| func_0017D360 | 0x774 | 6 | 77.8 -> 84.9 -> 90.0 -> 97.3 -> MATCH; the forms in the function's comment and under "New idioms" |

### staging/tu_00180FF0.c (the unit pool: load, save, end, start)

| function | size | runs | note |
|---|---|---|---|
| func_00180FF0 | 0x1D0 | 3 | `T180Sc *sc = T180_SC;` pointer local (99.1% with the cast view direct) |
| func_001811C0 | 0x250 | 3 | same; `*(int *)&d->f00 = (d->f00 != NULL) ? d->f00 - T180_UNITS : -1;` |
| func_00181410 | 0x10 | 1 | empty |
| func_00181420 | 0x50 | 2 | `SPR(int, 0x160) = cond ? 0x48 : 0x76;` (if / else 77.3%) |

### staging/tu_00181470.c (the entries' per-frame pass)

| function | size | runs | note |
|---|---|---|---|
| func_00181470 | 0x430 | 8 + sweep | **parked**, 89.6% (scheduling, below) |
| func_001818A0 | 0xD0 | 1 | the life block through `T181Life *l = &e->f80;` (tu_0020A1F0.c's form) |

### staging/tu_00181970.c (the battle entries: alloc, free, load, save, end, start)

| function | size | runs | note |
|---|---|---|---|
| func_00181970 | 0x90 | 2 | `u32 i;` declared before `u32 k;` (t0 / t1 swap otherwise, 68.6%) |
| func_00181A00 | 0x80 | 1 | `func_002EAD90(e - D_004F5940)` |
| func_00181A80 | 0x160 | 3 | `ok = (f & 1) && !(f & 0xC40002);` int value (nested ifs 93.2%, ternary 89.8%) |
| func_00181BE0 | 0xE0 | 1 | |
| func_00181CC0 | 0x10 | 1 | empty |
| func_00181CD0 | 0x1F0 | 2 | unrolled remainder: `c = &D_00484350[i]; T181_E(i)->f14 = c; c->f178 = i;` (other order 59.8%) |

## Parked

- **func_0017CFA0** (staging/nonmatching/tu_0017CEA0/func_0017CFA0.c), 66.7%, registers only:
  the original keeps the new node in s2, p in s1 and the item in s0 (ours p s2, item s1, node
  s0); control flow, the `g->n++` and the store order are the original's. Tried: the 24
  declaration orders x 5 forms of taking the node, the node path as an inline (also the big
  loop as a second inline), `if (!big)` first, two-definition locals, one if / else with
  common stores, a result variable, the pragma sweep. Lead in the header.
- **func_00181470** (staging/nonmatching/tu_00181470/func_00181470.c), 89.6%, scheduling only:
  the marker quad's float constants (the original builds 1.1666666f late with `lui a0; ori
  a1, a0`, one nop more per side). Every load, store, register, branch condition and block is
  the original's (the join block of the two sides came with `t181_mark(e); return;` and the
  escort part as its own `if`, 88.1 -> 89.6%, committed as part 2). Lead: the same
  0xFFFB / 1.1666666f pattern is in sc_ctrl.c's func_0018B1B0 (asm) and in tu_0017DAE0
  (0x17DF80, z 0xFFFA) - probably one shared macro or inline; matched there, it would fix
  this one too.

## New idioms (for guide §6 at the promotion)

- *A nested child loop keeps the outer loop rolled* (func_0017CEA0): `for (j = 0; j < 4; j++)
  n->c[j] = NULL;` inside the 0xA0 node loop; the four stores written out unroll the outer
  loop (19.3%).
- *A load hoisted above a count test = an inline's argument* (func_0017D0C0): `t17_add(l,
  n->item)` with `static inline void t17_add(T17List *l, void *it)` (the item is read before
  `l->n < 160`); written in the body it is read after (98.4%).
- *A pointer local to a cast view keeps the bare symbol in s0* (func_00180FF0 / 0x1811C0):
  `T180Sc *sc = (T180Sc *)&D_004C794C;` then `sc->w` gives `lw 4(s0)` with s0 = the symbol;
  the cast view written each time hoists `&D_004C794C + 4` (99.1%), a direct member
  `D_004C794C.f4` is not hoisted at all (69.9%).
- *Two-value store as a ternary* (func_00181420): `SPR(int, 0x160) = c ? 0x48 : 0x76;` - the
  if / else with two stores gives two `sw` (77.3%).
- *A materialised `sltu; xori; beqz` + `li 1` = an `&&` value* (func_00181A80): `int ok = (f
  & 1) && !(f & 0xC40002); if (ok)`.
- *Unrolled-remainder store order* (func_00181CD0): the store of the pointer to the other
  array first, then the member store through the pointer local.
- *Officer arm of an else-if chain* (func_0017D360): `if (pl && rank < 4) {...} else if (t->flags
  & 0x30) {...} else if (rank < 5)` - the asm's `beqz fp` and `slti; beqz` both branch to the
  second test. Writing the other arms as `else if (!pl && ...)` made pl a coloured-first web
  (s0, every u8 local one register up: 84.9%); a nested `if (pl) { if (rank < 4) } else if`
  gives the right registers but the wrong branch target (90.0%).
- *Clamp to 9999 as `if (v > 9999) v = 9999;`* gives `sltiu at` + `bnez` (the guide's clamp
  entry again: `>= 10000` gives the value form `sltiu v1`); a 64-bit sum (`lwu`, `dsll32 /
  dsrl32` of n, `daddu`) is `u64 s = (u64)(u32)n + *c;` with the same if and `*c = s;`.
- *A call argument's address formed before a ternary argument* (func_0017D360): `T17DG *tg =
  T17D_GRP(t->f10); func_001DBA80(tg, dead ? ... : ..., 1);` (inline in the call, the
  ternary is evaluated first).
- *A load in the delay slot of the test that guards it* (func_0017D360): `l = g->u[0];` written
  before `if (old % 50 + n >= 50)`.
- *Message words* (u16 m[4] for func_002484A0): each message's stores in the original's order
  (found with a perm part: `m[1] = IDX; m[0] = 0xC;` for one, `m[0..3]` in order for another).
- *Tail-merged join block = an early `return` after the first if's body* (func_00181470,
  parked): side 0's end branching to side 1's final `b` with the shared last store moved into
  its delay slot came with `if (A) { mark(e); return; } if (B) { ... }` (an else-if chain
  without the return threads the jump straight to the epilogue).
- *x / z locals of a stack pair read twice* (func_00181470, parked): `x = xz.x; z = xz.z;` after
  func_00191510 and again, z first, inside each side gives the original's load order
  (86.6 -> 88.1%; not a full match).
- *A big switch with if-chains from the asm by a script*: for regular code (func_0017C2F0,
  0xBA8: per case `li; bne a2` then `bnez a0` / `li; bne a0` and the result in the `b`'s delay
  slot) a 60-line parser wrote the C, MATCH at the first compile with `data OK` for the jump
  table. Worth keeping in mind for other table functions (the parser is not kept; it is
  short).

## Promotion list: staging/tu_0017C2F0.c

- `config/units.csv`: `tu_0017C2F0,c,0x17C2F0-0x17CEA0,0x3771C0-0x377220,,` after
  `tu_0017BFE0` (0x17BFE0-0x17C2F0). The file map's row runs to 0x17CF00; its last 0x60 bytes
  (func_0017CEA0) go to tu_0017CEA0 (below).
- Linkage: global (StatePostBattle.c declares `void func_0017C2F0(int a, int b, int c);` -
  same as the definition; asm callers in tu_0022AB40 0x22ABD0 / 0x22AC64).
- Includes common.h and types.h (func_0017BD10's `int func_0017BD10(int);`).

## Promotion list: staging/tu_0017CEA0.c

- `config/units.csv`: `tu_0017CEA0,c,0x17CEA0-0x17D360,,,` (one row for the file map's
  tu_0017C2F0 tail + tu_0017CF00 + tu_0017D0C0). No data.
- Linkage: static candidates func_0017CF00 (only caller func_0017CFA0) and func_0017D0C0 (only
  callers itself and func_0017D2C0). Global: func_0017CEA0 and func_0017D2C0 (MotionManager.c),
  func_0017CFA0 (MotionManager.c's asm func_00177CB0).
- **Type conflicts**: MotionManager.c declares `void func_0017D2C0(void *grid, ChList *l, f32
  *box);` - the definition returns `u32` (l->n); and `void func_0017CEA0(void *grid);`.
  T17List is MotionManager.c's ChList (`Chara *e[160]; u32 n;`). A header
  include/tu_0017CEA0.h with T17Grid / T17Node and the three global prototypes would replace
  MotionManager.c's local ones.
- func_0017CFA0 parked: INCLUDE_ASM at the promotion.

## Promotion list: staging/tu_0017D360.c

- `config/units.csv`: `tu_0017D360,c,0x17D360-0x17DAE0,,,`. No data.
- Linkage: global (tu_001F2180.c declares `void func_0017D360(T1F2U *a, T1F2U *t, int n, int
  dead, int k);` - same shape; here T17DU).
- Callee prototypes (local copies, types as the callers here see them): func_001BFAD0 is
  `(T1BFU **p, T1BFU *src)` in tu_001BF8E0.c - called here as `func_001BFAD0(&t->f00, a)`;
  func_001F9030 is `int (Unit88 *)` in sc_ctrl.c (its comment says the definition returns u8);
  func_001DBA80 `(TdbGrp *, int, int)` in tu_001DB650.c (here T17DG *); func_001A36D0 has no
  C declaration yet (asm in tu_001A1EB0).
- **Type conflict**: GameState.pl[p] + 4 (0x4344) is a word here (`lw`, unsigned compare with
  9999); types.h's GsPlayer has `s16 f04` (lh in sc_ctrl.c 0x189410). The view T17DGs keeps
  it local.

## Promotion list: staging/tu_00180FF0.c

- `config/units.csv`: `tu_00180FF0,c,0x180FF0-0x181470,,,`. No data.
- Linkage: all four global (tu_001BF8E0.c's save / load chain: `u8 *func_00180FF0(u8 *)`,
  `u8 *func_001811C0(u8 *)`, `void func_00181410(void)`, `void func_00181420(void)` - same as
  the definitions).
- func_0017FE10 (tu_0017DAE0, asm) declared `(T180U *u)`; tu_001BF8E0.c has `(T1BFU *u)`.
  D_004FC484 also in tu_001F2180.c (`extern u32 D_004FC484[]`) and tu_001BF8E0.c.

## Promotion list: staging/tu_00181470.c

- `config/units.csv`: `tu_00181470,c,0x181470-0x181970,,,`. .sbss: the file map row
  0x39C4E0-0x39C4EC is labelled tu_00181470, but only **D_0039C4E0** (8 bytes, two ints by
  side) is this unit's; **D_0039C4E8 is Field.c's** (src/Field.c reads and writes it) - the
  row needs splitting at 0x39C4E8 when the unit owns its data.
- Linkage: func_001818A0 global (tu_001BF8E0.c's func_001C32E0). func_00181470 is a static
  candidate (only caller func_001818A0) but parked - INCLUDE_ASM, so it stays global.
- func_0020D2C0 (tu_0020A1F0.c, `T20AE *`) declared here with T181E *; func_00219AA0 from
  include/MiniMap.h; the map view T181Map is MiniMap.c's MnMap (0x290), the quad MnQuad.

## Promotion list: staging/tu_00181970.c

- `config/units.csv`: `tu_00181970,c,0x181970-0x181EC0,,,` before `sc_ctrl` (0x181EC0). No data.
- Linkage: all six global (tu_001BF8E0.c declares all of them; func_00181A00 also in sc_ctrl.c
  and tu_0020A1F0.c).
- **Type conflicts**: func_00181A00's parameter is `T1BFE *` (tu_001BF8E0.c), `ScBe *`
  (sc_ctrl.c), `T20AE *` (tu_0020A1F0.c), `T181E *` here - all the same 0xC0 battle entry
  (types.h Obj4F5940); func_0020DA00 is `void *` in SeManager.c and `T20AE *` in
  tu_0020A1F0.c; func_002EAD90 is `void (u32 obj)` in tu_002E9440.c (declared so here).
  func_00181970 returns `T1BFE *` in tu_001BF8E0.c (T181E * here).

## Unit boundary: tu_0017C2F0

- func_0017C2F0 is the whole row up to 0x17CEA0 and stands alone: it calls only
  func_0017BD10 (tu_0017B170), its callers are StatePostBattle.c and tu_0022AB40, and it owns
  the jump table jtbl_003771C0 (the file map's .rodata row tu_0017C2F0, right before
  sc_ctrl.c's 0x377220). The file map row's second function func_0017CEA0 belongs to the
  quad tree (next section). tu_0017BFE0 before it is the self-contained BGM unit (no calls
  either way). Kept as its own file; it could also be the tail of tu_0017BFE0 or of the
  tune code of tu_0017B170 (both play tunes through func_0017BD10), but nothing proves it.

## Unit boundary: tu_0017CEA0

- **One file for 0x17CEA0-0x17D360**, against the file map's three rows: func_0017CEA0
  initialises the grid object (count, root, 0xA0 nodes of 0x30 at +0x10, the list of big
  items at +0x1E10) that func_0017CFA0 fills and func_0017D2C0 reads; func_0017CFA0 calls
  func_0017CF00, func_0017D2C0 calls func_0017D0C0, and MotionManager.c calls
  func_0017CEA0 / func_0017D2C0 as a pair. No data. Static candidates only reachable inside
  (func_0017CF00, func_0017D0C0) are the strongest sign that these are one object.

## Unit boundary: tu_0017D360

- One row = one file (0x17D360-0x17DAE0). Its only caller is tu_001F2180.c; it calls
  func_0017C0D0 (tu_0017BFE0), func_001A0580, func_001A36D0, func_001BFAD0, func_001DB920,
  func_001DBA80, func_001F44D0, func_001F9030, func_002484A0 and uses D_004C7850,
  D_004DEAB0, D_004E2F70 / 80 and D_004E5BE0 - **no call to or from tu_0017DAE0**, so no
  evidence that it is tu_0017DAE0's head. Kept as its own row.

## Unit boundary: tu_00180FF0

- One row = one file (0x180FF0-0x181470): the unit pool's load / save / end / start quartet,
  the same shape as the group pool's quartet row tu_001DD9B0 (0x1DD9B0-0x1DDC50, its own file
  map row after tu_001DB650). func_001811C0 calls func_0017FE10 (tu_0017DAE0) - the only link,
  so it **may be tu_0017DAE0's tail** (the unit-pool code); kept separate as the file map has
  it. All four are called from tu_001BF8E0.c's save / load chain, next to the two entry rows.

## Unit boundary: tu_00181470

- One row = one file (0x181470-0x181970): the entries' per-frame pass. It works on the same
  battle entries (D_004F5940) as tu_00181970, which follows, and both are called from
  tu_001BF8E0.c (func_001818A0 per frame; the tu_00181970 functions on load / save / start)
  - **perhaps one file with tu_00181970**; no calls between the two rows and no shared
  static, so kept apart as the file map has them. Its .sbss D_0039C4E0 sits before Field.c's
  D_0039C4E8, which fits a unit placed before sc_ctrl.c / Field.c.

## Unit boundary: tu_00181970

- One row = one file (0x181970-0x181EC0), right before sc_ctrl.c (`__FILE__`). sc_ctrl.c
  calls func_00181A00 but nothing else ties the row to it; see tu_00181470 for the possible
  join.

## What remains

- func_0017CFA0 (66.7%) and func_00181470 (89.6%), leads in their headers.
- Nothing else in the item: 17 of 19 MATCH.

## For the next review

- **Boundary decisions** (`NEEDS FABLE: yes — boundary`): (1) the file map's rows tu_0017CF00
  and tu_0017D0C0 plus func_0017CEA0 (the tail of row tu_0017C2F0) are one file
  staging/tu_0017CEA0.c (0x17CEA0-0x17D360) - the evidence is solid (static candidates,
  one object); (2) tu_00180FF0 may be tu_0017DAE0's tail (one call), tu_00181470 and
  tu_00181970 may be one file (same entries) - both kept as the file map has them.
- The .sbss row 0x39C4E0-0x39C4EC is two units' data (D_0039C4E8 is Field.c's).
- Type conflicts to settle at the promotion: func_0017D2C0 void vs u32, GsPlayer f04 (s16)
  against the word read here, func_00181A00's four parameter type names.
- The 1.1666666f / 0xFFFB marker pattern (func_00181470, sc_ctrl.c func_0018B1B0,
  tu_0017DAE0 0x17DF80) is worth matching once in the largest of them.
