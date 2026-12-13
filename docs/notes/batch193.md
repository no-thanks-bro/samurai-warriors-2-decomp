# Batch 193 (real build): large functions of the units promoted in batches 189 / 191

## Summary

- tu_002C2160: func_002C2160 (0x6B0, the page dispatcher with the jump table jtbl_0038E860) and
  func_002CC9B0 (0x770, the W.f360 frame sequence) matched; the unit's `.rodata` range grew to
  0x38E860-0x38E900 (main session's decision in the queue item: `tools/rodata_range.py
  tu_002C2160 --also func_002C2160` gave every item of 0x38E860-0x38E8A0 as used only by this
  unit's C: the table by func_002C2160, "%d" D_0038E898 by func_002C3610).
- Part 2: func_002C9DE0 (0x7C0, the counter icon with glow; made static) and func_002CAFD0 (0xC00,
  the third counter page, rows 12-15) matched; func_002C7350 (0x800, the experience page) parked
  at 99.0% (scheduling only). The unit's T2C2D record type got names for f24 / f28 / f50 / f54 /
  f5C / f60 / f68 (offsets unchanged; the parked file uses them).
- Part 3: tu_001B5390: func_001BAF20 (0x580, the pop-up draw of slot 2) matched (static);
  func_001B70C0 (0x510, the VU0 glyph callback) parked at 92.5% (one s-register rotation).
- Part 4: tu_001B5390: func_001BB4A0 (0x700, the arrow of the pop-up) matched (static). That is
  the session's eighth large function (the cap): six matched (func_002C2160, 0x2CC9B0,
  0x2C9DE0, 0x2CAFD0, 0x1BAF20, 0x1BB4A0), two parked (0x2C7350, 0x1B70C0).

## Per-function table

| unit | function | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| tu_002C2160 | func_002C2160 | 0x6B0 | 1 | the unit's t2c_at / t2c_to in record order, a new t2c_put (pb_put's form) for the loop's record pairs with `i * 0x16` arguments (two IV locals: 89%); cases 6 and 7 written out twice (the original has two equal copies) |
| tu_002C2160 | func_002CC9B0 | 0x770 | 3 | func_002C3E80's frame-sequence form; the r[] copy-back at frames 9 / 0xE as `t2c_put` + `t2c_to` (at + to: 91.8%, the loads of r[] in another order); static (only func_002CD5D0 calls it) |
| tu_002C2160 | func_002C9DE0 | 0x7C0 | 1 | the frame sprite (0x3F7D) as in the unit's other pages, `switch (kind)` 4 / 7 / 3 over func_0030C040, then the two glow sprites (0x3F7C) written out (as an inline: 94.1%); static (static_scan) |
| tu_002C2160 | func_002CAFD0 | 0xC00 | 4 (+ a 120-version perm) | not a stamp of func_002CA5A0 / 0x2CAA70 (rows 12-15, four u8 limit tables, a fourth row pair with a hand-drawn frame sprite), but written in their form; locals `i, x, y, g, v` (perm; 72% -> 94.2%), the sprite's y as `t = row.y - 2` after g[3] with `SY(t)` / `SY(t + 0x18)` (94.2% -> 100%) |
| tu_002C2160 | func_002C7350 | 0x800 | 11 + pragma sweep | PARKED 99.0% (scheduling) - nonmatching/tu_002C2160/func_002C7350.c |
| tu_001B5390 | func_001B70C0 | 0x510 | 10 + pragma sweep | PARKED 92.5% (registers: one s-register rotation) - nonmatching/tu_001B5390/func_001B70C0.c |
| tu_001B5390 | func_001BAF20 | 0x580 | 4 (+ a 216-version perm) | func_001BABD0's form (sub-record, packet switch, font block with the callback func_001BA1F0); `s->f2 = 0` last in its arm (86% -> 92%), `w, h, a` in every arm (perm; 100%); static (static_scan) |
| tu_001B5390 | func_001BB4A0 | 0x700 | 9 | the arrow sprite of slot 2's pop-up (calls func_001BAF20); the sub-record switch written out with s declared before pk (the inline's local is numbered after pk), screen y as SY() in each word without a local, the second read of D_004E5BD8 through `*(volatile u8 *)` (the original reloads it; 76.6% -> 89.7% -> 97.3% -> 100%); static (static_scan) |

## The rodata range of tu_002C2160

- `config/units.csv`: `tu_002C2160,c,0x2C2160-0x2CDB80,0x38E860-0x38E900,,` (was 0x38E8A0).
- `extern char D_0038E898[]` ("%d", func_002C3610's) is gone: func_002C3610 passes the literal
  `"%d"`. MWCC emits the jump table of func_002C2160, then the literal, then the two tables of
  func_002C4BC0 / 0x2C4CB0 - `--data` 4/4 items OK, ninja sha1 OK at the first build.
- Prototype change inside the unit: `int func_002CC9B0(void *a, int b)` -> `static int
  func_002CC9B0(CpBuf *pk, int k)` (no other unit declares it).

## Parked

- func_002C7350 (tu_002C2160) 99.0%, 10 bad, scheduling: (1) the icon loops' `t2 = 0x80` vs
  `addiu a2, x, -2` order, (2) the three else arms' `lui D_0038E670` vs `sd zero, 0(sp)` order.
  The tried list is in the file header.
- func_001B70C0 (tu_001B5390) 92.5%, 25 bad, registers: `&D_0047C0A0` (used once, for the depth
  `fs->f1C`) is in s3 in the original (numbered first), in s0 in ours (numbered last); c / u / v
  rotate with it. Every instruction and stack slot is right. The tried list is in the file
  header.

## Prototypes added (tu_001B5390.c only)

- `void func_001AA7E0(T1B5Quad *q, int x, int y, int z, int w, int h, int a);` (tu_001A9210,
  asm: draws the pop-up box into the quads) and `void func_001BA1F0(void *c, void *s);` (font
  callback, asm). No shared header changed.

## What remains of item 193

- tu_001A9210: 0x1A9DE0 0x560, 0x1A9210 0x710 (not started).
- tu_00329680: 0x32E8C0 0x4C0 FPU, 0x32AD30 0x4E0 FPU, 0x32F1C0 0x630, 0x32A530 0x800 (not
  started).
- tu_00167600 func_00167AD0 0x1000 (not started).
- tu_001B5390's other asm functions (not in this item): func_001B6660, 0x1B75D0, 0x1B8CB0,
  0x1B97C0 (the second glyph callback - the same VU0 form as the parked func_001B70C0, so it
  will meet the same register question), 0x1BA1F0 (the callback set by func_001BAF20),
  0x1BBBA0, 0x1BDA90, 0x1BE520, 0x1BF3A0 (parked).
- tu_002C2160: func_002CBBD0 and the parked ones.

## For the next review

- Eight large functions in this session (the cap): six matched, two parked (99.0% scheduling,
  92.5% registers). Progress went 51.727% -> about 52.2%.
- func_001B70C0's residual is a numbering question the guide does not answer yet: a once-used
  global address `&D_0047C0A0` that the original numbers before the parameter (s3 above c's
  s2). Ours makes it the hoisted value numbered last. func_001B97C0 (the twin callback, asm)
  will show whether the same holds there; a study item, not a per-function fight.
- The volatile view in func_001BB4A0 (the second D_004E5BD8 read) is the only way found to get
  the original's reload; worth a look if another unit shows a reload after stores to a known
  global block.
