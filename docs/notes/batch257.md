# Batch 257 - real build: header steps and the smallest untried functions

## Part A: what study 296 Parts A and B left in `staging/fixes/` and `staging/improved/`

**Summary:** 4 functions match (0xFE8 bytes), 2 parked files improved, the study's 7 forms in the
guide, the triage rebuilt. Two commits: the three plain fix files with the improved files and the
guide, then SceneLoading alone (its `.rodata` range grows by the jump table). The untracked
`staging/fixes/tu_002C2160__func_002CBBD0.c` belongs to the running study (296 Part C) and was
left alone.

| unit | function | size | what made it match (study 296) |
| --- | --- | --- | --- |
| MiniMap | func_002191D0 | 0x8D0 | each scissor word as two u64 locals, `g = (u64)y1 << 48;` right after y1 (Part B) |
| PartsSugo6 | func_00298390 | 0x1F8 | the loop-end stores in the source order A4, A8, AC, B0, B8, B4 (Part A) |
| tu_0019D020 | func_0019D730 | 0x320 | the base rate as an enum-typed local `T19DRate rate = 100;` (Part B) |
| SceneLoading | func_00354B20 | 0x260 | `#pragma opt_serializeassignments on` (push / pop) and cases 2 / 4 in the original's store order (Part A) |

Check before applying (`tools/check_fixes.py` on the four tracked fix files): all four MATCH;
units MiniMap 21/21, PartsSugo6 76/76, SceneLoading 12/12 (new `.rodata` item), tu_0019D020 15/15,
data OK.

### Commit 1: MiniMap, PartsSugo6, tu_0019D020, the improved files, the guide

- `tools/dk.sh python3 tools/check_fixes.py --apply` on the three plain fix files: applied, the
  fix files and `nonmatching/{MiniMap/func_002191D0,PartsSugo6/func_00298390,tu_0019D020/func_0019D730}.c`
  deleted.
- tu_0019D020: the head line `typedef enum { T19D_RATE_BASE = 100 } T19DRate;` moved next to
  T19DBool in the unit's types block (with a comment why it is an enum); "parked" dropped from two
  comments that named func_0019D730. Linkage unchanged (global; sc_ctrl.c / ItemModel.c call it).
- The unit header comments of MiniMap (21 of 25 in C) and PartsSugo6 (parked list) brought up
  to date.
- Improved files: `tools/check_parked.sh` on both (OK 88.3% / OK 97.6%), copied over
  `nonmatching/tu_001A1EB0/func_001A50E0.c` and `nonmatching/tu_0034B300/func_0034CC10.c`
  (again OK 88.3% / 97.6% there), deleted from `staging/improved/`. The units' comments above
  the INCLUDE_ASM lines now say 88.3% (the tail's luis take v0 / v1) and 97.6% (the daddiu 0x80,
  the a0 / a1 swap).
- Guide: the seven forms of study 296 Parts A and B at the end of `docs/guide/idioms.md`
  (opt_serializeassignments for lui-next-to-store blocks, the perm sweep of a store run's
  source order, the unsolved v0-busy tail, the enum-typed local against the constant fold, the
  GS word's last term as its own local, the record view from a member's address, the `== 0`
  select) with one line each in `docs/guide/index.md` (the GS word in [regs] and [order]);
  `tools/guide_index.py --check`: INDEX OK 488 references.

Result: `COMMITTED 36019e0`, progress 76.276% (4685 functions), sha1 OK, push OK.

### Commit 2: SceneLoading func_00354B20 alone

- `config/units.csv`: `SceneLoading,c,0x354200-0x355230,0x39B5F8-0x39B610,,` became
  `SceneLoading,c,0x354200-0x355230,0x39B5E0-0x39B610,,` (the jump table at 0x39B5E0, 24 bytes,
  then the string at 0x39B5F8); configure.
- `tools/check_fixes.py --apply staging/fixes/SceneLoading__func_00354B20.c`: MATCH 152/152
  ("marker -2 lines, head +3" = the inline `img_u` and the pragma push / `opt_serializeassignments
  on` lines above the tag, as the study said); the fix file and
  `nonmatching/SceneLoading/func_00354B20.c` deleted.
- Linkage: `tools/static_scan.py SceneLoading` named func_00354B20 (its only caller is
  func_00355010 of the unit); `tools/make_static.py` made it static (definition and the prototype
  at line 51); the unit stays 12/12 under `--data`.
- `--data`: 12/12 match, `.rodata size 0x18 @ 0x39b5e0` OK, `0x39b5f8` OK, `layout .rodata OK
  2 items from 0x39b5e0`.
- The unit's header comment: 12/13 MATCH, the jump table comes from C, the range 0x39B5E0.

### The triage

`tools/check_parked.sh --triage` rebuilt `docs/parked_triage.md`: 213 parked files (217 before),
WAITS 3 (9 before): the study's untracked fix tu_002C2160 func_002CBBD0 (study 296 Part C, not
mine) and Stage func_00195130 / func_001954B0 (match standalone only; their headers say they wait
for func_00194F50, parked 87.3%).

### Timing

- Commit 1 (three fix files, two improved files, the guide): about 11 minutes from the first
  edit to the `RESULT:` line, of which the commit script took 106 s (`timing: configure 24 s,
  ninja 8 s, progress + units 41 s, total 73 s`).
- Commit 2 (SceneLoading alone): see the commit script's line; the edits took about 5 minutes.

### For the next review

- Nothing went wrong: the four fix files matched in their units as the study said, and both
  improved files kept their scores in `nonmatching/`.
- `tools/make_static.py --help` treats `--help` as a file name (a traceback); its usage is only
  in the docstring.
- `staging/fixes/tu_002C2160__func_002CBBD0.c` (untracked, study 296 Part C) waits for Part E.

## Part B: step 2, the first two functions (MiniMap 0x21ABF0, PartsSugo6 0x299220)

**Summary:** 3 functions match (0xBB0 bytes): both of the item and, through the same inline,
MiniMap's parked func_0021A820 (97.5%, whose header said "the sibling func_0021ABF0 has the same
block: solve it once for both"). MiniMap 23 of 25 in C, PartsSugo6 77 of 87. func_00299220
brings data: its .sdata template (0x39C138) and its jump table (0x38D2E0), so PartsSugo6's
ranges grow (below). One commit.

| unit | function | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| MiniMap | func_0021ABF0 | 0x410 | 2 | the parked sibling's form (+ `kind` if-chain, the alpha as a `u8` local); the distance test as the inline `mn_far(m, e->x, e->y)`: differences first, the radius last |
| MiniMap | func_0021A820 | 0x3D0 | 1 | its parked best with the same `mn_far` call (was 97.5%, FPR colouring of the distance block) |
| PartsSugo6 | func_00299220 | 0x430 | 1 | `s16 r[4]; s16 q[4];` declared in this order, q's four stores before r's, nested `switch`es for the page strings, the page count from the inline `ps_pages` |

Run 1 of func_0021ABF0 (144 versions: head forms, distance forms, the cx / cy / `e->n++` order,
`u8` / `int` alpha, if / switch on `kind`): best 97.7%, exactly the sibling's distance block.
`regwhatif --keep`: the pre-RA scheduler put `mul.s r, r` right after the division and the
f260 load after it, so the 50.0 constant's FPR was free for f260 - in the original the loads
stay live across the division. Run 2 (12 inline forms): `mn_farB` (an inline with the point as
float parameters, differences before the radius) MATCH; the inline on the record pointer or
with r first: 95.4-97.3%.

### Data (PartsSugo6)

- `.sdata` 0x39C140-0x39C188 -> **0x39C138**-0x39C188: the page counts `{1, 2, 1, 5, 2, 2, 4, 2}`
  are a local array initializer; MWCC emits an inline's template where the inline is defined,
  so `ps_pages` stands just above ps_badge (its template 0x39C138 before ps_badge's 0x39C140).
- `.rodata` 0x38D290-0x38D2C8 -> 0x38D290-**0x38D300**: the jump table of func_00299220 sits at
  0x38D2E0, after "%4d" (0x38D2C8; func_00297CC0 / func_002981D0, C) and "%d" (0x38D2D0; the
  parked asm func_00298590). Both strings are now defined in C as `const char D_X[8] = "...";`
  (data.md "Short strings spaced 8 apart"): "%4d" above func_00297CC0 (its three
  `func_00120820` calls cast `(char *)`), "%d" above func_00298590's INCLUDE_ASM line (the asm
  links to the global by name). `--data`: layout `.rodata OK 7 items from 0x38d290`, `.sdata OK
  10 items from 0x39c138`, 77/77 match.
- The first commit run failed in ninja (not the sha1): splat had moved "%d" (used only by the
  asm func_00298590) into that function's INCLUDE_ASM file, and mwccgap refuses a string item
  there ("Unexpected entry in .rodata section at line 6: /* 25640000 */"). Fix:
  `D_0038D2D0 = 0x38D2D0; // force_not_migration:True` in `config/symbol_addrs.txt` (splat's
  symbol attribute); configure, `ninja`: sha1 OK. The harness `--data` does not see this (it
  compiles the unit without the INCLUDE_ASM files' data) - one line for it in data.md.
- `nonmatching/PartsSugo6/func_00298590.c` declared `extern char D_0038D2D0[];` (BROKEN after
  the definition): the extern became a comment, its three calls cast - OK 96.6% as before.

### Linkage

- MiniMap func_0021A820 / func_0021ABF0: **static** (static_scan: "stays global (asm caller
  func_0021CC70)" - same unit; the five static callees of func_0021CC70 from batch 97 are the
  same case). func_0021CC70's parked header named this as the prerequisite of its last two
  loops: its parked file goes 95.7% -> **96.8%** (52 -> 42 bad; only the arrow heads are left).
  Header updated ("best 96.8%" first).
- PartsSugo6 func_00299220: global (its only caller func_0029C7A0 is asm; no reason found to
  make it static).

### Other files

- `nonmatching/MiniMap/func_0021A820.c` deleted (matches).
- Comments: MiniMap's unit header (23 of 25, the static list), the func_0021CC70 marker;
  PartsSugo6's unit header (77 of 87, the new data); `tools/tidy_comments.py`: nothing stale.
- Guide: idioms.md 7393-7402 (the distance-test inline) with its index line ([regs] FPR);
  data.md: two sentences after "Short strings spaced 8 apart" (a string an asm function reads by
  name, and its `force_not_migration` line). `tools/guide_index.py --check`: INDEX OK 489.
- `docs/parked_triage.md` rebuilt (212 files).
- Checks: `tools/harness_all.py` units 238, bad 0; `tools/check_parked.sh` on MiniMap /
  PartsSugo6: all OK (func_00218550 73.9%, func_0021CC70 96.8%, func_00298590 96.6%,
  func_0029A6F0 39.7%, func_0029C020 72.2%).

### Timing

- Part B from the first card to the commit script: about 35 minutes of work (2 + 1 compile runs
  for the functions, one configure per data range change, the triage 30 s); the commit
  script's line is in the commit message.

### For the next review

- I also matched a PARKED function (func_0021A820): its own header asked to solve the shared
  distance block once for both, and it took one run. The same inline form is worth one run on
  other parked `[regs]` / `[order]` FPR distance tests (`r * r <= dx * dx + dy * dy`).
- func_0021CC70 (96.8%) has only the MN_ARROW head left (index k * 0x29 first, the base `lui`
  late); the remaining MiniMap asm function is func_00218550 (73.9%).
- A data change that a C jump table needs can pull in strings of asm functions: defining them
  as `const char [8]` globals worked without INCLUDE_RODATA (mwccgap fails on string items).

## Part C: step 2, PartsSugo6 0x2916A0 and ModelSugo6 0x2E6990

**Summary:** 2 functions match (0x9C0 bytes): PartsSugo6 func_002916A0 (78 of 87 in C) and
ModelSugo6 func_002E6990 (the unit's last asm function: ModelSugo6 is all C, 57 of 57). The
`D_0039C140` line is out of `config/symbol_addrs.txt` (configure + ninja: sha1 OK before the
commit). One commit.

| unit | function | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| PartsSugo6 | func_002916A0 | 0x4B0 | 3 | ps_badge with the alpha / last argument as parameters; a new inline `ps_human(i)` = `SG_GAME->pl[i].f24.b1 == 0 ? 0 : 1` (the original's `bnez; b; daddu 0 / li 1`); `s16 r[4]; s16 q[4];` in this order (q at 0xA0, r at 0xA8); the pad byte through PS_G48 (moved up) |
| ModelSugo6 | func_002E6990 | 0x510 | 1 | vu0CopyVector / AddVector, three `wrap_h(f1C0.c + f190.c)`, vu0UnitMatrix + vu0Micro50 + `vu0MulMatrix(m120, m120, m)` (the "handwritten" addi lines are that inline), `QVec m[4]; QVec d;` in this order, compares as `!(c <= v)` / `c < v` (`v >= c` / `v < c` gave `bc1f`: 83%) |

Run 1 of func_002916A0 (32 versions, ps_human `? 1 : 0` forms, u8 / int locals, the pad byte by
view or by raw offset, the call compare's operand order): 85.9%, the four bool selects `beqz`
where the original has `bnez`. Run 2 (six bool spellings): `== 0 ? 0 : 1` and the if-return
`if (b1 == 0) return 0; return 1;` 89.2%, only the stack slots of r / q swapped. Run 3 (the
declaration order): MATCH (int / u8 locals, the view and the call compare's order all match).

### Changes around them

- PartsSugo6: `ps_badge(r, q, i, x, y)` became `ps_badge(r, q, i, x, y, a, b)` (alpha and the last
  argument of func_0028CDE0; func_002962F0's two calls pass `0x80, 0` - the unit stays 78/78,
  its data layout OK). PsPl48 / PsGame48 / PS_G48 moved from above func_0029BA10's block to
  just below ps_badge (a pointer comment where they were). Local prototypes for func_00291B50
  (static, defined below), func_003271D0 (tu_00327170) and the .rodata string pointers
  D_003893C8 / D_003893D0 (`extern char *const`, only this function). Linkage: global (its
  caller SceneCharaSel func_002AF680 is in another unit); SceneCharaSel.c's prototype comment
  says "C since batch 257".
- `config/symbol_addrs.txt`: `D_0039C140 = 0x39C140;` and its comment removed (no asm reads the
  ps_badge template any more); configure + `ninja`: sha1 OK.
- ModelSugo6 func_002E6990: static_scan named it a candidate, but static it changes its caller
  func_002E8D30 (94.8%): kept global, the reason in its comment. (static_scan also names
  func_002E76F0 / func_002E8170 - not tried, not in this item.) func_002E67E0's comment no longer
  says an asm function calls it.
- Unit header comments of both units brought up to date; `tools/tidy_comments.py`: nothing stale;
  `tools/check_parked.sh nonmatching/PartsSugo6 nonmatching/SceneCharaSel`: 6 OK, scores
  unchanged (96.6 / 39.7 / 72.2 / 97.7 / 68.5 / 99.4).
- Guide: one idiom (idioms.md 7403-7407, the bool inline whose 0 arm falls through) with its
  index line next to the `? 1 : 0` one; `tools/guide_index.py --check`: INDEX OK 490.

### Timing

- Part C from the first card to the commit script: about 25 minutes (3 + 1 compile runs, one
  configure + ninja for the symbol_addrs line); the commit script's line is in the commit message.

### For the next review

- Both functions went fast because their unit already had every inline they needed (ps_badge,
  wrap_h, the VU0 helpers): "handwritten" in the card of a VU0 function is the vu0MulMatrix
  inline's `addi` lines, not hand-written code.
- PartsSugo6 has 9 asm functions left (3 parked: func_00298590, func_0029A6F0, func_0029C020).

## Part D: step 2, effect 0x1D0F10; then step 3

**Summary:** no function matched. effect func_001D0F10 (0x570) parked at **98.8%** after 12 runs
and the pragma sweep (only the argument order of its two func_001D1480 calls is left). Step 3:
one run each on the three parked tu_002691D0 files with r taken from the symbol before h -
func_00276CA0 87.1% and func_00277330 85.0% unchanged, func_00277A00 48.5% -> 48.8% (its parked
file now holds that form). One commit, nothing in the build changed but two comments.

| unit | function | size | runs | result |
| --- | --- | --- | --- | --- |
| effect | func_001D0F10 | 0x570 | 12 + pragma sweep | PARKED 98.8% `[order]` (8 bad) |
| tu_002691D0 | func_00276CA0 | 0x690 | 1 | 87.1%, no change |
| tu_002691D0 | func_00277330 | 0x6D0 | 1 | 85.0%, no change |
| tu_002691D0 | func_00277A00 | 0x550 | 1 | 48.5% -> 48.8% (`r = &D_00583100.r[k]; h = &D_00583100;` as statements, h not const) |

### func_001D0F10 (the effect node's draw packet)

The twin is tu_002F3C20 func_002F44C0 (clip test, fog clamp, the `t2f3_w2` packet inline,
func_001D2E10 / func_001D1480). The runs, by what each fixed:

1. Draft in the twin's form (68.3%): flow right, but no loop constant hoisted, frame 0xE0.
2. Loop forms (for / do, u32 / int counter, copy as assignment / inline): no change.
3. Inline asm as the cause of the missing hoists (VU0 / min.s removed): no.
4. The two 0x40-byte copies as **vu0CopyMatrix** (the `lq a2/a3/t0/t1` are sceVu0CopyMatrix):
   frame 0x100, every hoist right; registers shuffled.
5-6. `Mat c;` before `Vec v;` (stack slots right, 71.8%); `int r;` declared first (79.8%).
7-8. regwhatif's "r after fl / after i": `u32 i;` first, `int r;` right after fl - every GPR
   right (95.7%); the fog's `f32 d = D_00524F2C[0];` (an incomplete array: the original uses lui).
9-11. The 500.0f as a declared local `o`: assigned before the loop it fixes t's FPR (98.0%) but
   its mtc1 goes first in the preheader; assigned in the loop after the two packet stores the
   preheader is right but t / o swap FPRs. u32 r, an inline wrapper with t before r, the SPR
   store inside an inline with the call: no change to the call order.
12. t given an earlier web (`t = v.w;` passed to the clip inline as its bound) with o in the
   loop: **98.8%**, everything right but the call order. func_001D1480's third parameter as int
   (definition edited for the run, then restored): no change.
Pragma sweep (57 pragmas): nothing better (best of them 95.7%).

Left: the original sets `mov.s f12, f20` before `jal` and `daddu a2, s5` in the delay slot; ours
`daddu a2, s5; jal; mov.s f12, f20`. Lead (in the parked header): in both matched callers of
func_001D1480 r is still in v0 at the call; here it lives in s5 - a form where r is also a later
web (a reused variable) is untried.

Other details for the next attempt: D_00524F20 (the fog block passed to func_002F5560) is read as
`*(f32 *)D_00524F20` and `D_00524F2C[0]` (two separate luis in the original); the `out` flag
stays in v0 across the static callee func_001D0D10 (MWCC knows that callee's registers - ours does
the same); `x = h->f38` read before `if (!out ...)` fills the bnez delay slot.

### Files

- `nonmatching/effect/func_001D0F10.c` (new, OK 98.8%), its PARKED marker above the INCLUDE_ASM
  line in `src/effect.c`.
- `nonmatching/tu_002691D0/func_00276CA0.c`, `func_00277330.c`: one header line each (the run, no
  change); `func_00277A00.c`: the new form as its best version, header "best 48.8%"; the unit's
  comment above its INCLUDE_ASM line says 48.8%. `tools/check_parked.sh nonmatching/tu_002691D0`:
  4 OK, scores as in the headers.
- Guide: two idioms at the end of `docs/guide/idioms.md` (7408-7420: vu0CopyMatrix for an
  `lq a2..t1` matrix copy - the struct assignment blocked every hoist; a call-crossing float local
  given an earlier web against a hoisted loop constant) with their index lines;
  `tools/guide_index.py --check`: INDEX OK 492.
- `docs/parked_triage.md` rebuilt (213 files: func_001D0F10 new, func_00277A00 48.8%).

### Timing

- Part D from the first card to the commit script: about 45 minutes (12 + 1 sweep runs on
  func_001D0F10, 3 runs for step 3); no build before the commit (nothing in the build changed but
  comments).

### For the next review

- func_001D0F10 is one schedule away (98.8%): a study part with regwhatif `--keep` on the call
  (which PCode order the two argument copies have before scheduling) is the next step; it is not
  in a known open class.
- Step 3's form (r before h) did nothing for the three VU0 / FPU siblings: their misses are in the
  loop bodies, as batch 294 suspected.
- What remains in effect: three asm functions, all parked (func_001C6870, func_001CB770 and now
  func_001D0F10).

## Part E: only standing line 3 - the five fix files of studies 296 Part C and 298 Parts A-C

**Summary:** 5 functions match (0x3950 bytes), applied from
`staging/fixes/`; one parked file got its header line; the studies' 19 forms are in the guide;
the triage rebuilt. Two commits: (1) tu_002C2160, StateTreasures and tu_00151020 (two fix files)
with the guide and the header line, (2) tu_002F9D10 alone (its `.rodata` range grows by the jump
table).

| unit | function | size | what made it match (study) |
| --- | --- | --- | --- |
| tu_002C2160 | func_002CBBD0 | 0xC40 | the r[] copy as one 8-byte T2C2Rect struct assignment (296 Part C) |
| StateTreasures | func_001EED10 | 0x6C0 | c read first, the list index pinned after it in a two-definition local (296 Part C) |
| tu_00151020 | func_0015DF70 | 0xA60 | fresh from the asm; pad-deref macros, `dt *=`, one block-local `fl` (298 Part A) |
| tu_00151020 | func_00156EB0 | 0xD40 | fresh from the asm; func_00156350 global, one-condition early return (298 Part B) |
| tu_002F9D10 | func_002F9D10 | 0xEB0 | fresh from the asm; the twin func_0034D1E0's from / at + to split (298 Part C) |

### Commit 1: tu_002C2160, StateTreasures, tu_00151020; the guide; the header line

- `src/tu_00151020.c`: `static` dropped from func_00156350's definition (line 1568, no other
  prototype in the file); the unit's head comment says it must stay global although
  `tools/static_scan.py` lists it (study 298 Part B).
- Check before applying (`tools/check_fixes.py` on the four files, func_00156350 global):
  ```
  MATCH        staging/fixes/tu_002C2160__func_002CBBD0.c     783/783  marker -1 line, head +8
  MATCH        staging/fixes/StateTreasures__func_001EED10.c  431/431  marker -1 line
  MATCH        staging/fixes/tu_00151020__func_00156EB0.c     846/846  head +80
  MATCH        staging/fixes/tu_00151020__func_0015DF70.c     661/661  dup -4 (MV_LOOPS, MV_T5C, ACT_NEXT, set_b9C_5), head +61
  unit StateTreasures: 17/17 MATCH, data OK; new data items: .rodata +3 (...)
  unit tu_00151020: 65/65 MATCH, data OK
  unit tu_002C2160: 55/55 MATCH, data OK
  ```
  `--apply` wrote the three units and deleted the four fix files and
  `nonmatching/{StateTreasures/func_001EED10,tu_002C2160/func_002CBBD0}.c`.
- StateTreasures: `tools/rodata_range.py StateTreasures` - the row's range 0x37B110-0x37B340
  already holds the three new jump tables (jtbl_0037B170 / 0037B1E0 / 0037B250), every item `ok`;
  `--data`: 9 `.rodata` items, layout OK. The unit's status comment: 17 of 17 in C.
- Linkage (`tools/static_scan.py` on the three units, then `tools/make_static.py`): func_001EED10
  (StateTreasures, only caller func_001F0490 of the unit), func_002CBBD0 (tu_002C2160; the study's
  "only caller func_002C5FC0 is asm" is out of date - func_002C5FC0 is C since batch 215) and
  func_00156450 (tu_00151020; its only callers are now the two new C functions) made static; all
  three units stay all-MATCH under `--data` (17/17, 55/55, 65/65), `tools/harness_all.py` "units
  238, bad 0", the six parked files of tu_00151020 / tu_002C2160 keep their scores. Kept global:
  func_00156350 (above), func_0015DF70 / func_00159190 (asm caller func_0015EE50), func_002C3AD0
  (its comment: func_002C5390 matches only so, batch 215).
- `tools/tidy_comments.py --apply`: one stale "(asm)" mark (src/tu_0015FB70.c line 51,
  func_00156EB0).
- `nonmatching/tu_0023C8C0/func_0023FD00.c`: study 296 Part C's header line, the first line now
  "best 99.0% (batch 296 Part C)"; `tools/check_parked.sh` on it: OK 99.0%.
- Guide: the 19 forms of study 296 Part C and study 298 Parts A-C at the end of
  `docs/guide/idioms.md` (7422-7499, a heading of their own; the "method" line refines study 292's
  "One instruction one slot off ... that the compiler makes itself": capture the PCode stages
  first), with 19 lines in `docs/guide/index.md` (two in "Before any spelling": the stage capture
  and the static-scan trap); `tools/guide_index.py --check`: INDEX OK 512 references. The study
  298 Part A note (a cast view of a shared struct is not neutral) went into the [code] entry.

Result: `COMMITTED 37bb71c`, progress 77.049% (4695 functions, 238 C units), sha1 OK, push OK.

### Commit 2: tu_002F9D10 func_002F9D10 alone

- `config/units.csv`: `tu_002F9D10,c,0x2F9D10-0x300360,,,` became
  `tu_002F9D10,c,0x2F9D10-0x300360,0x38F960-0x38F9E0,,` (`tools/rodata_range.py tu_002F9D10 --also
  func_002F9D10` prints exactly this range: jtbl_0038F960, 0x74 bytes + padding; the other items of
  the file map's `.rodata` row stay extern); configure.
- `tools/check_fixes.py --apply staging/fixes/tu_002F9D10__func_002F9D10.c`: MATCH 940/940, head +45,
  unit 30/30 MATCH, data OK; the fix file deleted (there was no parked file). `--data` on the unit:
  `data OK @181 .rodata size 0x74 @ 0x38f960`, 30 MATCH, nothing else.
- Linkage: global (StateConfig.c, StateTreasures.c, PartsSugo6.c, tu_0034D1E0.c call it);
  `tools/static_scan.py tu_002F9D10`: no static candidates.
- Comments: the unit's head comment (30 of 31 C, the jump table is the units.csv range) and
  `include/tu_002F9D10.h` line 13 (the `/* asm */` after the prototype dropped). The unit's parked
  func_002FF940 keeps OK 83.1%. `tools/tidy_comments.py`: nothing stale.

### The triage

`tools/check_parked.sh --triage` rebuilt `docs/parked_triage.md`: 211 parked files (213 before),
WAITS 2 (Stage func_00195130 / func_001954B0, waiting for func_00194F50 as before), STALE 0.

### Timing

- Commit 1 (three units, four fix files, the guide, the header line): about 25 minutes from the
  first edit to the `RESULT:` line (`timing: configure 22 s, ninja 10 s, progress + units 38 s,
  total 70 s`).
- Commit 2 (tu_002F9D10 alone): about 5 minutes of edits; see the commit script's line.

### For the next review

- All five fix files matched in their units exactly as the studies said; the one edit outside a
  function each (func_00156350 global; the `.rodata` range) was enough.
- Study 296 Part C's note on tu_002C2160 ("func_002CBBD0's only caller func_002C5FC0 is asm") was
  out of date: func_002C5FC0 is C, and the static scan made func_002CBBD0 static without a change.
  Likewise func_00156450 became a static candidate once both its asm callers were C; it is static
  now (all units and parked files unchanged).
- Study 298 Part C's tool wish (`tools/case_stores.py` should carry the entry block's constants
  into the jump-table targets) is not done here - it is a tools item.
- Part F (the header steps, `docs/queue.md`) is next in this lane; `staging/fixes/` and
  `staging/improved/` are empty after this part.

## Part F: what study 298 Part D left; then step 1 (the header steps)

### Commit 1: study 298 Part D's improved file and its forms

- `staging/improved/sc_ctrl__func_0018B1B0.c` (a variants file against `src/sc_ctrl.c`; there was
  no parked file yet) moved to `nonmatching/sc_ctrl/func_0018B1B0.c`; `tools/check_parked.sh` on
  it: `OK 92.8% ... header 92.8%`. `src/sc_ctrl.c` got the parked marker above its `INCLUDE_ASM`
  line (`/* NON-MATCHING (study 298 Part D, 92.8%): nonmatching/sc_ctrl/func_0018B1B0.c */`).
  `staging/fixes/` and `staging/improved/` are empty now.
- Guide: the seven forms of study 298 Part D at the end of `docs/guide/idioms.md` (7500-7523, a
  heading of their own) with seven lines in `docs/guide/index.md` (one each in [referent],
  [flow], [regs], [order], three in [code]); `tools/guide_index.py --check`: INDEX OK 519
  references.
- Not done (not in the item): study 298's cheap lead (1) on the parked file (sy as a real
  variable so 1.1666666f is numbered before 7.5f) - a one-sweep study part.

### Commit 2: header step 1 - tu_00104290's packet functions into `include/tu_00104290.h`

- `include/tu_00104290.h` declares 18 more of the unit's functions with the definitions' types:
  func_00104B70 / 0x104CE0 / 0x104D50 / 0x104DB0 (TIM2 TEX0 words, `u64 (void *tim, ...)`) and
  func_00105040, 0x105190, 0x1051B0, 0x105270, 0x1053D0, 0x1054E0, 0x105910, 0x105B60,
  0x105DD0, 0x105E50, 0x105E90, 0x105F20, 0x105FC0, 0x106080 (the immediate send and the GIF tag
  / primitive headers).
- 16 callers include the header and dropped their copies (`scratch_b257f/edit_h1.py`, a one-off):
  MiniMap.c (7), im_manager.c (6), tu_001FEBA0.c (4), tu_001B5390.c, tu_002691D0.c (3 each),
  PartsSugo6.c, cmnparts.c (incl. func_00104290), tu_00250FD0.c, tu_00260250.c (2 each),
  ModelSugo6.c, ScenePreBattle.c, tu_001DEA00.c, tu_00217CC0.c, tu_00268030.c, tu_0028CC60.c,
  tu_002C2160.c (1 each). The only differing view, im_manager.c's `void *func_00105F20(void)`
  (the header: `u64 *`), changed with the rest - the result goes into a `void *` array, same code.
- Kept local (a unit that differs keeps its view): func_00104560 / 0x104640 / 0x104720 /
  0x1048A0 in cmnparts.c and tu_00143B80.c (`void *p`; the definitions take tu_00104290.c's own
  `T104Up *`, which is not in the header). The unit's other exported functions stay in types.h
  (lines 711-719, 819-821, 840, 923-934, 1006) - not part of this step.
- Check: `tools/harness_all.py` "units 238, bad 0" before and after; `tools/check_parked.sh`
  208 files, OK 208 (MATCH 2), identical scores before and after.
- `docs/guide/headers.md`: the short row and the description of `include/tu_00104290.h`.

### Commit 3: header steps 2-5 (each checked alone; step 6 was already done)

Each step was judged alone by `tools/harness_all.py` ("units 238, bad 0" before and after each)
and `tools/check_parked.sh` (208 files, OK 208, MATCH 2, every score identical to the baseline
after each); the four steps go into one commit (the sha1 line is the commit's check).

- **Step 2, `include/tu_0030B0B0.h` (new):** the definitions' types of func_0030B0B0,
  0x30B140, 0x30B180, 0x30B1C0, 0x30B1D0, 0x30B220, 0x30B2C0, 0x30B750, 0x30BC00 (the five in
  types.h - 0x30B380 / 0x30B420 / 0x30B500 / 0x30B610 / 0x30B810 - stay there). Included by
  tu_0030B0B0.c (its own prototype list dropped), PartsSugo6.c, ScenePreBattle.c, SceneTitle.c,
  tu_0023C8C0.c, tu_002C2160.c, tu_0030BFF0.c, tu_0034D1E0.c, whose differing views changed with
  no code change: `char *s` -> `void *s` for func_0030B750 (four units), SceneTitle.c's `int b` ->
  `int *b` for func_0030B220 (it passes 0), tu_0023C8C0.c's `int m, int n` -> `u8 m, u8 n` for
  func_0030BC00 (its arguments are 1 and a byte). **Kept their view (do not include it):**
  sc_ctrl.c (`func_0030B0B0(ScPt8 *p, u8 *s)`, plus its agreeing copies of 0x30B140 / 0x30B180 /
  0x30B1C0 / 0x30B1D0) and tu_00245B90.c (`func_0030B0B0(T245XZ *p, u8 *s)`): a struct pointer
  for the point would need a cast at each call.
- **Step 3, `D_0039C568` into `include/effect.h`** (its owner: the file map's `.sbss` row
  0x39C518-0x39C590 is effect.c's): the three `extern int` copies (effect.c, tu_00210B60.c,
  tu_00221B50.c) dropped; tu_00210B60.c includes effect.h now.
- **Step 4, `include/tu_0027C110.h` (new):** `int func_0027FCE0(int j, int *out, int a2)`;
  tu_0027C110.c and tu_00329680.c include it (tu_00329680.c's copy had the same type).
- **Step 5, func_001A0580 into `include/types.h`** (after func_0019E2E0, its unit's other line;
  the function is asm, parked): `int func_001A0580(int p, int n, int f)`, the copies in
  ItemModel.c, StatePostBattle.c and tu_0017D360.c dropped (all the same type).
- **Step 6 (func_00118160 / func_001181A0 into a header of tu_00118010) was already done:**
  `include/tu_00118010.h` declares both since batch 265 and tu_00114ED0.c (the only C caller)
  includes it; no local copy is left.
- `docs/guide/headers.md`: two short rows and two descriptions (the new headers), the effect.h row
  and description, the types.h description.
- The edits were made with `scratch_b257f/edit_hdr.py` (drops single-line local declarations of
  named symbols and adds an include after types.h / macros.h / common.h, past a multi-line
  comment) - a one-off, not in `tools/`.
- `tools/check_parked.sh --triage` rebuilt `docs/parked_triage.md` (212 files with the new sc_ctrl
  one).

**Header steps left: none** of the item's six. Later candidates seen on the way (not in the
item): tu_00104290's upload-packet functions func_00104560 / 0x104640 / 0x104720 / 0x1048A0
(cmnparts.c, tu_00143B80.c keep `void *`; the definitions take `T104Up *`, which would have to
move into the header first); the 20-odd tu_00104290 functions types.h declares could move into
`include/tu_00104290.h` (every includer of types.h that calls them would need the header);
sc_ctrl.c / tu_00245B90.c's views of func_0030B0B0.

### Timing

- Commit 1 (the improved file and the guide): about 4 minutes from the first edit to `RESULT:`.
- Commit 2 (header step 1): about 5 minutes (`timing: configure 5 s, ninja 7 s, progress + units
  39 s, total 51 s`).
- Commit 3 (header steps 2-5): about 10 minutes of edits and checks, then the script.

### For the next review

- The item's six header steps are done; nothing in the build changed (no function added).
- Study 298 Part D's cheap lead on func_0018B1B0 (sy as a real variable, one 4-8-version sweep)
  is still open - a small study part.
