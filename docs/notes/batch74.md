# Batch 74: staging/StatePostBattle.c from scratch (harness only)

Scope: a from-scratch `staging/StatePostBattle.c` for StatePostBattle.c (text 0x22AF30-0x22FAA0,
19 functions, `config/file_map.csv` line 223; rodata 0x37BEA0-0x37C060, `.bss` 0x597C20-0x598480),
all 12 functions under 0x400 bytes ("draft all, compile once"), then the smallest large ones as
`tools/gen_variants.py` templates up to the cap (12 small + 4 large). Harness only: no `ninja` /
`configure.py`, nothing under `src/`, `include/`, `config/`, `tools/`. Scratch: `scratch_b74/`
(git-ignored): `StatePostBattle.s` / `rodata_0037BEA0.rodata.s` = copies of the unit's asm, `g1..g9.txt`
= compact asm, `t_*.c` = templates, `v_*.c` = variant files, `best_*.c` = the matched versions,
`putfn.py` / `unfn.py` (put a function from a file into the staging file in place of its tag or
placeholder / turn a tagged definition back into a placeholder line), `mwcc_pair.py` (below).

**Summary.** 11 of 19 functions MATCH in the official harness (5,808 of 19,312 bytes): 10 of the 12
small ones and the large func_0022CFA0 (0x4C0) and func_0022D460 (0x630). Three more are TRUE
matches that `tools/mwcc_try.py` reports as `MATCH* ... inconsistent: D_00597C20` because of a
harness bug (HI16/LO16 pairing, section "MATCH* artifact"; 3,536 bytes: func_0022C6A0 0x5E0,
func_0022CC80 0x320, func_0022F5D0 0x4D0). `tools/verify.sh` fails on MATCH*, so they are parked
(placeholders + `staging/nonmatching/StatePostBattle/`) until the harness is fixed. 2 really parked
(func_0022BD20 64.8%, func_0022BE00 85.0%), 3 large ones not attempted.
`tools/dk.sh python3 tools/mwcc_try.py staging/StatePostBattle.c --data` -> `11/11 match`, `data OK`
for jtbl_0037BEA0, "StatePostBattle.c" (0x37BF50) and jtbl_0037BF70; `tools/verify.sh
staging/StatePostBattle.c` -> VERIFY PASS; `tools/check_parked.sh staging/nonmatching/StatePostBattle`
-> 5 OK (64.8%, 85.0%, three MATCH*). About 45 harness runs.

The unit is the post-battle state (state 0x12 of the state table at .rodata 0x374588: init
func_0022D460, exit func_0022DA90, update func_0022DAF0, func_0022F5C0, draw func_0022F5D0). The
init loads five LINKDATA files (W.f1C .. W.f2C), takes each player's battle result (func_0022BC20
items, func_0022B7D0 / 0x22BB60 the item-kind score, func_0022AF30 / 0x22B490 the free-mode result
and money, func_0022B580 / 0x22B780 the Mugen result, the stage record D_004DEAB0 + 0x2150), the
update runs the result pages W.f04 (func_0022C3E0 picks the next page, func_0022CC80 / 0x22C6A0
the page handlers), the draw calls the page draw functions of tu_002C2160.

| addr | size | result | runs | what made it match |
|---|---|---|---|---|
| 0x22B490 / 0x22BB60 | 0xF0 / 0xC0 | MATCH | 1 | `while (n > 0) { k = n > 200 ? 200 : n; ...; n -= k; }`; the money clamp of sc_ctrl.c (`u64 s = D_004E0BF8[0] + (u64)c->f78; if (s > 9999999) ...`) |
| 0x22B580 | 0x200 | MATCH | 5 | `SpoE *const e = &W.e;` declared before `SpoSnap *const sn` (s1 / s0); statement order 01423 of a `//%%perm` (idiom 8); `e->f30 = ..; e->f34 = sn->money;` |
| 0x22B780 | 0x50 | MATCH | 1 | money clamp with `(u64)W.e.f30` |
| 0x22B7D0 | 0x390 | MATCH | 2 | `switch (p)` for the unit pointer (idiom 2), float clamp `v > m ? m : v` (idiom 3), `d->f58 + (d->f50 + d->f54)` |
| 0x22BC20 | 0x100 | MATCH | 2 | `SpoA *a = ...; int i; SpoAEnt *q;` (i before q); struct copies (idiom 9) |
| 0x22C3E0 | 0x2C0 | MATCH | 1 | C jump table jtbl_0037BEA0; `int p = W.p;` and the three record pointers initialised at their declarations |
| 0x22CFA0 | 0x4C0 | MATCH | 2 | else-if chain (idiom 6), `spo_dd()` / types.h `stg_cur()` |
| 0x22D460 | 0x630 | MATCH | 6 | literal "StatePostBattle.c" and jtbl_0037BF70 from C; record min / max (idiom 7) |
| 0x22DA90 / 0x22F5C0 | 0x60 / 0x10 | MATCH | 1 | |
| 0x22C6A0 | 0x5E0 | true MATCH (MATCH*) | 3 | 26-case switch for the table row, `int a = D_004E2DC4[0]; func_0017C2F0(3, a, stg_cur());` (idiom 5) |
| 0x22CC80 | 0x320 | true MATCH (MATCH*) | 3 | declarations b, d, q, buf (perm 1203); `case 4` stores W.f00 = 1 twice (in the arm and after) |
| 0x22F5D0 | 0x4D0 | true MATCH (MATCH*) | 3 | `func_002C2FA0(.., u32 e)` (idiom 4); two switches (the later one's jump table first) |
| 0x22BD20 | 0xE0 | PARKED 64.8% | 8 | the clamp's second division is CSE'd (below) |
| 0x22BE00 | 0xA0 | PARKED 85.0% | 7 | colouring of three temporaries (below) |

## The unit's .bss: one struct (the question of the queue item)

**Yes - the whole .bss 0x597C20-0x598480 is one object, and declaring it as one struct works.**
Evidence: every per-player array is reached from the FIRST label, `lui/addiu %lo(D_00597C20)` +
p * size + the member offset in the instruction (a[] at 0x94 / 0xC4 each, b[] 0x21C / 0x14C, c[]
0x4B4 / 0xA0, d[] 0x5F4 / 0x6C, pl[] 0x710 / 0x9A), and every other splat label of the range
(D_00597C24 .. D_00598474, 30 of them) is a constant member access `%lo(D_00597C20 + off)`, also
the pointer locals (`&W.e` = D_005982EC, `W.f844` = D_00598464, `&W.c[0]` = D_005980D4). So:
`typedef struct {...} SpoWork; extern SpoWork D_00597C20; #define W D_00597C20` (0x860 bytes, layout
in the staging file) and every access is a member. 14 functions match this way (11 + the three
MATCH* ones). A separate label for a member changes the code: func_0022CC80 with `u8 *const q =
D_00598464;` (incomplete or sized `[0x1C]`) came out one instruction shorter with another
schedule (`W.f844` gives the original). Batch 72's StatePreBattle (the next unit, its .bss right
after this one) matched with separate externs plus a view; this unit says the original is one
block per unit, probably the general rule for these State units (MWCC may pool a file's statics;
either way, one struct reproduces it).

## MATCH* artifact (harness bug; needs a tools/ fix)

The members from offset 0x3E0 on have `%hi` 0x5A, the lower ones 0x59 (the block straddles
0x598000). When a function holds the address of a high member while luis of low members are
pending (func_0022C6A0: `W.c[p]`; func_0022CC80 / 0x22F5D0: `W.f844`), the instruction stream
has `lui a3, %hi(W)`, `lui a1, %hi(W+0x844)`, `lui v1, %hi(W+0x18)`, `lw %lo(W+0x18)`, `addiu
%lo(W)`, `addiu %lo(W+0x844)`. `compare()` in `tools/mwcc_try.py` pairs each LO16 with the LAST
HI16 of the same symbol in offset order (`for j in sorted(rinfo)`, and the ELF reader stores
`sorted(rels)`), so it derives a wrong address for W from one pair and prints MATCH*.
What the build does: MWCC writes every HI16 directly followed by its LO16 in `.rel.text`
(`mips-linux-gnu-readelf -r` of the object: `0x04 HI16, 0x20 LO16, 0x0c HI16, 0x24 LO16, ...`), and
GNU ld pairs in table order: linking the kept object (`mwcc_try.py --keep`) with `mips-linux-gnu-ld
--defsym D_00597C20=0x597C20` gave `lui a3, 0x59`, `lui v1, 0x5A`, `lui a0, 0x59` = the original.
**Fix (3 lines, tools/ = real-build agent):** keep the relocations in table order (line 212:
`out[sym.name] = (body, rels)` instead of `sorted(rels)`) and iterate them in that order in
`compare()` (lines 274-275: `for j in [off // 4 for off, _t, _n in rels]:` with `t, name` taken from
that entry). `scratch_b74/mwcc_pair.py` is exactly this copy (`diff --strip-trailing-cr
tools/mwcc_try.py scratch_b74/mwcc_pair.py`: the three lines); with it a copy of the staging file
with all 14 functions in C says `14/14 match` and `data OK` for all seven C rodata items (the
three bodies put back with `scratch_b74/putfn.py`). The rmask / bad count do not depend on the
order. After the fix: move the three files' `//== best` bodies back in place of their
placeholders (they need nothing else: the prototypes and types are in the staging file).

## Parked (staging/nonmatching/StatePostBattle/, headers have the re-run command and the tries)

- **func_0022BD20** (rank up? 0xE0) 64.8%: the original computes `lv / 3` for the compare and the
  division AGAIN in the else arm of the clamp (`mult; mfhi; addu` reusing the magic constant, the
  level and the sign registers) - two divisions MWCC did not CSE. Every spelling (macro, if /
  else, `<=`, inlines on the record / the level / returning u8 or int, one inline call per use)
  CSE's them, 4 instructions short, and the final `slt` operands come out in other registers.
- **func_0022BE00** (item kinds, 0xA0) 85.0%: loop and store block exact (index loop with a
  body-local `SpoGet *e = &b->e[i];`), only three temporaries coloured differently (original
  `GS + id` in t0 = id's register, `e->v` in t2; ours t2 / t0 / t1). ~50 versions.
- func_0022C6A0 / func_0022CC80 / func_0022F5D0: true matches, see above.

## Promotion list (for the real-build agent)

0. First the `mwcc_try.py` fix above (else `tools/verify.sh` fails on the three MATCH* functions in
   src as it does in staging), then put the three bodies back into `staging/StatePostBattle.c`
   (or into `src/` after promote.py) and delete their parked files.
1. `config/units.csv`, between `im_manager` (0x223470-0x22AB40, rodata ends 0x37BEA0) and
   `StatePreBattle` (0x22FAA0, if batch 75 promoted it; else `tu_00236970`), rodata range in
   before configure:
   `StatePostBattle,c,0x22AF30-0x22FAA0,0x37BEA0-0x37C060,,`
   The range (all the unit's .rodata; refs: no other unit uses any item): jtbl_0037BEA0 (C,
   func_0022C3E0), jtbl_0037BEC0 (func_0022C6A0), jtbl_0037BF30 (func_0022CC80), "StatePostBattle.c"
   D_0037BF50 (0x12 + zero pad to 0x37BF70: the three `""` spimdisasm shows at 0x37BF64..6C are
   that padding; C, only func_0022D460), jtbl_0037BF70 (C, func_0022D460), jtbl_0037BFA0 /
   jtbl_0037BFC0 / jtbl_0037BFF0 (all three func_0022DAF0, asm), jtbl_0037C010 / jtbl_0037C030
   (func_0022F5D0: the second switch's table first, as MWCC emits it). Every item is a C item or a
   jump table of exactly one asm function (they migrate into the INCLUDE_ASM files), so no
   INCLUDE_RODATA. Not checked in a build (harness only; `--data` OK for the seven C items with
   all 14 functions in C). No .data / .sdata / .bss from C.
2. configure, `tools/dk.sh python3 tools/promote.py StatePostBattle` (8 placeholders: 3 `/* func_X:
   asm */` and 5 `/* func_X: asm -- PARKED ... */`, or 5 after step 0; the 19 functions are in
   address order, checked against the unit overview), `mv staging/nonmatching/StatePostBattle/*.c
   nonmatching/StatePostBattle/`.
3. `--data`, `ninja`. Expected +11 functions / 5,808 bytes (+14 / 9,344 with step 0).
4. **Outside users** (all functions global, no statics): the state table .rodata 0x37458C..0x37459C
   (func_0022D460, 0x22DA90, 0x22DAF0, 0x22F5C0, 0x22F5D0); every other function is called only
   from this unit (func_0022BE00, 0x22BEA0, 0x22C6A0, 0x22CC80 from the asm func_0022DAF0).
5. Headers / shared declarations (nothing changed in include/):
   - **Conflicts**: `func_00311E40(SpoPl *, int)` here, `(ShopPl *, int)` in StateShop.c,
     `(SpbPl *, int)` in staging/StatePreBattle.c - one 0x9A record type in types.h (or `void *`).
     `int func_001A4460(void)` here (its result is tested), `void` in StateBattle.c (which ignores
     it) - types.h with `int`, StateBattle.c should still match. `D_004CA8AC`: `u8 *[]` here and in
     sc_ctrl.c, `Obj4CA8AC *[]` in SeManager.c (old conflict).
   - Same types as existing local copies -> types.h: `extern u8 D_004E186E[]`, `int D_004E2FC8[]`,
     `int D_004E2F98[]` (sc_ctrl.c), `extern s16 D_004E0FF0[]` (SceneMugenSel.c), `int
     D_004E2E80[]` / `D_004E2E88[]` (staging/StatePreBattle.c), `void func_00352660(void)`
     (StateConfig.c), `void func_001A6FD0(void)` (StateDemo.c), `void func_00105670(u64 *)`
     (RelayCamera.c), `void func_002E60D0(int)` (StateShop.c defines it, global).
   - The inlines `mode_req` / `mode_step` are StateBattle.c's (same bodies; StatePreBattle has
     mode_req too) and `spo_dd` = StatePreBattle `spb_dd` = Field.c `stg_dd`: candidates for
     types.h with the next header clean-up.
   - Local only (one C user): the func_002C.... page / draw functions (tu_002C2160, asm),
     `func_001A0580` / `func_001A1B40` / `func_001A3880` / `func_001A7570` (asm), `func_00310830`,
     `func_0017C2F0`, `extern int D_005C50E0[] / D_005C50DC[] / D_005C50BC[]` (another unit's .bss
     right before ScenePreBattle's block), `D_005C5418` (= ScenePreBattle.c W.f328: a label, the
     second symbol is wanted), `D_004E0FF2` / `D_004E0FF9`, `SpoSnap D_004E235C` (D_004DEAB0 +
     0x38AC: the two players' characters before the battle and the money at +0x238).
   - Cast views: `SpoGs` / `SPOGS` over D_004DEAB0 (chara with the status block at +4, the stage
     records at 0x2150, the 4-byte records at 0x2548, pl[] with u16 f3E, f43D0[] (= StatePreBattle
     SpbMine), the dropped items at 0x43E0 and pick-ups at 0x4480) - a third local copy of the
     GameState extensions (ScenePreBattle PbGs, StatePreBattle SpbGs).
   - Names introduced here (checked against include/, src/, staging/: unused): `Spo*` types,
     `spo_dd`, `SPOGS`, `SPO_CLGT`, the macro `W` (unit-local as in ScenePreBattle.c).

## New idioms (verified here; copy into the guide's §6)

1. **A unit's .bss as ONE struct** (section above): the original reaches arrays from the first
   label and the other labels are members - `extern SpoWork D_00597C20;` and only member accesses.
   Watch the MATCH* artifact when the block straddles a 0x10000 boundary in %hi.
2. **`beq p, 1` before `beqz p`** for an if-chain on 0 / 1 = a `switch (p) { case 0: ..; case 1: ..; }`
   (the compare chain tests the cases in reverse source order; batch 72's idiom 10), func_0022B7D0.
3. **Float upper clamp `c.le.s v, m; bc1t` to the v arm, the m arm `b J; trunc` falling through** =
   `v > m ? m : v` (`v <= m ? v : m` gives `bc1f`); `#define SPO_CLGT(v, m) ((v) > (m) ? (m) : (v))`,
   func_0022B7D0 (five clamps).
4. **An int argument passed to a `u32` parameter is loaded before the others** (the conversion node
   is evaluated first; the mirror of batch 71's u32-global-to-int rule): func_002C2FA0's 5th
   parameter `u32 e` for the int W.f30 gave the original's `lw t0` first; with `int` 6 bad
   (func_0022F5D0; 9 type combinations in one run).
5. **A global loaded before an inline in a later argument**: `int a = D_004E2DC4[0];
   func_0017C2F0(3, a, stg_cur());` (batch 72's idiom 11 again; func_0022C6A0, both calls).
6. **Inner if-blocks that share the function's final `return 0`**: an else-if chain at the top
   level (`if (dd < 0xD) return ..; else if (dd == 0xD) { if (..) return 0x4B; if (..) return 0x4C;
   } else if ...` then `return 0;`); an own `return 0;` in each inner block adds a `b end; daddu
   v0, zero` stub per block (4 instructions; func_0022CFA0).
7. **Keep-min / keep-max with the store in both arms** (`sltu; beqz; b J; sw r / daddu; sw`, the
   field's address in its own register): `r->f4 = c->f80 > r->f4 ? c->f80 : r->f4;` - written with
   the record field as the RIGHT operand of the compare it is loaded first, as the original
   (`r->f4 < c->f80 ? ..` loads c->f80 first); records indexed as `SPOGS->f2150[k].f0` with `int k
   = stg_cur();` (a `SpoStg *r` pointer folds the offsets). A u8 / u8 compare that the original
   does with `sltu`: `(u32)c->f94 > r->f9` (func_0022D460).
8. **Stores through one pointer from loads through another: permute whole statements, copy block
   included** - func_0022B580's 15 stores matched only with the order f04, f08, the 7-word copy,
   `f38 = f3C = d`, f28 (1 of 120; the copy kept as the last item it stays 7 bad).
9. **Align-1 struct copies**: a 0x14-byte record (`SpoDrop r = SPOGS->f43E0[i];`) is a count loop
   of 10 with two `lb` / two `sb` per pass, a 0x13-byte one (`q->it = r.it;`) one byte per pass
   (func_0022BC20). The compare after it reads one field of the copy and the same field of the
   source (`r.owner == p && SPOGS->f43E0[i].owner != 2`).
10. **`(u8)(x & 0x80)` gives the double `andi 0x80; andi 0xFF`** before an `or` (func_0022BE00).

## What remains (8 functions, 13,504 bytes; 3 of them only wait for the harness fix)

- True matches waiting for the harness fix: func_0022C6A0, func_0022CC80, func_0022F5D0.
- Parked: func_0022BD20 (0xE0), func_0022BE00 (0xA0).
- Not attempted: func_0022AF30 (0x560, FPU: free-mode result - 9 floats from func_00310BC0, money,
  rank 0..4 by thresholds, D_004E18C5 multiplier; only caller func_0022D460), func_0022BEA0 (0x540:
  builds the 41-entry pick-up list b[p] - an unrolled init loop storing `n = 0` in every pass, a
  sorted insertion with 8-byte record shifts through float registers; only caller func_0022DAF0),
  func_0022DAF0 (0x1AD0, the update: 116 calls, three jump tables).
- **Suggested next group**: func_0022AF30 and func_0022BEA0 as templates (the record types are in
  the staging file), func_0022DAF0 last (a phase switch: the store_decode / case-split method of
  batch 71).

## For the next review

- **NEEDS a tools/ fix: `mwcc_try.py` HI16/LO16 pairing** (section above). It blocks three true
  matches here and will hit every unit whose struct-declared block straddles a 0x10000 %hi
  boundary (StatePreBattle's block 0x598480-0x598CA0 does not; any unit-wide struct near an
  0x?8000 address can). Suggested for batch 75 or 77 (before this unit's promotion); 3 lines, the
  copy is `scratch_b74/mwcc_pair.py`. Also note for the reread study's caveat (docs/notes/
  reread_study.md §4 "one unverified caveat"): it happens, and the real build (GNU ld) is fine.
- **One struct per State unit .bss** (the question asked): confirmed here; worth applying when
  StatePreBattle is promoted (batch 75 keeps batch 72's separate externs, which match too) and
  for StateTreasures (batch 78).
- The two real parks are one MWCC detail each (CSE of a duplicated division; three temporaries'
  colouring) - candidates for batch 76's scheduling / colouring study list.
- types.h / SceneTitle.h / font.h were modified in the working tree by batch 73 while this batch
  ran; the staging file compiles and matches with the working-tree headers at commit time.
