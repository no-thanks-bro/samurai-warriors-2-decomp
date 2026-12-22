/* func_00174150 (0x174150, 0xD80): lists the characters to draw for camera k.
   Fills the draw list (D_004BC110 for camera 0) with the indexes of the characters that camera k
   shows, returns their count and keeps per camera the distance (0x1C0) and the "not drawn" bit
   (b198_6 / b198_7). The players, characters 2 / 3, a player's fAC partner, the kinds 0x3D..0x3F
   and the b19C_7 ones are listed unless they are beyond the far limit (the view test only sets
   their bit); a character with a fA8 partner takes that one's state; the others need the view
   test, the distance limits (32 .. 10000, with D_004E2F70 & 2 64 .. 4500) and the stage's
   visibility cells (func_001936F0).

   MATCH (batch 308, 861 / 861). What decided it:
   - the projection is a macro (as an inline its own inlines stay calls), the clip test in it an
     inline with `x < -w || !(x <= w)` per axis;
   - v, a, b, scr, clip, p at function level in this order (the stack);
   - the first block has its own `int r`: one r for both blocks is two webs, and the second one
     is numbered after the declared locals (c / r swapped, 86.2%);
   - the second camera's flag read as D_004C4130[1] + 0x230, not as D_004C45A0 (hoisted address);
   - `!((u32)(kind + -0x3Du) > 2)` in the first condition, `c` before `i` in the for-init.
   Edits outside the function: none (no data range, linkage, prototype or #include). */

//@ func_00174150 0x174150
void func_001692B0(Chara *o, QVec *v, int k);   /* tu_00167600.c */
int func_001936F0(int mode, u8 *p);             /* Stage.c */

/* an entry of the draw lists D_004BCA00 / D_004BC110 (Mm10 below) */
typedef struct {
    int f0;
    int f4;             /* 0x04 character index */
    u8 pad8[8];
} MmDraw;
typedef struct {
    u8 pad000[0x1BB];
    u8 f1BB;            /* 0x1BB counts the calls beyond the far limit */
    u8 pad1BC[4];
    f32 f1C0[2];        /* 0x1C0 distance from camera 0 / 1 (types.h Chara: padding) */
} MmDist;
#define MMV_1C0(c) (((MmDist *)(c))->f1C0)
#define MMV_1BB(c) (((MmDist *)(c))->f1BB)

/* the flags of the second camera, D_004C4130[1] + 0x230 (= D_004C45A0): b0 = in use */
#define MMV_CAM1 ((Flags4C4360 *)((u8 *)&D_004C4130[1] + 0x230))

/* clip space test against w: 1 = outside the view */
static inline int mmv_out(QVec *v) {
    if (v->x < -v->w || !(v->x <= v->w)) {
        return 1;
    }
    if (v->y < -v->w || !(v->y <= v->w)) {
        return 1;
    }
    if (v->z < -v->w || !(v->z <= v->w)) {
        return 1;
    }
    return 0;
}

/* r = is v outside the view (clip), *zz = its distance (whole number) from the screen matrix (scr) */
#define MMV_PROJ(r, v, zz) do { \
    Vec t; \
    vu0ApplyMatrix(&t, &clip, v); \
    r = mmv_out(&t); \
    vu0ApplyMatrix(&t, &scr, v); \
    *(zz) = (int)(t.z / t.w); \
} while (0)

/* the "not drawn for camera k" bit */
static inline void mmv_set(Chara *c, int k, int v) {
    if (k == 0) {
        c->b198_6 = v;
    } else {
        c->b198_7 = v;
    }
}

/* the characters 2 and 3 */
static inline int mmv_second(Chara *c) {
    u32 k = c->f14E;
    return k >= 2 && k < 4;
}

/* two more points of a character of kind 0x3C, when it is active */
static inline int mmv_marks(Chara *c, Vec *a, Vec *b) {
    if (c->f11C) {
        func_001692B0(c, a, 0x11);
        func_001692B0(c, b, 0xE);
        return 1;
    }
    return 0;
}

//== fix
int func_00174150(int k, MmDraw *out) {
    int n = 0;
    int i;
    int r;
    Chara *c;
    Vec v;
    Vec a;
    Vec b;
    MmMat scr;
    MmMat clip;
    Vec p;
    Rec240 *cam = &D_004C4130[k];
    f32 near = (D_004E2F70[0] & 2) ? 64.0f : 32.0f;
    f32 far = (D_004E2F70[0] & 2) ? 4500.0f : 10000.0f;
    vu0CopyMatrix(&scr, cam);
    vu0CopyMatrix(&clip, (u8 *)cam + 0x140);
    for (c = &D_00484350[142], i = 142; i >= 0; i--, c--) {
        Chara *o;
        if (!c->b198_1) {
            continue;
        }
        o = c->m.fAC;
        if (c->f14E < 2 || mmv_second(c) || (o && o->f14E < 2)
            || !((u32)(c->f118 + -0x3Du) > 2) || (c->b19C_7 && !c->f15A)) {
            int r;
            f32 z;
            MMV_1C0(c)[k] = 0.0f;
            vu0CopyVector(&v, &c->f90);
            if (c->m.f30->f18 & 0x20) {
                v.y = c->f40.y;
            } else {
                v.y = c->f40.y - c->f114->f80.x;
            }
            MMV_PROJ(r, &v, &z);
            mmv_set(c, k, r);
            if (k == i) {
                mmv_set(c, k, 0);
                goto add;
            }
            if (!(far < z)) {
                goto add;
            }
            if ((u32)(c->f118 + -0x3Du) < 3 && (D_004E2F70[0] & 0x400000)) {
                mmv_set(c, k, 0);
                goto add;
            }
            if (c->f11C) {
                c->b199_0 = 1;
            }
            MMV_1BB(c) = 0;
            continue;
        } else {
            Chara *q = c->m.fA8;
            f32 z;
            u32 f;
            if (c->f118 < 0x3C && q) {
                MMV_1BB(c) = MMV_1BB(q);
                if (q->f11C) {
                    int h;
                    MMV_1C0(c)[k] = 10.0f + near;
                    if (k == 0) {
                        mmv_set(c, k, q->b198_6);
                        h = q->b198_6;
                    } else {
                        mmv_set(c, k, q->b198_7);
                        h = q->b198_7;
                    }
                    if (h) {
                        continue;
                    }
                    goto add;
                }
                if (c->f11C) {
                    c->b199_0 = 1;
                }
                if (k == 0) {
                    mmv_set(c, k, q->b198_6);
                } else {
                    mmv_set(c, k, q->b198_7);
                }
                continue;
            }
            vu0CopyVector(&p, &c->f90);
            f = c->m.f30->f18;
            if (!(f & 0x40000)) {
                if (f & 0x20) {
                    p.y = c->f40.y;
                } else {
                    p.y = c->f40.y - c->f114->f80.x;
                }
            }
            MMV_PROJ(r, &p, &z);
            MMV_1C0(c)[k] = z;
            if (c->f118 == 0x3C) {
                if (mmv_marks(c, &a, &b)) {
                    int s;
                    f32 z2;
                    MMV_PROJ(s, &a, &z2);
                    if (r) {
                        r = s;
                    }
                    if (c->f118 == 0x3C && c->f11C) {
                        MMV_PROJ(s, &b, &z2);
                        if (r) {
                            r = s;
                        }
                    }
                }
            }
            if (!(MMV_1C0(c)[k] <= far) || MMV_1C0(c)[k] < near) {
                if (c->f11C) {
                    c->b199_0 = 1;
                }
                mmv_set(c, k, 1);
                if (!(MMV_1C0(c)[k] <= far)) {
                    MMV_1BB(c)++;
                } else {
                    MMV_1BB(c) = 0;
                }
                continue;
            }
            mmv_set(c, k, r);
            if (r) {
                MMV_1BB(c) = 0;
            }
            if (c->b19F_0 || c->m.fA4) {
                goto add;
            }
            if (MMV_CAM1->b0) {
                if (!r) {
                    if (func_001936F0(2, c->pad0D0)) {
                        goto add;
                    }
                    if (func_001936F0(3, c->pad0D0)) {
                        goto add;
                    }
                }
                if (c->f11C && !c->b19F_0) {
                    c->b199_0 = 1;
                }
                mmv_set(c, k, 1);
                continue;
            }
            if (!r) {
                if (func_001936F0(0, c->pad0D0)) {
                    goto add;
                }
            }
            if (c->f11C && !c->b19F_0) {
                c->b199_0 = 1;
            }
            mmv_set(c, k, 1);
            continue;
        }
    add:
        if (c->b199_0) {
            c->b199_0 = 0;
        }
        out->f4 = c->f14E;
        n++;
        out++;
    }
    return n;
}
