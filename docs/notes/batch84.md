# Batch 84: study - which of two live values gets which register (harness only)

Scope: queue item 84, a study (no unit file). Harness only: nothing under `src/`, `include/`,
`config/`, `tools/`, `nonmatching/` changed. Scratch: `scratch_colour/` (git-ignored): a snapshot
of `include/` (`inc/`), the member unit files from commit 222319c, copies of the member parked
files (`p/`), minimal tests `m1.c` .. `m19.c` (od.sh), generators / variant files.

**Summary.** The rule found: **MWCC gives the lower free register to the value DEFINED LATER in
its IR** (of two values live at the same time), and the instruction scheduler reorders the code
afterwards. So an original whose first-issued value sits in the LOWER register defined that value
later: its source defined the other value first. Recipe: **define first what the original keeps
in the higher register** (with a statement MWCC does not forward-substitute: a two-definition
local whose first definition is the load, a variable used in several blocks, a pointer local),
pin the other chain right after it with a volatile head read when needed, and let the scheduler
move the instructions back to the original's order. **4 fixes MATCH** (fix files in
`staging/fixes/`, 1,664 bytes): StatePostBattle func_0022BE00 and ObjAction func_002BB4A0 (both
members) and, from the scan of all parked files, MotionManager func_00178240 and ScenePreBattle
func_002D6CB0. One more improved: tu_00151020 func_00152B30 94.8% -> 96.7%. The two "two colour
swap" members StatePreBattle 0x233120 and StateTreasures 0x1EED10 are NOT solved: in both, the
value that the rule says must be defined first is needed by the block's own branch (or a `t = 0`
sits in the block), and the scheduler then keeps it first. About 29 harness runs (14 variant runs,
~150 versions, the rest measurements and fix checks) plus 19 od.sh compiles (~330 minimal
functions, 250 of them in one generated file).

## The rule (for guide section 6, a new block "Register colour of two live values (batch 84)")

- *Colour order = reverse definition order.* MWCC colours the values of a function from the
  last-defined to the first-defined (IR order, i.e. after forward substitution), each taking the
  lowest free register (v0 / v1 / a0 / a1 / ... ; v0 skipped where it is live at the exit of a
  void function). So of two values live at the same time, the later-defined one gets the lower
  register: `int x = A[0]; int y = B[0];` used together gives B the lower register, `y = B[0];
  x = A[0];` gives A the lower one (m3 x1 / x3); `A[0] - B[0]` / `B[0] - A[0]`: the second load is
  lower (t1 / t2); also for CSE temporaries (c1 - c5) and for a variable reassigned per arm (each
  arm's web on its own, m6 f2). A value that lives longer simply meets more coloured neighbours
  (m5 d2 / d3: t0 instead of a1).
- *The scheduler runs on top of that.* It hoists loads and chain heads and fills delay slots, so
  the final order need not be the definition order. The original's "X issued before Y, but X in
  the lower register" means Y was defined first in the original's IR.
- *Recipe* (four MATCHes):
  ```c
  int v = e->v;                                   /* StatePostBattle 0x22BE00: e->v (t2) first, */
  int c = *(volatile int *)&SPOGS->pl[p].chara;   /* the chara index pinned after it,           */
  v = v | (u8)(SPOGS->chara[c].fC5[id] & 0x80);   /* the or in v; the e->v load still floats     */
  SPOGS->chara[c].fC5[id] = v;                    /* down to the original's place               */

  int ax = a.v[2];                                /* ScenePreBattle 0x2D6CB0: the operand whose */
  int bx = *(volatile int *)&b.v[1];              /* register the result keeps, defined first,  */
  ax = ax - 0x10;                                 /* the other argument pinned after it, then   */
  func_0031DC50(bx, ax, a.v[3] - hB, 0, k, 0x80); /* the subtraction (lw a1; lw a0; addiu a1)   */

  Mov *mv = &o->m;                                /* MotionManager 0x178240: mv (a2, computed   */
  Act *a = o->m.f30;                              /* late in a delay slot) defined before the   */
  ... mm_land(o, a, mv) ...                       /* Act pointer (a1), passed to the inline     */

  ActEnt *e = &D_0039C71C[i];                     /* ObjAction 0x2BB4A0 (opt_propagation off):  */
  if (oa_flipe(e)) ...                            /* the entry as a body-local pointer          */
  ```
  Each piece alone is not enough: the volatile pin alone, the two-definition local alone, or the
  pin before the two-definition local give 3 - 7 bad (0x2D6CB0 p1 - p6, 0x22BE00 h1 - i6).
- *What is not substituted (so it keeps its definition point)*: a two-definition local whose
  FIRST definition is the load and whose second one is real (`v = e->v; ... v = v | x;`); a
  variable used in two blocks; a volatile read (which also pins the issue position: a volatile
  load stays first, 0x22BE00 i1 2 bad). A dead first definition (`int v = 0; v = e->v;`,
  `int pl = 0;`) changed nothing here (0x22BE00 h1, m14 o2).
- *Biased colouring*: a value that is later moved into an argument register takes that register
  whatever its definition order (`x = A[0]; y = B[0]; P[0] = x - y; f1(x);` gives x a0, m8 b1 /
  b6 / b7).
- *Inline parameters that stay variables are assigned right to left*: `take(CUR[0], PL[0], &pk)`
  loads PL first, `take2(PL[0], CUR[0], &pk)` CUR first (m12 k6 / k7). When the parameters are
  substituted, their order changes nothing (m1 a / b; m10: setA / setB identical).
- *No effect* (each checked in miniature): declaration order of locals, function scope or block
  scope (m3 x1 / x2, m11 y1 - y3; also for the s-registers of tu_00332E20 0x335220, run 1 -
  the guide's "declared first = higher s-register" did not hold there), the type of the value
  (u8 / int / u32; m10), the compare spelling (`== 1`, `1 ==`, `!= 1` with swapped arms; m10),
  copies into other locals (propagated; m12 k1 - k3, k5, k8), an earlier read of the same global
  elsewhere in the function (m13), a variable shared by several arms (m9).
- *Not solved by it*: (a) the value the rule wants first is needed by the block's own branch -
  then the scheduler issues it first and sinks the other load into the delay slot (StatePreBattle
  0x233120, below); (b) a loop counter against a compiler-created pointer IV (StatePreBattle
  0x231C50's key loop, Stage 0x194420: for-init order, increment order, explicit pointers - no
  change); (c) a 0 / 1 flag preset `r = 1;` cleared on a compare (StgTexture 0x1FCB90: the index
  pinned before `r = 1` changes nothing).
- *A constant assignment in the block changes the schedule of its loads* (0x1EED10 miniature,
  m15 - m19): `u8 c = W.c; t = 0; switch (l[W.idx]) {...}` keeps the c load first (both lui in v0,
  not interleaved); the same switch without `t = 0` (default case, or returns in an inline) hoists
  the index chain first with the original's lui registers (v0 index, v1 c) but sinks the c load
  into the range check's delay slot, where the original has `daddu a1, zero, zero` (t = 0).

## Members

| function | size | before | after | runs | what / residual |
| --- | --- | --- | --- | --- | --- |
| StatePostBattle 0x22BE00 | 0xA0 | 85.0% | **MATCH** | 3 | `int v = e->v;` first, `int c = *(volatile int *)&SPOGS->pl[p].chara;`, `v = v \| ...`, store v |
| ObjAction 0x2BB4A0 | 0x170 | 96.7% | **MATCH** | 1 | body-local `ActEnt *e = &D_0039C71C[i];` + inline `oa_flipe(e)` (the batch 39 idea; the function keeps its pragmas) |
| StatePreBattle 0x233120 | 0x580 | 94.6% | 94.6% | 1 (12 versions) + 13 od.sh | not solved (below) |
| StateTreasures 0x1EED10 | 0x6C0 | 99.5% | 99.5% | 0 + 5 od.sh | not solved: the `t = 0` dichotomy above; no form found that has the interleaved index chain and `t = 0` in the slot |
| StatePreBattle 0x231C50 | 0x410 | 92.7% | 92.7% | 1 (15) | residual (1) is the loop-counter / compiler-IV subclass: KEY loop as `for (q = .., j = 0; ..)` / `(j = 0, q = ..)` / both increment orders - all identical; residual (2): `ps` in the if (34 bad) or after an explicit guard (25 bad) |
| SceneCharaSel 0x2AF680 | 0x190 | 95.0% | - | 0 | not this class: the unique `addu v1, v1, $zero` and an argument-order (scheduling) diff of the func_002ABF20 call (the u8 parameter since batch 73: `lbu a2` is loaded first, the original loads the u8 stack byte a1 first) |
| Stage 0x191570 | 0x50 | 70.6% | - | 0 | not this class (where `lui at / ori at` of the 0x70000B90 constant goes) |
| SceneStageSel 0x2B5960 | 0x1D0 | 63.8% | - | 0 | not this class (56 bad, structure) |

Today's scores (`tools/check_parked.sh` on the eight files): 0x233120 94.6%, 0x1EED10 99.5%,
0x2BB4A0 96.7% (header says 91.2%), 0x2AF680 95.0% (header 97.0%), 0x191570 70.6%, 0x22BE00 85.0%,
0x231C50 92.7%, 0x2B5960 63.8%.

**StatePreBattle 0x233120** (both swaps in the 0x40 branch). "Take" arm: the original issues
`lui v1 %hi(C74); lui v0 %hi(B0C); lbu a0, cursor; lw a1, player; li v1, 1; bne a1, v1; nop`.
By the rule the player word (a1) was defined first and the cursor (a0) after it, while the
cursor load is issued first. Defining the player first (two-definition, volatile, a local, an
outer inline whose right-to-left parameters put it first - 250 spellings in m10, 12 in the real
function) gives exactly the original's value registers (cursor a0, player a1), but the scheduler
then issues the player load first (it feeds the `bne`), sinks the cursor load into the `bne`
delay slot and the two lui swap (m4 a / b / c / e, m10 group 3, m12 k6). No spelling gives the
cursor load first AND the cursor in the lower register. "Take from the other player" arm: the bit
address (a CSE value defined in both arms of the first clear) is a1 in the original, the player
word loaded after the join a2 - by the rule the player word was defined before the clear's arms,
but its load is after them; a dead first definition, a volatile read, an inline over the whole
move (`mv(pl, i, o)`, `mv3(i, o, pl, pk)`) do not do it (m14). Left parked as it is.

## Other parked functions tried (from `tools/scan_parked.py '.' --max-bad 10`)

| function | before | after | runs | what |
| --- | --- | --- | --- | --- |
| MotionManager 0x178240 | 94.4% | **MATCH** | 1 | `Mov *mv = &o->m;` before `Act *a = o->m.f30;`, the inline taking mv (mv after a, or the inline forming `&o->m`: 7 bad) |
| ScenePreBattle 0x2D6CB0 | 98.7% | **MATCH** | 1 | the second func_0031DC50 call as `int ax = a.v[2]; int bx = *(volatile int *)&b.v[1]; ax = ax - 0x10;` |
| tu_00151020 0x152B30 | 94.8% (8 bad) | 96.7% (5 bad) | 2 | the x product as a two-definition local holding the field first: `f32 x = ep->f98; x = ep->f8A * x;` (lwc1 f2 / cvt f1 now exact); left: `mul.s f2, f2, f1` where the original has `mul.s f2, f1, f2` (MWCC puts x first), and the y product's registers (cvt f4 / field f3; seven y spellings 85-93%) |
| StgTexture 0x1FCB90 | 92.2% | 92.2% | 1 | the SPR index read into a local / volatile / two-definition / parameter before the `r = 1` preset: no change |
| Stage 0x194420 | 92.0% | 92.0% | 1 | 15 loop forms (init / increment order, explicit pointer IV in the reloc inline, a body-local pointer): no change - the counter / compiler-IV subclass |
| tu_00332E20 0x335220 | 94.0% (5 bad) | 94.0% | 1 | the s0 / s2 pair (u16 k / pointer q after two calls): declaration orders, initialisers, two-definition q, int k: no change or worse |

For the real-build agent (cannot edit `nonmatching/` here): in
`nonmatching/tu_00151020/func_00152B30.c` replace the line `f32 x = ep->f8A * ep->f98;` by the two
lines `f32 x = ep->f98;` / `x = ep->f8A * x;` -> 96.7% (checked with `tools/dk.sh python3
tools/mwcc_try.py scratch_colour/tu151.c --variants scratch_colour/v_152b30.c`, version `f1`; the
scratch file is the parked standalone file).

Other parked functions that look like the same class (two values whose registers are swapped,
loads and order right), not tried: Bullet 0x1B4B70 (the byte loaded into the parameter's register
a1 - the original keeps p live in a0 across the load before its `s0` copy), Stage 0x1941E0,
StateConfig 0x1EB700 (stores with swapped base registers), StgTexture 0x1FE330 (FPU min.s),
tu_00332E20 0x335830 (FPU msub), MotionManager-style "pointer local vs loaded pointer" cases in
units that have an inline taking `&o->m` (tu_00151020).

## Fix files (each checked with mwcc_try.py; the header of each file repeats this)

| file | checked against | command | result |
| --- | --- | --- | --- |
| `staging/fixes/StatePostBattle__func_0022BE00.c` | `src/StatePostBattle.c` (commit 222319c and the working tree during batch 83), live `include/` and the batch-84 snapshot | `tools/dk.sh python3 tools/mwcc_try.py src/StatePostBattle.c --variants staging/fixes/StatePostBattle__func_0022BE00.c` | `fix MATCH 0 bad comp 40 100.0%` |
| `staging/fixes/ObjAction__func_002BB4A0.c` | `src/ObjAction.c` (222319c = 9bcdd23) | `tools/dk.sh python3 tools/mwcc_try.py src/ObjAction.c --variants staging/fixes/ObjAction__func_002BB4A0.c` | `fix MATCH 0 bad comp 91 100.0%` |
| `staging/fixes/MotionManager__func_00178240.c` | `src/MotionManager.c` (9bcdd23) | `tools/dk.sh python3 tools/mwcc_try.py src/MotionManager.c --variants staging/fixes/MotionManager__func_00178240.c` | `fix MATCH 0 bad comp 125 100.0%` |
| `staging/fixes/ScenePreBattle__func_002D6CB0.c` | `src/ScenePreBattle.c` (9bcdd23 and the working tree during batch 83) | `tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002D6CB0.c` | `fix MATCH 0 bad comp 156 100.0%` |

Each was also written into a scratch copy of its unit with `tools/apply_variant.py` and the whole
copy checked with `mwcc_try.py --data`: ObjAction 45/45, StatePostBattle 15/15, MotionManager
39/39, ScenePreBattle 40/40 match, no data DIFF.

How to apply (batch 85): re-run the command above against the then-current unit, then
`tools/dk.sh python3 tools/apply_variant.py src/<Unit>.c staging/fixes/<file> fix` (the head's
inline - `oa_flipe`, `mm_land` - goes above the function; ObjAction's version carries its own
`#pragma push` / `pop` lines, apply_variant puts the tag between the pragmas and the definition
correctly), drop the fix file's header comment that apply_variant copies along, delete the fix
file, the parked attempt it replaces (`nonmatching/<Unit>/<func>.c`) and the PARKED /
NON-MATCHING comment above the INCLUDE_ASM line. No header moves, no data: none of the four uses
new data or a new shared declaration (`oa_flipe` / `mm_land` are unit-local names; grep found no
user in `include/` or `src/`).

## Tools (scratch only; described here as the brief asks)

- `scratch_colour/win.py DIS SYM N [skip] [gen.c]` (container python): groups the functions of an
  `od.sh` disassembly (`scratch_od/k_<file>/dis.txt`) by the N instructions after their call to
  SYM (relocation symbols attached, branch targets dropped) and prints each distinct window with
  the functions (and, from a generated file's `/* index ... */` comment, their spellings). With a
  generator this answers "which of 250 spellings gives the original's 7 instructions" in one
  compile (m10). Worth a `tools/` copy (real-build agent): it is 60 lines, no dependencies.
- `scratch_colour/sig.py DIS [-l] [func ...]`: per function the load signature (`SYM->reg` for
  every load with a LO16 relocation) and with `-l` the compact listing.
- `scratch_colour/gen10.py`: the generator of m10 (5 cursor forms x 5 player forms x 2 orders x
  5 inlines).
- `scratch_colour/mkv.py PARKED OUT OLDLINE -- NAME=replacement ...`: a variants file from a
  parked file's `//== best` with one line replaced per version (used for 0x2D6CB0).

## For the next review

- **Apply the four fix files** (batch 85, item 1). StatePostBattle.c and ScenePreBattle.c are being
  edited by batch 83 right now; both fixes still matched against batch 83's working tree at the
  end of this batch, but re-run each command before applying.
- **The rule into guide §6** as a new block (text above), with a cross-reference from "Scheduling
  order of independent chains" (batch 76 pins the order of two chains; batch 84 pins which value
  is ranked first - the four fixes combine both) and from "Register assignment and order" (the
  line "Declaration order of locals: declared first = higher s-register" did not hold in any
  test here - a-registers in m3 / m11, s-registers in tu_00332E20 0x335220; it may be true only
  through the definition order the declarations happened to have; worth a qualifier).
- **0x152B30**: paste the x two-definition (above) into its parked file (96.7%).
- **Open subclasses** (each needs its own idea, not more spellings): (a) the value to rank first
  feeds the block's branch (0x233120); (b) loop counter vs compiler IV (0x231C50, Stage 0x194420);
  (c) the preset flag (StgTexture 0x1FCB90); (d) 0x1EED10's `t = 0` in the switch block.
- **Header scores out of date**: `nonmatching/ObjAction/func_002BB4A0.c` says 91.2% (measures
  96.7%), `nonmatching/SceneCharaSel/func_002AF680.c` says 97.0% (measures 95.0%) - moot for
  0x2BB4A0 once its fix is applied.
- The queue item's estimate of ~25 members in this class was high for the strict "same loads,
  same order, two registers swapped" shape: in the scan of all parked files with at most 10 bad,
  about 12 fit it; 4 of them matched with the rule.
