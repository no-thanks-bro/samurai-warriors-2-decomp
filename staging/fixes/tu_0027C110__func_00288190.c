/* The eight neighbours of board square sq: out[0..7] = the linked square lying in that direction, 0x50 = none.
   func_00288190 (tu_0027C110, 0x288190, 0x810) -- MATCH, batch 318 Part F, WITH ONE HEADER EDIT that this file
   cannot carry (against the headers as they are it is 99.6%, 4 bad):
     include/types.h        extern const u8 D_0038C9F0[];      (was extern u8)
   and `const` on the local pointer to the table in the four functions that keep one (else a compile error):
     src/tu_0027C110.c   func_00280D60   const u8 *e;
     src/ModelSugo6.c    func_002E72F0   const u8 *e;
     src/PartsSugo6.c    func_00294590   const u8 *e;
     src/SceneCharaSel.c func_002AB6A0   const u8 *t;
   and in nonmatching/tu_00327170/func_00329370.c (t327_sq: const u8 *e).
   Check after the edit: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0027C110__func_00288190.c
   Nothing in config/units.csv; the function stays global (its prototype is in the unit).
   What decided it: the square table is .rodata; declared const, the store out[0] = 0x50 no longer waits for the
   load of z before it and stays above k = 0. The rest: the parked form (batch 241) - two inlines per direction
   test, the first with an int square, the second with a u32 one (docs/notes/batch318.md, Part F).
   Callers: func_0027C110, func_0027DF30. */
/* t27_cell with a u32 square: the second load of a direction test */
static inline T27Cell *t27_cellu(u32 sq) {
    if (D_005C127A.size == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
/* the diagonals: the link goes into out[a] and also into the straight direction out[b] */
#define T27_ST2(a, b) { int e_ = list[k]; out[a] = e_; c++; out[b] = e_; }

//@ func_00288190 0x288190
//== fix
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
