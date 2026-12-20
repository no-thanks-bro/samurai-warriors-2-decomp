# Batch 290 — study: the near misses that study 288 and batch 282 left

## Part A

### Summary

All four functions of Part A match (0xE70 bytes of code, `config/functions.csv` sizes):

- **func_00343800** (RelayCamera, 0x1A0, was 99.0%): fix file
  `staging/fixes/RelayCamera__func_00343800.c` - with it RelayCamera.c is complete (13/13).
- **func_0034AB30** (staging tu_0034A6A0, 0x550, was 99.4%): put into `staging/tu_0034A6A0.c` in
  place of its placeholder - the staging file is complete (6/6); the parked file is deleted.
- **func_001B3410** (staging tu_001B2E80, 0x620, was 98.7%): put into `staging/tu_001B2E80.c`
  in place of its placeholder, with **func_001B2E80 made `static`** (that alone was the miss) -
  5 of 6 C (func_001B3A90, the 0xFA0 giant, stays the asm placeholder); the parked file is
  deleted.
- **func_001A1CA0** (tu_001A1CA0, 0x160, was 93.1%): fix file
  `staging/fixes/tu_001A1CA0__func_001A1CA0.c` - with it tu_001A1CA0.c is 2/2.

Forms: func_00343800 one (24 versions), func_0034AB30 one (12), func_001B3410 one (the callee
static; 2 compiles), func_001A1CA0 three (9 + 8 + 8). `tools/regwhatif.py` on each first.
Tool calls: about 75.

### Per function

| function | unit | size | regwhatif verdict | forms (versions) | what made it match |
|---|---|---:|---|---|---|
| func_00343800 | RelayCamera | 0x1A0 | operand order of the scissor word's last `or` | 1 (24) | the scissor word in two s64 locals: `f` = the first three terms, `e` = yh << 48, `s[2] = f \| e` |
| func_0034AB30 | staging tu_0034A6A0 | 0x550 | order only (`lw D_0039C4C0` / `addiu &v` in the clip loop's preheader) | 1 (12) | vu0ApplyMatrix as an asm statement macro, operand list (d, m, v) as the inline's, `&v` passed directly (no `q`) |
| func_001B3410 | staging tu_001B2E80 | 0x620 | no renumbering: the interference graph differs (-pi / pi in v1 / v0, orig a0 / v1) | 1 (2 compiles) | its callee func_001B2E80 `static` (nothing else changed; func_001B2F90 static as well also matches) |
| func_001A1CA0 | tu_001A1CA0 | 0x160 | renumber: base + kind (r95) after the chara load (r96) | 3 (9 + 8 + 8) | the chara index loaded into the **reused parameter k** right before the test, base + kind written in place |

### What made each match (one line each, for `docs/guide/index.md`)

- *[regs] a GS scissor word whose last `or` takes the yh << 48 term as rs (orig the accumulated
  x | xw << 16 | y << 32)* -> the first three terms in one s64 local and the last term shifted
  into a second: `f = (u64)x | ((u64)xw << 16) | ((u64)y << 32); e = (u64)yh << 48; s[2] = f |
  e;` (func_00343800; the macro, the four terms in one expression with e last or first keep the
  swap; y << 32 in its own local gives [order] (s64) or the swap (u64); every s64 / u64 choice
  of e / f matches).
- *[regs] / [order] two loop-invariant arguments of a vu0 inline in a loop (the camera matrix and
  `&v`) hoisted in swapped registers, or - with `&v` through a reused pointer - in the right
  registers but one preheader slot off* -> the inline as an **asm statement macro with the same
  operand list** `"r"(d), "r"(m), "r"(v)` and `&v` written in the call (func_0034AB30, the
  third case of study 288's "inline -> asm statement" rule; operand lists (d, v, m) and (v, d, m)
  match as well, the three with m before d do not; every list with `q` stays 99.4%).
- *[regs] the float constants of a call to a same-file function (`lui` / `ori` / `mtc1`) take
  v0 / v1 in ours, the original skips v0 (a0 / v1); regwhatif: "no renumbering, the
  interference graph differs"* -> make the **callee `static`** (defined above the caller): with
  a static callee MWCC keeps physical v0 live across the call (in the capture v0 becomes a
  neighbour of both constant temps; the `jal` pcode is the same), so the temps start at v1
  (func_001B3410 calling func_001B2E80). A check for other parked `[regs]` misses next to a
  call of a same-file function.
- *[regs] two temps of an indexed byte address swapped (the original numbers the index load
  before base + kind; regwhatif: renumber)* -> load the index into a **dead parameter reused**
  (its later web) right before the test and write base + kind in place: `k =
  T1A1_GS->pl[pl].chara; if ((u8)(((u8 (*)[0xEC])((u8 *)&D_004DEAB0 + kind))[k][0xC5] & ~0x80)
  < need)` (func_001A1CA0; `b = base + kind;` after the k load matches too; with b's two
  definitions kept 98.9%; a fresh local, the `k[p]` spelling without k, the read in an inline:
  92.0-93.1%).

The common thread with study 288: a value moves in the numbering once it lives in a variable the
compiler does not substitute - here a dead parameter's later web (func_001A1CA0) - and an
inline whose parameters are substituted can be replaced by its asm as a statement
(func_0034AB30). New: **linkage of a callee changes the caller's registers** through v0's
liveness across the call (func_001B3410).

### Forms tried that did not match (for the record)

- func_00343800: e alone (`... | e` with the other three terms in the expression, or `e | (...)`),
  `SCE_GS_SET_SCISSOR(x, xw, y, 0) | e`: 99.0%; y << 32 in a local f (s64: [order] 92.1%; u64:
  99.0%).
- func_0034AB30: the asm statement with `q` (all six operand lists): 99.4%; with `&v` and m
  before d: 97.9% (b278's swap).
- func_001A1CA0, form 1 (index-first spellings, 9 versions): `chara[(u8 (*)[0xEC])(base +
  kind)][0xC5]` (MWCC scales the index before the pointer: load, product, base + kind - 92.0%),
  `*(chara * 0xEC + (base + kind) + 0xC5)` and `(chara * 0xEC)[base + kind + 0xC5]` ([order]
  86.2%), batch 268's form 92.0%. Form 2 (8 inlines: the read, the whole test, argument orders,
  b inside the inline): 92.0-93.1% - inline parameters are substituted.

### Fix files and their checks (study mode: checked here, not by the commit script)

Each is a variants file against the live unit (`//== fix`, header comment first), checked
against the live `include/` and `src/` right before the commit, and with
`tools/apply_variant.py` on a scratch copy of the unit followed by `--data`:

| fix file | command (`tools/dk.sh python3 tools/mwcc_try.py ...`) | result | `--data` on the unit copy |
|---|---|---|---|
| `staging/fixes/RelayCamera__func_00343800.c` | `src/RelayCamera.c --variants staging/fixes/RelayCamera__func_00343800.c` | `fix MATCH 0 bad comp 101 100.0%` | 13/13 MATCH, `data OK .rodata size 0xe @ 0x3995f0` |
| `staging/fixes/tu_001A1CA0__func_001A1CA0.c` | `src/tu_001A1CA0.c --variants staging/fixes/tu_001A1CA0__func_001A1CA0.c` | `fix MATCH 0 bad comp 87 100.0%` | 2/2 MATCH, nothing else printed |

To apply (real-build lane): `tools/apply_variant.py src/<Unit>.c staging/fixes/<file>.c fix`,
then `--data`, then delete the parked file (`nonmatching/RelayCamera/func_00343800.c`,
`nonmatching/tu_001A1CA0/func_001A1CA0.c`) and the fix file. Neither owns new data; no
`config/units.csv` change. RelayCamera.c's head comment ("4 still INCLUDE_ASM") is stale then:
the unit is complete. The func_001A1CA0 fix's head brings `T1A1Hp` (as the parked file did).

### The two staging files (for items 269 and 281)

`tools/verify.sh staging/tu_0034A6A0.c` -> `6/6 match, VERIFY PASS`; `tools/verify.sh
staging/tu_001B2E80.c` -> `5/5 match, VERIFY PASS` (the commit script runs both again).

- **staging/tu_0034A6A0.c** (item 269's decision line said "func_0034AB30 (97.9%)
  `INCLUDE_ASM`"): func_0034AB30 is C now - **no `INCLUDE_ASM` line, no parked file to move**
  (`staging/nonmatching/tu_0034A6A0/` is gone). Above it the file now defines the macro
  `T34A_APPLY(d, m, v)` (vu0ApplyMatrix's asm as a statement) and the typedef `T34AMat`, both
  file-local. Data unchanged: `tools/rodata_range.py --staging` still proposes
  0x37816D-0x3781B0 (D_0037816D, a folded offset into effect.c's rows table - keep it extern and
  the column empty, as decided). The row stays `tu_0034A6A0,c,0x34A6A0-0x34B300,,,`. Linkage as
  item 269 says (func_0034A960 static, func_0034A6A0 through `tools/static_scan.py`);
  func_0034AB30 stays global (effect.c calls it).
- **staging/tu_001B2E80.c** (item 281, the join into src/Bullet.c): func_001B3410 is C now -
  nothing goes to `nonmatching/Bullet/` (the parked file is deleted), the only asm placeholder
  left is func_001B3A90. **func_001B2E80 is `static`** and must stay static in Bullet.c (it is
  what makes func_001B3410 match; its only callers are func_001B3410 and the asm func_001B3A90
  of the same file - a static C function may be called by an `INCLUDE_ASM` function of its
  unit, guide §9; no header or other file declares it). func_001B2F90 may become static as
  well (`tools/static_scan.py` will list it; checked: func_001B3410 still matches with both
  static). No data change (no .rodata; D_0036C630 stays an extern).

### Tools (scratch, described here; not in `tools/`)

- `scratch_b290/mk34.py PARKED.c OUT.c`: a gen_variants template from a parked variants file's
  `best` version with one call replaced by an asm statement macro in all six operand orders
  (`T34A_AM_<order>`); worth a general tool (`--asm-orders INLINE`) since three matches now
  came from it.
- `scratch_b290/ig2.py CAPTURE.json N ...`: prints a virtual's colour and its neighbours (with
  colours) from a `tools/regwhatif.py --keep` capture (`000008-after_colorgraph_assignment.json`)
  - it showed physical v0 as the neighbour that differs (func_001B3410). Worth a
  `--neighbours rN` option of regwhatif.py.

### For the next review

- Two fix files ready for a real-build item (table above); RelayCamera becomes complete.
- Items 269 / 281: the two staging files changed as above (tu_0034A6A0 complete; tu_001B2E80
  5/6 with func_001B2E80 static).
- The static-callee rule is new: parked `[regs]` misses where the original keeps a value out of
  v0 next to a call of a same-file function (regwhatif "the interference graph differs") may be
  linkage; study 292 could check that signature first.
- `tools/gen_variants.py`: a part used only inside another part's value (here `@{X}` inside
  `@{W}`) does name its key in the version (`s_u_w4`) - fine; batch 288's nested-perm naming
  problem did not come up.
