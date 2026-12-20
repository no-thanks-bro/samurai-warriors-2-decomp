/* func_0021A820 (0x21A820, 0x3D0) -- PARKED, batch 86: best 97.5% (7 bad, 244 = 244 insns).
   One marker entry (MnEnt *e: life n, three quad timers t[3], position x / y) drawn as three
   growing, fading squares (MnQuad q[3]): every 24 frames of life (from 0xF0 down to 0x3D) a
   timer is restarted at 60; each live timer gives a square of half-size 32 * t / 60 around the
   entry's screen point, alpha 108 * (1 - t / 60); nothing is drawn when the map is "on"
   (fl.b0) and the entry lies farther than 50 / f244 from the player (f260 / f264).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants nonmatching/MiniMap/func_0021A820.c --short
   Exact: everything but the distance test (head: the remainder / quotient computed into locals
   before the `n > 0x3C` test; `if (!far) {draw} else {zero}`; e->n-- after cx / cy).
   Left: the FPR colouring of the distance block only: the original loads f244, e->y, f264,
   e->x, f260 and computes BOTH differences before `mula.s dy, dy; mul.s r, r; madd.s dx, dx`,
   with e->y in f5, f260 in f3, dx in f3 (ours: e->y f3, f260 f1, dx f1, and the dx `sub.s`
   after `mul.s r, r`). Tried (8 runs, ~35 spellings): locals dx / dy in both orders, no locals
   (CSE), r before / after / inline, the sum on either side, a sum local, two-definition locals
   (dx = e->x; dx -= f260) in every order (this form gives the load order), a volatile e->y
   read, three inline forms (mn_far*). The sibling func_0021ABF0 has the same block: solve it
   once for both.
   no declaration-order sweep (regwhatif: graph differs, batch 292) - a lower colour free: r63 needs
   f2, f1 comes first in ours. */
//@ func_0021A820 0x21A820
static inline int mn_far1(MnMap *m, MnEnt *e) {
    f32 r = 50.0f / m->f244;
    f32 dx = e->x - m->f260;
    f32 dy = e->y - m->f264;
    if (r * r <= dx * dx + dy * dy) {
        return 1;
    }
    return 0;
}
static inline int mn_far2(MnMap *m, MnEnt *e) {
    f32 r = 50.0f / m->f244;
    f32 dx = e->x;
    f32 dy = e->y;
    dy = dy - m->f264;
    dx = dx - m->f260;
    return r * r <= dx * dx + dy * dy;
}
static inline int mn_far3(f32 r, f32 dx, f32 dy) {
    return r * r <= dx * dx + dy * dy;
}
//== best
void func_0021A820(int k, MnEnt *e, MnQuad *q) {
    MnMap *m = &MN[k];
    QVec v;
    f32 cx, cy;
    int i, far;
    {
            int d = 0xF0 - e->n;
            int r = d % 24;
            int j = d / 24 % 3;
            if (e->n > 0x3C && r == 0) {
                e->t[j] = 60;
            }
        }
    far = 0;
    if (m->fl.b0) {
        f32 r = 50.0f / m->f244;
                f32 dx = e->x;
                f32 dy = e->y;
                f32 d;
                dy = dy - m->f264;
                dx = dx - m->f260;
                d = dx * dx + dy * dy;
                if (r * r <= d) {
                    far = 1;
                }
    }
    cx = m->f250 + e->x * m->f244;
        cy = m->f254 - e->y * m->f244;
        e->n--;
    for (i = 0; i < 3; i++, q++) {
        if (e->n == 0) {
            e->t[i] = 0;
            q->xyz0 = 0;
            q->xyz1 = 0;
        } else if (e->t[i] <= 0) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        } else {
            if (!far) {
                f32 a = (f32)e->t[i] / 60.0f;
                f32 d = 32.0f * a;
                v.x = cx - d;
                v.y = cy - d;
                v.z = 3.0f;
                v.w = 0.0f;
                q->xyz0 = mn_xyz(&v);
                v.x = cx + d;
                v.y = cy + d;
                v.z = 3.0f;
                v.w = 0.0f;
                q->xyz1 = mn_xyz(&v);
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (u8)(108.0f * (1.0f - a)), 0x3F800000);
            } else {
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            e->t[i]--;
        }
    }
}
