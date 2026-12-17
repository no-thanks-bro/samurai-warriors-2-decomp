# Batch 233 (real build): the open units' middle-sized functions and cheap leads

## Summary

- 2 functions MATCH (tu_0034D1E0 func_0034D1E0 0xD10, sc_ctrl func_001851C0 0x8C0), 1 parked
  (func_00351000 0xC30 at 97.0%), the two step-2 leads unchanged; progress 63.796% -> 64.048%.
- Part 1: tu_0034D1E0's `.rodata` range starts at 0x399F50 now (was 0x39A190): the tables
  D_00399FC0 / D_0039A000 / D_0039A0B0 / D_0039A140 are const objects of `src/tu_0034D1E0.c`,
  "%d" is func_0034F0C0's own literal, the jump table of the asm func_0034D1E0 is migrated into
  its INCLUDE_ASM file. The asm users of labels inside the tables are written as base + offset
  through `config/reloc_addrs.txt`. sha1 OK at the first build, progress unchanged (63.796%).

## Part 1: tu_0034D1E0's `.rodata` 0x399F50-0x39A270 from C (the data step alone)

The main session's decision (queue item 233 step 1): the range may start at 0x399F50, the asm
tables 0x399F50-0x39A190 become const objects of the C file, external linkage, address order.

- `config/units.csv`: `tu_0034D1E0,c,0x34D1E0-0x3524F0,0x399F50-0x39A270,0x36FD00-0x36FD40,0x39C318-0x39C320`.
- After configure, splat wrote one `asm/nonmatchings/tu_0034D1E0/D_*.s` chunk per label of the
  range (D_00399FC0, FC4, FC8, FCC, FD0, FD4, D_0039A000 (+ D_0039A001), D_0039A0A8 (+ 0A9),
  D_0039A0B0, D_0039A140, D_0039A14C); jtbl_00399F50 went into func_0034D1E0.s (one asm owner).
  `INCLUDE_RODATA` lines would not do: mwccgap's `const u8 X[n]` replacement is 16-aligned from
  16 bytes on, and D_00399FD4 (0x1C bytes at ...FD4) / D_0039A14C (0x44 bytes at ...14C) are not.
- **The folded labels** (labels inside one table, made by the original's `%lo(T + off)`) are
  what an object defined in C cannot provide: MWCC defines only the object's own name. Their
  users are asm: func_0034DEF0 (D_00399FC4 .. D_00399FD4), func_0034FF80 (D_0039A001,
  D_0039A14C) and StateTreasures' func_001EED10 (D_0039A001, D_0039A0A8, D_0039A0A9). **New
  tool use:** `config/reloc_addrs.txt` entries `rom:0x... reloc:MIPS_HI16 symbol:D_00399FC0
  addend:0x8` (and the LO16 one; rom = vram - 0xFF800) make splat write `%hi(D_00399FC0 + 0x8)`
  in the asm - 20 lines (10 hi / lo pairs). After that the chunk files are not referenced by
  anything (they stay on disk, nothing includes them).
- `src/tu_0034D1E0.c`: `const T34DFrame D_00399FC0[2]` right after func_0034D1E0's
  INCLUDE_ASM line (before func_0034DEF0); `const u8 D_0039A000[25][7]` (0xAF bytes; the pad
  byte 0x39A0AF is the next object's 16-alignment), `const u8 D_0039A0B0[24][6]`,
  `const T34DRow D_0039A140[5]` above func_0034F7B0 (after func_0034F0C0, whose "%d" literal is
  0x399FF0; before func_0034FAA0's "?????"). The types T34DFrame (lw mw rw th mh bh) and T34DRow
  (x f4 sx step) moved from the two parked files into the unit; `extern const` declarations at
  the top. The C users of D_0039A000 / D_0039A0B0 (func_0034F7B0, func_0034F9B0, func_0034FAA0,
  func_00350730) did not change with the const type: harness `--data` 21 / 21 MATCH, every item
  `data OK` (0x399FC0 0x30, 0x399FF0 "%d", 0x39A000 0xAF, 0x39A0B0 0x90, 0x39A140 0x50 and the
  old ones), `ninja` sha1 OK at the first build.
- Parked files: func_0034FF80 98.0% unchanged (its head dropped the T34DRow copy, it was const
  already); func_0034DEF0 falls 21.5% -> **16.3%** with the table const (its header predicted
  it: "a const table (15-17.5%)"; a non-const cast view `#define D_00399FC0 ((T34DFrame
  *)D_00399FC0)` in its head gives 16.3%, the const object itself 15.4%). It was parked at 21.5%
  as "a wrong structure" (scheduling and colouring of 45 stores), so the loss is accepted; header
  updated. StateTreasures' func_001EED10 99.5% unchanged.

## Part 2: func_0034D1E0 (0xD10) MATCH in 2 runs

| function | size | runs | what made it match |
|---|---|---|---|
| func_0034D1E0 | 0xD10 (836 insns) | 2 | `tools/case_stores.py` draft (at / to commands per case in last-store order), cases in the code's block order; lerp[0] (entry and case 2) written cur, tgt, time, a0, a1, len (`t34d_from`) |

- The page-change set-up: W.f344 = 0, W.busy = 1, lerp[0] set, then a 28-entry switch
  (jtbl_00399F50; cases 1, 4, 6, 22 empty) of interpolator set-ups (lerp 1 .. 17), sounds
  (func_002F9D10), func_002CDBF0 (ScenePreBattle.h - the unit includes it now), and the blink
  object (case 21: func_0030C190 twice; 23 / 24: alpha = lo, dir / hold).
- Drafted with `tools/case_stores.py 0x34D1E0 --reg zz=W:0x5F3EB0 --rec W.lerp=0x1C4,0x14,18
  --member W.f344=0x344 ... --draft` (a dummy --reg names the base; every store is a folded
  `%lo`). The cases written in the order of their code blocks (18, 19, 20, 21, 24, 23, 25, 26,
  27, 0, 3, 2, 10, 17, 11, 5, 7, 8, 9, 12, 13, 14, 15, 16), `t34d_at` / `t34d_to` (SceneTitle's
  st_lerp_at / st_lerp_to bodies) in the draft's order: the first compile was 98.4%, 836 / 836,
  every case exact but the two lerp[0] blocks. One gen_variants run (25 versions: at + to, to
  + at, and three written-out store orders for the entry and case 2): the body order **cur,
  tgt, time, a0, a1, len** for both (an inline `t34d_from` now) - MATCH; `--data` OK (the jump
  table now from C), sha1 OK.
- The work block's `blink` is a struct view `T34DBlink` now (tu_0030BFF0.c's TbfBlink layout:
  t, a, hi, lo, dir, hold); func_0030C1B0 gets `&W.blink`, func_0030C190 `(TbfBlink *)&W.blink`
  (the header's incomplete type). Same code in func_00351E80; the parked func_0034FF80's head
  changed the same way (98.0% unchanged).
- Linkage: global (StateTreasures.c calls it through `include/tu_0034D1E0.h`).

## Part 3: func_00351000 (0xC30) parked at 97.0% after 12 runs; two prototypes into types.h

| function | size | runs | best | left |
|---|---|---|---|---|
| func_00351000 | 0xC30 (779 insns) | 12 | 97.0% (23 bad, 779 / 779) | loop 2's register numbers |

- The treasure grid of the collection page (`nonmatching/tu_0034D1E0/func_00351000.c` has the
  description). Prototype now `(CpBuf *a, CpBuf *c, int x, int y, int z, int f, u8 alpha, u8
  cur)` (f unused); the game state's owned bits are `T34DGs.own[7]` (0x2DEE = D_004E189E, was
  `pad2DEE`). Both went in with part 2's commit.
- First form from the asm (loops 1-4 and the tail, the cursor frame drawn twice with the blink
  alpha as in func_00351E80): 76.6%, 743 of 779 instructions. MWCC reused the bit test's `i % 8`
  and `i >> 3` in the arms; the original recomputes them (and the `i >> 3` inside `i / 8`).
  Not stopped by: `n = i` copies (proper ones; a broken script first put the copy outside the
  loop and looked better), inline helpers for the test or the positions, `continue` / else forms,
  `1U <<`, the 12 core pragmas.
- **`(s32)i` in the arms' positions** (the test unchanged) stopped it: 90.1%, 779 instructions.
  `(int)(u32)i` did the same. Then loop 4's positions and u / v as locals (`u = i % 16 * 0x40;
  v = i / 16 * 0x48;` before the test, `cx` / `cy`, `px` / `py` in the arms): 97.0%.
- Left: loop 2 only - the original has the image in s1, the texture in s3, the cursor x / y in
  s7 / fp and the state-1 texture's first half in s6; ours s3 / s1, s6 / s7, fp. Not moved by a
  second image variable, three declaration orders, px / py or block-local x / y in the cursor
  arm, the texture call as an argument, the 57 pragmas of `pragma_variants.py --set all`.
- `include/types.h`: `void func_001056F0(u64 *p)` / `void func_001057D0(void *h, int k)`
  (tu_00105100, asm), moved from the local copies of ScenePreBattle.c, tu_001B5390.c,
  tu_00250FD0.c, tu_002F9D10.c, tu_0030BFF0.c, PartsSugo6.c and im_manager.c (dropped). Same
  types everywhere; harness_all 138 units bad 0, check_parked 211 OK (same scores).
- Guide §6: the folded-label technique (`config/reloc_addrs.txt`), the interpolator store order,
  the no-op cast against CSE; the "tu_0034D1E0 promoted" block says the range is 0x399F50 now;
  the headers table rows of types.h and tu_0034D1E0.h.

## Step 2 leads (one run each, no gain)

- tu_001A1EB0 func_001A36D0 (88.7%): the no-op `(s32)p` in the player index of the store, the load,
  the chara read and their mixes (6 versions): 73.6-76.4%, worse; the parked best unchanged.
- tu_00278E50 func_00278FD0 (99.4%): case 3's store `G278->r2150[T278_TBL->st[k].last].f8 = 2`
  with `(s32)k`, `(s32)` / `(u32)` on the loaded id, `(s32)2`: all 99.4% (the a1 / a2 swap stays);
  the store after the character switch 98.1%. Parked file unchanged.

## Part 4: sc_ctrl func_001851C0 (0x8C0) MATCH in 9 runs

| function | size | runs | what made it match |
|---|---|---|---|
| func_001851C0 | 0x8C0 (560 insns) | 9 | head from the twin func_00185080; one `u32 i` for both loops with the bit clear as an inline on `int n`; the direct GameState member for the bits; `b` reused for the stage record; `(b + i)[8]`; one store of D_004E2FB0 after the if-chain; func_00184840 returns `int` |

- The scenario set-up (the battle path of func_00185A80): the stage record of
  D_004C7854[k] (func_0019CCF0 / func_00186470 / func_0023C870 as in func_00185080), the stage
  info record D_004C7844[0][id] (0x54 / 0x55 for modes 2 / 3) into D_004CA8AC, its count byte 7
  and up to 3 entry bytes copied to GameState + 0x4508 / 0x450E (the view `Sc1851Gs`), the zero
  stores, the bit array D_004E186E cleared (0x81 bits) on the first map, the unlock bits
  D_004E187D from func_001A3A70 .. func_001A3BD0 in mode 2, the time limit D_004E2FB0, then the
  set-up calls. New declarations in sc_ctrl.c (asm callees, the globals D_004CA8B4 / D_004CA8CD /
  D_004E2F9C / FA0 / FA4 / D_004E187D / D_004E0BF5), the inlines `sc_nob` and `sc_bclr`.
- Runs: first draft 67.3% (527 instructions: `u32` bit loop with the count 0x79 - the count is
  0x81, the `sltiu` constant + 8); `int` counter 67.4% (573); the inline with an int parameter on
  the same u32 counter 91.0% (565); the direct member + `b` reused for the record (head
  registers right) 91.4%; one D_004E2FB0 store + `int` func_00184840 + `(b + i)[8]` MATCH.
- **The build caught two orders the harness masks** (stores to different labels): the chained
  float store (`D_004E2FA4[0] = D_004E2FA0[0] = f()` gives FA0 first) and the zero stores (MWCC
  swaps each lui pair after the first: the source is address order B4, B0, C8, C9 .. FC3). Read
  them from `mwcc_try -f func --diff` (`<lo D_..>`) before building. sha1 OK.
- static_scan: func_001851C0 static now (its one caller func_00185A80; 118 / 118 still match).

## Where the batch stopped; what is left per unit

- Stopped at about 225 tool calls after part 4. Not started from step 3: sc_ctrl 0x18B1B0 (read
  only: 0x8E0 with `msub.s`, the GS packet words and two copies of one block - a long template,
  not a cheap one), PartsSugo6, MotionManager, ModelSugo6 0x2E6990, effect 0x1D0F10, MiniMap
  0x21ABF0 (all untouched).
- tu_0034D1E0: 22 of 25 C. Left: func_0034DEF0 (16.3%, wrong structure), func_0034FF80 (98.0%,
  the tail's alpha / x order), func_00351000 (97.0%, loop 2's register numbers).
- sc_ctrl: func_001851C0 done; 0x18B1B0 next in the list.
- tu_001A1EB0 func_001A36D0 88.7% and tu_00278E50 func_00278FD0 99.4%: the no-op cast did not
  help either; both stay parked as they were.

## For the next review

- **The no-op cast `(s32)i` stops MWCC's CSE of index math** (func_00351000: 76.6% -> 90.1%).
  §6's open item 0x22DAF0 got one run at the end: spo_seen's store with `(s32)id` recomputes the
  address and mask (1702 of 1714 instructions, was 1663): 74.4% -> 74.6%, parked file updated
  (`nonmatching/StatePostBattle/func_0022DAF0.c`). Its remaining 12 instructions are the slot
  copy's reload (the header's second point).
- **The harness masks the order of stores to different labels**; part 4 needed two fixes only the
  build showed. `mwcc_try -f F --diff` prints `<lo D_..>` names for our side: comparing that
  order with the asm before the build saves a commit-script run. A small tool that lists the
  compiled label order next to the original's could catch it in the harness.
- The folded-label technique (`config/reloc_addrs.txt` addends) lets any unit's `.rodata` start
  earlier when asm elsewhere reads labels inside a table; it is in §6 now.
- `include/types.h` got func_001056F0 / func_001057D0 (seven local copies dropped; every unit and
  parked score unchanged). sc_ctrl.c's func_00184840 returns `int` now (same code).
