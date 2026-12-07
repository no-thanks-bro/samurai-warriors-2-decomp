/* func_001F8580 - NON-MATCHING (batch 124, harness): 10 bad of 185 (95.2%), 188 insns.
 * Class: CSE of the test's load. The original tests p->x > 0 && p->z > 0, then loads x and
 * z AGAIN for the two / 5000 conversions (sequential: z after the c[0] store, as in the
 * pointer-select conversions of 0x1F7160); this keeps x (the test inline's first load
 * dominates) and adds the inline's materialised 0 / 1 (3 insns).
 * What made it: the stage word through an inline that tests != 2 first (t1f6_stg_a: the
 * original's fall-through is D_004E2DDC[0]); the test in an inline returning && (z reloaded).
 * Tried (9 runs): the test written in place (x and z both kept, 88.1%), q = p / &p[0] /
 * (T1F6XZ *)&p->x / f32 *v = &p->x / &p->x and &p->z as locals, a pointer-taking conversion
 * inline, f32 x local, p as f32 *, if / return and two-if forms of the test inline.
 * Not tried: the test on a pointer the original reassigns (as 0x1F7160's flag select).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001F6F20.c --variants staging/nonmatching/tu_001F6F20/func_001F8580.c --short
 */
//@ func_001F8580 0x1F8580
//== best
static inline int t1f6_stg_a(void) {
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}
static inline int t1f6_pos_ok(T1F6XZ *q) {
    return q->x > 0.0f && q->z > 0.0f;
}
void func_001F8580(T1F6XZ *p, f32 *a, f32 *b) {
    u8 c[2];
    if (t1f6_pos_ok(p)) {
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
