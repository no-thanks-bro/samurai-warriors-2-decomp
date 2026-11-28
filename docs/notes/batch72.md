# Batch 72: staging/StatePreBattle.c from scratch (harness only)

Scope: a from-scratch `staging/StatePreBattle.c` for StatePreBattle.c (text 0x22FAA0-0x234E40, 27
functions, `config/file_map.csv` line 224), all functions under 0x400 bytes smallest first ("draft
all, compile once"), then the smallest large ones as `tools/gen_variants.py` templates up to the
cap. Harness only: no `ninja` / `configure.py`, nothing under `src/`, `include/`, `config/`.
Scratch: `scratch_b72/` (git-ignored; `StatePreBattle.s` / `rodata_0037BEA0.rodata.s` = copies of
the unit's asm, `g1..g7.txt` = compact asm, `refs.txt` = callers, `t_*.c` = the gen_variants
templates, `v_*.c` = variant files, `mkstage.py` = makes `scratch_b72/stage.c`, a copy of the
staging file with a tagged empty stub in place of one placeholder, so `--variants` can run on a
function that is still a placeholder: `tools/dk.sh python3 scratch_b72/mkstage.py func_X 0xaddr
"void func_X(int p)" scratch_b72/stage.c`).

**Result.** 18 of 27 functions MATCH in the harness (6,448 of 21,408 bytes): all 17 functions
under 0x400 bytes and func_00231540 (0x490). 2 parked (func_00231C50 0x410 92.7%, func_00232CF0
0x430 96.2%), 7 large ones not attempted (cap: 17 small + 3 large).
`tools/dk.sh python3 tools/mwcc_try.py staging/StatePreBattle.c --data` -> `18/18 match`, `data
OK` for "StatePreBattle.c" (0x37C0A0) and jtbl_0037C0C0; `tools/verify.sh
staging/StatePreBattle.c` -> VERIFY PASS.

The unit is the pre-battle state (state 0x11 of the state table at .rodata 0x374564: init
func_00233C50, func_002340B0, update func_00234480, func_00234570, func_00234DB0, func_00234E10).
It loads / frees ScenePreBattle's files and lists (func_002CF960 / 0x2CFD40 / 0x2CF860 /
0x2CEF70 / 0x2CF4C0 get pointers into this unit's .bss) and runs the briefing menu: func_00234160
dispatches on the page D_00598B00 (jtbl_0037C0C0, 11 pages) to the page handlers (pad input
through types.h's `padn_trig` / `pad_trig`, the StateShop / StateBattle shapes).

The first compile of the 17 small drafts matched 10; about 45 harness runs in all (12 + 12 on the
two parked functions).

| addr | size | result | runs | notes |
|---|---|---|---|---|
| 0x22FAA0 | 0x70 | MATCH | 1 | request store + two `if`s |
| 0x230800 | 0x100 | MATCH | 1 | `D[(p + 1) % 2]`, StateBattle's `mode_req()` |
| 0x231450 | 0xF0 | MATCH | 1 | `int t = padn_trig(k);` with k uninitialised for p > 1 |
| 0x231540 | 0x490 | MATCH | 4 | idioms 7 (volatile cursor byte), 8 (store order, 40 of 120 match); the focus block written out three times |
| 0x2319D0 / 0x231AD0 | 0x100 | MATCH | 2 | identical bodies; idiom 2 (an unused `pad_rep()`) |
| 0x231BD0 | 0x80 | MATCH | 1 | recursive key compare (`SpbRec *`) |
| 0x2336A0 | 0x3C0 | MATCH | 4 | idiom 5 (mode re-read through `D_004DEAB0.f4310`, `s->f10 = s->f00 = T[k]`) |
| 0x233A60 | 0x1F0 | MATCH | 2 | idiom 9 (store pairs), C literal "StatePreBattle.c" |
| 0x233C50 | 0x310 | MATCH | 3 | idioms 10 / 11, Field.c's `stg_dd()` arm order |
| 0x233F60 / 0x2340B0 | 0x150 / 0xB0 | MATCH | 1 | `void *c = D_0039C840;` before the first test; `cur == 7 \|\| cur == 8` |
| 0x234160 | 0x320 | MATCH | 2 | C jump table jtbl_0037C0C0; idioms 1 / 4 (96 versions in one run) |
| 0x234480 | 0xC0 | MATCH | 3 | idiom 3 (`return spb_wait();`) |
| 0x234540 / 0x234570 / 0x234DB0 / 0x234E10 | 0x30-0x60 | MATCH | 1 | `switch (D_004E2F7C[0]) { case 0: case 2: ...; case 1: ...; }` |
| 0x231C50 | 0x410 | PARKED | 12 | 92.7%, two loop IVs coloured differently (below) |
| 0x232CF0 | 0x430 | PARKED | 12 | 96.2%, load order / bne operands of two compares (below) |

## Types and data decided up front

- **.bss 0x598480-0x598CA0** (37 labels): kept as **separate externs** (incomplete arrays, they
  are lui-addressed; every store of func_00233A60 has its own `lui`, and its store order matched
  so). The objects: D_00598480 (0x1C0, ScenePreBattle's side lists), `SpbTeam D_00598640` (0x464
  = ScenePreBattle's PbTeam), D_00598AA4 (0x5C, PbFiles), `int D_00598B00 / B04 / B08 / B0C`
  (page, last request, sub-state, menu player), `void *D_00598B10 / B14 / B18` (LINKDATA 1/0x29,
  0x2B, 0x3B), `SpbPl D_00598B1C[2]` (0x9A each = StateShop's ShopPl; D_00598BB6 = [1],
  D_00598BB4 = [0].n), the lists D_00598C50 (+ count C58) / C5C / C68 (+ C6B / C6C), the bytes
  C70..C7B / C7D, `int` C80 / C84 / C88, `int D_00598C8C[2]` (C90 = [1]).
  **The original's .bss is probably one static struct**: func_00231C50 reaches D_00598B1C[p].n as
  `%lo(D_00598480) + p * 0x9A + 0x734`. A cast view of the first object covers that:
  `SpbBss` / `#define SPBV ((SpbBss *)D_00598480)` (members f680..f68C, f690[3], pl[2]); it is
  also the second symbol func_00232CF0 needs (idiom 7).
- **Game state** through a cast view `SPGS` (`SpbGs` = ScenePreBattle.c PbGs: SpbChara chara[0x24]
  with the item list f2C[8] (SpbItem 0x13: id, f1, k[8], v[8], f12) and fC4, GsPlayer pl[2],
  SpbMine f43D0[2]); `D_004E2E80` / `D_004E2E88` (= f43D0[0] / [1].f0) as own externs where the
  original folds them; the E3090() records of types.h (StateConfig's k / v select, unchanged).
- **The camera at 0x5F3BB0** (`SpbCam`, owner asm: QVec f00 / f10, f34 / f38, f50 sub-object,
  fA0..fAC floats, fB0 / fB4, fB8 = D_005F3C68) and `SpbObj D_005F3C70` (QVec at 0x1D0); the player
  flag records `SpbPlF` over types.h's `D_0058DBA0` (0x290 each, bit 2 of byte 0x283).
- **Rodata**: "StatePreBattle.c" D_0037C0A0 (only user func_00233A60) and jtbl_0037C0C0 (only user
  func_00234160) come from C. The stage tables D_00399710 / D_00399B00 / D_00399DA0 / D_00399EA0
  (another unit's .rodata) and the message table D_00388EC0 (types.h) are externs.
- **Linkage**: no statics (no C caller keeps registers across a same-unit call); everything
  global.

## Parked (staging/nonmatching/StatePreBattle/, each header has the re-run command and the tries)

Both files check against `scratch_b72/stage.c` (made with `mkstage.py`); `tools/check_parked.sh`
cannot run them in staging (the batch 70 issue: the function is a placeholder comment).

- **func_00231C50** (0x410, sorts a player's item list by 11 keys, func_00231BD0 compares) 92.7%:
  structure, frame and every load / store exact; left are register colours only: the 11-key
  clear loop's counter and pointer IV swapped (t2 / t3), and the copy-back loop computes
  `&gc->fC4` before its guard instead of after. The count read through `SPB_N(p)` (the struct
  view) in every loop was the step from 52.7% to 89.6%.
- **func_00232CF0** (0x430, menu page 9: the item choice) 96.2%: the X arm's "is it my item"
  compare loads the cursor byte before the player word (the original the other way round), and
  the triangle arm has `bne v1, v0` for `bne v0, v1`; about 100 compiled spellings of the two
  compares (locals for either operand, both orders, int / u8; 5 runs) did not give both.

## Promotion list (for the real-build agent)

1. `config/units.csv`, between `im_manager` (0x223470-0x22AB40) and `tu_00236970` (0x236970;
   StatePostBattle 0x22AF30-0x22FAA0 is not C yet), rodata range in before configure:
   `StatePreBattle,c,0x22FAA0-0x234E40,0x37C060-0x37C0F0,,`
   The range: jtbl_0037C060 (0x40, 13 words + 3 zero words; its only user is the asm
   func_0022FB10 -> migrates into that function's INCLUDE_ASM file), "StatePreBattle.c" (0x11 +
   pad to 0x37C0C0; C literal, only func_00233A60), jtbl_0037C0C0 (0x2C + 4 zero bytes; C jump
   table, only func_00234160). refs.py: no other unit uses any of them. If configure rejects a
   range that ends inside the unit's rodata (the asm tables jtbl_0037C0F0 / jtbl_0037C120 of
   func_002345D0 and the big tables follow at 0x37C0F0), the alternative is `0x37C0A0-0x37C0F0`
   (starts after the asm table). Not checked in a build (harness only). No .data / .sdata / .bss
   from C.
2. configure, then `tools/dk.sh python3 tools/promote.py StatePreBattle` (9 placeholders: 7
   `/* func_X: asm */` and 2 `/* func_X: asm -- PARKED ... */`; the 27 functions are in address
   order, checked against the unit overview). Then `mv staging/nonmatching/StatePreBattle/*.c
   nonmatching/StatePreBattle/`.
3. `--data` on the new file, then `ninja`. Expected +18 functions / 6,448 bytes.
4. **Outside users** (all functions global): the state table in .rodata 0x374568..0x374584
   (func_00233C50, 0x2340B0, 0x234480, 0x234570, 0x234DB0, 0x234E10; no other caller). All other
   functions are called only from this unit (refs.py, scratch_b72/refs.txt).
5. Headers / shared declarations (nothing changed in include/; each is a second C user of a local
   declaration unless marked):
   - **ScenePreBattle.c's six functions** called here are declared `void *` here
     (`func_002CEF70(void *t)`, `func_002CF4C0(void *s)`, `func_002CF860(void *l)`,
     `func_002CF960(void *f)`, `func_002CFD40(void *f)`, `func_002CDBF0(int)`); ScenePreBattle.c
     defines them on its local PbTeam / PbSide / PbList / PbFiles. For ScenePreBattle.h: incomplete
     tags (`struct PbTeam;` ...) and casts at the calls here (same code), or the record types into
     the header (SpbTeam here = PbTeam; the others are passed as byte arrays).
   - `extern int D_005C5420[4]` (ScenePreBattle's W.done at 0x330 of its work block; tu_002BBF00.c
     has the same declaration) -> ScenePreBattle.h.
   - `void func_00355010(int, int)` (SceneLoading.c defines; StateDemo.c has the same local copy)
     -> SceneLoading.h.
   - tu_0023C8C0 (C unit): `void func_002406C0(void)` (C), `func_002406E0` / `func_002401F0` /
     `func_0023FD00` (asm, void) and `int func_00240230(void)` (asm), plus tu_0023C8C0.c's own local
     `func_0034C130` -> a new tu_0023C8C0.h (or keep local: only this unit).
   - **Conflict**: `func_00311E40(SpbPl *, int)` here, `(ShopPl *, int)` in StateShop.c (same 0x9A
     layout); `func_00311EE0(u8 *)` / `func_00311F70(u8 *)` / `int func_0030B810(int, u8 *, u8 *,
     u8, u8)` are the same as StateShop.c's -> types.h with `void *` for the record (or one record
     type `ShopPl` in types.h).
   - Same types as existing local copies: `func_001D83F0(void)` (StateBattle.c),
     `func_0019E2E0(int)` / `func_001A4910(int)` (StateDemo.c), `char *func_0019D120(char *, int)`
     (staging/SceneCharaSel.c), `extern u8 D_004E5BCC[]` (SceneChapterTitle.c) -> types.h.
   - Local only (one C user): `func_0034CC10(int)`, `func_0019E7D0(int, int)`,
     `func_0019EFC0(int)`, `func_0034BED0` / `func_0034BE10(void *, void *, f32)` /
     `func_0034BB30(void *, void *, int, f32)` (tu_0034B300), `func_001B6660(int, int)`,
     `func_001A4800(int, int)`, `extern void *D_0039C840` (.sbss), `D_005F3BB0` / `D_005F3C70`,
     `D_004E2E80` / `D_004E2E88`, the four .rodata stage tables, the whole .bss.
   - Cast views that duplicate other units' local views: `SpbGs` = ScenePreBattle.c PbGs (chara
     0x24 x 0xEC, pl at 0x4340, f43D0 at 0x43D0); `SpbItem` = PbItem with named bytes; `SpbChara` =
     PbChara. A shared GameState extension (types.h `GameChara.f2C` as an item array, `GameState`
     with f43D0[2]) would replace three local copies.
   - Names introduced here (all checked against include/, src/, staging/: unused): `Spb*` types,
     `spb_*` inlines, `SPGS`, `SPBV`.

## New idioms (verified here; copy into the guide's §6)

1. **A store the original makes twice** (`if (A && !B) X = 2;` then `X = 2;` unconditionally:
   `li; sw` in the if and again after it): plain C drops the first. Write the second as
   `*(volatile int *)D_00598B08 = 2;`, or the first through a second symbol for the address
   (`D_00598B00[2] = 2;`) - both MATCH (func_00234160).
2. **An empty `beqz a0` after a pad select** (`beqz a0, L; andi a1, v1, 0xFFFF` with L the next
   instruction): the residue of an unused `pad_rep()` after `pad_trig()` - pad_rep's first test
   reuses pad_ok's `f18 & 1` in a0, everything else is dropped: `t = pad_trig(); r = pad_rep();`
   with r unused (func_002319D0 / 0x231AD0; StateConfig 0x1EB250 shows the used form).
3. **Two `return 1;` that join before a `b epilogue; ld ra`** (`b J; li v0, 1` / `li v0, 1` / `J: b
   end; ld ra`): an inline with the two returns, called as `return spb_wait();`, then the
   `switch` with `return f();` arms and a final `return 1;` (func_00234480; v0 = 1 from the
   switch's compare is the default's return value).
4. **Which branch to a shared `li v0, 1` takes the delay fill (more)**: an inner switch case whose
   body is an `if` with a call must NOT have its own `return 1;` - then its branch is the first
   into the shared block and takes the fill, as in the original; with the return a later case's
   `b` takes it (func_00234160). Also fixed a whole-function register shift (k / v / the constant 1).
5. **A mode word read again after each group of pointer stores** (func_002336A0: one `lw` of
   D_004E2DC0 per pair of stage lookups, a new one after the stores): the stage inline reads the
   mode as `D_004DEAB0.f4310` (a struct member: killed by the stores through `s`); the two lookups
   of a group go into locals before the group's stores (`f32 y = T[dd()].y; f32 x = T[dd()].x;`).
   A 16-byte copy into two members with one `lq` and two `sq`: `s->f10 = s->f00 = T16[dd()];`
   (a QVec local costs a 16-byte stack slot; `s->f00 = s->f10 = ...` swaps the stores).
6. **A count reached through a view of the unit's first .bss object, re-read after every loop**
   (`addiu s2, v1, 0x734` with v1 = `%lo(D_00598480) + p * 0x9A`, then `lbu 0(s2)` before each
   loop): every read as the view expression `((SpbBss *)D_00598480)->pl[p].n` - MWCC CSE's the
   address into s2 but loads again; a `u8 *pn` pointer local merges the loads across the loops
   (func_00231C50, 52.7% -> 89.6%).
7. **A global read again with nothing in between** (the original loads it twice, ours CSE's it):
   a second symbol for the first read (`SPBV->f68C` for D_00598B0C, func_00232CF0) or a volatile
   read where the second use is a call argument (`t->f461[*(volatile u8 *)D_00598C75]`,
   func_00231540: the first read for `MIN(c, 11)` through a block local `c`).
8. **A 5-statement store block whose temporaries come out swapped** (`lq a1` / `li a0, 1` vs ours
   `lq a0` / `li a1, 1`): a `//%%perm` of the block - 40 of 120 orders MATCH (`f38; f34; f00 =
   o->f1D0; D_00598C84 = 1; f10 = v;`), func_00231540.
9. **Constant stores to separate lui-addressed globals come out in swapped pairs** (source a, b ->
   stores b, a): func_00233A60's original order 5BCE, B0C, 5BCC, B04, B00, C7D, B08 came from the
   natural source order 5BCE, 5BCC, B0C, B00, B04, B08, C7D (the C72..C7B pairs likewise).
10. **A switch whose compare chain tests 3 before 2**: write `case 2:` before `case 3:` (the chain
    tests the cases in reverse source order; batch 59 saw the same with 9 / 8), func_00233C50.
11. **A global loaded before an inline that computes the next argument**: `int a = D_004E2DF0[0];
    func_00355010(a, spb_dd());` (as one expression the inline's loads come first; func_00233C50).
12. **A compare constant reused for a store**: `if (D == 0) mode_req(3); else if (D == 1)
    mode_req(4);` - the 4 is the `v == 4` compare's register (`sw v1, next` with no `li`); reading
    the asm as `mode_req(3)` twice is the trap (func_00234160).

## What remains (9 functions, 14,960 bytes)

- Parked: func_00231C50 (0x410), func_00232CF0 (0x430).
- Not attempted: func_0022FB10 (0xCF0, VU0 + FPU, 39 calls, jtbl_0037C060: the menu set-up per
  page), func_00230900 (0x630, page 0, int result), func_00230F30 (0x520, page 1), func_00232060
  (0x520, page 7, calls the parked func_00231C50, uses D_00598480 / D_00598BB4), func_00232580
  (0x770, page 8, 38 uses of D_00598C74), func_00233120 (0x580, page 10), func_002345D0 (0x7E0,
  the draw; jtbl_0037C0F0 / jtbl_0037C120).
- **Suggested next group** (templates from the first draft): the menu pages func_00230F30,
  func_00233120, func_00232060 (same pad / cursor shapes as func_00231540 / 0x232CF0: `padn_trig` /
  `padn_rep`, `(c + n - 1) % n` steps, func_0030B810), then func_00230900 and func_00232580.
  func_002345D0 next (with it in C the rodata range can grow to 0x37C060-0x37C150: its two jump
  tables), func_0022FB10 (VU0) last.

## For the next review

- **check_parked.py and staging placeholders** (open since batch 70): I used a scratch copy with a
  tagged empty stub (`scratch_b72/mkstage.py`, 10 lines) for every large-function run and for the
  parked re-checks. Moving that into `mwcc_try.py` (accept the placeholder comment as the
  insertion point) would save each harness agent the detour; batch 73 has the check_parked part.
- **The unit's .bss is probably one static struct** (idiom 6): separate externs matched in 17
  functions, and the view covers the one function that needs the struct addressing. Worth a look
  when StatePostBattle (0x597C20-0x598480, right before it) is written: if it shows the same,
  "one struct per unit .bss, separate labels only where splat split it" may be the general rule
  for these State units.
- **types.h changed under me** (batch 71's working tree: SceneTitle.h / types.h edits) - the
  staging file compiles and matches with the working-tree headers at the time of the commit.
- The two parked functions are each one MWCC scheduling / colouring detail away (like batch 70's);
  a small study of "which of two independent load chains MWCC issues first" would cover
  func_00232CF0 and batch 70's func_002AB6A0.
