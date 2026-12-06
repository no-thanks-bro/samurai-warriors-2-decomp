# Batch 94: staging/font.c and staging/tu_0021DBE0.c (harness only)

**Summary.** Two new staging files. **16 functions MATCH, 0x18A0 = 6,304 bytes; 3 parked.** Both
units are wider than the file map says:

- **font.c is 0x144340-0x147B20 (17 functions), not 0x146310-0x147B20 (11).** File: `staging/font.c`.
  - 10 functions MATCH, 0x1520 bytes.
  - 2 parked: func_00146370 (80.0%) and func_001471D0 (93.1%), in `staging/nonmatching/font/`.
  - The five large glyph draws 0x144340-0x145C30 are still asm placeholders (session cap).
- **tu_0021DBE0 + tu_0021DFD0 are one unit, 0x21DBE0-0x21E350 (7 functions).** One file:
  `staging/tu_0021DBE0.c`. There is no `staging/tu_0021DFD0.c`.
  - 6 functions MATCH, 0x380 bytes.
  - func_0021DBE0 is parked at 97.6% in `staging/nonmatching/tu_0021DBE0/`.

Checks:
- `tools/verify.sh staging/font.c staging/tu_0021DBE0.c`: VERIFY PASS (10/10 and 6/6, live
  `include/`).
- `mwcc_try.py staging/font.c --data`: data OK for the jump table 0x376D00 and the literal
  "font.c" 0x376D40.

The batch was resumed after a PC crash. Scratch is in `scratch_font/`: templates, variant files
and a header copy in `inc/` (not used for the final checks).

## Unit boundary

### font.c: 0x144340-0x147B20 (NEEDS FABLE: boundary)

The six functions of tu_00144340 (0x144340-0x146310) are font.c's per-mode glyph draws:
- The draw table D_00376CE0 (8 entries, inside font.c's `.rodata` row 0x376CE0-0x376D50) holds
  their addresses: func_00144340 .. func_00145C30, and func_001462D0 for mode 5.
- Only func_00146630 uses that table (refs.py). It calls `D_00376CE0[fs->mode](&ctx)`.
- They read font.c's state D_0047C0A0 and font record D_00361EA0 (inside font.c's `.data` row).
- tu_00144340 has no data rows of its own.
- They are MWCC code: sq/lq saves, the same FontCtx layout. font.c itself is MWCC too: the
  "font.c" literal with line numbers (func_00147930), the -O4,p flags.

The end stays at 0x147B20. func_00147B20 (an empty `jr ra`, called by tu_00100240) stays its own
row, since nothing ties it to font.c.

`.bss`: font.c's state D_0047C0A0 (0x30) starts at 0x47C0A0:
- D_0047C0A0 is used by font.c, tu_00144340 (= font.c) and as externs elsewhere.
- D_0047C09C is used only by tu_00143B80 (refs.py).

So the rows should be tu_00143B80 0x47C080-0x47C0A0 and font.c 0x47C0A0-0x47C0D0. The file
map has 0x47C080-0x47C0BC / 0x47C0BC-0x47C0D0.

Corrected `config/file_map.csv` rows:
```
0x00144340,0x00147B20,.text,mwcc,font.c,medium,batch 94: tu_00144340 (the glyph draws of the table D_00376CE0) belongs to font.c; 17 funcs; __FILE__ font.c
0x0047C080,0x0047C0A0,.bss,mwcc,tu_00143B80,low,batch 94: ends where font.c's state D_0047C0A0 starts
0x0047C0A0,0x0047C0D0,.bss,mwcc,font.c,low,batch 94: the draw state D_0047C0A0 (0x30)
```
The first row replaces rows 84-85 (tu_00144340 and font.c). The other two replace rows 801-802.

### tu_0021DBE0: one unit 0x21DBE0-0x21E350 (NEEDS FABLE: boundary)

Neither half has private data or calls the other, so there is no hard evidence. The decision
rests on these points:
- The file map's split at 0x21DFD0 had no evidence of its own ("start: next to functions with no
  bonding evidence").
- Batch 87 cut func_0021DBE0 off MiniMap only because it uses no MiniMap data.
- Both halves are one module on the same data, the StageHdr f10 cell pairs:
  - func_0021DBE0 writes bytes [1] / [2] / [3] of every pair.
  - The six others look the pairs up by [0] / [1]; func_0021E230 searches on [1] = k, which
    func_0021DBE0 sets.
- Both halves use the same cell helpers: the bounds-checked grid lookup `fld_cell` and the
  record lookup `fld_rec`. Field.c has the same two inlines, so they probably come from a
  header.

If the main session prefers the file map's two units, the file splits with no code change:
func_0021DBE0 and its types / inlines on one side, the six on the other.

Corrected `config/file_map.csv` rows (replacing rows 212-213 and the owner of row 742):
```
0x0021DBE0,0x0021E350,.text,mwcc,tu_0021DBE0,low,batch 94: tu_0021DFD0 merged (one module on the StageHdr f10 cell pairs); 7 funcs
0x0039C618,0x0039C628,.sbss,mwcc,tu_0021DBE0,low,6 unit-private items in monotone chain
```

## Per-function table

Runs = compile runs for the function: `--variants` runs plus single compiles. All drafts were
also in each unit's first compile.

### font.c

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1462D0 | 0x40 | 2 | `FontState *s = &D_0047C0A0; if (D_0047C0A0.cb != NULL) s->cb(c, s);` (idiom b) |
| 0x146310 | 0x60 | 0 | first draft |
| 0x146370 | 0x40 | 8 | PARKED 80.0% (see below) |
| 0x1463B0 | 0x280 | ~4 | the icon draws' prototypes `(int x, int y, int z, int a, int pri, u32 w, u32 h)` (idiom g); a local `FontState *fs` |
| 0x146630 | 0x8E0 | 6 / 12 | idioms j-o: `int k` char local, the "[nn" parse, `int cw = (u16)(...)`, `c.x += (u32)c.w`, `int x0;` declared first, `c.rec->cw` read through the member |
| 0x146F10 | 0x150 | 1 | first draft + `(int *)b` |
| 0x147060 | 0x170 | 1 | as 0x146F10, `x + (w - tw) / 2` |
| 0x1471D0 | 0x2F0 | 8 | PARKED 93.1% (see below) |
| 0x1474C0 | 0xF0 | 2 | the switch in reversed compare order (idiom a), FN_SJIS with `<=` (idiom c) |
| 0x1475B0 | 0x380 | ~4 | `FontState *fs` declared right after `u8 *brk = msg;`; MAX() (idiom d); `code = (u8)c` (idiom e); float temp t (idiom f) |
| 0x147930 | 0x100 | 0 | first draft (switch on the font, "font.c" lines 779 / 785) |
| 0x147A30 | 0xF0 | 0 | first draft |

### tu_0021DBE0

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x21DBE0 | 0x3F0 | 8 | PARKED 97.6% (see below) |
| 0x21DFD0 | 0x40 | 2 | `q.a = *c; q.f0 = 0;` (f0 last: `sw zero` in the jal delay slot) |
| 0x21E010 | 0x50 | 2 | as 0x21DFD0; `u8 k` passed through to func_0021E230 |
| 0x21E060 | 0xA0 | 1 | first draft with Field.c's `fld_cell` inline |
| 0x21E100 | 0x30 | 1 | first draft (`fld_rec`) |
| 0x21E130 | 0x100 | 2 | a pair pointer local `e = h->f10[i]` used for `best = e` (s6 copy); `u16 min = 0xFFF` (daddiu); `u32 i` (sltu) |
| 0x21E230 | 0x120 | 2 | as 0x21E130, `if (k == e[1])` (parameter first: `bne s7, v0`) |

## Parked functions

- **func_00146370** (0x40): best 80.0%, 3 bad, 14 vs 15 instructions. The diff is branch shape
  only. The original ends the out-of-range case with an extra `b` to the next instruction.
  Six forms and a u8 parameter were tried.
  - Not tried: the empty-then if/else of idiom d. Try first `if (r < rec->n) {} else { r = 8; }`
    and `r = r < rec->n ? r : 8;`.
  - File: `staging/nonmatching/font/func_00146370.c`.
- **func_001471D0** (0x2F0): best 93.1%, 13 bad, 188 vs 186 instructions. One load's addressing
  differs: the original tests `rec->wtab` through the register copy of D_00361E40 (`lw v0,
  0x18(s4)`); ours uses lui + %lo plus one nop.
  - Untried lead, found later on func_00146630: read the table through a member / pointer
    expression instead of the local (idiom j).
  - File: `staging/nonmatching/font/func_001471D0.c`.
- **func_0021DBE0** (0x3F0): best 97.6%, 6 bad, 249 vs 251 instructions. Everything is exact,
  registers included, except one sign extension. At `found:` the original copies *pu (CSE'd in
  t9) with `dsll32 / dsra32` before the add; ours adds t9 directly.
  - Lead: version `h2` in the parked file (`1 << (x = *pu)` in the three checks before a
    `goto found`, `e[2] = x + ...`) has the original's length (251) but rotated registers.
    Try it with `s16 x` declared at other places.
  - File: `staging/nonmatching/tu_0021DBE0/func_0021DBE0.c`.

## New idioms

From before the crash (font.c):
- **a.** MWCC emits a switch's compare chain in **reverse source order**. The original's chain
  0x5D, 0x5B, 9, 0xA means the source order `case '\n'`, `case '\t'`, `case '['`, `case ']'`.
- **b.** A local pointer to a global keeps base + displacement addressing and does not merge
  with direct member loads. `FontState *s = &G; if (G.cb) s->cb(c, s);` gives the original's
  two loads. The cast view `((T *)&G)->m` merges them.
- **c.** A range test `c <= 0x9F` (not `c < 0xA0`) keeps the compare in `$at`. With `<`, it
  lands in a value register (slti a1 / v0).
- **d.** `x = MAX(x, max)` (macros.h) gives the original's `slt at` if/else with an empty
  then-block. A plain `if (max < x) {} else x = max;` gives a value compare.
- **e.** `code = (u8)c;` with int `code` and int `c` (int callee parameter) gives one `andi` at
  the assignment and `addiu` for the constant 0x40. A u8 local or parameter moves or doubles
  the andi.
- **f.** The operand order `mul.s f1, f0(conv), f20(fw)` needs a float temp:
  `t = (f32)(int expr); x += (int)(t * fw / 20.0f);`. Written inline it gives `mul.s f20, f0`,
  whatever the source operand order.
- **g.** Arguments converted to the parameter type (int → u32 w, h) are loaded before the
  plain int arguments. func_001463B0 matched only with prototypes
  `(int x, int y, int z, int a, int pri, u32 w, u32 h)`.
- **h.** A u16 field converted to float uses the unsigned two-path sequence (bltz).
- **i.** func_001471D0: `rec` is declared before x / max / h (register order) and assigned just
  before the loop.

This session:
- **j.** *A struct member read through the member, not a local copy*: func_00146630 is
  `c.rec = D_00361E40; cw = c.rec->cw * ...;`. The original stores `c.rec` before the `lhu` and
  puts the `fs` addiu in the bltz delay slot. With `c.rec = rec = D_00361E40; rec->cw` the store
  sinks into the delay slot (3 bad).
- **k.** *Char loop on an int local*: `while ((k = *s) != 0) switch (k)` with `code = (u8)k`
  gives the original's v1 and andi. `switch (*s)` colours the char differently (85.9% → 92%).
- **l.** *float → u16 into an int local*: `int cw = (u16)(rec->cw * fw / 20.0f);`. The
  conversion's andi then comes once. A `u16 cw` local is re-masked (`andi s7, s7, 0xFFFF`) in
  the loop preheader.
- **m.** *Two-digit parse*: `s++; i = (*s - '0') * 10; s++; i += *s - '0';` gives `lbu 1(s)`,
  `addiu s, 2`, `lbu 0(s)` and an unfolded `-0x30`. `s += 2; ... s[-1] ... s[0]` folds the
  `-'0'` into the address offset.
- **n.** *Load order of `a += b` on int members*: `c.x += (u32)c.w;` loads w first, as the
  original does. `c.x += c.w` and `c.x = c.w + c.x` load x first.
- **o.** *"Declared first = higher s-register" held for plain declarations* (no initialiser) in
  two functions:
  - func_00146630: `int x0;` before `u8 *s = buf;` gives s = s4, x0 = s5.
  - func_0021DBE0: `s16 n;` right after `u8 i;` gives the original's s5..s0 = n, pu, pv, a, b,
    cell (81% → 97.6%).
- **p.** *Two stores to a global struct before a call*: `q.a = *c; q.f0 = 0;` puts `sw zero` into
  the jal delay slot. With f0 first, it is stored first.
- **q.** *A global flag reloaded every loop pass* (lw inside the loop, lui hoisted) =
  `*(volatile int *)D_004E2F7C`. MWCC hoists the plain read, even across byte stores through a
  pointer (57% → 71%).
- **r.** *A full `lw` of an int table added into a byte*: `pos[0] = pos[0] + dx;` keeps the
  `lw`. `pos[0] += dx` narrows the load to `lbu`.
- **s.** *`sltiu` on an enum counter whose own loop compare is `slti`*: `(u32)k < 2`. A switch
  `case 0: case 1:` is 4 instructions longer.
- **t.** *A constant in a loop guard's delay slot* (`beqz at, exit; addiu a1, zero, 8`) is a
  variable set before the loop and overwritten in it: `d = 8; for (k = 0; k < 4; k++)
  { d = k * 2; if (...) break; }`. 8 = "no direction", as in StgTexture's `d != 8`.
- **u.** *Booleans as values*: `c1 = (x & m) == 0;` gives `xor / sltiu`. `c1 = !(x & m);` gives
  `sltu / xori`.

## Promotion list: font

1. `config/units.csv`: `font,c,0x144340-0x147B20,0x376D00-0x376D50,,`, between `file,...` and
   `tu_00147B30,...`. This needs the file map's `.text` row change above first.
2. `.rodata` 0x376D00-0x376D50 (`rodata_range.py --staging`): the jump table of func_001463B0
   0x376D00 (0x40) and "font.c" 0x376D40.
   - 0x376D48 / 0x376D4C hold two unreferenced "" (zero bytes).
   - The C object's section, padded to 16 bytes, covers them: guide's 16-byte boundary rule.
3. Data stays in asm, as externs:
   - D_00361E40 (`.data`, the fonts);
   - D_0047C0A0 (`.bss`, the state; font.h's D_0047C0A4 .. labels stay valid);
   - D_00376C80 (the colour table, shared with cmnparts.c);
   - D_00376CE0 (the draw table: it holds the asm draws' addresses; write it in C once the five
     draws are C).
4. Linkage: all global.
   - func_001462D0 is only referenced from the table D_00376CE0.
   - func_00146310 / func_00146370 / func_001463B0 / func_00147930 are only called inside
     font.c, but they matched as global.
5. Headers: `include/font.h`:
   - func_001471D0 and func_001475B0 return `int` (the width); now `void`.
   - Then `#include "font.h"` in font.c (the file does not include it yet because of this).
   - Add `void func_00147060(void *s, int x, int y, int w, int h, int a, int b);` and drop
     SceneMugenSel.c's local `(char *msg, ...)` copy.
   - Callers that ignore the return value compile the same. Check them in the build:
     MovieTelop.c, SceneCharaSel.c, PartsSugo6.c, ScenePreBattle.c.
   - func_00146F10's `int b` is passed on as `(int *)b`, as font.h has it.
6. Types: FnRgba, FontRec (0x30), FontCtx (0x34) and FontState (0x30) are in the staging file.
   cmnparts.c's CpFont is a view of font record [1]. If a header gets them, cmnparts can use
   FontRec.
7. The asm functions need placeholders, in address order: the five draws 0x144340 .. 0x145C30
   and the two parked functions.

## Promotion list: tu_0021DBE0

1. `config/units.csv`: `tu_0021DBE0,c,0x21DBE0-0x21E350,,,`, between `MiniMap,...` and
   `StgAmbient,...`. This needs the file map change above first. With two units instead:
   `tu_0021DBE0,c,0x21DBE0-0x21DFD0,,,` and `tu_0021DFD0,c,0x21DFD0-0x21E350,,,`.
2. No `.rodata` (rodata_range.py: "uses no .rodata"). The `.sbss` query blocks D_0039C618 /
   D_0039C620 (FldQ, 8 bytes each, gp-relative as externs) stay in asm.
3. Linkage: all global.
   - func_0021E130 / func_0021E230 are only called by func_0021DFD0 / func_0021E010.
   - The other four have outside callers: func_0021DBE0 (Field.c func_0018CF00), func_0021DFD0
     (tu_001F2180), func_0021E010 (tu_001DB650, tu_001F2180), func_0021E060 (5 units),
     func_0021E100 (tu_00245B90).
4. Types and headers: FldQ / FldInfo / FldCell and the inlines `fld_cell` / `fld_rec` are
   Field.c's, copied with the same layout.
   - This unit adds FldInfo `u8 f18[5]` at 0x18 (a 5 x 5 sub-cell bit grid; Field.c has pad
     there) and names FldCell's f17 / f18.
   - Suggested: move them to `include/Field.h` with Field.c's FldBits / FLD_TBL.
   - Add `u16 func_0018F9E0(StageHdr *h, FldQ *q);` and `u8 *func_0021E060(u8 *c);`.
   - sc_ubase.c declares `int func_0021E060(s8 *cell)` locally. Its callers only test the
     result, so `u8 *` works there with a cast.
5. Placeholder for func_0021DBE0 (parked).

## What remains

- **font.c: the five glyph draws** (0x144340 0x4F0, 0x144830 0x400, 0x144C30 0x430, 0x145060
  0xBD0, 0x145C30 0x6A0, 0x2AF0 bytes). Each takes a FontCtx: rec, code, x, y, w, h, pri,
  col[4], n. They use D_0047C0A0 and D_00361EA0 = font record [2]. Good template targets: all
  five have the same shape.
- The two parked font functions and func_0021DBE0, each with a concrete untried lead (above).

## For the next review

- **Two boundary corrections** (font.c widened over tu_00144340, the .bss split, and the
  tu_0021DBE0 + tu_0021DFD0 merge): rows above. The queue item 95 commit line names
  `staging/tu_0021DFD0.c`, which does not exist now.
- `tools/verify.sh staging/X.c` fails ("No functions") on a staging file whose functions are all
  parked. That pushed the merge question here. Harmless now, but a unit whose only function is
  parked cannot have its own staging file.
- `refs.py` failed once and printed "0 functions" for all symbols during batch 93's configure.
  A re-run a minute later was right (as the brief says).
