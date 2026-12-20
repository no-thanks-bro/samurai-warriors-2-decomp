# Batch 281 - tu_001B2E80 into `src/Bullet.c`, and the rows tu_0024BF70 / tu_0024C7F0 as units

## Part A: the waiting fix files (standing line 3), no join yet

### Summary

All seven fix files that waited in `staging/fixes/` are in the build, every unit still matches
(`tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --data` before the commit: tu_001E2F60
63/63, tu_0024DFE0 8/8, sc_ctrl 119/119 (rodata layout OK), tu_00329680 33/33 (rodata layout
OK), tu_002691D0 15/15, tu_00164810 8/8). **7 functions, 0x1C0 + 0x380 + 0x1B0 + 0x200 + 0x2F0 +
0x480 + 0x4D0 = 0x1A90 bytes**, all from studies (no decomp of my own):

| function | unit | size | from | what went in |
| --- | --- | ---: | --- | --- |
| func_001E39D0 | tu_001E2F60 | 0x1C0 | study 292 Part C | the fix + `include/model.h` func_001499F0's third parameter `Model *m2` (was `int a`) + src/tu_00164810.c func_00164F30's call `&res->fE0` without the `(int)` cast |
| func_0024E240 | tu_0024DFE0 | 0x380 | study 292 Part C | the fix + the unit's own declaration `func_00165450(Chara *c, int kind, u32 chara, ...)` (was `u32 kind`; its comment says why) |
| func_00182810 | sc_ctrl | 0x1B0 | study 292 Part C | the fix + two prototypes in the unit's list above it: `func_001F8580(ScPt8 *, f32 *, f32 *)` (new) and `func_00219AA0(int k, int on)` (moved up from line ~2516, the same spelling) |
| func_00331B60 | tu_00329680 | 0x200 | study 292 Part C | the fix alone |
| func_00270910 | tu_002691D0 | 0x2F0 | study 294 Part A | the fix alone |
| func_0026A520 | tu_002691D0 | 0x480 | study 294 Part A | the fix alone |
| func_002691D0 | tu_002691D0 | 0x4D0 | study 294 Part A | the fix + `void func_001A7AA0(int n, u64 *p);` in the unit's "other units' functions" list |

Applied with `tools/dk.sh python3 tools/apply_variant.py src/<unit>.c staging/fixes/<file> fix
--func-only` (the left-out head lines were the prototypes above, added by hand); the
`NON-MATCHING` comments above the six old `INCLUDE_ASM` lines removed. Deleted: the seven fix
files and their seven parked files (`nonmatching/tu_001E2F60/func_001E39D0.c`,
`nonmatching/tu_0024DFE0/func_0024E240.c`, `nonmatching/sc_ctrl/func_00182810.c`,
`nonmatching/tu_00329680/func_00331B60.c`, `nonmatching/tu_002691D0/func_00270910.c`,
`.../func_0026A520.c`, `.../func_002691D0.c`).

Checks after the edits: `tools/harness_all.py` "units 236, bad 0"; `tools/check_parked.sh`
"parked files: 219 OK 219 (MATCH 2) BROKEN 0" (the two MATCH are the old standalone
nonmatching/Stage/func_00195130.c / func_001954B0.c, header 100%) - the model.h change broke no
parked file (the only parked caller passing an int was func_001E39D0's own file, deleted).
`tools/guide_index.py --check`: INDEX OK 457 references.

Also put in (standing line 3):

- The header lines of study 292 Part C for `nonmatching/tu_001A1EB0/func_001A72A0.c` (a comment
  block after the header) and `nonmatching/tu_00204B00/func_00204C50.c` (at the end of the
  header); both still OK 98.3% / 98.0%.
- The forms that worked in study 292 Part C (four) and study 294 Part A (one) at the end of
  `docs/guide/idioms.md` ("Study 292 Part C, study 294 Part A (put in by batch 281 Part A)"),
  with lines in `docs/guide/index.md` ([regs]: the stack-array element read into a local, the
  record pointer from the symbol before the base pointer; [order]: the pointer parameter for a
  `(int)` argument, `int` for a plain argument behind u8 ones, the `//%%perm` sweep of a block
  head's plain assignments).
- `docs/guide/headers.md`, model.h's description: the new func_001499F0 prototype.
- Study 294 Part B had committed nothing when this part ran (its `staging/improved/` is
  untracked work in progress, not touched here) - nothing of it to apply.

Not done here: `tools/check_parked.sh --triage` (`docs/parked_triage.md` still lists the seven
deleted parked files; it is rebuilt by the next part that runs the triage).

### Timing

One group (seven fix files, six units, one header): about 300 s from the first edit to the
start of `tools/commit_batch.sh`; the commit script's own time is in the final report.

### For the next review

- Item 257 step 2 lists tu_002691D0 0x2691D0: it is in the build now (study 294's fix).
- Study 294's note: three more parked files of tu_002691D0 start `h = &D_00583100; r = &h->r[k];`
  (func_00276CA0 87.1%, func_00277330 85.0%, func_00277A00 48.5%) - one run each with r taken
  from the symbol before h is a cheap line for a later item.
- Parts B and C of item 281 are next (the Bullet join alone; the two helper rows).

## Part B: the join of staging/tu_001B2E80.c into src/Bullet.c (alone)

### Summary

The row tu_001B2E80 (0x1B2E80-0x1B4A30) is now the head of `src/Bullet.c`: **5 functions added
to the build** (func_001B2E80 0x110, func_001B2F90 0x390, func_001B3320 0xF0, func_001B3410
0x620, func_001B3A30 0x60 = 0xC70 bytes), func_001B3A90 (0xFA0 giant) stays `INCLUDE_ASM`.
Bullet.c is 12 C of 14 (open: func_001B3A90 asm, func_001B4B70 parked 85.7%). No decomp of my
own: the staging file of batch 282 / study 290 Part A went in as it was. `tools/dk.sh python3
tools/mwcc_try.py src/Bullet.c --data` -> `12/12 match`, `data OK .rodata size 0x9 @ 0x377d40`
(the unit's rodata column unchanged). The joined unit held at the first try: the fallback (an
own unit tu_001B2E80) was not needed.

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| func_001B2E80 | 0x110 | 0 | batch 282 (static since study 290 Part A; kept static) |
| func_001B2F90 | 0x390 | 0 | batch 282; made `static` here (`tools/static_scan.py`, its only caller is func_001B3410) |
| func_001B3320 | 0xF0 | 0 | batch 282 |
| func_001B3410 | 0x620 | 0 | study 290 Part A (needs func_001B2E80 static above it) |
| func_001B3A30 | 0x60 | 0 | batch 282 |
| func_001B3A90 | 0xFA0 | - | `INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B3A90);` (calls the static func_001B2E80: the `jal` links to the local symbol, guide section 9) |

### What changed

- `config/units.csv`: `Bullet,c,0x1B2E80-0x1B5390,0x377D40-0x377D4C,,` (was 0x1B4A30-...).
- `config/file_map.csv`: the `.text` rows tu_001B2E80 and Bullet.c joined into one row
  `0x001B2E80,0x001B5390,...,Bullet.c,...` (14 funcs); `config/functions.csv`: tu_name of the six
  functions `Bullet.c` (as Bullet.c's own eight; promote_group.py counts `X.c` equal to `X`).
- `src/Bullet.c`: a new head comment; the includes of both files (linkdata.h, types.h,
  ModelManager.h, model.h, SecretsScene.h, tu_002DBD20.h, macros.h, vu0.h); the staging file's
  types replace Bullet.c's (the superset `Bullet` / `BulletOwner` of the promotion list:
  f88 `Chara *`, fA4 `Chara *`, f98 / f9C / fB8 `void *`, fA8, BulletOwner 0x48 bytes); its body
  in address order before Bullet.c's functions; Bullet.c's `extern void func_001B3A30(Bullet *);`
  and its own `#define SPR` (macros.h's text) dropped. Bullet.c's old functions matched unchanged
  with the wider types (`p->fA4 = 0;` etc. on pointer members is the same code).
- Stale comments "tu_001B2E80 (asm)" next to the callers' prototypes of func_001B3410 /
  func_00257A50 / func_00258570 now say Bullet.c (src/tu_00212E40.c, src/tu_0024D360.c,
  src/tu_00257480.c, src/tu_002DC670.c, nonmatching/tu_002DC670/func_002DD150.c; comments only).
  The callers' prototypes (`Eff *` views of func_001B3410 etc.) are unchanged: one `Bullet` /
  `Eff` type is a later header step (promotion list, batch 282).
- `staging/tu_001B2E80.c` deleted; there was no `staging/nonmatching/tu_001B2E80/` (study 290
  deleted the parked file), so nothing moved to `nonmatching/Bullet/`.
- The six idioms of batch 282 Part A ("New idioms") at the end of `docs/guide/idioms.md` with
  five lines in `docs/guide/index.md` ([flow] x2, [regs], [order], [code]); `tools/guide_index.py
  --check`: INDEX OK 463 references. Study 290 Part A's static-callee form was in the guide already.

Checks: `tools/harness_all.py` "units 236, bad 0"; `tools/check_parked.sh
nonmatching/Bullet/func_001B4B70.c` OK 85.7% (standalone file, no Bullet types). No shared header
changed, so no full `tools/check_parked.sh` run.

Commit paths: the item names `staging/nonmatching` as an extra path; nothing of it changed in
this part, and batch 294 works next to me, so only `staging/tu_001B2E80.c` was named.

### Timing

One file alone: 265 s from the first edit to the start of `tools/commit_batch.sh` (one configure,
two `--data` runs, harness_all, static_scan, the guide lines); the commit script's time and the
`timing:` line are in the final report.

### What remains in Bullet.c

func_001B3A90 (0xFA0, the per-frame step, no twin: best 0.21) and func_001B4B70 (parked 85.7%,
register only: q->f1A in a0 instead of a1).

### For the next review

- Part C (the rows tu_0024BF70 and tu_0024C7F0 as units, study 290 Part C) is next.
- A later header step: one type for Bullet.c's `Bullet` and MotionManager.h's `Eff` (the callers
  of func_001B3410 / func_001B3A30 / func_001B3320 in seven units use `Eff *` / `void *` views).
- `docs/parked_triage.md` still lists the parked files Part A deleted (rebuilt by the next part
  that runs `tools/check_parked.sh --triage`).

## Part C: the rows tu_0024BF70 and tu_0024C7F0 as units, the declarations in tu_00151020.c

### Summary

Both rows are C units now, complete (study 290 Part C's version of the decision): **5 functions
added to the build**, 0x2D0 + 0x5B0 + 0x280 + 0x760 + 0x190 = **0x13F0 bytes**, no
`INCLUDE_ASM` line and no parked file left in either. No decomp of my own: the five parked files
of batch 254 / 282 / study 290 Part C went in as they were. 238 C units.

| function | unit | size | runs | what made it match |
| --- | --- | ---: | --- | --- |
| func_0024BF70 | tu_0024BF70 | 0x2D0 | 0 | study 290 Part C (`Act *a` before `ms`; t24b_lv's `lv += 11;`); `static`, above func_0024C240 |
| func_0024C240 | tu_0024BF70 | 0x5B0 | 0 | batch 282 (needs func_0024BF70 static C above it) |
| func_0024C7F0 | tu_0024C7F0 | 0x280 | 0 | study 290 Part C (the same two forms, u16 return); `static`, above both callers |
| func_0024CA70 | tu_0024C7F0 | 0x760 | 0 | batch 282 |
| func_0024D1D0 | tu_0024C7F0 | 0x190 | 0 | batch 254 (needs func_0024C7F0 static C above it) |

### What changed

- The two rows had no staging file: assembled as `staging/tu_0024BF70.c` (func_0024C240.c with a
  `//@ func_0024BF70` tag on its copy) and `staging/tu_0024C7F0.c` (func_0024D1D0.c with a tag on
  its copy of func_0024C7F0; func_0024CA70.c's four includes, D_005BD9C0 / D_00389CA0, rand_sp,
  T24C_F40, T24C_NODIR, t24c_lr after types.h, not its prototype of func_0024C7F0; its function
  in place of the placeholder), each with a new head comment. Checked before the promotion:
  `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0024BF70.c --data` -> 2/2 match,
  `... staging/tu_0024C7F0.c --data` -> 3/3 match; `tools/rodata_range.py --staging` on both:
  "its C functions use no .rodata - leave the rodata column empty".
- The five parked files deleted (they were the sources; `staging/nonmatching/tu_0024BF70/` and
  `staging/nonmatching/tu_0024C7F0/` gone, nothing moved to `nonmatching/`).
- `tools/dk.sh python3 tools/promote_group.py tu_0024BF70 tu_0024C7F0` (one configure):
  `config/units.csv` rows `tu_0024BF70,c,0x24BF70-0x24C7F0,,,` and
  `tu_0024C7F0,c,0x24C7F0-0x24D360,,,` between tu_0024A2C0 and tu_0024D360; the file map and the
  tu_names already had these names (0 renamed); table: tu_0024BF70 2/2 match data OK, tu_0024C7F0
  3/3 match data OK, 0 static candidates, no LABELS. The staging files deleted after it.
- Linkage: func_0024BF70 / func_0024C7F0 static (as in the parked files); func_0024C240,
  func_0024CA70, func_0024D1D0 global (tu_00151020.c's act_pick calls them).
- `src/tu_00151020.c` (the second decision): the doubled block of four declarations is one block;
  func_0024C240, func_0024CA70, func_0024D1D0 declared `u16` (the definitions' return type), each
  with its unit in a comment; func_0024AAE0 stays `int` (tu_0024A750, asm). Checks:
  `tools/mwcc_try.py src/tu_00151020.c --data` 63/63 match; `tools/harness_all.py` "units 238,
  bad 0"; `tools/check_parked.sh nonmatching/tu_00151020` OK 2 (99.6%, 97.8%, unchanged). No
  shared header changed (the five functions have no other caller in `src/`, `include/` or any
  parked file), so no full check_parked run and no `docs/guide/headers.md` change.
- Study 290 Part C's three forms ("What made each match") at the end of `docs/guide/idioms.md`
  ("Study 290 Part C, the rows tu_0024BF70 / tu_0024C7F0"), one line each in
  `docs/guide/index.md` ([regs]: the first-block load between a float constant's ori and mtc1;
  [order]: the front-end-hoisted shift in a loop preheader; [code]: the u16 return of a u16
  parameter); `tools/guide_index.py --check`: INDEX OK 466 references.

### Timing

One group of two files (both rows, the tu_00151020.c declarations, the guide lines): 203 s from
the staging check to the notes, plus about 60 s of assembling before it; the commit script's time
and the `timing:` line are in the final report.

### What remains

Nothing in these two rows. Next door: tu_0024A750 (0x24A750-0x24BF70, asm row, 2 functions:
func_0024A750 parked 44.3% under `staging/nonmatching/tu_0024A750/` with the old form of t24b_lv -
take the new form `lv += 11;` when it is worked on again; func_0024AAE0).

### For the next review

- Item 281 is complete with this part (A, B, C).
- `staging/fixes/` holds two new fix files of study 294 Part B (tu_001A1EB0 func_001A4E30 /
  func_001A4F70) and `staging/improved/` one (MiniMap func_002191D0): for the next real-build
  part's standing line 3 (not touched here; this part is not an item's first part).
- `docs/parked_triage.md` still lists the parked files Parts A and C deleted (rebuilt by the
  next part that runs `tools/check_parked.sh --triage`).
