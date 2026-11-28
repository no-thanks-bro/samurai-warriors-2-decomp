# Batch 68 — study: the `.data` template double copy (harness-only)

**Summary.** The vector form of the class is **solved**: the local is a *union* of an `f32[4]`
array (first) and two 4-float structs, copied from its `.data` template declared as an extern of
that union. MWCC copies a union member by member, in declaration order: the array as one
`lq/sq`, each struct element-wise with `lwc1/swc1` — exactly the original's "block copy + two
element copies into the same slot". **5 functions match** with fix files in `staging/fixes/`
(4 of the 5 parked members + 1 never attempted): effect 0x1D3110, 0x1D3230; cmnparts
0x1B0250, 0x1B0B10; tu_00151020 0x1589F0. The **4 × 4 matrix** member (ScenePreBattle
0x2D48F0) is **not** solved: two of its three copies are reproduced (72.7%, was 49.0%), the
third is not. None of the fix files needs a data range (externs, no `.data` from C).
Harness runs: about 38 (planned ~25: the extra runs turned 0x1589F0 from 97.2% into a match and
narrowed the matrix case).

## The rule (what produces each copy form)

Measured with `scratch_tmpl/cp2.py` (stack-store summary of the compiled object; see "Scratch
tools" below). "Named object" = a variable or extern written by name, not through a pointer.

| C | code |
| --- | --- |
| `QVec v = T;` / `QVec v = {..};` (struct of scalars, aligned or not) | element-wise `lwc1/swc1` once (every load its own `lui`) |
| struct holding an array, 16-aligned (`struct { f32 v[4]; } aligned(16)`) or a 16-aligned array | `lq/sq` once |
| **union** copied from a named object | **each member in declaration order**: array member → `lq/sq`, struct member → element-wise. Equal loads are shared (one `lwc1`, two `swc1`); a later block copy of the same bytes only re-stores the register (`sq a2` again) |
| `union { f32 a[4]; QVec q; V4u s; }` | `lq/sq` + **two** element copies (the class) |
| `union { f32 a[4]; QVec q; }` (also struct-in-union, `int i[4]` / `u64 d[2]` extra arrays) | `lq/sq` + one element copy (extra array members add nothing) |
| union with a struct member **before** the array (`{QVec q; f32 a[4]; ...}`) | that struct's element stores are dropped (killed by the following `sq`) |
| either side through a pointer: `*(U *)&T`, `*pm = T`, `*(F16 *)&m = ...` | block copy only, or nothing at all (no per-member copies) |
| an initialiser `U v = {{...}};` | the same code as `U v = T_extern;`, but the template goes into the C object's `.data` |
| an unmodified local copied from an unmodified object (`I64 m = *(I64 *)&T; f(&m);`) | the copy can vanish (MWCC passes the source) |
| by-value inline parameter / struct return | extra element / block copies into **new** slots (never the original's form) |

Warning found on the way: a `static inline` function with an initialised aggregate local emits
its template into `.data` **even when the inline is never called** (`@545` / `@551` in every
object of `scratch_tmpl/k1`). In the real build that is unwanted `.data` — never leave such an
inline in a unit; use an extern template.

### Idiom for guide §6 (ready to paste; replaces the §7 "Unsolved (park on sight, batch 15)" line)

- *Template double copy* (`lq/sq` of a `.data` template AND one or two `lwc1/swc1` copies of
  every word into the same stack slot, then maybe field stores): the local is a union, copied
  from the template as an extern of the same union type. MWCC copies a union member by member:
  array → `lq/sq`, struct of floats → element-wise. Two element copies:
  `typedef struct { f32 x, y, z, w; } XxV4u; typedef union { f32 a[4]; QVec q; XxV4u s; } XxVU;`
  `extern XxVU D_00368D70; ... XxVU v = D_00368D70;` (one element copy: `union { f32 a[4]; QVec q; }`).
  Fields through `v.q.x`; pass `&v` / `&v.q`. A cast (`*(XxVU *)&D_x`) gives the `lq/sq` only; an
  initialiser gives the same code but emits the template into `.data`. Matched: effect 0x1D3110,
  0x1D3230, cmnparts 0x1B0250, 0x1B0B10, tu_00151020 0x1589F0 (batch 68).
- §7 keeps only: *4 × 4 matrix template copied three times, the third copy with fresh loads*
  (ScenePreBattle 0x2D48F0) — unsolved, see batch 68 notes.

## Per function

| addr | size | unit | runs | result | what made it match |
| --- | --- | --- | --- | --- | --- |
| 0x1D3110 | 0xD0 | effect | 5 | MATCH | `FxVU` (3-member union) extern template; packet tail in the post-increment form of the matched sibling 0x1D2FD0 (`q = (Vec *)p; vu0CopyVector(q++, &v); p = (u32 *)q;`) |
| 0x1D3230 | 0xD0 | effect | 1 | MATCH | same code as 0x1D3110 (template D_00368D80, microcode D_0035CD00); never attempted before |
| 0x1B0250 | 0x170 | cmnparts | 3 | MATCH | `CpVU` extern template (needs the unit's extern retyped, below); rest = batch-50 draft |
| 0x1B0B10 | 0x160 | cmnparts | 2 | MATCH | `CpVU`; `int n = D_00361E98[0] * D_00361E9A[0]; u64 t = D_00361E78[0];` first, then `if (t == -1) .. else if (n != 0) ..` (form of the parked sibling 0x1B0150); `t == -1 \|\| n != 0` = 4 bad |
| 0x1589F0 | 0x350 | tu_00151020 | 4 | MATCH | `TuVU3` for both v and w (externs D_00362E50 / D_00362E60); the record pointer through the unit's own inline `fx(FXT, a1 + k)` (`&FXT[a1 + k]` 4 bad: folds the + 0x10 after the multiply) |
| 0x2D48F0 | 0x3F0 | ScenePreBattle | ~12 (mostly small type probes) | 72.7% (82 bad), was 49.0% | see below |

Fix files (each the whole function as a `--variants` file; the header holds the exact check
command and its MATCH line):

- `staging/fixes/effect__func_001D3110.c`, `staging/fixes/effect__func_001D3230.c`
  — `tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants staging/fixes/effect__func_001D3110.c`
  → `extern_tmpl MATCH 0 bad comp 51 100.0%`; same for `..._001D3230.c` → `MATCH 0 bad comp 51`.
- `staging/fixes/tu_00151020__func_001589F0.c`
  — `tools/dk.sh python3 tools/mwcc_try.py src/tu_00151020.c --variants staging/fixes/tu_00151020__func_001589F0.c`
  → `extern_tmpl MATCH 0 bad comp 212 100.0%`.
- `staging/fixes/cmnparts__func_001B0250.c`, `staging/fixes/cmnparts__func_001B0B10.c` — need the
  declaration change below first; checked against `scratch_tmpl/cmnparts_u.c` = `src/cmnparts.c`
  with exactly that change (`diff` shows only lines 92 / 98):
  `tools/dk.sh python3 tools/mwcc_try.py scratch_tmpl/cmnparts_u.c --variants staging/fixes/cmnparts__func_001B0250.c`
  → `extern_tmpl MATCH 0 bad comp 89 100.0%`; `..._001B0B10.c` → `MATCH 0 bad comp 86 100.0%`.
  After the change in the real unit the same command runs on `src/cmnparts.c`.

## How to apply (queue item 69, part 2)

All five use externs, so **no data range** is needed and nothing new goes into `.data`. Splat
keeps a data label that only C code uses (precedent: D_0036D490, used only by the C function
ScenePreBattle 0x2D6170, is still a `dlabel` in `asm/data/data_0036CB20.data.s`), so the five
template labels should keep linking; if `ninja` says `undefined reference to D_...`, add the
label to `config/symbol_addrs.txt`.

- **effect.c**: paste both functions over their `INCLUDE_ASM` lines; the typedefs `FxV4u` /
  `FxVU` once, above 0x1D3110 (the 0x1D3230 file repeats them only so it can be checked alone);
  `extern FxVU D_00368D70;`, `extern FxVU D_00368D80;`, `extern u8 D_0035CD00[];` (next to
  `extern u8 D_0035BFD0[];`). No other declaration of these symbols exists. Delete
  `nonmatching/effect/func_001D3110.c`.
- **cmnparts.c**: replace `extern QVec D_00363610;` by the `CpV4u` / `CpVU` typedefs +
  `extern CpVU D_00363610;`, and `extern QVec D_00363660;` by `extern CpVU D_00363660;` (both have
  one user each and no other declaration). Paste both functions. Delete
  `nonmatching/cmnparts/func_001B0250.c` and `func_001B0B10.c`. 0x1B0250 calls the parked
  0x1B0150 (asm) through its `cmnparts.h` prototype — fine.
- **tu_00151020.c**: paste the fix file's text (typedefs `TuV4u` / `TuVU3`, the two externs, the
  inlines `cid` / `cid_2C` / `cid_2D` — none exists in the unit or `include/`) over the
  `INCLUDE_ASM` line (line ~1884, after `Rec48` / `FXT` / `fx`). Delete
  `nonmatching/tu_00151020/func_001589F0.c`. The old note "needs a .data range 0x362E50-0x362E70"
  no longer applies (externs).
- Name check done: `FxV4u FxVU CpV4u CpVU TuV4u TuVU3 cid cid_2C cid_2D` are not used in
  `include/`, `src/` or `staging/`.

## Not solved: ScenePreBattle 0x2D48F0 (the matrix)

The original copies D_0036D450 (4 × 4 floats, rows {1,0,0,0} {0,1,0,0} {0,0,1,0} {1,1,1,1}) to
sp+0x50 as: (1) 4 × `lq/sq`; (2) `sq` of row 0 again + `lwc1/swc1` of rows 1-3 (12 words);
(3) `lwc1/swc1` of all 16 words **with fresh loads** (no load shared with (2), one or two FPRs).

- (1) + (2) exactly: `typedef struct { f32 r0[4]; QVec r1, r2, r3; } PbH3;
  typedef union { f32 m[4][4]; PbH3 h; } aligned(16) PbMU2;` (union rule: array, then a struct
  whose array member re-stores row 0 and whose QVec members copy rows 1-3 element-wise).
- (3) not found. A third struct member (16 floats, 4 QVecs, 4 unaligned structs, nested union)
  gives the 16 stores but **shares the loads** with (2) and interleaves them; an array member (any
  size / alignment / element type) gives `lq/sq` again; int members give `lw/sw`; a second copy
  through a cast or a second local is dropped by MWCC; a by-value / pointer copy gives block
  copies. Not tried: an asm/volatile barrier between the copies, 4-aligned word copies through
  pointers into the same slot.
- Best form (72.7%, 82 bad, comp 201 / orig 249): the PbMU2 local declared **last**
  (`int t; PbMat a[6]; PbMat b[6]; PbMU2 m = {...};` puts m at 0x50, b at 0x90, a at 0x210 like
  the original; t lands at 0x39C instead of 0x398), the loops copy `a[i] = *(PbMat *)&m;`. Left:
  copy (3) (48 instructions), the row-3 copies `a[i].v[3] = pos[i]` (original: 4 × `lwc1/swc1`
  through **one** FPR = a word copy of a 4-aligned array struct; `PbV4u` (scalars) gives 4 FPRs,
  `QVec` gives `lq/sq` — next try `struct { f32 v[4]; }` through pointers), and t's slot.
  Re-run: put the block below in a variants file after a `//== best` line, then
  `tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants <file>` → `diff 82 bad comp 201 72.7%`
  (the initialiser emits a `.data` template; for a real fix the local would become an extern of
  the union type, as in the other five). The real-build agent may replace the body of
  `nonmatching/ScenePreBattle/func_002D48F0.c` with it (49.0% → 72.7%).

```c
//@ func_002D48F0 0x2d48f0
typedef struct { f32 x, y, z, w; } PbV4u;
typedef struct { f32 r0[4]; QVec r1, r2, r3; } PbH3;
typedef union { f32 m[4][4]; PbH3 h; } __attribute__((aligned(16))) PbMU2;
void func_002D48F0(int unused, PbSide *s)
{
    int t;
    PbMat a[6];
    PbMat b[6];
    PbMU2 m = {{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}}};
    int i;
    func_00205D80();
    for (i = 0; i < s->n1B8; i++) {
        a[i] = *(PbMat *)&m;
        *(PbV4u *)&a[i].v[3] = ((PbV4u *)s)[i];
    }
    for (i = 0; i < s->n1B9; i++) {
        b[i] = *(PbMat *)&m;
        *(PbV4u *)&b[i].v[3] = ((PbV4u *)s)[12 + i];
    }
    /* the two marker loops and func_00205DC0() exactly as in the parked file */
}
```
- Related: **ScenePreBattle 0x2D3850 and tu_002BBF00 0x2C04C0** copy their 4 × 4 templates
  (D_0036D410, D_0036CE50) in the shared-load shape that `union { f32 m[4][4]; PbH3 h;
  struct-of-16-floats s; }` produces (block, `sq` row 0, rows 1-3 stored twice from one
  register each, then row 0) — likely matchable with that type. Not attempted.

## Other members found (scan over `asm/`, `scratch_tmpl/scan.py` / `scan2.py`)

Functions that load one `.data` template with both `lq` and `lwc1`:
- C units (asm functions): ScenePreBattle 0x2D3850, 0x2D48F0; cmnparts 0x1B0250, 0x1B0B10 (fixed);
  effect 0x1D3110, 0x1D3230 (fixed); tu_00147B30 0x14EAC0 (one vector, `lq/sq` + doubled element
  copy: the 3-member union shape); tu_00151020 0x1589F0 (fixed); tu_001E2F60 0x1E3580 (vectors,
  `lq/sq` + doubled element copies: the same shape); tu_002BBF00 0x2C04C0 (matrix, shared shape).
  tu_0023C8C0 0x23C9A0 is a false hit (D_005F3E40 is `.bss`, not a template).
- asm-only units: StgAmbient 0x21EB30, tu_00208EC0 0x2096E0, tu_00221B50 0x221C40,
  tu_00257480 0x257650, tu_0034B300 0x34B680 (4 rows), tu_00352ED0 0x353990.

Not members (checked, named by `grep -ril template nonmatching`): PartsSugo6 0x29B0B0 (8-byte
`.sdata` templates, partial loads — a different residual); ScenePreBattle 0x2D6CB0 (its template
copies are already exact, 3 bad in one temp register); effect 0x1D3350 (no template at all; same
packet family as 0x1D3110 but different code, so the old "same residual expected" note is wrong).

## For the next review

- Queue item 69 part 2 can apply all five fix files (method above). The guide §7 "Unsolved (park
  on sight, batch 15)" line should be replaced by the §6 idiom; "park on sight" stays only for the
  three-copy matrix shape of 0x2D48F0.
- Cheap follow-ups with the same type: tu_001E2F60 0x1E3580 and tu_00147B30 0x14EAC0 (the
  3-member vector shape, their units are C; plus the 6 asm-unit hits once those units become C); ScenePreBattle 0x2D3850 and tu_002BBF00 0x2C04C0 (matrix, shared
  shape — try `union { f32 m[4][4]; PbH3 h; PbF16 s; }`). The game's own vector/matrix types are
  probably exactly these unions (an `f32[4]` plus `x, y, z, w` and a second 4-float view; a
  `[4][4]` array plus row / element views): a unit that has them may want one shared header
  type later.
- Harness-runs budget: ~38 used against ~25 planned.

## Scratch tools (git-ignored `scratch_tmpl/`, described here so they can be rewritten)

- `peek.py ADDR NWORDS ...` — print words of the game ELF as hex + float (template contents).
- `cp2.py DIR FUNC [names]` — for every `DIR/v*/` object kept by `mwcc_try.py --keep DIR`, one
  line per variant: the stores to sp (`q`=sq, `f`=swc1, `w`=sw, `d`=sd + offset) and the template
  loads (`Q`=lq, `L`=lwc1) in order — shows the copy form of a dozen type probes in one run
  (`mips-linux-gnu-objdump -d -m mips:5900` in the container). Worth a real tool if more copy-form
  studies come.
- `dis.sh DIR FUNC` — the whole compiled function of each kept variant.
- `scan.py` / `scan2.py` — the member scan above (`asm/nonmatchings/*/*.s`, and `asm/*.s` split
  at `glabel`).
- Probe pattern: a 4-line base file (`#include`s + the function's `INCLUDE_ASM` line) and a
  variants file whose versions differ only in the local's type — the harness score is meaningless
  there, the kept objects are what count.
