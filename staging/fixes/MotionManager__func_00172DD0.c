/* func_00172DD0 (MotionManager, 0x5B0): MATCH, batch 314 (study).
   What it is: the hit pass of the characters: every attack in progress against the characters near
   it (blades, then body points), and the two players' attacks against the stage.

   Its caller is func_00177CB0 (this unit). No data range, linkage, #include or edit outside the
   function. Details: docs/notes/batch314.md, Part F. */

/* a blade record of a weapon (tu_00167600.c T167Rec): lit = bit 1 of 0x60 */
typedef struct {
    u8 pad00[0x60];
    s8 b60_0 : 1;
    s8 b60_1 : 1;
} MmBlade;
/* a weapon (Chara + 0x290, 0x70 each; tu_00167600.c T167Wpn) */
typedef struct {
    u8 pad00[0x4C];
    s8 b4C_0 : 1;
    s8 b4C_1 : 1;       /* lit */
    u8 pad4D[3];
    MmBlade *r50[2];    /* 0x50 */
    MmBlade *r58[2];    /* 0x58 */
    u8 pad60[0x10];
} MmWpn;
/* a body point (Chara + 0x450, 0x30 each; tu_00167600.c T167Fx) */
typedef struct {
    Vec f00;            /* 0x00 */
    Vec f10;            /* 0x10 the previous frame's */
    f32 f20;            /* 0x20 radius */
    s8 b24_0 : 1;       /* 0x24 on */
    u8 pad25[0xB];
} MmFx;
typedef struct {
    u8 pad000[0x290];
    MmWpn w[4];         /* 0x290 */
    MmFx fx[10];        /* 0x450 */
} MmChW;
#define MM_W(c) (((MmChW *)(c))->w)
#define MM_FX(c) (((MmChW *)(c))->fx)

int func_00152DA0(Chara *o, Chara *p, int a);           /* tu_00151020.c */
void func_00152080(Chara *o, int f);                    /* tu_00151020.c */
void func_00153420(Chara *o, Chara *p);                 /* tu_00151020.c */
int func_0016A820(MmWpn *w, Chara *o, Vec *out);        /* tu_00167600.c */
int func_0016A910(Chara *o, Vec *p, Vec *out, f32 r);   /* tu_00167600.c */
void func_00169A70(Chara *o, Chara *p, int k, int on, Vec *v); /* tu_00167600.c */
void func_0015FB90(Chara *o, Chara *p);                 /* tu_0015FB70 */
int func_001FB080(MmBlade *r, Chara *c, int a);         /* StgTexture.c */
int func_001FAEF0(SecHit *h, int a);                           /* StgTexture.c */

/* the rider of a horse (kind 0x3C, its link 0x28C), else the character itself */
static inline Chara *mm_rider(Chara *c) {
    Chara *p;
    if (c->f118 == 0x3C && (p = c->m.fAC) != NULL) {
        return p;
    }
    return c;
}

//@ func_00172DD0 0x172dd0
//== fix
void func_00172DD0(void) {
    s16 t;
    Vec v;
    ChList l;
    f32 box[4];
    MmHit h;
    int i;
    Chara *c;
    Chara *o;
    u32 n;
    int k;
    int j;
    MmFx *f;

    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        int a;
        f32 sc;
        f32 e;
        if (!c->b198_1 || !c->f11C) {
            continue;
        }
        a = (int)c->m.f30->f14;
        if (!a) {
            continue;
        }
        if (((Atk *)a)->f28 & 0x1000) {
            sc = 2.0f;
        } else {
            sc = 1.0f;
        }
        e = 500.0f + c->f114->f80.z;
        box[0] = c->f40.x - e;
        box[1] = c->f40.x + e;
        box[2] = c->f40.z - e;
        box[3] = c->f40.z + e;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        for (n = 0; n < l.n; n++) {
            int done = 0;
            o = l.e[n];
            if (!o->b198_1 || o == c || o->f154 == c->f154) {
                continue;
            }
            if (c->b19C_1 && o->b19C_1) {
                if (func_00152DA0(o, c, a) == 1) {
                    func_00152080(o, 1);
                    func_00152080(c, 1);
                    o->b19C_1 = 0;
                    c->b19C_1 = 0;
                    func_00153420(o, c);
                }
                continue;
            }
            if (func_0016ABA0(o, c, a, -1)) {
                continue;
            }
            for (k = 0; k < 2; k++) {
                MmWpn *w = &MM_W(c)[k];
                if (!done && w->b4C_1 && func_0016A820(w, o, &v)) {
                    Chara *p;
                    if (o->f118 == 0x3C) {
                        p = o->m.fAC;
                    } else {
                        p = o;
                    }
                    if (p) {
                        func_00169A70(c, p, a, func_00169C30(p, c, a, &v, &t, -1), &v);
                        func_002DCFC0(p, c, (Atk *)a, -1);
                        if (c->f14E < 2) {
                            func_0015FB90(c, p);
                        }
                    }
                    done = 1;
                }
            }
            if (!o->b198_1) {
                continue;
            }
            /* two steps: `f = MM_FX(c)` would be computed once before the list loop */
            f = (MmFx *)c;
            f = MM_FX(f);
            for (j = 0; j < 10; j++, f++) {
                if (!done && f->b24_0 && func_0016A910(o, &f->f00, &v, f->f20 * sc)) {
                    Chara *p = mm_rider(c);
                    Chara *q;
                    if (o->f118 == 0x3C) {
                        q = o->m.fAC;
                    } else {
                        q = o;
                    }
                    if (q) {
                        func_00169A70(p, q, a, func_00169C30(q, p, a, &v, &t, -1), &v);
                        func_002DCFC0(q, p, (Atk *)a, -1);
                        if (p->f14E < 2) {
                            func_0015FB90(p, q);
                        }
                    }
                    break;
                }
            }
        }
    }
    for (i = 0, c = D_00484350; i < 2; i++, c++) {
        int a;
        if (!c->b198_1 || !c->f11C) {
            continue;
        }
        a = (int)c->m.f30->f14;
        if (!a) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            MmWpn *w = &MM_W(c)[k];
            if (w->b4C_1) {
                for (j = 0; j < 2; j++) {
                    if (w->r50[j] && w->r50[j]->b60_1) {
                        func_001FB080(w->r50[j], c, a);
                    }
                }
                for (j = 0; j < 2; j++) {
                    if (w->r58[j] && w->r58[j]->b60_1) {
                        func_001FB080(w->r58[j], c, a);
                    }
                }
            }
        }
        for (f = MM_FX(c), k = 0; k < 10; k++, f++) {
            if (f->b24_0) {
                h.f0 = &f->f10;
                h.f4 = &f->f00;
                h.f8 = c;
                h.fC = f->f20;
                h.f10 = 0.0f;
                func_001FAEF0((SecHit *)&h, a);
            }
        }
    }
}
