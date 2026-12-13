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
