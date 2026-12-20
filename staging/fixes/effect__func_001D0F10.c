/* func_001D0F10 (effect, 0x1D0F10, 0x570, 347 insns) - MATCH (study 302 Part B; was parked at
 * 98.8% as nonmatching/effect/func_001D0F10.c, written in batch 257 Part D).
 * What it is: the draw packet of one effect node: clip test of its matrix position, the view
 * flags 0x40 / 0x80 against D_0039C568 (h->f38 bit 2), the fog factor, the texture / matrix
 * tags by fl bits 2-4, then func_001D1480 once, and four more times with the matrix shifted by
 * +-500 in x / z when fl has 0x40000 and 0x10.
 * What made it match: func_001D1480's float parameter BEFORE its trailing int,
 * `u32 *func_001D1480(u32 *p, FxHdr *h, f32 f, u32 a)`, the calls `func_001D1480(p, h, t, r)`.
 * The callee's code is the same either way (the EE ABI puts f in f12 and a in a2 by type), but
 * MWCC copies the arguments in parameter order and fills the jal delay slot with the last copy:
 * `mov.s f12, f20; jal; daddu a2, s5` as the original (idioms.md "A float parameter's position
 * decides the jal delay slot", batch 73). The PCode stages (regwhatif --keep) showed the old
 * order (a before f) kept `dmove a2; fcopy f12` to the end; in the two matched callers the
 * pre-allocation scheduler swapped them only because r was still in v0 there.
 * Edits outside the function (all three needed, checked in copies of the units):
 * - src/effect.c, the definition of func_001D1480: `u32 *func_001D1480(u32 *p, FxHdr *h, f32 f,
 *   u32 a) {` (was `u32 a, f32 f`) - make this edit BEFORE check_fixes.py --apply, else the
 *   prototype below clashes with it; effect stays 160/160 MATCH (func_001D1480 too);
 * - src/tu_00257480.c: its prototype `u32 *func_001D1480(u32 *p, HxFx *n, f32 t, int r);` and the
 *   call `func_001D1480(p, n, s->t, r)` - the unit stays 10/10 MATCH;
 * - src/tu_002F3C20.c: its prototype `u32 *func_001D1480(u32 *p, T2F3Fx *n, f32 t, int r);` and
 *   the call `func_001D1480(p, n, t, r)` - the unit stays 21/21 MATCH, data OK.
 * No other caller (asm or C). No data of its own (D_00524F2C / D_00524F20 / D_00377F50..70 stay
 * extern). Linkage: global as now (its callers func_001D02B0 / func_001D0E10 are in effect.c,
 * declared at the top of the file). Delete nonmatching/effect/func_001D0F10.c and the parked marker above its
 * INCLUDE_ASM line when it goes in; effect then keeps 2 asm functions, both parked.
 * Check (after the definition edit): tools/check_fixes.py staging/fixes/effect__func_001D0F10.c
 */
//@ func_001D0F10 0x1d0f10
u32 *func_001D1480(u32 *p, FxHdr *h, f32 f, u32 a);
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
//== fix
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
            p = func_001D1480(p, h, t, r);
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
                    p = func_001D1480(p, h, t, r);
                }
            }
        }
    }
    return p;
}
