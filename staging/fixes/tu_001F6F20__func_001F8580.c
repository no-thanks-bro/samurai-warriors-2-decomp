/* Fix file, batch 208 (harness only; study: a reload the original keeps). func_001F8580
   (0x1F8580, 0x2F0, tu_001F6F20) -- MATCH (was parked at 95.2%, batch 124).
   The value pair a / b for a position p (x, z): when both are positive and the
   5000-unit cell is on the map (func_00190890 0x80), by the stage word (t1f6_stg_a) a fixed
   pair, cases 1 / 2 shortened by func_00191070 and z; else a = x, b = z.
   The form that mattered: p as a pointer to VOLATILE (`volatile T1F6XZ *p`) and the test
   written in place (`p->x > 0.0f && p->z > 0.0f`). The original loads x and z afresh for every
   use - the two tests, the two conversions (z after the c[0] store), the case-1 / case-2 z
   tests and the copies at the end - with nothing stored in between. A plain pointer lets MWCC
   keep x from the test (and z too when the test is in place); the test inline of the parked
   file kept x and added a materialised 0 / 1. Volatile reads only for the two tests also
   match (`*(volatile f32 *)&p->x > 0.0f && *(volatile f32 *)&p->z > 0.0f`, guide §6 "Re-reads"
   R5); the parameter form is the one qualifier. No plain spelling found (miniatures in
   docs/notes/batch208.md: inlines with int / enum / if / by-value results, goto, nested ifs,
   an f32 array view, a pointer copy - all keep x; an s32 view reloads but tests with blez).
   Checked (batch 208) against src/tu_001F6F20.c and include/ as on 2026-12-13 (the function
   still its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_001F6F20.c --variants staging/fixes/tu_001F6F20__func_001F8580.c
     -> fix  MATCH  0 bad  comp 185  100.0%
   Applied to a scratch copy of the unit (apply_variant.py): `mwcc_try.py <copy> --data` -> 45/45
   match, the same six data items OK (no new literal).
   Apply: `tools/apply_variant.py src/tu_001F6F20.c staging/fixes/tu_001F6F20__func_001F8580.c
   fix`, delete nonmatching/tu_001F6F20/func_001F8580.c and this file, update the unit's
   "Parked:" header line, `mwcc_try.py --data`, ninja. The callers (tu_00245B90.c, asm
   sc_ctrl.c) pass a plain pointer - their prototype `void func_001F8580(T245XZ *p, f32 *x, f32
   *z)` stays as it is. */
//@ func_001F8580 0x1F8580
//== fix
void func_001F8580(volatile T1F6XZ *p, f32 *a, f32 *b) {
    u8 c[2];
    if (p->x > 0.0f && p->z > 0.0f) {
        c[0] = (s32)p->x / 5000;
        c[1] = (s32)p->z / 5000;
        if (func_00190890(c, 0x80)) {
            switch (t1f6_stg_a()) {
            case 1:
                *a = 45000.0f;
                *b = 62500.0f;
                if (D_004E2FC3[0] || (!func_00191070(c) && p->z <= 50000.0f)) {
                    *b -= 15000.0f;
                }
                return;
            case 2:
                *a = 35000.0f;
                *b = 40000.0f;
                if (!func_00191070(c)) {
                    if (p->z <= 30000.0f) {
                        *b -= 12500.0f;
                    }
                } else {
                    if (p->z <= 10000.0f) {
                        *b -= 12500.0f;
                    }
                }
                return;
            case 3:
                *a = 42500.0f;
                *b = 52500.0f;
                return;
            case 5:
                *a = 77500.0f;
                *b = 37500.0f;
                return;
            case 6:
                *a = 27500.0f;
                *b = 32500.0f;
                return;
            }
        }
    }
    *a = p->x;
    *b = p->z;
}
