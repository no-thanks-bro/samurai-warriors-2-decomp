/* tu_0034A6A0: written from scratch as a staging file (batch 278). The file map's row
   tu_0034A6A0 (0x34A6A0-0x34B300, 6 functions), between src/tu_003498E0.c and the camera
   rows tu_0034B300 / tu_0034CB00 (staging/tu_0034B300.c). Boundary: docs/notes/batch278.md,
   "Unit boundary: tu_0034A6A0".

   An effect between the two players' characters when they stand close (effect.c calls
   func_0034A9B0 at its init, func_0034B080 per frame and func_0034AB30 when it draws): per
   player one record T34AEnt of D_005F3480[2] (0x380) with the partner it found
   (func_001516C0 within 300), four effects of kind 0x1B on parts of the two characters
   (func_001CEB30) and two animated quads (texture id 0x2D of effect.c's tables: D_003689F0
   TEX0, D_003781B0 columns / D_00378140 rows - effect.c's func_001CB930 is the UV twin).
   func_0034A960 ends one record (the effects get flag 8); func_0034B2C0 ends both (no caller).

   Data: .bss D_005F3480 (the records) and D_005F3B80 / B90 / BA0 (a GIF tag and two A+D
   words: TEX0_1, ALPHA_1), .sdata D_0039C30C / D_0039C310 (UV index per corner) and
   D_0039C314 (the parts), all extern; effect.c's .data / .rodata through externs. */

#include "common.h"
#include "types.h"          /* Chara, D_00484350, func_00169350, func_00118BC0 */
#include "macros.h"         /* SPR */
#include "vu0.h"
#include "effect.h"         /* func_001CEB30 */

/* ---- types ---- */

/* one corner of a quad: GIF-packed {ST, RGBA, XYZ} (effect.c's FxVtx order) */
typedef struct {
    f32 s;              /* 0x00 */
    f32 t;              /* 0x04 */
    u8 pad08[8];
    int c[4];           /* 0x10 RGBA */
    f32 x;              /* 0x20 */
    f32 y;              /* 0x24 */
    f32 z;              /* 0x28 */
    f32 w;              /* 0x2C */
} T34AVtx; /* 0x30 */

/* a quad packet: GIF tag + four corners */
typedef struct {
    u64 tag[2];         /* 0x00 */
    T34AVtx v[4];       /* 0x10 */
} T34APkt; /* 0xD0 */

/* one animated quad, a packet per scratchpad frame (SPR 0x150) */
typedef struct {
    f32 t;              /* 0x00 animation frame */
    u8 pad04[0xC];
    T34APkt p[2];       /* 0x10 */
} T34ASub; /* 0x1B0 */

/* an effect record of effect.c (func_001CEB30's result) as this file uses it */
typedef struct {
    u8 pad00[0x2C];
    int f2C;            /* 0x2C */
    u8 pad30[8];
    u32 f38;            /* 0x38 flags (8 = end) */
    u8 pad3C[0xF0 - 0x3C];
    void *fF0;          /* 0xF0 the position it follows */
} T34AFx;

/* an A+D word pair (the GIF tag and the two register words at D_005F3B80) */
typedef struct {
    u64 a;
    u64 b;
} T34AAd;

/* a player's record */
typedef struct {
    int f00;            /* 0x00 on */
    f32 f04;            /* 0x04 */
    Chara *f08;         /* 0x08 the partner */
    u8 pad0C[4];
    T34AFx *f10[4];     /* 0x10 the four effects */
    T34ASub s[2];       /* 0x20 */
} T34AEnt; /* 0x380 */

/* ---- data ---- */

extern T34AEnt D_005F3480[2];   /* .bss */
extern u64 D_005F3B80[2];       /* .bss GIF tag (NLOOP 2, A+D) */
extern u64 D_005F3B90[2];       /* .bss TEX0_1 */
extern u64 D_005F3BA0[2];       /* .bss ALPHA_1 */
extern u8 D_0039C30C[4];        /* .sdata s index per corner */
extern u8 D_0039C310[4];        /* .sdata t index per corner */
extern u8 D_0039C314[4];        /* .sdata the part per effect */
extern u64 D_003689F0[];        /* effect.c .data: TEX0 per texture id */
extern u8 D_00378140[];         /* effect.c .rodata: rows per texture id */
extern u8 D_003781B0[];         /* effect.c .rodata: columns per texture id */
extern u8 D_0035C750[];         /* .rodata the VU1 program (effect.c's D_0035C9F0 style) */

/* ---- other units ---- */

Chara *func_001516C0(Chara *o, f32 r);  /* tu_00151020: the nearest other character within r */
int func_00278060(Chara *c);            /* tu_00277F50 */

/* ---- this unit ---- */

static void func_0034A960(T34AEnt *e);

/* ======== tu_0034A6A0 (0x34A6A0-0x34B300) ======== */

/* start / move the four effects and step the two quads */
//@ func_0034A6A0 0x34a6a0
static void func_0034A6A0(T34AEnt *e, Chara *a, Chara *b)
{
    int cols = D_003781B0[0x2D];
    int rows = D_00378140[0x2D];
    u32 i;
    f32 uv[4];
    void *m[4];

    for (i = 0; i < 4; i++) {
        Chara *c = (i < 2) ? a : b;
        if (c->f11C != 0) {
            m[i] = func_00169350(c, D_0039C314[(int)i]);
            if (e->f10[i] == NULL) {
                SPR(int, 0xD60) = 0;
                e->f10[i] = (T34AFx *)func_001CEB30(0x1B, (u8 *)m[i] + 0x30, NULL, 1);
            } else {
                e->f10[i]->fF0 = (u8 *)m[i] + 0x30;
            }
        } else {
            func_0034A960(e);
        }
    }
    for (i = 0; i < 2; i++) {
        T34ASub *s = &e->s[i];
        T34APkt *p = &s->p[SPR(int, 0x150)];
        int n;
        int c;
        int r;
        s->t += 0.75f;
        if (s->t > (f32)(cols * rows)) {
            s->t = 0.0f;
        }
        n = (int)s->t;
        c = n % cols;
        r = n / cols;
        uv[0] = (f32)c / (f32)cols;
        uv[1] = (f32)r / (f32)rows;
        uv[2] = (f32)(c + 1) / (f32)cols;
        uv[3] = (f32)(r + 1) / (f32)rows;
        /* copied as words (lw / sw), not as floats */
        *(u32 *)&p->v[0].s = *(u32 *)&uv[D_0039C30C[0]];
        *(u32 *)&p->v[0].t = *(u32 *)&uv[D_0039C310[0]];
        *(u32 *)&p->v[1].s = *(u32 *)&uv[D_0039C30C[1]];
        *(u32 *)&p->v[1].t = *(u32 *)&uv[D_0039C310[1]];
        *(u32 *)&p->v[2].s = *(u32 *)&uv[D_0039C30C[2]];
        *(u32 *)&p->v[2].t = *(u32 *)&uv[D_0039C310[2]];
        *(u32 *)&p->v[3].s = *(u32 *)&uv[D_0039C30C[3]];
        *(u32 *)&p->v[3].t = *(u32 *)&uv[D_0039C310[3]];
    }
}

/* end the record: its effects get flag 8 */
//@ func_0034A960 0x34a960
static void func_0034A960(T34AEnt *e)
{
    u32 i;
    e->f08 = NULL;
    for (i = 0; i < 4; i++) {
        if (e->f10[i] != NULL) {
            e->f10[i]->f2C = 0;
            e->f10[i]->f38 |= 8;
            e->f10[i] = NULL;
        }
    }
    e->f00 = 0;
}

/* init: the A+D block and the quads' packets */
//@ func_0034A9B0 0x34a9b0
void func_0034A9B0(void)
{
    u32 i;
    T34AEnt *e;
    T34ASub *s;
    u32 j;
    u32 k;

    {
        /* the block through a pointer that is assigned three times (one pointer local per
           block or the arrays themselves fold the addresses into %lo); the tag word through
           an address-taken local: its unused frame slot is the original's 0x40 frame */
        T34AAd *t = (T34AAd *)&D_005F3B80;
        u64 tag = 0x1000000000008002;
        t->a = *(u64 *)&tag;
        t->b = 0xE;
        t = (T34AAd *)&D_005F3B90;
        t->a = D_003689F0[0x2D];
        t->b = 6;
        t = (T34AAd *)&D_005F3BA0;
        t->a = 0x8000000048;
        t->b = 0x42;
    }
    for (i = 0, e = D_005F3480; i < 2; i++, e++) {
        func_00118BC0(e, 0x380);
        for (j = 0; j < 2; j++) {
            s = &e->s[j];
            if (j == 1) {
                s->t = 2.0f;
            }
            for (k = 0; k < 2; k++) {
                T34APkt *p = &s->p[k];
                p->tag[0] = 0x302E400000008004;
                p->tag[1] = 0x412;
                p->v[0].y = -20.0f;
                p->v[1].y = 20.0f;
                p->v[2].y = -20.0f;
                p->v[3].y = 20.0f;
                p->v[0].c[0] = 0x80;
                p->v[0].c[1] = 0x40;
                p->v[0].c[2] = 0x40;
                p->v[0].c[3] = 0x80;
                p->v[1].c[0] = 0x80;
                p->v[1].c[1] = 0x40;
                p->v[1].c[2] = 0x40;
                p->v[1].c[3] = 0x80;
                p->v[2].c[0] = 0x80;
                p->v[2].c[1] = 0x40;
                p->v[2].c[2] = 0x40;
                p->v[2].c[3] = 0x80;
                p->v[3].c[0] = 0x80;
                p->v[3].c[1] = 0x40;
                p->v[3].c[2] = 0x40;
                p->v[3].c[3] = 0x80;
            }
        }
    }
}

/* two packet words (effect.c pk_w2) */
static inline u32 *t34a_w2(u32 *p, u32 a, u32 b)
{
    p[0] = a;
    p[1] = b;
    return p + 2;
}

/* the point outside the clip cube (|x|, |y|, |z| > w) */
static inline int t34a_out(QVec *v)
{
    f32 w = v->w;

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

/* func_0034AB30 (batch 290, study): vu0ApplyMatrix as an asm statement with its own operand
   list (d, m, v) and &v written in the call - the statement numbers &v before the camera
   matrix (the inline gave the two hoisted arguments the other registers, 97.9%; &v through
   a reused pointer q gave the registers but one schedule slot off, 99.4%). */
#define T34A_APPLY(d, m, v) __asm__ __volatile__(VU0_NR \
    "lqc2 $vf1, 0x0(%1)\n" \
    "lqc2 $vf2, 0x10(%1)\n" \
    "lqc2 $vf3, 0x20(%1)\n" \
    "lqc2 $vf4, 0x30(%1)\n" \
    "lqc2 $vf5, 0x0(%2)\n" \
    "vmulax.xyzw $ACC, $vf1, $vf5x\n" \
    "vmadday.xyzw $ACC, $vf2, $vf5y\n" \
    "vmaddaz.xyzw $ACC, $vf3, $vf5z\n" \
    "vmaddw.xyzw $vf6, $vf4, $vf5w\n" \
    "sqc2 $vf6, 0x0(%0)\n" \
    VU0_RE : : "r"(d), "r"(m), "r"(v) : "memory")

typedef struct { QVec r[4]; } T34AMat;

//@ func_0034AB30 0x34ab30
void func_0034AB30(void)
{
    int done;
    Chara *b;
    T34AEnt *e;
    u32 i;
    int ok;
    Chara *a;
    u32 *p;
    u32 j;
    u32 k;
    void *m[4];
    QVec v;
    QVec *q;

    p = SPR(u32 *, 0x158);
    done = 0;
    for (i = 0; i < 2; i++) {
        e = &D_005F3480[(int)i];
        a = &D_00484350[(int)i];
        if (a->b198_1) {
            b = e->f08;
            ok = b != NULL && a->f11C != 0 && b->f11C != 0 && func_00278060(a) != 0 &&
                 !a->b19C_1 && !b->b19C_1 && !(a->m.f30->f18 & 0x8000000) &&
                 !(b->m.f30->f18 & 0x8000000) && (a->m.f30->f18 & 0x400000) &&
                 (b->m.f30->f18 & 0x400000);
            if (ok) {
                m[0] = (u8 *)func_00169350(a, 0x13) + 0x30;
                m[1] = (u8 *)func_00169350(a, 0x12) + 0x30;
                m[3] = (u8 *)func_00169350(e->f08, 0x13) + 0x30;
                m[2] = (u8 *)func_00169350(e->f08, 0x12) + 0x30;
                for (k = 0; k < 4; k++) {
                    T34A_APPLY(&v, (u8 *)D_0039C4C0 + 0x180, m[k]);
                    if (t34a_out(&v)) {
                        ok = 0;
                        break;
                    }
                }
            }
        } else {
            ok = 0;
        }
        if (!ok) {
            func_0034A960(e);
        }
        if (e->f00 != 0) {
            if (!done) {
                done = 1;
                p = t34a_w2(p, 0x30000003, (u32)D_005F3B80);
                p = t34a_w2(p, 0x13000000, 0x51000003);
                p = t34a_w2(p, 0x50000000, (u32)D_0035C750);
                p = t34a_w2(p, 0x11000000, 0);
                p = t34a_w2(p, 0x10000000, 0);
                p = t34a_w2(p, 0, 0x14000000);
                p = t34a_w2(p, 0x10000004, 0);
                p = t34a_w2(p, 0x11000000, 0x6C040000);
                {
                    T34AMat *mm = (T34AMat *)p;
                    vu0CopyMatrix(mm++, (u8 *)D_0039C4C0 + 0x100);
                    p = (u32 *)mm;
                }
            }
            for (j = 0; j < 2; j++) {
                T34ASub *ss = &e->s[(int)j];
                T34APkt *pk = &ss->p[SPR(int, 0x150)];

                p = t34a_w2(p, 0x10000002, 0);
                p = t34a_w2(p, 0x11000000, 0x6C028000);
                q = (QVec *)p;
                if (j == 0) {
                    vu0CopyVector(q++, m[0]);
                    vu0CopyVector(q++, m[2]);
                } else {
                    vu0CopyVector(q++, m[1]);
                    vu0CopyVector(q++, m[3]);
                }
                p = (u32 *)q;
                p = t34a_w2(p, 0x3000000D, (u32)pk);
                p = t34a_w2(p, 0x11000000, 0x6C0D8002);
                p = t34a_w2(p, 0x10000000, 0);
                p = t34a_w2(p, 0, 0x17000000);
            }
        }
    }
    SPR(u32 *, 0x158) = p;
}

/* per frame: each player's partner and the record's start / end */
//@ func_0034B080 0x34b080
void func_0034B080(void)
{
    Chara *b = NULL;
    u32 i;
    Chara *a;
    T34AEnt *e;
    int ok;

    SPR(int, 0xD60) = 0;
    e = D_005F3480;
    for (i = 0; i < 2; i++, e++) {
        /* (int)i: the original multiplies i by 0x630 in each pass (no pointer IV) */
        a = &D_00484350[(int)i];
        if (a->b198_1 && b != &D_00484350[1]) {
            b = func_001516C0(a, 300.0f);
            ok = b != NULL && a->f11C != 0 && b->f11C != 0 && func_00278060(a) != 0 &&
                 !a->b19C_1 && !b->b19C_1 && !(a->m.f30->f18 & 0x8000000) &&
                 !(b->m.f30->f18 & 0x8000000) && (a->m.f30->f18 & 0x400000) &&
                 (b->m.f30->f18 & 0x400000);
            if (ok) {
                if (e->f08 == NULL) {
                    e->f08 = b;
                    e->f00 = 1;
                    e->f04 = 1.0f;
                    func_0034A6A0(e, a, b);
                } else if (e->f08 != b) {
                    e->f08 = b;
                    func_0034A6A0(e, a, b);
                } else {
                    func_0034A6A0(e, a, b);
                }
            } else if (e->f08 != NULL) {
                func_0034A960(e);
            }
        }
    }
}

/* end both records (no caller) */
//@ func_0034B2C0 0x34b2c0
void func_0034B2C0(void)
{
    u32 i;
    for (i = 0; i < 2; i++) {
        func_0034A960(&D_005F3480[i]);
    }
}
