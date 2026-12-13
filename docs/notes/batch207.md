# Batch 207 (real build): the fix files of study 208, then the large functions left

## Summary

- Part 1: the five fix files of study 208 applied, one unit each, all hold in the real build
  (sha1 OK): tu_00329680 func_00332030 (0x2E0), tu_001F6F20 func_001F8580 (0x2F0), tu_001B5390
  func_001B6660 (0x1A4) and func_001BB4A0 (0x700, already C: its volatile view replaced by the
  plain member `W.flag`), tu_00327170 func_003271F0 (0x5E0). Four new C functions (0xC04 bytes
  + the replaced func_001BB4A0); four parked files removed; the five fix files deleted.
  `tools/harness_all.py`: 120 units, bad 0.
- Guide §6 "Re-reads" has the study's rules (stored byte / halfword forwarded only from a
  whole object; pointer stores and member loads keep their order; a `volatile T *p` parameter
  for "every read fresh"; the unit-.bss-as-one-struct rule now covers .sbss bytes and a .bss
  tail).
- Part 2 (the large functions): func_001BE520 (tu_001B5390, 0x9B0) MATCH; func_002CBBD0
  (tu_002C2160, 0xC40) PARKED 94.9%; func_002C5FC0 and func_00166280 skipped (the third
  sibling of a pair that fails the same way - see below); then from batch 205's "What remains":
  func_00201470 (tu_001FEBA0, 0xB30) MATCH. Two cheap retries of parked files: func_001B70C0
  92.5% -> 94.1% (declaration perm), func_00203690 unchanged.

## Part 1: the fix files (study 208, `docs/notes/batch208.md` §6)

| unit | function | size | result | what was done |
|---|---|---|---|---|
| tu_00329680 | func_00332030 | 0x2E0 | MATCH, 31/31 | typedef T329Ev + `extern T329Ev D_005BE120;` + `#define T329_EV` after the unit's event-byte externs (the incomplete arrays stay for the other functions), `apply_variant.py --func-only` |
| tu_001F6F20 | func_001F8580 | 0x2F0 | MATCH, 45/45 | `apply_variant.py` (no head); the fix file's long header replaced by a short comment; the unit's "Parked:" line updated |
| tu_001B5390 | (a) T1B5Work | - | - | completed to 0x2B50: `fade[4]` 0x2B3C, `msg[8]` 0x2B40, `flag` 0x2B48, `pad2B49[7]` |
| tu_001B5390 | func_001B6660 | 0x1A4 | MATCH | `--func-only`, the head's two inlines `t1b5_fmax` / `t1b5_mapy` put above the function |
| tu_001B5390 | func_001BB4A0 | 0x700 | MATCH (was MATCH with volatile) | both flag reads `W.flag`; 35/35 |
| tu_00327170 | func_003271F0 | 0x5E0 | MATCH, 14/14 | the six `extern u8 D_0039C7D0..5` became `T327Sb` at D_0039C7D0 (`#define T327_SB`), every code use renamed (`phase / n / cur / next / hold / step`) in the unit and in the parked func_00327EA0.c / func_003283A0.c (comments keep the addresses); `--func-only` |

The rename of tu_00327170 was done with a small script (comments and strings skipped; a regex
`\bD_0039C7D[0-5]\b` -> `T327_SB.<member>` on the code after the struct). Parked scores of
tu_00327170 after the rename: func_00327EA0 98.4%, func_003283A0 93.3%, func_00329370 96.9%
(all unchanged).

## Part 2: the large functions

| unit | function | size | result | runs | notes |
|---|---|---|---|---|---|
| tu_002C2160 | func_002C5FC0 | 0x8E0 | skipped | 0 | its icon loops have the t2 = 0x80 / `addiu a2, x, -2` residual of the parked siblings func_002C7350 (99.0%) and func_002C69E0 (98.7%); the brief's "third sibling" rule; study 216 targets that class. It is also the only caller of func_002CBBD0 |
| tu_002C2160 | func_002CBBD0 | 0xC40 | PARKED 94.9% | ~10 | see below |
| tu_001652F0 | func_00166280 | 0x9C0 VU0 | skipped | 0 | its key-curve loop and motion lookup are the code of the parked func_00166C40 (77.8%) and func_00166FC0 (72.4%), both failing on the same curve registers (prev f2 / u2 f3); it also has a jump table at .rodata 0x376ED0 next to func_00166FC0's |
| tu_001B5390 | func_001BE520 | 0x9B0 | MATCH, 36/36 | 13 (one of them a 1260-version sweep) | see below |
| tu_001FEBA0 | func_00201470 | 0xB30 | MATCH, 12/12, data OK | 4 (two of them 120-version perms) | see below; the unit's three parked files re-checked after it: unchanged (89.4 / 58.1 / 96.7%) |

### func_002CBBD0 (parked 94.9%)

The digit counters of the result screen (0xC40). The header of
`nonmatching/tu_002C2160/func_002CBBD0.c` lists the forms. What helped: `d[3]` at 0x8C written
`d[n - 1]` (n a u8 from 1); the loops over the lerp records through a cast view whose two record
groups are their own member arrays (`T2C2Dig`: `d23[3]` and `d26[3]` after a 0x1FC pad, macro
`T2C2_LP(b, i)`), 84.7% -> 94.9% - guide §6 "Loop IV = the block base" in the cast-view form.
Residual: the store order of the lerp[17] set-ups (the original stores cur3, cur1, tgt0, cur0,
tgt1, cur2, tgt2, tgt3, time, len, a0, a1) and one `subu` slot. Tried: at/to and to/at orders,
the asm order, a chain, SceneTitle's st_lerp_from order, 24 group orders, 120 orders of the cur
stores (best 95.1%, not kept: it moves another block), a cast view of lerp[17] (94.0 / 94.6%), a
pointer local (90.9%), the 12-pragma core sweep (nothing). Next: the record as a struct of four
s16, or study 216's class (store order of set-up blocks).

### func_001BE520 (MATCH)

Slot 4's side box (func_001BEFC0 case 4): two names with their bars, the swelling frame, the
packet, the two portraits (cmnparts objects of the sub-record) and the text. First draft (m2c +
the sub-record and packet switches of func_001BB4A0) 73.9%. What decided it:

- the hide loops `for (k = n; k < 2; k++)` with their own counter (`for (; n < 2; n++)` is not
  unrolled: 73.9% -> 88.1%) and a quad pointer `q = &pk->c[k]; q->xyz0 = 0; q->xyz1 = 0;`
  (the twin form of tu_00250FD0 func_00253D10; the unrolled loop then keeps the base in a1 and
  the next base in a0: 96.3%);
- the right name's x through a u32 local: `uw = func_0019CEC0(..); p.x = 438.0f - uw;` (the
  constant is loaded before the unsigned conversion; a cast in the expression loads it after);
- func_001AFF60 declared with its two f32 scales after alpha: `(p, a, b, pos, col, alpha, sx,
  sy, f, out)`. The registers are the same either way (EABI: f12 / f13), but the place of the
  f32 parameters sets the order of the argument set-up: with them last, `mov.s $f13, $f12`
  lands in the jal delay slot; the original has `addiu $t3, $sp, 0x6C` there (97.3% -> 98.2%).
  cmnparts.h keeps the old order (its other callers match with it - their f / out are zero);
  the unit declares its own;
- the font state saved in the order: callback, `col = A4`, the four colour stores, `mode = B8`,
  `B8 = 5` (the other function of the unit, func_001BBBA0's twin, has mode first). Every other
  order left 15 bad; a perm sweep of the seven statements (`//%%perm`, 5040 versions, the 1260
  that keep each load before its store, ~2 minutes) found the one.
- T1B5Sub4.f5C0 .. f5C6 became u16 (lhu); `T1B5_OBJ(s, k)` (the cmnparts object k of the
  sub-record in frame SPR 0x150) added; the callees' prototypes added to the unit's lists.

### func_00201470 (MATCH)

The start of the big number (called from tu_001A0380, asm): sound 7, the state bytes of
D_00583498, random places for sprites 0..6 (the scratchpad LCG), the two digit sprites 7 / 8 from
.data (`D_0036913E`, `D_00369140`), then in both buffers the sprites and their two shadows
placed and the digits' UV words set (the ones digit hidden below 10). Written from the asm with
func_001FEBA0 as the twin (`const` pointers s / h, the unit's T1FE_X / T1FE_Y8 / T1FE_SY
macros); first compile 88.5%. What decided it:

- the digit's u / v (`d % 5 * 40 + 200`, `d / 5 * 48`) written in both arms of the tens test -
  the original has the code twice; computed after the if it is once (88.5% -> about 97%);
- the head stores in the order f28[0], f28[1], f28[3], f28[2], f00 (a `//%%perm` of the five,
  120 versions: 97.9%);
- b declared before i (a perm of the declarations: the outer counter then takes t8, b t9).

New in the unit: `t1fe_rand()` (PartsSugo6.c's ps_rand), `T1FE_XYZ(x, y)`, `T1FE_GREY(c)`, the
two .data externs, the prototypes of func_00244890 and func_00201470.

The cheap tools of this batch: a `//%%perm` over a handful of statements or declarations costs one
run (120 versions in ~10 s with `-j 8`); both matches of this part came from one (store order of a
block of independent stores; the declaration order for a two-register swap).

### Two retries of parked files (one run each)

- func_001B70C0 (tu_001B5390, parked 92.5%, an s-register rotation): a `//%%perm` of the
  declarations u, v, n, p, r (120 versions) gives 94.1% with v declared before u (v takes its
  register); a second perm of fs, c, code, rec, u, v as plain declarations with the
  assignments after them (720 versions) - nothing better: fs, c and u stay rotated (the
  original numbers fs first). Parked file and src comment updated to 94.1%.
- func_00203690 (tu_001FEBA0, parked 96.7%): the count read through a struct view
  `((T1FECnt *)D_004E2F84)->n` (the header's "next idea": a reload without volatile) reloads
  too but leaves the same 6 bad (the `slt a0` / `slt at` compare). Unchanged.

## Parked in this batch

- func_002CBBD0 (tu_002C2160) 94.9% - store order of the lerp[17] set-ups.

## What remains (for the queue)

- tu_001B5390: func_001BA1F0 (0x9E0, the font callback of slot 2; the twin of func_001B97C0
  (asm) and of the parked func_001B70C0 - try it after func_001B70C0's register rotation is
  understood), func_001BBBA0, func_001BDA90 (asm), func_001BF3A0 (parked).
- tu_001FEBA0: func_001FF360 (0x2110, VU0, the per-frame step of func_00201470's sprites -
  func_00201470 is now its C twin), func_00202100 (89.4%), func_00202CA0 (58.1%),
  func_00203690 (96.7%).
- tu_00260250: func_00261DB0 (97.8%), func_00262770 (0x1E70), func_00264A70 (0x1160 VU0),
  func_00265BD0 (0x1780), func_00267350 (80.2%) - all large; tu_00313FD0's func_0031B3D0
  (0x1DA0) and func_00315430 (80.9%).
- The three skipped functions (func_002C5FC0, func_00166280 and through it nothing else) wait
  for study 216 / a study of the 0x166280 family's curve registers.

## For the next review

- **`//%%perm` sweeps were the decisive tool of this batch**: three of the four forms that
  closed func_001BE520 and func_00201470 were orders (the font-state stores, the head stores,
  the declaration order for a two-register swap). They cost one run (120 versions ~10 s,
  1260 versions ~2 min with `-j 8`). Suggest for the brief: when the residual is the order of
  a block of independent stores, or a swap of two registers, run a perm of those statements /
  declarations before anything else; filter perms that break a load-before-store dependency.
- **The place of float parameters in a prototype** changes the scheduling of the argument
  set-up (func_001AFF60: f32 scales after alpha, not last). cmnparts.h still has the old order
  (its callers match: their trailing int args are zero); worth a note in the guide (§ calls).
- func_002C5FC0 and func_00166280 skipped by the third-sibling rule - both wait for studies.
