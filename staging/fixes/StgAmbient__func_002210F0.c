/* Returns the published vector D_0058E3F0[a][slot] of vector a (0..5) and slot b (0..9), the slot
   mapped per camera by amb_slot; out of range: D_0058EF30[0].
   func_002210F0 (StgAmbient, 0x2210F0, 0xE0) -- MATCH, batch 322 Part D (was parked at 96.2%,
   batch 88).
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/StgAmbient__func_002210F0.c
   Edits outside the function:
   - none in config/units.csv, no new type or prototype;
   - amb_slot below is the unit's amb_map with the flag test inside. func_002211D0 matches with it
     too (`return D_0058E370[amb_slot(b)];` instead of its `if (!(..)) { b = amb_map(b); }`):
     change it and delete amb_map with its comment, so that the unit has one map. */
/* slot map of slots 0..9 for the camera (0: D_00369B10, 1: D_00369B40; none with the flag 0x100000,
   for camera 2, or when that camera's sub-set is 3 = off). The early return for camera 2 gives
   the original's `bne; b join` shape (an if / else-if gives `beq`); the flag test belongs in here:
   outside, the branch ends at the inline's empty exit block and its delay slot stays a nop. */
static inline int amb_slot(int b) {
    if (!(D_004E2F70[0] & 0x100000)) {
        int c = D_0039C650;
        if (c == 2) {
            return b;
        }
        if (D_0039C660[c] < 3) {
            if (c == 0) {
                b = D_00369B10[b];
            } else {
                b = D_00369B40[b];
            }
        }
    }
    return b;
}
//@ func_002210F0 0x2210F0
//== fix
QVec *func_002210F0(int a, int b) {
    if (a >= 0 && a < 6 && b < 10) {
        return &D_0058E3F0[a][amb_slot(b)];
    }
    return D_0058EF30[0];
}
