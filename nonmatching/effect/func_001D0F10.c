/* func_001D0F10 - NON-MATCHING, best 98.8% (8 bad, 347 / 347 insns, batch 257 Part D, 12 runs +
 * the pragma sweep). A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants nonmatching/effect/func_001D0F10.c --short
 * Class [order]: only the argument set-up of the two func_001D1480 calls differs. The original
 * has `mov.s f12, f20; jal func_001D1480; daddu a2, s5, zero` (the int argument r in the delay
 * slot), ours `daddu a2, s5, zero; jal; mov.s f12, f20`. Everything else is exact (registers,
 * stack slots, the loop preheader, the hoisted constants).
 * What made the rest match (one line each):
 * - the two 0x40-byte copies of the loop are vu0CopyMatrix (sceVu0CopyMatrix: lq/sq through
 *   a2/a3/t0/t1 with `addiu v1, sp, 0xC0` as the base); a struct assignment gives sp-relative
 *   sq and no hoisting of the loop's constants at all (68%);
 * - `Mat c;` declared before `Vec v;` (v at sp+0xB0, c at 0xC0);
 * - `u32 i;` declared first, `int r;` right after `fl` (r = s5, i / fl = s0);
 * - t's first web is the clip bound `t = v.w;` passed to the clip inline as a parameter (t gets
 *   f20 only as a later web); the 500.0f a local `o` assigned in the loop body after the two
 *   tag writes (hoisted third, as the original; assigned before the loop: right FPR, wrong
 *   preheader order, 98.0%);
 * - the fog factor: `f32 d = D_00524F2C[0];` (lui-addressed, an incomplete array) and the
 *   product in two statements `t = fx_max(..); t = t * h->f2C;` (clamp first in the mul.s);
 * - the packet words through the twin's 2-word inline (`p = fx_w2(p, a, b)`, the chained
 *   `addiu +8`), func_002F44C0 of tu_002F3C20 is the twin.
 * Tried for the call order, no change: r as u32 / int, func_001D1480's third parameter as int
 * (definition changed for the test), an inline wrapper with t before r, the SPR 0xD64 store
 * inside an inline with the call, all 57 pragmas (best of them 95.7%).
 * Lead: in both matched callers of func_001D1480 (tu_00257480 func_00257650, tu_002F3C20
 * func_002F44C0) r is still in v0 (the func_001D2E10 result) at the call; here it lives in s5
 * across the earlier call. The order of the two argument copies may follow the numbering of t
 * against r (t is a later web here) - a form where r is a later web too (a reused variable)
 * is untried.
 */
//@ func_001D0F10 0x1d0f10
u32 *func_001D1480(u32 *p, FxHdr *h, u32 a, f32 f);
extern f32 D_00524F2C[];
extern char D_00377F50[];
extern char D_00377F60[];
extern char D_00377F70[];
static inline u32 *fx_w2(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}
static inline int fx_clipw(Vec *v, f32 w) {
    if (v->x < -w || v->x > w) {
        return 1;
    }
    if (v->y < -w || v->y > w) {
        return 1;
    }
    if (v->z < -w || v->z > w) {
        return 1;
    }
    return 0;
}
//== best
u32 *func_001D0F10(u32 *p, void *node, int f) {
    u32 i;
    FxHdr *h = node;
    u32 fl = h->f34;
    int r;
    Mat *m = (Mat *)h->f50[SPR(int, 0x150)].m;
    Mat c;
    Vec v;
    f32 o;
    f32 t;
    int out;
    u32 x;
    vu0ApplyMatrix(&v, (u8 *)D_0039C4C0 + 0x180, &m->r[3]);
    t = v.w;
    if (fx_clipw(&v, t) && !(fl & 0x20)) {
        out = 1;
    } else {
        out = 0;
    }
    if ((fl & 0x40 && D_0039C568 == 1) || (fl & 0x80 && D_0039C568 == 0)) {
        h->f38 &= ~2;
    } else {
        h->f38 |= 2;
        if (SPR(int, 0xD60) == 7) {
            func_001D0D10(m, (Vec *)f);
        }
    }
    x = h->f38;
    if (!out && !(x & 0xC) && (x & 2)) {
        h->f38 = x | 1;
        if (!(x & 0x10)) {
            if (x & 0x20) {
                f32 d = D_00524F2C[0];
                t = fx_max(0.0f, fx_min(1.0f, *(f32 *)D_00524F20 * (d - v.z)));
                t = t * h->f2C;
            } else {
                t = h->f2C;
            }
            r = func_001D2E10(fl, &m->r[3]);
            if (fl & 0x1C) {
                if (fl & 4) {
                    p = fx_w2(p, 0x30000001, (u32)D_00377F50);
                    p = fx_w2(p, 0x11000000, 0x6C010017);
                } else if (fl & 8) {
                    p = fx_w2(p, 0x30000001, (u32)D_00377F60);
                    p = fx_w2(p, 0x11000000, 0x6C010017);
                } else {
                    p = fx_w2(p, 0x30000001, (u32)D_00377F70);
                    p = fx_w2(p, 0x11000000, 0x6C010017);
                }
                p = fx_w2(p, 0x30000001, (u32)&m->r[3]);
                p = fx_w2(p, 0x11000000, 0x6C010016);
            } else {
                p = fx_w2(p, 0x30000005, (u32)&h->f50[SPR(int, 0x150)]);
                p = fx_w2(p, 0, 0);
                p = fx_w2(p, 0x30000001, 0x700000C0);
                p = fx_w2(p, 0x11000000, 0x6C010017);
            }
            SPR(int, 0xD64) = 0;
            p = func_001D1480(p, h, r, t);
            if ((fl & 0x40000) && (fl & 0x10)) {
                for (i = 0; i < 4; i++) {
                    p = fx_w2(p, 0x10000004, 0);
                    p = fx_w2(p, 0x11000000, 0x6C040013);
                    o = 500.0f;
                    vu0CopyMatrix(&c, (void *)0x70000000);
                    if (i == 0) {
                        c.r[3].x += o;
                        c.r[3].z += o;
                    } else if (i == 1) {
                        c.r[3].x -= o;
                        c.r[3].z -= o;
                    } else if (i == 2) {
                        c.r[3].x += o;
                        c.r[3].z -= o;
                    } else {
                        c.r[3].x -= o;
                        c.r[3].z += o;
                    }
                    {
                        Mat *q = (Mat *)p;
                        p = (u32 *)(q + 1);
                        vu0CopyMatrix(q, &c);
                    }
                    p = fx_w2(p, 0x30000001, 0x700000C0);
                    p = fx_w2(p, 0x11000000, 0x6C010017);
                    SPR(int, 0xD64) = 0;
                    p = func_001D1480(p, h, r, t);
                }
            }
        }
    }
    return p;
}
