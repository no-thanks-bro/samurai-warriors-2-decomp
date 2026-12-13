# Batch 202 - the rows before tu_00315390: tu_00314CC0 + tu_00315070 and tu_00313FD0 (staging, harness only)

Harness-only (queue item 202). Scratch: `scratch_b202/` (git-ignored: copies of `include/`, of
the four rows' asm, a const-table copy of `src/tu_00315390.c`, the variant files named below).

## Summary

- **`staging/tu_00314CC0.c`** (new): the file map's rows tu_00314CC0 (0x314CC0-0x315070) and
  tu_00315070 (0x315070-0x315390), written as the front of tu_00315390's file. **All 8
  functions match** (0x6D0 bytes): 6 at the first compile, func_00315170 / func_003151F0 after
  the table extern was made `const`. `--data`: the jump table of func_00315240 (0x398670,
  0x40 bytes) OK.
- **`staging/tu_00313FD0.c`** (new): the row tu_00313FD0 (0x313FD0-0x314CC0). **All 10
  functions match** (0xCF0 bytes): 7 at the first compile, func_00314080 / func_003142B0 after
  one run (`h = SY(h)` then `h + sy`), func_00313FD0 after two (four locals, v read first,
  `w + u`, the glyph table `const`).
- **18 functions, 0x13C0 bytes, nothing parked.** About 15 compile runs on the two files (incl.
  one pragma sweep) plus the checks. Final check against the live `include/` (no `-I`):
  10/10 and 8/8.
- `tools/loop_guards.py --unit` for tu_00314CC0, tu_00315070, tu_00313FD0: 0 guarded loops each.
- **Part 2 (fix files for tu_00315390, the queue's "if the budget is left")**: of the two
  smallest asm functions, **func_003183B0 (0x7A0) MATCH** in 2 runs
  (`staging/fixes/tu_00315390__func_003183B0.c`); **func_0031A050 (0x880) NOT A MATCH**, best
  81.0% after 12 runs incl. the pragma sweep (`staging/fixes/tu_00315390__func_0031A050.c`, the
  best attempt and what is left). See "Fix files" below.
- What the code is: tu_00314CC0 draws a time (frames) as mm'ss"cc in the font (func_0030B420)
  with leading zeros; tu_00315070 holds the picture wrappers of the item panels (pack image by
  record id / item kind); tu_00313FD0 is the sprite version of the same: digit and symbol
  glyphs of the texture pack D_004E3070, a number left- / right-aligned digit by digit (pow),
  the time display (func_00314A80, the twin of func_00314CC0) and tu_002C2160's number roll-up.
- **Boundary** (`NEEDS FABLE: yes - boundary`): tu_00313FD0 belongs to the same source file as
  tu_00314CC0 / tu_00315070 / tu_00315390 (evidence below), and the `.data` / `.rodata` layout
  says the file reaches back at least to tu_00310490 and very likely to tu_0030BFF0.

## Per-function table - staging/tu_00314CC0.c

| address | size | runs | what made it match |
|---|---|---|---|
| 0x314CC0 | 0x240 FPU | 1 | first try: `t315_time(f32 t, int *ms, int *sec, int *min)` (SceneTitle.c st_time with a float time: `(int)t` per block, `p != NULL` tests), locals `min, sec, ms` |
| 0x314F00 | 0x170 FPU | 1 | first try (static, forward-declared above func_00314CC0): `for (v = n / 10; (f32)v >= 1.0f; v /= 10) d++;`, "0" per missing digit, then sprintf "%d" into `u8 buf[0x80]`, x + w * i with the loop counter |
| 0x315070 | 0x50 | 1 | first try (`u8 id`) |
| 0x3150C0 | 0xB0 FPU | 1 | first try: `T315I5 t = *(T315I5 *)D_0036E1A0;` (five-word template copy, lwc1 / swc1) before `if (v > 0)` |
| 0x315170 | 0x80 | 8 | **`extern const T315Def D_00379F10[];`** (see idiom 1) |
| 0x3151F0 | 0x50 | 2 | the same const extern |
| 0x315240 | 0xC0 | 1 | first try: a switch on `int id` with the cases in table order, 14 -> 15, 15 -> 14, `return 15` after it |
| 0x315300 | 0x90 | 1 | first try |

## Per-function table - staging/tu_00313FD0.c

| address | size | runs | what made it match |
|---|---|---|---|
| 0x313FD0 | 0xB0 | 3 | four locals `u, v, w, h`, **v read first**, `(w + u)` / `(h + v)`, **`extern const T313Glyph D_003985F0[]`** (non-const: 45%; const with u + w: 95.2%, the two `addu`s swapped) |
| 0x314080 | 0x230 | 2 | `sy = SY(y)`, then `h = T313_SY(h); ... T313_PY(h + sy)` (with `SY(h) + sy` in place the far corner's `addu` had its operands swapped) |
| 0x3142B0 | 0x250 | 2 | as 0x314080, with `t = D_00398318[j] + 0x3EE3` and `p[3]` |
| 0x314500 | 0x160 FPU | 1 | first try (the sprite twin of func_00314F00) |
| 0x314660 | 0x1B0 | 1 | first try: `v / func_00137068(10.0, i - 1)` (litodp / pow / dpdiv / dptoli) and `v %= t313_pow10(i - 1)` - an inline `for (; e > 0; e--) r *= 10;` gives MWCC's 8-unrolled `* 100000000` loop |
| 0x314810 | 0x1B0 | 1 | first try (right-aligned: x - w * n, the count itself as the loop counter) |
| 0x3149C0 | 0x20 | 1 | first try |
| 0x3149E0 | 0x90 | 1 | first try (`c->f8++; if (c->f8 % 2 == 0)` - the sound call is StateShop.c's SH_SND(3, 0)) |
| 0x314A70 | 0x10 | 1 | first try |
| 0x314A80 | 0x240 FPU | 1 | first try (twin of func_00314CC0: symbols 4 / 5 via func_003142B0) |

## Parked

- None in the staging files. tu_00315390's func_0031A050 stays asm in the unit; its best attempt
  (81.0%, pragma sweep run) is the NOT A MATCH fix file `staging/fixes/tu_00315390__func_0031A050.c`.

## New idioms

1. *A `const` table extern decides which filler the scheduler takes* (func_00315170 /
   func_003151F0): the only miss (4-6 bad, 87-90%) was the order of the fillers around the
   table-read chain (`sll/addu/sll; lui/addiu; addu; lbu`): with `extern T315Def D_00379F10[];`
   MWCC put the stack stores (`sd ra`, `sd zero, 0x28(sp)` = the last stack argument) first and
   the argument moves after; the original has the moves first and the store last. 25 C forms
   (locals, inlines, pointer, u8 / u32 index, byte / 2-D array views, five callee prototypes,
   parameter orders), a `const` or `volatile` *cast*, a sized extern and the 58-pragma sweep
   changed nothing; only a **declared** `extern const` table matched (guide §6 "A `.rodata`
   table declared const": the same rule - a store through sp may alias a plain extern - seen
   here as a filler choice, not as a late load). tu_00315390.c's one other user
   (func_00317500's kind name, `D_00379F10[(u8)id].f0`) stays 28/28 with the const declaration
   (scratch copy).
2. *A glyph record read as four locals, v first, `w + u`* (func_00313FD0): the same "v before u"
   as tu_00315390's func_0031D430, plus the sums written `w + u` / `h + v` to get the
   original's `addu` operand order; needs the const table too.
3. *Far corner from a converted height*: `h = SY(h);` then `PY(h + sy)` with `sy = SY(y)`
   gives `addu a0, a0(h), v1(sy)` (func_00314080 / 0x3142B0; `SY(h) + sy`, `sy + SY(h)` and a
   separate `sh` local declared after `sy` gave the operands swapped).
4. *A time split from a float*: `(int)t` in each of the three `p != NULL` blocks (one
   `trunc.w.s` per block) - SceneTitle.c's st_time / SceneStageSel.c's ss_hms with `f32 t`.
5. *Integer power of ten as a plain loop*: `static inline int pow10(int e) { int r = 1; for (;
   e > 0; e--) r *= 10; return r; }` compiles to MWCC's unrolled form (a `* 100000000` loop for
   e >= 9 behind the 0x80000001 range test, then a `* 10` loop) - the original's `v %= ...`
   after the double `pow` division (tu_00315390's parked func_0031AA60 does `a % (int)pow(..)`
   instead - a different source form in the same file).
6. *Digit count through a float compare*: `d = 1; for (v = n / 10; (f32)v >= 1.0f; v /= 10)
   d++;` gives `c.lt.s; bc1t exit` before the loop and `bc1f loop` with `d++` in the delay
   slot.
7. *1-4 byte strings stay externs*: "'", "\"", "0", "%d" sit 8 bytes apart in the original
   (splat pads each with `.asciz ""`); MWCC gives such literals 4-aligned sections (guide §6,
   batch 164), so the C keeps `extern char D_00398650[]` etc.; "%d" is extern in
   tu_00315390.c already.

## Fix files - tu_00315390 (part 2)

| function | size | runs | result |
|---|---|---|---|
| func_003183B0 | 0x7A0 | 2 | **MATCH**: the rank page's title bar (two plates of texture 0x3F61 + a colour band of the page's kind, tu_002F9D10.c's func_002FDD20 has the same code inline). The one form that mattered: the second plate through `q = p[1];` (as tu_002F9D10.c writes it; `p[1][n]` reloads p[1] per word: 81.1%) |
| func_0031A050 | 0x880 | 12 (incl. the sweep) | **NOT A MATCH**, best 81.0% (521 of 541 instructions); `#pragma opt_dead_assignments off` 86.7% |

- func_003183B0: `tools/dk.sh python3 tools/mwcc_try.py src/tu_00315390.c --variants
  staging/fixes/tu_00315390__func_003183B0.c` -> `fix MATCH 0 bad comp 486 100.0%`. Applied the
  clean way to a scratch copy of the unit (t315_rank moved above it, T315Rgb / D_003986B0 with
  the unit's types and data): `mwcc_try.py <copy> --data` -> 29/29 match. The fix file says how
  to apply it (move t315_rank up; the harness copy is named t315_rankb).
- func_0031A050 (the rank page's frame: eight sprites over the page's (y, h) records, then
  func_00319D40's colour bands): what moved it, in order - the table indexed `n + i` with
  `int n = t * 4;` (two shifts, `sll 2` then `sll 3`: 8-byte (y, h) records, four per page -
  **the unit's T315Rank (one 32-byte record per page) is the wrong shape**), an inline sprite
  helper taking (xa, ya, xb, h) with `h + ya` (30% -> 79.5%), p[0] made before a creation loop
  from 1, the short plates as a loop from 0 (`slti 2`), the bands as an if-chain with `t == 0 ||
  t == 1` (the original's `sltiu 2`; a switch gives a beq chain) -> 81.0%. Left: the original
  takes each table word by its own symbol (D_0036DFE4 + n * 8, spilled with sq / lq), which
  needs the table *declared* as (y, h) rows; with such a declaration (harness test under a
  renamed extern) the length is exactly 541 instructions but the record's h is read late (69.9%):
  MWCC substitutes the inline's single-use parameter at its use, the original reads it right
  after the record's y. The next try is written in the fix file (h used twice / a
  two-definition local, with the declared rows), and what a real fix changes in the unit
  (T315Rank -> rows; func_0031A8D0's `.f10` / `.f18` -> rows t * 4 + 2 / + 3).
- `tools/dk.sh python3 tools/mwcc_try.py src/tu_00315390.c --variants
  staging/fixes/tu_00315390__func_0031A050.c` -> `best diff 138 bad comp 521 81.0%`.
- Idiom (func_0031A050): *an index scaled twice is a named local* - `sll s0, t, 2` early and
  `sll s0, s0, 3` later is `int n = t * 4;` indexing an 8-byte record array (`D[n + i]`); the
  index written in place (`D[t * 4 + i]`) or a 2-D array view gives one `sll 5`.
- Idiom (func_0031A050): *`sltiu at, t, 2` before `bne t, 2` / `bne t, 3`* is an if-chain
  `if (t == 0 || t == 1) ... else if (t == 2) ... else if (t == 3)`; a switch with `case 0:
  case 1:` gives MWCC's beq chain.

## Promotion list - staging/tu_00314CC0.c

The queue's plan (item 203): merge the rows tu_00314CC0, tu_00315070 and tu_00315390 into one C
unit 0x314CC0-0x31D9C0. **Recommended instead (see "Unit boundary - staging/tu_00313FD0.c"):
start the merged unit at tu_00313FD0, 0x313FD0-0x31D9C0** - the text order is then
`staging/tu_00313FD0.c`'s functions, `staging/tu_00314CC0.c`'s, then `src/tu_00315390.c`'s.
Either way, for this file's part:

- `config/units.csv` row (replacing `tu_00315390,c,0x315390-0x31D9C0,,,` between `tu_00300360`
  and `BriefingCmnParts`): `tu_00314CC0,c,0x314CC0-0x31D9C0,0x398670-0x3986B0,,` (or
  `tu_00313FD0,c,0x313FD0-0x31D9C0,0x398670-0x3986B0,,` with tu_00313FD0 joined) - the rodata
  column is **func_00315240's jump table only** (`tools/rodata_range.py tu_00315070 --staging
  <copy>`: `rodata 0x398670-0x3986B0`, jtbl_00398670 ok); every other item stays asm data
  (the four strings 0x398650-0x398670 are externs, D_003986B0 is tu_00315390's asm). The first
  build of the merge (no C change) needs no rodata column; the column comes with this file's
  functions. Join the `config/file_map.csv` .text rows (and .rodata rows 0x398650-0x3986B4 with
  0x3986B4-0x398940) and set `config/functions.csv` tu_name of the 8 (18) functions (guide §9).
- Merge: this file's head and types are tu_00315390.c's - drop the duplicates: `T315Def` (same
  layout), `extern char D_00398668[]`, and tu_00315390.c's forward declarations of
  func_00315070 / 0x3150C0 / 0x315170 / 0x315300 (same types as the definitions here).
  **Change tu_00315390.c's `extern T315Def D_00379F10[];` to `extern const T315Def
  D_00379F10[];`** (needed by func_00315170 / 0x3151F0; tu_00315390.c's 28 functions stay
  MATCH with it - the parked files of `nonmatching/tu_00315390/` were not run against it:
  `tools/check_parked.sh` after the change). New here: `T315I5`, `t315_time` (the same inline
  as tu_00313FD0.c's `t313_time` - keep one), the externs D_0036E1A0 / D_00398650 /
  D_00398658 / D_00398660.
- Linkage: func_00314F00 is `static` (only func_00314CC0 calls it; forward-declared above it -
  matches global too). Global (callers in other units): func_00314CC0 (tu_002BBF00's parked
  func_002C04C0), func_00315070 (tu_0034D1E0), func_003150C0 (tu_002C2160.c), func_00315170
  (tu_002C2160, tu_002ED2E0.c), func_003151F0 / func_00315240 (tu_002ED2E0.c), func_00315300
  (ScenePreBattle.c, tu_0034D1E0). `tools/static_scan.py` after the promotion.
- Data: all extern. `.data` D_0036E1A0 (func_003150C0's five-word template, inside
  tu_00315390's .data row); `.rodata` D_00379F10 (= D_00378680 + 0x1890), D_00398650 "'",
  D_00398658 "\"", D_00398660 "0", D_00398668 "%d".
- Prototype differences in other units (same widths everywhere, same code; only a header move
  would need them settled): tu_002ED2E0.c `func_003151F0(CpBuf *, QVec *pos, ...)` (here
  `f32 *pos`, cmnparts.h's func_001B15B0 type); ScenePreBattle.c `func_00315300(int b, ...)`
  (here `void *b`); tu_002BBF00's parked func_002C04C0 `func_00314CC0(int x, int y, int z, int
  e, int k, f32 v)` (positional names only).

## Promotion list - staging/tu_00313FD0.c

- Recommended: part of the merged unit (above), placed first. If it stays a unit of its own:
  `tu_00313FD0,c,0x313FD0-0x314CC0,,,` between `tu_00300360` and the merged unit (= the file
  map's row 322). No data from C either way (`--data`: no items; all externs).
- Linkage: func_00313FD0 (only func_003142B0), func_00314080 (only 0x314500 / 0x314660 /
  0x314810) and func_00314500 (only func_00314A80) are `static` (each matches global too).
  Global: func_003142B0 / 0x314660 / 0x3149C0 (tu_002C2160.c), func_00314810 / 0x3149E0 /
  0x314A70 (tu_002C2160, parked files), func_00314A80 (ScenePreBattle.c, tu_002C2160).
- Data (extern): `.rodata` **`const`** D_003985F0 (the six glyphs, the row's only item),
  D_00398318 (two texture ids, see "Unit boundary"); `.bss` D_004E3070 (cmnparts.c's texture
  pack handle, `u64 []` as MiniMap.c / tu_001A9210.c declare it).
- Types / names: `T313Cnt` is tu_002C2160.c's `T2C2Cnt` (0x70; only the four words here),
  `T313Glyph`, the macros `T313_PX / PY / SY` = tu_00315390.c's `T315_PX / PY / SY` (drop at the
  merge), `t313_time` = `t315_time`, `t313_pow10` new.
- Other units' functions first declared here: func_001A7AA0 (tu_001A7980, asm:
  `void (int d, u64 *p)` - the digit's texel corners), func_001A7980 as tu_002C2160.c has it,
  func_00137068 (pow) as tu_00315390.c has it.
- Prototype differences: tu_002C2160.c `func_003149C0(T2C2Cnt *, ...)` and its parked
  func_002C7350's `func_003149E0(T2C2Cnt *)` (here `T313Cnt *` - same code; a shared header
  needs one type); ScenePreBattle.c `func_00314A80(int x, int y, int a, int k, int b, f32 v)`
  (here `(x, y, w, b, j, t)`: names only).

## Unit boundary - staging/tu_00314CC0.c

- tu_00314CC0 and tu_00315070 are tu_00315390's file (batch 194's evidence holds and gets a
  second, independent proof):
  - the pooled "%d" D_00398668 (func_00314F00 here and tu_00315390's func_00316A80 /
    0x316E10 / 0x317500);
  - **`.data`**: func_003150C0's template D_0036E1A0 (a function-local initialised array's
    copy - it can only live in its function's object) lies between tu_00315390's file-scope
    tables (D_0036DFE0 .. D_0036E15F) and tu_00315390's templates (D_0036E1C0 func_00316210 ..
    D_0036E250 func_00317F30), in text order with them. An object's `.data` is contiguous, so
    func_003150C0 is in tu_00315390's object.
- Nothing after the merged unit changes (tu_0031D9C0 as batch 194 says).

## Unit boundary - staging/tu_00313FD0.c

- **tu_00313FD0 is the same file as tu_00314CC0 / tu_00315070 / tu_00315390** (strong):
  - *Twin code*: func_00314A80 / func_00314500 are func_00314CC0 / func_00314F00 line for line
    with sprites instead of font calls, with the same float time-split inline (one static
    inline of one file).
  - *`.rodata`*: its D_00398318 (texture ids, used only by func_00314080 / 0x3142B0) is the
    first item of a run of file-scope const tables whose other members are tu_00315390's:
    D_00398320 / 330 (func_00318DB0), D_00398338 .. 350 (func_00319710), D_00398360 .. 390
    (func_00319220). That run is **not** in text order (0x318DB0, 0x319710, 0x319220), so it
    is declaration-ordered file-scope const data of one object (batch 186 idiom 2), and
    tu_00313FD0's table heads it.
  - *`.rodata` contiguity* (the decisive one): after that run come D_003983B0 .. D_003983E8 -
    eight 3-byte button-glyph strings, 8 apart, whose only reference is the pointer table
    D_0036E180 in tu_00315390's `.data` run (between D_0036E120 and D_0036E1A0, see above), i.e.
    the initialiser literals of a table of tu_00315390's object. tu_00315390's object therefore
    owns `.rodata` from <= 0x3983B0 to its own literals at 0x3986B4 .. 0x398940; everything in
    between is in the same object: **tu_00310490's ten jump tables (0x398410-0x3985EC)**,
    tu_00313FD0's glyph table D_003985F0, tu_00314CC0's strings, tu_00315070's jump table.
    Jump tables live in their function's object, so tu_00310490 is in it, and with it every
    text row between 0x310490 and 0x315390 (tu_00312030, tu_003126C0, tu_00312BE0,
    tu_00313FD0). The only assumption: the strings are anonymous initialiser literals (not
    named arrays defined in another object) - three-byte glyph codes make that the natural
    reading.
  - D_003985F0 (the glyph table) sits among the function literals in text order (after
    tu_00310490's jump tables, before tu_00314CC0's strings), so in the original it was a
    function-local `static const` of func_00313FD0, emitted right before the function (batch
    186 idiom 2) - consistent with the one-file reading, while a separate tu_00313FD0 object
    would have had both its tables together.
- **tu_00312BE0** (8 functions, before tu_00313FD0): no data of its own (no `.data` / `.rodata`
  / `.sdata` reference at all), GS packet functions called by tu_002C2160, ScenePreBattle.c,
  tu_00315390 (func_00313070), tu_002F9D10, tu_0034D1E0. No evidence of its own - it is inside
  the span by the contiguity argument above (text 0x310490 .. 0x315390).
- **The wider file** (for the map study batch 194 asked for):
  - `.data`: tu_0030BFF0's D_0036E160 (eight button-icon draw pointers, func_0030C040) and
    D_0036E180 (func_0030C090) are file-scope data of tu_00315390's object (between its file
    tables and its templates). tu_0030BFF0 is their only user -> very likely in the file too,
    which makes the file 0x30BFF0 .. 0x31D9C0 (tu_0030C0C0, tu_0030CDE0, tu_0030D340,
    tu_0030EAA0 and tu_0030F810 share the `.bss` block D_005EC590 .. D_005EC5C0, tu_0030C0C0 uses D_003983F0 - the table right after the
    glyph strings, also used by ScenePreBattle.c, tu_002BBF00, tu_002C2160, tu_002ED2E0,
    tu_002F9D10; `.sdata` D_0039C290 (tu_0030D340), D_0039C294 / 296 (tu_003126C0), D_0039C298
    (tu_00315390) are consecutive in text order).
  - **tu_00300360's `.rodata` row (0x398070-0x398410) is too long**: its own items end with
    D_003981B0 (func_00308B80's function-pointer table); 0x3981C0 .. 0x398314 are global const
    tables / text tables used by SceneStageSel.c ("%02d'%02d\"%02d"), SceneTitle.c ("%s's
    Tale"), SceneCharaSel.c (rank strings), PartsSugo6.c ("None", "%6dG", ...) - an owner not
    settled here (a text-table object or the start of this file); from 0x398318 on the run
    belongs to this file.
  - Nothing of this changes the build while those rows stay asm; it matters when a promotion
    sets a `.rodata` range or joins rows.
- Recommendation for item 203: one C unit from 0x313FD0 (the two staging files + tu_00315390.c),
  named tu_00313FD0; rows before it (tu_00310490 .. tu_00312BE0, maybe from tu_0030BFF0) join it
  later when they are written (all asm today, no C unit between tu_00300360 and tu_00315390).

## What remains

- In these rows: nothing (18 of 18 C).
- tu_00315390: asm left func_00315430 (parked 80.9%), func_0031A050 (fix file, 81.0%),
  func_0031AA60 (parked), func_0031B3D0 (0x1DA0); func_003183B0 has a MATCH fix file to apply.
- Next candidates in the same file: tu_00312BE0 (8 functions, 0x350-0x470 the large ones, 2
  VU0) and tu_003126C0 / tu_00312030 (2 + 2 functions) - all GS packet code like these rows.

## For the next review

- Boundary decision (`NEEDS FABLE: yes - boundary`): merge from 0x313FD0 (recommended) or from
  0x314CC0 as item 203 says (both staging files work either way: they share no names except the
  T313 / T315 copies of the same macros and inline).
- `extern const T315Def D_00379F10[]` in the merged file (tu_00315390.c: 28/28 with it; run
  `tools/check_parked.sh nonmatching/tu_00315390` after the change). tu_002ED2E0.c declares the
  same table non-const (`T2EDDef`) - separate unit, no conflict.
- The `const` filler effect (idiom 1) is a new face of the batch 138 rule; worth one line in
  guide §6 at the promotion.
- Apply `staging/fixes/tu_00315390__func_003183B0.c` (MATCH) with the promotion of item 203 or
  on its own; func_0031A050's fix file is a best attempt only (81.0%), with the next try and the
  T315Rank change it will need written in it.
