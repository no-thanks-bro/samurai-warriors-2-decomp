# Batch 301 - one fresh function and parked ones with a model (real build)

## Part A

### Summary

func_00281FD0 (tu_0027C110, 0x1700, 1470 insns) **MATCH**, +1 function, 5888 bytes: the unit's last untried function. A
player stands on another player's square in the war version of func_00281420: he pays a third of its price (steps 1 to 7,
that function's), is asked if he fights for the square (8, 9: he pays its price), the strip of battles rolls (10 to 12), the
battle is set up (13 to 15), or he buys new icons for 500 each (20 to 22). It is static now: both callers
(func_00283810, func_00285EF0) are C functions of the unit. Its jump table at 0x38C340 comes from C; the
unit's range already covered it. Standing line 3: `staging/fixes/` and `staging/improved/` were empty at the start.

| step | score |
| --- | --- |
| first draft, func_00281420's steps with new ones from the asm, 108 versions | 82.2% |
| a third of the price, not half (0xAAAAAAAB); a pointer local for the money; `-price + money` | 91.5% |
| the money pointer defined after the pad value | 93.5% |
| the pad inlines with an int index (t27_trigi) | 93.7% |
| the stores of steps 5, 12, 13 and 22 in the right order, step 7's square in a local read through the enum index | 99.9% |
| that local an int, cast to u32 for t27_look; the flag byte's first store apart | MATCH |

Runs: 16 variants files, over the item's ten: eight are one-part sweeps started together in one call. 18 more, with
no new result, were lost to a mistake: the template was `T.c` and the output `t.c`, one file on Windows, so the first
sweep overwrote the template.

### New idioms (in the guide)

Three entries at the end of docs/guide/idioms.md, one index line each: a flag byte stored three times, a pointer local for a
member defined after the first values, one permutation sweep per switch arm.

### What changed outside the function

- `sugoroku.h`: func_0028A820, func_002892D0 (from their units), func_00337ED0 / func_00338910 / func_00339300 (from
  tu_00329680.c); `PartsSugo6.h`: func_00296290, func_002962C0.
- T27_MODE and t27_b0 moved up in the unit, unchanged.
- `tools/mwcc_try.py --data`: the unit 92 / 92; `tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 200 parked
  files, 0 broken, the unit's five keep their scores.

### What remains in the unit

Parked: func_00280520, func_00280960 (Part C), func_00284FB0, func_00285670 (Part D), func_00288190.

### For the next review

- The first b4 store of step 8 (`((SgBits *)((u8 *)&D_005C1310 + 0x505))->b4`) is a form that gives the original's code, not
  a likely source: it works because the offset lies past the declared struct. The source may have been written otherwise.
- `tools/gen_variants.py` could refuse an `-o` that is its own template (compared as real paths). Not done here.

## Part B

### Summary

func_00267350 (tu_00260250, 0xCE0, 822 insns) **MATCH**, +1 function, 3296 bytes. It draws a player's gauge panel each frame,
func_00264A70 at the other place. The unit has no asm function left (16 / 16). It stays global (func_00204790 of tu_001FEBA0
calls it). No data range or shared header changed.

| step | score |
| --- | --- |
| the parked file | 87.6% |
| the twin's locals, u8 inlines and declaration order; the pointer g or the plain member (same score) | 88.2% |
| the end x of the musou and life bars through the shared local x | 98.2% |
| the icon loop's x in a local of its own | MATCH |

Runs: 3 variants files (48, 32 and 8 versions); the third only looked for the plainest form that matches.

- The item's lead was right for the life tests (`slt v1`) and for pl / l (s0 / s1 now), but these two did not show in the
  score: what was left was the two forms of x.
- `dy` as a `?:`; with if / else 85.9%. The last-icon test is `n - 1 != i`, as in the twin (`i != n - 1`: 1 difference).
- The twin's int local for the full-life test is not needed here.

### New idioms (in the guide)

Two entries at the end of docs/guide/idioms.md, one index line each: a packet's end x as a statement in the shared local, a loop's
x in a local of its own.

### What changed outside the function

- The stale `(asm)` mark at func_00267350's prototype in tu_001FEBA0.c is gone; the parked file is deleted.

### What remains in the unit

Nothing.

## Part C

### Summary

func_00280960 (tu_0027C110, 0x400) and func_00280520 (0x440) **MATCH**, +2 functions, 2112 bytes. The squares marked by the
path search go down / up one after the other. Both stay global (tu_00329680, tu_00337D30 call them). No data range changed.

| step | func_00280960 | func_00280520 |
| --- | --- | --- |
| the parked files | 95.3% | 95.5% |
| the item's lead alone: `t27_cells(D_005C127A.size, k)` / `t27_cellsu(...)`, 15 forms (flag store, inline pair, size) | 93.7% | not run |
| the size through the board block, 20 forms | MATCH | - |
| the same form written into the unit | MATCH | MATCH at once |

Runs: 2 variants files for the first function, none for the second.

- The lead (size as an argument) gives the one load, but it alone is no better than the shared-load forms the header listed:
  the scheduler moved the load above the mark's store. `regwhatif.py` showed it (the stored and the loaded value both a2
  in the original, live together in ours).
- Matching: `z = *(u8 *)(D_005BE140 + 0x313F);` in a local for both inlines, or `D_005BE140[0x313F]` in each argument. The
  other block forms (byte offset with a cast, a struct view) in each argument load the size twice (91.4%); in a local they
  match. The local is used in the unit already (`int z`, the camera of an earlier function).

### New idiom (in the guide)

One entry at the end of docs/guide/idioms.md with its index line: a value loaded once and tested twice after a flag byte's store.

### What changed outside the functions

- `sugoroku.h`: the two prototypes (copies in tu_00329680.c and tu_00337D30.c gone; `int *out` for `void *p`), func_00288DB0 /
  func_00288F40 from tu_00288D20.c.
- T27Sq (tu_0027C110.c) names its flag byte f4 (SgBits, b0 = marked) in place of `pad3[3]`.
- `docs/parked_triage.md` written again (`tools/check_parked.sh --triage`): it still listed functions matched since batch 297.
- `tools/mwcc_try.py --data`: the unit 94 / 94; `tools/harness_all.py`: 238 units, 0 bad; all parked files compile.

### What remains in the unit

Parked: func_00284FB0, func_00285670 (Part D), func_00288190.

**For Part D**: try the size through the block first (`z = *(u8 *)(D_005BE140 + 0x313F)`), not only `D_005C127A.size` as the
argument: the lead alone was not enough here. Whether a store stands before the load there was not checked.

### For the next review

- `static_scan.py` names func_00288D20 (tu_00288D20) as a static candidate; not tried here.

## Part D

### Summary

func_00285670 (tu_0027C110, 0x2D0) and func_00284FB0 (0x6C0) **MATCH**, +2 functions, 2448 bytes: two states of the board
game's turn (3: the human player's buttons; 1: the event of a message square). Both are static now: only func_00286D40, a C
function of the unit, calls them. No data range changed.

| step | func_00285670 | func_00284FB0 |
| --- | --- | --- |
| the parked files | 89.0% | 88.6% |
| the position through the unit's inline t27_cellpos (size as an argument, the square as a parameter) | MATCH | 98.8% |
| the money in an int local before the `% 4` test | - | MATCH |

Runs: 2 variants files each (108 + 4 and 84 + 54 versions).

- The lead (size as an argument) was right. The form Part C needed (the size in a local through the board block) gives 96.7% at
  most here: no store stands before the load.
- In func_00284FB0 the same inline also closed the square read twice. The pad inlines of batch 297 (lead 3) were not needed:
  t27_trig and t27_trigw stay as in the parked files.
- `t27_trigi` scored the same as `t27_trigw` in func_00284FB0.

### New idioms (in the guide)

Two entries at the end of docs/guide/idioms.md, one index line each: a global byte loaded once, late, and tested twice; `a % 4 ==
b % 4` with b loaded first.

### What changed outside the functions

- `ModelSugo6.h`: func_002E87B0 / func_002E8A80 (the local copies in tu_0027C110.c and tu_00337D30.c are gone).
- T27_CURSOR (tu_0027C110.c): the block both functions share, the first die's model put on a square.
- Both parked files are deleted; `docs/parked_triage.md` written again.
- `tools/mwcc_try.py --data`: the unit 96 / 96; `tools/harness_all.py`: 238 units, 0 bad; 195 parked files, 0 broken.

### What remains in the unit

Parked: func_00288190 (99.6%), no lead from this part.

## Part E

### Summary

func_001A0580 (tu_0019E2E0, 0x5A0, 360 insns) **MATCH**, +1 function, 1440 bytes: gives a player experience points and levels
his character up. All four misses of the parked file (91.1%) closed, each on its own. It stays global (ItemModel.c,
StatePostBattle.c and tu_0017D360.c call it). No data range changed.

| miss of the parked file | what closed it | alone |
| --- | --- | --- |
| (1) the level's spilled copy | `u32 l = lv;` with lv a u8 | 94.4% |
| (2) the item byte's 0xD8 folded into the symbol, `mult` swapped | the unit's inline t19e_cnt (enum index), the rate byte through an inline | 91.7% |
| (3) both `MAX(f10, k) - k`: v0 / v1 swapped | one inline with u64 parameters, t19e_less | 93.9% / 93.1% |
| (4) the character's exp sum swapped | the sum in two statements | 91.4% |

Runs: five sweeps, one per miss (72 versions), one run with the winners together (32 versions, all MATCH), three to clean up
(24 versions).

- The clean-up removed the pragma `opt_arithtransformation off` (the side's 0 / 1 in a T19ESide local, set in both arms, as
  elsewhere in the unit) and the parked file's own types: the function uses T19E_GS, T19E_TBL, T19E_ST and GameChara.
- The character's pointer has to be a GameChara: a T19EChr pointer starts 4 bytes later and gives 90.3% (at that point still
  with the plain 0 / 1 and the u8 prototype below).

### New idioms (in the guide)

Three entries at the end of docs/guide/idioms.md, one index line each: a u8 copied into a u32 local; MAX of two u64 minus the
second; a u64 sum's operand order.

### What changed outside the function

- `include/tu_00260250.h` (new): func_00262740; the local prototype in tu_00260250.c is gone.
- T19EPl has the members f10, f20, f3C, f3E; T19ETbl's exp has 0x32 words (tu_00260250.c's size); t19e_rate and t19e_cnt
  stand above their new first user.
- func_00201470 keeps a local prototype with int parameters: its definition (tu_001FEBA0.c) takes u8 a, u8 lv, and with those
  types this caller gets two `andi` the original does not have.

### What remains in the unit

func_001A0380 (62.2%, parked). Not tried here. Its header's untried lead, the flag word and the counters as members of the
player struct instead of the T1A0Pl view, is now cheap to test: T19EPl has them.

### For the next review

- One sweep per separate miss, then the winners together, closed in one sitting what one grid of all parts had not
  (batch 297: 128 versions).

## Part F

### Summary

Study 312's five PartsSugo6 fix files go in, in two commits. **First commit: func_002933F0 (0x6C0), func_00293B70 (0xA20),
func_002952B0 (0x9F0), func_0029B250 (0x7C0)**, all MATCH and static, +4 functions, 8848 bytes.

| address | size | runs | what it needed |
| --- | --- | --- | --- |
| 0x2933F0 | 0x6C0 | apply | nothing outside the function |
| 0x293B70 | 0xA20 | apply | nothing |
| 0x2952B0 | 0x9F0 | apply | nothing |
| 0x29B250 | 0x7C0 | apply | the four edits of its header, below |

Checks: `tools/check_fixes.py --apply` on the four: 4 MATCH, the unit 83 / 83, data OK, all three layouts OK;
`tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 195 parked files, 0 broken, the unit's three keep their scores.

### What changed outside the functions

- `src/PartsSugo6.c`: func_0028D090 takes `f32 sx, f32 sy` before `int b, int c`; func_0029A5C0 is `static int` without a return.
- `config/symbol_addrs.txt`: `dpmul = 0x1251C0` (was func_001251C0). Splat takes no text after `type:func` on such a line: the
  comment has a line of its own.
- `config/units.csv`: the unit's `.data` ends at 0x36CB50, its `.sdata` at 0x39C190 (both the ends of the file map's rows).
- `tu_002F9D10.h`: func_002FBB50 / func_002FCC00, instead of the fix file's local prototypes.
- The idioms of study 312's Parts A, B, D and E: thirteen entries at the end of docs/guide/idioms.md, one index line each.

**Second commit: func_0029C7A0 (0x8E0)** MATCH, +1 function, 2272 bytes, alone because of its data range. The fallback was not
needed.

- `config/units.csv`: the unit's `.rodata` ends at 0x38D390 (was 0x38D300), the end of the file map's row.
- `INCLUDE_RODATA` for the shared vector D_0038D300 above func_0029C020; the unit's extern is `const u8 []`, its two readers
  and the parked func_0029C020 cast it to `(f32 *)`. The `--data` line `layout .rodata GAP` names that item: the build fills it.
- Its callees func_002962F0, func_002970C0, func_00298390 and func_00299220 are static now (no asm caller is left).
- `PartsSugo6.h`: func_0029C7A0 (instead of the copies in tu_0027C110.c and tu_00327170.c); `sugoroku.h`: func_0028A7F0 (the
  copies in tu_00289F90.c and tu_00337D30.c are gone).
- Three idioms of study 312's Part C: at the end of docs/guide/idioms.md, one index line each.
- Checks: `tools/check_fixes.py --apply`: MATCH, the unit 84 / 84, both jump tables OK; `tools/harness_all.py`: 238 units, 0
  bad; `tools/check_parked.sh`: 195 parked files, 0 broken.

### Timing

First group (four files): 484 s from the first edit to the commit script's `RESULT:` line.

### What remains in the unit

PartsSugo6 is 84 of 87 C. Parked: func_00298590 (96.6%), func_0029A6F0 (39.7%), func_0029C020 (72.2%).

### For the next review

- `docs/parked_triage.md` lists two parked files of Stage as matching already (func_00195130, func_001954B0: `WAITS:`). Not
  looked at here; their headers should say what they wait for.
- The screen-to-GS inline (mn_scr, t260_scr, t1b5_scr, ps_scr) stands in four units under four names: it could move to a
  shared header once.
- The Part F tick in `docs/queue.md` went in with commit f5b9d2b (batch 314 Part B): both agents had the file open, and that
  commit took the whole file. Nothing was lost.
