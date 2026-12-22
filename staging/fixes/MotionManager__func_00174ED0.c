/* func_00174ED0 (MotionManager, 0x1AD0): MATCH, batch 312 (study).
   What it is: puts the characters to draw in order (one list, or one for each player) and decides
   which of them get a model, a simple model or none.

   Edits outside the function, needed before tools/check_fixes.py --apply (src/MotionManager.c):
   the draw-list entry has a float as its first word and is needed above func_00174150.
   1. The typedef MmDraw above func_00174150 becomes
        typedef struct {
            f32 f0;
            int f4;
            u8 pad8[8];
        } Mm10;
        typedef Mm10 MmDraw;
      followed by the externs D_004BCA00, D_004BC110, D_0039C4AC, D_0039C4B0, D_0039C4B4,
      D_0039C4C4, D_0039BF84 (from above func_00177750) and D_004BB820 (from above func_00178CC0).
   2. The typedef Mm10 above func_00177750 and the moved externs go away at their old places.
   No data range, linkage, prototype or #include. Global: its caller is func_00178440 (this unit).
   Details and the check: docs/notes/batch312.md, Part F. */

/* members of Chara that are padding in types.h */
typedef struct {
    u8 pad000[0x118];
    int f118;           /* 0x118 */
    u8 pad11C[0x1BD - 0x11C];
    u8 f1BD;            /* 0x1BD place in the draw list D_004BCA00 */
    u8 f1BE;            /* 0x1BE place in the list by importance */
    u8 pad1BF[0x1C8 - 0x1BF];
    f32 f1C8;           /* 0x1C8 the sort key of the draw lists */
} MmOrd;
#define MMO(c) ((MmOrd *)(c))
#define MMO_F118(c) (((MmOrd *)(c))->f118)      /* Chara.f118 read again (with c->f118 it is not) */
#define MMO_F150(c) (*(f32 *)(c)->pad150)       /* Chara 0x150: the nearer player's distance, squared */
/* the model instance Chara.f11C */
typedef struct {
    u8 pad000[0x20C];
    s8 b20C_0 : 1;
    s8 b20C_1 : 1;      /* 0x20C the simple model */
} MmInst;
/* the model resources (ModelManager.c, 0x150 each) */
typedef struct {
    u8 pad000[0xE8];
    int fE8;            /* 0x0E8 */
    u8 pad0EC[0x150 - 0xEC];
} MmRes;
extern MmRes D_0051F8A0[];      /* .bss */
extern int D_0039C4A0;          /* .sbss */
void func_00118740(int n, Mm10 *a);     /* tu_00118670: sorts by the key */
void func_001652F0(Chara *c);
void func_001D8280(Chara *c);
int func_00164F30(Chara *c, int k);     /* tu_00164810 (its T165Ch view) */

/* the key of a character with a 0x3C character: before those further away */
#define MMO_RIDE(c, o, d, far) do { \
    if (o) { \
        int k = (o)->f1BA; \
        if (k < 5) { \
            f32 r; \
            kind = (o)->f118; \
            r = (d) + (far) * (o)->f1BA; \
            return r + kind; \
        } \
        kind = (o)->f118; \
        return kind + k * ((far) + (d)); \
    } \
    return 4.0f * (far) + (d); \
} while (0)

/* the sort key of a character: d = its distance, side = the player's side */
static inline f32 mmo_key(Chara *c, int side, f32 d, f32 far) {
    Chara *o = c->m.fAC;
    int kind;
    int lv;
    if (D_004DEAB0.f44C0 & 2) {
        if ((c->f14E < 2 && side == c->f154) || (o && o->f14E < 2) || (u32)(c->f118 + -0x3Du) < 3) {
            return 0.0f;
        }
        lv = c->f1BA;
        if (c->f118 == 0x3C) {
            MMO_RIDE(c, o, d, far);
        }
        if (lv < 4) {
            if (side == c->f154) {
                return c->f118 + 2.0f * (far + d);
            }
            {
                f32 r = far + d;
                r += c->f118;
                return r;
            }
        }
        if (side == c->f154) {
            return c->f118 + 2.0f * (10.0f * (far + d));
        }
        return c->f118 + 10.0f * (far + d);
    }
    if (c->f14E < 2 || mmv_second(c) || (o && o->f14E < 2) || !((u32)(c->f118 + -0x3Du) > 2)
        || (c->b19C_7 && !c->f15A)) {
        return 0.0f;
    }
    lv = c->f1BA;
    if (c->f118 == 0x3C) {
        MMO_RIDE(c, o, d, far);
    }
    return MMO_F118(c) + lv * (far + d);
}

/* EE min.s / max.s, as fx_min / fx_max in effect.c */
static inline f32 mmo_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 mmo_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
#define MMO_NEAR(p, v) do { (p)->f0 = (v); (p)->f0 = mmo_max(near, (p)->f0); } while (0)

//@ func_00174ED0 0x174ed0
//== fix
void func_00174ED0(int n) {
    Mm10 list[143];
    f32 near;
    f32 far;
    Chara *p0;
    Chara *p1;
    Chara *c;
    Mm10 *p;
    Mm10 *q;
    int i;
    int cut;
    u32 lim;
    u32 made;
    int cnt;
    int two = (D_004E2F70[0] & 2) != 0;
    near = two ? 64.0f : 32.0f;
    far = two ? 4500.0f : 10000.0f;
    if (D_004E2F70[0] & 0x20000000) {
        near = 300.0f;
    }
    p0 = &D_00484350[0];
    if (!p0->b198_1) {
        p0 = NULL;
    }
    p1 = &D_00484350[1];
    if (!p1->b198_1) {
        p1 = NULL;
    }
    for (c = D_00484350, i = 0; i < 143; i++, c++) {
        if (c->b198_1) {
            c->b19C_4 = 0;
            MMV_1C0(c)[0] = far;
            MMV_1C0(c)[1] = far;
            c->b198_6 = 1;
            c->b198_7 = 1;
            c->b199_1 = 0;
            c->b199_0 = 0;
        }
    }
    if (two) {
        D_0039C4B0 = func_00174150(0, D_004BC110);
        for (p = D_004BC110, i = 0; i < D_0039C4B0; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = mmo_key(c, p0 ? p0->f154 : 3, MMV_1C0(c)[0], far);
            c->b198_6 = 0;
        }
        func_00118740(D_0039C4B0, D_004BC110);
        cut = 0;
        {
        u32 k;
        k = 0;
        for (p = D_004BC110, i = 0; i < D_0039C4B0; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = i;
            if (!D_0051F8A0[c->f118].fE8) {
                if (k > 5) {
                    p->f0 += 100.0f;
                    if (c->f11C) {
                        c->b199_0 = 1;
                    }
                    cut++;
                }
                k++;
            }
        }
        }
        func_00118740(D_0039C4B0, D_004BC110);
        D_0039C4B0 -= cut;
        D_0039C4B4 = func_00174150(1, D_004BB820);
        for (p = D_004BB820, i = 0; i < D_0039C4B4; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = mmo_key(c, p1 ? p1->f154 : 3, MMV_1C0(c)[1], far);
            c->b198_7 = 0;
        }
        func_00118740(D_0039C4B4, D_004BB820);
        cut = 0;
        {
        u32 k;
        k = 0;
        for (p = D_004BB820, i = 0; i < D_0039C4B4; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = i;
            if (!D_0051F8A0[c->f118].fE8) {
                if (k > 5) {
                    p->f0 += 100.0f;
                    if (c->f11C) {
                        c->b199_0 = 1;
                    }
                    cut++;
                }
                k++;
            }
        }
        }
        func_00118740(D_0039C4B4, D_004BB820);
        D_0039C4B4 -= cut;
        D_0039C4AC = 0;
        q = list;
        for (p = D_004BC110, i = 0; i < D_0039C4B0; i++, p++) {
            c = &D_00484350[p->f4];
            if (c->b198_1) {
                if (i < 15) {
                    q->f4 = c->f14E;
                    q++;
                    D_0039C4AC++;
                    c->b199_0 = 0;
                } else if (c->f11C && !c->b19F_0) {
                    c->b199_0 = 1;
                }
            }
        }
        for (p = D_004BB820, i = 0; i < D_0039C4B4; i++, p++) {
            c = &D_00484350[p->f4];
            if (c->b198_1) {
                if (i < 15) {
                    int j; int dup = 0;
                    for (j = 0; j < D_0039C4AC; j++) {
                        if (c->f14E == list[j].f4) {
                            dup = 1;
                        }
                    }
                    if (!dup) {
                        q->f4 = c->f14E;
                        q++;
                        D_0039C4AC++;
                    }
                    c->b199_0 = 0;
                } else if (c->f11C && !c->b19F_0) {
                    c->b199_0 = 1;
                }
            }
        }
        for (q = list, i = 0; i < D_0039C4AC; i++, q++) {
            c = &D_00484350[q->f4];
            c->b199_0 = 0;
            if (c->f14E < 2) {
                q->f0 = 0.0f;
            } else if (c->b198_6) {
                MMO_NEAR(q, MMV_1C0(c)[1]);
            } else if (c->b198_7) {
                MMO_NEAR(q, MMV_1C0(c)[0]);
            } else {
                MMO_NEAR(q, mmo_min(MMV_1C0(c)[0], MMV_1C0(c)[1]));
            }
        }
        func_00118740(D_0039C4AC, list);
    } else {
        D_0039C4AC = func_00174150(0, list);
        for (p = list, i = 0; i < D_0039C4AC; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = mmo_key(c, 3, MMV_1C0(c)[0], far);
        }
        func_00118740(D_0039C4AC, list);
    }
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (c->b198_1 && c->b199_0 && c->f11C) {
            func_001652F0(c);
            func_001D8280(c);
        }
    }
    {
        int a = 0;
        int b = 0;
        int h = 0;
        int y; int x; int z;
        u32 sum;
        if (SPR(u32, 0x168) < D_0039C4C4) {
            SPR(u32, 0x168)++;
        } else {
            SPR(u32, 0x168) = D_0039C4C4;
        }
        for (i = D_0039C4AC - 1, p = &list[i]; i >= 0; i--, p--) {
            c = &D_00484350[p->f4];
            if (!((u32)i > SPR(u32, 0x168))) {
                if (!D_0051F8A0[c->f118].fE8) {
                    if (c->f118 < 0x1C) {
                        a++;
                    } else {
                        b++;
                    }
                }
                if (MMO_F118(c) == 0x3C) {
                    h++;
                }
            }
            MMO(c)->f1BE = i;
        }
        if (two) {
            x = a * 2 - a;
            y = 0;
            z = 0;
        } else {
            x = a * 2;
            y = b * 2 - b;
            z = h * 2 - h;
        }
        sum = x + y + z;
        if (sum < SPR(u32, 0x168)) {
            lim = SPR(u32, 0x168) - sum;
            lim = lim > 2 ? lim : 2;
        } else {
            lim = 2;
        }
    }
    i = D_0039C4AC - 1;
    D_0039C4AC = 0;
    for (p = &list[i]; i >= 0; i--, p--) {
        c = &D_00484350[p->f4];
        if (lim < i) {
            if (c->f11C && !c->b19F_0 && !c->m.fA4) {
                func_001652F0(c);
                func_001D8280(c);
            }
            MMV_1BB(c)++;
        } else {
            if (i < 5 || c->f14E < 2 || mmv_second(c)) {
                c->f181 = 0;
            } else if (i < 15) {
                c->f181 = 1;
            } else {
                c->f181 = 2;
            }
            MMV_1BB(c) = 0;
            D_0039C4AC++;
        }
    }
    made = 0;
    cnt = 0;
    if (SPR(int, 0x174) && !D_0039BF80) {
        n = 1;
    }
    if (D_0039C4A0) {
        cnt = 7;
    }
    for (i = 0, p = list; i < (int)D_0039C4AC; i++, p++) {
        c = &D_00484350[p->f4];
        if (!c->f11C) {
            if (c->f118 >= 0x3C) {
                func_00164F30(c, D_0039BF80 != 0);
            } else if (c->m.fAC) {
                if (c->m.fAC->f11C) {
                    func_00164F30(c, D_0039BF80 != 0);
                }
            } else if (c->f1BA == 3) {
                func_00164F30(c, D_0039BF80 != 0);
            } else if (made < n) {
                func_00164F30(c, D_0039BF80 != 0);
                made++;
            }
        }
        if (c->f11C) {
            if (!D_0051F8A0[c->f118].fE8) {
                ((MmInst *)c->f11C)->b20C_1 = 0;
                c->b19C_4 = 0;
                cnt += 2;
            } else if (!two && cnt < (u32)D_0039BF84) {
                ((MmInst *)c->f11C)->b20C_1 = 0;
                cnt++;
            } else {
                ((MmInst *)c->f11C)->b20C_1 = 1;
            }
            if (p0) {
                MMO_F150(c) = vu0Distance2XZ(&p0->f40, &c->f40);
                if (p1) {
                    f32 d = vu0Distance2XZ(&p1->f40, &c->f40);
                    MMO_F150(c) = d > MMO_F150(c) ? MMO_F150(c) : d;
                }
            } else if (p1) {
                MMO_F150(c) = vu0Distance2XZ(&p1->f40, &c->f40);
            } else {
                MMO_F150(c) = 0.0f;
            }
            if (!two && c->b19C_7) {
                p->f0 = (c->f118 + 1) * (100.0f * far);
            } else if (c->f14E < 2) {
                p->f0 = 0.0f;
            } else if (c->f118 == 0x3C) {
                p->f0 = (c->f118 + 1) * far;
            } else if ((u32)c->f1BA < 5) {
                p->f0 = (c->f118 + 1) * (10.0f * far);
            } else {
                p->f0 = (0x80 - c->f118) * (10.0f * far);
            }
            MMO(c)->f1C8 = p->f0;
        }
    }
    {
        Mm10 *p; Mm10 *q;
        u32 m;
        m = D_0039C4AC;
        for (p = list, q = D_004BCA00, D_0039C4AC = 0, i = 0; i < m; i++, p++) {
            if (D_00484350[p->f4].f11C) {
                *q = *p;
                q++;
                D_0039C4AC++;
            }
        }
    }
    func_00118740(D_0039C4AC, D_004BCA00);
    if (two) {
        for (p = D_004BC110, i = 0; i < D_0039C4B0; i++, p++) {
            c = &D_00484350[p->f4];
            if (!c->b198_1 || !c->f11C) {
                p->f0 = 1000000.0f;
            } else {
                p->f0 = MMO(c)->f1C8;
            }
        }
        func_00118740(D_0039C4B0, D_004BC110);
        for (p = D_004BB820, i = 0; i < D_0039C4B4; i++, p++) {
            c = &D_00484350[p->f4];
            if (!c->b198_1 || !c->f11C) {
                p->f0 = 1000000.0f;
            } else {
                p->f0 = MMO(c)->f1C8;
            }
        }
        func_00118740(D_0039C4B4, D_004BB820);
    }
    for (i = 0, p = D_004BCA00; i < (int)D_0039C4AC; i++, p++) {
        MMO(&D_00484350[p->f4])->f1BD = i;
    }
}
