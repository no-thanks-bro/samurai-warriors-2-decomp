# Batch 162 — the battle message commands tu_00245B90 from scratch (harness only)

## Summary

- New staging file `staging/tu_00245B90.c` (file-map row 0x245B90-0x248460, 25 functions,
  0x28D0 bytes of code): **23 of 25 functions MATCH**; 2 parked:
  - func_00247240 at 95.9%
  - func_00247FA0 at 93.0%

  Their best tries are in `staging/nonmatching/tu_00245B90/`; the staging file keeps their
  prototypes.
- What the unit is: the battle's message commands.
  - sc_ctrl.c's func_00182040 runs a script request `p` through func_002481A0. That function
    clears the text of the message window block D_004C90A0 and switches on the command word
    of slot p[2] (D_004C7840 + 0x1CF0).
  - Commands 1..20 each build one message. A message is a line of a character's message file
    (D_004C7874[chara]) or of a shared file (D_004C786C / D_004C7870 / D_004C78FC[] /
    D_004C7940), filled in with names, tagged with its speaker, and shown with func_0023BAE0.
  - Two commands (19, 20) only test a unit and set bit 0x10 of p[0].
- Static: func_00245B90, func_00245D00, func_00245E10, func_00246FF0. The callers of 245D00
  and 245E10 keep t7 / t8 / t9 across the calls (func_00247B60's loop counter is in t9 unless
  the declarations are in the original order).
- First all-file compile: 8 of 25. Fixes that changed many functions at once:
  - the last argument of `func_0023BAE0(p, w->f110, 1)` (8 places; it was 0)
  - the single-exit `t245_say`
  - `chara < 0x22u`
- Boundaries: both neighbouring rows stay as they are (see "Unit boundary").
- `tools/loop_guards.py --unit tu_00245B90`: no constant-init guards.
- Checks:
  - `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00245B90.c --data` (live `include/`):
    23/23 match, the five `.rodata` objects OK.
  - `tools/verify.sh staging/tu_00245B90.c`: VERIFY PASS.
  - `tools/rodata_range.py --staging staging/tu_00245B90.c`: 0x389BE0-0x389C88.

## Per-function table

Runs are compile runs after the first all-file compile. A `--variants` run counts as one.

| function | size | command / what | runs | what made it match |
|---|---|---|---|---|
| func_00245B90 | 0x170 | static: character → index of its D_004C78FC file (switch) | 0 | first try |
| func_00245D00 | 0x110 | static: is officer b in a's table D_00389970? `*k += 3 * i` | 1 | `c = a->f6` read once into a u32 |
| func_00245E10 | 0x1A0 | static: the player's rival officer (D_00389B10), given or searched in the groups | 2 | inner loop `for (g = &grp[4], n = 4; ...)` with `u32 n; Rec6C *g;` declared in that order |
| func_00245FB0 | 0xD0 | cmd 20: unit test via func_0031E600 → p[0] \|= 0x10 | 0 | first try |
| func_00246080 | 0xD0 | cmd 19: unit test via func_0031E7F0 → p[0] \|= 0x10 | 5 | every argument in its own local, in load order: `int k = a[0]; int s = u->f79; T245Info *r = ...; int fl = u->flags & 0x200;` (the int side passed to the u8 parameter gives the `andi 0xFF` in the delay slot) |
| func_00246150 | 0xA0 | cmd 18: the player's name in line 0x13 | 0 | first try |
| func_002461F0 | 0x70 | cmd 17: line 0x12 | 0 | first try |
| func_00246260 | 0x190 | cmd 16: an enemy officer's line 11..13 | 2 | `t245_say` with one exit (`int r; if (...) r = 0; else { ...; r = 1; } return r;`) — the roll is then evaluated before the flag test |
| func_002463F0 | 0x1F0 | cmd 15: an allied officer meets the player (rival → table line) | 1 | `u32 ch = r->chara;` local, the player's unit through the cast view `T245_UNIT` |
| func_002465E0 | 0xD0 | cmd 14: fixed speaker 0x1E4, line 0 of D_004C7940 | 1 | `u = &D_004E5BE0.unit[a[0]];` as a statement after the first call |
| func_002466B0 | 0x120 | cmd 13: coin-flip line of the character's D_004C78FC file | 2 | cast view `T245_UNIT(a[0])`; `T245Bool c; if (!(roll & 1)) c = FALSE; else c = TRUE;` (the `!` sense) |
| func_002467D0 | 0x100 | cmd 12: name in line 5, floating text | 0 | first try |
| func_002468D0 | 0x210 | cmd 11: a[1] % 1000 decides the line; rival / random officer speaks | 2 | `T245Info *n = T245_INFO(o); k = 0xE; func_00245D00(&k, n, r); r = n;` |
| func_00246AE0 | 0x130 | cmd 10: name + a[1] / 100 * 100 | 0 | first try |
| func_00246C10 | 0x240 | cmd 9: name + a[1] / 50 * 50 by side, map position | 1 | `t245_msg` as `int *t = (int *)f + 1; return f + t[k];`; `*(u64 *)&q = *(u64 *)&pt;` after the -1 stores |
| func_00246E50 | 0x1A0 | cmd 8: the unit's own line 8 | 1 | `r->chara < 0x22u` (sltiu) |
| func_00246FF0 | 0x70 | static: is the id one of the five of D_0036C328 | 1 | `T245Ids t = *(T245Ids *)&D_0036C328;` (lh / sh copy loop) |
| func_00247060 | 0x1E0 | cmd 7: lines 3 / 4, "A %s" for the five ids | 0 | first try |
| func_00247240 | 0x2B0 | cmd 6: a group leader by side and a[1] | 8 + pragma | **PARKED 95.9%** (below) |
| func_002474F0 | 0x70 | cmd 5: kind name id, no text | 0 | first try |
| func_00247560 | 0x200 | cmd 4: a kind's name, the cell's map position | 1 | `2500.0f + 5000.0f * (int)c.x` (u8 → float through int, no unsigned fix-up) |
| func_00247760 | 0x400 | cmd 3: two units' names, "a %s" / "A %s", lines 7..0x11 | 3 | `a[0] == 1` (it was 2); `T245Bool h = LINK(u) != 0x184; if (h != T245_FALSE)`; the selector `if (o->flags & 0x80) i = FALSE; else i = TRUE;` in a block; case 9 / 0xA after 0xB..0xE; `*(u64 *)&pt = *(u64 *)T245_POS(u);` |
| func_00247B60 | 0x440 | cmd 2: a random group leader on the same side talks (4 chances) | 3 | declarations `k, me, f, fi, n, g, hit, side, mi`; `fi = ...; f = l; k = 0xF;` (fi reused from the compare); `k = (roll & 1) ? 6 : 7` |
| func_00247FA0 | 0x200 | cmd 1: an officer speaks, then unit a[1]'s floating name | 7 + pragma | **PARKED 93.0%** (below) |
| func_002481A0 | 0x2C0 | the dispatcher (jtbl_00389C30) | 1 | `T245Msg *const w = &D_004C90A0;` (the base is kept, `addiu s1, s2, 8`) |

## Parked

Both files start with a header that has the score, what differs, what it took to get there,
and what was tried. `--variants staging/nonmatching/tu_00245B90/<func>.c` reproduces each.

- **func_00247240, 95.9%** (7 bad, 168 / 170). The only differences are the two early exits:
  - The original keeps `if (!t245_unit_ok(u)) return;` as
    `bnez ok, L; nop; b epilogue; ld ra`.
  - The switch default in the original is `b epilogue; nop`, an unfilled delay slot. This
    looks like a jump to a label (goto / break), not a return.
  - Here they compile as `beqz ok, epilogue` and `b; ld ra`.

  `r = T245_INFO(u)` before `side = u->f79` moved it from 90.6% to 95.9%. The earlier
  `goto out` try used the old statement order, so it was not tried with the new one: retry
  it first.
- **func_00247FA0, 93.0%** (11 bad, 128 / 128). The registers around the side test are
  colored differently:
  - original: position copy in a0, side in v1, k in v0 (k shares the constant 1)
  - here: v1, v0, a0

  About 40 versions did not change it: placements and types of k, inlines, block scopes, and
  copy forms. The pragma sweep did not change it either.

## New idioms (for the guide at the promotion)

- **Arguments evaluated into locals in load order** (func_00246080): when the original loads
  a call's arguments in an order the expression does not give, and its registers differ,
  put each argument in its own local in the original's load order. An `int` local passed to a
  `u8` parameter gives the caller's `andi 0xFF` in the jal delay slot. The direct `u->f79`
  (lbu) gets no mask.
- **A bool helper with one exit evaluates its arguments first** (`t245_say`):
  - The form `if (flag) r = 0; else { call; r = 1; } return r;` makes MWCC compute the
    argument (here a roll) before the flag test, as the original does.
  - With two `return`s the roll moves into the else branch.
  - The same inline matched all six callers.
- **A compare assigned to an enum bool stays a value** (func_00247760):
  - `T245Bool h = x != 0x184; if (h != T245_FALSE)` gives `xori; sltu; beqz`.
  - An `int h`, `!(x == y)` or `(x != y) != 0` is folded into a `beq`.
  - Set by if / else, the enum bool gives the branchy 0 / 1 (func_002466B0; the sense of the
    test decides which value sits on the fall-through path).
- **u8 → float through `(int)`** (func_00247560): `5000.0f * (int)c.x` gives `mtc1; cvt.s.w`.
  The bare u8 is converted as unsigned (`bltz` fix-up, 25 more instructions).
- **`*(u64 *)&dst = *(u64 *)src`** for an 8-byte x / z copy:
  - func_00247760: the plain struct copy made MWCC hoist `&pt` (a0) above the branch.
  - func_00246C10: after the two -1.0f stores.
- **Declaration order picks s-registers and keeps t9 free** (func_00247B60): the loop counter
  went to t9 (kept across the static callee) until the declarations were in the original
  order. 6 orders were tried in one `--variants` run (`D='*'`).
- **CSE of a pointer loaded for a compare**: `fi = T245_INFO(l)` placed *before* `k = 0xF`
  (k is address-taken) reuses the info pointer loaded for the compare just above. After the
  store to k it is reloaded.
- **Case order = layout order**: the jump table does not show the source order of the cases.
  The layout of the case bodies in the original does (func_00247760: 7/8, 0xB..0xE, 9/0xA,
  0xF..0x11).
- **`T *const w = &global`** keeps the global's base in a register and the member offset in
  an `addiu` (func_002481A0: `addiu s1, s2, 8` for `w->buf`). The plain pointer folds the
  offset into `%lo`.
- Check the semantics while fixing registers: two of this batch's diffs were wrong constants,
  not compiler forms:
  - `a[0] == 2` should be 1: the original compares with the register that holds 1.
  - the last argument of func_0023BAE0 should be 1.

## Unit boundary

No change. The row 0x245B90-0x248460 stays.

- **Before**: tu_00245B50 (0x245B50-0x245B90). It holds an empty function (func_00245B50,
  `jr ra`) and func_00245B60, which calls SeManager's func_002447C0 / func_00244920. Its
  callers are tu_00100240 and tu_0015FE20.
  - It uses no data, and it neither calls nor is called by this unit.
  - func_00245B90, the first function here, is static and called only by func_002466B0.
  - The rodata order fits too: SeManager's tables D_00389890 / D_00389900 (extern in
    SeManager.c) come before this unit's D_00389970 / D_00389B10.
  - Nothing ties tu_00245B50 to this unit. If anything, it is SeManager's tail; that is not
    decided here.
- **After**: tu_00248460 (0x248460-0x2486C0, 5 functions).
  - Its .bss D_004C9530 is its own (users: func_00248460, func_00248670 only).
  - func_002484A0 is called from tu_001DB650, tu_0017D360 and sc_ctrl.c.
  - No call or data in either direction with this unit. The only shared object is sc_ctrl.c's
    D_004C7840.
- **.bss**: D_004C786C, D_004C7870, D_004C7874, D_004C78FC, D_004C7940 and D_004C7944 are
  used only by this unit but lie inside sc_ctrl.c's .bss block (0x4C7840..). They stay extern
  here, and sc_ctrl.c keeps them.

## Promotion list

### staging/tu_00245B90.c → src/tu_00245B90.c

- `config/units.csv` row:
  `tu_00245B90,c,0x245B90-0x248460,0x389BE0-0x389C88,,`
  between SeManager's row and sc_sysmsg's.
  - The `.rodata` it provides: "A %s", "a %s", jtbl_00389BF0, "" (D_00389C20, 16 bytes with
    the padding) and jtbl_00389C30.
  - The `--data` check puts all five at their addresses.
  - The tables D_00389970 / D_00389B10 stay extern.
- Parked: func_00247240, func_00247FA0 → `INCLUDE_ASM`. Their files move to
  `nonmatching/tu_00245B90/`.
  - The staging file keeps their prototypes; the dispatcher calls both.
  - Neither uses `.rodata` (247240's switch is a compare chain), and neither calls a static
    function of the unit.
- Linkage:
  - func_002481A0 is the only function called from outside (sc_ctrl.c's func_00182040,
    `int func_002481A0(u8 *p)` there: same).
  - The other 20 globals are called only by the dispatcher. They are left global, as in the
    original: the jal targets are the same, and making them static was not tested.
  - The four statics must stay static. Their callers keep t7 / t8 / t9 across the calls.
- Views of other units' types (local typedefs):
  - `T245Msg` = sc_ctrl.c's Sc4C90A0 / ScMsgW (0x150)
  - `T245Blk` / `T245Cmd` = sc_ctrl.c's ScBlk (command slots at 0x1CF0)
  - `T245Info` = sc_ubase.h's UBaseRec (0x2C; f4 rank, f5 character, f6 id)
  - `T245XZ` = sc_ctrl.c's ScPt8 / tu_001F6F20's T1F6XZ (8-aligned x / z)
- Prototypes that differ from their homes:
  - `func_00182810(T245XZ *)` (sc_ctrl.c: `ScPt8 *`)
  - `func_001F8580(T245XZ *, f32 *, f32 *)` (tu_001F6F20: `T1F6XZ *`, asm unit)
  - `func_0031E7F0(int, T245Info *, T245XZ *, u8 side, int)`: the u8 side parameter is needed
    for the caller's `andi`.
  - Local prototypes for the asm units: func_0023BAE0, func_0023BC70, func_0019D020,
    func_0030B0B0, func_001BF9C0, func_0031E600.
- `Unit88` offset 0x4A (a linked unit index, u16, 0x184 = none) is not declared in types.h.
  It is read as `T245_LINK(u)`. Declaring it in Unit88 at the promotion is possible; check the
  other users of Unit88 first.

## What remains

- func_00247240: try `default: goto out;` with `out:` at the end of the `u != NULL` block,
  using the new statement order (r before side). Also try other ways of writing the
  unit-check return.
- func_00247FA0: register coloring of three temporaries. Low priority.

## For the next review

- **Promotion** as listed above. There is no boundary change and no new header.
- The helpers here are close copies of sc_ctrl.c's:
  - `t245_unit_ok` = `sc_unit_ok`
  - `T245Msg` = `Sc4C90A0`

  A shared `sc_ctrl.h` (the window block, the command slots, the unit check, the message-file
  line `t245_msg`) would serve sc_ctrl.c, this unit and probably tu_0023BAE0_gs.
- For the guide:
  - the one-exit bool inline
  - args in load-order locals
  - the enum bool that keeps a compare as a value
  - `(int)` before the u8 → float conversion
  - case order = layout order
- Cost: about 85 tool calls for 25 functions; about 45 compile runs after the first
  all-file compile.
