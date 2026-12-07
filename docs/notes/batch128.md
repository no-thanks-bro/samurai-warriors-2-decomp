# Batch 128 (harness only): tu_00258A10 group 1, 0x258A10-0x25ADF0

Queue item 128. Staging file `staging/tu_00258A10.c`. Nothing parked.

## Summary

- **Unit boundary settled: one source file, exactly 0x258A10-0x25CDA0** (the 13 file-map
  rows tu_00258A10 ... tu_0025A2A0, 88 functions). It is neither wider nor split, so no
  boundary flag. The evidence is below.
- **Group 1: 45 / 45 functions MATCH** in the harness (0x258A10-0x25ADF0, 0x23E0 bytes). They
  were checked against the live `include/` (no `-I`), and `--data` is clean.
  - `tools/rodata_range.py --staging` says "its C functions use no .rodata - leave the rodata
    column empty". The float constants all come from `lui`.
  - **0 parked.**
- Group 2 (0x25ADF0-0x25CDA0, 43 functions) is promote.py placeholders (`/* func_X: asm */`).
- `tools/loop_guards.py`: one hit, 0x2595C0 at 0x259648. It is not a loop guard: the code is
  `id = 0x17E` as the default of an if-chain, then `if (id < 0x17E)`. It matched as written.
- **What the unit does** (header comment of the staging file): a character's timed "aura"
  effects.
  - Each character has 4 records of 0xB0 (`D_005A5080[143][4]`, `T258Rec`). A record holds
    a type 0..0x17; 0x18 means free.
  - `D_005BD9C0[143]` holds the bit mask of the running types, and `D_005A4FF0[143]` their
    count.
  - Group 2 holds the entry point and the dispatchers: func_0025C020 starts a type, 0x25B760
    is the start switch, 0x25BC30 the step, 0x25BA30 the restart and 0x25BDC0 the end test.
  - Group 1 is the per-type families: a start function, a step function and sometimes an end
    test. Several families are a 0x20 wrapper around a function that the dispatcher's
    restart case also calls directly.
- All 45 group-1 functions are written `static`, because every caller is in this file. They
  also match as global: one run on a copy with `static` removed gave 45 / 45. Guide §6
  (batch 99) says MWCC still emits a static whose only caller is asm, and the asm `jal`
  links to it.

## Unit boundary (agent_brief §5, evidence types of batch 106)

**Result: one file, 0x258A10-0x25CDA0.**

1. **Calls.**
   - Every function of the rows tu_00258A10 ... tu_0025A0E0, and the group-1 part of
     tu_0025A2A0, is called only from:
     - tu_0025A2A0's dispatchers 0x25B760 (start), 0x25BA30 (restart), 0x25BC30 (step) and
       0x25BDC0 (end test);
     - or its own family's 0x20 wrapper.
   - No other unit calls them. Small separate files would each need a global entry point
     that some other file calls.
2. **.data order.**
   - tu_0025A2A0's D_0036C6D0 and D_0036C6F0 (used by 0x25BE90, 0x25C020 and 0x25C1A0) lie
     before the tables at 0x36C708-0x36C750 (D_0036C708 / 718 of 0x258B70, D_0036C728 of
     0x258E20 / 0x259050, D_0036C738 of 0x2595C0 / 0x2597B0). tu_0025A2A0's text comes after
     those functions.
   - If the rows were separate files in link order, tu_0025A2A0's .data would come after
     0x36C750.
3. **Families straddle the rows.** 0x258DA0 (row tu_00258A10) is the wrapper of 0x258E20
   (row tu_00258DC0), and 0x258FE0 (its end test) is in tu_00258DC0 as well.
4. **Shared data.**
   - All rows use the same .bss arrays D_005A4FF0 and D_005BD9C0, which belong to
     tu_0025A2A0's .bss row. They also use D_005A4F60 and D_005A5080.
   - .sbss D_0039C6F0 and .sdata D_0039C128 / D_0039C130 belong to the same rows.
5. **Neighbours.**
   - *tu_00257480 before it:* no calls go either way. Its data comes before ours in forward
     order:
     - .data D_0036C6C0-6CC (func_00257650);
     - .sbss 0x39C6D4-0x39C6E0;
     - .bss 0x5A42E0-0x5A4F60.
   - *tu_0025CDA0 after it:* its data comes after ours in forward order:
     - .bss 0x5BDC00+;
     - .data 0x36C750+;
     - .rodata 0x38BBE0+.

     It calls our global func_0025C020 like any other unit does.
6. **Registers.** No caller-saved register is kept across a call between two rows.
   `scratch_b128/kept_regs.py` found only one case, inside tu_0025A2A0: 0x25C4B0 keeps t4
   across its call of 0x25BE90.

Helpers (all in the git-ignored `scratch_b128/`; copy them if needed):

- `kept_regs.py` lists the caller-saved registers that are read after a `jal` without being
  set again (`tools/dk.sh python3 scratch_b128/kept_regs.py scratch_b128/asm/*.s`).
- `sym_users.py` (from batch 122) lists the data symbols in address ranges with their users
  (`tools/dk.sh python3 scratch_b128/sym_users.py 0x36C6C0 0x36C750`).
- `mkvar.py` writes a `--variants` file from a staging function by plain-text replacements.
  Usage: `tools/dk.sh python3 scratch_b128/mkvar.py func_X out.c 'NAME:old=>new@@old=>new'`;
  `\n` in the arguments means a newline. Its first separator `;;` collided with C's `;`, so it
  is now `@@`.

## Per-function table

"Runs" counts mwcc_try runs on the function; the counts are approximate. Everything not named
matched in the first "draft all, compile once" run, after three file-wide fixes:

- T258_END through the u32 inline (idiom 1);
- the LSB-first bitfield names (idiom 3);
- `(f32)(int)` for u8 values (idiom 2).

| address | size | runs | what made it match |
|---|---|---|---|
| 258A10 | 0x15C | ~4 (+6 v) | `m7 = func_00169350(c, 7); func_001CE720(..., fl \| 8); m6 = ...;` as separate statements (idiom 7) |
| 258B70 | 0x224 | ~2 | draft, after the file-wide fixes (tables D_0036C708 / 718) |
| 258DA0 | 0x1C | 1 | draft |
| 258DC0 | 0x5C | 1 | draft |
| 258E20 | 0x1B4 | ~4 (+3 v) | three loops `for (i = 0; i < 9 ...)`, `for (i = 9; i < 13 ...)`, `for (i = 13; i < 14 ...)` (idiom 5) |
| 258FE0 | 0x64 | ~2 (+6 v) | `t258_clr(Chara *c, u32 k)` (idiom 1) |
| 259050 | 0x180 | ~3 | if / else-if / else without `return` (idiom 4) |
| 2591D0, 2591F0 | 0x1C each | 1 | draft |
| 259210 | 0xB8 | 1 | draft |
| 2592D0 | 0x54 | 1 | draft |
| 259330 | 0x14C | 1 | draft |
| 259480 | 0x134 | ~5 (+6 v) | the explicit done flag (idiom 8) |
| 2595C0 | 0x1E4 | 1 | draft |
| 2597B0 | 0x164 | ~3 | if / else without `return` (idiom 4); `t258_done(f) \|\| (f->f38 & 0xC)` |
| 259920, 259940 | 0x1C each | 1 | draft |
| 259960 | 0xEC | 1 | draft |
| 259A50 | 0xB8 | ~2 | `(f32)(int)c->f14D / 128.0f` (idiom 2) |
| 259B10 | 0x1C | 1 | draft |
| 259B30 | 0x4C | 1 | draft |
| 259B80 | 0x1D0 | ~3 | `if (h != NULL) { ... } END` (the END block last); `fl` as an if / else (idiom 6) |
| 259D50 | 0xF0 | ~4 (+5 v) | `int b = c->m.b9C_2;` used in both tests (idiom 9) |
| 259E40 | 0x274 | ~3 | `fl` as an if / else (idiom 6); the SPR 0x15C LCG as the inline `t258_rand` (`t258_rand() % 100 < 5`) |
| 25A0C0 | 0x1C | 1 | draft |
| 25A0E0 | 0x3C | 1 | draft |
| 25A120 | 0x9C | 1 | draft |
| 25A1C0 | 0x68 | 1 | draft |
| 25A230 | 0x6C | 1 | draft |
| 25A2A0, 25A2C0 | 0x1C each | 1 | draft |
| 25A2E0 | 0xF0 | 1 | draft |
| 25A3D0 | 0xA8 | 1 | draft |
| 25A480 | 0x124 | 1 | draft (`D_0039C128` .sdata table) |
| 25A5B0 | 0x134 | 1 | draft (`t258_done` materialised) |
| 25A6F0 | 0x1C | 1 | draft |
| 25A710 | 0x3C | 1 | draft |
| 25A750 | 0xAC | 1 | draft |
| 25A800 | 0x68 | 1 | draft |
| 25A870 | 0xF8 | 1 | draft |
| 25A970 | 0x1C | 1 | draft |
| 25A990 | 0x3C | 1 | draft |
| 25A9D0 | 0x10C | 1 | draft |
| 25AAE0 | 0x68 | 1 | draft |
| 25AB50 | 0x294 | 1 | draft |

## Parked

None.

## New idioms (for the guide)

1. **A u32 inline parameter fixes the operand registers of a variable shift.**
   - `D_005BD9C0[c->f14E] &= ~(1 << st->type)` swapped the registers of the type and the
     constant 1 (`sllv a3, a3, t0` in the original).
   - `static inline void t258_clr(Chara *c, u32 k) { D_005BD9C0[c->f14E] &= ~(1 << k); }`
     fixed it.
   - These failed: an `int` parameter, a u32 struct member, `1U`, two-definition locals
     (`u32 m = 1; m <<= t;`) and a pointer form (`clr_w(&D_005BD9C0[...], k)`).
   - Used through `T258_END` by every function that frees a record.
2. **u8 to float: `(f32)(int)c->f14D`.** `(f32)c->f14D` on a u8 member gives MWCC's
   unsigned-to-float sequence (`bltz` / `srl` / `or` / `add.s`). The original converts it as
   an int.
3. **Bitfields are allocated LSB-first** (types.h's `b19C_*` / `m.b9C_*`):
   - `dsll32 24 / dsra32 31` reads bit 7 = `b19C_7`;
   - `dsll32 30` reads bit 1 = `b19C_1`;
   - `dsll32 29` on 0x27C reads `m.b9C_2`.
   Read the bit number off the shift, not off the draft's first guess.
4. **A pad nop before the epilogue label means no `return` in the arms.**
   - Two shapes in the original: a loop followed by the epilogue, and `b label; nop` branches.
   - The source is if / else-if / else with no `return` (0x259050, 0x2597B0).
   - Early returns gave a different label alignment (guide §6 label-alignment rule).
5. **A one-iteration loop.** The original's `addiu s1, st, 0x34` + `sw 0x30(s1)` and
   `%lo(D_0036C728+13)` come from `for (i = 13; i < 14; i++)`, an IV loop of one iteration.
   - A constant index gives `sw 0x64(st)`.
   - Continuing the loop of 9..12 (`for (; i < 13 ...)` then i = 13) made it worse (81.7%).
6. **`(a() || b()) ? 0x200 : 0` puts the arms in the wrong order.** Write
   `if (a() || b()) fl = 0x200; else fl = 0;` instead (0x259B80, 0x259E40). This is the same
   rule as batch 122 idiom 2.
7. **The delay slot of the first call takes its constant argument** (`a1 = 7`) only with
   separate statements: `m7 = func_00169350(c, 7); func_001CE720(..., fl | 8); m6 = ...;`.
   The nested call `func_001CE720(0xF, T258_POS(func_00169350(c, 7)), ...)` put the `ori` of
   `fl | 8` in the delay slot.
8. **An explicit done flag with a materialised inner test** (0x259480). The original shape:
   - `a1 = 0` in the `bc1t` delay slot;
   - `sltu` / `xori` of `f34 & 1`, then `beqz`;
   - `li a1, 1`;
   - `bnez a1` to the end path.

   It comes from:
   ```c
   T258Fx *f = st->f30[0];
   int d = 0;
   if (f->f28 >= 1.0f) {
       int idle = !(f->f34 & 1);
       if (idle) d = 1;
   }
   if (!d) { ...; return; }
   ```
   - `!t258_done(f)` (the materialised `&&`, which matched 0x2597B0 and 0x25A5B0) folded the
     flag into branches here (92.2%).
   - These were the same 92.2%: a done local, `== 0`, and the arms swapped (66.2%).
9. **A bitfield read twice: keep it in an `int` local.** In 0x259D50, `int b = c->m.b9C_2;`
   used in both conditions gives the original's `dsra32 a2, v1, 31` reused. Reading the
   member twice sign-extended the kept value again (`dsll32 a2, 24; dsra32 a2, 24`).
   - `u32 b` and `!= 0` / `== 0` tests also match.
   - An `s8 b` does not.

## Promotion list (for batch 127)

1. **Merge the 13 rows into one unit tu_00258A10** (the recipe of batch 107 part 1).
   - `config/units.csv`: add `tu_00258A10,c,0x258A10-0x25CDA0,,,` right after the
     `tu_00257480` row and before `tu_0027C110`.
     - The rodata column stays empty: the C uses no .rodata. Group 2's .rodata
       0x38AD40-0x38BBE0 stays asm.
     - The data column stays empty: the C reads its .data and .sdata as `extern`.
   - `config/file_map.csv`:
     - the 13 `.text` rows (lines 253-265) become one row
       `0x00258A10,0x0025CDA0,.text,mwcc,tu_00258A10,medium,...`;
     - `.data`: tu_00257480's row 0x36C6C0-0x36C708 ends at 0x36C6D0. Then
       0x36C6D0-0x36C750 is tu_00258A10's, merging the rows tu_00258A10, tu_00258DC0 and
       tu_002595C0. D_0036C6D0 and D_0036C6F0 are used only by tu_0025A2A0 (boundary
       point 2);
     - rename tu_0025A2A0 to tu_00258A10 in these rows:
       - `.rodata` 0x38AD40-0x38BBE0 (line 595);
       - `.sdata` 0x39C128-0x39C138 (line 671);
       - `.sbss` 0x39C6F0-0x39C6F4 (line 723);
       - `.bss` 0x5A4F60-0x5BDC00 (line 817).
   - `config/functions.csv`: tu_name of the 88 functions set to tu_00258A10.
2. **`src/tu_00258A10.c`** = the staging file. Its placeholders become `INCLUDE_ASM` lines
   with the path `asm/nonmatchings/tu_00258A10`.
   - It uses `common.h`, `types.h`, `macros.h` (SPR), `vu0.h`, `effect.h` (func_001CEB30,
     func_001CE720) and `tu_00234E40.h` (func_00235B70, func_00235E10). None of them change.
3. **Data**: all of it stays in asm, and none moves.
   - The C reads, all as `extern`:
     - .data `D_0036C708[16]`, `D_0036C718[16]`, `D_0036C728[16]` and `D_0036C738[16]`
       (u8 part-id tables);
     - .sdata `D_0039C128[8]`;
     - .bss `D_005A4FF0[]` (u8) and `D_005BD9C0[]` (u32);
     - .sbss `D_0039C534` (effect.c's effect budget).
   - The C does not touch D_005A5080 (the records arrive as a parameter) or D_005A4F60.
   - Group 2 uses the jump tables jtbl_0038AD40 / ADA0 / AE00 / AE60 / AEC0.
   - D_0038AEF0 in the same .rodata row is also used by tu_001F6F20 (a folded label), so
     check it at that unit's promotion.
4. **Linkage.**
   - The 45 group-1 functions are `static`, and also match as global.
   - Group 2 functions called from other units, which must stay global:
     - 0x25BF70 (tu_002488C0);
     - 0x25C020 (tu_00151020, tu_001D5740);
     - 0x25C1A0 (effect);
     - 0x25C3B0 (tu_00151020, tu_001D5740);
     - 0x25C4B0 (tu_002488C0);
     - 0x25C710 and 0x25C780 (ItemModel);
     - 0x25C870 (sc_ctrl);
     - 0x25C9D0 and 0x25CA40 (tu_00151020);
     - 0x25CBC0 (tu_002488C0);
     - 0x25CD50 (MotionManager, SecretsScene, tu_00161620).
   - This list comes from a grep of `asm/`, `src/`, `nonmatching/` and `staging/`. Function
     pointers in .data were not searched.
5. **Headers and type conflicts.**
   - Chara 0x176 is a `u16` here (`T258_F176(c)`); types.h has `pad176`. It is a types.h
     candidate.
   - `func_001CE920(int id, QVec *pos, QVec *dir, int x, int o)` is defined in effect.c, but
     it is not in `include/effect.h`. It is declared locally here.
   - New local prototypes:
     - `int func_00277FD0(Chara *c)` (tu_00277F50, asm, the level);
     - `void func_00222FF0(int k, QVec *pos)` (tu_00221B50);
     - `int func_0016B230(Chara *o)`, the same local prototype as in effect.c, tu_00151020.c
       and tu_002488C0.c. It is a types.h candidate.
   - Existing declarations of the same data:
     - effect.c has `extern u32 D_0039C534`;
     - tu_00151020.c and tu_001D5740.c have `extern u32 D_005BD9C0[]`.
     All have the same types as here.
   - The local types `T258Fx` (effect.c's effect object as seen here) and `T258Rec` (the
     record) are unit-private.

## What remains

- **Group 2** (0x25ADF0-0x25CDA0, 43 functions; a later item). Suggested order:
  - the small global entry points first: 0x25C3B0, 0x25C4B0, 0x25C520, 0x25C710 ...
    0x25CD50;
  - then the four dispatchers 0x25B760, 0x25BA30, 0x25BC30 and 0x25BDC0. They are switches
    over the type with jump tables jtbl_0038AD40 ... AEC0, so they need `INCLUDE_RODATA` or
    the switch idioms of the guide;
  - 0x25C4B0 keeps t4 across its call of 0x25BE90, so 0x25BE90 is a static callee that does
    not touch t4.
- Group 2 also has the group-1 functions' callers, so the merge into one file
  (promotion item 1) is needed before any of it is in C.

## For the next review

- The file map's `.data` row tu_00257480 (0x36C6C0-0x36C708) is too wide. 0x36C6D0-0x36C708
  belongs to this unit (promotion item 1).
- Idioms 1, 4, 8 and 9 are guide candidates. Idiom 1 (the u32 inline parameter for
  `~(1 << k)`) will recur wherever a bit mask is cleared by a type number.
- `mwcc_try` gives no warning when a static function is unreferenced in C. The guide
  (batch 99) says the build keeps it, so the 45 statics should be safe. If the first build
  after the promotion shows otherwise, drop `static`: the code is the same (checked).
