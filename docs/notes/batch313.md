# Batch 313 (real build): the committed fix files go in

One section per part. What made each function match is in the notes of the study named.

## Part A

| group | functions | from | edits outside the functions |
| --- | --- | --- | --- |
| 1 | func_00167AD0 (tu_00167600, global) | study 324 Part B | func_0014D760's prototype in the unit's head is `(void *, u8)` now, the inner redeclaration removed; head comment |
| 1 | func_00183A20, func_00183F40, func_001894D0, func_001898D0 (sc_ctrl, static; the unit is all C) | study 334 Parts A, B | the inline sc_lt16 moved up to its first user (the fix file had a copy, sc_lt16u) |
| 1 | func_001A36D0, func_001A3FA0, func_001A50E0, func_001A63F0, func_001A6FD0, func_001A72A0, func_001A7580 (tu_001A1EB0); func_001A4990 made static | study 326 | `T1AByte` (a 1-byte struct) for T1ABuf.a and T1AGs.f25AA; the jump table 0x377C00 comes from C (inside the unit's .rodata range) |
| 1 | func_00202100, func_00202CA0 (static), func_00203690 (tu_001FEBA0; the unit is all C); func_00202090 made static | study 332 Parts A, B | none |
| 1 | func_00236970, func_002374F0, func_002384D0 (tu_00236970) | study 328 | none |
| 2 | func_0023ADC0, func_0023B820 (DistantView) | study 332 Part C | head comment |
| 2 | func_002AABA0, func_002AD970 (SceneCharaSel; the unit is all C) | study 324 Part C | head comment; the jump tables 0x38D9D0 / 0x38DA40 / 0x38DAB0 come from C (inside the unit's .rodata range) |
| 2 | func_001A4250 (tu_001A1EB0) | study 326 Part C | none |
| 2 | func_001C2770 (tu_001BF8E0) | study 324 Part D | none |
| 2 | func_00254940, func_00254AB0 (tu_00250FD0) | study 334 Part D | none |
| 3 | func_002DF380, func_002E18F0, func_002E3720 (StateShop) | study 330 Parts A, B | the linker-only name `D_00378680_CT = 0x378680` in config/symbol_addrs.txt; head comment |
| 3 | func_0034DEF0, func_0034FF80 (tu_0034D1E0, static; the unit is all C) | study 334 Parts C, D | none |
| 3 | func_0023B120 (DistantView; the unit is all C) | study 332 | the packet inlines (dv_w4, dv_w2, dv_ad) and their include moved above it (check_fixes said CLASH: dv_ad defined again below) |
| 3 | func_001A4AD0, func_001A6730 (tu_001A1EB0) | study 326 Parts C, D | none |
| 4 | func_002DF5C0 (StateShop; the unit is all C) | study 330 Part B | func_002DF380 static (prototype and definition) instead of the fix file's own prototype |
| 4 | func_001C0380 (tu_001BF8E0; the unit is all C) | study 324 Part D | none |
| 4 | func_00238780, func_00238A50 (tu_00236970) | study 328 Parts B, C | none |
| 4 | func_00254090, func_00254440 (tu_00250FD0, static; the unit is all C) | study 334 Part E | head comment |
| 4 | func_00257A50 (tu_00257480; the unit is all C) | study 324 Part E | none |
| 5 | func_00298590 (PartsSugo6, static) | study 330 Part C | head comment |
| 5 | func_00115580, func_001166C0 (tu_00114ED0) | study 332 | D_0039C438 declared `extern const int ... __attribute__((section(".sbss")))` |
| 5 | func_003037D0 (static), func_0030A990 (tu_00300360) | study 328 Part C | head comment |
| 6 | func_0029C020 (PartsSugo6, global; the unit is all C) | study 330 Part D | head comment |
| 6 | func_00231C50, func_00233120 (StatePreBattle, static; the unit is all C) | study 334 Part F | head comment |
| 6 | func_00115C60, func_001169D0, func_00116C10 (tu_00114ED0; the unit is all C) | study 332 Part E | config/units.csv rodata 0x374840-0x374850 (two literals from C); T114Frame's fields u64, T114Frame64 gone, D_0035DF60 typed as T114FrameAd [] |
| 7 | func_0018C9A0, func_0018D8E0 (Field) | study 330 Part E | three includes at the unit's head; head comment |
| 7 | func_002AF950 (tu_002AF810; the unit is all C) | study 324 Part E | func_002AF8E0 and func_002AF920 static |
| 7 | func_0034C1E0 (tu_0034B300; the unit is all C) | study 334 Part G | none |
| 8 | func_003542E0 (SceneLoading, static; the unit is all C) | study 334 Part H | static; head comment |
| 8 | func_00197C10, func_00198C20, func_00199120 (tu_00197AB0) | study 332 Parts E, F | head comment |
| 8 | func_001A1F20 (tu_001A1EB0; the unit is all C) | study 326 Part D | config/units.csv data column 0x3635B0-0x363600 (five tables from C); two includes to the head, the second copy of T1A_RAND / t1a_rnd gone |
| 9 | func_0018D230, func_0018D840 (Field; the unit is all C) | study 330 Part E | head comment |
| 9 | func_002A8F10, func_002A9000, func_002A90F0, func_002A91E0 (static), func_002A9360 (SceneTitle; the unit is all C) | study 328 Part D | the LZ header's size word is u32; head comment |
| 9 | func_00199510 (tu_00197AB0, static; the unit is all C) | study 332 Part F | head comment |
| 10 | func_002CF4C0, func_002D0970, func_002D9EA0 (ScenePreBattle) | study 324 Part F | head comment |
| 10 | func_001909B0, func_00190B60 (tu_00190780; the unit is all C) | study 334 Part I | the inline fld_cell_u8 moved from tu_00236970.c to Field.h (both units use it) |
| 10 | func_0025D030, func_0025ED70 (tu_0025CDA0) | study 330 Part F | func_0025D030 static |
| 10 | func_0031D9C0 (tu_0030BFF0) | study 326 Part E | static; head comment |
| 11 | func_002D1A40 (ScenePreBattle; the unit is all C) | study 324 Part F | head comment |
| 11 | func_00245190 (SeManager, static; the unit is all C) | study 334 Part J | func_002EA130's first parameter u32 in the unit's prototype |
| 11 | func_00156AF0, func_0015EB70 (tu_00151020) | study 326 Part F | none |
| 11 | func_0016ED30 (tu_0016E9E0, static; the unit is all C) | study 334 Part J | head comment |
| 11 | func_0017B170 (tu_0017B170; the unit is all C) | study 332 Part G | head comment |
| 11 | func_00268A00 (tu_00268030; the unit is all C) | study 334 Part I | func_001B04F0's parameters are (.., int alpha, f32 sx, f32 sy, int e, u32 *out) in cmnparts.c, tu_001B5390.c and tu_00268030.c |
| 11 | func_00306150 (tu_00300360) | study 328 Part D | none |
| 12 | func_0019C050, func_0019C3F0 (tu_0019BA20; the unit is all C) | study 332 Parts H, I | func_0019C050's parameter u32 in the unit's prototype |
| 12 | func_001E4730, func_001E7040, func_001E8BE0 (tu_001E2F60) | study 324 Part G | none |
| 12 | func_00301530 (tu_00300360; the unit is all C) | study 328 Part D | head comment |
| 12 | func_003376F0, func_003379F0 (tu_00332E20; the unit is all C) | study 332 Part H | head comment |

`staging/improved/tu_00236970__func_002391A0.c` (97.1%, the same code with more tried forms in its header) went over the parked file.

Made static with group 5 (`tools/static_scan.py`, each tried alone with `--data`): func_00182BE0, func_00188EC0, func_0018B130 (sc_ctrl); func_001A2790, func_001A3FA0,
func_001A4250 (tu_001A1EB0); func_00202100 (tu_001FEBA0); func_00236970, func_00236C40, func_002374F0, func_00238A50 (tu_00236970); func_002AD970 (SceneCharaSel);
func_001C0380 (tu_001BF8E0); func_002DEA60, func_002DF5C0, func_002E18F0, func_002E3720 (StateShop); func_00351000 (tu_0034D1E0).
Must stay global (static breaks a caller): func_001A1EB0 (func_001A4AD0), func_001A27E0 (func_001A4F70, func_001A50E0), func_001A4A30 (func_001A4F70),
func_00238340 (func_002384D0), func_0034F9B0 (func_0034FA70).

Also static: func_0025D030 (tu_0025CDA0), func_0031D9C0 (tu_0030BFF0), func_00245190 (SeManager), func_0016ED30 (tu_0016E9E0), func_0019C3F0 (tu_0019BA20), func_001E4730 (tu_001E2F60).

**Guide.** The idioms of studies 324 (Parts B-F), 326 (A-F), 328 (A-E), 330 (A-F), 332 (A-I) and 334 (A-J) are in `docs/guide/idioms.md` and `index.md`, one line each;
the open entries of batch 165 (byte copy loop) and study 296 (tail of stores before two calls) are marked solved. `docs/parked_triage.md` rebuilt.

**Timing.** The full check takes about 100 s alone and 2.5-5 minutes with the studies running; a group of eight needs three to four tool calls.
About 15 minutes at the start were lost to a command of this session that waited on stdin before the commit script ran (no effect on the tree).

**Waiting for Part B**: 13 files when this part ended (`git ls-files staging/fixes`); func_00315430 (tu_0030BFF0) needs three edits and its two colours from C:
promote it alone, see its header.

**For the next review.** `tools/check_fixes.py` says CLASH when a fix's inline is defined further down in the unit (func_0023B120): moving the unit's copy above the function is enough.

## Part B

**Summary.** Everything the studies had ready went in, in thirteen commits: 50 fix-file functions in seven groups plus func_00315430 alone, and
the five last asm rows as units of their own (8 functions). All 4974 game functions (2,215,120 bytes) are matching C now, 243 C units, sha1 OK; no
`INCLUDE_ASM` line is left in `src/`, no parked file in `nonmatching/`, nothing waits in `staging/`.


| group | functions | from | edits outside the functions |
| --- | --- | --- | --- |
| 1 | func_001F1960 (MovieTelop; the unit is all C) | study 334 Part J | head comment |
| 1 | func_001941E0 (Stage) | study 330 Part G | head comment |
| 1 | func_0021F9B0 (StgAmbient; the unit is all C) | study 326 Part H | head comment |
| 1 | func_001FCB90 (StgTexture; the unit is all C) | study 334 Part K | head comment |
| 1 | func_00102BA0, func_00102FF0 (tu_00102A50, static; the unit is all C) | study 332 Part I | func_00102FF0 returns u32 in the unit's prototype |
| 1 | func_001038F0 (tu_00103060; the unit is all C) | study 326 Part H | the inlines t103_mode / t103_analog (by index) gone, no user left |
| 1 | func_001BF3A0 (tu_001B5390; the unit is all C) | study 334 Part K | head comment |

Made static (`tools/static_scan.py`, each tried alone with `--data`): func_001F1960 (MovieTelop), func_001941E0 (Stage), func_001BF3A0 (tu_001B5390),
func_001FBB50, func_001FBE10, func_001FE170 (StgTexture).

| group | functions | from | edits outside the functions |
| --- | --- | --- | --- |
| 2 | func_00191570, func_001957B0 (Stage, static; the unit is all C) | study 330 Part H | the unit's fabsf_ee is `__volatile__`, no second inline; head comment |
| 2 | func_001E3290, func_001E3580, func_001E4150, func_001E4370, func_001E5D60, func_001E9A80 (tu_001E2F60; the unit is all C) | study 324 Parts G, H | head comment |

Made static with group 2: func_001E3290, func_001E39D0, func_001E4150, func_001E4370, func_001E44D0, func_001E7040, func_001E73A0 (tu_001E2F60).

**Whole unit tu_0028AFD0** (study 336 Parts A, B; alone in its commit): func_0028AFD0 (0x1240) and func_0028C210 (0xA50), both global; row
`tu_0028AFD0,c,0x28AFD0-0x28CC60,,,`, no data from C. New `include/tu_0028AFD0.h` with the two prototypes (three local copies gone).

| group | functions | from | edits outside the functions |
| --- | --- | --- | --- |
| 3 | func_001DBC10 (tu_001DB650; the unit is all C) | study 332 Part I | none |
| 3 | func_0020B750, func_0020F690, func_00210120 (tu_0020A1F0, static; the unit is all C) | study 328 Parts F, G | head comment |
| 3 | func_00210B60 (static), func_00210E40, func_00211A80 (tu_00210B60; the unit is all C) | study 328 Parts E, F | eleven GS words declared as arrays, func_00210CD0 static |
| 3 | func_0023C070 (tu_0023BAE0; the unit is all C) | study 326 Part G | none |

func_001DBBF0 (tu_001DB650) must stay global (static breaks a caller).

| group | functions | from | edits outside the functions |
| --- | --- | --- | --- |
| 4 | func_0025FFA0 (tu_0025CDA0; the unit is all C) | study 330 Part F | stale comments |
| 4 | func_002C4DA0, func_002C7B50 (tu_002C2160; the unit is all C) | study 330 Part G | stale comments, one in StatePostBattle.c |
| 4 | func_0021DBE0 (tu_0021DBE0), func_00329370 (tu_00327170); both units are all C | study 326 Part I | stale comments |
| 4 | func_001AF1F0 (cmnparts), func_001D5740 (tu_001D5740); both units are all C | study 332 Part J | head comments; func_00104640's prototype stays local (its unit types the first parameter T104Up *, the callers void *) |
| 4 | func_0033B6D0 (tu_0033B5C0; the unit is all C) | study 334 Part L | none |

func_002C2AA0, func_002C4DA0 (tu_002C2160), func_001B0150 (cmnparts) and ten functions of tu_00327170 (all but its seven used outside) are static now;
func_002C3AD0 and func_001B2820 must stay global (static breaks a caller).

| group | functions | from | edits outside the functions |
| --- | --- | --- | --- |
| 5 | func_002B9B40 (ObjAction, static; the unit is all C) | study 326 Part I | head comment |
| 5 | func_002B5960 (SceneStageSel, static; the unit is all C) | study 332 Part J | head comment |
| 5 | func_0022BEA0 (StatePostBattle, static; the unit is all C), func_00168AD0 (tu_00167600; the unit is all C) | study 324 Part I | head comments |
| 5 | func_001C6870, func_001CB770 (effect, static) | study 330 | stale comments |
| 5 | func_00114840 (tu_001145F0; the unit is all C) | study 330 | none |
| 5 | func_00150080 (tu_0014FF00; the unit is all C) | study 334 Part M | D_0047C0D0 is `extern const QVec` |

| group | functions | from | edits outside the functions |
| --- | --- | --- | --- |
| 6 | func_0014F880 (tu_00147B30; the unit is all C) | study 330 Part J | the new inline t147_ref in t147_head (the header's `sed`) |
| 6 | func_00247FA0 (tu_00245B90, static), func_0024DB00 (tu_0024DAA0); both units are all C | study 330 Parts I, J | head comment |
| 6 | func_001ADFD0 (tu_001AD1A0, static; the unit is all C) | study 328 Part G | head comment |
| 6 | func_001F4A20 (tu_001F2180), func_00343290 (tu_00342260); both units are all C | study 334 Parts L, M | head comment |
| 6 | func_0028ADB0 (tu_00289F90), func_002DD150 (tu_002DC670); both units are all C | study 326 Part J | none |

| group | functions | from | edits outside the functions |
| --- | --- | --- | --- |
| 7 | func_003205E0 (saveload; the unit is all C) | study 328 Part H | font.h and two string externs at the unit's head; head comment |
| 7 | func_002391A0 (tu_00236970; the unit is all C) | study 336 Part E | none (`#pragma opt_dead_assignments off` around it) |

`tools/static_scan.py` lists six functions of tu_00147B30 (func_00147FB0, func_00148000, func_00148080, func_00148830, func_001488B0, func_0014DDB0)
as candidates: static breaks a caller for each of them, they stay global.

**func_00315430** (tu_0030BFF0; the unit is all C), study 326 Part E, alone in its commit: D_0039C298 `extern [];` at the head, the two colours
D_0039C298 / D_0039C29C defined behind the function, config/units.csv sdata 0x39C290-0x39C2A0.

**Whole unit tu_0024A750** (study 334 Part L, study 336 Part C; alone in its commit): func_0024A750 (0x390, static) and func_0024AAE0 (0x1490, global);
row `tu_0024A750,c,0x24A750-0x24BF70,,,`, no data from C.

**Whole unit tu_00217F50** (study 336 Part D; alone in its commit): func_00217F50 (0x270) and func_002181C0 (0x390), both global; row
`tu_00217F50,c,0x217F50-0x218550,,,`, no data from C. func_00342260's prototype moved to `include/tu_00342260.h` (it includes types.h now).

**Whole unit tu_00353EC0** (study 332 Part J; alone in its commit): func_00353EC0 (0x340, global); row
`tu_00353EC0,c,0x353EC0-0x354200,0x39B5C0-0x39B5E0,,` (the jump table from C).

**Whole unit tu_0033A640** (study 328 Part H; alone in its commit): func_0033A640 (0x480, global); row `tu_0033A640,c,0x33A640-0x33AAC0,,,`, no data
from C. It is the last function: no `INCLUDE_ASM` line of a game function is left in `src/`.

**Guide.** 47 idioms of studies 324 (G-I), 326 (G-J), 328 (F-H), 330 (G-J), 332 (I, J), 334 (K-M) and 336 (A, C-E) in `docs/guide/idioms.md` / `index.md`;
three open classes of guide section 8 have a fix named now; `docs/parked_triage.md` rebuilt (empty). Stale "(asm, parked)" marks removed from
17 files of `src/` and `include/`.

**Timing.** The full check: 144 s with the studies running, about 80 s once they had ended.

**For the next review.**
- `func_002391A0` (tu_00236970) matches with a dead test and `#pragma opt_dead_assignments off`: right bytes, doubtful source (study 336 Part E).
- About a hundred comments in `src/` / `include/` still say "asm" of functions that are C now (`grep -nE '\(asm\)|, asm|still asm'`); some are right (libgcc
  and SDK functions, asm data), so they need a look each. `tools/tidy_comments.py` knows only the form on a declaration.
- `func_00104640` has a local prototype in cmnparts.c and tu_00143B80.c (`void *`; its unit has `T104Up *`): a candidate for tu_00104290.h.
- Study 336 names one packet inline under three names (`pk_w2` in effect.c, `t34a_w2`, `t217_w2`).
- Parts C-Z of item 313 have nothing to do.
