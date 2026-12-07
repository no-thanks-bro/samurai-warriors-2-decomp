# Batch 108 — study: the 4 × 4 matrix template copy (harness-only)

**Summary.** The matrix shape is **solved**, and with it the whole "template double copy" class
has one explanation. The copy is MWCC's member-by-member union copy (batch 68's rule) plus an
alignment rule found here: MWCC treats every local and extern of 16 bytes or more as
16-aligned whatever its type, a member at offset 0 inherits that, and an array (or a struct
holding only an array) at offset 16 / 32 / 48 of a 4-aligned struct is copied **word by word**
(`lwc1/swc1`, each with its own `lui`). Those word-copy loads are never shared with element
loads, and that gives the "fresh loads" batch 68 could not get. Two matrix types cover all four
matrix members. **ScenePreBattle 0x2D48F0 MATCHES** (fix file, 2 harness runs; was 72.7% / 49.8%
parked). For the other three members (no parked file) only the form is given, checked by
miniatures that reproduce the original copy: ScenePreBattle 0x2D3850's copy 1 instruction for
instruction with every register, its copy 2 with the same instructions and FPRs (the first half
in another issue order); tu_002BBF00 0x2C04C0 (0x2D3850's twin) and tu_0034B300 0x34B680 have
the same sequence. The scan finds no other matrix member. Five of the queue's "members" are
vector copies (StgAmbient 0x21EB30 is one,
not a matrix): three are batch 68's pairwise vector shape, two (0x21EB30, tu_00221B50 0x221C40)
are a grouped variant with a candidate form, not proven. Budget: 7 harness runs, 19 `tools/od.sh`
compiles.

## The rule

What each union member produces, for a local `U m = T;` (T an extern of the same type; also for
`m2 = m;` between two locals). Members are copied in declaration order (batch 68):

| member | copy |
| --- | --- |
| an array at offset 0 (`f32 m[4][4]`, `f32 v[4]`), or the first sub-member at offset 0 of a struct member | `lq/sq` (the object counts as 16-aligned, even when its type is not; no `aligned(16)` needed). A later block copy of the same bytes only stores the register again (`sq a2` again) |
| an array or array-only struct (`struct { f32 v[4]; }`) at offset 16 / 32 / 48 inside a struct member, type alignment 4 | **word copy**: `lui; lwc1; swc1` per word, fresh loads that are never CSE'd with element loads |
| a struct of scalars (`struct { f32 x, y, z, w; }`, 16 floats, ...) | element copy `lwc1/swc1`; equal loads are shared with other *element* copies (one load, n stores) |
| an array or array-only struct that covers the whole union (`struct { f32 v[16]; }`, `PbRow r[4]`) | `sq` of the block registers again, no word copy |

One context effect to know: when `&m` goes straight into the only following statement, a call
(`U m = T; f(&m);` or `f(&m, k);`), the **last** element view also came out as `sq` re-stores of
the block registers (p17 `n1`, `n3`; p4 `fC`); with anything in between (another call, a second
use) it is element-copied (`n2`, `n4`). The real members all have code between the copy and the
first use.

Probes behind it (`scratch_mtx/p4.c` .. `p10.c`, kept objects in `scratch_od/`):
`{f32 m[4][4]; struct{f32 r0[4]; QVec r1,r2,r3;} h; V16 s;}` (batch 68's PbH3 plus a view) shares
the loads (every word stored twice); with `struct { f32 v[4]; }` rows instead of QVec rows the
16-word view gets fresh loads (`h1`, the 0x2D48F0 copy). A local and an extern of a 4-aligned
union `{ f32 v[4]; V4u a; V4u b; }` copy their array with `lq/sq` (`mc`, `va`). The matrix types
compile the same with and without `__attribute__((aligned(16)))` (`ma`, `mb`). Things that do
**not** give fresh loads: an extra array member between the element members (p1 `U3`: the
following view is stored from the shared registers); element copies through pointers in an
inline or as a second statement (p2 `q2`, `q4`, `q6`: shared); an empty `asm volatile` or a
label between two statements (p3 `r6`, `r7`: the same code as `r8` without them); loops
(p3 `r1`-`r3`: they stay loops or vanish).

## The forms (ready for guide §6; they replace the "Park on sight only the three-copy 4 x 4 matrix" sentence of §7 and the "Still unsolved" sentence of §6 "Template double copy")

**Shape A** (ScenePreBattle 0x2D48F0): row 0 two `sq`; rows 1-3 one `sq` + one word copy;
then all 16 words once more, element-wise, fresh loads, in row order (`Q0 Q1 q0 Q2 q1 Q3 q2 L4 q3
q0 L5 s4 ... Lf se L0 sf L1 s0 ... Lf se`):

```c
typedef struct { f32 v[4]; } PbRow;                 /* a row as a 4-aligned array: word copy */
typedef struct { f32 x, y, z, w; } PbV4u;           /* a row as scalars: element copy */
typedef union {
    f32 m[4][4];
    struct { PbRow r0, r1, r2, r3; } r;
    struct { PbV4u x, y, z, w; } v;
} PbMU;
extern PbMU D_0036D450;   ...   PbMU m = D_0036D450;
```
(Same code: rows `{ f32 r0[4]; PbRow r1, r2, r3; }`, or one 16-float struct instead of `v`.)

**Shape B** (ScenePreBattle 0x2D3850, tu_002BBF00 0x2C04C0, tu_0034B300 0x34B680): row 0 two
`sq` + three `swc1`; rows 1-3 one `sq` + four `swc1` = one word copy with its own loads + three
element stores of one shared load; the third element store of every word is scheduled after
everything else. The rows are a 4-aligned **vector union**:

```c
typedef struct { f32 x, y, z, w; } XxV4u;
typedef union { f32 v[4]; XxV4u a; XxV4u b; } XxVec;            /* 4-aligned, no attribute */
typedef union {
    f32 m[4][4];
    struct { XxVec r0, r1, r2, r3; } r;   /* r0: sq + 2 element copies; r1-r3: word copy + 2 */
    struct { XxV4u x, y, z, w; } e;       /* (or 16 floats): the third element copy */
} XxMat;
extern XxMat D_0036D410;   ...   XxMat m = D_0036D410;
```
A local-to-local copy `m2 = m;` gives the same shape (0x2D3850 copies 2-4).

**Row stores.** The original's strictly serial `lwc1 f0; swc1 f0` per word (0x2D48F0's loops,
0x2D3850 copy 3) are **four scalar assignments**: `a[i].v[3].x = ((PbMat *)s)->v[i].x; ...y, z,
w;`. A struct assignment of the row (`PbV4u` or `PbRow`), a 4-step loop or a source pointer
local issue the four loads first (92.8% on 0x2D48F0). In 0x2D3850's copy 2 the row-3 override from the position `pos` is also four
scalar stores (`m2.e.w.x = pos.x; ...`); `m2.e.w = *(XxV4u *)&pos` moves the last stores.

**The vector shape is the same type.** `XxVec` as a vector local copied from its template gives
batch 68's vector shape exactly (`lq/sq`, then two element copies with pairwise stores: miniature
`mc` = tu_00208EC0 0x2096E0 token for token, registers included). On real code: `src/effect.c` with
`typedef union { f32 a[4]; FxV4u q; FxV4u s; } FxVU;` (no `Vec` member, no alignment) still
matches 152 of 152 functions (`scratch_mtx/effect_u.c`, `mwcc_try.py --data`). So the game's
vector type is probably one plain union `{ f32 v[4]; struct a; struct b; }`, and the 0x2D3850
matrix is built from it; batch 68's QVec-based spelling is equivalent and need not be changed.

## Per function / fix files

| addr | size | unit | runs | result | what made it match |
| --- | --- | --- | --- | --- | --- |
| 0x2D48F0 | 0x3F0 | ScenePreBattle | 2 (+1 baseline) | MATCH | shape A (`PbMU`, extern template); row 3 in both loops as four scalar assignments; batch 68's declaration order (`PbPt t; PbMat a[6]; PbMat b[6]; PbMU m = D_0036D450; int i;`) and `a[i] = *(PbMat *)&m;` kept |

Fix file: `staging/fixes/ScenePreBattle__func_002D48F0.c`. It needs one change in the unit:
delete the line `extern int D_0036D450[];` of `src/ScenePreBattle.c` (this function is its only
user: `tools/refs.py D_0036D450`); the fix file's head declares the template as an extern of
`PbMU` (no `.data` from C, no data range). Checked (the unit copies are `src/ScenePreBattle.c`
with only that line deleted, from HEAD with `-I scratch_mtx/inc` and from the live working tree
with the live `include/`):

```
tools/dk.sh python3 tools/mwcc_try.py scratch_mtx/sp_live.c --variants staging/fixes/ScenePreBattle__func_002D48F0.c
  best MATCH    0 bad  comp 249  100.0%
```
and after `tools/apply_variant.py` into that copy, `mwcc_try.py --data` on it: 45/45 match,
`data OK`. In the real unit the same command runs on `src/ScenePreBattle.c` once the line is
deleted. If `ninja` reports `undefined reference to D_0036D450` (a data label only C uses), add
it to `config/symbol_addrs.txt` (batch 68 precedent). Names `PbRow`, `PbV4u`, `PbMU` are not used
in `include/`, `src/` or `staging/`. The parked file `nonmatching/ScenePreBattle/func_002D48F0.c`
is deleted when the fix is applied.

## Members (step 3 scan)

`scratch_mtx/scan.py` (every function still in asm whose `.data` template is loaded with `lq`
and `lwc1`, with the copy counts) finds 10 template copies; `scratch_mtx/scan2.py` (a block
re-store `sq $r, off` twice within 20 instructions, any source) finds no other matrix copy (its
other hits are repeated `vu0CopyVector` to one pointer). tu_00257480 0x257650 of batch 68's list
is C now.

| function | size | unit | template | shape | status |
| --- | --- | --- | --- | --- | --- |
| ScenePreBattle 0x2D48F0 | 0x3F0 | C | D_0036D450 | matrix A | MATCH (fix file) |
| ScenePreBattle 0x2D3850 | 0x10A0 | C | D_0036D410 | matrix B, 4 copies (template → sp+0x190, then 0x190 → 0x210 three times, each with row 3 replaced) | form only. Copy 1 = miniature `ka` / `kc` (`scratch_mtx/p8.c`) token for token with every register (f15..f0, a3..a0). Copy 2 = `kx` (`p11.c`, the first loop's body with the vu0 calls): the same 105 loads / stores with the same FPRs; the second half (from row 2 on) in the same order, the first half issued in another order with two block registers swapped (a0 / a1) — the original recomputes the unit pointer after the call, the miniature keeps it. Copy 2's row 3 = `pos` (sp+0x180) by four scalar stores; copy 3's row 3 = four serial scalar stores from offset 0x40 of `D_004FC4AC->f14` (`.bss` D_004FC4AC holds a pointer) |
| tu_002BBF00 0x2C04C0 | 0x10B0 | C | D_0036CE50 | matrix B | form only. Copy 1 is 0x2D3850's sequence (rows in a2/a1/a0/v1; the last store sits in the next call's delay slot); the function looks like 0x2D3850's twin (size 0x10B0 vs 0x10A0) |
| tu_0034B300 0x34B680 | 0x4B0 | asm only | D_0036FCC0 | matrix B | form only; its copy is miniature `k2` / `k5` (`p7.c`, a call after the copy) token for token (the last store in the call's delay slot) |
| StgAmbient 0x21EB30 | 0xA20 | C | D_00369B90 | vector, grouped stores | lead below (it is **not** a matrix member; the backlog calls it "the matrix-template trap") |
| tu_00221B50 0x221C40 | 0x670 | asm only | D_00369F50 | vector, grouped stores | lead below |
| tu_00208EC0 0x2096E0 | 0x230 | asm only | D_00369150 | vector, pairwise | batch 68's union / `XxVec` (miniature `mc` exact) |
| tu_00147B30 0x14EAC0 | 0x9D0 | C | D_00362D70 | vector, pairwise | batch 68's union |
| tu_00352ED0 0x353990 | 0x330 | asm only | D_0036FFE0, D_0036FFF0 | two vectors, pairwise | batch 68's union (two locals) |
| tu_001E2F60 0x1E3580 | 0x270 | C | D_00369060 / 70 / 80 | three vectors | copies already exact (batch 69), parked for other reasons |

## Not solved: the grouped vector copy (StgAmbient 0x21EB30, tu_00221B50 0x221C40)

Original: `L0:f3 Q0 q0 L1:f2 L2:f1 s0 L3:f0 s1 s2 s3 s0 s1 s2 s3` — four FPRs, the second element
copy's stores grouped after the first's (batch 68's union gives pairwise `s0 s0 s1 s1` with
f0 / f2 / f1 / f0). Candidate: a struct member **before** the array, then two struct views,
`typedef union { XxV4u a; f32 v[4]; XxV4u b; XxV4u c; } T;` (or `QVec q;` first): its first
member's stores are killed by the `sq`, its loads come first and are shared — the instructions,
the grouping and f3..f0 come out right (`scratch_mtx/p14.c` `x1` / `x5`, `p15.c`), but in my
miniatures all four `lwc1` issue before the `lq` (original: L0, lq, L1, L2, L3). A scalar first
(`{ f32 x; f32 v[4]; XxV4u b; XxV4u c; }`, `p16.c` `z1`) gives the original's load order but
pairwise stores; so do `{ f32 x; f32 v[4]; XxV4u b; QVec c; }`, a QVec `b`, a wrapped or
union-nested `b`, a float between the views (`p18.c`). Only a struct-sized first member gives
the grouping. The real context of 0x21EB30 decides the load order; try `x1` / `x5` there first
(item 109), with the scalar-first form as the fallback.

## For the next review

- Item 109 step 1: apply the fix file (delete the `extern int D_0036D450[];` line first), paste
  the forms above into guide §6 next to batch 68's vector form, and drop "Park on sight" from §7
  (and the "Only the three-copy 4 × 4 matrix shape is still unsolved" sentence of
  `docs/agent_brief.md` §5, which only the main session edits).
- Item 109 step 2 can go ahead: 0x2D3850 has its type (shape B) and the copy-2 row-3 spelling.
  0x2C04C0 (tu_002BBF00) is its twin: one template for both is likely, the second a stamp.
  StgAmbient 0x21EB30 is a vector member (grouped variant above), not a matrix.
- The alignment rule may matter outside templates: any copy of a 16-byte (or larger) 4-aligned
  struct as a whole object is `lq/sq`, while the same struct as a member at offset 16 / 32 / 48
  is copied word by word with serial `lwc1/swc1` (parked functions with an unexplained
  `lwc1/swc1` row copy or an unexpected `lq/sq` may be this).
- Correct the backlog lines that call StgAmbient 0x21EB30 a matrix-template member.

## Scratch tools (git-ignored `scratch_mtx/`, described so they can be rewritten)

- `sum.py FILE [func ...] [-r]` / `sum.py ASM --base 0xADDR [-r]`: one token line per function of
  an `od.sh` `dis.txt` (or of a `funcasm.py` dump with the template's address): `Qr` / `Lw` = `lq`
  / `lwc1` of template row r / word w, `qr` / `sw` = `sq` / `swc1` to the local (relative to the
  first `sq` of a template register), `:reg` with `-r`, `|` = `jal`. Comparing these lines with
  the original's was the whole method: shapes show at a glance, registers settle it.
- `sum2.py FILE SRC DST POS [FUNC | LO-HI] [-r]`: the same for a stack-to-stack copy (source
  local SRC, destination DST, a vector POS whose loads show as `Pw`).
- `scan.py`: every template copy still in asm with its counts and a shape name
  (vector-1 / vector-2 / matrix-A / matrix-B); `scan2.py`: block re-stores from any source.
- Probe files `p1.c` .. `p18.c` (miniatures for `tools/od.sh`), `v48a.c` / `v48b.c` (the
  0x2D48F0 variants), `sp_u.c` / `sp_live.c` (the unit without the `int` extern),
  `effect_u.c` (effect.c with the 4-aligned FxVU).
