/* IMPROVED func_00335220 (tu_00332E20) - reread study, 2026-11-28 (docs/notes/reread_study.md).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_00335220.c --short
 * Score: diff 5 bad, 84/84 insns, 94.0% (was 91.7%, 8 bad, parked nonmatching/tu_00332E20/
 * func_00335220.c); whole unit with this substituted: the 6 other tagged functions still MATCH.
 * The re-read is solved: the original's two lwc1 of p->f04 (f0 for the int, then f2 for the
 * add) = the field NOT volatile, the add's read volatile and written FIRST, the int's read
 * plain after it: t = *(volatile f32 *)&p->f04 + dt; a = 4.0f * p->f04;  (a volatile read is
 * never CSE'd and keeps its place; the plain read after it cannot reuse it, so it loads too,
 * and the scheduler puts the plain load first). A volatile FIELD (both reads volatile) gives
 * the wrong load order / FPR. Left: k / q swapped in s0 / s2 (k = func_002081D0() must share
 * s0 with id) - GPR colouring, not tried here beyond 5 declaration orders.
 * To apply: replace the INCLUDE_ASM line of func_00335220 in src/tu_00332E20.c with the prefix
 * (types and prototypes the unit does not have yet) and the function.
 */
typedef struct { u8 pad[4]; f32 f04; } T33Tm;            /* timer record (f04 NOT volatile) */
typedef struct { u8 pad[0x10]; T33Tm *f10; O33 *f14; } T33Own2;
int func_003355B0(O33 *o, int k);
void func_0024F9B0(u16 k);
//@ func_00335220 0x335220
//== fix
int func_00335220(T33Own2 *w, f32 dt) {
    T33Vec v;
    T33Tm *p = w->f10;
    int a;
    f32 t;
    t = *(volatile f32 *)&p->f04 + dt;
    a = 4.0f * p->f04;
    p->f04 = t;
    if (a != (int)(4.0f * t)) {
        func_002EACD0(0x70A, 0, (u8 *)w->f14 + 0x40);
    }
    if (!(t < 2.3f)) {
        u8 *q;
        u16 k;
        O33 *o = w->f14;
        u16 id = o->f54;
        k = func_002081D0(id);
        q = func_002081F0(id);
        o->f69 |= 7;
        func_003355B0(o, 0x7D);
        vu0InterVector(&v, q + 0x20, q + 0x10, 0.5f);
        vu0ApplyMatrix(&v, o, &v);
        func_0024F9B0(k);
        return 1;
    }
    return 0;
}
