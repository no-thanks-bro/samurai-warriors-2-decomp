# Batch 295 (real build): fresh functions, one a part

## Part A

### Summary

func_0026F750 (tu_002691D0, 0xCD0, 818 insns; a player's KO counter on the two-player screen,
each frame) written from the asm: **MATCH** in 6 compile runs. Global (tu_001FEBA0's
func_00204790 calls it). tu_002691D0: 16 of 25 functions C now. Functions tried 1, matched 1.
The macro `T26A_TO` (a texture coordinate) and the prototype of func_001A7980 are in the unit now.
The files waiting in `staging/fixes/` were left alone (Part D).

| run | what | score |
| --- | --- | --- |
| 1 | draft in the form of the parked sibling's file (func_0026EBA0), 16 versions | 40.3% |
| 2 | the offsets `(int)(12.0f * f * f)` ... written out instead of int locals | 79.8% |
| 3 | the head's order (r, b, off) and the declarations j, a, c | 85.7% |
| 4 | last block: u, f, w first, the strip pointer last (24 orders) | 98.3% |
| 5 | the digit block's order d, u, w, x, e (24 orders) | 99.9% |
| 6 | the UV word of v[1] in the first arm, high half first | MATCH |

### What was wrong in the item

The named twin func_001AEAF0 (0.28) has nothing in common with it. The real model is the parked
one-player sibling func_0026EBA0 in the same unit: same branches, other constants, no y offset.

### Leads

- **func_0026EBA0 (parked, 46.4%)**: not touched (parked, and not in the item). Its parked file has
  the int locals `y`, `g`, `col` and the statement orders that held this function at 40%. Write it as
  a copy of func_0026F750 with its own constants (x = 432 - j * 27, y fixed at 0x174 / 320, width
  0x24, height 0x31, 24.0f / 16.0f / 4.0f, func_0026B840). Likely a cheap match.
- func_00276CA0 / func_00277330 / func_00277A00 (87.1% / 85.0% / 48.8%, unchanged): look for int
  locals that hold a float conversion there too; not checked.
- `tools/static_scan.py` lists func_0026A520 as a static candidate (only func_0026B060 calls it);
  not tried, no part of the item.

### New idioms (in the guide)

Four: float -> int offsets written out in each coordinate; two `blez` guards before one loop; the
record pointer as the last statement before its stores; one UV word with its halves swapped.

### For the next review

- func_0026EBA0 is worth a part of its own now that its sibling matches.
- `tools/card.py` lists only matched functions as twins; a parked sibling with the same branches
  (here the model) does not show up. A line "nearest parked in the unit" would have named it.

## Part B

### Summary

func_001D37B0 (tu_001D34B0, 0x1850, 1556 insns; the damage of a hit) written from the asm: **MATCH**, in two
sessions (the first ended at 96.6%). Functions added 1 (0x1850 bytes), parked 0. The unit's view types got the
fields it needs (T1D3Mot f28; T1D3E f08 / f0C / f68 / fB1); func_001D34B0 stays parked at 95.1%.

| step | what | score |
| --- | --- | --- |
| 1 | first draft; the life code (three copies in the asm) as one inline taking the damage by pointer | 74.9% |
| 2 | `opt_rebuildconditionals off`; int side passed as (u8)side; declarations kill, dmg, out, e, t | 89.7% |
| 3 | the index's flags read through the Obj4F5940 view (a reload), the record as an array element | 91.8% |
| 4 | `v -= *dmg`, `*dmg -= 1`; u8 n; the kind compare through a u8 local | 95.8% |
| 5 | the unused result as a value (`(void)`), kill = 0 first, the product in an inline | 96.6% |
| 6 | the pragma dropped again; the 0 / 1 selects through the enum T1D3Bool with `?:` | 97.0% |
| 7 | the clamp of the life as two inlines (one `?:`, one early return with the raw s16) | MATCH |

Far more compile runs than the part's ten: about 15 variants files in the second session, each one compile step.

### What decided it

The residue looked like one register cycle, but came from the pragma of step 2: with it a select's value is an
early IRO variable (coloured last), without it a late backend temp (coloured first). `regwhatif.py --keep`,
`codegen_entry`, shows it (`dmove r125` against `dmove r487`). The pragma had only been needed for the clamp,
whose MIN arms sign-extend twice; no other function in the asm has that clamp shape (searched by mnemonics).

Honest limit: the clamp's spelling (t1d3_min with a third, raw s16 parameter and a `(u32)` cast) was found by
search. It gives the original's code, but the original source probably looked different.

### What was wrong in the item

The named twin func_002561A0 (0.28) was no model; its im_set82 (the clamp) was of use. The closest models were
func_0029D860 (tu_0029D080.c, the MIN(f0 / 4, 50) chain with a stored compare) and func_00188340 (sc_ctrl.c, the
capped counter).

### New idioms (in the guide)

Seven: `v -= *dmg` through an s16 pointer; u8 for a `sw` spill; a reload through another view; `(void)` for the
unfilled slot after an unused inline; a product's operand order through an inline; the enum `?:` select instead of
the rebuild pragma; the clamp of step 7.

### For the next review

- The callers' prototypes return void (tu_00151020.c) / int (tu_00167600.c); the function returns an s16
  (`daddu v0, s1`, no extension). The prototypes were left as they are (both callers match with them).
- func_001D34B0 (parked, 95.1%) has the same clamp: t1d3_life (now in the unit) and the `v -=` form were not
  tried there. A cheap retry.
- Parked functions whose file uses `opt_rebuildconditionals off` and is left with a register cycle may have the same
  cause: a retry without the pragma and with enum selects.

## Part C

### Summary

func_0019F230 (tu_0019E2E0, 0x1150) MATCH, +1 function, 4432 bytes. It is the level-up: eight stats grow by a
curve, a random part and a luck part; at level 0x31 they take their limits; with f the level's items are given. Two
sessions: the first wrote it from the asm (98.6%), the second closed the three spots left. The function stays global
(tu_0027C110 and tu_00329680 call it). `config/units.csv`: `.data` 0x3632A0-0x363320 and `.sdata`
0x39BFA8-0x39BFE8 for the unit (the rate / percentage templates of the eight blocks), all `data OK`.

| step | score |
| --- | --- |
| first draft from the asm | 10.2% |
| the switch-off test before the draw, u64 locals for the limit, the early return in t19e_step | 52% |
| the tail through h (a2) instead of g | 79.8% |
| raw `D_00378680 + ...` addressing in the level 0x31 arm | 88.7% |
| every access through `T19E_GS->chr[c]`, h set after the first block's tables | 94.6% |
| the row index not folded | 95.8% |
| declaration order got, row, t, g | 98.6% |
| `n |= ...; *b = n;` in t19e_give (the `daddiu 1`) | 98.6%, 21 rows |
| the item byte read once, lv / block 0 / the 0x31 loop through GameChara, the rest through T19E_GS | 99.3% |
| block 0's sum read through h | 99.6% |
| the mode word as `D_004DEAB0.f4310`, not `D_004E2DC0[0]` | MATCH |

How the second spot was found: `tools/regwhatif.py --keep` on the good and the bad version, the PCode stages compared
after renaming the registers. The only difference was which temporary the late store used (the first record address or
the one of block 1), so the question was the view, not the store's spelling.

What did not matter for the head (all the same 8 rows): the place of the row statement, about 30 forms of the
condition, about 20 forms of the row's address.

### What was wrong in the item

The twin it names, func_0017C2F0, scores 0.24 and is no model. The function was written from the asm.
Budget: far more compile runs than ten (sweeps of up to 200 versions in one compile group).

### New idioms (in the guide)

Four entries from the first session, three from the second, at the end of docs/guide/idioms.md, one index line each.

### What remains in the unit

func_001A0B20 (the officer's level-up, the same shape: take func_0019F230's inlines and its two views first),
func_0019E7D0, func_001A0380 and func_001A0580 (the last one calls func_0019F230).

### For the next review

- Other parked functions that read `D_004E2DC0[0]` (or another symbol inside D_004DEAB0) and miss by a load order may
  match with the member view; worth one cheap sweep.

## Part D

### Summary

Apply part: study 304 Part D's and study 306's four fix files are in `src/`, all MATCH; +4 functions, 15440
bytes (0xE70 + 0x1780 + 0xAA0 + 0xBE0). `staging/fixes/` and `staging/improved/` are empty now.

```
tools/dk.sh python3 tools/check_fixes.py --apply
MATCH  tu_0025CDA0__func_0025F040.c 921/921     MATCH  tu_00260250__func_00265BD0.c 1504/1504
MATCH  tu_0027C110__func_0027C110.c 677/677     MATCH  tu_0027C110__func_0027EBA0.c 759/759
unit tu_0025CDA0: 19/19 MATCH    unit tu_00260250: 13/13 MATCH    unit tu_0027C110: 87/87 MATCH    (data OK)
```

| address | size | unit | edits outside the function | linkage |
| --- | --- | --- | --- | --- |
| 0x25F040 | 0xE70 | tu_0025CDA0 | `extern const u8 D_00378000[];`, `.rodata` 0x38BBE0-0x38BC40 | global |
| 0x265BD0 | 0x1780 | tu_00260250 | none | global |
| 0x27C110 | 0xAA0 | tu_0027C110 | `.data` 0x36C9B0-0x36C9F0 | global |
| 0x27EBA0 | 0xBE0 | tu_0027C110 | none | static |

### Clean-up (the units still all MATCH after it)

- src/tu_00260250.c: T260Reg stands above T260Part, whose padBB0 / padC20 are its members fBB0 / fC20 now (no
  cast); T260_CLR uses T260_HIDE.
- src/tu_0027C110.c: func_0027EBA0 and func_00283830 static (`tools/static_scan.py` listed both; the only caller of
  each is C in the unit). The fix file's "stays global" was not needed. The unit's head names the new `.data` range.
- The two comments that `--apply` drops below a fix file's header (T27Ps, T27Walk) and T260Reg's were put back by hand.
- Stale "asm" comments at the prototypes in src/tu_001FEBA0.c and src/tu_00329680.c.
- `tools/check_parked.sh`: 204 OK, 0 BROKEN (MATCH 2 = the two old standalone Stage files). No clash over T27E.

### Idioms

Fourteen entries at the end of docs/guide/idioms.md with one index line each (study 304 Part D: 3; study 306 Part A:
1, Part B: 4, Part C: 6). The two older comma-condition entries are marked solved.

### What remains

tu_0025CDA0: func_0025D030, func_0025D480, func_0025ED70, func_0025FFA0 (all parked). tu_00260250: func_00262770,
func_00264A70, func_00267350 (parked). tu_0027C110: func_0027DF30 and func_0027CBB0 have named leads in
`docs/notes/batch306.md`.

### For the next review

- `tools/check_fixes.py --apply` still drops the comment below the header (second apply part, batch 293 Part E before; three of four files):
  worth a small fix in the tool.
- Not done, from `docs/notes/batch306.md`: a `--passes` option of `tools/regwhatif.py` (the colouring trace).

## Part E

### Summary

func_0026EBA0 (tu_002691D0, 0xBB0, 746 insns; a player's KO counter on the one-player screen, each frame)
**MATCH** in 2 compile runs; +1 function, 2992 bytes. Written again as a copy of func_0026F750 (Part A) with its own
constants, as the item says; the parked file (46.4%) is deleted. The function stays global (tu_001FEBA0's
func_00204790 calls it). tu_002691D0: 17 of 25 functions C now. No data of its own.

| run | what | score |
| --- | --- | --- |
| 1 | func_0026F750's text, a script put in the constants and took out the y offset; 120 orders of the digit block | 99.6% (the sibling's own order) |
| 2 | 48 versions: the last block's four statements in every order, the two head statements in both | MATCH |

### Against the sibling

- The y positions are literals here (0x174 / 0x1A5 / 0x150 / 0x1D2, already scaled); only the rolling parts go through
  T26A_SY, with 320 as the base.
- The last block's order is u, w, f, s (func_0026F750: u, f, w, s). u, w, s, f gives the same code.
- The swapped UV word of v[1] in the first arm is the same in both functions.

### New idiom (in the guide)

One: hoisted constants of a loop come in the order of the statements that use them.

### What remains in the unit

Asm: func_002696A0, func_0026B840, func_0026D1D0, func_00270C00, func_00273AA0 and the parked func_00276CA0 (87.1%), func_00277330 (85.0%),
func_00277A00 (48.8%). The lead of Part A for the three parked ones still stands: look for int locals that hold a
float conversion. func_0026A520 is still a static candidate, not tried.

### For the next review

- A parked function whose sibling has matched since is a cheap retry: this one went from 46.4% to MATCH in two runs. A
  search of the parked list for functions with a matched sibling that is newer than the parked file may find more.
