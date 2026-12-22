# Batch 334 - study, fast lane: 22 parked functions in 13 units (harness-only)

## Part A (sc_ctrl)

**Summary.** All three functions MATCH (0x520 bytes), three fix files; nothing in the build changed.

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_001898D0 | 0x1898D0 | 0x110 | 90.8% | the first three of four early-return flag tests in one `if (a \|\| b \|\| c) return;`, the fourth an `if` of its own |
| func_001894D0 | 0x1894D0 | 0xC0 | 95.7% | func_00190B60 has a fifth parameter `on`: the flag lives in `$t0` as that argument |
| func_00183A20 | 0x183A20 | 0x350 | 91.0% | the random-digit loop: the store through a pointer stepped with the count, the counter = the first loop's `i` reused |

Fix files: `staging/fixes/sc_ctrl__func_001898D0.c`, `staging/fixes/sc_ctrl__func_001894D0.c`,
`staging/fixes/sc_ctrl__func_00183A20.c` (all static: each has one caller, in the unit).

### New idioms

- *[code] A value computed into `$t0`, copied with `daddu a3, t0` for one call and not used by the other call*: the other
  callee has a fifth parameter that the draft misses (`$t0` = argument 5) - func_001894D0.
- *[flow] One test in a row of early returns kept as `beqz v, next; nop; b epilogue+4; ld ra`*: it is the last operand of an
  `||` condition; split the row after it (`if (a || b || c) return; if (d) return;`) - func_001898D0.
- *[regs] A loop's base address is loaded into the register the store then steps (`lui t4; addiu t4; daddu a2, t4`), ours
  loads the base into another register and copies it to the store pointer*: the store goes through a C pointer stepped with
  the count (`w[OFF] = v; i++; w++;`), the reads stay indexed on the symbol - func_00183A20.
- *[regs] A loop counter numbered after the loop's strength-reduced pointers*: it is a variable used earlier in the function
  (its later web is numbered last), not a local of the block - func_00183A20.

### Leads for others

- tu_00190780 func_00190B60 (Part I): `bits` is an `int` parameter for the caller func_001894D0 (a u8 adds an andi there).

### Check

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/sc_ctrl__*.c` -> `MATCH 212/212`, `47/47`, `65/65`; `unit sc_ctrl: 129/129 MATCH, data OK`.
Left in sc_ctrl: func_00183F40 (Part B). For the next review: nothing.

## Part B (sc_ctrl)

**Summary.** func_00183F40 MATCHES (0x810 bytes, 514 of 514 instructions), one fix file; nothing in the
build changed. sc_ctrl has no parked function left once this file is in.

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_00183F40 | 0x183F40 | 0x810 | 70.2% | the record table read through a view type (`((ScUb **)D_004C7850)[0][k]`), the kind byte as a u8 inline, `k` declared before `v` |

About 55 versions in three runs. Fix file: `staging/fixes/sc_ctrl__func_00183F40.c` (static: only
func_00185000 calls it). `sc_lt16u` in it is a second copy of the unit's `sc_lt16`, which stands further
down; moving that inline up would make the copy unnecessary (not tried).

### New idioms

- *[flow] / [regs] A whole block has every register one higher than the original and the original loads a global
  pointer a second time (ours is 2 instructions short: `lui; lw` missing)*: ours shares the first load, so its
  value lives across the block and holds `$v1`. Read the pointer as another type than the one the `s16` stores
  or the other read use: `((View **)D_X)[0][k]` in one of the two reads (either one) or both; a `volatile` read
  does the same, an inline or an integer sum does not - func_00183F40. How it shows: `tools/regwhatif.py --passes`,
  a short-lived-looking temporary with many neighbours (r107:45, the table pointer).
- *[code] `daddiu v1, zero, 2 / 3 / 4` and two pad nops around a small switch, ours `addiu`*: the value is a `u8`
  (a `u8` local, or an inline returning `u8`), not `s8` / `int` - func_00183F40.

### Leads for others

Parked files that also read `D_004C7850` and could have a shared load the original repeats (a guess from the
symbol only, not checked): tu_001A1EB0 func_001A1F20, tu_001BF8E0 func_001C2770, tu_001DB650 func_001DBC10,
tu_001E2F60 func_001E4150 / func_001E4370, tu_0023BAE0 func_0023C070, tu_00245B90 func_00247FA0.

### Check

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/sc_ctrl__func_00183F40.c` -> `MATCH 514/514`;
`unit sc_ctrl: 130/130 MATCH, data OK` (on the live unit, with Part A's three functions already in it).
For the next review: nothing.

## Part C (tu_0034D1E0)

**Summary.** func_0034FF80 MATCHES (0x7B0 bytes, 490 of 490 instructions) with the first variants file
(52 versions, one run); one fix file, nothing in the build changed.

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_0034FF80 | 0x34FF80 | 0x7B0 | 98.0% | the tail's `alpha` (a u8 parameter) copied into `int al`, set between the texture handle and the cursor x |

Fix file: `staging/fixes/tu_0034D1E0__func_0034FF80.c`, static (only func_00350730 calls it; `tools/check_fixes.py`
makes the unit's prototype `static void` itself). Left in the unit:
func_0034DEF0 (Part D).

### New idioms

- *[order] A `lbu` of a stack parameter and its `daddu sN, v0` come before an address computation, ours after it, all else
  equal; no order of the other statements moves it*: the u8 parameter is copied into an `int` local by a statement of its own
  at that place (`al = alpha;`). It decides at the parameter's last use; a `u8` local does not do it. A `const int` local
  does it only when the first call still takes the parameter - func_0034FF80, its twin func_00351E80.
- *Method*: the matched twin's odd locals ("first, and set after tex") are the first thing to copy; order sweeps cannot
  find a statement that is missing.

### Check

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0034D1E0__func_0034FF80.c` -> `MATCH 490/490`, `unit tu_0034D1E0: 24/24 MATCH, data OK`.
In a copy of the unit with the prototype static too: func_0034FF80 and its caller func_00350730 MATCH, data and layout OK.
For the next review: nothing.

## Part D (tu_0034D1E0, tu_00250FD0)

### func_0034DEF0 (0x780, was 16.3%): MATCH 480/480

A nine-slice frame, the sibling of func_002FBC70 (tu_002F9D10). Nine files of versions; the steps that raised it:

| step | score |
| --- | --- |
| h reassigned, static, corners as expressions (`w - lw - rw + (x + lw)` is simplified to `x + w - rw`) | 17-20% |
| the coordinates as locals set in place (between the sprites' words), not at the head | 89.8% |
| `iw = w - lw - rw` / `ih = h - th - bh` as locals, `x + lw` / `sy + th` written out in the first sprites | 98.8% |
| mw, mh, `x1 = x + lw`, `y1 = sy + th`, y2 locals too, set after their first written-out use | MATCH |

Fix file: `staging/fixes/tu_0034D1E0__func_0034DEF0.c` (static: only func_0034E670 calls it; four macros above it).
With it and Part C's file tu_0034D1E0 has no parked function left.

New idioms:

- *[code] / [order] Everything after the head differs, the original computes a coordinate in the block after a `div` (just before
  its first use), ours in the head*: a local is computed where it is assigned, MWCC does not sink it. Set each local between two
  packet words, right before the word that first uses it; written out as an expression instead, `w - a - b + (x + a)` is
  simplified to `x + w - b` - func_0034DEF0.
- *[regs] `addu t0, tmp, x1` / `or s2, v, u` with the operands swapped where the source order changes nothing*: the operands are
  ordered by the weight of their expressions, the lighter one first. Make the one the original has first lighter: a local for its
  sum or its load (`mw = T[k].mw;`, `y1 = sy + th;`) set after the first use, the other one left written out - func_0034DEF0.
- *Method*: `mwcc_try.py --opdiff`'s "equal mnemonics" and hunk count is the better guide than the score while the registers are
  all wrong (17-25% either way, but 480 / 480 mnemonics at the right structure).

### func_00254940 (0xD0, was 98.0%) and func_00254AB0 (0x160, was 97.7%): both MATCH

| function | runs | what made it match |
| --- | --- | --- |
| func_00254940 | 1 (100 versions) | the state as a member of the HUD block (batch 167's lead) and `hud` declared before `s` |
| func_00254AB0 | 1 (135 versions) | the same view of the state, and the buffer read as `D_00583100.buf[..]` instead of `D_005833E0[..]` |

Fix files: `staging/fixes/tu_00250FD0__func_00254940.c`, `staging/fixes/tu_00250FD0__func_00254AB0.c`; both bring the same type
T250HudSt, the check drops the second copy; either one alone works too. Both functions stay global (callers in tu_001FEBA0).

New idioms:

- *[order] A load sinks below or rises above a store to another symbol that lies right behind it in `.bss`*: the two symbols are
  one object in the original. Take both through one struct view (`&((HudSt *)&D_00583100)->st` and `D_00583100.buf[i]`, or a
  view that starts at the second label): MWCC then keeps the store and the load in the source order - func_00254AB0.
- *[order] `daddu i, zero, zero` and the first store through an address constant swapped before a loop, no order of the two
  statements helps*: swap the declarations of the two `T *const p = &D_X;` pointers - func_00254940.

Leads:

- Part E (func_00254090, func_00254440): the one-object view alone changes nothing (79.0% and 61.0% with and without it).
- For the clean-up: `T250St` could become a member of `T250Hud` for the whole unit (not tried); T250HudSt goes away then.

### Check (Part D)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0034D1E0__func_0034DEF0.c` -> `MATCH 480/480`, `unit tu_0034D1E0: 24/24 MATCH, data OK`.
`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00250FD0__func_00254940.c staging/fixes/tu_00250FD0__func_00254AB0.c`
-> `MATCH 49/49`, `MATCH 87/87`, `unit tu_00250FD0: 28/28 MATCH, data OK`.
For the next review: nothing.

## Part E (tu_00250FD0)

**Summary.** func_00254090 (0x3B0) and func_00254440 (0x350) MATCH; two fix files, nothing in the build changed. With
them and Part D's files tu_00250FD0 has no parked function left (30 of 30).

| function | address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- | --- |
| func_00254090 | 0x254090 | 0x3B0 | 79.0% | 5 | the Y word read as `*(volatile int *)&i.y` (all but the last point), `al / 2`, the width put back into `w` |
| func_00254440 | 0x254440 | 0x350 | 61.0% | 2 | the hidden packets through pointer locals (`q = &b->bar[s->n].fill;`), `u16 id` / `u16 nm` / `u8 al` locals, `int side` |

Both static: their callers are all in the unit.

New idioms:

- *[regs] A float constant and a float local in swapped FPRs, regwhatif "number rA anywhere after rB"*: the local is not a
  variable of its own but an earlier one assigned again (`w = 0.8f * (4.0f + w);`): its second web is numbered after the
  constants. The result must go straight back into the variable in one statement (`w += 4.0f; w *= 0.8f;` gives two webs
  more) - func_00254090.
- *[code] `andi v1, al, 0xff; srl v1, 1; dsll32; dsra32`, ours `sra` (or `dsrl32`)*: a u8 halved with `/ 2`; `>> 1` gives the
  `sra`, `(u32)al >> 1` the `dsrl32` - func_00254090.
- *[code] Many instructions too many in a run of `sd zero` to a record indexed by a global count*: the index is read again
  for each store; one pointer local per packet, set right before its stores - func_00254440.
- *[code] An `andi` before an argument that the original passes with `daddu`*: the local has the callee's narrow type
  (`u8 al`, `u16 id`); an `andi` before compares is the reverse, the local is an `int` (`side`) - func_00254440.

### Check (Part E)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00250FD0__func_00254090.c staging/fixes/tu_00250FD0__func_00254440.c`
-> `MATCH 233/233`, `MATCH 209/209`, `unit tu_00250FD0: 30/30 MATCH, data OK`.
For the next review: nothing.

## Part F (StatePreBattle)

**Summary.** func_00231C50 (0x410) and func_00233120 (0x580) MATCH; two fix files, nothing in the build changed. With
them StatePreBattle has no parked function left.

| function | address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- | --- |
| func_00231C50 | 0x231C50 | 0x410 | 96.5% | 3 | the store of the selected index as `((u8 *)gc)[0xC4]`, the key-add loop through a block-local `SpbRec *r = &rec[i];` |
| func_00233120 | 0x233120 | 0x580 | 94.6% | 3 | the two owner-bit inlines take the player first and as an enum (`spb_clr(SpbWho pl, int i)`) |

Both static: each has one caller, in the unit (func_00232060, func_00234160).

New idioms:

- *[regs] Two values that an inline takes (a player number and an index) in swapped registers, regwhatif "no single move or
  swap", every int / u32 / u8 parameter and order tried*: make the compared parameter an enum. An enum parameter is a copy the
  compiler numbers as a value of its own. Then the parameter order gives the order of the two loads: here the enum first
  (with the enum second the loads are swapped and a `nop` is missing, 98.0%) - func_00233120.
- *[regs] / [order] A loop's preheader holds a member's address (`addiu t0, s5, 0xC4`) although the base is the loop's own
  pointer IV; the plain member gives a copy of the base (`daddu`), a pointer local the wrong register or place*: write the store
  through a byte view, `((u8 *)gc)[0xC4] = i;` (or `*(u8 *)((u32)gc + 0xC4)`): the compiler hoists the address itself, after the
  other hoisted values - func_00231C50.
- *[regs] Only the first copy of an unrolled loop has two temporaries swapped (regwhatif: swap the value and the element
  address)*: a block-local record pointer inside the loop body, `SpbRec *r = &rec[i]; r->s[r->it.k[j] + 1] += r->it.v[j];`.
  An int local, an inline or an element pointer does not do it - func_00231C50.

Lead that was wrong: D_00378680 as a `const` struct object makes no difference in func_00231C50 (same score both ways).

### Check (Part F)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/StatePreBattle__func_00231C50.c staging/fixes/StatePreBattle__func_00233120.c`
-> `MATCH 260/260`, `MATCH 351/351`, `unit StatePreBattle: 27/27 MATCH, data OK`.
For the next review: nothing.

## Part G (tu_0034B300)

**Summary.** func_0034C1E0 (0x920 bytes) MATCHES, 583 of 583 instructions; one fix file, nothing in the build changed.
With it tu_0034B300 has no parked function left (10 of 10).

| function | address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- | --- |
| func_0034C1E0 | 0x34C1E0 | 0x920 | 59.9% | 10 | see the steps |

| step | score |
| --- | --- |
| every step as `r = step() \|\| r;` on one variable, the two copies as an array copy and an element copy | 78.7% |
| `f34 > f38` (not `f38 < f34`), the sum's address through the global, the `f40 - f3C` loads in order | 87.7% |
| the lerp of each component as an inline `lerp(a, b, t)` with the difference a local | 95.9% |
| the inline takes the goal first, `lerp(b, a, t)` | MATCH |

Fix file: `staging/fixes/tu_0034B300__func_0034C1E0.c`. The function stays global (callers in StatePreBattle and tu_0023C8C0);
it needs no header edit.

New idioms:

- *[code] A 16-byte vector copied twice from a global to a stack vector, the second time with loads of its own (`lwc1` x, y, z,
  `swc1` x, y, then `lwc1` x again)*: two assignments, the first through a cast, the second a member of a global declared as
  the vector union: `*(V4 *)o = *(V4 *)&D_X; o->a = D_X.a;` (D_X with its own label, `extern Vec D_005F3BC0;`). Both through a
  cast, both as members, or one union assignment: a single copy (48 instructions short) - func_0034C1E0.
- *[order] A lerp of x, y, z, w into a stack vector: the original computes all four and stores them at the end, ours stores each
  one at once, whatever locals are used*: an inline per component, `o->a.x = lerp(D.b.x, D.a.x, t);`. The arguments are loaded
  last to first: with (a, b, t) the goal is loaded first, with (b, a, t) the start - func_0034C1E0.
- *[flow] A chain of `sltu s2, zero, v0; bnez s2; nop; sltu s2, zero, s1` and `li s1, 1; bnez v0; bnez s2; move s1, zero`
  mixed*: all of them are `r = f() || r;` on one variable; a second variable in the chain changes which form comes out -
  func_0034C1E0.
- *[order] The loads of `n` and `k` swapped in `(f32)(n - k) / (f32)n`*: an inline taking `(k, n)` (`-k + n` does it too) -
  func_0034C1E0.

### Check (Part G)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0034B300__func_0034C1E0.c` -> `MATCH 583/583`,
`unit tu_0034B300: 10/10 MATCH, data OK`.
For the next review: nothing.

## Part H (SceneLoading)

**Summary.** func_003542E0 (0x840 bytes) MATCHES, 526 of 526 instructions; one fix file, nothing in the build changed.
With it SceneLoading has no parked function left (13 of 13).

| function | address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- | --- |
| func_003542E0 | 0x3542E0 | 0x840 | 91.8% | 1 (40 versions) | the XYZ word as an inline, the ST words without locals |

| change | score |
| --- | --- |
| the vertex macro replaced by the inline `im_xyz2` of `src/im_manager.c` (takes `&x, &y`, returns the GS word) | 96.8% |
| and the four ST words written out at each store, again in the `if (pass)` block, no `u64 st0..st3` | MATCH |

Five forms of the inline give the same bytes (y through an int or s64 local, a depth parameter, z / w stored first); these do
not, each with the written-out ST words: x and y as values 97.0%, the result through a `u64` local 92.0%, x in a `long` local
88.4% (the `long` X lead of batch 332 Part B does not hold here: the original extends X after the `div`).

Fix file: `staging/fixes/SceneLoading__func_003542E0.c`. It matches global and static; its only caller is func_00354DE0, so
static is right (the `sed` line is in the header; the unit was 13/13 with it in a scratch copy).

New idioms:

- *[order] / [regs] Vertex words built by a macro: only the first one differs (the 0x8000 constant is set before the `mult`, in
  the original after the `mflo`)*: make the whole vertex an inline that returns the `u64` word and reads the point through
  pointers (`p[6] = xyz(&v, &iv, &x, &y);`) - func_003542E0, as func_002254F0.
- *[order] The packed ST words of stack floats are loaded in another order and mixed with the last vertex's `sd`; the original
  keeps them in registers for a second, conditional set of stores*: no locals, the expression written out at both places, the
  compiler shares it itself - func_003542E0.
- *Method*: a unit that has a copy of another unit's static helper (here func_00354240 = func_002236C0) has the code around it
  from there too: read that unit's inlines before any sweep.

### Check (Part H)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneLoading__func_003542E0.c` -> `MATCH 526/526`,
`unit SceneLoading: 13/13 MATCH, data OK`.
For the next review: nothing.

## Part I (tu_00190780, tu_00268030)

**Summary.** All three functions MATCH (0x910 bytes), three fix files; nothing in the build changed. With them both units have no
parked function left (23 of 23, 5 of 5).

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_001909B0 | 0x1909B0 | 0x130 | 90.5% | the inline `fld_cell_u8` of batch 328 (bytes as `(u8)(int)c[0]`) instead of `fld_cell` |
| func_00190B60 | 0x190B60 | 0x130 | 82.9% | the same inline, `int bits`, the clear mask as `(u8)~(u8)bits` |
| func_00268A00 | 0x268A00 | 0x6B0 | 63.5% | see the next table |

| change to func_00268A00 | score |
| --- | --- |
| each sprite through one pointer, `q = &p->q[7]; q->xyz0 = ..`, as the matched func_00268130, also in the two clearing loops | 98.1% |
| `x += out;` before the last call, with `x + 0x26` as its argument | 99.5% |
| func_001B04F0's floats before `int e` in the prototype | 99.8% |
| the parts object `o` copied through its address, `CpObj *t = &..cp[f]; o = *(CpObj **)&t;` in a block | MATCH |

### For the apply part

- tu_00190780: the two fix files go in together (the first defines the inline the second uses).
- tu_00268030: **the three `sed` lines in the fix file's header come first** (func_001B04F0 is `(.., int alpha, f32 sx, f32 sy, int e,
  u32 *out)`, as func_001AFF60: prototypes in three units, the definition and one call in `src/cmnparts.c`, one call in
  `src/tu_001B5390.c`). Without them `check_fixes.py` says 97% for the fix. Copies of the units after the `sed` lines: cmnparts
  39/39, tu_001B5390 43/43 with its data, tu_00268030 5/5 with the fix. The three units go into one commit.

### New idioms

- *[regs] Every s-register of a function that sets up GS sprites is in another colour, `addiu v0, s1, 0x230; sd 0x20(v0)` in the arms
  of an `if` where ours stores `0x250(s1)`, and an unrolled clearing loop steps through a second register (`addiu a0, a1, 0x280 ..
  daddu a1, a0`)*: one sprite pointer reassigned per sprite (`q = &p->q[k]; q->xyz0 = ..`), in the loops `q = &p->q[2] + i;` -
  func_00268A00 (63.5% to 98.1%).
- *[order] A load through a `const` record pointer to one global is moved above the last store through a pointer into another global;
  the original keeps it below*: MWCC knows both objects and sees no alias. Make one pointer's origin unknown: `T *t = &D_X.a[f];
  o = *(T **)&t;`. An inline accessor, a cast, a `volatile` access or another statement order does not do it - func_00268A00.
- *[order] `addiu t1, 1` after the `mov.s f13, f12` of a call, ours before it*: the int parameter stands behind the floats in the
  prototype - func_001B04F0 / func_00268A00.

### Leads for others

- A parked function that draws a `T..Part` of sprites and reads `p->q[k].member` directly: try the sprite pointer first.
- One load on the wrong side of one store at 99%+: try the pointer copied through its address before any sweep.

### Check (Part I)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00190780__*.c` -> `MATCH 74/74`, `76/76`, `unit tu_00190780: 23/23 MATCH, data OK`.
`tools/dk.sh python3 tools/check_fixes.py --unit-file <copy after the sed line> staging/fixes/tu_00268030__func_00268A00.c` ->
`MATCH 425/425`, `unit tu_00268030: 5/5 MATCH, data OK`.
For the next review: nothing.

## Part J (SeManager, tu_0016E9E0, MovieTelop)

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_00245190 | 0x245190 | 0x250 | 77.2% | the object number as the member of a one-member struct local; its increment last in the body; `u32` first parameter of func_002EA130 |
| func_0016ED30 | 0x16ED30 | 0x3A0 | 88.9% | plain `p[0..11]; p += 12`, the second loop's vector through a pointer local `Vec *o = &d;` |
| func_001F1960 | 0x1F1960 | 0x3D0 | 66.7% | the byte ranges with inclusive ends (`c <= 0x9F`), as in the matched sibling func_001F0E30 |

**Summary.** All three functions MATCH (0x9C0 bytes), three fix files; nothing in the build changed. With them the three units have
no parked function left (SeManager 50 of 50, tu_0016E9E0 7 of 7, MovieTelop 16 of 16).

### For the apply part

- SeManager: **the `sed` line in the fix file's header comes first** (the unit's own prototype of func_002EA130 says `long`; the
  definition in `src/tu_002E9440.c` says `u32`). Without it the fix is one instruction off (99.3%).
- tu_0016E9E0: nothing outside the function; the unit is complete with it (7 of 7).
- MovieTelop: nothing outside the function. The status lines of its head comment and of SeManager's ("15/16", "49/50 ... still
  INCLUDE_ASM") are stale once the files are in.

### New idioms

- *[code] / [regs] A counter that is sign-extended (`dsll32; dsra32`) before every use, also before its own `addiu`, and a frame 16
  bytes larger than the saved registers need*: the counter is the member of a struct local (`struct { u32 no; } obj;`): it lives in a
  register, each read is a read-back of the stored word, and the frame keeps its slot - func_00245190 (77.2% to MATCH).
- *[regs] Nearly every register of the function in another colour after the natural loop body is put in, regwhatif "number rA (a local's
  address) after the loop counter and before the next load"*: a pointer local set at the top of the loop body (`Vec *o = &d;`) and used
  in **all** calls of the body; used only in the first call it changes nothing - func_0016ED30 (61.6% to MATCH; the parked form with a
  packet helper stood at 88.9% and led nowhere: natural body first, then regwhatif).
- *[regs] A chain of byte range tests, `slti at, t0, 0xA0; bnez at` in the original, ours the same `slti` into a normal register
  (`slti a3, t1, 0xA0`), and the loop's registers all shifted*: the upper end written inclusive, `c <= 0x9F` and not `c < 0xA0`
  (both give `slti .., 0xA0`; with `<` only the last test of the chain used `$at`) - func_001F1960 (66.7% to MATCH in one run).

### Leads for others (Part J)

- Any parked function whose diff has `slti $at` / `sltiu $at` against ours in a normal register (or the reverse): change `<` to `<=`
  (`>=` to `>`) with the neighbouring constant before anything else. The Shift-JIS lead byte test (0x80-0x9F, 0xE0-0xEF,
  0xFA-0xFC) of the text parsers is the usual place.
- A `dsll32; dsra32` before every use of a counter together with 16 unexplained bytes of frame: the struct local above.

### Check (Part J)

`tools/dk.sh python3 tools/check_fixes.py --unit-file <copy after the sed line> staging/fixes/SeManager__func_00245190.c` -> `MATCH 145/145`,
`unit SeManager: 50/50 MATCH, data OK`.
`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0016E9E0__func_0016ED30.c` -> `MATCH 232/232`, `unit tu_0016E9E0: 7/7 MATCH, data OK`.
`tools/dk.sh python3 tools/check_fixes.py staging/fixes/MovieTelop__func_001F1960.c` -> `MATCH 243/243`, `unit MovieTelop: 16/16 MATCH, data OK`.
For the next review: nothing.

## Part K (tu_001B5390, StgTexture)

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_001BF3A0 | 0x1BF3A0 | 0x1C0 | 91.0% | the not-selected arm: the colour in an int local first, the text pointer read after the four stores |
| func_001FCB90 | 0x1FCB90 | 0x100 | 92.2% | the 0 / 1 flag as a compare value negated in place, the index read by its own statement before it |

**Summary.** Both functions MATCH (0x2C0 bytes), two fix files; nothing in the build changed. With them the two units have no
parked function left (tu_001B5390 44 of 44, StgTexture 51 of 51).

### How they were found

- func_001BF3A0: 72 versions in one run (the 24 orders of the four stores x where the pointer and the colour are read). Only the
  colour in an int local with the late pointer reaches 100%, and of the 24 orders only the natural one (A4, A8, AC, B0) is a clean MATCH;
  five other orders are MATCH* / LABELS. Batch 192 had tried the late pointer and the local colour, each alone.
- func_001FCB90: the PCode stages of `regwhatif.py --keep` show the preset flag as r34 and the index as r42; the original colours the
  flag first, so the flag needs the higher number. About 60 inline / declaration / const forms of the preset `r = 1; if (..) r = 0;`
  and the pragma sweep all stayed at 92.2%: a declared variable with two definitions is always numbered at the head.

### For the apply part

- StgTexture: the `sed` line in the fix file's header removes the old "func_001FCB90: 92.2%" comment, which `check_fixes.py`
  keeps (it does not affect the code). The head comment's "Parked attempts" sentence (lines 9-11) is stale once the file is in.
- tu_001B5390: nothing outside the function; the head comment's "43 of 44 ... parked: func_001BF3A0" is stale.

### New idioms

- *[order] / [regs] One arm of an if: four stores of one value to separate globals, the original loads the pointer for the next call after
  them and reuses one register for the `lui`s, ours loads it first or (read late) hoists all `lui`s*: the value into an int local first
  **and** the pointer read after the stores; each alone does not match - func_001BF3A0 (91.0% to MATCH).
- *[regs] A flag `li 1; bc1f; li 0`, then `sltu; xori; beqz`, with the flag and the array index of the compare swapped (a0 / a1)*: not a
  preset flag but `b = x >= C; b = !b;` (written back into the same variable: that keeps the `sltu`; into a second variable the
  `sltu` or the whole flag goes), and the index loaded by a statement the compiler cannot move into the compare
  (`int k = SPR(volatile int, ofs);`, or a variable that already has another definition) - func_001FCB90 (92.2% to MATCH).
- *A single-definition local is moved to its use, `const` or not*: `const int k = load; int r = 1; use(k)` gives `r` before the load in
  `codegen_entry`; a volatile read or a second definition keeps the statement where it is written.

### Leads for others (Part K)

- Any parked function with a materialised 0 / 1 flag whose register is swapped with an operand of its own compare: the
  compare as a value with `b = !b;`, and the operand read in its own statement. It is the open class "a preset 0 / 1 flag" of guide section 8.

### Check (Part K)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001B5390__func_001BF3A0.c` -> `MATCH 111/111`, `unit tu_001B5390: 44/44 MATCH, data OK`.
`tools/dk.sh python3 tools/check_fixes.py staging/fixes/StgTexture__func_001FCB90.c` -> `MATCH 64/64`, `unit StgTexture: 51/51 MATCH, data OK`.
For the next review: guide section 8 lists "a preset 0 / 1 flag" as an open class with no fix; it has one now.

## Part L (tu_0033B5C0, tu_0024A750, tu_001F2180)

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_0033B6D0 | 0x33B6D0 | 0x3E0 | 57.3% | one distance variable for both loops, the best item preset to 5, the slot read through an integer address |
| func_0024A750 | 0x24A750 | 0x390 | 44.3% | written in the form of the matched twin func_0024BF70, the float at 0xE0 through the member's address, the flag as `a ? b : 0` |
| func_001F4A20 | 0x1F4A20 | 0x260 | 67.1% | one entry variable for both loops, two locals before the first loop, `i` and the entry declared before the group |

**Summary.** All three functions MATCH (0x9D0 bytes): two fix files and one staging unit; nothing in the build changed. tu_0033B5C0 (2 of 2)
and tu_001F2180 (49 of 49) have no parked function left.

### Promotion list: `staging/tu_0024A750.c` (opens an asm row)

- `config/units.csv`: `tu_0024A750,c,0x24A750-0x24BF70,,,` between the rows tu_0024A2C0 and tu_0024BF70. The data columns stay empty (`.rodata`
  0x389C98-0x389CA0 belongs to func_0024AAE0). Boundary as in the file map (both functions of the row; the neighbours are C units).
- 1 of 2 functions in C; func_0024AAE0 (0x1490, never tried) becomes an `INCLUDE_ASM` line. It needs a part of its own: its nearest twin is the
  matched func_0024C240 (tu_0024BF70), the same function for the character kinds below 0x3C.
- func_0024A750 is global in the file (its only caller is asm); once func_0024AAE0 is C it is a static candidate (it matches with `static` too).
- No header move. `src/tu_0024C7F0.c:40` names the old parked file in a comment; the views are in `src/tu_0024BF70.c` and this file now.

### New idioms

- *[regs] Every register of a loop shifted, regwhatif shows one extra value `addiu rX, a0, 0xE0` before the loop*: a field read through a cast view
  of the whole struct (`((View *)c)->fE0`) is hoisted as an address; through the member's own address (`((QVec *)&c->pad0D0[0x10])->x`,
  `(&c->f40)[10].x`) it stays `lwc1 0xE0(a0)`. `*(f32 *)((u8 *)c + 0xE0)` hoists as well - func_0024A750 (42% to 91%).
- *[code] A flag of two tests where only the second is materialised: `beqz bit, L0; c.le; bc1t L; li 1; li 0; b L; nop; L0: li 0`*: `int f = bit ? x <= y
  : 0;`. `&&` gives a `sltu` on the bit, an if / else and a 1 / 0 inline give two instructions more - func_0024A750.
- *`daddiu rX, zero, C` where ours has `addiu`*: the constant is assigned to a `u16` (here the parameter) - func_0024A750.
- *[code] A local array's element read as `addu a0, i4, sp; addiu v1, a0, 0x70; lw v1, 0(v1)` where ours folds the offset (`lw 0x70(a0)`)*: the
  address as an integer, `*(u32 *)(u32)&idx[i]` (also through a `u32` / `int` local); 25 pointer, volatile, struct and inline spellings all
  fold - func_0033B6D0.
- *[regs] A value of a first loop in f2, the original in f1, regwhatif "r32 and r33 both need f1 but are live at the same time"*: the second
  one is set only under a condition later, so it is live from the function's entry. One variable for both - func_0033B6D0.
- *[regs] A constant that is used twice, `li a3, 5` ... `daddu t5, a3, zero` before the loop*: a3 is a variable that starts at the constant
  and is overwritten in the loop (`best = 5; n = best - level;`), the copy is the hoisted constant - func_0033B6D0.
- *[regs] Two loops that each compare with a pointer, the original keeps both pointers in one register (t1), ours the first loop's in a
  temporary*: one variable, set in the body of the first loop and again before the second - func_001F4A20 (66% to 94%, then the declaration
  order from the `--passes` list).

### Leads for others (Part L)

- A variable that two loops use for the same kind of value (distance, entry, best item): when regwhatif says "the interference graph differs"
  and the original has the same register in both loops, make it one variable (all three functions here are of this kind or near it).
- func_0024AAE0 (0x1490, asm, no attempt yet): start from func_0024C240 in `src/tu_0024BF70.c`.

### Check (Part L)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0033B5C0__func_0033B6D0.c` -> `MATCH 248/248`, `unit tu_0033B5C0: 2/2 MATCH, data OK`.
`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001F2180__func_001F4A20.c` -> `MATCH 149/149`, `unit tu_001F2180: 49/49 MATCH, data OK`.
`tools/verify.sh staging/tu_0024A750.c` -> `VERIFY PASS` (func_0024A750 228/228).
For the next review: func_0024AAE0 has no part in the queue.

## Part M (tu_0014FF00, tu_00342260)

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_00150080 | 0x150080 | 0x150 | 91.5% | its .bss vector is a function-local static in the original; the extern declared `const`, the store through a cast |
| func_00343290 | 0x343290 | 0x160 | 65.1% | the shifted steps as locals of their own, the right edge's X in two steps, `i = 0` before the shifts |

**Summary.** Both functions MATCH (0x2B0 bytes), two fix files; nothing in the build changed. With them tu_0014FF00 (17 of 17) and
tu_00342260 (15 of 15) are all C. The item has no open part left.

### func_00150080 for the real build

`staging/fixes/tu_0014FF00__func_00150080.c` needs one edit in the unit first (without it: 91.5%):
`sed -i 's|^extern QVec D_0047C0D0; |extern const QVec D_0047C0D0; |' src/tu_0014FF00.c`. The unit is all C with it.

Check: `tools/dk.sh python3 tools/check_fixes.py --unit-file <a copy of the unit with that edit> staging/fixes/tu_0014FF00__func_00150080.c`
-> `MATCH 82/82`, `unit tu_0014FF00: 17/17 MATCH, data OK`.

### New idioms (Part M)

- *[order] A store into a `.bss` / `.sbss` object that the original sinks below stores through unknown pointers (packet words, the scratchpad
  write pointer), ours keeps it in source order*: the object is a function-local `static` in the original. A trial with a real
  `static QVec v;` in the function shows it; for the build (no .bss from C yet) `extern const QVec D_X;` and the store through a cast
  `((QVec *)&D_X)->w = ...` schedule the same way (a file-level `static` or any other extern form does not) - func_00150080. The same
  as the .sbss flag of func_00115580, here without a section attribute.
- *[regs] A loop's hoisted `y << 4` sits one register too high, a step value (`dx << 4`) has the lower one*: MWCC colours the higher
  numbers first, hoisted values are numbered after everything the statements before the loop compute. Give the steps locals of
  their own computed before the loop (`dx16 = dx << 4;`) instead of `x += dx << 4` or `dx <<= 4` - func_00343290 (71% to 85%).
- *[order] `x0 + dx` and its `<< 4` need another value computed between them*: two steps on the variable, `xb = x0 + dx;` ... `xb <<= 4;`,
  with the other statements between (one expression keeps the pair together) - func_00343290 (85% to 98%).
- *[order] A set-up shift that lands before `daddu i, zero, zero`, the original after it*: `i = 0;` as a statement before the shifts and
  `for (; i < 8; i++)` - func_00343290 (98% to MATCH).

### Leads for others (Part M)

- func_00168AD0 (tu_00167600): D_004C3F70 / D_004C3F74 are used by this function only - try them as function-local statics (above; unchecked).
- An [order] / [regs] residual in a set-up block with a plateau: a climb instead of one `order_sweep.py` run - the same legal moves, but
  declarations and statements both, 200 versions a round, each round starting from the ten best so far (about 6 s a round). It pays once the
  form is right: with a wrong form it stops at a floor (here 36, then 19, then 4 bad); then read `regwhatif.py --keep`'s
  `after_scheduling` stage for the value whose neighbours differ, change the form, climb again.

### Check (Part M, func_00343290)

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00342260__func_00343290.c` -> `MATCH 86/86`, `unit tu_00342260: 15/15 MATCH, data OK`.

For the next review: `tools/order_sweep.py` could get this climb as an option (`--climb ROUNDS`; it also has to move declarations).
