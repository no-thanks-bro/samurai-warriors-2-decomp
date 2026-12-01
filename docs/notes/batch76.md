# Batch 76: study - which load chain / argument MWCC issues first (harness only)

Scope: queue item 76, a study (no unit file). Members: SceneCharaSel func_002AB6A0 (95.8%) and
func_002AD970 (99.4%), StatePreBattle func_00232CF0 (96.2%), ScenePreBattle func_002D1A40 (33.9%,
last); then the rule tried on other parked functions. Harness only: nothing under `src/`,
`include/`, `config/`, `tools/`, `nonmatching/` changed. Scratch: `scratch_sched/` (git-ignored):
copies of the member files and their unit files taken at the start (`SceneCharaSel.c`,
`StatePreBattle.c`, `ScenePreBattle.c`, the asm of both Scene units), minimal tests `m1.c` / `m2.c` /
`m3.c` with `od.sh` (below), templates `t*_*.c`, variant files `v*_*.c`.

**Summary.** The rule found: MWCC forward-substitutes every single-definition local into its use and
then issues equal-priority instructions of a block in the order of the substituted expression, so
no ordinary spelling changes which of two symmetric chains comes first; a statement that contains a
**volatile access**, or whose variable has **two definitions**, is NOT substituted and is computed
where it is written - reading the head load of the chain the original issues first that way puts
that chain first (and gives its values the original's registers). **4 fixes MATCH** (fix files in
`staging/fixes/`): the members func_002AB6A0 and func_00232CF0, and from the candidate list
ModelSugo6 func_002E7080 (89.5%) and SceneStageSel func_002B4460 (97.1%) - 4,156 bytes. One more
improved: tu_00151020 func_00156AF0 96.7% -> 99.6% (its first residual is this class, the second is
not). Not this class: func_002AD970 (the reverse - the original's load is AFTER a branch with a
register colour as if before it), func_002D1A40 (register pressure of a whole block: every loop
invariant 2 registers higher), sc_ctrl func_00182810 (where a constant `daddu a3, zero, zero` lands),
Bullet func_001B4B70 (colouring). 24 compiles of new variant / test files (about 240 versions),
plus about 30 re-runs of the same files for `--diff` / `--short` views and the fix checks.

## The rule (for guide section 6; a new block "Scheduling order of independent chains (batch 76)")

- *Which of two independent load chains MWCC issues first* (two call arguments, the two operands of
  a compare, two table loads): every single-definition local, inline value parameter and cast is
  forward-substituted, so statement order, locals in any order, declaration order, an inline taking
  the values (or the indices) in either order, a non-variadic prototype, a 2-D / `a[k + 0x50]` /
  record-pointer view of the table all give byte-identical code (0x2AB6A0: 9 + 12 spellings in the
  real function and in minimal tests). Within a block MWCC then takes equal-priority instructions in
  the order of the substituted expression (call arguments left to right, the first-read operand of
  a compare first) - the original's other order means a statement was NOT substituted there.
- *What keeps a statement in place*: (1) a volatile access in it, (2) its variable defined twice
  (also a dead first definition: `Atk *bq = 0; bq = b->f14;`). Recipe: read the FIRST load of the
  chain the original issues first into a local, in its own statement before the expression, through
  a volatile pointer - same instruction, the chain starts first and its values get the original's
  registers:
  ```c
  int kb = *(volatile u8 *)&t[0x77F];                          /* 0x2AB6A0: third argument first */
  func_00120820(buf, D_0038D8E8, cs_nma(t[0x77E]), cs_nmb(kb));
  f32 x = *(volatile f32 *)&D_0036D7F8[k].x;                   /* 0x2E7080: x before z */
  f32 z = D_0036D7F8[k].z;
  ```
  Pin only the head load: pinning more of the chain (`kb = t[0x77F]; kb = tbl->b[kb].fB;`) moves the
  whole chain above the other one (0x2AB6A0: 18 bad). Both loads volatile share one address
  computation (0x2E7080: 16 instead of 19 instructions).
- *The two-definition form instead of volatile*: one variable that first takes the loaded value,
  then the result, `int d = W.top; d = W.cur - d;` (the load stays first AND d shares the top byte's
  register; 0x2B4460 needed it at the start and in the first loop, `w->top--; d = w->top; d = w->cur -
  d;`). It did NOT work where only the head should be pinned (0x2AB6A0 18 bad, 0x232CF0 13 bad):
  try volatile first, then the two-definition form.
- *A volatile read is never CSE'd with plain reads of the same object*: a later plain read becomes a
  reload (0x232CF0: `lui; lw` before a call where the original passes the register on, +1 insn).
  Capture the value INSIDE the pinned expression and use the local where the original reuses it:
  ```c
  int me;
  int m = SPGS->f43D0[me = *(volatile int *)D_00598B0C].f0;    /* 0x232CF0: player word first */
  if (D_00598C50[D_00598C74[0]] == m) { ... } ... func_001A4800(me, D_00598C50[D_00598C74[0]]);
  ```
  A separate `int me = *(volatile int *)D_00598B0C;` before `int m = SPGS->f43D0[me].f0;` does NOT
  pin m's chain (only the load; 13 bad). A volatile read in the middle of an expression
  (`if (item == SPGS->f43D0[*(volatile int *)D].f0)`) is not pinned either (19 bad).
- *Volatile is not a scheduling barrier*: plain loads of other objects still move above a pinned
  volatile load (0x232CF0, triangle arm). Only the statement's position in the order is fixed.
- *Compare operands*: once the chain order is pinned, the `bne` operand order follows the source:
  `if (item == m)` for `bne item, m` (0x232CF0, both arms; the guide's "Compare of two loaded bytes
  with swapped bne operands" is the same mechanism with a plain local).
- *A pinned load before a branch is moved into its delay slot* like any instruction before it:
  tu_00151020 0x156AF0's `beqz s0; lw v0, 0x14(s2)` (b->f14 in the q test's slot) came from
  `Atk *bq = 0; bq = b->f14;` (or the volatile form) before `if (q && bq && ...)`. The reverse - the
  original has `beq; nop` and the load after the branch, ours puts it in the slot - is NOT solved by
  this (volatile loads are moved into delay slots too; 0x2AD970 below).

## Members and candidates

| function | size | before | after | runs | what decided it |
| --- | --- | --- | --- | --- | --- |
| SceneCharaSel 0x2AB6A0 | 0x660 | 95.8% | **MATCH** | 3 (+3 minimal tests) | `int kb = *(volatile u8 *)&t[0x77F];` before the "%s(%s)" call |
| StatePreBattle 0x232CF0 | 0x430 | 96.2% | **MATCH** | 3 | X arm: `int me; int m = SPGS->f43D0[me = *(volatile int *)D_00598B0C].f0; if (item == m)`, `me` for the inner func_001A4800; triangle arm: `int m = SPGS->f43D0[*(volatile int *)D_00598B0C].f0; if (item == m)` |
| ModelSugo6 0x2E7080 | 0x4C | 89.5% | **MATCH** | 1 | x read volatile, z plain, `[7]` table, stores in field order x, y, z, w |
| SceneStageSel 0x2B4460 | 0x560 | 97.1% | **MATCH** | 3 | `int d = W.top; d = W.cur - d;` and `d = w->top; d = w->cur - d;` in the first loop |
| tu_00151020 0x156AF0 | 0x3C0 | 96.7% | 99.6% (2 bad) | 2 | `Atk *bq = 0; bq = b->f14;` before the second `if` (below); the loop residual stays |
| SceneCharaSel 0x2AD970 | 0x570 | 99.4% | 99.4% | 4 | not this class (below) |
| ScenePreBattle 0x2D1A40 | 0x4B0 | 33.9% | 33.9% | 1 | not this class (below) |
| sc_ctrl 0x182810 | 0x1A4 | 98.1% | 98.1% | 1 | not this class: the residual is where the constant `best = NULL` (`daddu a3, zero, zero`) lands among the loads; volatile x / y reads in every order and `best` early / late: 4-6 bad |
| Bullet 0x1B4B70 | 0x54 | 85.7% | 85.7% | 1 | not this class: q[0x1A] in a1 vs a0; an `int q` parameter reused for the byte, a volatile read, a late copy of p - all 3 bad |

**func_002AD970** (99.4%): the original has `addiu a1, 0x18; beq t0, a1, skip; nop` and then `lbu a2,
D_0039C710` - the load AFTER the branch, but D_0039C710 in a2 and the constant 0x18 in a1, which is
the colouring our compiler gives only when the load comes BEFORE the compare (then it fills the
`beq` delay slot: 3 bad). Read after the test (plain, volatile, as a block local, a function-scope
local assigned inside, `int d = 0;` first, a named `const int none = 0x18`, the constant in a
variable reused for the second switch result, u32 d, an assignment inside the condition) the two
registers swap everywhere in the arm (36 bad); a volatile read before the test is still moved into
the delay slot (3 bad); a volatile read at the start of the arm (before `cs_slot(i)`) gives the
right registers and the empty delay slot, but the load sits at the arm's start (10 bad, +2 insns).
Pragmas around the function (schedule, opt_repositioncode, peephole, opt_common_subs,
opt_lifetimes off): nothing better. The colour follows the IR position of the load relative to the
constant, and no C form found puts the load after the branch with the earlier position. Leave
parked (the best file is unchanged).

**func_002D1A40** (33.9%): pinning the eight tile-record loads in the original's orders (vh, v, uw, y,
u, h, w, x / flip block y, vh, uw, u, v, h, w, x) with volatile reads - all, the first four, the
first five - made it worse (22-33%). The real difference is register pressure: every loop invariant
and IV of the tile loop is two registers higher in the original (original t1..t7 = ours a3, t0..t5:
0xFFFE << 32, the 0x88888889 magic, the RGBAQ word, i, &pk[i], the record pointer, the SPR base), the
original uses s0-s2 as temporaries (frame 0x70, pk at sp+0x40; ours frame 0x60, pk at sp+0x30). So
the original's block keeps two more values live early - a different source shape of the block, not
an issue order. Leave parked.

**func_00156AF0** improved (cannot edit `nonmatching/` here; for the real-build agent to paste into
`nonmatching/tu_00151020/func_00156AF0.c`, replacing the block `if (q && b->f14 && (b->f14->f28 &
0x80) && (q->f28 & 1)) { mv->f44 = 0.0f; }`):
```c
    {
        Atk *bq = 0;

        bq = b->f14;
        if (q && bq && (bq->f28 & 0x80) && (q->f28 & 1)) {
            mv->f44 = 0.0f;
        }
    }
```
(`Atk *bq = *(Atk *volatile *)&b->f14;` gives the same 2 bad.) Checked:
`tools/dk.sh python3 tools/mwcc_try.py scratch_sched/tu151020_156af0.c --variants scratch_sched/v_156af0.c`
(the scratch copy is the parked standalone file) -> `two diff 2 bad comp 240 99.6%`. Left: the
3-iteration loop's base `addiu a1, v0, 0x89` one slot early (before the hoisted `addiu v1,
%lo(D_00484350)`); `int base` before / after `int i`, in the for init (both orders), `0x89 + ...`,
`i + (base + 0x89)`, `base + i`: all 2-3 bad.

## Fix files (each checked with mwcc_try.py; the header of each file repeats this)

| file | checked against | command | result |
| --- | --- | --- | --- |
| `staging/fixes/SceneCharaSel__func_002AB6A0.c` | `src/SceneCharaSel.c` (working tree during batch 75, and the copy of commit 40e0697 in scratch_sched/) | `tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants staging/fixes/SceneCharaSel__func_002AB6A0.c` | `fix MATCH 0 bad comp 405 100.0%` (both) |
| `staging/fixes/StatePreBattle__func_00232CF0.c` | `staging/StatePreBattle.c` (placeholder comment) and batch 75's working-tree `src/StatePreBattle.c` (INCLUDE_ASM line) | `tools/dk.sh python3 tools/mwcc_try.py src/StatePreBattle.c --variants staging/fixes/StatePreBattle__func_00232CF0.c` | `fix MATCH 0 bad comp 266 100.0%` (both) |
| `staging/fixes/ModelSugo6__func_002E7080.c` | `src/ModelSugo6.c` (commit 40e0697) | `tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants staging/fixes/ModelSugo6__func_002E7080.c` | `fix MATCH 0 bad comp 19 100.0%` |
| `staging/fixes/SceneStageSel__func_002B4460.c` | `src/SceneStageSel.c` (commit 40e0697) | `tools/dk.sh python3 tools/mwcc_try.py src/SceneStageSel.c --variants staging/fixes/SceneStageSel__func_002B4460.c` | `fix MATCH 0 bad comp 344 100.0%` |

How to apply (batch 77): each file is a `--variants` file in the parked files' format (helpers and
externs above the `//@` tag, the function after `//== fix`). Re-run the command above against the
then-current unit; `tools/dk.sh python3 tools/apply_variant.py src/<Unit>.c <fix file> fix` writes
it in place of the INCLUDE_ASM line; move the head's declarations into the unit's lists (drop the
ones the unit already has: the 0x2AB6A0 head repeats batch 70's CsChara / CsSq / CsSqTbl / externs /
cs_nma / cs_nmb and the 0x2B4460 head the `ss_inf` inline, both copied from the parked files); then
delete the fix file and the parked attempt it replaces (`nonmatching/SceneCharaSel/func_002AB6A0.c`,
`nonmatching/StatePreBattle/func_00232CF0.c` (or `staging/nonmatching/...` if batch 75 has not moved
it), `nonmatching/ModelSugo6/func_002E7080.c`, `nonmatching/SceneStageSel/func_002B4460.c`) and the
INCLUDE_ASM placeholder comments that name them.

## What it is not (tested, no effect on the issue order)

Minimal tests (scratch_sched/m1.c - m3.c, compiled with `od.sh`): the two-name sprintf call gives the
first argument's chain first with every spelling: table a / b swapped, indices swapped, both from
one table, a non-variadic prototype, two different name tables, `a[k + 0x50]`, a 2-D array view,
`(int)` / `& 0xFF` on an index, `*(NM + i)`, a `(char *)` cast, record pointers declared in the
other order, `u32` index locals in reverse order, `(t + 1)[0x77E]`, a byte-index table form, an
inline taking the table pointer. With three arguments the order is 2, 3, 1 (the first argument's
final register is the shared base's: register reuse after allocation decides that one). In the
if / else shape: the name or index read before the `if` is hoisted into the entry block (the index
load lands in the branch's delay slot, and the chain then goes first - the q4 / 0x156AF0 effect); a
label or `do { } while (0)` between the read and the call changes nothing; an inline with the two
index parameters in reverse order changes nothing.

## Candidates for the rule (residuals that read like "two independent loads / values in the
## wrong order"; not tried here)

- RelayCamera func_00343710 (96.6%) / 0x343800 (92.1%): the x + w chain scheduled before y + h with
  Sony's operand order - the two-definition form on one sum (`int t = y; t = t + h;`) might pin it.
- ModelSugo6 func_002E64B0 (94.4%): `li v0, 1` of r scheduled between `lui v0; ori v1, v0` (pi) -
  a two-definition r.
- cmnparts func_001AFF60 (95.1%): delay-slot choice at the two calls of func_001AF990 - first the
  batch-73 rule (float parameters before the trailing ints decide the jal delay slot).
- Field func_0018D840 (86.8%): the id increment's position in the loop bottom.
- SceneLoading func_00354B20 (94.1%): constant stores' `lui` placement in two switch cases (probably
  the "constant written last is scheduled first" rule, not this one).
- StgTexture func_001FE330 (95.2%), Field func_0018D8E0 (96.6%), im_manager func_00223EB0: FPU /
  GPR colouring residuals; worth one volatile-pin run each when someone opens the unit.
- Every new function: when one of two symmetric chains is in the wrong order, try the volatile head
  read before anything else (one `--variants` run with the head of each chain pinned).

## For the next review

- **func_0031DC50's prototype** (0x2AB6A0's fix calls it through `func_0031DC50_u8`, an alias with
  `u8 alpha`, as batch 70 / 73 did; types.h has `int alpha`, and `int` gives 93.3%). The callee
  (tu_0031D9C0, asm) copies t1 with `daddu s0, t1` and no `andi`, which does not rule out `u8` (guide
  batch 65). Its other C callers (SceneMugenSel.c 0x323DE0 / 0x3246D0, ScenePreBattle.c) pass the
  constant 0x80; batch 77 should try `u8 alpha` in types.h with `tools/harness_all.py` - if all stay
  clean the alias goes, else 0x2AB6A0 keeps a local declaration under another name (needs a symbol
  alias for the link, `config/symbol_addrs.txt`).
- The four fixes use volatile casts / a two-definition local in otherwise plain C. The unit
  StatePreBattle already has one such read (`*(volatile u8 *)D_00598C75`, batch 72); the guide's
  §6 "Re-reads" uses volatile the same way. Matching code, not the game's source style - fine here.
- The queue item mentions "the guide's §7 residual list (~13 scheduling cases)": there is no such
  list in §7 (VU0); the candidates above come from `grep -il "load order|argument order|delay
  slot|schedul" -r nonmatching docs/notes`.
- `scratch_sched/od.sh` (worth a `tools/` copy with a usage line, real-build agent): compiles a
  minimal-test C file with the build's MWCC through `tools/mwcc_try.py --keep DIR -q` (the file needs
  any `//@ name 0xADDR` tag) and prints `mips-linux-gnu-objdump -dr --no-show-raw-insn -M no-aliases`
  of every function (or the named ones). One compile then answers several "what does MWCC do with
  form X" questions without a real function to compare against (here: 29 minimal functions in 3
  compiles).
- Many runs against batch 75's working-tree units printed `inconsistent: D_...` next to diff lines
  (the HI16/LO16 pairing batch 75 is fixing); all four fix results are plain `MATCH`.
