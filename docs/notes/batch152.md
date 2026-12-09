# Batch 152 (real build): tu_001F2180 promoted; tu_001A1EB0 three more MATCH

Queue item 152.

## Summary

- **Step 1**: `staging/tu_001F2180.c` (batch 151) promoted as the C unit
  **tu_001F2180 = 0x1F2180-0x1F5F00** (the row as it stands, as queue item 152 decided),
  `.rodata` 0x37B350-0x37B400. `config/units.csv` row
  `tu_001F2180,c,0x1F2180-0x1F5F00,0x37B350-0x37B400,,` after MovieTelop. 47 of 49 C; the two
  parked files moved to `nonmatching/tu_001F2180/` (func_001F4A20 67.1%, func_001F51C0 97.1%;
  their `Check:` lines now point at `src/tu_001F2180.c`). `staging/tu_001F2180.c` removed.
- **Shared prototypes**: new `include/tu_001F2180.h` with func_001F4880, 4960, 4A20, 57C0,
  5A90, 5D00 on `Unit88 *`. sc_ctrl.c, tu_00197AB0.c, tu_001D5740.c and tu_001DB650.c include
  it instead of their local prototypes; tu_00197AB0.c and tu_001D5740.c cast their own unit
  view at the call (same code). The one conflict: tu_00197AB0's func_00197E20 needs
  **`u32 k`** for func_001F4A20's group (with `int k` it went to 95.2%, 6 bad); the header has
  `u32 k`. The owner tu_001F2180.c does not include the header (its view `T1F2U` is not
  `Unit88`; as tu_00147B30.c with model.h). harness_all (79 units, bad 0) and check_parked
  (every score as before) unchanged.
- **Step 2** (tu_001A1EB0's functions of 0x200-0x400, smallest first): **0x1A60E0 MATCH**,
  **0x1A3C40 MATCH**, **0x1A4460 MATCH**; 0x1A4AD0 parked at 62.6%. The unit's rodata grows to
  0x377BC0-0x377CD0 (adds jtbl_00377C00 of the asm func_001A3FA0 and jtbl_00377C60 of the new
  C func_001A60E0); `--data` 2 data OK, 47 / 47.
- **Step 3** (tu_0027C110, the size-byte lead of 0x284FB0): run on 0x280960 (3 runs) and
  0x285670 (3 runs), **no gain** (93.7% / 81.7%, below the parked 95.3% / 89.0%); not run on
  the twin 0x280520 (the queue said one fix serves both). 0x287030 not reached.
- Progress 39.320% (2726 / 4974 functions), sha1 OK.

## Step 2 per function

| function | size | result | what decided it |
|---|---|---|---|
| func_001A60E0 | 0x310 | MATCH | character unlock: the flag bit in D_004DEAB0.flags as direct members, chr[c].fEA (new T1AChr field), the stage from the inline `t1a_cstg` (a switch, its jump table at 0x377C60), `k = TBL->stg[k][0]` reusing k (a second local took a2), the "all unlocked" loop, then chara 0x1A |
| func_001A3C40 | 0x360 | MATCH | 24 stages, a sparse switch on an enum counter `T1AStg k` (keeps the constant-init guard); case order 0, 3, 5, 14, 15, 19, 22, 12, 11, 6, 20, 2, 4 (the compare chain runs in reverse); `int` return, `r = func_001A60E0(..)` in every arm (r in v0, the guard's delay slot). Prototype changed to `int func_001A3C40(void)` |
| func_001A4460 | 0x3A0 | MATCH | battle start by game mode; one pointer `g0` reused for both gauge records (`T1A_BE(0)` / `T1A_BE(2)`: two pointers gave t1 for a3, 96.6%); the floor `n = D_004E2FA8[0]` read once after the wrap (90.5% -> 96.1%); the reset loop is func_001A4F70's with `t1a_set08m`, which moved from the two parked files into the unit |
| func_001A4AD0 | 0x360 | parked 62.6% | the item-effect timers; see its file |

New types in src/tu_001A1EB0.c: `T1ASc`, `T1ABe` + `T1A_BE(k)` (D_004E5BE0.e[k] seen with its
gauge `g` at 0x80 and fBC), `T1AFxSide` / `T1AFx` (D_00583100), `T1AStg`; T1AEnt gained f86 /
f88, T1APl.f20[] is now `u32` (func_001A4AD0 compares them unsigned), T1APl.f43 named. Externs
D_004E0BFC, D_004E2F74, D_004E2F78, D_00583100, D_004E2FCC .. FD2 (s16). types.h:
func_001A4460's comment says C.

### Parked details

- **func_001A4AD0** (0x360, 62.6%, 97 bad of 214): every block's shape is right; left is the
  timer loop's three induction variables (the original keeps k in t8, 4k in t7 and pl + 4k in
  t6). The pragma sweep's best (`repositioncode` off, 65.4%) is not kept. Tried (8 runs): one
  pointer IV (56.5%), the decrement through `&f20[(u32)k]` (kept), pointer locals and inlines for
  the decrement, the level as an inline, one read for both tests. Next idea in its file (a byte
  offset IV, or a second array view of the timers).

## Step 3: tu_0027C110

- **0x280960** (3 runs): the 0x284FB0 form (x via u32 `c1lw`, `1 == D_005C127F[0]`; z via int
  `c1il`, `D_005C127F[0] == 1`) shares the size load but the flag byte's store moves into the
  `bne` delay slot and the 1 gets v1: 93.7%, as batch 145's shared-load forms. Swapped, right-hand
  `* 330.0f`, z first, cell pointer locals, a u8 flag store, `u32 k`, u32 + u32, swapped
  spellings: none better. Recorded in its file.
- **0x280520**: not run (twin; note added to its file).
- **0x285670** (3 runs): the same form gives 180 insns (shared load) but 81.7%: the size load is
  scheduled before the ord[turn] load, as `same_lvalue`. Volatile turn / ord, a player pointer, a
  turn local, cell pointer locals, the size byte in a u8 local: none above 81.7%. Recorded.

## What remains

- tu_001A1EB0: 0x1A4AD0 (62.6%) and the batch 148/149 parked files; the 0x400+ functions.
- tu_0027C110: 0x280960 / 0x280520 / 0x285670 need another idea than the shared size load
  (the scheduler is the problem, not the number of loads); 0x287030 (0x5E0, VU0 add, mode init)
  untouched: m2c shows ~20 game words D_005BE120 .. 134, three cell selections and one vu0 add.

## For the next review

- The owner of a header does not include it when its own view of the struct differs
  (tu_001F2180.c / T1F2U vs Unit88); callers cast. Same as tu_00147B30.c with model.h.
- func_001F4A20's `u32 k` in the header is load-bearing for tu_00197AB0's func_00197E20.
- t1a_set08m now lives in src/tu_001A1EB0.c; the parked 0x1A4F70 / 0x1A50E0 files use it from
  there (scores unchanged).
- The size-byte lead of batch 147 is spent for 0x280960 / 0x285670.
