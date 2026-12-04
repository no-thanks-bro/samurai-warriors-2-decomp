# Batch 90: study - loops MWCC does not reduce or fold the usual way (harness only)

Scope: queue item 90, a study (no unit file). Harness only: nothing under `src/`, `include/`,
`config/`, `tools/`, `nonmatching/` changed; batch 89 (StgAmbient promotion) ran at the same time.
Scratch: `scratch_loop/` (git-ignored): a snapshot of `include/` (`inc/`), unit asm copies, copies
of the member units with their pragma lines removed (`chk_<Unit>.c`, `amb_src.c`), minimal tests
`m1.c` .. `m13.c` (od.sh), the variant files (`v/`), and a game-wide guard scanner (`guards.py`,
text in the appendix below).

**Summary.** The source construct behind the "pragma loops" is the **type of the loop counter
(or of the index / test expression)**, not the loop's form:

- **(A) An enum-typed counter** (`typedef enum { X0 } T; T i;`) gives exactly
  `opt_propagation off` + `opt_strength_reduction off` for that one loop: the constant-init guard
  is kept (`daddu sN, zero, zero; slti at, sN, K; beqz at`), no access indexed by it is
  strength-reduced, the loop is never unrolled; and an enum LOCAL is never constant-propagated
  (`T m = 0x100000;` stays a register value).
- **(B) An index with a signedness conversion** (`A[(u32)i]` for an int i, `A[(int)j]` for a u32
  j) = `opt_strength_reduction off` for that ONE access (the loop is still unrolled, its guard
  folded).
- **(C) A loop test with a signedness conversion** (`int i; i < 0x23000u`, i.e. a sizeof bound;
  `(int)u < K`) = `opt_unroll_loops off` for that loop (guard folded, SR done as usual).
- **(D) The MiniMap re-read**: reading a count once through the pointer (`m->n27E`) and once
  through the global (`MN[k].n27E`) gives two loads, which replaces `*(volatile u8 *)&m->n27E`
  where it fits.

**14 fix files MATCH** (`staging/fixes/`, no pragma / volatile left in them): StgAmbient
0x21E350, 0x221860 and the parked **0x220860 (now MATCH, 0x240 bytes)**; Field 0x18CCD0,
0x18DD90, 0x190350; Stage 0x193AB0; ObjAction 0x2BA400, 0x2BA650, 0x2BB4A0; cmnparts 0x1AE940;
saveload 0x31FC90; MiniMap 0x218C10, 0x21BF60. That removes **every loop pragma of 11 matched
functions** (39 pragma lines; five hand-written do-while loops become plain `for`). Two parked attempts
improved a lot (new parked files in `staging/fixes/`, marked NOT A MATCH): **Field 0x18E410
73.6% -> 95.3%** and **StateShop 0x2DEA60 60.3% -> 92.8%**, both without pragma. A game-wide scan
finds 32 MWCC functions with a constant-init guard; every one in C so far needed a pragma - the
rest (asm in C units and units not yet in C) should use (A) when they are written.
Runs: about 50 study runs of `mwcc_try.py --variants` (~170 versions) and 12 od.sh compiles of
minimal files (~150 minimal functions), plus 25 check runs of the final fix files - over the
~30 the queue planned (see "For the next review").

## The rules (for guide section 6, a new block "Loop pragmas as plain C (batch 90)")

All found in minimal files (`scratch_loop/m12.c`, `m13.c`, od.sh) and then confirmed on the
members.

**(A) Enum counter.** `typedef enum { E0 } En; En i; for (i = 0; i < 30; i++) if (A[i]) g(i);`
compiles to the pragma shape: `daddu s0, zero, zero; slti at, s0, 30; beqz at` before the loop,
`lui; sll; addu` for &A[i] in every iteration, no IV pointer; the same loop with `int i` folds
the guard and strength-reduces. `En i; for (i = 0; i < 8; i++) A[i] = 0;` stays a loop
(e_d; with `int i` it is fully unrolled, e_d2). `En k = 3; g(k); g(k);` keeps k in an
s-register and copies it per use (e_e; an int local is propagated as a constant). Apparently MWCC's loop and constant passes skip enum-typed variables
(enums are 4-byte ints here, signed unless a value is above INT_MAX). Holds for every loop form
tried (m12, summarised with `scratch_loop/summ.py`): `for` (e_a), `while` (e_k), a count-down
loop (e_l: `bltz` guard), a start at 1 (e_m), a bound from memory (e_j) or a parameter (e_f),
an unsigned enum (e_i), nested loops (e_g / e_h: only the enum loop is affected), a written-out
pointer IV next to it (e_c: guard kept, the pointer stays). An enum used only as an index
while an int counter drives the test (e_n) gives no guard but leaves its accesses un-reduced.
Use: an `int` / `u32` counter of a loop the original does not reduce or fold -> an enum type.
A loop compared against a u32 count still matches with the (signed) enum (ObjAction 0x2BA400's
`j < D_0039C740`). Not for u8 / u16 counters (an enum has no `andi 0xFF`).

**(B) Index with a signedness conversion.** `int i; ... A[(u32)i]` (or `A[(int)j]` for a u32
j, or an inline whose parameter has the other signedness) - that access is computed from i in
every iteration (`sll; addu`), the other accesses are strength-reduced, the loop is unrolled /
folded as usual. Use: a loop where only some accesses are recomputed (StgAmbient 0x221860:
`D_00369930[(int)j]`; cmnparts 0x1AE940: `(u32)i * 0x1600` and `e[(u32)i]`).

**(C) Test with a signedness conversion.** `int i; for (i = 0; i < 0x23000u; i++)` (or
`(int)u < K` for a u32 u) - the loop is not unrolled; guard folded, pointer strength-reduced.
Use: a constant-count loop that the original does not unroll (saveload 0x31FC90: a sizeof-like
`0x23000u` bound). `u32 i; i < 0x23000` IS unrolled 8x, so it is the counter's conversion that
matters.

**(D) A count read twice.** MWCC does not merge a load through a pointer local with a load of
the same member through the global: `MnMap *m = &MN[k]; ... MN[k].n27E ... m->n27E` gives two
`lbu`. Replaces the volatile read in MiniMap 0x218C10 and 0x21BF60; not in 0x219CD0 (65.9% with
the global form: keep its volatile).

**What does not matter / does not work** (minimal tests): `#pragma optimization_level`, an empty
or `nop` asm statement, a parameter as the counter, const globals / enum constants as the bound
(folded like literals), counter types u8 / u16 / s8 / s16 / u32 / long long (u8 / u16 / long long
stop strength reduction but add `andi` / 64-bit ops), goto / `while (1)` loops, loops in inlines;
a cast or an unsigned bound in the test only stops unrolling (C) - it never keeps the guard or
stops strength reduction (m13 c_int_u, c_u_int, c_int_castu). Two `i = 0`
definitions reaching the guard keep it too (g2), and `i = -1; while (++i < 30)` keeps it with an
extra instruction - both worse than (A). On 0x21E350 the pragma subsets (gen_pr.sh) showed
`opt_loop_invariants` irrelevant: SR + propagation off is the whole effect.

**How to read a pragma'd function now**: `opt_propagation off` for a loop guard -> enum counter;
`opt_strength_reduction off` for a whole loop -> enum counter, for one access -> (B);
`opt_unroll_loops off` -> (C); propagation off for something that is not a loop (StgAmbient
0x2213B0: a pointer store target) - stays.

## Members: fix files (all MATCH unless marked)

Each fix file says what replaced what, its check command and how to apply it. All checks below
were run with the live `include/` (batch 89's working copy) on 2026-12-04; each file was also
applied with `tools/apply_variant.py` to a scratch copy of its unit (typedef kept once, the
pragma lines deleted) and the whole unit compared: every tagged function of StgAmbient (19),
Field (40), Stage (65), ObjAction (45), cmnparts (32), saveload (37) and MiniMap (18) MATCH.

| Address | Unit | Replaced | By | Check |
|---|---|---|---|---|
| 0x21E350 | StgAmbient | SR + LICM + prop off | `AmbSlot i` (A) | MATCH |
| 0x221860 | StgAmbient | SR off | `D_00369930[(int)j]` (B) | MATCH |
| 0x220860 | StgAmbient | parked 97.9% (SR + prop off) | `AmbSlot i` (A), m read before s | **MATCH (new)** |
| 0x18CCD0 | Field | prop off, 2 do-whiles | `FldJ j` (A), plain `for` | MATCH |
| 0x18DD90 | Field | prop off, do-while | `FldJ j` (A), plain `for` | MATCH |
| 0x190350 | Field | prop off | `FldJ j` (A) (the do-while stays) | MATCH |
| 0x193AB0 | Stage | prop off | `StgSlot i` (A) | MATCH |
| 0x2BA400 | ObjAction | prop + SR off | `OaIdx j, k` (A) | MATCH |
| 0x2BA650 | ObjAction | prop + SR + LICM off, 2 do-whiles | `OaIdx j` and `OaIdx m = 0x100000` (A), plain `for` | MATCH |
| 0x2BB4A0 | ObjAction | prop + SR off | `OaIdx k` for the second loop (A) | MATCH |
| 0x1AE940 | cmnparts | SR off | `(u32)i` in both accesses (B) | MATCH |
| 0x31FC90 | saveload | unroll off | `int i; i < 0x23000u` (C) | MATCH |
| 0x218C10 | MiniMap | volatile read | `MN[k].n27E` in the test (D) | MATCH |
| 0x21BF60 | MiniMap | volatile read | `MN[k].n27E` in the early-out (D) | MATCH |
| 0x18E410 | Field | parked 73.6% (prop off) | `FldJ j` (A), row += before i++, `u8 m` in the j body | 95.3% (parked) |
| 0x2DEA60 | StateShop | parked 60.3% (SR off) | `ShopId i`, `ShopRow r` (A), compare operand order | 92.8% (parked) |

Check commands (the scratch copies are the unit with the named pragma lines deleted - line
numbers as of this batch; batch 91 applies to src and checks there):

```
sed '136,139d;158d;737,738d;791d' src/StgAmbient.c > scratch_loop/amb_src.c      # batch 89's working copy
sed '195,196d;245d;419,420d;436d;861,862d;907d' src/Field.c > scratch_loop/chk_Field.c
sed '866,867d;875d' src/Stage.c > scratch_loop/chk_Stage.c
sed '429,431d;483d;496,499d;552d;968,970d;1005d' src/ObjAction.c > scratch_loop/chk_ObjAction.c
sed '108,109d;124d' src/cmnparts.c > scratch_loop/chk_cmnparts.c
sed '175,176d;188d' src/saveload.c > scratch_loop/chk_saveload.c
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/amb_src.c --variants staging/fixes/StgAmbient__func_0021E350.c --short   -> fix MATCH 0 bad comp 45
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/amb_src.c --variants staging/fixes/StgAmbient__func_00221860.c --short   -> fix MATCH 0 bad comp 142
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/amb_src.c --variants staging/fixes/StgAmbient__func_00220860.c --short   -> fix MATCH 0 bad comp 142
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_Field.c --variants staging/fixes/Field__func_0018CCD0.c --short      -> fix MATCH 0 bad comp 113
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_Field.c --variants staging/fixes/Field__func_0018DD90.c --short      -> fix MATCH 0 bad comp 39
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_Field.c --variants staging/fixes/Field__func_00190350.c --short      -> fix MATCH 0 bad comp 146
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_Stage.c --variants staging/fixes/Stage__func_00193AB0.c --short      -> fix MATCH 0 bad comp 31
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_ObjAction.c --variants staging/fixes/ObjAction__func_002BA400.c --short  -> fix MATCH 0 bad comp 141
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_ObjAction.c --variants staging/fixes/ObjAction__func_002BA650.c --short  -> fix MATCH 0 bad comp 96
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_ObjAction.c --variants staging/fixes/ObjAction__func_002BB4A0.c --short  -> fix MATCH 0 bad comp 91
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_cmnparts.c --variants staging/fixes/cmnparts__func_001AE940.c --short   -> fix MATCH 0 bad comp 56
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_saveload.c --variants staging/fixes/saveload__func_0031FC90.c --short   -> fix MATCH 0 bad comp 21
tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants staging/fixes/MiniMap__func_00218C10.c --short                 -> fix MATCH 0 bad comp 189
tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants staging/fixes/MiniMap__func_0021BF60.c --short                 -> fix MATCH 0 bad comp 274
tools/dk.sh python3 tools/mwcc_try.py staging/fixes/Field__func_0018E410.c --short                                           -> diff 8 bad comp 106 95.3%
tools/dk.sh python3 tools/mwcc_try.py scratch_loop/StateShop.c --variants staging/fixes/StateShop__func_002DEA60.c --short   -> best diff 52 bad comp 584 92.8%
```
(`scratch_loop/StateShop.c` = src/StateShop.c with `static` before func_002DEA30, as the parked
file's own re-run line says.)

**Applying (batch 91).** For each unit: delete the function's `#pragma push` / `opt_* off` /
`#pragma pop` lines FIRST (in ObjAction and cmnparts / saveload some sit between the `//@` tag
and the definition), then `tools/dk.sh python3 tools/apply_variant.py src/<Unit>.c
staging/fixes/<file> fix`. Fix files of one unit share their enum typedef (StgAmbient `AmbSlot`,
Field `FldJ`, ObjAction `OaIdx`): keep it once, best with the unit's types (or in the unit's
header). Update the comments that mention the pragma. 0x220860: also delete
`nonmatching/StgAmbient/func_00220860.c` and its NON-MATCHING comment. The two parked files
(0x18E410, 0x2DEA60) replace `nonmatching/Field/func_0018E410.c` and
`nonmatching/StateShop/func_002DEA60.c` and the percentages in their src comments; they are
not applied to src.

## Parked and other members (step 2), residuals

- **StateShop 0x2DEA60** 92.8% (52 bad, no pragma, func_002DEA30 static). The two loops the
  original leaves un-reduced with a kept guard (the main i loop, the count loop's outer r loop)
  are now `ShopId i` / `ShopRow r`; the other loops plain int and reduced as in the original.
  Left: the original's `b` to the next instruction with `addiu t4, 4` in its delay slot (ours an
  increment + nop pad), and colouring of j / k / n (else-branch n loop) and t3 / t4 (the `== 3`
  branch). 5 runs; tried the bne operand order, n's init / increment placement, block-local
  counters.
- **Field 0x18E410** 95.3% (8 bad, no pragma). `FldJ j` alone gave the original's frame and
  s0..s5 (84.0%), `row += h->f54;` before `i++;` 85.8%, `u8 m;` declared in the j body next to
  i 95.3%. Left: prologue scheduling only (the original loads w before the guard's beqz, `sq s0`
  in the delay slot). 5 runs.
- **Field 0x18D840** (parked 86.8%): its `opt_propagation off` is not needed - the same body
  without the pragma is the same 86.8% (7 bad). An enum for the `n = 0x40` start: 43.9%. 1 run.
- **DistantView 0x23ADC0** (parked 69.5%): its `opt_unroll_loops off` is not needed either
  (69.5% without it); (C) forms 68.5% / 69.5%. 1 run. Its residual is store scheduling.
- **Stage 0x194420** (parked 92.0%, counter / pointer IV colour swap): `StgK k` 88.9% (it adds a
  guard the original does not have), `k < 5u` 92.0% (same), `((u32 **)0x70000B54)[(u32)k]`
  85.2%. Not this class. 1 run.
- **StatePreBattle 0x231C50** (parked 92.7%): enum j 61.9%, enum i 36.9%, `s[(u32)j]` 89.7%,
  `(u32)i` in the copy-back 88.3%. Not this class. 1 run.
- **StgAmbient 0x2213B0**: its `opt_propagation off` is for a pointer store target, not a loop;
  97.0% without it - the pragma stays. **StgAmbient 0x2210F0** (parked 96.2%): no loop form or
  pragma helps. **MiniMap 0x219CD0**: (D) gives 65.9% - keep its volatile.
- Not tried: StatePostBattle 0x22BEA0.

## Other functions with the same loop shape (game-wide scan)

`scratch_loop/guards.py` (appendix) scans every MWCC function of `config/functions.csv` in the
ELF for a constant-init guard (`daddu/addiu rX, zero, K` -> `slti/sltiu at, rX, imm` -> `beqz at`
that is a real loop guard, not a loop-head test). 32 functions (a bound from memory - 0x18DD90,
0x2BA650, 0x2BB4A0 - is not caught: it compiles to slt / sltu with a register):

- C with a pragma (all solved above): Field 0x18CCD0, 0x190350; Stage 0x193AB0; StgAmbient
  0x21E350; ObjAction 0x2BA400.
- Asm in C units - write their guarded loops with an enum counter: sc_ctrl 0x187F60; Field
  0x18CF00, 0x18DE30, 0x18E410 (parked, above); tu_00196E60 0x197070; StgAmbient 0x21FE00 (2
  guards), 0x220860 (solved); tu_00236970 0x2374F0 (3 guards), 0x238780; StateShop 0x2DEA60
  (2 guards, parked, above); tu_00304880 0x304AB0.
- Units not yet in C: tu_00103060_pad_multitap 0x104050, 0x104110; tu_00190C90 0x190C90;
  tu_001A1EB0 0x1A3C40, 0x1A3FA0; tu_00204B00 0x205000; tu_0021DBE0 0x21DBE0; tu_002595C0
  0x2595C0; tu_00302200 0x302500, 0x3025D0, 0x3037D0; tu_00305AE0 0x3065E0; tu_00309000
  0x309110; tu_0030BFF0 0x30BFF0; tu_0034D1E0 0x350B30; tu_00352ED0 0x353CC0 (2 guards).
  0x30BFF0 is matched already in a minimal file (`m11.c`; `int i` 60%):
  ```c
  typedef enum { E0 } En;
  int func_0030BFF0(int p, int x) { En i; for (i = 0; i < 16; i++) if (x == D_004DEAB0.t[p][i]) break; return i; }
  ```
  with `D_004DEAB0` seen as `struct { u8 pad[0x2E1C]; u8 t[4][18]; }` (use the unit's own view
  of the GameState there).

Parked files using a loop pragma (`grep -l "pragma opt_" nonmatching`): DistantView 0x23ADC0,
Field 0x18D840, 0x18E410, StateShop 0x2DEA60, StgAmbient 0x220860 - all covered above.

## For the next review

- Over budget: ~50 study runs instead of ~30 (the rule needed ~12 od.sh files and a pragma
  subset sweep before the enum counter showed up; step 2 then had 11 members), plus 25 check
  runs of the final files.
- Naming: one enum type per unit for its counters (AmbSlot, FldJ, StgSlot, OaIdx; ShopId /
  ShopRow in the parked StateShop file). Whether the original used enum counters cannot be
  told; the guide should say "an enum-typed counter" and leave the names to the units. The enum
  goes with the unit's types (a header only if more than one unit needs it).
- The guard scanner could go into `tools/` (a harness agent may not add it): it would let a
  real-build agent see at once which loops of a new unit need (A).
- Batch 91 (apply) should re-run each fix file's check against src after deleting the pragma
  lines; StgAmbient's line numbers are batch 89's working copy and may move.

## Appendix: scratch_loop/guards.py (constant-init guard scanner)

Reads the ELF (no game data in the script); `tools/dk.sh python3 scratch_loop/guards.py
[--unit NAME]`, ~10 s.

```python
"""Find constant-init loop guards in the game's MWCC functions.
usage: tools/dk.sh python3 scratch_loop/guards.py [--unit NAME]
A guard = `daddu rX, zero, zero` / `addiu rX, zero, K` followed (rX not redefined) by
`slti/sltiu at, rX, imm` and a `beqz at` forward branch. Prints one line per function:
address, unit, C / asm / pragma state, guard count, and the guard addresses."""
import csv, re, struct, sys, os, glob
import rabbitizer

ELF = 'disc/SLUS_214.62'
d = open(ELF, 'rb').read()
phoff, = struct.unpack_from('<I', d, 0x1C)
phnum, = struct.unpack_from('<H', d, 0x2C)
segs = []
for i in range(phnum):
    t, off, va, pa, fsz, msz, fl, al = struct.unpack_from('<8I', d, phoff + 32 * i)
    if t == 1 and fsz:
        segs.append((va, off, fsz))

def word(va):
    for sva, off, fsz in segs:
        if sva <= va < sva + fsz:
            return struct.unpack_from('<I', d, off + va - sva)[0]
    return None

# C state per function from src/*.c
state = {}
for f in glob.glob('src/*.c'):
    txt = open(f).read()
    for m in re.finditer(r'INCLUDE_ASM\("[^"]+",\s*(func_[0-9A-F]+)\)', txt):
        state[m.group(1).upper()] = 'asm'
    prag = False
    for line in txt.split('\n'):
        if line.startswith('#pragma push'):
            prag = True
        elif line.startswith('#pragma pop'):
            prag = False
        m = re.match(r'^[A-Za-z].*\b(func_[0-9A-F]{8})\s*\(', line)
        if m and not line.rstrip().endswith(';'):
            state[m.group(1).upper()] = 'C+pragma' if prag else 'C'

unit = None
if '--unit' in sys.argv:
    unit = sys.argv[sys.argv.index('--unit') + 1]

def btarget(ix):
    s = ix.disassemble()
    m = re.search(r'\. \+ 4 \+ \((-?0x[0-9A-Fa-f]+) << 2\)', s)
    if not m:
        return None
    return ix.vram + 4 + (int(m.group(1), 16) << 2)

def real_guard(ins, k, j, jj):
    """the compare is not inside a loop that starts at / after the init, and some backward
    branch after the guard jumps to a head between the guard and the guard's target"""
    a0 = ins[k].vram; aj = ins[j].vram; t = btarget(ins[jj])
    if t is None:
        return False
    back_ok = False
    for ix in ins:
        bt = btarget(ix)
        if bt is None or bt > ix.vram:
            continue
        if a0 <= bt <= aj:
            return False            # the compare is a loop head test
        if ins[jj].vram < bt < t and ix.vram < t:
            back_ok = True
    return back_ok

rows = list(csv.DictReader(open('config/functions.csv')))
total = 0
for r in rows:
    if r['class'] != 'mwcc':
        continue
    if unit and r['tu_name'] != unit:
        continue
    a = int(r['addr'], 16); n = int(r['size'], 16) // 4
    ins = []
    for k in range(n):
        w = word(a + 4 * k)
        ins.append(rabbitizer.Instruction(w, vram=a + 4 * k))
    guards = []
    for k, ix in enumerate(ins):
        s = ix.disassemble()
        m = re.match(r'(daddu|addiu)\s+\$(\w+),\s*\$zero,\s*(\$zero|[-0x0-9A-Fa-f]+)$', s)
        if not m:
            continue
        r_ = m.group(2)
        for j in range(k + 1, min(k + 12, n)):
            s2 = ins[j].disassemble()
            m2 = re.match(r'(slti|sltiu)\s+\$at,\s*\$' + r_ + r',\s*(\S+)$', s2)
            if m2:
                for jj in range(j + 1, min(j + 8, n)):
                    s3 = ins[jj].disassemble()
                    if re.match(r'(beqz\s+\$at|beq\s+\$at,\s*\$zero)', s3) and real_guard(ins, k, j, jj):
                        guards.append('%X' % ins[k].vram)
                        break
                break
            # redefinition of r_
            if re.match(r'\w+\s+\$' + r_ + r',', s2) and not s2.startswith(('sw', 'sb', 'sh', 'sd', 'sq', 'swc1', 'beq', 'bne', 'blez', 'bgtz', 'bltz', 'bgez')):
                break
    if guards:
        total += 1
        nm = 'FUNC_%08X' % a
        print('%08X %-18s %-9s %3d  %s' % (a, r['tu_name'], state.get(nm, '-'), len(guards), ' '.join(guards)))
print('functions with a constant-init guard:', total)
```
