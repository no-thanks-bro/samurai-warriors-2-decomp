# Batch 161 (real build): tu_00211C00 and tu_002EC250 are C units; func_0023D6A0 MATCH; the loop-remainder class to one register swap

Queue item 161.

## Summary

- **Step 1**: batch 159's staging files are the new C units **tu_00211C00** (0x211C00-0x212E40,
  8 / 8 MATCH) and **tu_002EC250** (0x2EC250-0x2ECBE0, 14 / 16 MATCH; func_002EC2D0 93.0% and
  func_002EC600 83.2% stay asm, their files moved to `nonmatching/tu_002EC250/`), with
  `tools/promote.py`. The rows are the file map's (config/units.csv: one row each, no data
  columns; tu_002EC250's jump table 0x38F4F0 stays with the asm). Skeleton alone first: sha1 OK,
  same progress (41.289%). Both staging files deleted.
- **Shared types**: new `include/tu_00212E40.h` with `T212Box`, `T212Ent` and the asm helpers
  `func_00210670` / `func_00210690` / `func_00208310` / `func_00208340`, which tu_00211C00.c
  (as T211Box / T211Ent, renamed) and tu_00212E40.c both defined. harness_all 87 units, bad 0;
  check_parked: no score moved.
- **Step 2**: the tu_001A1EB0 loop-remainder class. The remainder's **shape is solved**: a pointer
  local per pass, `p = (u8 *)GS + i; ... p[0x25AA]`. One register swap is left in the remainder of
  all three: **func_001A6FD0 92.9% -> 97.8%, func_001A72A0 95.1% -> 98.3%, func_001A7580 96.1% ->
  98.4%** (4 bad each, exact length). Parked files rewritten (new `best`, the old one kept as
  `b153`). 11 compiles for the class (cap 10; the last two applied the form to the other two).
- **Step 3**: **func_0023D6A0** (tu_0023C8C0, 0x600): **MATCH at the second run**. Its template is
  the same unit's func_0023DDD0 (the main page), not a StatePreBattle.c twin. tu_0023C8C0 is now
  22 / 23 (only func_0023FD00, 99.0%, parked).
- After the batch: sha1 OK, **41.609% (921,680 bytes; 2870 / 4974 functions), 87 C units**.
  The commit script's full check is the final judge.

## Step 1: the promotions

| unit | range | functions | how |
|---|---|---|---|
| tu_00211C00 | 0x211C00-0x212E40 | 8 / 8 | promote.py; row between tu_0020ABD0 and tu_00212E40 |
| tu_002EC250 | 0x2EC250-0x2ECBE0 | 14 / 16 | promote.py; row after FlagModel; 2 parked -> nonmatching/tu_002EC250/ |

- The parked files' `Check:` lines now point at `src/tu_002EC250.c` / `nonmatching/`; both units'
  head comments say "promoted in batch 161". check_parked: 93.0% / 83.2% as their headers.
- **Shared, not duplicated** (`include/tu_00212E40.h`, new): the box (`T212Box`) and the record
  entry (`T212Ent`) were word-for-word copies in tu_00211C00.c and tu_00212E40.c; the four asm
  prototypes had the same types in both. tu_00211C00.c's names T211Box / T211Ent became T212Box /
  T212Ent. Every unit and parked score unchanged.
- **Kept local** (with the reason):
  - tu_002EC250's `T2ecMi` (its view of model.h's ModelInst2): it reads members model.h does not
    have (m1A0 as `QVec[4]`, f1E8 as a pointer where model.h has `int`, f1F0, f1FC, f201, two more
    bits). Giving ModelInst2 a QVec member would make its alignment 16 for its 62 users; not done.
  - tu_002EC250's views of Weapon.c's Wp / WpMdl, ModelManager.c's MdlRes, tu_00147B30.c's records:
    those types live in the owners' .c files, not in headers.
  - The callee types batch 159 listed (func_002F3990 `int` here / `u8` in HorseModel.c,
    func_0016BFA0 / func_001C5940 / func_001C5990 returning the unit's views, func_00194A50 with
    `QVec *` where Stage.c has `Vec *`): no header holds them; unchanged.
  - SecretsScene.c keeps its `extern void func_002121D0(HitObj *); extern float
    func_002126F0(void *); ...` (HitObj is SecretsScene.c's own type).
- No callee got its owner's type in a header, so no parked caller could move (check_parked over
  all 146 files: nothing changed).

## Step 2: the loop-remainder class (tu_001A1EB0)

The three save-copy functions copy 0x801 bytes at GS + 0x25AA in a loop that MWCC unrolls 8x plus
a remainder of one. The original's remainder: `addu a0, GS, i; lbu 0x25AA(a0)` (GS a fresh
`lui / addiu`, shared with loop 2's IV); every constant-base expression gives `addiu a1, i,
0x25AA; addu a1, GS, a1; lbu 0(a1)`.

Runs on func_001A6FD0 (the smallest; template `scratch_161/t6fd0*.c`, not committed):

| run | forms | result |
|---|---|---|
| 1 | inline copy loop on `T1AGs *g`; inline byte getter `t1a_at(GS, i)`; inline copy on `(u8 *d, u8 *s)`; int arithmetic `*(u8 *)((u32)GS + i + 0x25AA)`, `((u32)&D_004DEAB0 + ..)`, `((u8 *)((u32)GS + i))[0x25AA]`, `(i + (u32)&D + 0x25AA)`, `((T1AGs *)((u32)GS + i))->f25AA[0]` | 92.9% (getter), 81.3% (copy inlines: the argument is substituted first, the shape stays), 13.4% (all int forms: the unrolled IV is gone) |
| 2 | `T1AGs *g = GS` at the top; two-definition `p = GS; p += i`; the same as T1AGs *; **`p = (u8 *)GS + i; b->a[i] = p[0x25AA];`**; `static T1AGs *const`; `p = GS; (p + i)[0x25AA]` | **97.8% (p per pass, exact length)**; 94.0%; 91.7%; 86.3%; 13.5% (two definitions) |
| 3 | + a dest pointer local `q` (`q = (u8 *)b + i; q[8] = ..`, `q = &b->a[i]`, `q = b->a + i`), q / p in both declaration orders | 97.8% at best (q is folded); `q[8]` 94.5% |
| 4 | p given an earlier web (`p = (u8 *)D_004E0BF8[0]; b->money = (u32)p;`); a two-definition dest (`q = (u8 *)b; q += i`) | 12.9% / 41.5%: both kill the IV |
| 5 | inline returning `(u8 *)GS + i` (`t1a_p(i)[0x25AA]`); getter on `(u8 *)GS + i`; copy inlines (d, s) both orders; inline `(p, i) -> p + i` | 97.8% (`t1a_p`, `t1a_q`), the rest 92.9% |
| 6 | dest through an inline (`*t1a_d(b, i) = ..`), dest local first, the byte in a local, a copy inline `(b, i)` with both locals, `(d, i)` with t1a_p, `(p = ..)[0x25AA]`, a setter inline | all 97.8% (one 75.8%) |

(plus three `--diff` / `--short` look-ups of the forms above; 11 compiles in all, with the
application runs below.)

**The form**: `u8 *p;` declared with the other locals, `p = (u8 *)GS + i;` in the loop body,
`p[0x25AA]` for the GS byte (or the inline `t1a_p(i)` returning `(u8 *)GS + i`). It keeps the 8x
unrolled IV exactly and gives the remainder's `addu GS, i` + displacement. Applied:

| function | before | after | what is left |
|---|---|---|---|
| func_001A6FD0 (0x2D0) | 92.9% | **97.8%** (4 bad, 180 / 180) | dest b + i in a0 and GS + i / the byte in a1; the original has them the other way round |
| func_001A72A0 (0x2D0) | 95.1% | **98.3%** (4 bad, 180 / 180) | `p[0x25AA] = b->a[i]`: the original loads the byte into v0 (b + i's register) and puts GS + i in a0; ours GS + i in v0, the byte in a0 |
| func_001A7580 (0x400) | 96.1% | **98.4%** (4 bad, 255 / 255) | as 0x1A6FD0 (v1 / a0) |

In all three the GS + i value takes the other of the two registers - the same swap. Nothing of
the register-numbering levers moved it (a dest local in any order is folded, an earlier web or a
second definition of p kills the IV). The unit's NON-MATCHING comments say 97.8 / 98.3 / 98.4%.

## Step 3: func_0023D6A0 (MATCH)

- The other main page of the pre-battle menu (0x600, 23 calls): n = 6 / 7 entries (D_004E2F7C),
  pad k = 0 / 4 by player, `padn_trig` / `padn_rep`; 0x40 chooses (the leave entry 6 - 5 in the
  one-player mode - goes to page 0xB and then mode 10 (quit, D_0039C890 = 1) or mode 7 (battle,
  func_0017C020 / 0017C150); entries 0..2 -> page entry + 1; entry 5: page 7 for player 0, sound 4
  for player 1; 3..4 -> page entry + 2, 6 sets D_005EC5D8), 0x800 jumps to / takes the leave
  entry, 0x10 leaves (cursor to 6, quit) or page 0xC, up / down move the cursor mod n.
- Written from the same unit's **func_0023DDD0** (same locals, same pad / cursor code, no
  two-pad wait). New local inline `t23_leave()` (page 0xB, then quit or battle) above it.
- Run 1: 95.8% - the 0x800 case had one `return 1;` after its if / else; MWCC merged the two
  returns. Run 2: `return 1;` in each arm -> **MATCH**. The leave test as an inline returning the
  `||` was 85.2% in run 1 (it materialises a flag); written out in both places.

## New idioms (in guide §6, a new block after batch 157's)

- Batch 159's idioms (ternary vs if / return in an inline, `(u8)m == 0`, `q = f(x); k = q[j]`,
  nested inlines become calls, the static callee rule, `>` vs `>=` on a u8, `0.0f - prev`, an
  address computed again through an inline, for-increment order, a decoder in its model's style,
  `T *const a = (T *)D_u8array`).
- The remainder of an unrolled byte loop over a cast view: a pointer local per pass.
- Two `return 1;` arms against one merged return.
- A matched sibling in the same unit is the template (0x23D6A0 from 0x23DDD0).
- Headers table: a row for `include/tu_00212E40.h`.

## What remains

- tu_002EC250: func_002EC2D0 (93.0%) and func_002EC600 (83.2%), parked by batch 159 (leads in
  their files); when func_002EC600 matches, the row gets `.rodata 0x38F4F0-0x38F510`.
- tu_001A1EB0: the remainder swap of the three save-copy functions (one fix for all three, 4 bad
  each); func_001A1F20 30.3% and the older parked ones.
- tu_0023C8C0: only func_0023FD00 (99.0%).

## For the next review

- **The remainder swap** (three functions at 97.8-98.4%, 4 bad each, one register pair) is the
  cheapest lever left in tu_001A1EB0; it may be worth a small `tools/od.sh` study: a 0x801-byte
  copy loop `p = (u8 *)G + i; d->a[i] = p[K];` in a miniature, and which form gives the GS + i
  value the lower register in the remainder. The forms tried are in the table above and in the
  parked headers.
- `tools/check_parked.sh` shows three tu_001A1EB0 files below their header score, already before
  this batch touched the unit (first full run of the batch, before any tu_001A1EB0 change):
  func_001A36D0 60.0% (header 62.9%), func_001A63F0 71.5% (77.6%), func_001A6730 7.6% (19.7%).
  Some later change of the unit (batches 153-157) moved them; not looked into. Other stale
  headers in that run (not this batch's units): RelayCamera 0x343800, SceneTitle 0x2A9360,
  StateShop 0x2DEA60 / 0x2DF5C0, sc_ctrl 0x18AAF0 / 0x18ADD0, tu_00147B30 0x14F880 (lower),
  SeManager 0x245190, tu_00332E20 0x335220 (higher).
- Item 161's lists are done at about 95 tool calls; nothing else was in the item.
