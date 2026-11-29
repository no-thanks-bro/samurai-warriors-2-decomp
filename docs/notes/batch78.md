# Batch 78: staging/StateTreasures.c from scratch (harness only)

Scope: a from-scratch `staging/StateTreasures.c` for StateTreasures.c (text 0x1EE660-0x1F0AA0, 17
functions, `config/file_map.csv` line 183; rodata 0x37B110-0x37B340, `.bss` 0x582A40-0x582B70), all
15 functions under 0x400 bytes ("draft all, compile once"), then the two large ones as
`tools/gen_variants.py` templates (the unit has only two, so the cap is 15 small + 2 large). Harness
only: no `ninja` / `configure.py`, nothing under `src/`, `include/`, `config/`, `tools/`. Scratch:
`scratch_b78/` (git-ignored): `StateTreasures.s` / `rodata_0037B110.rodata.s` = copies of the unit's
asm, `g_0x*.txt` = compact asm per function, `c_0x*.txt` = the callees' asm (parameter widths),
`refs_*.txt`, `t_*.c` = templates, `v_*.c` = variant files, `best_1EED10.c`.

**Summary.** 16 of 17 functions MATCH in the harness (7,552 of 9,280 bytes): all 15 small ones and
the large func_001EF4C0 (0x430). 1 parked: func_001EED10 (0x6C0) 99.5% (3 bad, one block's load
order / lui registers). The first compile of the 15 small drafts matched 14; the 15th
(func_001EE6F0) was one swapped store pair (`MATCH*`), fixed in the second run.
`tools/dk.sh python3 tools/mwcc_try.py staging/StateTreasures.c --data` -> `16/16 match`, `data OK` for
jtbl_0037B110, jtbl_0037B140, "StateTreasures.c" (0x37B2C0), jtbl_0037B2E0, jtbl_0037B300,
jtbl_0037B320; `tools/verify.sh staging/StateTreasures.c` -> VERIFY PASS; `tools/check_parked.sh
staging/nonmatching/StateTreasures` -> 1 OK (99.5%). About 23 harness runs (14 of them on the parked
function).

The unit is the treasures state (state table entry at .rodata 0x3745F8..0x37460C: init
func_001F0120, exit func_001F0410, update func_001F0490, func_001F06A0 (empty), draw func_001F06B0).
The init loads eight LINKDATA files (1/0x29, 0x38, 0x2E, 0x2B, 0x3A, 0x3C, 0x30, 0x3D), builds two
character lists (W.list[0] by func_001F0060 from the bit array D_004DEAB0.flags (ids 0..25 without 6
and 12, then 0x1A); W.list[1] by func_00318330 of tu_00315390, asm), counts each character's items
(W.cnt[i]: items with id < 0x7F among GameChara + 0x2C's eight 0x13-byte records) and starts page 0.
The update runs the sub-state W.f104 (0 wait for tu_0034D1E0, 4 switch page via func_001EE6F0, 2 leave
the state via the mode block) and the page's input handler (W.f0FC: page 0 menu func_001EEB30, 1
func_001EF990, 2 func_001EF3D0, 3 func_001EF8F0, 4 func_001EED10, 5 func_001EFBD0 (8-column grid), 6
func_001EFE30 (3-column grid), 7 func_001EF4C0 (a two-digit number)). func_001EE660 requests a page,
func_001EE980 scrolls a list (W.f124 position, W.f123 window). The pages are drawn by tu_0034D1E0
(asm; func_0034E960 .. func_00352320) with a help line from the message table D_00388EC0.

| addr | size | result | runs | what made it match |
|---|---|---|---|---|
| 0x1EE660 | 0x90 | MATCH | 1 | `switch (k)` with empty `case 0..4, 6, 7: break;` for the 9-entry table (guide "Empty cases make the jump table") |
| 0x1EE6F0 | 0x290 | MATCH | 2 | jump table cases in body order 0, 1, 2, **7**, 3, 4, 5, 6 (case 7 written between 2 and 3); case 1's stores in store order `f123, f122, f124, f125, f127` (the natural f122-first order gave MATCH* = a swapped pair) |
| 0x1EE980 | 0x1B0 | MATCH | 1 | types.h `pad_rep()`; `W.f124 < l->n - 1` (slt at), `W.f123 < 5`; two `return 1;` |
| 0x1EEB30 | 0x1E0 | MATCH | 1 | `int t = pad_trig(); int r = pad_rep();` (the used form: pad_rep reuses pad_ok's `f18 & 1` in a0); `(W.f122 + 5) % 6` |
| 0x1EF3D0 / 0x1EF8F0 | 0xF0 / 0xA0 | MATCH | 1 | else-if chains on pad_trig() |
| 0x1EF990 | 0x240 | MATCH | 1 | `if (W.f127) {..} else if (t & 0x40) ..` |
| 0x1EFBD0 | 0x260 | MATCH | 1 | empty first arm `if (t & 0x40) { } else if ..`; the odd double bound `W.f122 < 0x2E && W.f122 < 0x30` is the original's; signed `c % 8` of `int c = W.f122` |
| 0x1EFE30 | 0x230 | MATCH | 1 | as 0x1EFBD0, `W.f122 % 3` directly (signed `div`) |
| 0x1F0060 | 0xC0 | MATCH | 1 | `D_004DEAB0.flags[i >> 3] & (u8)(1 << (i % 8))` (types.h member), `i != 12 && i != 6`, `l->id[l->n] = i; l->n++;` (n re-read after the store) |
| 0x1F0120 | 0x2F0 | MATCH | 1 | literal "StateTreasures.c" and the lines 0x343..0x34A; the count loop `TrItem it = TRGS->chara[i].it[j]; if (it.id < 0x7F) W.cnt[i]++;` (0x13-byte align-1 copy = MWCC's `lb/sb` count loop) |
| 0x1F0410 | 0x80 | MATCH | 1 | |
| 0x1F0490 | 0x210 | MATCH | 1 | `switch (W.f104)` compare chain 5, 2, 4, 3, 0 = source order `case 0, 3, 4, 2, 5` (reverse), cases 3 / 5 `break;`; `if (!ready_4E5BCE() && !func_0017C020()) mode_step();` (StateBattle.c's inline); the page switch with case 7 between 2 and 3, all `break;` and one final `return 1;` |
| 0x1F06A0 | 0x10 | MATCH | 1 | empty |
| 0x1F06B0 | 0x3F0 | MATCH | 1 | two switches on W.f0FC (case 7 between 2 and 3 in both; the later switch's jump table first in .rodata), inner `switch (W.f127) { case 0: .. case 1: .. }` |
| 0x1EF4C0 | 0x430 | MATCH | 1 | template, 3 versions: `W.f126 = W.f122 / 10; W.f122 = 0xFF;` (the 0xFF store is scheduled first by itself); the redundant inner `if (W.f127)` of the 0x4000 arm |
| 0x1EED10 | 0x6C0 | PARKED 99.5% | 14 | below |

## Types and data decided up front

- **.bss 0x582A40-0x582B70 is ONE struct** (`TrWork W` = `extern TrWork D_00582A40; #define W
  D_00582A40`, 0x130 bytes): func_001F0120 reaches the per-character counts as `%lo(D_00582A40)` + i +
  0x108 (W.cnt[i], inside splat's 0x1E-byte label D_00582B44), and every other label of the range is a
  constant member (D_00582AAC = list[1], D_00582B14 = list[1].n, D_00582B18..B34 the eight file
  pointers, B38 / B3C / B40 / B44 words, B62..B67 bytes). All 16 functions match this way - the third
  State unit confirming batch 74's rule. Layout: `TrList list[2]` (`int id[0x1A]; u8 n;`, 0x6C),
  `void *f0D8..f0F4`, `int f0F8` (scroll direction), `f0FC` (page), `f100` (requested page), `f104`
  (sub-state), `u8 cnt[0x1A]` (0x108), `u8 f122` (cursor), `f123`, `f124` (list position), `f125`,
  `f126`, `f127` (sub-page flag), pad to 0x130. The block does not straddle a 0x10000 %hi boundary
  (all %hi 0x58), so no MATCH* risk from the pairing. No other unit uses any label of the range
  (grep of `asm/`: only asm/StateTreasures.s).
- **Game state**: `D_004DEAB0.flags[]` (types.h member) for the bit array at 0x2144; the item records
  through a cast view `TRGS` (`TrGs { TrChara chara[0x24]; }`, `TrChara` = pad 0x2C + `TrItem it[8]`).
  **Missing in types.h** (for batch 79): GameChara's item list at 0x2C as an array of 8 records of
  0x13 bytes (id, f1, k[8], v[8], f12 = StatePreBattle.c SpbItem / ScenePreBattle.c PbItem). Tested:
  a stand-in extern of the struct type (`extern TrGs D_004DEAB0x; D_004DEAB0x.chara[i].it[j]`) also
  MATCHES func_001F0120, so a direct `GameChara` member will work here; the form
  `((TrItem *)&D_004DEAB0.chara[i].f2C)[j]` (cast of today's u8 member's address) does NOT (3 bad).
- Externs of other units: `D_005F41F8` (tu_0034D1E0 .bss word: nonzero while its page change runs;
  `extern int []`), `D_0039A000` (`u8 [][7]`, the treasure table: [k][0] count, [k][1..] ids; splat
  labels D_0039A001 / D_0039A0A8 / D_0039A0A9 are folded offsets of it), `D_004E187F` (`u8 []` bit
  array, one bit per treasure id). Their other users are asm only (tu_0017B170_gs_dma, tu_0028AFD0,
  tu_0034D1E0); no C file declares them. D_005EC5D8, D_00388EC0, D_0039C894 / MODE_NONE,
  D_004E5BCE: types.h.
- **Linkage**: no statics (no caller keeps a register across a same-unit call); everything global.
- Parameter widths of the tu_0034D1E0 callees from their entry code: func_0034E960(void *, u8)
  (`andi a1`), func_0034F3C0(.., u8 (sb t2), u8 (andi t3), u8 stack (lbu)), func_0034FA70(int, u8)
  (returns int); the 0x30-byte wrappers func_00351E50 / 0x351E20 / 0x351DF0 pass everything through
  (declared with the caller's types). All matched with the declarations in the staging file.

## Parked (staging/nonmatching/StateTreasures/, header has the re-run command and the tries)

- **func_001EED10** (page 4, 0x6C0) 99.5%: everything exact except one block after the
  func_0034FA70 call, where the original issues the index chain first (`lui v0, %hi(W.f124); lui v1,
  %hi(W.f122); lbu v0, W.f124; lbu a0, W.f122; sll v0, v0, 2`) and ours the cursor byte first.
  Pinning the index load (volatile, or the two-definition form) gives the original order but swaps
  the two lui registers (5 bad). It is the batch 76 scheduling class with a colouring twist: the
  pinned value becomes a variable with its own register, where the original's is a temporary.

## Promotion list (for the real-build agent)

1. `config/units.csv`, between `StateConfig` (0x1EA370-0x1EE660, rodata ends 0x37B110) and
   `MovieTelop` (0x1F0AA0, rodata 0x37B340), rodata range in before configure:
   `StateTreasures,c,0x1EE660-0x1F0AA0,0x37B110-0x37B340,,`
   The range is all of the unit's .rodata (refs.py: no other unit uses any item): jtbl_0037B110 (C,
   func_001EE660), jtbl_0037B140 (C, func_001EE6F0), jtbl_0037B170 / jtbl_0037B1E0 / jtbl_0037B250
   (the parked func_001EED10's three tables, its later switch's first; they migrate into its
   INCLUDE_ASM file), "StateTreasures.c" D_0037B2C0 (0x11 + zero pad to 0x37B2E0: the three `""`
   spimdisasm shows at 0x37B2D4..DC are that padding; C, only func_001F0120), jtbl_0037B2E0 (C,
   func_001F0490), jtbl_0037B300 / jtbl_0037B320 (C, func_001F06B0, the second switch's table
   first). Every item is a C item or a jump table of exactly one asm function, so no INCLUDE_RODATA.
   Not checked in a build (harness only). No .data / .sdata / .bss from C.
2. configure, `tools/dk.sh python3 tools/promote.py StateTreasures` (1 placeholder: `/* func_001EED10:
   asm -- PARKED ... */`; the 17 functions are in address order, checked against the unit overview),
   `mv staging/nonmatching/StateTreasures/*.c nonmatching/StateTreasures/` (the parked file uses the
   unit file's TR_CAT macro, TrList and W).
3. `--data`, `ninja`. Expected +16 functions / 7,552 bytes, 63 C units after batch 77's 62.
4. **Outside users** (all functions global): the state table .rodata 0x3745F8..0x37460C (func_001F0120,
   0x1F0410, 0x1F0490, 0x1F06A0, 0x1F06B0); every other function is called only from this unit.
5. Headers / shared declarations (nothing changed in include/):
   - Same types as existing local copies (second C user -> a header when the owner is known):
     `void func_002F9D10(int)` and `void func_00318330(void *p)` (StateConfig.c; func_00318330 is
     tu_00315390's list builder: StateConfig passes its own .bss list D_00582990, this unit
     &W.list[1] - the same 0x6C list shape as TrList, see below), `func_0034D1E0(int)` and the other
     tu_0034D1E0 functions are new (local only, owner asm).
   - The inline `mode_step` is StateBattle.c's (same body; StatePostBattle has it too): a candidate
     for types.h with `mode_req` at the next header clean-up. `TR_CAT` = StateShop.c's `SHOP_CAT`
     (same text; StatePostBattle.c / StateDemo.c write the same switch in place).
   - Cast views: `TRGS` / `TrGs` / `TrChara` / `TrItem` over D_004DEAB0 - the fourth local copy of
     the GameChara item records (ScenePreBattle PbItem, StatePreBattle SpbItem, StatePostBattle
     SpoItem); drop it when types.h has them (above).
   - Names introduced here (checked against include/, src/, staging/: unused): `Tr*` types, `TRGS`,
     `TR_CAT`, the macro `W` (unit-local as in the other State units). The "St" prefix was avoided:
     SceneTitle.h has `StLerp` / `StObj`.

## New idioms (verified here; copy into the guide's §6)

1. **The unit's .bss as ONE struct, third confirmation** (StatePostBattle batch 74, StatePreBattle
   batch 75): an indexed member reached from the first label (`%lo(D_00582A40)` + i + 0x108) and all
   other labels as constant members; matched in every function at the first compile.
2. **Jump-table case bodies out of numeric order, the same in all four switches of a unit**: bodies
   laid out 0, 1, 2, 7, 3, 4, 5, 6 = `case 7:` written between `case 2:` and `case 3:` (guide "Switch
   case bodies follow source order"); the page id 7 was probably added later in the game's source.
3. **A compare chain 5, 2, 4, 3, 0 with cases 3 / 5 sharing the default's block**: source order `case
   0, 3, 4, 2, 5` (reverse of the test order), the cases without code written as `case 3: break;` /
   `case 5: break;` - the chain still tests them (func_001F0490).
4. **A word read again with nothing in between while its address is kept** (`lw t0, 0(t1)` ...
   `lw v0, 0(t1)` with t1 shared; plain C CSE's the second read into t0): read it the second time
   through a volatile pointer, `*(volatile int *)&l->id[W.f124]` (the address computation stays
   CSE'd, only the load is forced; func_001EED10, 12 bad -> 3 bad). A read through another base
   (`W.list[0].id[..]` vs `l->id[..]`) reloads too but recomputes the address.
5. **A switch-built value with `addiu` constants and an `andi 0xFF` at the join** = an `int` result
   used as `(u8)k` (a `u8 k` gives `daddiu` constants); a second use of the same switch passed to an
   `int` parameter has no `andi` at all (func_001EED10's three category switches).
6. **A `u8` local masked at its use after a join** (`andi a0, a2, 0xFF` before `n - 1`, `andi v0,
   a0, 0xFF` before an index): the local is `u8` and its value crosses a join (two assignments / a
   switch in between); an `int` local gives 14 more bad in func_001EED10.
7. **A GameChara item record copied to the stack** (`lb/sb` count loop of 0x13, then `lbu 0x10(sp)`):
   `TrItem it = TRGS->chara[i].it[j]; if (it.id < 0x7F)` - the align-1 struct copy of batch 74 again.

## What remains (1 function, 1,728 bytes)

- Parked: func_001EED10 (0x6C0, 99.5%).
- **Suggested next**: nothing else in the unit. func_001EED10 is a candidate for the scheduling /
  colouring study (the batch 76 class, "pinned value takes its own register").

## For the next review

- **types.h GameChara item records** (batch 79's header step): this unit needs `GameChara` + 0x2C
  as 8 records of 0x13 bytes; a direct member matches (stand-in test above), the cast of the current
  `u8 f2C` member does not. With it, TRGS / TrGs / TrChara go away at the promotion.
- **func_00318330 / StateConfig's D_00582990**: tu_00315390's list builder fills a 0x6C list (`int
  id[26]; u8 n` at 0x68) in StateConfig's .bss too, so StateConfig.c's `extern u8 D_00582990[]` is
  probably the same TrList shape (nothing to do now; worth one shared type when StateConfig's .bss
  is next looked at).
- include/types.h (and src/, config/units.csv) were modified in the working tree by batch 77 while
  this batch ran; the staging file compiles and matches with the working-tree headers at commit time.
- `tools/rodata_range.py` refuses a unit that is not in `config/units.csv` (staging units), so the
  range above was checked by hand with refs.py (all nine items single-unit). A `--staging` option
  that reads the staging file's `//@` tags would let harness agents run it.
