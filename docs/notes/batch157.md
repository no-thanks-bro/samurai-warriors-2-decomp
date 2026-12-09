# Batch 157 (real build): tu_002F5C40, tu_00240CE0, tu_00241190 and tu_00243DB0 are C units; func_0023C9A0 MATCH

Queue item 157.

## Summary

- **Step 1**: batch 158's staging files are the new C units **tu_002F5C40**
  (0x2F5C40-0x2F75C0, 21 functions) and **tu_00240CE0** (0x240CE0-0x241190, 8 functions), with
  `tools/promote.py`: 21 / 21 and 8 / 8 MATCH, nothing parked. The file map's rows unchanged
  (config/units.csv: one row each, no data columns). Skeleton alone: sha1 OK, same progress.
  The staging files are deleted (nothing parked was left of either unit).
- **Step 2**: the rows **tu_00241190** (0x241190-0x2413E0) and **tu_00243DB0**
  (0x243DB0-0x243FC0) are small C units written straight into the build from the C in
  docs/notes/batch158.md: 2 / 2 MATCH each at the first compile.
- **Step 3** (what item 155 step 3 did not reach):
  - **func_0023C9A0** (tu_0023C8C0, 0xD00, asm before): **MATCH** at the second run. It is the
    twin of StatePreBattle.c's func_0022FB10 (the pre-battle camera at each page).
  - **func_001A1F20** (tu_001A1EB0, 0x870): decoded in full, parked at **30.3%** after 7 runs
    (the rule: a large function under 70% after 3 runs). Header of
    `nonmatching/tu_001A1EB0/func_001A1F20.c` says what it does and where the diff starts.
  - func_00287030: not tried. It is the same class as tu_0027C110's four parked selection
    functions, and the one lead left for that class (batch 155's ternary macro) is dead - below.
  - The tu_001A1EB0 loop-1 remainder class (func_001A7580 96.1%, func_001A6FD0 92.9%,
    func_001A72A0 95.1%): looked at, nothing compiled - below.
- After the batch: sha1 OK, **41.289% (914,592 bytes; 2847 / 4974 functions)**; harness_all 85
  units, bad 0; check_parked 143 files OK (one new: func_001A1F20).

## Step 1 and 2: the four units

| unit | range | functions | how |
|---|---|---|---|
| tu_002F5C40 | 0x2F5C40-0x2F75C0 | 21 | promote.py from staging (batch 158's table) |
| tu_00240CE0 | 0x240CE0-0x241190 | 8 | promote.py from staging (batch 158's table) |
| tu_00241190 | 0x241190-0x2413E0 | 2 | written from batch 158's notes: func_00241190 (kind 7, class 0), func_00241300 (dispatcher) |
| tu_00243DB0 | 0x243DB0-0x243FC0 | 2 | written from batch 158's notes: func_00243DB0 (class 0), func_00243F20 (dispatcher) |

- Each unit keeps its own view of the 0xC0-byte battle entry (`T2411E`, `T243DE`) and its own
  `static inline` chance helpers, as the staging files did; the callees' prototypes are local
  (owners asm: tu_002B8110, tu_002B85C0, tu_0033AAC0 and others).
- func_00241300 has the stage test `(D_004E2F70[0] & 8) && D_004E2DC8[0] == 5` before its switch
  (then `func_0033B430(e, 0)`); func_00243F20 has none.
- `staging/tu_002F75C0.c` (batch 160) still names `staging/tu_002F5C40.c` /
  `tu_00240CE0 (staging)` in two comments: the C is in `src/` now. Its harness does not include
  them, so nothing breaks.

## Step 3: func_0023C9A0 (MATCH)

- Written from StatePreBattle.c's func_0022FB10 with this menu's page word `D_0059AA54` and page
  call `func_002BC070`. Cases 9 / 10 are empty; case 12 sets `D_0039C410 = 1` unless
  `D_004E2F7C[0] == 1`, else the battle start (`func_0017C020` / `func_0017C150`, the mode
  request and the mode step, `func_001D83F0`). New local helper `t23_mode_step()` (a copy of
  StatePreBattle's `mode_step`).
- **Case bodies come out in source order**: case 6 is written before case 5, as the original's
  body order is.
- First compile: MATCH* with `inconsistent: D_0059AA77, D_0059AA78` - a store-order swap.
  Writing `D_0059AA78[0] = 0;` before `D_0059AA77[0] = 0;` in case 3 gave MATCH.
- **Moved to include/types.h** (both units read the same stage tables): `u8 D_00399860[][16]`,
  `QVec D_003999B0[]` / `D_00399C50[]`, `f32 D_00399F48[]` / `D_00399F4C[]`, `int D_005C5418[]`
  (ScenePreBattle.c's W.f328) and `void func_0034C150(void *p, int k)` (tu_0034B300, asm).
  StatePreBattle.c dropped its copies, StatePostBattle.c its `D_005C5418`. Every unit and parked
  score unchanged.
- New externs in tu_0023C8C0.c: `D_0059AA80[]` (the later duplicate near the 0x240230 comment
  removed), `D_0039C410` (.sbss, asm owner), `D_005C4D34[]` (tu_002BBF00's .bss: the stage record
  index), `func_002C9D70` (tu_002C2160, asm).
- func_0023D6A0 was compared with StatePreBattle's func_00230900: not a close twin (the player /
  pad structure differs), not tried.

## Step 3: func_001A1F20 (parked, 30.3%)

- The battle drop roll (full description in the parked file's header). Seven runs: the first
  ones fixed the template (`sc_ubase.h` for `D_004C7850`; the `T1A_RAND` / `t1a_rnd` macros are
  defined after this function in src/tu_001A1EB0.c, so the template carries its own copy).
- The five .data tables: the original copies each word to the stack with `lwc1 / swc1`. A
  whole-struct copy gives `lq / sq` (30.7%), unions indexed through a cast 31.1%, element copies
  from per-word externs give the original's form (30.3%, the parked version).
- The diff is a cascade from the first block: the original uses no s-register (frame 0x80, only
  ra saved; every value in t0-t9) and computes the entry pointer before the `D_004C7850` load;
  ours saves s0 (frame 0x90) for the pointer IV of the `TBL->kind` loops. The next try: a loop
  form that keeps those loops out of s0.

## Step 3: leads checked and dropped

- **The ternary macro for tu_0027C110's selection class** (batch 155's lead): tried on the
  parked func_00285670 (best 89.0%): the ternary forms score 72.8% - `sq * 14` is CSE'd across
  the arms. **Dead lead.** func_00287030 (same class, the fifth sibling) is therefore not tried;
  the class needs a new idea, not more runs.
- **tu_001A1EB0's loop-1 remainder** (func_001A7580, func_001A6FD0, func_001A72A0): the original
  is `addu a0, GS, i; sb 0x25AA(a0)` (the base plus the counter, the member offset in the
  displacement); ours is `addiu v0, i, 0x25AA; addu v0, GS, v0`. Not tried yet: integer address
  arithmetic, e.g. `*(u8 *)((u32)&D_004DEAB0 + i + 0x25AA)`, or a `u8 *` local set to
  `(u8 *)&D_004DEAB0 + i` per pass. A small od.sh study (scratch file, one loop) would settle it
  for all three.

## New idioms (in guide §6, after the 0x2406E0 block)

- A matched function in a sibling unit is the template; the case bodies follow source order (not
  the jump table's order); a byte-store swap shows as MATCH* with the two labels named.
- Small rows from a harness agent's note go straight into the build.

## For the next review

- Four new C units, 33 functions, all MATCH; func_0023C9A0 MATCH.
- Parked: func_001A1F20 30.3% (new).
- The tu_0027C110 selection class (parked func_00280520, func_00280960, func_00284FB0, func_00285670; func_00287030 still asm) has no
  lead left; it needs a fresh look (perhaps the original's loop shape, not the expression form).
- The loop-1 remainder study above is the cheapest next lever in tu_001A1EB0 (three functions
  at 93-96%).
