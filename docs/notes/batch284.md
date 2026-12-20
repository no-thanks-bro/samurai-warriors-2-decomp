# Batch 284 - study: two stores the original keeps in source order (harness-only)

## Summary

- **The lead held.** The kept-back money D_005C1228 is the board block D_005BE140 + 0x30E8.
  Read and written as a byte offset of the board block, `*(u16 *)(D_005BE140 + 0x30E8)`
  (macro `T337_KEPT`), it may alias the money store into the block. MWCC then keeps the two
  stores in source order, and the `b; sw` of the original comes out.
- **staging/tu_00337D30.c: 4 of 4 functions match** (`--data`: 4/4 MATCH, the three jump
  tables and the .data table OK, layout OK). func_00338910 (0x9F0) and func_00339300 (0x910)
  went from 99.5% to MATCH and replace their placeholders. Their parked files are deleted
  (`staging/nonmatching/tu_00337D30/` is gone).
- **Scan (step 2): two more members, both match** - func_00288DB0 and func_00288F40
  (tu_00288D20, 0x190 each, 99.0% -> MATCH). The board size D_005C127F is D_005BE140 + 0x313F.
  It is read through the board block, and its `lui` stays after the price's `sh`. They are
  in `src/`, so the result is two fix files plus one edit of `src/tu_00288D20.c`. The real-build
  lane applies them (see "Fix files").
- A third candidate, func_001A4F70 (tu_001A1EB0), went from 97.8% to 98.9% with the form; the
  residue left is a different class (see the scan).
- Bytes: 0x1300 in the staging file, 0x320 in fix files.

## Per function

| function | size | runs | result | what made it match |
|---|---|---|---|---|
| func_00338910 | 0x9F0 | 2 (27 + 3 versions) | MATCH | `D_005C1228[0]` -> `*(u16 *)(D_005BE140 + 0x30E8)` everywhere in the function. With only that change, the money lvalue can stay `T337_GAME->pl[j].money` |
| func_00339300 | 0x910 | 1 (3 versions) | MATCH | the same macro, nothing else changed |
| func_00288DB0 | 0x190 | 1 (4 versions) | MATCH | t28d_home's `D_005C127A.size` -> `((T28DTurn *)(D_005BE140 + 0x313A))->size`. `D_005BE140[0x313F]` and `*(D_005BE140 + 0x313F)` match too |
| func_00288F40 | 0x190 | 1 (4 versions) | MATCH | the same (shared inline) |
| func_001A4F70 | 0x170 | 1 (8 versions) | 98.9% (was 97.8%) | D_004E2FB0 (or D_004E2FAC) as `*(int *)((u8 *)&D_004DEAB0 + 0x4500)` (`0x44FC`). Not a match; see the scan |

The forms tried in func_00338910's 27-version run (K = the kept money, MR / MS = the money
read / store):
- K `D_005C1228[0]`: 99.5% whatever the money form.
- K as a struct member of a view (`T337GameK`, D_005BE140 with `u16 kept` at 0x30E8): 92.8%.
  The block's base address stays in a register, so the `lui` of the kept money is gone. This
  is batch 280's 91.8% attempt.
- K as a byte offset: MATCH with the money as `T337_GAME->pl[j].money` or through the K view.
  A money lvalue through integer arithmetic (`*(int *)((u32)D_005BE140 + 0x2E48 + j * 0x30)`)
  breaks the address CSE (94-98.7%).

## The rule (guide §6 line for the next real-build item to copy)

- *A store (or load) of a separate label inside a big block keeps source order after a store
  into the block* (ours `b J; nop` where the original has `b J+4; sw`, or the label's `lui`
  scheduled before the block store): read and write the label **as a byte offset of the
  block's own symbol**, e.g. `*(u16 *)(D_005BE140 + 0x30E8)` for D_005C1228, or
  `((T28DTurn *)(D_005BE140 + 0x313A))->size` for D_005C127F. The two accesses are then one
  object and may alias, so MWCC keeps their order. A struct member of a view of the block
  (`((View *)D_005BE140)->kept`) does not work: the block's base is kept in a register
  (92.8%). Fixed func_00338910 / func_00339300 (99.5%) and func_00288DB0 / func_00288F40
  (99.0%) (batch 284). This is "Rule 2" (idioms.md 1664-1669) for stores as well as loads.
- Symptom for the index: `[code] ours has more: nop; ours lacks: sw` at a join, or `[order]
  (sh / ours lui)`, when the late access is to a label that lies inside a block the function
  has just stored into.

## Fix files and their checks (study mode: checked here, not by the commit script)

Each fix file is a variants file (`//== fix`, a header comment first). Each one is the parked
best, unchanged, so it matches only **after** this one edit of `src/tu_00288D20.c`
(`scratch_b284/edit288.py` does it; by hand it is):

```c
} T28DTurn;
/* read through the board block (D_005BE140 + 0x313A), not as its own symbol D_005C127A:
   then the price store into the block may alias the size byte, and the size's lui stays
   after the `sh` as in the original (batch 284; as D_005C127A.size: 99.0%) */
#define T28D_TURN ((T28DTurn *)(D_005BE140 + 0x313A))
```

This replaces `extern T28DTurn D_005C127A;`. In `t28d_home`, `if (D_005C127A.size == 1) {`
becomes `if (T28D_TURN->size == 1) {`. D_005C127A has no other user in the unit, and
func_00288D20 does not use t28d_home.

The checks ran on a scratch copy of `src/tu_00288D20.c` with that edit and the live
`include/`:

| fix file | command (`tools/dk.sh python3 tools/mwcc_try.py ...`) | result | `--data` on the unit copy |
|---|---|---|---|
| `staging/fixes/tu_00288D20__func_00288DB0.c` | `src/tu_00288D20.c --variants staging/fixes/tu_00288D20__func_00288DB0.c` (after the edit) | `fix MATCH 0 bad comp 99 100.0%` | 3/3 functions MATCH (both fix files applied with `tools/apply_variant.py ... fix`) |
| `staging/fixes/tu_00288D20__func_00288F40.c` | `src/tu_00288D20.c --variants staging/fixes/tu_00288D20__func_00288F40.c` (after the edit) | `fix MATCH 0 bad comp 99 100.0%` | (same copy) |

To apply (real-build lane):
1. Make the edit above.
2. Run `tools/apply_variant.py src/tu_00288D20.c staging/fixes/tu_00288D20__func_00288DB0.c fix`
   and the same for func_00288F40.
3. Remove the two `NON-MATCHING` placeholder comments.
4. Run `--data`.
5. Delete `nonmatching/tu_00288D20/` (both files) and the two fix files.

The unit's file-head comment may mention D_005C127A; update it.

## Staging check

- `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00337D30.c --data` (live `include/`):
  4/4 match.
  - func_00337D30: 101 insns.
  - func_00337ED0: 654 insns.
  - func_00338910: 635 insns.
  - func_00339300: 577 insns.
  - Data: `@143` .data 0x14 @ 0x36E7C0, `@335` / `@590` / `@839` .rodata @ 0x399400 / 0x399420 /
    0x399450, `layout .rodata OK 3 items`.
  - No `LABELS:` line.
- `tools/rodata_range.py --staging staging/tu_00337D30.c`: `rodata 0x399400-0x399470`. All
  three jump tables are used by C functions now.

## Promotion list: staging/tu_00337D30.c (an update of batch 280's, for item 269)

- units.csv row as batch 280 wrote it: `tu_00337D30,c,0x337D30-0x339C10,0x399400-0x399470,0x36E7C0-0x36E7E0,`.
  It goes after tu_00332E20 and before tu_00339C10.
- **The .rodata column is now 0x399400-0x399470 - all three jump tables come from C.**
  Batch 280's "0x399400-0x399420 until func_00338910 / func_00339300 are C" no longer
  applies. 0x399470 is tu_0033AAC0's jtbl_00399470.
- 4 functions, all C. There are no parked files left (`staging/nonmatching/tu_00337D30/` is
  deleted), so the promotion has nothing to move.
- D_005C1228 is no longer named in C. The unit reaches it as `D_005BE140 + 0x30E8`
  (`T337_KEPT`; the relocations are `%hi/%lo(D_005BE140 + 0x30E8)`). The asm used it only in
  these two functions. Nothing needs a `config/symbol_addrs.txt` line.
- Linkage and prototypes: unchanged from batch 280 (func_00337ED0 / 0x338910 / 0x339300 are
  global, called by tu_00329680.c).
- A plain file for a promotion group (no data from C beyond its own row, no fallback).

## Unit boundary

Unchanged from batch 280 ("Unit boundary: tu_00337D30"). This study touched no row.

## Scan: further members (step 2)

Sources:
- `docs/parked_triage.md`: `[code] ... has more: nop; lacks: s?` and `[order] ... (s? / ours lui)`.
- The headers of the parked files: `b; sw`, store first, one store early, and similar.

| function | unit | score | the miss | same mechanism? |
|---|---|---|---|---|
| func_00338910 | tu_00337D30 (staging) | 99.5% | `b; nop` / `b; sw` at the clamp join | yes - MATCH |
| func_00339300 | tu_00337D30 (staging) | 99.5% | the same | yes - MATCH |
| func_00288DB0 | tu_00288D20 | 99.0% | `lui` of the board size before the price `sh` | yes - MATCH (fix file) |
| func_00288F40 | tu_00288D20 | 99.0% | the same | yes - MATCH (fix file) |
| func_001A4F70 | tu_001A1EB0 | 97.8% | `lui %hi(D_004E2FB0)` one store early | partly. FB0 (or FAC) as a GameState byte offset gives 98.9% (2 bad). The `sw FB0` now comes one `lui` early: the original pairs two `lui`s and then two stores, strictly |
| func_001A4E30 | tu_001A1EB0 | 90.4% | every store with its own `lui`, in source order; ours pairs two | probably the pairing class of func_001A4F70; not tried |
| func_00354B20 | SceneLoading | 94.1% | constant stores in switch cases (`sw / ours lui`) | probably not (lui of constants inside cases); not tried |
| func_0025D480 | tu_0025CDA0 | 88.3% | registers swapped (the header says registers only) | no |
| func_001EB700 | StateConfig | 98.6% | two volatile stores' `lui` registers | no (register numbering, batch 288 ruled out order forms) |
| func_00298390 | PartsSugo6 | 95.2% | lui / constant scheduling of six stores | no (lui pairing) |

The func_001A4F70 form, for its parked file's header (`nonmatching/` is the real-build lane's,
so it was not edited here):
- `#define`/inline the word D_004E2FB0 as `(*(int *)((u8 *)&D_004DEAB0 + 0x4500))`. With
  D_004E2FAC as `+ 0x44FC` the result is the same: 98.9%.
- The two misses left: the original has `lui a0; lui v1; sw FB0; sh FD4`, ours has
  `lui a0; sw FB0; lui v1; sh FD4`.
- The variants are in `scratch_b284/t4f70.c` (not committed). Rebuild them with this rule.

## Scripts written (in `scratch_b284/`, git-ignored; described here)

- `apply.py` puts the parked best versions into the staging file in place of their
  placeholders, with `D_005C1228[0]` -> `T337_KEPT`.
- `mk288.py NAME OUT` writes a variants file of func_00288DB0 / 0x288F40 with four spellings
  of the board-size read. Each version carries its own renamed inline.
- `edit288.py UNIT.c` makes the one-line edit of `src/tu_00288D20.c` (the text is above).
- `mkfix288.py` writes the two fix files.

## What remains

- tu_00337D30: nothing. The file is complete and ready for item 269's promotion.
- tu_00288D20: the two fix files and the edit. After them the unit is complete (3/3).

## For the next review

- Item 269: the .rodata column is the full 0x399400-0x399470 now, and there are no parked
  files to move.
- The two tu_00288D20 fix files need a real-build apply step (standing line 3 of that lane).
  This is the one-line edit plus two `apply_variant.py` runs.
- The rule above is a guide §6 line plus an index line for the symptom (`[code] nop / lacks
  sw` at a join; `[order] (sh / ours lui)`), next to "Rule 2" in the "load the original
  schedules above a store" row.
- The func_001A4F70 / func_001A4E30 lui-pairing tail (the GameState word stores at the end of
  the battle resets) could be a small study of its own. The byte-offset form is one step of it.
