# Batch 205 (real build): promote tu_001FEBA0 and tu_00260250

## Summary

- **tu_001FEBA0 promoted** (staging file of batch 204): new C unit 0x1FEBA0-0x204B00, 9 of 16
  functions C (all MATCH), 7 `INCLUDE_ASM` (two of them parked: func_00202100 89.4%,
  func_00203690 96.7%, now in `nonmatching/tu_001FEBA0/`). sha1 OK at the first build.
  - `config/units.csv`: `tu_001FEBA0,c,0x1FEBA0-0x204B00,0x37BB40-0x37BB80,,` between
    StgTexture and tu_00204B00. `.rodata` = func_00204350's two jump tables (`--data`: both OK);
    `.data` 0x369130-0x369150 stays extern (its users func_001FF360 / func_00201470 are asm).
  - `.bss` boundary (the main session's decision, one look): `tools/users.py` for D_00583100,
    D_005833E0, D_005833E8, D_00583488 (every symbol of 0x583100-0x583498) lists tu_00151020,
    tu_001A1EB0, tu_001FEBA0, tu_00250FD0, tu_00260250, tu_00268030, tu_002691D0, tu_0026A1B0 -
    no user in StgTexture.c. The file map's `.bss` split StgTexture.c / tu_001FEBA0 moved from
    0x583498 to 0x583100 (`config/file_map.csv`; labels only, the symbols stay extern). sha1 OK.
  - Linkage: `tools/static_scan.py tu_001FEBA0` gave 5 candidates; **4 made static**
    (func_001FF2D0, func_00201FA0, func_00203E20, func_00204790). func_00202090 stays global:
    static, it took the parked func_00202100 (its caller) from 89.4% to 83.2%.
  - Guide §6: block "tu_001FEBA0 ... promoted (batch 205)" with batch 204's idioms.
  - No shared header: the unit's types (T1FEHud, T1FEBuf, ...) stay local (batch 204's list);
    D_004E2F84 / D_004E2F88 local externs.
- **tu_00260250 promoted** (staging file of batch 206): new C unit 0x260250-0x268030, 11 of 16
  functions C (all MATCH), 5 `INCLUDE_ASM` (func_00261DB0 parked 97.8%, now in
  `nonmatching/tu_00260250/`; func_00262770, func_00264A70, func_00265BD0, func_00267350 not
  started). sha1 OK at the first build.
  - `config/units.csv`: `tu_00260250,c,0x260250-0x268030,,,` between tu_0025CDA0 and
    tu_0027C110 - no `.rodata` column (the main session's decision: the three tables stay
    extern; `rodata_range.py`'s 0x38BC42-0x38BC80 ignored). `.bss` row unchanged (extern).
  - Linkage: `tools/static_scan.py tu_00260250` gave 9 candidates, **all 9 static**
    (func_00260250, func_00260650, func_00260760, func_00260E80, func_00261270, func_00261870,
    func_00261B50, func_00262140, func_00262240); the unit and the parked file unchanged.
  - Guide §6: block "tu_00260250 ... promoted (batch 205)" with batch 206's idioms.
  - No shared header for the two units' calls: tu_001FEBA0.c declares tu_00260250's entry
    points with `void *p` (`func_00262770`, `func_002645E0`, `func_00264A70`, `func_00265BD0`,
    `func_00267350`), tu_00260250.c defines them on its own `T260Part *`; both views stay local
    (no conflict in one file; a header would need an incomplete tag for T260Part first).
- `tools/harness_all.py`: 120 units, 0 bad; `tools/check_parked.sh` on both new units' parked
  files: scores as in their headers.

## Large functions (step 2)

| function | size | runs | result / what made it match |
| --- | --- | --- | --- |
| func_001FEBA0 | 0x730 | 7 | MATCH (a `gen_variants` template): everything but the registers was right at the first compile (77.8%); `T1FESt *const s = &D_00583498;` (the plain pointer gave a separate `lui` for s->f00); the locals declared b, m, t, r, q, j (97.6% after a 120-order permutation run with b first); the head's 9-loop counting with **j** (the buffer loop's j is then a later web of j and takes s3 below the compiler's IVs, MATCH). Static (its caller func_00204350 and the parked files unchanged). |
| func_00202440 | 0x860 FPU | 3 | MATCH (template): 95.1% at the first compile; the locals declared h, i, hide, y0, y1, q, q2, n, t (i before hide: hide takes the lower stack slot 0xF0; n after q2: n takes s4) - one 12-order permutation run; the three row colours as a `switch (n)` (if chains: 91-92%); the counts through `T1FE_CNTV` (func_00203690's volatile reload, now a unit macro). Static. New type `T1FESc` (0x310, the score panel at T1FEBuf 0x9CF0, one per player: fr[3], a[3], h0, b[3], h1). |
| func_00267350 | 0xCE0 FPU | 10 | **PARKED 80.2%** (`nonmatching/tu_00260250/func_00267350.c`; 82.2% once func_00261DB0 is C and static). Blocked by func_00261DB0: see below. 60.8% at the first compile; the life colour through `q2 = &p->f2D0[3]` and `x = w + 0x10` locals for the bar ends 75 -> 79%; `dy = pl == 0 ? 0 : 0xC0`; the w8x order w80, w84, w82 with `f = 250 * r` shared 82.2%. |
| func_00202CA0 | 0x9F0 FPU | 3 | **PARKED 58.1%** (`nonmatching/tu_001FEBA0/func_00202CA0.c`, under 70% after 3 runs). Scheduling only: the head, sums, widths and f1C branches are right; `0.0f < sb` / `1.0f <= t` fixed the float tests; from the bars on the original loads w[] before the quad's xyz0 store, ours after; int / long locals for the X words: 31-35%. |

func_001FEBA0's form: the HUD's `T1FEBuf.fD4B0` became `T1FEQuad fD4B0[9][2]` (was `T1FEPair
fD4B0[9]`; func_001FF2D0 still matches with `[j][0]` / `[j][1]`); new `T1FESt` for D_00583498
(int f00, s16 f04[9], s16 f16[9], u8 f28[4]; 0x2C); macros `T1FE_ALPHA` (the GS ALPHA fields),
`T1FE_ST` / `T1FE_ST2` (MiniMap.c's float-constant ST words through f32 locals) and `T1FE_UVJ`
(the tail's seven UV blocks: `q = &b->fDA50[j]` with its two UV words, then the four words of
fD4B0[j][0..1] copied from q - MWCC spills the shared constants to 128-bit stack slots, which is
what the batch 204 notes read as "stack temporaries"). The 64-bit constants needed no special
spelling (`T1FE_ALPHA(0, 1, 0, 1, 0x80)` and the literal `((u64)0x80 << 32) | 0x44` compile the
same), the texture choice is an if / else with two full calls (a ternary id: 67%).

**MWCC uses a static C callee's registers (found on func_00267350).** The original keeps
`y = dy + 0xA7` in **t6** across the calls of func_00262240 and func_00261DB0 (both earlier in
the unit): MWCC knew those callees leave t6 alone. With func_00261DB0 as `INCLUDE_ASM` (parked,
97.8%) the compiler must assume a full clobber, so y goes to a saved register and pl / dy / l
shift by one (79.4%); with the parked C body pasted in and made static the same template gives
81.5% (C but global: no change). So a function whose caller-saved temporaries live across a
call into the same unit can only match once that callee is C **and static** - match the callee
first. func_00267350 is parked until func_00261DB0 matches.

**MWCC float compares.** `a > b` / `a >= b` compile as the inverted `c.le.s a, b` /
`c.lt.s a, b` with `bc1t` to the else; `b < a` / `b <= a` as `c.lt.s b, a` / `c.le.s b, a` with
`bc1f`. When the original has `c.lt` / `c.le` with `bc1f`, write the test with `<` / `<=`
(func_00202CA0: `0.0f < sb`, `1.0f <= t`).

## Parked this batch

- `nonmatching/tu_00260250/func_00267350.c` 80.2% (blocked by func_00261DB0, see above).
- `nonmatching/tu_001FEBA0/func_00202CA0.c` 58.1% (scheduling of the w[] loads).
- Moved from staging: func_00202100 89.4%, func_00203690 96.7% (tu_001FEBA0),
  func_00261DB0 97.8% (tu_00260250) - scores unchanged by the promotions.

## What remains in the two units

- tu_001FEBA0 (11 of 16 C, all MATCH): asm func_001FF360 and func_00201470 (not started;
  the `.data` 0x369130-0x369150 users), func_00202100 (parked 89.4%), func_00202CA0 (parked
  58.1%), func_00203690 (parked 96.7%).
- tu_00260250 (11 of 16 C): func_00261DB0 (parked 97.8%; matching it unblocks
  func_00267350), func_00262770, func_00264A70, func_00265BD0 (not started), func_00267350
  (parked 80.2%).

## For the next review

- Order for tu_00260250: func_00261DB0 first (its header lists the one class left; keep it
  static once it matches), then retry func_00267350 from its parked file (82.2% at once).
- The units' types stay local (no shared header); func_00267350's battle-entry and
  game-state views (T260E, T260Life, T260Gs) live in its parked file's prelude, not in src.
- Process slip: the part 4 commit was started detached (`( ... &)`) by mistake; nothing in
  `src/` was compiled or edited while it ran (only scratch copies), and it committed and
  pushed normally (8b367a5). The part 5 commit was moved to the background by the tool
  runner after 3 minutes; again nothing touched `src/` until it finished.
