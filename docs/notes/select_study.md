# Select study: two selects that need opposite `opt_rebuildconditionals` settings

Scope: one residual, harness only. PartsSugo6 0x294590 (99.0%, 2 bad) and ModelSugo6 0x2E9140
(96.2%, 5 bad) each have one select that matched only with `#pragma opt_rebuildconditionals off`
and one that matched only without it. The pragma applies to a whole function.

**Result: both SOLVED with default settings (no pragma).** Recipe: write the select whose labels
must be padded as an if/else into an **enum-typed local** (`typedef enum {...} T; T n;`). MWCC
does not rebuild a diamond whose target has enum type, so it stays as branches with the padded
labels, while every other select in the function is rebuilt as usual.

| function | before | after | harness line |
|---|---|---|---|
| PartsSugo6 0x294590 | 99.0% (2 bad), parked | **MATCH** | `staging/PartsSugo6.c --short --data`: `65/65 match`, exit 0, 11 x `data OK` incl. `.rodata size 0x4 @ 0x38d2a0` ("%5d") |
| ModelSugo6 0x2E9140 | 96.2% (5 bad) | **MATCH** | `src/ModelSugo6.c --variants staging/fixes/ModelSugo6__func_002E9140.c --short`: `enum_inline MATCH 0 bad comp 130 100.0%`; unit copy with the change, `--data -q`: `52/52 match` (51 before), both `data OK`, exit 0 |

[V] = verified here by a compile; [I] = inference.

## 1. The two selects in each function

Padding nop = a `nop` that is not in a delay slot, placed so that the next label is 8-aligned.

**0x2E9140** (loop `for (i = 0; count > i; i++) { ...; c = colour(k); ... }`, then a nested loop
with the same colour select):

| select | original | ours, default | ours, pragma off |
|---|---|---|---|
| square count (loop test, two constants) | `bne v1,v0,L; nop; b J; li v0,0x50; nop; L: li v0,0x39; nop; J: slt at,s0,v0` - branches, L and J padded | `bne; nop; b J; li 0x50; L: li 0x39; J:` - no pads (5 bad with the shift) | = original (source arm order kept; default swaps to `beq` for `== 1 ? 0x50 : 0x39`) |
| colour `k >= 4 ? 4 : pl[k].f23` (loop body, const + load) | `lbu a0; slti v0,a0,4; bnez v0,L; nop; b J; li a3,4; L: sll v1,a0,1; lui v0; addu v1,v1,a0; ...; lbu a3,0x2E73(v0); J:` - J unaligned, no pad | = original | k in v1, `sll v0,v1,1; addu v1,v0,v1; lui v0; ...` (other order) and `lbu a3; nop; J:` (J padded) |

**0x294590** (`for (i..4) if (k == board(i)) { ...; break; }`, then straight-line
`if (o >= 4) c = 4; else c = pl[o].f23; q[1] = c << 4;`):

| select | original | ours, default | ours, pragma off |
|---|---|---|---|
| board table (if-condition in the loop, two loads) | `bne a2,a1,L; nop; <addr>; b J; lbu v0,0x77E(v0); L: <addr>; lbu v0,0x77F(v0); nop; J: bne s0,v0` - J padded | u8 arms: `andi v0,v0,0xFF` at J instead of the nop (2 bad); int arms: no nop at J, one after the loop | = original |
| square owner (straight line, const + load, `<< 4` sunk into both arms) | `slti v0,s0,4; bnez v0,L; sh zero,0xE0(sp); b J; sll v0,v1,4` (v1 = the beq's 4) ... | = original | a0 / v1 swap of the constant 4 and the base (94.6%, 13 bad) |

So in both originals: the select whose value feeds a compare-and-branch inside a loop is
padded; the select assigned to a variable is not. [V] The same mix appears in ~58 game
functions (section 6), so it is a normal compiler output, not a rare source trick.

## 2. What the padding is [V]

- **The nops align labels to 8 bytes.** Adding one instruction before the loop (an extra call
  argument) moves the nops so that the same labels stay 8-aligned; a label already aligned gets
  no nop (miniature m3). `docs/decomp_guide.md` already says MWCC "leaves nops before labels by
  itself" - this is that mechanism.
- **Only labels inside loops are aligned**; straight-line selects never get pads in either mode
  (m4, 11 constructs x 2 shifts).
- **Default:** loop heads / loop tests and if/else blocks that stay control flow (e.g. arms with
  calls, im_manager func_00223CD0) are aligned; a select that MWCC rebuilt into a conditional
  expression is never aligned and its temporaries get other registers.
  **Pragma off:** nothing is rebuilt, so every select in a loop is aligned (and the colour
  select's register choice changes) - except blocks on a loop-exit path (`... b = 10 / 9; break;`
  in 0x2E72F0 stays unaligned under the pragma: not part of the loop).
- `#pragma opt_returnloopdepthinstatementvalue on` removes all label alignment (also the loop
  test's) and, with the rebuild off, gives the colour select back its default registers: the
  pads and the register change both come from the blocks' loop depth. [V] (what the pragma does
  internally: [I])

## 3. Granularity of the pragma [V] (miniature m2)

| placement of `#pragma opt_rebuildconditionals off` | effect on the function |
|---|---|
| before the function (file level, or push / off / function / pop) | off |
| right after the opening brace (no pop) | off |
| push / off / pop around one statement (the colour select) | none (default) |
| push / off / pop around the `for` statement | none |
| just before the closing brace | off |
| off after `{`, `on` just before `}` | none |
| file off, `on` after `{`, `off` before `}` | off |
| after the closing brace | none |

The state at the function's closing brace applies to the whole function. No in-body mixing.

## 4. Spellings tried in miniature

Miniature = the 0x2E9140 loop (count select in the loop test + colour select in the body),
scored region by region against the original (`scratch_selstudy/sel.py`, spec `spec9140.py`).
"rebuilt" = default shape (no pads); "padded" = branches with aligned labels.

Colour select, pragma off (want: rebuilt shape):

| spelling | shape under pragma off |
|---|---|
| `if (k >= 4) c = 4; else c = t[k];` / ternary / ternary as call argument / `goto` diamond | padded, k in v1 (the residual) |
| `k < 4 ? t[k] : 4`, `if (k < 4) .. else ..` | `slti at; beqz at` to the 4 arm, load arm first, padded |
| `c = 4; if (k < 4) c = t[k];`, `c = 4; (k < 4) && (c = t[k]);` | `beqz at, J` with `li a3,4` in the delay slot, `lbu; nop` |
| `u8 c` | padded + `dli` / `andi 0xFF` |
| inline helper with returns or ternary; helper defined under rebuild ON; `auto_inline` static; extern `inline`; `defer_codegen`; helper used before | padded whenever inlined (the caller's state wins) |
| helper defined after the caller | not inlined (a real call) |
| helper defined under `opt_returnloopdepthinstatementvalue on` | padded (no carry-over) |

Count select, default (want: padded branches, no extra code):

| spelling | shape under default |
|---|---|
| ternary `== 1 ? 0x50 : 0x39` / `!= 1 ? 0x39 : 0x50`, comma `n = .., n > i`, `(u8)` cast | rebuilt (`andi 0xFF` for u8) |
| inline helper: returns / if-else into int / goto diamond / do-while(0)-break / param reassigned / pointer param / `register` / union / struct member / `a[0]` / nested if / dead stores in an arm / labels in an arm or at the join / `asm("")`, `__asm__ volatile("")`, `asm {}` in an arm | rebuilt |
| condition through `volatile` (cast or declaration), volatile arm load | rebuilt |
| self-reference `n = D; if (n == 1) n = ..; else n = ..;`, `if ((n = D) == 1)` | rebuilt |
| `&& one` / `\|\| zero` (local constants), `(c && (n = A, 1)) \|\| (n = B)` | not rebuilt, but the boolean is materialised (`move a1,0; move a1,a0; beqz a1`) |
| `n = 0; if (c) n = 0x50; else n += 0x39;` | padded, plus `move a1,0` and `addiu a1,a1,0x39` |
| `switch (D) { case 1: .. default: .. }` (either order) | padded, but an extra `b` to the default block |
| address-taken target `T n; T *p = &n; if (c) *p = A; else *p = B;` | padded, exact branches, then an extension at the join: `dsll32/dsra32 0` (int, u32), `.. 16` (s16), `andi 0xFF` (u8); s64 / long stay in memory (`sd` / `lw`) |
| `volatile int n` | stack stores |
| **enum-typed target: `T n; if (c) n = A; else n = B;` (T an enum)** | **padded, exact** |
| enum constants in a plain ternary, enum return type with returns | rebuilt (only an enum *variable* blocks the rebuild) |

Other checks: every compiler build in `tools/compilers` (m12): b198 / b205 / b210 identical,
older builds differ everywhere, none gives both shapes. The small game function 0x289BE0 (same
count select + a pointer select in the body) shows the same conflict when rebuilt (m11).

## 5. Pragma sweep [V] (sweep1: 2 x 140 variants)

Every `opt_*` pragma on / off, plus peephole, schedule, scheduling, global_optimizer,
optimize_for_size, auto_inline, irocseglobaladdresses, optimization_level 1-3, once on the
default base and once on top of `opt_rebuildconditionals off`, on the two-select miniature.
- Default base: nothing gives the padded count select. (strength_reduction off, peephole off,
  schedule off, optimize_for_size on, optimization_level 1 / 2 change the code elsewhere.)
- Rebuild-off base: only `opt_returnloopdepthinstatementvalue on` and `optimization_level 3`
  restore the colour select, and both also remove the count select's pads.
- ICE: `opt_prelinearize off` (both bases), `opt_generateconditionalassignments on` with the
  rebuild off. `opt_pointer_analysis on`: compile error.

## 6. Recipe

**Situation (assembly):** inside a loop, a two-armed select whose labels are padded to 8 bytes
(`b J; <arm>; nop; L:` and / or `<arm>; nop; J:`, both labels 8-aligned), typically feeding a
compare-and-branch (`slt at; bnez`, `bne s0, v0`), in a function where another select is
unpadded (a join at an address ending in 4 or C with no nop before it) or must keep the default
register choice. If the whole function is padded, `opt_rebuildconditionals off` (existing guide
rule) also works; if only some selects are, use an enum target for those.

**Fix:** write that select as an if/else (or `?:` with assignments) into a local of enum type.
The enum's values do not matter for loads; for constants they can name them.

```c
/* before: matches only under opt_rebuildconditionals off */
if (k == (f == 1 ? D_0038C9F0[SG_GAME->pl[i].fD * 3 + 0x77E]
                 : D_0038C9F0[SG_GAME->pl[i].fD * 3 + 0x77F])) {
/* after: default settings (typedef enum { PS_SQ_0 } PsSq; PsSq n;) */
if (f == 1) n = D_0038C9F0[SG_GAME->pl[i].fD * 3 + 0x77E];
else        n = D_0038C9F0[SG_GAME->pl[i].fD * 3 + 0x77F];
if (k == n) {
```
```c
/* loop-test select (0x2E9140): an inline helper, or the comma form */
typedef enum { SG_SQ_LARGE = 0x39, SG_SQ_SMALL = 0x50 } SgSqCount;
static inline int sg_sq_count(void) { SgSqCount n; if (D_005C127F[0] == 1) n = SG_SQ_SMALL; else n = SG_SQ_LARGE; return n; }
for (i = 0; sg_sq_count() > i; i++) {            /* or: (D == 1 ? (n = SMALL) : (n = LARGE)), n > i */
```
Both forms MATCH in both functions (0x294590: helper, comma, statements, with and without
`(int)` casts on the arms - 5 / 5 variants; 0x2E9140: helper and comma).

Why it works [I]: the rebuild pass only takes a diamond whose target is a plain scalar local
(blocked also by an address-taken target, an arm that reads the target, or a call in an arm);
an enum target has an enum / int conversion in each assignment, which the pass does not
accept, and the conversion itself emits no code.

## 7. Where else this applies [I: heuristic scan]

`scratch_selstudy/scan_conf.py` (ELF scan): functions with a padded select inside a loop and a
surely-unpadded one inside a loop: 58. Some are false positives (a loop-exit `b; nop` taken for
a select, e.g. HorseModel func_002F39B0; 0x2E72F0's unpadded one is on a break path). Not yet
in C: tu_00114ED0_gs_cdvd 115C60, font 1475B0, tu_00167600 167AD0, Weapon 16D330, MotionManager
1718D0 / 173380 / 174ED0 / 177CB0 / 178CC0, sc_ctrl 188660 / 188A20, tu_0019BA20 19C8B0,
tu_001A1EB0 1A4AD0, tu_001C3350 1C3350, tu_001DB650 1DD0D0, tu_001E2F60 1E6080 / 1E73A0 /
1E7D00, tu_001EA080 1EA080, tu_00211C00 2121D0 / 2126F0 / 212BE0, MiniMap 21A820, tu_00221B50
222810, tu_00236970 237EE0 / 238A50, SeManager 245190, tu_0024A750 24A750, ItemModel 255420,
tu_00278E50 278FD0, tu_0027C110 27C110, tu_00289490 289BE0 / 289C90 / 289D50, tu_00289F90
289F90 / 28A060 / 28A1F0 / 28A2D0, PartsSugo6 2916A0 / 2952B0, SceneTitle 2A1970, SceneCharaSel
2AC6E0, SceneStageSel 2B1D00 / 2B2F90, tu_002BBF00 2BFA60, tu_002C2160 2C4DA0, ScenePreBattle
2CEF70, tu_002E9440 2E94F0, tu_00307DD0 3084C0, tu_00327170 329370, tu_00329680 32D360,
tu_00346AD0 346AF0 / 347600, tu_00348540 348A30, tu_00352680 352740. Solved here: 0x2E9140
(listed) and 0x294590 (not listed: its unpadded select is straight-line).

## 8. Implications for the guide [I]

- §6 "padding nops = the pragma": refine to "nops before labels = 8-byte alignment of labels in
  loops; a select MWCC rebuilt is never aligned; `opt_rebuildconditionals off` stops all
  rebuilding; an enum-typed target stops it for one select". Add the recipe and the
  recognition line above; add "the pragma state at the closing brace applies to the whole
  function" (section 3 table) where the guide states the scope.
- The ModelSugo6 functions that use the pragma (0x2E72F0, 0x2E78E0, 0x2E79A0, 0x2E8D30,
  0x2E9350) could probably drop it with an enum target on their one padded select; untested,
  not needed.

## 9. Open / next

Nothing open for the two functions. Untested: whether the enum target also gives the pragma's
branchy 0/1 form of research1 pattern 6 (SecretsScene) without the file pragma; whether an
enum *parameter* or enum *struct member* target behaves the same.

## Runs and files

Compile runs: 22 (16 miniature batches incl. the 280-variant sweep and an all-compilers run,
2 harness variants runs, 1 whole-file staging run, 3 for the 0x2E9140 fix: variants, unit,
unit copy; one more miniature start aborted on a helper race before compiling) plus 2 ELF
scans (no compiles).
Files: `staging/PartsSugo6.c` (0x294590 in C with the `//@` tag, header status 65 / 87),
`staging/fixes/ModelSugo6__func_002E9140.c` (fix for the real unit), this note. Scratch
(git-ignored): `scratch_selstudy/` - `sel.py` (region scorer, `-L` label report, `-q`,
`SEL_CC=all` via `DK_DOCKER_ARGS="-e SEL_CC=all"`), `gen_sweep.py`, `scan_pad.py`,
`scan_conf.py`, miniatures `m1.c`..`m15.c` with `.out` results.
