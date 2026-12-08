# Batch 139 (real build): the pragma / const sweep applied, tu_0027C110's group A merged

Queue item 139.

## Summary

- **Step 1 (batch 138's fix files)**: the 6 MATCH fix files are in the build - StgTexture
  0x1FE330 (0x1F0), effect 0x1CF3D0 (0x110), tu_001F6F20 0x1F6F20 (0x190), tu_00300360
  0x30AFA0 (0x110), SceneCharaSel 0x2AF680 (0x190), Field 0x18E410 (0x1B0): **6 functions,
  0x8E0 bytes**. Each check was re-run first and gave the fix file's result. The 11 NOT A MATCH
  fix files became their parked files' best (scores below). `staging/fixes/` is empty and gone;
  the six parked files of the matched functions are deleted.
- **Step 2 (merge)**: `staging/tu_0027C110.c` (batch 140) is `src/tu_0027C110.c`: **71 new C
  functions** (72 of 97 with func_00287BF0, rewritten on the flag struct). sha1 OK at the first
  build; `staging/tu_0027C110.c` deleted. No boundary finding, nothing parked.
- Guide §6: the sweep's rule ("The pragma sweep and `const` tables") and batch 140's idioms
  ("tu_0027C110 group A"); the headers table's Stage.h row.

## Step 1: the fix files

Re-run of each check command (from the fix file's header) against today's tree, then applied:

| function | bytes | result | applied as |
|---|---|---|---|
| StgTexture 0x1FE330 | 0x1F0 | MATCH | `#pragma opt_dead_assignments off`; `st_min` (min.s inline) into the unit; `func_001946E0` moved to Stage.h |
| effect 0x1CF3D0 | 0x110 | MATCH | `#pragma opt_rebuildconditionals off` |
| tu_001F6F20 0x1F6F20 | 0x190 | MATCH | `#pragma opt_optimizecontrolflow off` |
| tu_00300360 0x30AFA0 | 0x110 | MATCH | `#pragma opt_rebuildconditionals off` |
| SceneCharaSel 0x2AF680 | 0x190 | MATCH | `#pragma opt_arithtransformation off` + `(int)a` in the func_002ABF20 call |
| Field 0x18E410 | 0x1B0 | MATCH | no pragma: `extern const u16 D_003775D0[]` (was plain, also read by func_0018DE30, still MATCH) and `extern const int D_0037C440[]` in src/Field.c |

Each pragma'd function has a comment line above it: matched with an optimizer pragma (batch
138 sweep), what goes wrong without it, and that the pragma may stand for a source spelling
nobody found. `apply_variant.py` copies the fix file's whole header comment into the unit - it
was replaced by that short comment by hand.

Shared declarations: **Stage.h got `void func_001946E0(u8 *out, int x, int z)`** (Stage.c
defines it, StgTexture.c 0x1FE330 is the second C user; the guide's rule). No `const` went into
a shared header (D_003775D0 / D_0037C440 are declared only in Field.c). `tools/harness_all.py`:
74 units, 0 bad. `tools/check_parked.sh`: 118 files, all OK, none broken (2 MATCH = Stage
0x195130 / 0x1954B0, the known standalone pair).

NOT A MATCH (the `fix` version is now the parked file's `//== best`; the version before it is
kept as `//== nopragma`; standalone / fragment files got the two pragma lines around the
function; each header has a line with the new best). check_parked after the change:

| parked file | before | now | pragma |
|---|---|---|---|
| Field 0x18D8E0 (standalone) | 96.6 | 99.3 | opt_treetransformation off |
| ScenePreBattle 0x2D0970 | 89.1 | 98.2 | opt_dead_assignments off + opt_pulloutconstants off |
| tu_0020ABD0 0x20F690 | 94.2 | 97.1 | opt_propagation off |
| tu_001E2F60 0x1E4370 | 70.8 | 79.8 | opt_treetransformation off |
| ScenePreBattle 0x2CF4C0 | 66.8 | 78.0 | opt_lifetimes off |
| MiniMap 0x218550 | 60.9 | 73.9 | opt_propagation off |
| StatePostBattle 0x22BD20 | 64.8 | 70.4 | opt_rebuildconditionals off |
| effect 0x1CB770 (fragment) | 58.2 | 61.8 | opt_lifetimes off |
| DistantView 0x23B820 (standalone) | 17.1 | 52.8 | opt_movepostops off |
| DistantView 0x23B120 (standalone) | 42.6 | 47.9 | opt_movepostops off |
| PartsSugo6 0x29A6F0 | 34.6 | 39.7 | opt_propagation off |

The first line of five headers said "best N%" with the old score (check_parked reads the first
"best N%" as its header hint); it now says "then N%".

## Step 2: the merge of tu_0027C110's group A

The promotion list of `docs/notes/batch140.md` as written:
1. src's func_00287BF0 back to its `INCLUDE_ASM` line and its `Bits_5c1280` / `D_005C1280`
   lines removed (promote.py refuses a src with `//@` tags), so src was configure's skeleton;
2. `config/units.csv`: `tu_0027C110,c,0x27C110-0x2889A0,0x38C3A0-0x38C3D0,,` (only
   jtbl_0038C3A0 of func_00285EF0; not rodata_range.py's longer first line, which runs over the
   externs D_0038C430 / D_0038C980);
3. `tools/promote.py tu_0027C110` (97 functions, 72 C, 25 INCLUDE_ASM, order identical),
   configure, `mwcc_try.py --data`: 72/72 MATCH, the jump table `data OK`; `ninja`: sha1 OK.
4. `staging/tu_0027C110.c` deleted; the src head comment says what the file is now.
No header moved (the promotion list names header candidates only; nothing else needs them yet).
`tools/check_parked.sh` once: unchanged (118 OK).

## New idioms (also in guide §6)

- The sweep's rule (from batch 138) - guide §6 "The pragma sweep and `const` tables".
- Batch 140's idioms (bit-flag accessor families, u8 local re-masked at every call, two inline
  parameter types against a CSE'd address, `p->f2 <= i`, load / store order, descending switch
  chains) - guide §6 "tu_0027C110 group A".
