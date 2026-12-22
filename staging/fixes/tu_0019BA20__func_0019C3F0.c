/* Places the records of the stage's set-up block that name a fixed unit slot, from slot 4 on.
 * func_0019C3F0 (0x19C3F0, 0x1A0, tu_0019BA20) - MATCH, batch 332 Part H (was 99.0%, batch 238).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0019BA20__func_0019C3F0.c
 * What made it: the group record has its own counter, stepped before the unit slot's (both run
 * from 4; the compiler keeps one of them). No edit outside the function: func_0019C3F0 can be
 * static after it (only func_0019CB90 calls it). */
//@ func_0019C3F0 0x19c3f0
//== best
void func_0019C3F0(void)
{
    Sc4C794C *const s = &D_004C794C;
    u8 *t = D_004CA8AC[0];
    u32 i;
    int k = 4;      /* unit slot */
    int g = 4;      /* its group record */
    T19BW *w = (T19BW *)s->f4;
    u32 n = *s->p - 4;
    for (i = 0; i < n; i++, w++) {
        T19BBool none = w->f14 != 0x184;
        if (!none) {
            int side = t[w->f08 + 0xB];
            int id;
            w->f16 = side;
            id = func_0019BD90(w);
            func_001C2770(w, T19B_U(k), id, func_0019BF30(w, id, 1));
            func_001C1E70(w, T19B_U(k), &D_004E5BE0.grp[g]);
            func_001F9FC0(T19B_U(k));
            if ((u8)side) {
                if (t19b_unit_ok(T19B_U(k)) || !(T19B_U(k)->flags & 0x40000)) {
                    D_004CA8B8[0] += T19B_U(k)->f74 + 1;
                }
            }
            g++;
            k++;
        }
    }
    D_004FC480[0] = k;
}
