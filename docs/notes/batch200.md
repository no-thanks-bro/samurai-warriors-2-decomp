# Batch 200 — study: the order of two loads after a loop / a load kept after a store (tu_00329680's six)

Harness-only study (queue item 200). Scratch: `scratch_loadorder/` (git-ignored: copies of the
unit, of `include/` and of the eight parked files of `nonmatching/tu_00329680/`, the templates,
variant files and miniatures named below).

## Summary

- **All six members reach MATCH in the harness** — six fix files in `staging/fixes/`:
  `tu_00329680__func_0032B210.c`, `__func_0032ED80.c`, `__func_0032FC60.c`, `__func_0032FFA0.c`,
  `__func_003302E0.c`, `__func_00330620.c`.
- Two rules, one per diff class (below): **Rule 1** (the order / registers of two loads: the
  square k in a named local, the board size as the cell inline's argument expression) and
  **Rule 2** (a load kept below a store: read the value through the same base symbol the store
  goes into).
- Scan: three further members tried (func_00199120, func_001BF3A0, func_002391A0) — no change;
  their diff classes turned out to be different (see "Scan").
- About 17 harness runs on the unit's functions + about 12 miniature compiles + the checks.

## Results

| function | size | before | runs | result | what decided it |
|---|---|---|---|---|---|
| func_0032B210 | 0x440 | 97.0% (8 bad), batch 191 | 5 | MATCH | Rule 1 |
| func_0032ED80 | 0x440 | 97.0% (8 bad), twin of 0x32B210 | 1 (check) | MATCH | the same change |
| func_0032FC60 | 0x340 | 96.7% (7 bad), batch 190 | 4 | MATCH | Rule 1 (k read once into a local) |
| func_0032FFA0 | 0x340 | 96.7%, sibling (message 66, square 0x42) | 1 (check) | MATCH | the same change |
| func_003302E0 | 0x340 | 96.7%, sibling (message 68, square 0x47) | 1 (check) | MATCH | the same change |
| func_00330620 | 0x4B0 | 96.7% (14 bad), batch 191 | 4 | MATCH | Rule 2 |

Checks (each fix file, the unit and `include/` as on 2026-12-13, the function still its
INCLUDE_ASM line):

    tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants staging/fixes/tu_00329680__func_0032B210.c
      -> fix MATCH 0 bad comp 271 100.0%
    ... __func_0032ED80.c -> fix MATCH 0 bad comp 271 100.0%
    ... __func_0032FC60.c -> fix MATCH 0 bad comp 208 100.0%
    ... __func_0032FFA0.c -> fix MATCH 0 bad comp 208 100.0%
    ... __func_003302E0.c -> fix MATCH 0 bad comp 208 100.0%
    ... __func_00330620.c -> fix MATCH 0 bad comp 300 100.0%

All six applied together to a scratch copy of the unit (one copy of the shared helpers;
`scratch_loadorder/applyall.py`), `mwcc_try.py scratch_loadorder/applied/tu_00329680.c --data`:
`23/23 match`, both data rows OK.

## Rule 1 — two loads after a loop: k first in the lower register

Original (all five functions of this class), right after the loop / the store of the square:

    lui v1, %hi(D_005C1570)   ; k's base
    lui v0, %hi(size)
    lw  a0, %lo(D_005C1570)(v1) ; k        -> a0
    lbu a1, %lo(size)(v0)       ; size     -> a1
    addiu v1, zero, 1           ; reuses k's %hi register
    bne a1, v1, ...
    nop

The parked versions gave either the size first with k sunk into the delay slot (B210: `int s =
size; int k = D_005C1570[0];`), or k first with the registers swapped (k a1, size a0), or (FC60)
pl[j].sq read a second time.

**The rule:** hold the square in a **named local** (a fresh block local `int k = ...;` or any
reused variable: `n`, `i`, `sq`, a function-scope `k` all match) and pass the board size
**directly as the argument expression** of the cell inlines that take it as a parameter:

    {
        int k = D_005C1570[0];            /* FC60 family: int k = T329_GAME->pl[j].sq; */
        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
        v.y = 0.0f;
        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;  /* int / u32 pair: tu_0033BE60's t33_cellb / t33_cellbu */
    }
    v.w = 1.0f;

Ruled out (all 94.7–97.0% or worse): the size in a named local (any declaration / read order:
`int s = size; int k = ...` 97.0 / 94.7, `int k; int s;` 95.6); the size read inside the inline
(the unit's `t329_cell(sq)`, 95.6–96.7); the size passed through an outer position inline's
parameter (`t329_posb(&v, size, k)` / `t329_pos(&v, k, size)`, 91.3–95.6); both values
unnamed (95.6); x and z through one cell pointer (84.1).

Working model (from the miniatures, `scratch_loadorder/lo2.c`–`lo6.c`, disassembled with
`tools/od.sh` and cut with `scratch_loadorder/blk.py`): an argument expression bound to an
inline parameter that stays a variable is numbered before the caller's locals of the same
statement, so the size gets the higher register and issues second; a named local's load is
issued first. Miniature d06 (`k` an earlier web reused, `lo_cells(D_005C127A.size, k)`) gave the
original block exactly; a09 / a10 (copies of locals) follow declaration order; every form with
the size also named (d01, d02, c04) or read inside the inline failed.

## Rule 2 — a load kept below two stores (func_00330620)

Original, event 22 (player j sent home): `sb 0x50, pl[j].last; lui; sb h, pl[j].sq; addiu 1;
lbu size; bne; nop` — the size load of the second home lookup stays below both stores. Ours
scheduled it above them (`sb sq` in the delay slot).

**The rule:** MWCC's scheduler moves a load above a store when it can tell the objects apart.
The stores go into the board-game block D_005BE140; the size D_005C127A is a separate symbol,
so the load moved. Reading the same byte **through the block** (D_005BE140 + 0x313F) keeps it
below the stores:

    T329_GAME->pl[j].last = 0x50;
    T329_GAME->pl[j].sq = h;
    s = T329_GX->turn.size;              /* T329GameX: D_005BE140 seen up to its turn bytes */
    h = t329_homes(s, j);
    if (h < 0x50) D_005C1570[0] = h;
    h = t329_homese(s, (T329E)j);
    v.x = 330.0f * t329_cells(s, h)->x; ...

Miniatures `lo7.c` / `lo8.c`: with the size via D_005C127A, every store form based on
D_005BE140 (direct, pointer local, inline pointer parameter, byte pointer, block pointer, cast
arithmetic, a `T329Game *g`) lets the load move; only an unknown pointer parameter keeps it.
`lo9.c`: the size through the same block (`((LoGame *)D_005BE140)->turn.size` or
`D_005BE140[0x313F]`) gives the original block exactly.

In the function the size is read once and reused by lookups 2 and 3 and the cells (the
original keeps it in v0): `s = T329_GX->turn.size` in a local MATCH; `D_005BE140[0x313F]`
passed directly to all four inlines MATCH; `T329_GX->turn.size` passed directly 82.1% (read
again after the store to D_005C1570); D_005C127A.size in either form 95.0%. Runs 9–10 (the size
as inline argument with D_005C127A, six store forms) changed nothing (91.5–96.7%).

## Scan (parked headers: "load order", "loads after the loop", "kept after a store",
## "reloads after", "after the store", "before the store", "hoisted above")

21 files hit; most are other classes (argument order of a call, constant scheduling, register
colour). Tried on three:

- **func_00199120** (tu_00197AB0, 98.5%, 3 bad): before the switch the original loads the stage
  D_004E2DF0 first with two `lui` registers. Rule 1 forms (stage in a named local, the compared
  value D_004E2DC4 as an inline argument or read in the condition; 2 runs, 11 versions): best
  98.5% (unchanged), inline forms 70.8%, volatile stage 96.3%. Not the same class: there is no
  inline parameter in the original's shape (two plain globals).
- **func_001BF3A0** (tu_001B5390, 91.0%): `it->a` loaded after four colour stores in the
  original. Rule 2 does not apply directly (the stores go to four separate font globals, the load
  through the item pointer); the load read after the stores, through an inline, as an int, via
  m->list[i] (2 runs, 9 versions): 86.5–91.0%, unchanged.
- **func_002391A0** (tu_00236970, 97.1%, 5 bad): v0 / v1 swap of the old entry and st.e. Rule 1
  analogues (old entry in a named local, st.e as an inline argument, five inline shapes; 1 run):
  all 97.1%, unchanged.

Not tried: func_003283A0 (tu_00327170, registers only), func_001C0380 (staging, batch 198's),
the tu_00151020 four (the hit is only the func_00165450 prototype comment), func_0021A820, func_001F1960,
func_00298390, func_00343710, func_002D1A40, func_002D9EA0, func_002B5960, func_00182810,
func_00166C40, func_001A7580, func_0025FFA0, func_002EC600 (their headers name other causes).

## For the next review

- **Applying the six fix files** (real build): `tools/apply_variant.py src/tu_00329680.c
  staging/fixes/tu_00329680__func_00330620.c fix` brings the full head (T329GameX / T329_GX,
  T329E, t329_homeu / t329_homes / t329_homese, t329_cells / t329_cellsu); the other five then
  with `--func-only` (their heads are only t329_cells / t329_cellsu). Delete the six parked files
  of `nonmatching/tu_00329680/` and the fix files; check with `--data` (23/23 expected).
  T329GameX only views D_005BE140 up to 0x313A; sugoroku.h's SgGame already has the turn bytes
  there (`ord[4]` at 0x313A) — the unit could use SgGame instead if the field names fit.
- **Rule 1 for the guide** (§6, near "Scheduling order of independent chains" / "Register
  numbering"): two loads that feed one inline — the one in a named local loads first and takes
  the lower register, the one passed as the inline's argument expression second.
- **Rule 2 for the guide**: a load that the original keeps below a store into another symbol's
  block → read it through the stored-to block (a struct view or byte offset of the same
  symbol).
- The ~20 still-asm camera functions of tu_00329680 / tu_0027C110 with the same tail
  (`if (x < 0x50) D_005C1570[0] = x;` then the k-first cell block — e.g. 0x32AD30, 0x32E8C0,
  0x330AD0, 0x27DF30) should take Rule 1 from the start.
- `scratch_loadorder/blk.py` (harness agents cannot add to `tools/`): prints, per function of
  an `od.sh` disassembly, the block from a start regex up to the first `bne` and its delay slot
  on one line — handy for comparing miniature forms by the order of a few loads.
