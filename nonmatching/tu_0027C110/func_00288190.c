/* func_00288190 (0x288190, 0x810) -- PARKED, batch 241: best 99.6% (4 bad, orig 513 / comp 513,
   version `best` below; 6 runs + the pragma sweep).
   Re-run (against the INCLUDE_ASM line of src/tu_0027C110.c, which has T27Cell with link[3] / fA
   and t27_cell):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants nonmatching/tu_0027C110/func_00288190.c --short
   The eight neighbours of board square sq (no calls; func_0027C110 / func_0027DF30 call it): the
   square's links link[0..2] and, when `more` and a board is set, fA, without 0xFF and `prev`,
   into list[]; then out[0..7] = 0x50 (none) or the link lying in that direction (x / z of the
   cells compared: out[0] same x, z above; 4 same x, below; 2 same z, x right; 6 same z, left;
   the diagonals 1 / 3 / 7 / 5 also overwrite out[0] / out[4] and count; one diagonal hit fills
   out[2] / out[6] from it).
   What made it (14.2% -> 99.6%): the two selections of a direction test as two inlines, the
   first with an int square (t27_cell), the second with a u32 one (t27_cellu) - with one inline
   MWCC keeps `D + e * 14` in s0 across both (a frame of 0x20); `n = 0;` after the size test
   (not at the declaration: it went into the bnez delay slot); the diagonals' two stores from
   one value (`{ int e_ = list[k]; out[a] = e_; c++; out[b] = e_; }`, or the chained store - a
   plain `out[b] = list[k]` reloads list[k] after the store through out; a function-scope `e`
   for every loop renumbers the loop registers: 47.6%).
   Left (4 bad): the first direction loop only - the original fills the `blez t0` delay slot with
   `k = 0` (`sw a2, 0(a1); blez; daddu t3`), ours with the store (`daddu t3; blez; sw a2`); the
   seven other loops are exact. Tried: out[0] = 0x50 before / between the x / z reads (99.4% /
   97.5%), z read first (75.8%), a separate counter for the direction loops (96.7%), the 57
   pragmas (none better).
   batch 292 (regwhatif: registers agree; 3 forms, 26 versions): k = 0 stays above the out[0] = 0x50
   store - for-init orders, separate statements in both orders, 0x50 through a local, a while loop,
   a volatile store, a pointer to out, const views of the cell table: all 4 bad, a block-local
   counter 96.7%. */
//@ func_00288190 0x288190
//== best
static inline T27Cell *t27_cellu(u32 sq) {
    if (D_005C127A.size == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
#define T27_ST2(a, b) { int e_ = list[k]; out[a] = e_; c++; out[b] = e_; }

void func_00288190(int sq, int *out, int prev, int more) {
    int list[4];
    int n;
    int k;
    int v;
    s16 x, z;
    int c;

    if (D_005C127A.size == 0) {
        more = 0;
    }
    n = 0;
    for (k = 0; k < 3; k++) {
        v = t27_cell(sq)->link[k];
        if (v != 0xFF && prev != v) {
            list[n] = v;
            n++;
        }
    }
    if (more) {
        v = t27_cell(sq)->fA;
        if (v != 0xFF && prev != v) {
            list[n] = v;
            n++;
        }
    }
    x = t27_cell(sq)->x;
    z = t27_cell(sq)->z;
    out[0] = 0x50;
    for (k = 0; k < n; k++) {
        if (x == t27_cell(list[k])->x && z < t27_cellu(list[k])->z) {
            out[0] = list[k];
        }
    }
    out[4] = 0x50;
    for (k = 0; k < n; k++) {
        if (x == t27_cell(list[k])->x && t27_cellu(list[k])->z < z) {
            out[4] = list[k];
        }
    }
    out[2] = 0x50;
    for (k = 0; k < n; k++) {
        if (z == t27_cell(list[k])->z && x < t27_cellu(list[k])->x) {
            out[2] = list[k];
        }
    }
    out[6] = 0x50;
    for (k = 0; k < n; k++) {
        if (z == t27_cell(list[k])->z && t27_cellu(list[k])->x < x) {
            out[6] = list[k];
        }
    }
    c = 0;
    out[1] = 0x50;
    for (k = 0; k < n; k++) {
        if (z < t27_cell(list[k])->z && x < t27_cellu(list[k])->x) {
            T27_ST2(1, 0)
        }
    }
    out[3] = 0x50;
    for (k = 0; k < n; k++) {
        if (t27_cell(list[k])->z < z && x < t27_cellu(list[k])->x) {
            T27_ST2(3, 4)
        }
    }
    if (c == 1) {
        if (out[1] != 0x50) {
            out[2] = out[1];
        } else {
            out[2] = out[3];
        }
    }
    c = 0;
    out[7] = 0x50;
    for (k = 0; k < n; k++) {
        if (z < t27_cell(list[k])->z && t27_cellu(list[k])->x < x) {
            T27_ST2(7, 0)
        }
    }
    out[5] = 0x50;
    for (k = 0; k < n; k++) {
        if (t27_cell(list[k])->z < z && t27_cellu(list[k])->x < x) {
            T27_ST2(5, 4)
        }
    }
    if (c == 1) {
        if (out[7] != 0x50) {
            out[6] = out[7];
        } else {
            out[6] = out[5];
        }
    }
}
