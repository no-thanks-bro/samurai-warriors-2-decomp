# Batch 219 (real build): the rows 0x30BFF0-0x310490 join tu_00310490's unit (now tu_0030BFF0)

## Summary

Queue item 219, all steps done except 5(c) (budget). Six commits.

- **Functions added: 35, 0x4E70 bytes.** The promotion of `staging/tu_0030BFF0.c`: 31 functions
  0x30BFF0-0x310490 (0x44A0 bytes, 107 of 109 C in the unit); Field: func_0018F590 (0x310) and
  func_0018FF00 (0x320); effect: func_001D2430 (0x2D0) and func_001D3350 (0xD0).
- **Parked: 2** - Field's func_0018E700 (0x370) at 91.7% (`nonmatching/Field/func_0018E700.c`,
  two precise ideas left in its header) and effect's func_001D1740 (0x330) at 96.6% (one loop's
  induction variable; `nonmatching/effect/func_001D1740.c`).
- Progress 59.772% -> 60.678% (3607 -> 3642 functions).
- The merge: one C unit tu_0030BFF0 0x30BFF0-0x31D9C0 (109 functions); its `.data`
  0x36E160-0x36E1A0 and `.sdata` 0x39C290 now from C; func_0030FF00 static.
- `include/tu_0030BFF0.h` declares the unit's functions other units declared locally (part 3).

| function | size | result | runs | what it needed |
|---|---|---|---|---|
| 31 of 0x30BFF0-0x310490 | 0x44A0 | MATCH | 1 | staging promotion, unchanged |
| Field func_0018F590 | 0x310 | MATCH | 5 | cell side byte via block-local `u8 v` |
| Field func_0018FF00 | 0x320 | MATCH | 8 | lookups written out, locals `a, b, h, ia, ib` |
| Field func_0018E700 | 0x370 | parked 91.7% | 8 | union t (hoisted loads); see its header |
| effect func_001D2430 | 0x2D0 | MATCH | 1 | as func_001D2130 + `fx_slot_set` inline |
| effect func_001D3350 | 0x0D0 | MATCH | 3 | four-word inline `fx_w4` (unfolded p + 4) |
| effect func_001D1740 | 0x330 | parked 96.6% | 8 | last loop strength-reduced in ours |

## Step 1: the merge alone

- `config/units.csv`: `tu_0030BFF0,c,0x30BFF0-0x31D9C0,0x398410-0x3986B0,,0x39C294-0x39C298` in
  place of `tu_00310490,c,0x310490-0x31D9C0,...` (same place: after tu_00300360).
- `config/file_map.csv`: the ten `.text` rows tu_0030BFF0 .. tu_00310000 (0x30BFF0-0x310490) and
  tu_00310490 (0x310490-0x31D9C0) joined into one row tu_0030BFF0 0x30BFF0-0x31D9C0 (109 funcs);
  the data rows renamed tu_0030BFF0: `.data` 0x36DFE0-0x36E280, `.rodata` 0x398410-0x398940,
  `.sdata` 0x39C290-0x39C294 (was tu_0030D340) and 0x39C294-0x39C2A0, `.bss` 0x5EC590-0x5EC5DC
  (was tu_0030C0C0). tu_0030B0B0 stays a row of its own (batch 218, "Unit boundary").
- `config/functions.csv`: tu_name of the 109 functions 0x30BFF0-0x31D9C0 set to tu_0030BFF0.
- `git mv`: `src/tu_00310490.c` -> `src/tu_0030BFF0.c` (INCLUDE_ASM paths renamed, 31
  `INCLUDE_ASM("asm/nonmatchings/tu_0030BFF0", ...)` lines in front of func_00310490),
  `nonmatching/tu_00310490/` -> `nonmatching/tu_0030BFF0/` (func_00315430.c, its re-run line),
  `include/tu_00310490.h` -> `include/tu_0030BFF0.h` (guard renamed; StatePostBattle.c,
  StatePreBattle.c, StateShop.c and the unit include the new name). `config/symbol_addrs.txt`:
  one comment.
- configure + ninja: **sha1 OK at the first build**, progress unchanged (59.772%, 3607
  functions). `tools/check_parked.sh nonmatching/tu_0030BFF0`: func_00315430 80.9% as before.

## Step 2: the promotion of staging/tu_0030BFF0.c

Done with a script (`scratch_b219/step2.py`, a one-off text merge, not kept):

- Head: the staging types `TbfPad` / `TbfGsPad` + `TBF_PAD`, `TbfIdx`, `TbfBlink`, `TbfBss`,
  `TbfIcon` in front of the unit's types; the externs `D_003983F0` (`TbfIcon[]`), `D_005EC590`
  (`TbfBss`) in front of the unit's externs. `T315_PX` / `T315_PY` / `T315_SY`: the unit's copy
  only (the same text).
- Dropped from the unit's prototype list (the definitions now come first): func_0030FF00 (same
  type), `void func_0030D170();` (the definition is K&R: func_00315AF0 / 0x316210 still call it
  with seven / eight arguments - compiles, MATCH), and the two that contradicted the definitions
  - `void func_0030C040(int slot, int kind, ... int e)` (definition: `..., int pri, u32 w, u32 h`;
  the ten calls pass `0x14, 0x14` - no change) and `int func_0030C090(int o, int n)` (definition:
  `char *`; no C caller; the parked func_00315430 passes it to sprintf - its score unchanged).
- The 31 `INCLUDE_ASM` lines replaced by the staging file's functions as they were, with the
  helpers tbf_sl / tbf_slc / tbf_g4 and the macros TBF_BAR / TBF_3H at their places (one copy).
  func_0030C330 keeps its `#pragma push` / `opt_dead_assignments off` / `pop` (its comment says
  it is the pragma sweep's form).
- Harness: **107 / 107 MATCH** with `--data` at the first run, every data item OK.
- `staging/tu_0030BFF0.c` deleted (`git rm`), nothing in `staging/nonmatching/` for it.

### Data from C

- `tools/rodata_range.py tu_0030BFF0`: 0x398410-0x3986B0, the column as it was (the front's
  functions use no `.rodata` of the unit's row; the glyph strings D_003983B0 .. D_003983E8 and
  the shared icon table D_003983F0 lie in tu_00300360's row before it and stay asm data:
  D_003983F0 has six users in other units, so the stretch 0x3983B0-0x398410 cannot be C).
- **`.data` 0x36E160-0x36E1A0** (new column): `tools/users.py`: D_0036E160 only func_0030C040,
  D_0036E180 only func_0030C090. Defined in address order: `void (*D_0036E160[8])(...) =
  {func_001AC430, ...}` (the eight tu_001AABA0 icon draws; the unit includes `tu_001AABA0.h`
  now) and `char *D_0036E180[8] = {D_003983B0, ...}` (externs of the eight string labels). The
  rest of the `.data` row (0x36DFE0-0x36E160, 0x36E1A0-0x36E280) stays asm data (func_0031B3D0 /
  func_00315430 are asm and read some of it).
- **`.sdata` 0x39C290-0x39C298** (was 0x39C294-0x39C298): `u8 D_0039C290[4] = {0x80, 0x80, 0x80,
  0x00};` at the head (users: func_0030DBC0 / 0x30E9A0 only), then func_003126C0's template.
- `config/units.csv`: `tu_0030BFF0,c,0x30BFF0-0x31D9C0,0x398410-0x3986B0,0x36E160-0x36E1A0,0x39C290-0x39C298`.
- configure + ninja: **sha1 OK at the first build**; progress 59.772% -> 60.565% (3607 -> 3638
  functions).

### Linkage

- `tools/static_scan.py tu_0030BFF0` (after deleting the staging file): 2 candidates.
  func_0030FF00 made static (`tools/make_static.py`; its only caller is func_00316210 since the
  merge); func_00312030 stays global (batch 212: static gives func_00312670 84.2%). The ten
  static functions of batch 218 came in static.
- `tools/harness_all.py`: 124 units, 0 bad. `tools/check_parked.sh`: 196 OK, 0 BROKEN, every
  score = its header (MATCH 2 = Stage's two known ones); func_00315430 80.9% as before.

## Step 5(a): one shared declaration (include/tu_0030BFF0.h)

Script `scratch_b219/hdr.py` (one-off). The header now declares, with the definitions' types,
the unit's functions that other C units declared locally (the queue's list and the front's):

- Incomplete types, layouts in the unit (the T310Pl pattern; the unit's `typedef struct {...}
  X;` became `struct X {...};`): `T310Val` (the ten values), `TbfBlink` (a blink object),
  `T310Vtx` (a line end); `struct CpBuf;` for func_003132F0. The header includes `types.h`
  (TexInfo).
- func_0030C040 / **`char *func_0030C090`** (tu_002C2160.c had `(int slot, int kind, ... int
  e)` and an `int` return: its 30 calls pass `0x14, 0x14` and the string goes to sprintf - same
  code), func_0030C160 / 0x30C190 (`TbfBlink *`; ScenePreBattle.c casts `(TbfBlink *)W.f30C` at 9
  calls, tu_002C2160.c `(TbfBlink *)&W.b1` at 2), func_0030C2E0, func_0030C740 (tu_002F9D10.c,
  tu_002BBF00.c - item 223's tu_0034D1E0 can use it), func_0030E3D0, func_00310490 / 0x310830
  (`T310Val *`; StatePostBattle.c casts its `u8 f4C[0x28]` / `u8 f24[0x28]`, tu_002C2160.c its
  `T2C2Lv` at 4 calls), func_00311E40 (as before), func_003132F0 (`TexInfo *`, `struct CpBuf *`)
  / 0x313350 / 0x313740 (`TexInfo *t`; tu_002C2160.c had `void *`), func_00313BB0 (`T310Vtx *`;
  tu_002F9D10.c casts its T2F9Vtx), func_0031B090.
- Includes it now: tu_002C2160.c, ScenePreBattle.c, tu_002F9D10.c, tu_002BBF00.c (and as before
  StatePostBattle.c, StatePreBattle.c, StateShop.c); their local copies are gone.
- **tu_002ED2E0.c keeps its local copies** (func_0031B090 with `u8 a`, func_0030E3D0) and does
  not include the header: with the definition's `int a` its func_002EFE30 falls to 98.6% (3 bad)
  - the declaration's note says so.
- `tools/harness_all.py`: 124 units, 0 bad; `tools/check_parked.sh`: 196 OK, 0 BROKEN, every
  score = its header. Guide: the header table row of `include/tu_0030BFF0.h`.
- Not touched: the many other local copies of the unit's 0x310490+ functions in tu_002C2160.c /
  tu_002ED2E0.c / tu_002F9D10.c (func_003126C0, func_00312670, func_00313010, func_003150C0,
  func_00316E10, ...: other view types, not in the queue's list); types.h's func_0030C0C0 ..
  func_00310390 / func_00310BC0 / func_00311EE0 / 0x311F70 (same types as the definitions).

## Step 5(b): the untried small functions

Notes grepped first: no reason to skip any of the nine (batch 217 found none for Field's three;
effect's were only "not reached" lists of batches 38 / 44, and batch 32 parked 0x1D3350 "by
family" with 0x1D3110 without compiling it - it is not that family, see below).

**Field** (one draft of the three, one compile: 84.4% / 94.9% / 70.0%):

- **func_0018F590** (0x310, MATCH; global, tu_00236970 calls it): one step of a route over the
  FLD_TBL tables. Field.c's prototype said `s8 *to, int a3`; the definition has tu_00236970's
  view `u16 *to, int *k` (Field.c's caller func_0018FA10 casts `(u16 *)out`). `int d;` before
  `int ok = 1;` (s0 / s1). The last bad instruction, `and v0, a0, v0` (ours `v0, v0, a0` in any
  operand order of the plain `&`), went with the side byte in a block-local `u8 v =
  ((u8 *)a)[dir + 0x18];` (10 spellings in one run, only that one matched).
- **func_0018FF00** (0x320, MATCH; global, Field.h / sc_ctrl): open / close the side between two
  cells. Every register was rotated (h s5, a s3, b s2, ia s4 instead of a s5, b s4, h s3, ia
  s2) and **no declaration order changed it with fld_cell** (120 orders: 80-81.5%). With the two
  lookups written out as `if (c == NULL || ..) a = NULL; else a = ((FldCell **)h->f4)[..];` the
  locals are numbered in declaration order and `FldCell *a; FldCell *b; StageHdr *h = ..; u8 ia;
  u8 ib;` matched (the 120 orders again, one run). The value an inline returns is numbered when
  the inline is expanded, after the declared locals - so the declaration order cannot move it.
  Also: `x = x | y` (not `|=` nor `y | x`) for the side bits after the close; the door call
  func_002BA030 needs a `u8` first parameter in Field.c's prototype (ObjAction.c defines it
  with `int a0`; there is no shared declaration) for the `andi` at the call; `u8 pa[2]` /
  `u8 pb[2]` with `*(u16 *)pa = ..` for the two stack cell words.
- **func_0018E700** (0x370, parked 91.7%): the side's stage objects re-tested as
  func_0018EE10 does. The original hoists the two byte loads of the side's cell word out of
  the loop (`lbu s5, 0x8C(sp)` / `lbu s6, 0x8D(sp)` in the preheader); a `u8 t[2]` or a `u16`
  read through a cast is re-read in the loop, a **`union { u16 w; u8 b[2]; } t`** is hoisted
  (84.4% -> 91.7%). Left, written in the parked file's header: the m / t stack slots (declare
  t first), and the NULL tests as one `if (a == NULL || b == NULL) return;` (the original's
  `beqz a, epilogue; bnez b, +3; b epilogue; ld ra` is that form: the || form's return block is
  a bare jump, so the a test is threaded to the epilogue). It is static once it matches (only
  func_0018FF00 calls it; Field.c has a global prototype for the asm meanwhile).

**effect** (`tools/untried.py --list --max 0x400 --unit effect`: 0x1D3350, 0x1D1480 FPU,
0x1D2430, 0x1CAC20 FPU, 0x1D1740, 0x1C99C0 VU0):

- **func_001D2430** (0x2D0, MATCH at the first compile, static): written as func_001D2130 (the
  FxRel relocation loop with `e = .., i = 0` / `e++, i++`, the unrolled loops are MWCC's) plus
  a bounds-checked store inline `fx_slot_set(int k, void *p)` beside fx_slot_clr and fx_cbp;
  the scratchpad packet pointer saved in a local and stored back before the frees.
- **func_001D3350** (0xD0, MATCH in 3 runs, static): not the 0x1D3110 family (no template
  vector): a 4-word packet head, then func_001D01A0's ZBUF_1 set-up with ZMSK (`| 0x13A000000`)
  and func_001D3420's four state words. The original's `addiu v1, a0, 0x10; addiu s0, v1, 0x10`
  needs the first four words through an inline that returns `p + 4` (`fx_w4`); `p += 4` folds
  the two adds into one (80.8%), pk_w2 pairs give other code (68-77%).
- **func_001D1740** (0x330, parked 96.6%): the pool init (counts, start indices, each pool's
  records cleared with index and packet words; FX_TAGS for the header pools, an inline
  fx_view_init for the two FxSub view blocks of the node pools - the store order written as the
  asm has it). 95.5% at the first compile; only the last loop differs: the original computes
  `&D_0057E7D0[i]` in every iteration, ours strength-reduces it with every counter type and
  address form tried (21 spellings, see the parked file); a `u64` counter is not reduced but
  adds its conversions (96.6%, kept as best). Committed after part 5 with the notes.
- Not reached: 0x1D1480 (FPU), 0x1CAC20 (FPU), 0x1C99C0 (VU0).

## Step 5(c): not done

The giant func_0031B3D0 (0x1DA0) was not tried (tool budget).

## New idioms (also guide section 6)

- A value returned by an inline (fld_cell) is numbered at the expansion, after the declared
  locals: when the s-registers of such results are rotated and no declaration order helps,
  write the inline's body out with an if / else assignment (func_0018FF00).
- A local cell word read byte by byte inside a loop with calls is hoisted to the preheader only
  as a union member (`union { u16 w; u8 b[2]; }`), not as `u8[2]` or a cast view of a `u16`
  (func_0018E700).
- One bad `and` operand order: put one operand in a block-local `u8` (func_0018F590).
- Packet words through an inline returning `p + 4` keep the unfolded `addiu; addiu` chain
  (func_001D3350; as pk_ad's comment says for u64 packets).

## What remains

- func_0018E700: the two ideas of its header (one run).
- func_001D1740: the last loop's induction variable (ideas in its header: `#pragma
  opt_strength_reduction off` around it, or a twin loop elsewhere that keeps its index multiply).
- effect under 0x400: 0x1D1480 / 0x1CAC20 (FPU), 0x1C99C0 (VU0).
- tu_0030BFF0: func_00315430 (80.9%) and the giant func_0031B3D0 (0x1DA0, untried).

## For the next review

- Batch 218's note that tu_002C2160.c's calls of func_0030C040 are asm was wrong (about 30 C
  calls; the shared `u32 w, h` declaration changed none of them).
- tu_002ED2E0.c keeps a `u8 a` view of func_0031B090 (the shared `int a` costs func_002EFE30
  three instructions); the header notes it.
- Field.c's prototype of func_0018F590 now has tu_00236970's types (`u16 *to, int *k`).
