# Batch 75: mwcc_try HI16/LO16 pairing fix, StatePreBattle promoted, StateShop large functions (real build)

**Summary.**
- Part 3 (done first): `tools/mwcc_try.py` pairs HI16/LO16 relocations in `.rel.text` table order.
  StatePostBattle's three false `MATCH*` functions (func_0022C6A0 / 0x22CC80 / 0x22F5D0) now say
  `MATCH` in the harness; nothing else changed.
- Part 1: `staging/StatePreBattle.c` -> `src/StatePreBattle.c` (promote.py): **+18 functions,
  6,448 bytes, 61 C units**, first build OK. Rodata range 0x37C0A0-0x37C0F0 from C. Two parked
  attempts moved to `nonmatching/StatePreBattle/`. Header moves (below); the 12 idioms of batch
  72 copied into guide §6. `staging/StatePreBattle.c` and `staging/nonmatching/StatePreBattle/`
  deleted.
- Part 2: StateShop, three large functions as templates - **none matched**, all parked:
  func_002E2310 98.3%, func_002E04D0 86.8%, func_002DF5C0 75.7% (63.2% as filed, see below).
  The ShopWork question of batch 71 is answered (0x7F0 = the second list's three marks).
  0x2DEA60 not attempted (budget).

## Part 3: the HI16/LO16 pairing fix (tools/mwcc_try.py)

Exactly batch 74's description: `read_obj()` keeps the relocations in table order
(`out[sym.name] = (body, rels)`, was `sorted(rels)`) and `compare()` walks `rels` in that order
when it derives symbol addresses (`for off, t, name in rels: j = off // 4`, was `for j in
sorted(rinfo)`). MWCC writes each HI16 directly followed by its LO16s; GNU ld pairs them in table
order, so the harness now does what the linker does. `rmask` / `rinfo` (and so `bad` and the
score) do not depend on the order. `tools/store_decode.py` sorts the list itself (unchanged).

Proof:
- `tools/dk.sh python3 tools/harness_all.py` -> `units 60, bad 0` (before the promotion).
- `tools/check_parked.sh` -> `parked files: 80   OK 80 (MATCH 2)   BROKEN 0`; every score equals
  its header score as before (the two `OK MATCH` are the known Stage 0x195130 / 0x1954B0).
  Scores cannot get worse by construction (the pairing only feeds the MATCH / MATCH* decision).
- `tools/dk.sh python3 tools/mwcc_try.py staging/StatePostBattle.c --data` -> `11/11 match`, three
  `data OK`; `tools/check_parked.sh staging/nonmatching/StatePostBattle` -> func_0022C6A0 /
  0x22CC80 / 0x22F5D0 `OK MATCH` (were MATCH*), 0x22BD20 64.8%, 0x22BE00 85.0%.
- Guide §3 now says what MATCH* still means (a real two-address symbol: wrong extern, wrong member
  offset, one of our symbols for two of the original's objects).
`staging/StatePostBattle.c` and its parked files were not edited (batch 77 promotes them).

## Part 1: StatePreBattle promoted

- `config/units.csv`: `StatePreBattle,c,0x22FAA0-0x234E40,0x37C0A0-0x37C0F0,,` between
  `im_manager` and `tu_00236970`. `tools/rodata_range.py StatePreBattle` after the promotion:
  `rodata 0x37C0A0-0x37C0F0`, D_0037C0A0 ok (func_00233A60), jtbl_0037C0C0 ok (func_00234160);
  the stage tables D_00399710 .. D_00399EA0 stay externs. jtbl_0037C060 (asm func_0022FB10) stays
  in the shared asm rodata (outside the range). First `ninja`: OK.
- `tools/dk.sh python3 tools/promote.py StatePreBattle` -> 27 functions, 18 C, 9 INCLUDE_ASM, parked
  func_00231C50 / func_00232CF0 -> `nonmatching/StatePreBattle/` (re-run commands in their headers
  already pointed at src; `check_parked`: 92.7% / 96.2%).
- `--data`: 18/18 MATCH, both C rodata items `data OK`.
- batch 76's fix files (`staging/fixes/*.c`, incl. StatePreBattle__func_00232CF0.c) still MATCH
  against the new src/StatePreBattle.c and the changed headers (checked with their commands).

Header moves (harness_all 61 units clean, check_parked 85 OK, verify PASS at commit):

| declaration | was | now |
|---|---|---|
| `func_00311EE0(u8 *)`, `func_00311F70(u8 *)`, `int func_0030B810(int, u8 *, u8 *, u8, u8)`, `func_001B6660(int, int)`, `extern int D_004E2E80[]` / `D_004E2E88[]` | StateShop.c + StatePreBattle.c | types.h (owners asm) |
| `func_001D83F0(void)` | StateBattle.c + StatePreBattle.c | types.h (tu_001D5740, asm) |
| `func_0019E2E0(int)` | StateDemo.c (`extern void ..(int)`) + StatePreBattle.c | types.h |
| `char *func_0019D120(char *, int)` | SceneCharaSel.c + StatePreBattle.c | types.h |
| `extern u8 D_004E5BCC[]` | SceneChapterTitle.c + StatePreBattle.c | types.h |
| `func_0034C130(void)` | tu_0023C8C0.c + StatePreBattle.c | types.h (tu_0023C8C0.c now includes types.h) |
| `func_00355010(int, int)` | StateDemo.c + StatePreBattle.c | SceneLoading.h (SceneLoading.c includes its own header now) |
| `func_0023FD00` / `func_002401F0` / `int func_00240230` / `func_002406C0` / `func_002406E0` | StatePreBattle.c | new `include/tu_0023C8C0.h` (tu_0023C8C0.c includes it) |
| ScenePreBattle's `func_002CDBF0` / `2CEF70` / `2CF4C0` / `2CF860` / `2CF960` / `2CFD40` | StatePreBattle.c (`void *`) | ScenePreBattle.h with the **defining unit's types** as tags (`struct PbTeam *`, `struct PbSide *`, `struct PbList *`, `struct PbFiles *`; ScenePreBattle.c's four typedefs got the tags). StatePreBattle.c casts its views at the calls (`(struct PbTeam *)&D_00598640` ...), same code |
| `extern int D_005C5420[4]` | tu_002BBF00.c + StatePreBattle.c | ScenePreBattle.h (W.done) |
| `func_001A4910(int)` | StatePreBattle.c's local copy | dropped (types.h had it) |

**Not moved: `func_00311E40`.** The owner (tu_00310490) is asm, so there is no "defining unit's
type"; StateShop.c passes `ShopPl *`, StatePreBattle.c `SpbPl *`, staging/StatePostBattle.c
`SpoPl *` (one 0x9A record). A types.h `void *` prototype would conflict with the staging file's
local `SpoPl *` copy, which this batch must not edit. Each unit keeps its local prototype; the
clean-up (one shared record type, or `void *` in types.h and the three local copies dropped) fits
batch 77 when StatePostBattle is promoted.

No caller needed a local declaration to keep matching; no matching code changed except the casts
and the dropped copies.

## Part 2: StateShop (3 large functions, all parked; 36 runs)

| addr | size | result | runs | notes |
|---|---|---|---|---|
| 0x2E2310 | 0x670 | PARKED 98.3% (11 bad) | 12 | state 15, the sibling of 0x2E3ED0 on the a62C / n62F list with the marks f7F0[3]. Mark moves need block-local pointers (new idiom 1: 92.7% -> 98.3%). Left: the shift loop's `l2E12[i] = (u8)(l2E12[i] & 0xC0) \| a62C[i + 1]` - registers of the two loads / the masked temp and the n62F reload position (after the `sb` in the original). The same residual as the parked func_002E18F0 (batch 57) |
| 0x2E04D0 | 0x700 | PARKED 86.8% (74 bad) | 12 | state 9 (record list, the only caller of 0x2DFF40). The pads through `pad_trig` / `pad_rep` / `pad1_*` inside the p arms; declaration order k, trig, rep, u, s (102 -> 76 bad). Left: the copy-back of the record into the character's item list (idiom 2: the destination must be a direct struct member of D_004DEAB0, not the SGS cast view; a harness stand-in gave the exact length 446 but other registers) |
| 0x2DF5C0 | 0x760 | PARKED 75.7% with func_002DEA30 static (63.2% as filed) | 9 | state 2 (the buy grid). Needs func_002DEA30 `static` (the original keeps a2 / t0 / t3 across it; reverted in src since the function did not match - re-apply with it); the 0x10 arm's three stores in source order 594, 598, 59C (batch 72's swapped-pairs idiom), `u8 *pn = (u8 *)D.f7A0 + p * 4 + j;`. Left: p / temp registers at entry, and the buy block's address arithmetic (the count byte at GameChara + 0xC5 + id is addressed as `addiu id, 0xC1` + `lbu 4(base)` - a member of a sub-record at chara + 4) |

Unit changes in src/StateShop.c (all 33 C functions still MATCH, `--data` clean):
- **ShopWork** `int f7D0[11]` -> `int f7D0[8]` (the a620 list's marks) + `int f7F0[3]` (0x7F0, the
  a62C list's marks); func_002E3ED0's loop now reads `D.f7F0[i] = D.f7F0[i + 1];` (same code).
  **The layout answer of batch 71**: 0x7F0 is the second list's 3-entry mark array (func_002E2310
  uses exactly f7F0[0..2] and shifts it); func_002E3ED0 shifts that same array up to f7F0[7]
  (0x80C, past the 0x800 block) - the game's copy of 0x2E2310's loop, not a second 8-entry array.
  The file map's .bss row (0x800 bytes) is right.
- `ShopChara`: `padC4[]` -> `u8 fC4; u8 fC5[0x27];` (per item id: count in bits 0..6, bit 7 a flag;
  func_002DF5C0; StatePostBattle's SpoChara has the same fC5).
- New placeholder comments for the three parked functions; new externs used only by the parked
  files (in their heads): `char *const D_0038917C`, `D_00389138`, `D_00389140`, `D_00389144`,
  `char *D_0037F0E0[]`.

## New idioms (also in guide §6, "StatePreBattle (batch 72)" and "StateShop (batch 75)")

1. **`x[f - 1]` with the -1 not folded**: block-local pointers `u8 *a = &l[f]; u8 *b = &l[f - 1];`
   (direct `l[f - 1]` folds the -1 into the load offset or into `%lo(sym - 1)`); the base register
   reused from an earlier `&l[i]` = a plain `u8 *l = D_004E18C2;` (0x2E2310).
2. **A struct copy with both member offsets added last and no reload of its index globals after
   the copy loop** = destination a direct member of a struct-typed global, both sides addresses; a
   cast view (`((T *)&G)->m[i] = ..`) acts as a pointer store and kills the work block's members
   (0x2E04D0, open).
3. **MATCH\* after the fix** = a real two-address symbol (guide §3).
4. (Confirmed again) constant stores to separate lui-addressed globals come out in swapped pairs
   (0x2DF5C0's 594 / 598 / 59C); a compare chain tests the cases in reverse source order
   (0x2DF5C0's `switch (D.f76C)` 8, 7, 6, 5).

## What remains

- StatePreBattle (9 asm): parked 0x231C50 (92.7%), 0x232CF0 (96.2%; batch 76 has a MATCH fix in
  `staging/fixes/`); not attempted 0x22FB10 (VU0), 0x230900, 0x230F30, 0x232060, 0x232580,
  0x233120, 0x2345D0 (batch 72's "Suggested next group" stands).
- StateShop (10 asm): parked 0x2DF380, 0x2DF5C0, 0x2E04D0, 0x2E18F0, 0x2E2310, 0x2E3720; not
  attempted 0x2DD770 (0xD40), 0x2DEA60 (0x920), 0x2E0BD0 (0xC60), 0x2E2980 (0xC70).
  Suggested next: first the GameState / GameChara header step below, then retry 0x2E2310,
  0x2E04D0, 0x2E18F0 with direct members; 0x2DEA60 (the other caller of func_002DEA30).

## For the next review

- **Part 2 gave no match: a recurring obstacle in the State units is the cast view of the game
  state** (`SGS` / `SPGS` / `SPOGS` = `((T *)&D_004DEAB0)`). 0x2E04D0 points at the original using
  DIRECT struct members of D_004DEAB0 (no reload of D's words after the copy); for 0x2E2310 /
  0x2E18F0 (the l2E12 shift loop) a member form is the untried idea, not a finding. Suggested: one header
  batch that extends types.h `GameChara` (the 8 item records of 0x13 bytes at 0x2C - ShopRec19 =
  PbItem = SpbItem = SpoItem - fC4, the counts fC5[] at 0xC5, the status block at +4 that
  StatePostBattle reads) and `GameState` (the lists l2E0A / l2E12 at 0x2E0A / 0x2E12, f2548,
  f43D0[2], the 0x43E0 / 0x4480 records) with anonymous unions so existing users keep compiling,
  then retry these three functions with `D_004DEAB0.chara[c].r[k]`. A harness stand-in
  (`extern ShopGsX D_004DEAB0x;`) is enough to test before touching types.h.
- **func_002DEA30 must become `static`** when 0x2DF5C0 is retried (reverted here because the
  function did not match; the guide's static-callee rule).
- `func_00311E40` stays local in three units (see Part 1) - decide with batch 77.
- The queue item's budget estimate was optimistic for these three functions (12 + 12 + 9 runs, all
  at the cap or near); the template workflow worked, the misses are type / alias structure.
