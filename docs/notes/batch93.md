# Batch 93: promote ItemModel, two tool chores, large functions with a kept loop guard (real build)

## Summary

- **Part 1: ItemModel promoted** (`staging/ItemModel.c` -> `src/ItemModel.c`, 19 functions,
  0x2870 = 10,352 bytes, all MATCH, data OK, sha1 OK; committed and pushed as a1c8d8a). Progress
  after it 23.361% (1529 / 4974 functions, 67 C units).
- **Part 2: tools** (also in a1c8d8a): `tools/apply_variant.py --func-only`;
  `tools/loop_guards.py` finds guards whose `beqz` is up to 40 instructions after the `slti`
  (34 functions, StateShop 0x2E0BD0 / 0x2E2980 added).
- **Part 3: StateShop 0x2E2980 MATCH** (0xC70 = 3,184 bytes, 7 runs, 84.8% at the first
  compile; interim commit 366a3de) and **StgAmbient 0x21FE00 MATCH** (0x9E0 = 2,528 bytes, 12
  runs, 84.8% at the first compile). Progress after it 23.619% (1531 / 4974 functions).
- The PC crashed during part 3, after `apply_variant.py` had written the function into
  `src/StateShop.c` and before its types were added. On resume: the function in the file was
  compared with the matching version of the variants file (identical), the types were added, the
  unit checked whole (36/36 MATCH, data OK, jump table 0x38EEC0 now from C), the parked files of
  the unit re-checked, and `tools/verify.sh` run (PASS).

## Part 1: ItemModel promotion

Done exactly as the promotion list of `docs/notes/batch92.md`:
- `config/units.csv`: `ItemModel,c,0x254C10-0x257480,0x389D10-0x389D80,,` after sc_sysmsg
  (`rodata_range.py --staging` re-run first: same range, both items `ok`).
- `configure.py`, `tools/promote.py ItemModel` (19 functions, 19 C, 0 INCLUDE_ASM), then
  `mwcc_try.py src/ItemModel.c --data`: 19/19 MATCH, data OK for 0x389D10 / 0x389D20; `ninja` OK;
  `staging/ItemModel.c` deleted.
- Linkage as the list (func_00254FD0 global, seven `static`); `.data` / `.sbss` / `.bss` extern.
- **Type conflicts** (func_002EB0E0, func_003525B0, func_001FA780, D_004F5940): kept as local
  declarations (main-session decision). All four are real conflicts (another unit or the defining
  unit uses another type), so no shared declaration was tried.
- The idioms of batch 92 are in guide §6 "ItemModel (batch 92 ...)", with the review line "a
  function that only its unit calls is not automatically `static`" as its first point.

## Part 2: tools

- **`tools/apply_variant.py --func-only`**: takes only the function (its definition line to the
  first `}` in column 0) from the chosen version and lists the head / version lines it left out
  on stderr (comment lines not counted), so a fix file's head no longer lands in the unit. Tested
  with `--dry` on a variants copy of the parked 0x2E0BD0 (head of 7 typedef / define / extern
  lines left out and listed, function inserted with its tag) and used for 0x2E2980. Default mode
  unchanged. Guide §2 mentions it.
- **`tools/loop_guards.py`**: the `beqz at` may now lie up to `GUARD_GAP` = 40 instructions
  after the `slti` (was 8), stopping at any other branch / jump or a new write of `$at`. Before /
  after on the whole game: 32 -> 34 functions, the two new ones StateShop 0x2E0BD0 (its main
  loop, 10 apart) and 0x2E2980; none lost. Guide §6 "Loop pragmas as plain C" updated.

## Part 3: large functions

| Function | Size | Runs | Result |
|---|---|---|---|
| StateShop 0x2E2980 | 0xC70 | 7 | MATCH |
| StgAmbient 0x21FE00 | 0x9E0 | 12 | MATCH |

### StateShop 0x2E2980 (MATCH, 7 runs)

Builds the second sale list D.e2E0[] / D.n7AB (comment above the function in
`src/StateShop.c`). Runs (all `--variants` runs of `gen_variants.py` templates):
1. (compile error: a missing extern; 0 versions compiled)
2. 64 versions (store order, switch form, record reads, compare order): 84.8% best.
3. Region-wise join (26 versions: the array declaration order as a perm; sum form x stage-id
   loop counter; dedicated / shared locals of the three searches; specials' store form x switch
   form): each region's best read off separately.
4. The best key of each region combined: 98.4%.
5. Sum forms of both loops x the searches' init order: 98.7% (`f = 0; for (q = 0; ...)`).
6. Nine spellings of the 26-chara sum loop: `*((u8 *)&D_004DEAB0.chara[k] + 0x28)` MATCH.
7. The same as a struct read, `((ShopHead *)&D_004DEAB0.chara[k])->f28`: MATCH (taken).

What made it match (guide §6 "StateShop 0x2E2980 (batch 93)"):
- The arrays declared `cnt, list, buf`: stack order buf (0x40), list (0x60), cnt (0x1A0) as
  in the original (declared buf, list, cnt they came out cnt, list, buf).
- `ShopSp i` (the unit's enum type; rule (A)): the main loop keeps its guard `slti at, t1, 0x36`.
- The 26-chara sum `((ShopHead *)&D_004DEAB0.chara[k])->f28`: the direct member gives the
  unrolled body's IV, the struct read keeps 0x28 out of the remainder's `%lo` (direct member:
  `%lo(D_004DEAB0 + 0x28)` in the remainder; GS cast view: the body's base CSE'd with the next
  loop's, an IV copy). The 54 officer records: `SGSO->off[k].f28 * 4` (cast view, 0x1820
  displacement) - every form tried matched.
- The stage-id loop after func_002DE520 on the **reused** `k` (its own `j`: the counter and the
  pointer IV swapped); the three D.a620 searches each with **dedicated** block locals
  `{ int q; int f; f = 0; for (q = 0; q < 8; q++) ... }` (shared found / k: the pointer IV got
  the highest register).
- `a = 0;` before the switch and `case 0: a = 0; break;` (the table entry 0 is a `b` with an
  empty delay slot in the original; `case 0: break;` points it at the join).
- The specials: `list[row][cnt[row]] = 0x34; cnt[row]++;` (forms `&cnt[row]` once).
- No `static` needed: func_002DE520 is already static C above it; the caller keeps i, row, the
  record pointer, the limit, the character and the flag in t1..t6 across the call.
- New unit types (in the type list of `src/StateShop.c`): `ShopDef` / `ShopTblDef` / `TDEF`
  (0x36 records at D_00378680 + 0x1890: row, level, flag), `ShopHead` / `ShopGsOff` / `SGSO`
  (the 0x2C head of a GameChara and of the 54 officer records at D_004DEAB0 + 0x17F8), the enum
  `ShopSp`, `SHOP_INFO2B(v)` (Info64 byte 0x2B), `extern u8 D_004E18C6[]`. The parked
  `nonmatching/StateShop/func_002E0BD0.c` dropped its own `ShopSp` typedef (it now uses the
  unit's; `tools/check_parked.sh nonmatching/StateShop`: 6 OK, scores unchanged).
- The template join (batch 89's idea) is now **`tools/join_variants.sh`** (usage in its head; guide
  §2): `tools/join_variants.sh T.c out.c "A:SEL" "B:SEL" ...` - one `gen_variants.py` selection per
  region, all in one `--variants` file, names prefixed with the tag. Run 3 above was made this way.

### StgAmbient 0x21FE00 (MATCH, 12 runs)

The per-frame ambience update (comment above the function in `src/StgAmbient.c`). Runs, all
`--variants` files made with `tools/join_variants.sh` (one selection per region):
1. 41 versions (fade-in block, phase add order, random forms, flag, compare spellings): 87.7%.
2. 20 versions: the flag as `fl = 0; if (i < 10) fl = ...;` matched its part; 89.1%.
3. 29 versions: the first phase as `a = D; D = wrap_h(c + a);` matched; 90.0%.
4. 9 versions: **`AmbSlot m`** for the slot-10 / 20 camera index (branches instead of `xori;
   sltu`): 97.3%.
5. 10 versions: `amb_rnd()` (the modulo in a nested inline) fixed the LCG order: 97.6%.
6. 10 versions (inline wrap helpers, a switch, the last loop on `i`): no gain.
7. 11 versions: `g = D_0039C0DC;` before the last phase read fixed its load order: 97.8%.
8. 7 versions: the toggle block as an inline function plus `a = D; b = c + a; D = wrap_h(b);`
   for the second phase: 99.5% (all 632 instructions).
9. 3 versions: `if (D_0039C628 == 0 && (int)wrap_h(...) == 0) ... else if (D_0039C628 == 1)`
   (one `&&`, not nested ifs): 99.7%, only `addu a1` / `lb (a1)` of the last loop left.
10. 6 versions, 11. 6 versions: spellings of the bit-field read and of the counter - all `v1`.
12. `func_0021EB30(s, &D_00484350[s])`: MATCH. The callee's prologue saves `a1` (`daddu s5, a1,
    zero`, then `lbu 0xED(s5)`, `addiu s0, s5, 0x40`): it takes the Chara pointer too.

What made it match (guide §6 "StgAmbient 0x21FE00 (batch 93)"):
- f-register order of a two-operand expression follows the statement that reads each operand:
  reading the second operand into a local first gives the original's order (three places).
- An inline's argument without a memory read is substituted into the body (`wrap_h(c + a)`
  evaluates `pi < c + a` first): the add as its own statement.
- An enum-typed 0 / 1 index keeps the original's branches; the block as an inline function gives
  the dead `nop` in front of it.
- The modulo of the LCG in a second inline; the madd stays in the caller.
- `func_0021EB30` (still asm) is declared `void func_0021EB30(int s, Chara *c);` in the unit (no
  other C caller). New in the unit: `amb_min` / `amb_max` / `amb_rand` / `amb_rnd` /
  `amb_toggle`, `extern QVec D_00369B80;`, `f32 func_00136F08(f32 a);` (gcclib, a sine). The two
  parked files of the unit re-checked (`tools/check_parked.sh nonmatching/StgAmbient`: 2 OK, scores
  unchanged); `include/StgAmbient.h` comment updated.
