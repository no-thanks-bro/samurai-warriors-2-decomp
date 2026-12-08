# Batch 143 (real build): tu_00332E20's group merged, tu_001DEA00 promoted

Queue item 143.

## Summary

- **Step 1 (merge)**: `staging/tu_00332E20.c` (batch 142) is `src/tu_00332E20.c`: **38 new C
  functions (0x1688 bytes)**, 44 of 56 C. sha1 OK at the first build; the staging file is
  deleted, its three parked files moved to `nonmatching/tu_00332E20/`.
- **Step 1 (declaration)**: `func_002081D0` is one shared `int func_002081D0(u16 id)` in types.h
  (tu_00332E20.c, tu_00300360.c and two parked files dropped their copies); every unit and
  parked score unchanged.
- **Step 2 (promotion)**: `staging/tu_001DEA00.c` (batch 144) is the new C unit
  `src/tu_001DEA00.c`: **77 new C functions**, 77 of 80 C. sha1 OK at the first build; the
  staging file is deleted, the parked func_001DF190 moved to `nonmatching/tu_001DEA00/`.
- **Step 2 (declarations)**: the three prototype conflicts each became one shared declaration;
  every unit and parked score unchanged (below).
- Progress after steps 1 + 2: 36.601% (2518 functions, 76 C units), sha1 OK.
- Guide: §4 headers table (types.h, tu_00258A10.h rows, the new tu_001E2F60.h row), §6 the two
  blocks "tu_00332E20's functions under 0x400" and "tu_001DEA00, the battle's event scripts"
  (batch 142's and 144's idioms).

## Step 1: the merge of tu_00332E20

1. src (6 C functions from early batches, unchanged since batch 13) moved to the scratch
   directory; `configure.py` wrote a fresh skeleton (56 `INCLUDE_ASM` lines) - the guide §9 way
   to get a bare skeleton when src already has C bodies.
2. `tools/promote.py tu_00332E20`: 56 functions, 44 C, 12 INCLUDE_ASM, order identical.
3. `config/units.csv` unchanged (`tu_00332E20,c,0x332E20-0x337D30,,,`): no `.rodata` range, as
   the promotion list says (every `.rodata` item stays an extern).
4. `mwcc_try.py --data`: 44/44 MATCH; `ninja`: sha1 OK.
5. `staging/nonmatching/tu_00332E20/func_003355B0.c`, `func_003376F0.c`, `func_003379F0.c` ->
   `nonmatching/tu_00332E20/` (their check lines now name src); `staging/tu_00332E20.c` deleted;
   the src head comment says what the file is now.

**func_002081D0** (the main session's decision): `int func_002081D0(u16 id);` in types.h, next
to func_002081F0 (owner tu_002081B0 is asm). Dropped: src/tu_00332E20.c's `u16` copy,
src/tu_00300360.c's `int` copy, and the `int` copies of the standalone parked files
`nonmatching/tu_00300360/func_00306150.c` and `nonmatching/tu_00332E20/func_00335220.c`.
`tools/harness_all.py`: 74 units, 0 bad; `tools/check_parked.sh`: identical to the run before
the change (121 OK, 2 MATCH). So the shared u16 declaration stays.

func_002065B0 (u16 id here, int in tu_00300360.c) was not part of the decision and stays local
in each unit.

## Step 2: the promotion of tu_001DEA00

1. `config/units.csv` between tu_001DDC50 and tu_001E2F60:
   `tu_001DEA00,c,0x1DEA00-0x1E2F60,0x37AF50-0x37AFA0,,` (the promotion list's row); configure.
2. `tools/promote.py tu_001DEA00`: 80 functions, 77 C, 3 INCLUDE_ASM (func_001DF190 parked,
   0x1DFAB0, 0x1E21E0), order identical.
3. `mwcc_try.py --data`: 77/77 MATCH, the jump table and the three strings `data OK`; `ninja`:
   sha1 OK. No boundary change (batch 144's "Unit boundary").
4. `staging/nonmatching/tu_001DEA00/func_001DF190.c` -> `nonmatching/tu_001DEA00/`;
   `staging/tu_001DEA00.c` deleted.

**Prototype conflicts** (the main session's decision: one shared declaration if no unit or
parked score moves). All three moved; `harness_all.py` 75 units, 0 bad; `check_parked.sh`
identical to the run before (122 OK, 2 MATCH):

| function | shared declaration | what changed |
|---|---|---|
| func_0025CB60 | tu_00258A10.h: `void *func_0025CB60(void *x, u8 v, u8 k)` | the definition (tu_00258A10.c) returns the effect record (`return f;` - v0 held it already, same code) and passes `(int)x` to func_001CF000; tu_001DEA00.c includes tu_00258A10.h and dropped its copy |
| func_001E9210 | new `include/tu_001E2F60.h`: `void func_001E9210(void *s)` | the definition (tu_001E2F60.c) had `(void)`; s is unused there, but func_001E1350 sets a0 = s before the `jal` (the original's callee took it). `void *` because the script state has two local types (E2Scr / TdeScr) |
| func_001DE990 | types.h: `f32 func_001DE990(u8 *cmd)` (owner tu_001DE8B0, asm) | im_manager.c had `(void)`: its two calls now pass `s->f08`, which a0 held already (same code) |

func_0014FBE0 stays a local declaration per unit (batch 83's decision).
