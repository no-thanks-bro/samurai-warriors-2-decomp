/* func_001718D0 (0x1718D0, 0xEC0): keeps the characters from standing inside each other.
   Three passes over the 143 characters: (1) who takes part (0x197 b0) and whose body strikes
   (b1 / b2 / b3); (2) every pair closer than the sum of the radii (of a 0x3C one the ellipse
   func_00171860 in the direction of the other) is struck (func_00171540 / func_001713B0) or
   pushed apart: mmc_first says which of the two moves; (3) the count of pushed frames
   (0x17A), and a ridden 0x3C one strikes the characters in front of it (func_00171650).

   MATCH (batch 308, 942 / 942). What decided it:
   - c, o, i, n declared in this order at function level (o as a loop local: 93.7%);
   - 0.5f * v and 1.1f * v through an inline (mmc_mul): the constant in $f0, not $f1 (98.1%);
   - mmc_first: the partner loaded before the test of the other's kind (after it: 96.2%);
   - the effect record through mmc_fx(table, i) (99.5%), abs.s volatile (99.6%), o's side in a
     local before t's (99.3%).
   Edits outside the function: none (no data range, linkage or #include). */

//@ func_001718D0 0x1718d0
void func_0015FB70(Chara *c, u16 k);     /* tu_0015FB70.c */
extern f32 D_0039BF78;                   /* .sdata, 1.0f: scale of the sum of the radii */
extern u8 D_00363110[];                  /* .data: the effect record of Chara.f180 */

/* the effect parameter records at D_0039C4F0 + 0x10 (tu_00151020.c's Rec48 / FXT / fx) */
typedef struct { u8 b[0x48]; } MmRec48;
static inline MmRec48 *mmc_fx(MmRec48 *t, int i) {
    return t + i;
}
#define MMC_FXT ((MmRec48 *)((u8 *)D_0039C4F0 + 0x10))

/* members of Chara that are padding in types.h */
typedef struct {
    u8 pad000[0x150];
    f32 f150;           /* 0x150 */
    u8 pad154[0x17A - 0x154];
    u16 f17A;           /* 0x17A frames in a row in which it gave way */
    u8 pad17C[0x197 - 0x17C];
    union {
        u8 f197;
        struct {
            s8 b0 : 1;  /* 0x197: takes part in the test */
            s8 b1 : 1;  /* its body strikes its own side (func_001713B0) */
            s8 b2 : 1;  /* a ridden 0x3C one whose action strikes (third loop) */
            s8 b3 : 1;  /* its body strikes the others (func_00171540) */
        } b;
    } u;
} MmCol;
#define MMC(c) ((MmCol *)(c))

extern u8 D_004C2120[];
/* = ChList, which the unit defines further down */
typedef struct {
    Chara *e[160];
    u32 n;
} MmcList;
/* = mm_held, further down in the unit */
static inline int mmc_held(Chara *c) {
    return c->m.fA4 != NULL ? c->m.f95 < 0xFF : 0;
}
/* volatile: abs.s right after its lwc1 (as mm_abs) */
static inline f32 mmc_abs(f32 a) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}
static inline f32 mmc_wrap(f32 a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}
/* the side read first from o */
static inline int mmc_side(Chara *t, Chara *o) {
    u8 a = o->f154;
    return t->f154 == a;
}
/* k * v as an inline: the constant in $f0, the loaded value in $f1 (plain `0.5f * v`: swapped) */
static inline f32 mmc_mul(f32 k, f32 v) {
    return k * v;
}
static inline int mmc_run(Chara *c) {
    Mov *m = &c->m;
    if ((m->f30->f1C & 0x8000000) && !(m->f4C < 13.9999f)) {
        return 1;
    }
    return 0;
}
static inline int mmc_act(Chara *c) {
    u32 f = c->m.f30->f18;
    if ((f & 0x20) && (f & 0x800)) {
        return 1;
    }
    return 0;
}
/* who gives way when c and o overlap: 1 = o is pushed, 0 = c */
static inline int mmc_first(Chara *c, Chara *o) {
    if ((u32)(c->f118 - 0x3D) < 3) {
        return 1;
    }
    if ((u32)(o->f118 - 0x3D) < 3) {
        return 0;
    }
    if (c->b199_3) {
        return 1;
    }
    if (o->b199_3) {
        return 0;
    }
    if (c->f118 == 0x3C) {
        Chara *a = c->m.fAC;
        if (o->f118 == 0x3C) {
            Chara *b = o->m.fAC;
            if (!a) {
                return 0;
            }
            if (!b) {
                return 1;
            }
            if (a->f14E < 2) {
                if (b->f14E < 2) {
                    if (c->f180 == o->f180) {
                        return a->f14E == 0;
                    }
                    return c->f180 > o->f180;
                }
                return 1;
            }
            if (b->f14E < 2) {
                return 0;
            }
        }
        return 1;
    }
    if (o->f118 == 0x3C) {
        Chara *a = o->m.fAC;
        if (c->f118 == 0x3C) {
            Chara *b = c->m.fAC;
            if (!a) {
                return 0;
            }
            if (!b) {
                return 1;
            }
            if (a->f14E < 2) {
                if (b->f14E < 2) {
                    if (c->f180 == o->f180) {
                        return a->f14E == 0;
                    }
                    return c->f180 <= o->f180;
                }
                return 0;
            }
            if (b->f14E < 2) {
                return 1;
            }
        }
        return 0;
    }
    if (c->f14E < 2) {
        return 1;
    }
    if (o->f14E < 2) {
        return 0;
    }
    if (mmc_act(c)) {
        return 1;
    }
    if (mmc_act(o)) {
        return 0;
    }
    {
        u32 a = c->f1BA;
        u32 b = o->f1BA;
        if (a < b) {
            return 1;
        }
        if (a > b) {
            return 0;
        }
    }
    {
        Obj4F5940 *a = &D_004E5BE0.e[c->f178];
        Obj4F5940 *b = &D_004E5BE0.e[o->f178];
        u32 x = a->data[0x7B];
        u32 y = b->data[0x7B];
        if (x == y) {
            return MMC(c)->f150 < MMC(o)->f150;
        }
        return x > y;
    }
}

//== fix
void func_001718D0(void) {
    Vec p;
    Vec q;
    Vec d;
    MmcList l;
    f32 box[4];
    Chara *c;
    Chara *o;
    int i;
    u32 n;
    int k1 = (int)mmc_fx(MMC_FXT, 0xB3);
    int k2 = (int)mmc_fx(MMC_FXT, 0xB4);
    /* who takes part, and how */
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        MMC(c)->u.f197 = 0;
        c->b199_2 = 0;
        if (!c->b198_1 || !c->f11C || (c->m.f30->f18 & 0x200) || c->m.fA8 || mmc_held(c)
            || c->b19E_7 || c->b19C_7 || c->b19D_3) {
            continue;
        }
        MMC(c)->u.b.b0 = 1;
        if (c->f118 == 0x3C) {
            if (c->m.fAC && (c->m.f30->f1C & 0x8000000)) {
                MMC(c)->u.b.b2 = 1;
            }
        } else if (c->f118 < 0x3C) {
            if (c->f192) {
                MMC(c)->u.b.b3 = 1;
            } else if (!(c->m.f30->f18 & 0x8000000) && mmc_run(c)) {
                MMC(c)->u.b.b1 = 1;
            }
        }
    }
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        f32 e;
        f32 h;
        f32 rad;
        if (!MMC(c)->u.b.b0) {
            continue;
        }
        e = 22.0f + c->f114->f80.z;
        box[0] = c->f40.x - e;
        box[1] = c->f40.x + e;
        box[2] = c->f40.z - e;
        box[3] = c->f40.z + e;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        h = mmc_mul(0.5f, c->f114->f80.y);
        if ((u32)(c->f118 - 0x3D) < 3) {
            vu0CopyVector(&p, &c->f40);
        } else {
            vu0CopyVector(&p, &c->f90);
            p.y += h;
        }
        rad = c->f114->f80.z;
        for (n = 0; n < l.n; n++) {
            f32 oh;
            f32 r;
            f32 sum;
            f32 d2;
            f32 len;
            f32 push;
            o = l.e[n];
            if (o == c || !MMC(o)->u.b.b0 || o == c->m.fA8 || o->m.fA8 == c || o == c->m.fAC
                || o->m.fAC == c) {
                continue;
            }
            oh = mmc_mul(0.5f, o->f114->f80.y);
            if ((u32)(o->f118 - 0x3D) < 3) {
                vu0CopyVector(&q, &o->f40);
            } else {
                vu0CopyVector(&q, &o->f90);
                q.y += oh;
            }
            vu0SubVector(&d, &q, &p);
            if (c->f118 == 0x3C) {
                rad = func_00171860(mmc_wrap(vu0Micro30(d.x, d.z) - c->f50.y));
                r = o->f114->f80.z;
            } else if (o->f118 == 0x3C) {
                f32 a = vu0Micro30(-1.0f * d.x, -1.0f * d.z);
                a += 3.1415927f;
                if (a > 3.1415927f) {
                    a -= 6.2831855f;
                }
                r = func_00171860(mmc_wrap(a - o->f50.y));
            } else {
                r = o->f114->f80.z;
            }
            sum = D_0039BF78 * (rad + r);
            d2 = vu0Distance2XZ(&d, (void *)0x700000C0);
            if (!(d2 <= sum * sum) || !(mmc_abs(d.y) <= h + oh)) {
                continue;
            }
            if (MMC(c)->u.b.b3 && !o->b19F_3 && func_00171540(c, o, k2)) {
                continue;
            }
            if (MMC(c)->u.b.b1 && o->f118 < 0x3C && func_001713B0(c, o, k1)) {
                continue;
            }
            d.y = 0.0f;
            len = vu0Sqrt(d2);
            push = sum - len;
            vu0DivVector(&d, &d, len);
            if (mmc_first(c, o)) {
                vu0ScaleVector(&d, &d, push);
                vu0AddVector(&o->f90, &o->f90, &d);
                vu0SubVector(&o->f40, &o->f90, &o->f80);
            } else {
                vu0ScaleVector(&d, &d, -1.0f * push);
                vu0AddVector(&c->f90, &c->f90, &d);
                vu0SubVector(&c->f40, &c->f90, &c->f80);
                c->b199_2 = 1;
            }
            if (c->f118 == 0x3C && o->f14E < 2) {
                Chara *t = c->m.fAC;
                if (!t) {
                    t = c;
                }
                if (t->f14E >= 2 && mmc_side(t, o) && (c->m.f30->f18 & 0x80)) {
                    func_0015FB70(c, 9);
                    c->b19F_7 = 1;
                }
            }
        }
    }
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        f32 e;
        f32 h;
        f32 rad;
        if (c->b199_2) {
            MMC(c)->f17A++;
        } else {
            MMC(c)->f17A = 0;
        }
        if (!MMC(c)->u.b.b2 || c->f118 != 0x3C) {
            continue;
        }
        e = 50.0f + c->f114->f80.z;
        box[0] = c->f40.x - e;
        box[1] = c->f40.x + e;
        box[2] = c->f40.z - e;
        box[3] = c->f40.z + e;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        h = mmc_mul(0.5f, c->f114->f80.y);
        vu0CopyVector(&p, &c->f90);
        p.y += h;
        rad = mmc_mul(1.1f, c->f114->f80.z);
        for (n = 0; n < l.n; n++) {
            f32 oh;
            f32 sum;
            f32 d2;
            o = l.e[n];
            if (o == c || !MMC(o)->u.b.b0 || o->f118 >= 0x3C || o == c->m.fA8 || o->m.fA8 == c
                || o == c->m.fAC || o->m.fAC == c) {
                continue;
            }
            oh = mmc_mul(0.5f, o->f114->f80.y);
            vu0CopyVector(&q, &o->f90);
            q.y += oh;
            vu0SubVector(&d, &q, &p);
            sum = D_0039BF78 * (rad + o->f114->f80.z);
            d2 = vu0Distance2XZ(&d, (void *)0x700000C0);
            if (!(d2 <= sum * sum) || !(mmc_abs(d.y) <= h + oh)) {
                continue;
            }
            d.y = 0.0f;
            vu0Normalize(&d, &d);
            if (vu0InnerProduct(&d, &c->f70) < 0.75f) {
                continue;
            }
            if (func_00171650(c, o, (int)mmc_fx(MMC_FXT, D_00363110[c->f180]))) {
                if (c->m.f30->f18 & 0x80) {
                    func_0015FB70(c, 9);
                    c->b19F_7 = 1;
                }
                break;
            }
        }
    }
}
