# Batch 59: staging/StateBattle.c started (harness only)

Scope: a from-scratch `staging/StateBattle.c` for StateBattle.c (text 0x1D8470-0x1DB650, 33
functions, `config/file_map.csv` line 174), its smallest functions first, "draft all, compile
once". Harness only: no `ninja` / `configure.py`, nothing under `src/`, `include/`, `config/`.
Scratch: `scratch_statebattle/` (git-ignored; `all.s` = the unit's asm, `refs.txt` = outside
callers, `mkv.py` = variant generator (a list of text replacements per variant), `apply.py` = put
one variant into the staging file, `v_*.c` = the variant files).

**Result.** 30 of 33 functions MATCH in the harness (9,568 of 12,768 bytes); 31 attempted (all
but func_001D8B50 and func_001D9880), 1 parked. The batch was cut off once by a usage limit and
resumed; nothing was half-written.
`tools/dk.sh python3 tools/mwcc_try.py staging/StateBattle.c --short --data` ->
`30/30 match`, `data OK @994 .rodata size 0x20 @ 0x37af00` (jtbl_0037AF00), exit 0.

The first compile of the 30 drafts matched 16; four ideas (below, idioms 1-3 and the
`D_004DEAB0.f4310` re-read) fixed eight more in one pass; the rest took one `--variants` run
each. About 20 harness runs in all.

| addr | size | result | runs | notes |
|---|---|---|---|---|
| 0x1D8470 / 0x1D8740 | 0x120 / 0x120 | MATCH | 1 | call lists + `mode_req(m); mode_step();` |
| 0x1D8590 / 0x1DAFC0 | 0x10 | MATCH | 1 | empty state-table entries |
| 0x1D85A0 | 0x1A0 | MATCH | 1 | compare-chain switch `case 9: ... case 8: ... default:` (chain tests 8 first) |
| 0x1D8860 / 0x1DA410 | 0xA0 / 0x50 | MATCH | 1 | call lists (`SPR(int, 0xD60) = 0;`) |
| 0x1D8900 | 0x50 | MATCH | 1 | `D[i] += n; D[i] = MIN(D[i], 9999);` (two `sw`, macros.h MIN) |
| 0x1D8950 | 0x20 | MATCH | 1 | 2-iteration clear loop, unrolled by MWCC |
| 0x1D8970 | 0xA0 | MATCH | 1 | float timers, `static` (see linkage) |
| 0x1D8A10 | 0x140 | MATCH | 2 | stage table lookup (`stg_f2()`, re-read through D_004DEAB0.f4310) |
| 0x1D8F20 | 0x170 | MATCH | 3 | `Chara *c = D_00484350; int i;` (idiom 6) |
| 0x1D9090 | 0xC0 | MATCH | 2 | flag word as separate statements (idiom 2) |
| 0x1D9150 / 0x1D92C0 | 0x170 / 0x40 | MATCH | 1 | |
| 0x1D9300 | 0x230 | MATCH | 2 | `F70_22` macro (idiom 3), `0.25f * (dt * K)` select, MIN clamp + `int z = !(n < m)` |
| 0x1D9530 | 0x350 | **parked** 96.2% | 9 (cap) | address CSE of chara 1 (below) |
| 0x1D9DE0 | 0x270 | MATCH | 2 | pad triggers through StateShop's `padn_trig`, `int` results |
| 0x1DA050 | 0x3C0 | MATCH | 3 | 8-case switch, C jump table jtbl_0037AF00, cases in block order 6, 0, 1..5, 7, `case 0` falls into `case 1` |
| 0x1DA460 | 0xB0 | MATCH | 2 | `F70_22` macro |
| 0x1DA510 / 0x1DA680 | 0x170 / 0x1B0 | MATCH | 3 | camera select store order (idiom 5) |
| 0x1DA830 / 0x1DA950 / 0x1DAA90 | 0x120 / 0x140 / 0x140 | MATCH | 1 | |
| 0x1DABD0 | 0x150 | MATCH | 2 | `switch (D_004DEAB0.f4310)` + separate flag statements |
| 0x1DAD20 / 0x1DAFD0 | 0x2A0 / 0x310 | MATCH | 3 | volatile `next` store (idiom 1) |
| 0x1DB2E0 | 0xA0 | MATCH | 2 | separate flag statements |
| 0x1DB380 / 0x1DB460 | 0xE0 / 0x1F0 | MATCH | 2 / 1 | |

## Types and data decided up front

- **One work block**: `extern BtlWork D_00581C70;` (`#define W D_00581C70`), the unit's .bss row
  0x581C70-0x581C80: `u8 f0` (sub-state, func_001DA050's switch), `u16 f2` (countdown),
  `void *f4` (loaded file), `u8 f8 / f9 / fA / fB` (0x581C78..7B; splat calls 0x581C7A
  `D_00581C79 + 1`). 16 bytes, so lui-addressed; every access matched as a member.
- **.sbss** (the unit's row 0x39C590-0x39C5A0): `extern f32 D_0039C590[2]` (timers) and
  `extern u32 D_0039C598[2]` (counters, clamped to 9999) - 8 bytes each, gp-relative; the
  labels D_0039C594 / D_0039C59C are their `[1]`.
- **Mode block** (types.h `Mode39C894`): two inlines, `mode_req(m)` (set `next` unless one is
  pending) and `mode_step()` (the SceneChapterTitle.c advance) - 10 functions use them as they are.
- **Game state** D_004DEAB0: a local cast view `BGS` (`BtlGs`: `pl[2]` of `BtlPl` 0x48 at 0x4340
  with `u32 f08`, `u32 f0C`, `u8 f42` = the pad index at 0x4E2E32 / 0x4E2E7A); the mode word as
  `D_004DEAB0.f4310` where the original re-reads it.
- Cameras `BtlCam D_004C4130[2]` (0x240 each; D_004C4370 = `[1]`, D_004C4360 / D_004C45A0 =
  MotionManager.h `Flags4C4360`), records `BtlRec0F0 D_004C3F50[2]`, charas types.h
  `D_00484350[]` (D_00484980 = `[1]`).
- `D_0037AE40` (.rodata u8[0xA7], only user func_001D8A10) stays an extern.

## Promotion list (for the real-build agent)

1. `config/units.csv`, between `effect` (line 41) and `tu_001DDC50` (line 42), rodata range in
   before configure:
   `StateBattle,c,0x1D8470-0x1DB650,0x37AF00-0x37AF20,,`
   The C object emits exactly jtbl_0037AF00 (8 words = 0x20 bytes; its only user is
   func_001DA050, checked in the asm). The rest of the file map's StateBattle .rodata
   (0x37AE40-0x37AF00: D_0037AE40, extern; "StateBattle.c" at 0x37AEE8, used only by the parked
   asm func_001D9530) stays asm data outside the range - a string inside the range would need
   INCLUDE_RODATA, which fails for strings. Extend the range to 0x37AEE8 once func_001D9530 is C
   (then the C emits the literal, verified `data OK` before parking). No .data / .sdata / .bss /
   .sbss from C. Same situation as StateShop (batch 57: range starting inside the map's rodata
   row) - check configure's segment split there first.
2. configure, then batch 46's `promote.py` (placeholders `/* func_X: asm */` and
   `/* func_X: asm -- PARKED ..., staging/nonmatching/StateBattle/func_X.c */`; 33 functions in
   address order - checked). Move `staging/nonmatching/StateBattle/func_001D9530.c` to
   `nonmatching/StateBattle/` (already in `--variants` form, `//== best`).
3. **Linkage**: everything global except `static void func_001D8970(f32)`, whose only caller is
   the C func_001D9300 (no asm caller, so the build cannot lose it). Outside users: the state
   table in another unit's .rodata, 0x374400..0x3744DC (0x1DAD20, 0x1DAFC0, 0x1DAFD0, 0x1DB460,
   0x1D9090, 0x1D9150, 0x1DA050, 0x1DA410, 0x1DA830, 0x1DA950, 0x1D8470, 0x1D8590, 0x1D85A0,
   0x1D8740), and calls from tu_0027C110 (0x1D8860), tu_00167600 (0x1D8900), tu_001DDC50 /
   tu_0023C8C0 (0x1D9150, 0x1DA950), StatePreBattle (0x1DABD0), **StateDemo.c** (0x1DABD0, a
   local `extern void func_001DABD0(void);`), tu_00327170 (0x1DB2E0, 0x1DB380). The other
   in-unit helpers (0x1D8950, 0x1D8A10, 0x1D8F20, 0x1D92C0, 0x1D9300, 0x1D9DE0, 0x1DA460,
   0x1DA510, 0x1DA680, 0x1DAA90) matched global; their callers do not need them static.
4. Headers / shared declarations (nothing changed in include/; each line is a second C user of
   an existing declaration unless marked):
   - `void func_001DABD0(void)` -> new `include/StateBattle.h` (StateDemo.c drops its copy).
   - `extern int D_004E2F80[]` (sc_ctrl.c, same type), `extern int D_0039C650` (RelayCamera.c),
     `extern int D_0039BF80` (.sdata, MotionManager.c), `extern int D_0039C890[]` (ev_config.c)
     -> types.h.
   - `extern void *D_0057E1B0[]` (effect.c) -> effect.h.
   - **Conflict**: `D_004E2FAC` is `extern u32 D_004E2FAC[]` in sc_ctrl.c; here it is compared
     signed (`slt` against D_004E2FB0 in func_001D9300), declared `int`. A shared declaration needs
     one type and a cast on one side.
   - **Conflict**: `D_0039C640` is `extern Obj1E8 *D_0039C640;` in tu_001E2F60.c; here `void *`
     (only tested for NULL).
   - **Conflict (types)**: `D_004C4130` is `Rec240[]` in tu_00151020.c, here `BtlCam[]` (same
     0x240 size); `D_004C3F50` is `MmRec0F0[]` (MotionManager.c) / `Rec0F0[]` (tu_00151020.c),
     here `BtlRec0F0[]`. A header would need one record type (or `u8[]` plus casts).
   - **Conflict (old)**: `func_0017A020 / 0x17A1F0 / 0x179EC0` are defined in MotionManager.c on
     `MmCam *`, RelayCamera.c declares `Camera *`, PartsSugo6.c and this file `void *`.
   - The pad type at 0x43FA00 (`BtlPad`) and `padn_ok` / `padn_trig` are the same text as
     staging/StateShop.c's `ShopPad` / `padn_*`: one type + inlines in types.h once both units are
     in the build.
   - `GameState` (types.h): add `u32 f08`, `u32 f0C` and `u8 f42` to `GsPlayer` (0x08 / 0x0C /
     0x42) and drop the local `BtlGs` view (`BGS->pl[i]` -> `((GameState *)&D_004DEAB0)->pl[i]`:
     func_001D8F20 needs the cast form, offsets kept in the loads).
   - Candidates for shared inlines (written out in StgTexture.c, Stage.c, DistantView.c,
     ObjAction.c, SceneChapterTitle.c): `stg_f2()` (stg_cur + 0x54 / 0x55 through
     `D_004DEAB0.f4310` + `D_004C7844[0][k].f2`), `mode_req()` / `mode_step()`. Optional.
   - Prototypes of other C units' functions with local copies elsewhere, all the same types:
     func_0015FFF0 (StateDemo.c), func_00102380 (SecretsScene.c, effect.c), func_00177A20 /
     0x177C30 / 0x178CC0 (MotionManager.c), func_00179AD0 / 0x1FCB90 (RelayCamera.c),
     func_001BF220 (saveload.c), func_001CF320 (PartsSugo6.c), func_001CF4E0 (effect.c),
     func_00217750 (ev_config.c), func_002A8790 / 0x2A8CB0 (SceneTitle.c defines; sc_ctrl.c);
     SecretsScene.c's func_001FA2B0 / 0x1FA370 / 0x1FA550 / 0x1FA5E0 / 0x1FA660 -> SecretsScene.h;
     tu_001DDC50's func_001DE640 (asm, `int (int *, f32)`), 0x1DE780 (asm), 0x1DE880 (C,
     `int (float)`) -> a tu_001DDC50.h. The ~60 other prototypes are new (owners still asm).
5. `--data` on the new file, then `ninja`. Expected +30 functions / 9,568 bytes.

## Parked (staging/nonmatching/StateBattle/)

- **func_001D9530** (0x350) 96.2% (11 bad, 9 runs): one address. Chara 1 (D_00484980) is used in
  the two vu0Normalize blocks at the top and, after six calls, in the else arm of the
  func_0016B260 test; the original computes it both times as a fresh `lui; addiu
  %lo(D_00484980)` with the offset in the access (`lbu 0x14E(v0)`). The cast base `CH(1)` in both
  places keeps it in an s-register across the calls (88.6%); every other else-arm spelling folds
  the offset into `%lo` (`lbu %lo(D_00484350+0x77E)`, 96.2%). Pragmas (common_subs, propagation,
  lifetimes, dead_assignments, loop_invariants, strength_reduction off) and a rolled loop do not
  help. Untested: a separate symbol for chara 1 with a cast base in the else arm. Everything
  else in it is right (VU0 blocks, rate select, the "StateBattle.c" / 0x1F7 load, the
  D_0057E1B0 slots, `return W.f2 == 0;`).

## New idioms (verified here; copy into the guide's §6)

1. **A global stored, then the mode block stepped, with the original reloading it** (func_001DAD20 /
   0x1DAFD0: `sw 0x19, next; lw cur; sw cur, req` and the else arm reloads `next`): a plain
   `D_0039C894.next = 0x19;` is forwarded into the step's else arm and dead-store-eliminated in
   the then arm (4 instructions short). `*(volatile int *)&D_0039C894.next = 0x19;` keeps the
   store and the reload (MATCH); so does a second symbol, `extern int D_0039C89C[];
   D_0039C89C[0] = 0x19;`. `req = cur` stays plain: the original forwards it (`beq a1, a1`).
2. **Read-modify-write chains on one flag word keep every constant as separate statements**:
   `D_004E2F70[0] |= 0x10000; D_004E2F70[0] &= ~0x20000; D_004E2F70[0] &= ~0x40000;` compiles
   to ONE `lw` / `sw` with each constant built and applied (`or; and 0xFFFDFFFF; and
   0xFFFBFFFF`); the single expression `(x | 0x10000) & ~0x20000 & ~0x40000` folds the two masks
   into 0xFFF9FFFF (func_001D9090, 0x1DB2E0, the switch arms of 0x1DABD0). The intermediate
   stores vanish only inside one block: a store followed by a branch stays (0x1DABD0's
   `&= ~0xC000000` before its switch).
3. **A `&&` chain of bit tests with negations, as an inline returning int, is materialised**
   (`sltu; xori 1; beqz` per term, 5 extra instructions): `return (f & A) && !(f & B) && !(f &
   C);`. The same chain as a macro inside the `if` keeps plain `beqz` / `bnez` branches
   (`F70_22(f)`, func_001D9300 / 0x1DA460). Contrast the guide's "`return a && b;` in an inline
   gives branches": with `!(...)` terms it does not.
4. **The `stg_cur()` + 0x54 / 0x55 stage lookup as one inline** (`stg_f2()`) matched in four
   functions once the two mode compares read `D_004DEAB0.f4310` (the guide's re-read recipe);
   the other way round, a `switch (D_004DEAB0.f4310)` before a later `stg_cur()` gives the
   original's reload of D_004E2DC0 after the switch (func_001DABD0).
5. **A pointer store and a constant store to two .sbss words** (`D_0039C4C0 = cam;
   D_0039C650 = k;`): for k = 1 the source order `D_0039C4C0 = &cam[1]; D_0039C650 = 1;` gave
   the original's registers (v1 = address, v0 = 1) in every block, while the k = 0 blocks (a `sw
   zero`) needed `D_0039C650 = 0; D_0039C4C0 = &cam[0];` (func_001DA510 / 0x1DA680, one run each
   with all blocks flipped).
6. **Two walking pointers plus a counter in a 2-iteration loop**: `Chara *c = D_00484350; int i;
   for (i = 0; i < 2; i++, c++)` (pointer initialised at its declaration, declared first) gave
   the original's s3 / s2; `for (i = 0, c = D_00484350; ...)` 4 bad, `int i` declared first
   21-25 bad (func_001D8F20). The other two IVs (`D_0039C598[i]`, `BGS->pl[i]`) are created by
   MWCC.
7. **A float parameter passed on after a static leaf**: `func_001D8970(dt); func_001D8B50(dt);`
   gives the original's `jal func_001D8B50; nop` (no `mov.s f12, f20`) only with func_001D8970
   `static` and defined above (it reads but never writes f12). Likewise the first call of each
   jump-table case of func_001DA050 gets `dt` straight from f12 - nothing to write for it.
8. **`u16` inline result into an `int` local**: `int t0 = padn_trig(k);` masks once at the inline's
   join; `u16 t0` adds a second `andi 0xFFFF` before `& 0x800` (func_001D9DE0; same mechanism as
   batch 57's int pad words).

## What remains

- Parked: func_001D9530 (0x350).
- Never attempted: func_001D8B50 (0x3D0, VU0: a 16-byte stack clear loop, analog pad bytes 8 / 9
  of D_0043FA00 through `padn_ok`, two `abs` calls, a squared xz distance block = vu0.h
  `vu0Distance2XZ`, a loop over the two charas with three pointer IVs), func_001D9880 (0x560: the
  flag-word dispatcher behind func_001DA050's case 1 - nested flag tests, a compare chain on
  D_004E2F80, `mode_req` with nine different modes, mode_step twice; straightforward with this
  file's helpers).
- **Suggested next group**: the three above (about 6 small units) to finish the unit; with
  func_001D9530 in C the rodata range grows to 0x37AEE8-0x37AF20 (the literal from C).
