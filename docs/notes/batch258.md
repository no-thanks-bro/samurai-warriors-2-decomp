# Batch 258 (harness only): the two asm rows around DistantView.c, tu_0023A040 and tu_0023BAE0

## Summary

Item 258 of docs/queue.md: the rows tu_0023A040_memcard (0x23A040-0x23AA00, 28 functions)
and tu_0023BAE0_gs (0x23BAE0-0x23C8C0, 10 functions), neither in config/units.csv, written
from scratch as two staging files (each row is one source file, see the boundary sections).

- staging/tu_0023A040.c: **28 / 28 MATCH**, `--data` OK (the handler table, the jump table
  and the "" string; .rodata 0x37C4C0-0x37C518 all C). The memory-card layer under
  saveload.c on Sony's libmc.
- staging/tu_0023BAE0.c: **9 / 10 MATCH**; func_0023C070 (0x7F0, the large one) parked at
  89.4% after 12 runs and one pragma sweep. The scenario message window (text / voice /
  window slots) - not GS code and not DistantView.c's tail.
- loop_guards: 0 guards on both rows. No `LABELS:` line in any run. Both files checked
  against the live include/ before the commit (28 / 28 and 9 / 9, parked file 89.4%).
- Prototypes: every caller's declaration agrees with the staging files (see the promotion
  lists); no disagreement to report.

## Per-function table

### staging/tu_0023A040.c (memory card, libmc)

| function | size | what | runs | note |
|---|---|---|---|---|
| func_0023A040 | 0x40 | reset the command state D_005990E0 | 1 | |
| func_0023A080 | 0x40 | reset the open file D_00599180[port] | 1 | |
| func_0023A0C0 | 0x30 | reset the card info D_00599220[port] | 2 | must be `static` (see 0x23A0F0) |
| func_0023A0F0 | 0x80 | MC_FORMAT handler | 2 | keeps a2 across its call only with func_0023A0C0 static, defined above |
| func_0023A170 | 0x50 | MC_GETDIR handler (count, -4 = no dir is OK) | 2 | `if (r >= 0) c->count = r; else { c->count = 0; if (r != -4) return 0; } return 1;` |
| func_0023A1C0 | 0x10 | MC_MKDIR handler | 1 | |
| func_0023A1D0 | 0x30 | MC_READ / MC_WRITE handler | 1 | |
| func_0023A200 | 0x30 | MC_SEEK / MC_FLUSH handler | 1 | |
| func_0023A230 | 0x30 | MC_CLOSE handler | 1 | |
| func_0023A260 | 0x50 | MC_OPEN handler (keeps the fd) | 2 | pointer local |
| func_0023A2B0 | 0x150 | MC_GETINFO handler (type / free / format flags) | 2 | if / else with one shared `return 1` tail; the four error bands as range macros |
| func_0023A400 | 0xB0 | state 1: sceMcSync, the handler, retry | 1 | table D_0037C4C0 defined in C after func_0023A2B0 |
| func_0023A4B0 | 0x1F0 | state 0: issue the command (nested switch) | 2 | `int r = -1;` declared first |
| func_0023A6A0 | 0x40 | select entry k (< 5) | 2 | pointer local |
| func_0023A6E0 | 0x30 | the selected entry | 2 | pointer local |
| func_0023A710 | 0x70 | name of directory entry i ("" past the count) | 1 | |
| func_0023A780 | 0x30 | free space | 2 | pointer local |
| func_0023A7B0 | 0x30 | entry count | 2 | pointer local |
| func_0023A7E0 | 0x30 | card flags | 1 | direct member (offset 0 anyway) |
| func_0023A810 | 0x80 | per frame: issue or wait; 1 = finished | 2 | switch, then `return s->state == 2 \|\| s->state == -1;` |
| func_0023A890 .. func_0023A990 | small | set state / command / buffer / seek / file name / dir name | 1 | |
| func_0023A9C0 | 0x40 | init: sceMcInit, the three resets | 1 | |

### staging/tu_0023BAE0.c (the message window)

| function | size | what | runs | note |
|---|---|---|---|---|
| func_0023BAE0 | 0x190 | start voice id of a kind, mark the window waiting / open | 1 | switch in source order 1, 0, 2, 3; inner id remap switch |
| func_0023BC70 | 0x140 | copy message src out: kind / layout digits, Shift-JIS, '\' = new line, '@' = voice | 1 | |
| func_0023BDB0 | 0x50 | message k of table f4 | 3 | `T23BMsg *const m`, then `u32 *o = t->off;` - `t->off[k]` folds the 4 |
| func_0023BE00 | 0x50 | message k of table f0 | 2 | the same |
| func_0023BE50 | 0x220 | per frame: open the window when the voice is ready, close it when its slot is done | 7 | `u8 *const f` / a block-local `u8 *const g`; the busy flag as `if (..) busy = F; else busy = T;` |
| func_0023C070 | 0x7F0 | open the window of the message's kind | 12 + pragma sweep | PARKED 89.4% |
| func_0023C860 / func_0023C890 | 0x10 | empty | 1 | |
| func_0023C870 | 0x20 | set the two message tables | 2 | `T23BMsg *const m` |
| func_0023C8A0 | 0x20 | clear four fields | 2 | `T23BMsg *const m` |

## Parked

- func_0023C070 (staging/nonmatching/tu_0023BAE0/func_0023C070.c), best 89.4% (65 bad of
  508), diff class: s-register rotation (the original: m s3, play s2, the case-2 voice id /
  the case-1 unit record s4; ours m s4, play s3, id / u s2) and the schedule it drags along,
  plus the case-3 store order. Everything structural matches (size 508 = 508). The lead and
  the 12 runs' findings are in the parked file's header. Re-run:
  `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0023BAE0.c --variants staging/nonmatching/tu_0023BAE0/func_0023C070.c --short`

## New idioms (for guide §6 at the promotion)

- *A caller that keeps an argument register (a2) alive across a same-unit call*: the callee
  must be `static` and defined above (func_0023A0F0 / func_0023A0C0); global, MWCC saves a2.
- *Offset kept in the load / store displacement of an indexed global* (`addiu %lo(D); addu;
  lw 0x10(v0)`): a pointer local, `McInfo *c = &D_00599220[port]; return c->sel;` - the direct
  `D_00599220[port].sel` folds 0x10 into `%lo` (five functions of tu_0023A040).
- *Table count then offsets after the header* (`addiu a2, t, 4` once): `u32 *o = t->off;`
  then `o[k]` - `t->off[k]` folds the 4 into the load (func_0023BDB0 / 0x23BE00).
- *`int r = -1;` declared before the other locals* gave r a1 and the case constants a0 in a
  nested switch (func_0023A4B0; 5 of 7 declaration variants matched).
- *The "busy" flag materialised as `daddu a1, zero, zero` in a delay slot after four
  compares*: `if (st == 0 || st == 1 || st == 8 || st == 3) busy = F; else busy = T; if
  (!busy) ..` - the initialised `busy = T; if (..) busy = F;` and a switch were 80-90%
  (func_0023BE50).
- *Store then reload of a sub-record byte through a base register* (`addiu v0, %lo(D); sb
  a0, 1(v0); lbu v0, 1(v0)`): inside the inline, `T23BS2 *const s = D_004E5600; s->f1 =
  lay; if (s->f1 == 0) ..` - the pointer passed as the inline's argument is folded
  (`%lo(D+1)` both times). An inline called from an inline is not expanded (227 insns).
- *`addiu v0, -1; sltiu at, v0, 2`*: `else if (x == 1 || x == 2)` (as tu_001B5390.c).
- *A constant set after a call in the source lands in the branch's delay slot*: `int h;
  func_001B57B0(..); h = 0x1C; if (..)` (85.1% -> 89.4%; `int h = 0x1C;` above the call
  puts the `addiu s5` before the call).
- *A scan loop that re-reads the byte at the top of the body* (`lbu v0, 0(a0)` twice per
  iteration): an index loop `for (i = 0; buf[i] != 0; i++) if (buf[i] == '\n')`; the
  pointer loop and the while loop load once.

## Promotion list: staging/tu_0023A040.c

- `config/units.csv`: `tu_0023A040,c,0x23A040-0x23AA00,0x37C4C0-0x37C518,,` between
  `tu_00236970` (0x236970-0x23A040) and `DistantView` (0x23AA00). The .rodata range is all C
  (`tools/rodata_range.py tu_0023A040_memcard --staging staging/tu_0023A040.c`: D_0037C4C0
  ok, jtbl_0037C4F0 ok, D_0037C510 ok).
- .bss 0x5990E0-0x599380 (the file map's row tu_0023A040_memcard): D_005990E0 McState,
  D_00599180 McFile[], D_00599220 McInfo[], D_00599240 McDirEnt[][5] - extern in staging;
  the unit can own them at the promotion (the row ends where DistantView.c's .bss starts).
- Linkage: global (other units call them) func_0023A040, 080, 6A0, 6E0, 710, 780, 7B0, 7E0,
  810, 890, 8A0, 8B0, 8C0, 900, 940, 990 (saveload.c) and func_0023A9C0 (tu_00106300.c
  func_00106AE0, declared there `void func_0023A9C0(void);`). Static required:
  func_0023A0C0. Static candidates (called only through the table or inside the unit;
  checked all static: 28 / 28): func_0023A0F0, 170, 1C0, 1D0, 200, 230, 260, 2B0, 400, 4B0.
- Prototypes agree with saveload.c (`func_0023A940(int, u8 *)`, `func_0023A990(u8 *)`,
  `func_0023A8C0(void *, int)`, `u32 func_0023A780(void)`, `char *func_0023A710(int)`).
  A header include/tu_0023A040.h with the 17 global prototypes could replace saveload.c's
  and tu_00106300.c's local copies.
- Callees declared locally with the SDK names in comments (the gcc row libmc_001415C8):
  func_001415C8 sceMcInit, 001419D8 sceMcOpen, 00141B00 sceMcMkdir, 00141B38 sceMcClose,
  00141BF8 sceMcSeek, 00141D88 sceMcRead, 00141EA0 sceMcWrite, 00142018 sceMcSync,
  00142138 sceMcGetInfo, 00142328 sceMcGetDir, 00142648 sceMcFormat, 00142838 sceMcFlush.

## Promotion list: staging/tu_0023BAE0.c

- `config/units.csv`: `tu_0023BAE0,c,0x23BAE0-0x23C8C0,,,` between `DistantView`
  (0x23AA00-0x23BAE0) and `tu_0023C8C0` (0x23C8C0). No .rodata
  (`tools/rodata_range.py tu_0023BAE0_gs --staging ..`: none), no .data / .bss of its own.
- Data, all extern: the message block D_004C90A0 (T23BMsg, 0x150) and its flag bytes
  D_004C9528 / D_004C952C - in sc_ctrl.c's .bss row (0x4C7848-0x4CA8D0); sc_ctrl.c views it
  as Sc4C90A0 / ScMsgW, tu_00343F40.c as T343Msg, tu_00245B90.c as T245Msg. A shared type
  in a header would serve all four. tu_001B5390.c's window block D_004E3090 is read through
  its sub-record labels (D_004E5600 slot 2, D_004E4D30 slot 3, D_004E5030 / D_004E55F8 /
  D_004E55FC slot 4, D_004E5BD8) and types.h's E3090(k) - tu_001B5390.c's own
  T1B5Work could replace the local views once it is in a header.
- Linkage: all 10 global. Callers: func_0023BAE0 (sc_ctrl.c 0x187C30 / 0x187E20 /
  0x187F60 / 0x188120, tu_00245B90.c), func_0023BC70 (tu_00245B90.c), func_0023BDB0
  (sc_ctrl.c), func_0023BE00 (sc_ctrl.c, tu_00343F40.c func_00344250), func_0023BE50
  (sc_ctrl.c func_00182500), func_0023C070 (tu_00343F40.c func_00346750), func_0023C860 /
  0x23C890 / 0x23C870 / 0x23C8A0 (sc_ctrl.c).
- Prototypes agree with sc_ctrl.c, tu_00245B90.c and tu_00343F40.c (only the struct view
  of the block differs: `func_0023BC70(T245Msg *w, u8 *out, u8 *src)` there). A header
  include/tu_0023BAE0.h with the 10 prototypes could replace the three local copies.
- The parked func_0023C070 stays asm at the promotion (the placeholder is in the file).

## Unit boundary: tu_0023A040

One row = one source file. Its own subject (the libmc command layer, a state machine with a
handler table); callers only saveload.c and tu_00106300.c (the init); no call to or from
tu_00236970.c or DistantView.c. Data: .rodata 0x37C4C0-0x37C518 sits between tu_00236970's
D_0037C410 / D_0037C440 / D_0037C460 (up to 0x37C4C0) and DistantView.c's "DistantView.c"
string at 0x37C518; .bss 0x5990E0-0x599380 between tu_00234E40's (up to 0x5990E0) and
DistantView.c's (from 0x599380). The data order alone would allow "head of DistantView.c",
but the subject is unrelated, so it is its own file.

## Unit boundary: tu_0023BAE0

One row = one source file, **not DistantView.c's tail**: no shared data (DistantView.c's
.rodata ends at 0x37C528, its .bss is its own; this row has no data at all) and no calls
either way; the subject is the scenario message window, DistantView.c draws the far view.
Not the head of tu_0023C8C0.c either (an in-battle menu state, its .rodata from 0x37C530;
no calls between them). The 8 bytes D_0037C528 (0x37C528-0x37C530) have no users. The
data the row uses lives in sc_ctrl.c's .bss row and tu_001B5390.c's block, so its own data
cannot settle the edges; the function set (all called from sc_ctrl.c / tu_00245B90.c /
tu_00343F40.c, one subject, one block) does.

## What remains

- func_0023C070 (parked 89.4%, register rotation; lead in the parked file).

## For the next review

- Item 258 is from scratch: two new rows for config/units.csv (above) - boundary review
  needed before the promotion.
- func_0023C070: the original's s-register order (block locals s5 / s4 above the block
  pointer s3, above the parameter s2) matches the guide's "hoisted constant address" rule;
  a spelling that makes MWCC hoist &D_004C90A0 (rather than a declared pointer) is the
  likely fix.
