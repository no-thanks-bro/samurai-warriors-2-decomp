# Batch 169 (real build): tu_002F9D10 promoted, five of its large functions

## Summary

- Step 1: `staging/tu_002F9D10.c` (batch 170) promoted as the C unit tu_002F9D10
  (0x2F9D10-0x300360, no data ranges): 24 C + 7 INCLUDE_ASM, sha1 OK at the first build. The
  staging file is deleted.
- Step 2: five of the seven large functions MATCH (0x2FD460, 0x2FBC70, 0x2FDD20, 0x2FB0F0,
  0x2FE570): the unit is 29 of 31 C (`mwcc_try --data` 29/29, jump tables and data included).
  Left as asm: 0x2FF940 (0xA20) and 0x2F9D10 (0xEB0), not tried (budget).
- New `include/tu_002F9D10.h`; the option and pad work copies `CfgOpt` / `PadW` moved from
  StateConfig.c to `include/StateConfig.h`.
- File map: the `.rodata` row split at 0x38FA30, the `.sdata` row ends at 0x39C288 (sha1 OK).
- Tool: `tools/mwcc_try.py` warns about calls without a prototype and about undefined
  symbols that no game symbol has; the seven implicit calls it found in src/ got prototypes.
- Step 3 (item 167's leftovers): not reached.

## Step 1: the promotion

- `config/units.csv`: `tu_002F9D10,c,0x2F9D10-0x300360,,,` between tu_002F75C0 and tu_00300360.
- `tools/promote.py` wrote `src/tu_002F9D10.c`; the head comment was rewritten for the build.
- **The four prototype conflicts with StateConfig.c**: one shared declaration, in the new
  header (harness_all: 93 units, bad 0; check_parked: 152 OK, nothing moved):
  - func_002FD9E0 / 0x2FDCA0 / 0x2FDD20: StateConfig.c passed its u8 list `D_00582990`, the
    callees read `int *l` (lw, `l[26]` as the length). The header says `int *l`;
    StateConfig.c casts `(int *)D_00582990` at the three calls (same code).
  - func_002FE570 `(CpBuf *, CfgOpt *, u8)` and func_002FF940 `(CpBuf *, u8 *, u8)`:
    StateConfig.c's types, kept. CfgOpt and PadW (func_002FF2A0 / 0x2FF790) moved to
    StateConfig.h, which the new header includes; the unit's own T2F9Pad typedef is gone (it
    was PadW).
  - StateTreasures.c (func_002F9D10) and PartsSugo6.c (func_002FB870) include the header and
    lost their local prototypes.
- func_002FB0F0's `n` is `int` (its `sel < n` is `slt`; the `u32 frame` makes the other
  compare unsigned), the 6th parameter `k` (passed on as z and as func_00105A20's k).

## File map (separate step, sha1 gate)

- `.rodata`: `0x38F940-0x38FA30` stays tu_002F9D10 (the unit's tables, jtbl_0038F960 and the
  strings through D_0038FA28); the remainder `0x38FA30-0x398070` is a new row
  `unknown_0038FA30`, low, "split off in batch 169, owners open".
- `.sdata`: tu_002F9D10's row ends at 0x39C288; `0x39C288-0x39C290` (D_0039C288, read by
  tu_00300360 func_00308910 and tu_0024EDC0 func_002500A0) is its own row, named tu_00300360
  (low).
- configure + ninja: sha1 OK; the build output is byte-identical.

## Step 2: the large functions

| function | size | result | runs | notes |
|---|---|---|---|---|
| 0x2FD460 | 0x580 | MATCH | 2 | the list's length as `*(u8 *)&l[26]` (a struct member / `((u8 *)l)[0x68]` hoists `l + 0x68`: 91.8%) |
| 0x2FBC70 | 0x690 | MATCH | 5 | a 9-sprite frame (T2F9_SPR macro); the bottom row's `sy + h - 8` / `sy + h` written inline (a local took sy's register: 97.8%) |
| 0x2FDD20 | 0x730 | MATCH | 7 | twin: ScenePreBattle.c func_002DAAA0 (the kind switch, `lv = t > 6 ? 6 : t`, the row pointer `u8 *row` keeps 0x1551 in the displacement); locals `a, r, tt, p` for the 0x100 frame; `col = 0` before the call in case 1; the second sprite through `q = p[1]` (83.7% -> 88.3% -> MATCH) |
| 0x2FB0F0 | 0x780 | MATCH | 9 | twin: tu_002BBF00.c func_002BCC40 (the slide); `q->x - -296.0f` (sub.s); the loop guarded twice; `int x;` before `int i;`; T2F9_ENT for the entry image (83.3% -> 89.2% -> 91.6%); the second sprite's y in `int y0 = 0xBD` (MATCH) |
| 0x2FE570 | 0x920 | MATCH | 5 | the option page: T2F9_OPT macro, `(int)a` (78.9% -> 96.7%), `int y0 = y` in the macro (98.8%), the last loop with its own `j` (MATCH) |
| 0x2FF940 | 0xA20 | asm | 0 | read only: a sprite from the .rodata records D_0038F9E0 (16 bytes) indexed by `s[0]`, a loop of four with `i != s[0]`, three func_002FCE20 bars, a loop of three sprites, text through func_00120C98 / 0x120820 / 0x30B420 / 0x146630 (.rodata D_00380E20 / D_00380EC0, .bss D_0047C0A4..C4, D_004E1889), five func_002FBB50 rules |
| 0x2F9D10 | 0xEB0 | asm | 0 | not tried (a switch: jtbl_0038F960; once it is C the unit row needs its .rodata range) |

No function was parked; `nonmatching/tu_002F9D10/` does not exist.

## Idioms (also in docs/decomp_guide.md §6, "Large functions of tu_002F9D10")

- A constant as a block local (`int y0 = 0xBD;`) changes the schedule of the packet words
  (0x2FB0F0) and the operand order of the XYZ `or`s (0x2FE570).
- `(int)a` for a u8 alpha the original sign-extends.
- A later loop with its own counter variable when the shared one swaps registers with an IV.
- The twice-guarded loop + the cast entry table (batch 62's forms) in one function.
- An expression written out inline instead of a local (the CSE temp gets its own register).
- A byte of an int element through `*(u8 *)&l[26]`.

## The tool fix: prototype and symbol warnings

- `tools/mwcc_try.py`: `proto_check` compiles the file once more with `-requireprotos`
  (checked: the code does not change on any of the 93 units; a call without a prototype
  becomes an error, a definition without one a warning) and prints the calls as
  `WARNING: call without a prototype (MWCC -requireprotos): line N name, ...`;
  `unknown_undefined` lists undefined symbols of the object that config/symbol_addrs.txt does
  not know and that do not look like splat labels. The prototype check runs once per file
  (main: the first combo), the symbol check per variant with `--variants`;
  `compile_check_only` runs both. Warnings never change the exit code; `MWCC_TRY_NOPROTO=1`
  skips the extra compile.
- `tools/harness_all.py` prints `WARN <file> <text>` (not counted as bad); `tools/verify.sh`
  shows the first five WARNING lines. harness_all takes about 16 s instead of 9 s.
- It found seven implicit calls in src/; each got a prototype (no code change, sha1 OK):
  `include/StgTexture.h` `void func_001FD2A0(void)` (ObjAction.c includes it),
  `include/sc_ctrl.h` `int func_00185E20(int)` (tu_00197AB0.c dropped its local copy),
  `include/SecretsScene.h` `int func_001FA580(void)` / `void func_001FA5D0(void)`,
  tu_0023C8C0.c includes tu_001D5740.h, tu_0020ABD0.c `int func_0020B750(T20AE *)`,
  Stage.c `int func_001938B0(Vec *)`, SceneCharaSel.c `void func_002AC6E0(void)`.

## What remains

- tu_002F9D10: 0x2FF940 (0xA20) and 0x2F9D10 (0xEB0; when it is C, add the unit's .rodata
  range 0x38F940-0x38FA30 to the units.csv row for the jump table jtbl_0038F960 and check with
  `mwcc_try --data`).
- Item 167 step 3 (docs/notes/batch167.md "What remains") was not reached: tu_00250FD0 parked
  0x252270 / 0x254090 / 0x254440 / 0x254940 / 0x254AB0, not started 0x2515F0 / 0x251A80 /
  0x252FC0; tu_00204B00 0x204C50, 0x205150; the item-165 leftovers.

## For the next review

- `func_001057D0` is declared locally in three units (PartsSugo6.c, im_manager.c,
  tu_002F9D10.c): a candidate for types.h.
- `func_0019D220` is `u8` in SceneTitle.c and `u16` here (0x2FDD20 passes ch unmasked and
  uses the result as u16); worth one shared declaration.
- D_0039C288 (.sdata) is read by tu_0024EDC0 and tu_00300360; its row is named tu_00300360 (low).
- The rest of the old `.rodata` row is named `unknown_0038FA30` (no owner was checked).
