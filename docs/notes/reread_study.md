# Re-read study (2026-11-28): why the original loads a value again

Scope: the "field / global / stack re-read" residual (batch 39 triage). Harness only (no
`configure.py` / `ninja`), 27 compile runs (3 miniature batches, 24 harness runs). Fix files are
in `staging/fixes/`; scratch inputs and outputs are in `scratch_reread/` (git-ignored).

## Result

| function | was | now | fix file |
|---|---|---|---|
| DistantView 0x23AC90 | 91.9% | **MATCH** (whole unit 5/5, --data clean) | `DistantView__func_0023AC90.c` |
| ObjAction 0x2BA400 | 83.0% | **MATCH** (whole unit 44/44 with the types.h member, --data clean) | `ObjAction__func_002BA400.c` |
| StateConfig 0x1EC600 | 90.1% | **MATCH** (whole unit 31/31 with the block struct, --data clean) | `StateConfig__func_001EC600.c` |
| Field 0x18F370 | 83.3% | **MATCH** (whole unit 40/40, --data clean) | `Field__func_0018F370.c` |
| Field 0x18F0F0 | 93.9% | **MATCH** (same whole-unit run) | `Field__func_0018F0F0.c` |
| tu_00332E20 0x335220 | 91.7% | 94.0%: re-read solved, s0/s2 colouring left | `tu_00332E20__func_00335220.c` |
| sc_ctrl 0x18AC90 | 36.2% | 61.2%: re-read solved, colouring and prologue left | `sc_ctrl__func_0018AC90.c` |
| sc_ctrl 0x18AAF0 | 8.2% | 8.2%: needs the same flag form, but the 0x9EE0 record structure dominates | none |

"Whole unit" means a copy of `src/<Unit>.c` with the fix put in place by the harness's own
`substitute()` (`scratch_reread/apply.py`, `mk_sc2.py`), then `mwcc_try.py COPY --short --data`
over every tagged function. The text is the same as `--variants` compiles. The StateConfig
and ObjAction fix files themselves were also run with their `--variants` command against the
unchanged unit: `fix MATCH 0 bad`.

## 1. What lies between the two reads (the eight sites)

| site | between first read and re-read | class |
|---|---|---|
| 23AC90 `D_004E2DC0` after `stg_cur()` | only loads (D_004E2FA8, D_004E2DC8[]) and a `div` | **two symbols** for one address |
| 2BA400 `D_004E2DC0` after `stg_cur()` | the same | **two symbols** |
| 1EC600 `D_00582A14` for func_001A6CF0 | branches only (no store, no call on the path) | **two symbols** |
| 1EC600 `D_00582A2D` / `D_00582A35` | `sw` of `w->key[i]` (int store, variable index, base s0) | **aliasing: same object** |
| 18AC90 / 18AAF0 `D_004E2F70` per loop pass | back edge; `sw` / `sd` through `d->f1704`, map and buffer pointers | **aliasing: pointer store kills a struct-member global** |
| 18F370 `e->f10` load 1 -> 2 | a branch only | **volatile** (no aliasing cause) |
| 18F370 `e->f10` load 2 -> 3 | `sw 0x10(a2)` through e; load 3 is through a separate pointer f | **aliasing: pointer store kills pointer loads** |
| 335220 `p->f04` twice | nothing (two `lwc1` in a row) | **volatile** on one read |
| 18F0F0 `c[1]` on the stack | `sb` of n[0] / n[1] (another local array) | **aliasing: a load through a pointer to a local** |

None of the re-reads comes from a pragma, and calls were not the cause at any site.

## 2. The aliasing / CSE model of this MWCC (mwcps2 3.0.1b210, project flags)

All verified in miniature (`scratch_reread/m1.c`, `m2.c`, `m2l.c`, `m3.c` with
`scratch_research1/mini.py`) unless marked "real". "1 load" = CSE'd / not killed.

**Globals reached with lui/%lo**

| first read | between the reads | result |
|---|---|---|
| `extern int G[]` (incomplete array) | nothing | 1 load |
| `G[]` | store `*p` with p `int *`, `u8 *`, `u16 *`, `u32 *`, `float *`, `S *` | **1 load**: pointer stores never kill an incomplete array |
| `G[]` | store `H[0]` (other incomplete array), `G4[i]` (other sized array) | 1 load |
| `G[]` | store `G[i]` (same array, variable index) | reload |
| `G[]` | call of an extern, call of a non-inline `static` | reload (calls kill all globals) |
| `G[]` | an inline without stores | 1 load (inlines are transparent) |
| `*G` vs `G[0]` | nothing | 1 load (same symbol + offset) |
| `extern int G4[4]` (sized) | pointer store | reload |
| `extern int G[]; extern int G[4];` (re-declared sized) | pointer store | 1 load: the first, incomplete declaration wins |
| scalar `extern int Gs` / 4-byte struct global | pointer store | reload, but both are **gp-relative** (not usable for lui words) |
| struct global member `gs.g` | store `gs.h` (same object, other constant member) | 1 load |
| `gs.g` | store `gs2.h` (another struct global), `G[0]`, `G[i]` | 1 load |
| `gs.g` | pointer store of any type (`int *`, `u8 *`, `float *`, `GS *`, `S *`) | **reload** |
| `co.b` | store `co.key[i]` (same object, variable index) | **reload** |
| `co.b` | store through `PW *const w = &pw; w->key[i]` | 1 load (counts as a store to pw) |
| `((V *)&gs)->m` vs `gs.h` (same address, same symbol) | nothing | 1 load: CSE is keyed on symbol + offset, not on syntax |
| `D_004DEAB0 + 0x4310` vs `D_004E2DC0` (same address, two symbols) | nothing | **reload** (real: 23AC90, 2BA400, 1EC600) |
| cast view `((T *)&D_004DEAB0)->f` | in plain code | folds to lui/%lo like a member (real: 23AC90) |
| cast view | inside a loop, or with `opt_propagation off` | the whole address goes into a register (`lui; addiu`; `lw 0(reg)`): real 18AC90 51%, 2BA400 85-88%, 1EC600 95% |

**Pointer-based loads (`p->x`, `p[1]`)**

| between the reads | result |
|---|---|
| a store through any pointer, of any type, including `p->y` through the same p | reload (no type- or offset-based disambiguation) |
| a direct store to a named global (array element or struct member) | 1 load |
| a store to an address-taken local array, when p is a parameter | 1 load |
| a load through `u8 *q = c` (c a local array) followed by stores to another local array | reload; the direct `c[1]` is not reloaded (real: 18F0F0) |
| a load through the same pointer after a store through it (`*f |= x; *f & 0x40`) | the stored value is forwarded (1 load) |
| `volatile` read | never CSE'd, keeps its place in the order |

**Loops** (a global tested in the loop, a store through a pointer in the body)

| form | result |
|---|---|
| `G[]` incomplete | load hoisted, loop unswitched |
| sized array / struct member / volatile | `lui` hoisted, `lw` stays in the loop (this is the original's sc_ctrl shape) |
| `G[]` + `#pragma opt_loop_invariants off` | load in the loop, but the `lui` and the constants too (not the original's shape) |
| `G[]` + `opt_propagation off` alone, or `opt_strength_reduction off` alone | still hoisted |

In short, a reload is forced by one of these things between the reads:
- a call;
- any pointer store, which kills loads of struct-global members, scalars, sized arrays and all
  pointer-based loads;
- a variable-index store into the same object;
- for a load through a pointer to a local, any store to an address-taken local.

A reload is not forced by:
- pointer stores against an incomplete `extern T x[]` array;
- direct stores to other named objects, or to other constant members of the same object;
- direct global stores against pointer loads.

Two lexically different accesses are CSE'd exactly when they name the same symbol + offset, so
a second symbol for the same address gives a fresh load. With nothing in between at all, only
`volatile` reloads.

## 3. Recipes

**R1: two symbols for one global** (23AC90, 2BA400, 1EC600 site 1). You see it in the asm as a
fresh `lui; lw %lo(X)` of a global that was already loaded with no store or call in between,
typically right after a header inline (`stg_cur()`). Read it once through the label and once as a
member of its block:
```c
k = stg_cur();                    /* reads D_004E2DC0[0] */
if (D_004E2DC0[0] == 2) ...       /* before: CSE'd */
if (GS_MODE == 2) ...             /* after: #define GS_MODE (((GsMode4310 *)&D_004DEAB0)->mode) */
```
Use the cast view only in plain code. With a loop or with `opt_propagation off`, it must be a
member of the declared struct: `D_004DEAB0.f4310` (2BA400; this needs the member added to
GameState in types.h, see the fix file).

**R2: a global reloaded after pointer stores** (18AC90, 18AAF0, 1EC600 site 2). You see a
lui/%lo global that the original loads again after `sw`/`sb`/`sd` through a register base, or a
global test whose `lw` stays inside the loop while its `lui` is hoisted. The cause is that the
project's `extern T X[];` convention makes the global immune to pointer stores. Make it a
member of a declared struct global: the block it lives in.
```c
if (!(D_004E2F70[0] & 2))         /* before: hoisted, loop unswitched */
if (!(D_004DEAB0.f44C0 & 2))      /* after: GameState member at 0x44C0 */
```
For a store into the same object, the stored-into array and the reloaded bytes must be members
of one struct (1EC600: `extern CfgBlk D_00582950;` holding the PadW at 0x14 and the bytes at
0xDD / 0xE5, with `PadW *const w = &D_00582950.w;`).

**R3: a separate pointer to a field** (18F370). You see `addiu aN, base, off` formed early and a
later `lw 0(aN)` after a store through `base`. Declare `T *f = &e->fld;` inside the block where
it is used. The first use folds into `off(base)`; the use after the store through e reloads.
```c
e->f10 |= X; if (e->f10 & 0x40)   /* before: forwarded */
volatile u32 *f = &e->f10;        /* after, inside `if (e != NULL)`: if (!(*f & X)) { e->f10 |= X; if (*f & 0x40) ... */
```
The volatile is needed only because loads 1 and 2 have nothing between them.

**R4: a local re-read on the stack inside an inline** (18F0F0). You see `lbu x, off(sp)` again
for one element while the inline reuses another element's register. Read that element in the
caller through a pointer to the local array: `u8 *q = c; n[1] = q[1] + ...;`, with `c[0]` direct.

**R5: one field read twice in a row** (335220). Make one read volatile and put it first in the
source, with the other read plain after it:
`t = *(volatile f32 *)&p->f04 + dt; a = 4.0f * p->f04;`. A volatile field (both reads
volatile) gives the wrong order and FPR.

## 4. The "one base symbol" question (StateConfig)

The harness does **not** reject a correct one-base-symbol solution. `compare()` masks
relocated fields and derives each symbol's address as (original %hi/%lo value) minus (compiled
addend). It never compares symbol names with splat's labels. `D_00582950.b2D` gives
0x582A2D - 0xDD = 0x582950 for every member, which is consistent, so the status is MATCH.
- Verified with a stand-in symbol (`fix MATCH 0 bad` against src/StateConfig.c).
- Verified with the real symbol: a copy of the unit with `extern CfgBlk D_00582950;` and
  `(CfgOpt *)&D_00582950` at the 5 old uses gave 31/31 MATCH, --data clean.
- The splat labels D_00582A2D etc. stay valid for the asm that still uses them. Nothing has to
  change in the harness or the symbol list.

What does fail is a cast view `(*(CfgAll *)&D_00582950).b2D`. MWCC compiles the address as a
pointer expression (lui/addiu into a register, loads at 0(reg)). That code is different, and
the misaligned diff then also prints "inconsistent: D_00582950". This is most likely what the
parking agent saw. That is an inference: their exact variant is not recorded.

One unverified caveat: the harness pairs each LO16 with the last HI16 of the same name. Under
one base symbol, two interleaved `lui`s of that symbol with different %hi values (addends across
a 0x8000 boundary) could be paired wrongly. That does not happen here.

## 5. Implications for docs/decomp_guide.md (proposed, not applied)

- §6 "Idioms": the incomplete-array convention for small lui-addressed objects has one known
  side effect. Pointer stores never kill those loads. When the original reloads such a global
  after a pointer store (or keeps its `lw` in a loop), reach it as a member of its block's
  struct (R2). When it reloads with nothing in between, reach it once through the label and
  once through the block (R1).
- Replace "CSE is lexical on the base" with this: CSE keys globals on symbol + offset, and
  pointer loads on the base pointer. Any pointer store kills every pointer-based load.
- "A field read twice with nothing in between": the full recipe is R5 (one volatile read, first).
- The batch-39 line "Loads the original re-reads after stores in a loop are aliasing re-reads,
  not this pragma" now has its cause: it is R2.

## 6. Open

- 18AC90 (61.2%): t-register colouring of the two searches, and the prologue (e->m in t0; map
  bases a3 / a2 / t5 = D_0058DD00 as a separate label). Next: write map 0's entry walk from
  its own label (`ScMapEnt *q = (ScMapEnt *)&D_0058DD00`, a declared symbol, not
  `SC_MAP0->ent`), keeping `D_0058DBA0` for the store.
- 18AAF0 (8.2%): needs R2 for the flag, plus the 0x9EE0 / 0x9EF0 record shape (two `ori at`
  bases, `sd` at 0 / 0x50 / 0xA0) first.
- 335220 (94.0%): k must share s0 with id. This is GPR colouring and outside this study.
- MovieTelop 0x1F0E30 / 0x1F1960 ("loop-test reload", not in this study's list). Likely the
  pointer-load rule: a bound read through a pointer is reloaded each pass when the body stores
  through any pointer. Read the bound as `p->n` in the loop test instead of a local.
- Applying 2BA400 and 18AC90 for real needs GameState members in include/types.h (0x4310 mode
  word, 0x44C0 flag word). The 2BA400 one is verified on a types.h copy. Both are
  layout-neutral, and nothing uses sizeof(GameState).
