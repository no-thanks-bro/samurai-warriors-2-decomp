# Batch 220 (harness only): the rows before tu_0027C110.c - tu_0027B5C0 + tu_0027C0C0, tu_00278E50

## Summary

- Two new staging files, nobody had tried these rows:
  - `staging/tu_0027B5C0.c` - the rows tu_0027B5C0 (0x27B5C0-0x27C0C0, 20 functions) and
    tu_0027C0C0 (0x27C0C0, 1 function) as **one unit** (boundary below): **20 of 21 MATCH
    in the harness** (0xAE0 bytes, 2 of them VU0), `func_0027BC30` (0x70) parked at 92.0%
    (`staging/nonmatching/tu_0027B5C0/func_0027BC30.c`). 13 matched at the first compile.
  - `staging/tu_00278E50.c` - the row tu_00278E50: **its 12 functions under 0x400 all MATCH**
    (0x3D0 bytes) at the first compile, `--data` OK for its two jump tables. The giants
    0x278FD0 (0x1470) and 0x27A620 (0xF30) stay `/* func_X: asm */` (not for this item).
- 32 functions, 0xEB0 bytes in total; 1 parked.
- Both files pass `mwcc_try.py --data` against the live `include/` (no header was changed);
  `tools/check_parked.sh staging/nonmatching/tu_0027B5C0` = OK 92.0%.
- `tools/loop_guards.py --unit` for tu_0027B5C0, tu_0027C0C0, tu_00278E50: no loop with a
  constant-init guard.

## What the units are

**tu_0027B5C0 (+ tu_0027C0C0): the sound commands of the battle's event scripts.** The
script state is tu_001DEA00.c's `TdeScr` (here the view `T27BScr`), the event side is
`D_0039C5C0`. Per side 16 sound slots (`T27BSnd`, 0x20: position, time, handle, sound id,
used) and one listener record (`T27BCtl`, 0x20: the saved point, a `QVec *` to the point
that follows the camera, a u16 mode), both from the event heap (`func_00217780`).
`func_0027C0C0` is a class handler of tu_001DEA00's class table D_00368FD0 (word 7); it
runs opcode `f08[5]` through D_0036C990, whose 8 words are this row's handlers 0x27B910 ..
0x27BE90 (exactly tu_001E2F60.c's func_001EA2D0 / func_001EA320 shape). tu_001DEA00.c
calls func_0027B860 (the script's sound word f4C), func_0027BF20 (per frame), func_0027BFC0 (end),
func_0027C020 (time) and func_0027C040 (start).

**tu_00278E50: two game states.** The state table at .rodata 0x374300 (tu_00100240's row;
spimdisasm prints it as `.float`s: entries of 0x24 bytes = the state number and seven
handler words, no relocations) has state 3 = 0x278E50, 0x278F30, 0x278FD0, 0x27A440,
0x27A450, 0x278F80, 0x278FC0 and state 4 = 0x27A4B0, 0x27A590, 0x27A620, 0x27B550,
0x27B560, 0x27A5E0, 0x27A610 (state 5 is StateShop.c's set). Start / end / restart / draw
handlers like StateShop.c's func_002DD390 / 0x2DD4F0 / 0x2DD710; the draw handler switches
on the step byte (D_0039C6F4 / D_0039C6F8) between SceneCharaSel's and SceneStageSel's
draw. The two large functions are the states' step functions (phase switches of 14 / 13
cases).

## Per function

tu_0027B5C0 (runs = compile runs of the whole file or variants files that touched it):

| address | size | linkage | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x27B5C0 | 0x50 | static | 1 | as drafted |
| 0x27B610 | 0x40 | static | 2 | the search-loop form of guide §6 (`r = p; if (found) break; r = NULL;`, `int i` first); `return p` / `return NULL` 38.9% |
| 0x27B650 | 0x50 | static | 2 | the same form (38.1% before) |
| 0x27B6A0 | 0x70 | static | 1 | `u16 se` parameter (the callee's entry `andi`), `p->se = se; p->se = func_002EA880(se);` |
| 0x27B710 | 0x60 | static | 1 | `&D_0039C708[D_0039C5C0][i]` re-read per iteration |
| 0x27B770 | 0x50 | static | 1 | as 0x27B710 |
| 0x27B7C0 | 0xA0 | static | 1 | `h >= 0xF3 && h < 0x107` on a u32 handle (two `sltiu`) |
| 0x27B860 | 0xB0 | global | 1 | `u16 k` parameter: MWCC puts the `andi` at each of the two uses, not at the entry |
| 0x27B910 | 0x1B0 VU0 | global | 1 | tu_001DEA00's func_001DEEA0 form: vu0UnitMatrix, vu0Micro70 (s->f2C), vu0ApplyMatrix, vu0AddVector |
| 0x27BAC0 | 0x170 VU0 | global | 1 | u16 args; `func_0014FBE0(m, bone)` with a `u8 k` prototype gives the `lbu` of the u16; vu0ScaleVector(p, p, 1.0f / p->pos.w) |
| 0x27BCA0 | 0x20 | global | 1 | as drafted |
| 0x27BCC0 | 0x90 | global | 1 | as drafted |
| 0x27BD50 | 0x90 | global | 1 | as drafted |
| 0x27BDE0 | 0xB0 | global | 2 | the call takes the constant `0x107` (the register of the store), not `p->h` (a reload) |
| 0x27BE90 | 0x90 | global | 3 | **`u32 se`** in the slot: `func_00244840(p->se, p->h)` loads a1 before a0 only when both members are u32 (int `se`: 94.4%; `(u32)p->se` at the call matched too) |
| 0x27BF20 | 0xA0 | global | 2 | `vu0CopyVector(q->dst, &D_00581E90[D_0039C5C0].eye)` (`lq / sq a2`; a struct copy 45%) |
| 0x27BFC0 | 0x60 | global | 2 | vu0CopyVector again |
| 0x27C020 | 0x20 | global | 1 | dt passes through f12 |
| 0x27C040 | 0x80 | global | 2 | vu0CopyVector again; the players' positions as `&D_004F5954[0]->f40` / `&D_004F5A14[0]->f40` |
| 0x27C0C0 | 0x50 | global | 1 | tu_001E2F60.c's class-handler form |

tu_00278E50 (one compile, all MATCH; all global):

| address | size | what |
| --- | --- | --- |
| 0x278E50 / 0x27A4B0 | 0xE0 | start: `func_0017C170(0x18)`, then by D_0039C894.prev (0x11 / 0x12: load the scene parts, step 0xB / 8; else step 0) |
| 0x278F30 / 0x27A590 | 0x50 | end: free the parts unless D_0039C894.cur == 1 |
| 0x278F80 / 0x27A5E0 | 0x40 / 0x30 | restart: step 0xB / 8, `func_001BF590(1, 6, 8)` |
| 0x278FC0, 0x27A440, 0x27A610, 0x27B550 | 0x10 | empty |
| 0x27A450 / 0x27B560 | 0x60 | draw: a switch with the cases written out (0-9 / 10-13; 0-6 / 7-12), `--data` OK |

## Parked

- **tu_0027B5C0 func_0027BC30** (0x70, command 2: read the listener mode into
  `D_0039C700[side]->mode`): best 92.0% after 8 runs + one pragma_variants run (core set).
  One register: the original keeps the record in a2 and computes `&q->mode` into a0 before
  the first kind byte is loaded into a2; ours keeps it in a3. Every other instruction is
  exact. Tried list and leads in the parked file. The `--set all` pragma run did not finish:
  one of its 58 versions (v41, by the order of the file probably `serializeassignments`) hit
  mwcc_try's 120 s compile timeout and the run printed no table - the core set ran.

## New idioms (for guide §6 at the promotion)

- *Two member loads as call arguments in the wrong order (a1 first in the original)*:
  check the members' types before pinning a chain. `func_00244840(p->se, p->h)` (both
  parameters `int`) loaded a0 first while `se` was `int` and `h` `u32`; with `u32 se` the
  original's order came out (a1 first). The type that matched also matched every other
  function using the field (func_0027BE90).
- *A call argument equal to a constant just stored* (`addiu a1, 0x107; sw a1, 0x14(s0)` and
  a1 still set at the `jal`): pass the constant, not the member - the member is reloaded
  (`lw a1`) after the other stores (func_0027BDE0).
- *A `u16` parameter used in two branches*: MWCC puts the `andi 0xFFFF` at each use, not at
  the entry (func_0027B860); a single use at the top gives the entry `andi` (func_0027B6A0).
- Known forms that applied at once: the search loop of guide §6 (batch 143's
  `r = p; ... r = NULL;`), `lq / sq a2` = vu0CopyVector (three functions), the event-script
  argument inline (`tde_arg`), the class handler of tu_001E2F60.

## Unit boundary - tu_0027B5C0

**One unit 0x27B5C0-0x27C110 (the rows tu_0027B5C0 and tu_0027C0C0 joined).**

- `func_0027C0C0` (tu_0027C0C0's only function) is the only user of D_0036C990 (.data,
  tu_0027C0C0's row 0x36C990-0x36C9B0); its 8 words are `func_0027B910` .. `func_0027BE90`,
  which nothing else references (no `jal`, no other table word). The class handler and its
  opcode table live in one file in tu_001E2F60.c (func_001EA2D0 / D_00369090), so the
  handlers and the table are this file's.
- The .data rows follow each other in that order: D_0036C820 (the sound ids, used by six
  handlers of tu_0027B5C0) then D_0036C990 (used by func_0027C0C0).
- **Not tu_0027C110.c's front.** No reference in either direction: tu_0027B5C0 / C0C0 call
  nothing of tu_0027C110 and use none of its data (.data from 0x36C9B0, .bss 0x5BE120,
  .rodata 0x38C320); tu_0027C110 uses none of D_0036C820 / D_0036C990 / D_0039C700 /
  D_0039C708. The subject differs too (the battle's event-script sounds, called only by
  tu_001DEA00, vs the board game's square events). The data order (tu_0027C0C0's .data
  right before tu_0027C110's) fits both a join and two files, so it decides nothing.
- **Not one file with tu_00278E50**: no shared data or calls, and a different subject (the
  game states of the 0x374300 table).

Corrected rows (for the main session to confirm):
- `config/file_map.csv`: the .text rows `0x0027B5C0,0x0027C0C0,...,tu_0027B5C0` and
  `0x0027C0C0,0x0027C110,...,tu_0027C0C0` become one `0x0027B5C0,0x0027C110,.text,mwcc,
  tu_0027B5C0,medium,batch 220: rows tu_0027B5C0 + tu_0027C0C0 joined (D_0036C990 holds
  0x27B910-0x27BE90, its only user is 0x27C0C0)`; the .data rows `0x0036C820,0x0036C990`
  (tu_0027B5C0) and `0x0036C990,0x0036C9B0` (tu_0027C0C0) become `0x0036C820,0x0036C9B0`
  tu_0027B5C0.
- `config/units.csv`: `tu_0027B5C0,c,0x27B5C0-0x27C110,,,` (after tu_00278E50's row,
  before `tu_0027C110`).

## Unit boundary - tu_00278E50

**The file map's row 0x278E50-0x27B5C0, a unit of its own.**

- Start: 0x278E50 is state 3's first handler. The row before, **tu_00278980** (0x278980
  0xB0 VU0, 0x278A30 0x180 VU0, 0x278BB0 0x2A0), is a motion-command helper chain (flag
  words `0x80001 ..`, the command pointer at 0x6C of its record; 0x278BB0 calls itself and
  0x278A30, which calls 0x278980) with **no data at all**; it is called by tu_00277F50's
  func_00278750 and by tu_0020A1F0's func_0020A560, and uses nothing of tu_00278E50. So it
  is not tu_00278E50's front; it is probably the end of tu_00277F50's file (its caller just
  before it) - only the call speaks for that (report only, no change proposed).
- End: 0x27B560 is state 4's last handler; tu_0027B5C0 (above) shares nothing with it.
- Data: .sbss 0x39C6F4-0x39C700 (D_0039C6F4 / D_0039C6F8, only this row's functions use
  them, u8 each, 4 / 8 apart), .rodata 0x38C150-0x38C320 = six jump tables, all this row's
  (0x38C150 / 0x38C1C0 / 0x38C220 of func_00278FD0, 0x38C260 of func_0027A450, 0x38C2A0 of
  func_0027A620, 0x38C2E0 of func_0027B560). No .data.

## Promotion lists

### staging/tu_00278E50.c

- `config/units.csv`: `tu_00278E50,c,0x278E50-0x27B5C0,0x38C260-0x38C320,,` between
  `tu_00268030` and (the new) `tu_0027B5C0` / `tu_0027C110`.
- .rodata: `tools/rodata_range.py --staging staging/tu_00278E50.c` = **0x38C260-0x38C320**
  (jtbl_0038C260 of the C func_0027A450, jtbl_0038C2A0 of the asm func_0027A620 - a jump
  table of exactly one asm function of the unit, it moves into its INCLUDE_ASM file -,
  jtbl_0038C2E0 of the C func_0027B560). The three tables before it (0x38C150-0x38C260)
  belong to the asm func_00278FD0 alone, so 0x38C150-0x38C320 should work as well (the
  whole row from the object); the tool's range is the safe one.
- .sbss D_0039C6F4 / D_0039C6F8 stay extern (`extern u8`, gp-relative).
- Linkage: all 12 C functions global (the state table words are another unit's; StateShop.c
  made its handlers static - the code is the same, nothing in the unit calls them).
- Header moves: `func_002B6AE0` / `func_002B6B50` / `func_002B6D50` (`void (void)`,
  SceneStageSel.c) are declared locally; nothing else declares them - they can go into
  `include/SceneStageSel.h` (beside func_002B6C40). Everything else comes from headers
  (types.h, tu_0017BFE0.h, SceneTitle.h, SceneCharaSel.h, SceneStageSel.h).
- Type conflicts: none.

### staging/tu_0027B5C0.c

- `config/units.csv`: `tu_0027B5C0,c,0x27B5C0-0x27C110,,,` (after tu_00278E50, before
  tu_0027C110), with the file-map change above made first.
- `tools/rodata_range.py --staging staging/tu_0027B5C0.c`: no .rodata.
- .data stays extern: D_0036C820 (`int []`, 92 sound-id words; every user is C) and
  D_0036C990 (`T27BCmd [8]`, the handler table; its user is C, but one of its words is the
  parked func_0027BC30). Defining them from C would copy the game's sound-id table into
  the source - left to the main session. **Because the table stays asm data, the eight
  handlers 0x27B910 .. 0x27BE90 must stay global** (the .data words reference them by name).
- .sbss D_0039C700 / D_0039C708 (`T27BCtl *[2]` / `T27BSnd *[2]`) stay extern.
- Linkage: static = 0x27B5C0, 0x27B610, 0x27B650, 0x27B6A0, 0x27B710, 0x27B770, 0x27B7C0
  (only this unit calls them; they match static, defined above their callers). Global =
  0x27B860, 0x27BF20, 0x27BFC0, 0x27C020, 0x27C040 (tu_001DEA00.c calls them), 0x27C0C0
  (tu_001DEA00's .data D_00368FD0), the handlers (above). The parked func_0027BC30 calls
  none of the statics.
- Parked file: `staging/nonmatching/tu_0027B5C0/func_0027BC30.c` -> `nonmatching/tu_0027B5C0/`.
- Prototype differences with tu_001DEA00.c's local copies (no conflict while each unit
  keeps its own; a shared header would need one type): tu_001DEA00 declares
  `void func_0027B860(TdeScr *s, int k)` - the definition has **`u16 k`** (its two
  `andi`s; tu_001DEA00's caller passes `*(u16 *)q`); func_0027BF20 / BFC0 / C020 / C040
  take `TdeScr *` there and this unit's view `T27BScr *` here (same layout at the used
  offsets 0x00 / 0x08 / 0x0C / 0x10 / 0x14 / 0x2C / 0x30 / 0x4C).
- Other declarations copied from the C units, same types: `func_001DE8F0`,
  `func_00217780`, `func_001E89A0` (`void *(u16)`), `func_0014FBE0` (`void *(void *, u8)`,
  as tu_001DEA00.c), `int func_002EA880(int)` (tu_002E9440.c; no header declares it).
  `D_00581E90` / `D_00582340` / `D_0058D678` are tu_001DEA00.c's camera / play-record /
  event views (here `T27BCam` / `T27BEv`, the members used only); `D_004F5954` /
  `D_004F5A14` (`Chara *[]`) are the second symbols of D_004E5BE0.e[0] / e[1] + 0x14.

## What remains

- tu_00278E50: func_00278FD0 (0x1470) and func_0027A620 (0xF30), the two states' step
  functions (phase switches on D_0039C6F4 / D_0039C6F8 with 14 / 13 cases, jump tables
  0x38C220 / 0x38C2A0, plus 0x38C150 / 0x38C1C0 inside 0x278FD0). The same layout twice:
  write 0x27A620 first (smaller), then stamp 0x278FD0 from it. They read the pads
  (D_0043FA4C / D_0043FBEC), D_0039C894, the game state D_004DEAB0 and SceneMugenSel /
  SceneStageSel labels (D_005C1CD5 ..., D_005C1EF2 ...).
- tu_0027B5C0: only the parked func_0027BC30.
- tu_00278980 (3 functions, 2 VU0) - if it is tu_00277F50's tail, it goes with that row.

## For the next review

- Boundary decisions: tu_0027B5C0 + tu_0027C0C0 joined (evidence above); tu_00278E50 and
  tu_0027B5C0 stay apart, neither is tu_0027C110.c's front.
- Whether the .data D_0036C820 / D_0036C990 should come from C later (then the handlers
  could become static).
- Tool: `tools/pragma_variants.py --set all` on func_0027BC30 produced one version that
  never finished compiling (mwcc_try's 120 s timeout), and mwcc_try then printed no
  table at all - a per-version timeout that is reported as a line instead of aborting the
  run would keep the sweep usable.

Commands (all from the repo root):

```
tools/dk.sh python3 tools/mwcc_try.py staging/tu_0027B5C0.c --data     # 20/20 match
tools/dk.sh python3 tools/mwcc_try.py staging/tu_00278E50.c --data     # 12/12 match, data OK x2
tools/check_parked.sh staging/nonmatching/tu_0027B5C0                  # OK 92.0%
tools/dk.sh python3 tools/rodata_range.py --staging staging/tu_00278E50.c   # 0x38C260-0x38C320
tools/dk.sh python3 tools/rodata_range.py --staging staging/tu_0027B5C0.c   # no .rodata
```
