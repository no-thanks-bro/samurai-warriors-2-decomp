/* func_002AF950 (0x2AF950, 0xA70, tu_002AF810) - PARKED, batch 263 Part C: best 81.1% (153 bad,
   comp 666 vs orig 666) against the unit as it is; the same version scores 82.1% (145 bad) with
   func_002AF8E0 / func_002AF920 static in the unit: MWCC then keeps s (o + 0xD0) in t2 and the
   flag lit in t3 across those two calls, as the original does. Make both static together with
   this function's match (they stay global while this asm function calls them).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002AF810.c --variants nonmatching/tu_002AF810/func_002AF950.c --short
   The per-character light set-up (caller tu_00167600's func_00168AD0, asm): the direction set
   c0 / d1 / d2 and the colour set a0 / a1 / a2 + amb go to func_001434E8 / func_001435A8 for the
   model's per-frame block (o->f11C[SPR 0x150]) and for each linked model o->lk[i] whose bits 0
   and 2 of +0x2DC are set. d1 / a1: the stage-part record D_005E0B80[o->fD5] (its XZ distance
   fall-off over 500, clamped with min.s / max.s); d2 / a2: the flash D_005C1D00; amb: 242.25
   (bit 7 of +0x19C with f15A 3), x3 clamped to 255 (bit 7 with f15A 0 / 1), blended towards the
   buff colours D_0036CB60.. by a phase of o->f138 (e[o->f178].fBC bits 0x08 / 0x10 / 0x20 << 24
   and GameState pl[].f1C bit 8), or towards D_0036CBB0 by a triangle wave of o->f138 % 32 (bit 1
   of +0x19C). MWCC numbers bitfields from bit 0: the original's bit 7 is b19C_7.
   Class: [order] / registers only (every instruction is there). tools/regwhatif.py: "no
   renumbering: the interference graph differs". Residual:
   (1) vu0ScaleVector / vu0CopyVector(&a1, &D_00369B80, ..): the original has &D_00369B80 in v1
       and &a1 in v0, ours the other way (also with QVec dir[3] / col[3] arrays);
   (2) the bit 7 value c (s8 local; re-narrowed `dsll32 24; dsra32 24` as the original) is v1 in
       the original and the e->fBC value v0 at the buff block; ours c v0, fBC v1, so the four
       flags are one register off (ours a2 / a1 / v1 / a0 for a1 / a0 / v0 / v1) and the blend
       index j is v0 instead of a2;
   (3) FPR: the loop's step (1.0f / n) in f4 and x in f3, swapped (regwhatif: number step after x).
   Tried (8 runs, about 80 versions): stack declaration order (descending = the frame; ascending
   66%), (s8) casts, s8 / int c, a ternary for the pl index (adds `andi 0xFF`) vs if / else,
   three forms of the "on" test (if / else, goto to a shared on = 0, an inline with returns: the
   same), four forms of `f15A == 0 || == 1` (only `(k = o->f15A) == 0 || k == 1` keeps both
   branches; the others give sltiu or an andi), five forms of the bit 1 test (only the
   materialised `on = c != 0` gives the sltu), arrays for the six vectors, x / step declaration
   order, separate float locals for the flash and the wave, direct bit reads instead of c
   (81.8%), opt_rebuildconditionals off, the 57-pragma sweep (nothing).
   Leads: (2) is the largest (about 60 of the bad rows): c as a block-local of the else block, or
   the whole buff part as a static inline taking (o, e) with its own locals; (1) the order of the
   two address computations: an inline / macro whose source operand comes first, or a pointer
   local for D_00369B80. */
//@ func_002AF950 0x2AF950

/* a model's per-frame block (0xD0; tu_001E2F60.c's E2Pk): the two light matrices */
typedef struct {
    u8 pad00[0x40];
    f32 l0[4][4];       /* 0x40 light directions */
    f32 l1[4][4];       /* 0x80 light colours */
    u32 fC0[4];         /* 0xC0 */
} T2AFPk; /* 0xD0 */

/* a stage-part record of tu_002F3C20 (D_005E0B80[255], 0x40) */
typedef struct {
    u8 pad00[0xC];
    u8 f0C;             /* 0x0C used */
    u8 pad0D[0x23];
    QVec f30;           /* 0x30 position */
} T2AFPart;

/* Chara (types.h) + 0xD0 */
typedef struct {
    u8 pad00[5];
    u8 f05;             /* 0x05 stage-part record, 0xFF = none */
    u8 pad06[0x17];
    u8 f1D;             /* 0x1D ambience light set */
    u8 pad1E[0x22];
} T2AFSub; /* 0x40 */

/* Chara + 0x2D4: four linked models */
typedef struct {
    void *pk;           /* 0x00 their per-frame blocks (T2AFPk) */
    u8 pad04[4];
    s8 b08_0 : 1;       /* 0x08 */
    s8 b08_1 : 1;
    s8 b08_2 : 1;
    s8 b08_3 : 1;
    s8 b08_4 : 1;
    s8 b08_5 : 1;
    s8 b08_6 : 1;
    s8 b08_7 : 1;
    u8 pad09[0x70 - 9];
} T2AFLink; /* 0x70 */

/* the character (types.h Chara) as this function sees it */
typedef struct {
    u8 pad000[0x40];
    QVec f40;           /* 0x040 */
    u8 pad050[0x40];
    QVec f90;           /* 0x090 position */
    u8 pad0A0[0x30];
    T2AFSub sub;        /* 0x0D0 */
    u8 pad110[0xC];
    void *f11C;         /* 0x11C the model's per-frame blocks (T2AFPk) */
    u8 pad120[0x18];
    int f138;           /* 0x138 frame counter */
    u8 pad13C[0x12];
    u8 f14E;            /* 0x14E side */
    u8 pad14F[0xB];
    u8 f15A;            /* 0x15A */
    u8 f15B;            /* 0x15B */
    u8 pad15C[0x1C];
    s16 f178;           /* 0x178 index into D_004E5BE0.e[] */
    u8 pad17A[0x22];
    s8 b19C_0 : 1;      /* 0x19C */
    s8 b19C_1 : 1;
    s8 b19C_2 : 1;
    s8 b19C_3 : 1;
    s8 b19C_4 : 1;
    s8 b19C_5 : 1;
    s8 b19C_6 : 1;
    s8 b19C_7 : 1;
    u8 pad19D[0x2D4 - 0x19D];
    T2AFLink lk[4];     /* 0x2D4 */
} T2AFChr;

/* a D_004E5BE0.e[] record (Obj4F5940, 0xC0) */
typedef struct {
    u8 pad00[0xB8];
    u32 fB8;            /* 0xB8 flags */
    u32 fBC;            /* 0xBC flags */
} T2AFE;

/* GameState.pl[] (types.h GsPlayer has pads at 0x1C..0x3F), a cast view as ItemModel.c's */
typedef struct {
    u8 pad00[0x1C];
    u32 f1C;            /* 0x1C buff flags */
    u8 pad20[0x28];
} T2AFPl; /* 0x48 */
typedef struct {
    u8 pad0[0x4340];
    T2AFPl pl[2];
} T2AFGs;
#define T2AF_GS ((T2AFGs *)&D_004DEAB0)

extern T2AFPart D_005E0B80[];           /* .bss (tu_002F3C20) */
extern QVec D_00369B80;                 /* .data (StgAmbient.c) */
extern QVec D_0036CB60;                 /* .data: the buff colours */
extern QVec D_0036CB70;
extern QVec D_0036CB80;
extern QVec D_0036CB90;
extern int D_0036CB9C[];                /* .data: [n] = the period for n buffs (0x36CBA0..) */
extern QVec D_0036CBB0;                 /* .data */
void func_001434E8(void *, void *, void *, void *);
void func_001435A8(void *, void *, void *, void *, void *);

static inline f32 t2af_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t2af_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline int t2af_on(T2AFE *e, int m, T2AFChr *o, s8 c) {
    int k;
    if (m) {
        if (e->fBC & 0x38000000) {
            return 1;
        }
        if (c) {
            k = o->f15B;
        } else {
            k = o->f14E;
        }
        if (T2AF_GS->pl[k].f1C & 8) {
            return 1;
        }
    } else if (e->fBC & 0x38000000) {
        return 1;
    }
    return 0;
}
#define T2AF_MIN(a, b) ((a) > (b) ? (b) : (a))
//== best

void func_002AF950(T2AFChr *o)
{
    QVec d2;
        QVec d1;
        QVec c0;
        QVec a2;
        QVec a1;
        QVec a0;
        QVec amb;
        QVec tv;
        QVec u;
        f32 w[4];
        QVec q;
    T2AFSub *s;
    T2AFPart *r;
    QVec *p;
    T2AFE *e;
    T2AFPk *b;
    T2AFFlash *fl;
    int lit;
    int on;
    int m;
    s8 c;
    int k;
    int fa, fb, fc, fd;
    int n, i, j, per, t;
    f32 f, ph, step, x, v;
    f32 g, h;

    lit = 0;
    s = &o->sub;
    c = o->b19C_7;
    if (c && o->f15A == 3) {
        lit = 1;
    }
    if (o->f11C != NULL) {
        func_002AF8E0(&c0, &a0, s->f1D);
        if (s->f05 != 0xFF) {
            r = &D_005E0B80[o->sub.f05];
            if (r->f0C) {
                p = &r->f30;
            } else {
                p = NULL;
            }
            if (p != NULL) {
                vu0SubVector(&d1, &o->f40, p);
                d1.y = 0.0f;
                if (o->f14E < 2) {
                    f = vu0DistanceXZ(&d1, (void *)0x700000C0);
                    f = (500.0f - f) / 500.0f;
                    f = t2af_max(0.0f, t2af_min(1.0f, f));
                    vu0ScaleVector(&a1, &D_00369B80, f);
                } else {
                    vu0CopyVector(&a1, &D_00369B80);
                }
                vu0Normalize(&d1, &d1);
            }
        } else {
            d1.x = 0.0f;
            d1.y = 0.0f;
            d1.z = 0.0f;
            d1.w = 0.0f;
            a1.x = 0.0f;
            a1.y = 0.0f;
            a1.z = 0.0f;
            a1.w = 1.0f;
        }
        fl = &D_005C1D00;
        if (!(D_004E2F70[0] & 0x800000) && !(D_004E2F70[0] & 0x2000000)) {
            if (fl->n > 0) {
                vu0SubVector(&tv, &o->f90, &fl->pos);
                f = vu0Distance(&tv, (void *)0x700000C0);
                if (f > 0.0001f) {
                    vu0DivVector(&tv, &tv, f);
                }
                x = 0.0f;
                if (fl->r > f) {
                    x = 1.0f - f / fl->r;
                }
                x = x * ((f32)fl->left / (f32)fl->n);
                vu0CopyVector(&d2, &tv);
                vu0ScaleVector(&a2, &fl->col, 128.0f * x);
            } else {
                d2.x = 0.0f;
                d2.y = 0.0f;
                d2.z = 0.0f;
                d2.w = 0.0f;
                a2.x = 0.0f;
                a2.y = 0.0f;
                a2.z = 0.0f;
                a2.w = 1.0f;
            }
        } else {
            d2.x = 0.0f;
            d2.y = 0.0f;
            d2.z = 0.0f;
            d2.w = 0.0f;
            a2.x = 0.0f;
            a2.y = 0.0f;
            a2.z = 0.0f;
            a2.w = 1.0f;
        }
        if (lit) {
            amb.x = 242.25f;
            amb.y = 242.25f;
            amb.z = 242.25f;
            amb.w = 1.0f;
        } else {
            func_002AF920(&amb, s->f1D);
            if (!(D_004E2F70[0] & 0x800000) && !(D_004E2F70[0] & 0x2000000)) {
                c = o->b19C_7;
                if (c && ((k = o->f15A) == 0 || k == 1)) {
                    amb.x = amb.x * 3.0f;
                    amb.x = T2AF_MIN(255.0f, amb.x);
                    amb.y = amb.y * 3.0f;
                    amb.y = T2AF_MIN(255.0f, amb.y);
                    amb.z = amb.z * 3.0f;
                    amb.z = T2AF_MIN(255.0f, amb.z);
                } else {
                    e = (T2AFE *)&D_004E5BE0.e[o->f178];
                    m = e->fB8 & 0xC;
                    if (m) {
                        if (e->fBC & 0x38000000) {
                            on = 1;
                        } else {
                            if (c) {
                                k = o->f15B;
                            } else {
                                k = o->f14E;
                            }
                            if (T2AF_GS->pl[k].f1C & 8) {
                                on = 1;
                            } else {
                                goto off;
                            }
                        }
                    } else if (e->fBC & 0x38000000) {
                        on = 1;
                    } else {
                    off:
                        on = 0;
                    }
                    if (on) {
                        if (m) {
                            fa = e->fBC & 0x8000000;
                            fb = e->fBC & 0x10000000;
                            fd = e->fBC & 0x20000000;
                            if (c) {
                                k = o->f15B;
                            } else {
                                k = o->f14E;
                            }
                            if (T2AF_GS->pl[k].f1C & 8) {
                                fc = 1;
                            } else {
                                fc = 0;
                            }
                        } else {
                            fa = e->fBC & 0x8000000;
                            fb = e->fBC & 0x10000000;
                            fc = 0;
                            fd = e->fBC & 0x20000000;
                        }
                        n = 0;
                        if (fa) {
                            n++;
                        }
                        if (fb) {
                            n++;
                        }
                        if (fc) {
                            n++;
                        }
                        if (fd) {
                            n++;
                        }
                        if (n != 0) {
                            per = D_0036CB9C[n];
                            ph = (f32)(o->f138 % per) / (f32)per;
                            step = 1.0f / (f32)n;
                            x = 0.0f;
                            for (i = 0; i < n; i++) {
                                if (ph > x && ph <= x + step) {
                                    v = 2.0f * ((ph - x) / step);
                                    w[i] = v;
                                    if (v > 1.0f) {
                                        w[i] = 2.0f - v;
                                    }
                                } else {
                                    w[i] = 0.0f;
                                }
                                x += step;
                            }
                            j = 0;
                            if (fa) {
                                vu0SubVector(&u, &D_0036CB60, &amb);
                                vu0ScaleVector(&u, &u, w[j++]);
                                vu0AddVector(&amb, &amb, &u);
                            }
                            if (fb) {
                                vu0SubVector(&u, &D_0036CB70, &amb);
                                vu0ScaleVector(&u, &u, w[j++]);
                                vu0AddVector(&amb, &amb, &u);
                            }
                            if (fc) {
                                vu0SubVector(&u, &D_0036CB90, &amb);
                                vu0ScaleVector(&u, &u, w[j++]);
                                vu0AddVector(&amb, &amb, &u);
                            }
                            if (fd) {
                                vu0SubVector(&u, &D_0036CB80, &amb);
                                vu0ScaleVector(&u, &u, w[j++]);
                                vu0AddVector(&amb, &amb, &u);
                            }
                        }
                    } else {
                        c = o->b19C_1;
                        on = c != 0;
                        if (on) {
                            t = o->f138 % 32;
                            if (t > 16) {
                                t = 32 - t;
                            }
                            f = (f32)t / 16.0f;
                            if (c) {
                                vu0SubVector(&q, &D_0036CBB0, &amb);
                                vu0ScaleVector(&q, &q, f);
                                vu0AddVector(&amb, &amb, &q);
                            }
                        }
                    }
                }
            }
        }
        b = &((T2AFPk *)o->f11C)[*(int *)0x70000150];
        func_001434E8(b->l0, &c0, &d1, &d2);
        func_001435A8(b->l1, &a0, &a1, &a2, &amb);
        for (i = 0; i < 4; i++) {
            if (o->lk[i].b08_0 && o->lk[i].b08_2) {
                b = &((T2AFPk *)o->lk[i].pk)[*(int *)0x70000150];
                func_001434E8(b->l0, &c0, &d1, &d2);
                func_001435A8(b->l1, &a0, &a1, &a2, &amb);
            }
        }
    }
}

