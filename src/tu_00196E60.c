#include "common.h"
#include "types.h"
#include "vu0.h"
#include "macros.h"
#include "model.h"        /* ModelInst2 */
#include "MiniMap.h"      /* func_00218550 (batch 87) */
#include "StgTexture.h"   /* func_001FC9F0, func_001FE9B0, func_001FEA60 */
#include "ObjAction.h"    /* func_002BB610 / 0x2BB640 / 0x2BB7B0 */
#include "tu_00196E60.h"   /* the unit's own functions other units call */

/* tu_00196E60 (0x196E60-0x197AB0): the stage's object tables. Its .bss is one block,
   D_004DDFC0 (0xAF0 bytes, cleared by func_00197860; GameState D_004DEAB0 follows):
   the stage pack's tables, counters, the two matrix tables, and the object slots. */

typedef enum { T196_0 } T196Idx;    /* batch 97: the loop counter (guide §6 "Loop pragmas as plain C" (A)) */
typedef struct { QVec m[4]; } T196Mat;
/* the stage pack: a count and offsets from its start (made pointers by func_00197860) */
typedef struct { u32 n; u32 p[5]; } T196Pack;
typedef struct {
    u32 n;              /* 0x000 number of entries of the tables below */
    u16 *f04;           /* 0x004 per entry: id */
    QVec *f08;          /* 0x008 per entry: position */
    f32 *f0C;           /* 0x00C per entry */
    u8 *f10;            /* 0x010 per entry */
    u32 f14;            /* 0x014 = n (func_001FEA60's first argument) */
    u32 f18;            /* 0x018 counter while f2C is set */
    u32 f1C;            /* 0x01C counter while f2C is set */
    u32 f20;            /* 0x020 number of stage objects (func_00196F70) */
    u32 f24;            /* 0x024 counter */
    u32 f28;            /* 0x028 counter */
    u32 f2C;            /* 0x02C 1 while func_00196EE0 runs from func_00197860 */
    T196Mat a[2][10];   /* 0x030 */
    T196Mat b[2][10];   /* 0x530 */
    Obj70 *fA30[4];     /* 0xA30 D_004DE9F0 */
    Obj70 *fA40[4];     /* 0xA40 D_004DEA00 */
    Obj70 *fA50[32];    /* 0xA50 D_004DEA10 */
    f32 fAD0[2][3];     /* 0xAD0 D_004DEA90 */
    ModelInst2 *fAE8;   /* 0xAE8 D_004DEAA8 the model of func_00197370 (tu_001E2F60.c) */
    Obj70 *fAEC;        /* 0xAEC D_004DEAAC its object (the first with f68 >= 0xC) */
} T196Mats; /* 0xAF0 */
extern T196Mats D_004DDFC0;
#define T196 D_004DDFC0
#define T196V ((T196Mats *)&D_004DDFC0)   /* cast view: member offsets stay in the displacement */

extern void (*D_0036DFA0[])(Obj70 *o, f32 f);   /* .data draw table (tu_00300360.c) */

void func_001FE660(int id, QVec *v, f32 f, int k);  /* StgTexture (asm) */
void func_00204F90(Obj70 *o, f32 f);                /* tu_00204B00 (asm) */
void func_00208170(void);                           /* tu_002081B0 (asm) */
void func_00208180(void);                           /* tu_002081B0 (asm) */
int func_00208210(int id);                          /* tu_002081B0 (asm) */
void func_00208970(Obj70 *o, ModelInst2 *m);        /* tu_00208760 (asm) */
void func_00208B40(void);                           /* tu_00208B40 (asm) */
void func_00208B50(u32 a, u32 b);                   /* tu_00208B40 (asm) */
void func_002109D0(void);                           /* tu_002106E0 (asm) */
void func_00210A30(u32 a, u32 b);                   /* tu_002106E0 (asm) */
void func_00250850(void);                           /* (asm) */
void func_002508E0(void);                           /* (asm) */
void func_00250DB0(void);                           /* (asm) */
void func_00250E00(void);                           /* (asm) */
void func_00250E60(void);                           /* (asm) */

//@ func_00196E60 0x196e60
static u16 func_00196E60(int i) {
    return T196.f04[i];
}

//@ func_00196E80 0x196e80
QVec *func_00196E80(int i) {
    return &T196.f08[i];
}

//@ func_00196EA0 0x196ea0
static f32 func_00196EA0(int i) {
    return T196.f0C[i];
}

//@ func_00196EC0 0x196ec0
static u8 func_00196EC0(int i) {
    return T196.f10[i];
}

//@ func_00196EE0 0x196ee0
void func_00196EE0(void) {
    u32 i;
    for (i = 0; i < T196.n; i++) {
        func_001FE660(func_00196E60(i), func_00196E80(i), func_00196EA0(i), func_00196EC0(i));
    }
}

//@ func_00196F70 0x196f70
u32 func_00196F70(void) {
    return T196.f20;
}

//@ func_00196F80 0x196f80
int func_00196F80(void) {
    return T196.f20++;
}

//@ func_00196FA0 0x196fa0
int func_00196FA0(void) {
    return T196.f24;
}

//@ func_00196FB0 0x196fb0
int func_00196FB0(void) {
    if (T196.f2C) {
        return T196.f18++;
    }
    return T196.f24++;
}

//@ func_00197000 0x197000
int func_00197000(void) {
    return T196.f28;
}

//@ func_00197010 0x197010
int func_00197010(void) {
    if (T196.f2C) {
        return T196.f1C++;
    }
    return T196.f28++;
}

//@ func_00197060 0x197060
int func_00197060(void) {
    return T196.f2C;
}

/* ---- the stage's two matrix tables, D_004DDFC0.a[k] / .b[k] (10 each per stage side k;
   Stage.c calls func_00197070(k)); the getters index them by the scratchpad word 0x88C */
void *func_002210F0(int a, int i);                              /* StgAmbient, parked */
void func_001434E8(void *d, void *s, void *a, void *b);         /* libvu0_00142E30 (gcc) */
void func_001435A8(void *d, void *s, void *a, void *b, void *c); /* libvu0_00142E30 (gcc) */
#define T196_SPR ((void *)0x700000C0)

/* batch 97: the enum counter keeps the constant-init guard while a / b stay pointer IVs; the
   matrix declared second (m) gets the lower stack slot */
//@ func_00197070 0x197070
void func_00197070(int k) {
    T196Mat v;
    T196Mat m;
    T196Idx i;
    T196Mat *a;
    T196Mat *b;
    void *p;
    a = D_004DDFC0.a[k];
    b = D_004DDFC0.b[k];
    for (i = 0; i < 10; i++, a++, b++) {
        p = func_002210F0(1, i);
        func_001434E8(&v, (u8 *)D_0039C640 + 0x10, T196_SPR, T196_SPR);
        func_001435A8(&m, func_002210F0(2, i), T196_SPR, T196_SPR, p);
        vu0MulMatrix(a, &m, &v);
        func_001435A8(b, T196_SPR, T196_SPR, T196_SPR, p);
    }
}

//@ func_001971B0 0x1971B0
T196Mat *func_001971B0(void) {
    return D_004DDFC0.b[SPR(int, 0x88C)];
}

//@ func_001971E0 0x1971E0
T196Mat *func_001971E0(void) {
    return D_004DDFC0.a[SPR(int, 0x88C)];
}

/* the draw distances of mode k: entry (k == 3 || k == 4), far ones for k == 2 / 3 (Stage.c).
   The entry through the cast view T196V (0xAD0 stays in the displacement) and a pointer local */
//@ func_00197210 0x197210
void func_00197210(int mode, f32 f) {
    int k = (0x18 >> mode) & 1;
    f32 *r = T196V->fAD0[k];
    f32 sq = f * f;
    r[0] = sq;
    if ((0xC >> mode) & 1) {
        r[1] = 1000000.0f;
        r[2] = 400000000.0f;
    } else {
        r[1] = 0.01f * sq;
        r[2] = 4.0f * sq;
    }
}

//@ func_001972A0 0x1972a0
f32 func_001972A0(int i) {
    return T196.fAD0[SPR(int, 0x88C)][i];
}

/* put o into a free slot of fA30 (1) or 0 when all 4 are used (StgTexture.c) */
//@ func_001972D0 0x1972d0
int func_001972D0(Obj70 *o) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (T196.fA30[i] == NULL) {
            T196.fA30[i] = o;
            return 1;
        }
    }
    return 0;
}

//@ func_00197320 0x197320
int func_00197320(Obj70 *o) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (o == T196.fA30[i]) {
            T196.fA30[i] = NULL;
            return 1;
        }
    }
    return 0;
}

//@ func_00197370 0x197370
void func_00197370(ModelInst2 *m) {
    u32 n = func_00196F70();
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i;
    for (i = 0; i < n; i++, o++) {
        if (o->f68 >= 0xC) {
            T196.fAE8 = m;
            T196.fAEC = o;
            return;
        }
    }
}

//@ func_001973E0 0x1973e0
void func_001973E0(void) {
    T196.fAE8 = NULL;
    T196.fAEC = NULL;
}

//@ func_00197400 0x197400
void func_00197400(void) {
    Obj70 *o;
    u32 i;
    if (D_004E2F70[0] & 0x100000) {
        if (T196.fAE8) {
            func_00208970(T196.fAEC, T196.fAE8);
        }
    } else {
        for (i = 0; i < 4; i++) {
            o = T196.fA30[i];
            if (o) {
                if (o->f6B < 0x8FU && D_00484350[o->f6B].b198_3) {
                    func_001FC9F0((o - SPR(Obj70 *, 0x1D0)) / sizeof(Obj70), SPR(int, 0x88C));
                    func_00204F90(o, 0.15f);
                } else {
                    D_0036DFA0[o->f68](o, 1.0f);
                }
            }
        }
    }
}

//@ func_00197570 0x197570
void func_00197570(Obj70 *o) {
    Obj70 **pp = T196.fA40;
    int i;
    for (i = 0; i < 4; i++, pp++) {
        if (*pp == NULL) {
            *pp = o;
            break;
        }
    }
}

//@ func_001975B0 0x1975b0
void *func_001975B0(int i) {
    Obj70 *o = T196.fA40[i];
    if (o == NULL) {
        return NULL;
    }
    return (u8 *)o + 0x40;
}

//@ func_001975E0 0x1975e0
void func_001975E0(Obj70 *o) {
    Obj70 **pp = T196.fA50;
    int i;
    for (i = 0; i < 32; i++, pp++) {
        if (*pp == NULL) {
            *pp = o;
            break;
        }
    }
}

/* call MiniMap's func_00218550 for the idle objects of the fA50 list (up to the first NULL) */
static inline int t196_idle(Obj70 *o) { return !(o->f69 & 7); }
//@ func_00197620 0x197620
void func_00197620(void) {
    Obj70 **pp = T196.fA50;
    int i;
    for (i = 0; i < 32; i++, pp++) {
        if (!*pp) {
            break;
        }
        if (t196_idle(*pp)) {
            func_00218550((u8 *)*pp + 0x40);
        }
    }
}

/* save the objects' f69 bytes to p (0x2800 bytes, zero-filled); returns the end */
//@ func_00197690 0x197690
u8 *func_00197690(u8 *p) {
    u32 n = func_00196F70();
    u32 i;      /* declared before o: o gets the lower register (a1) */
    Obj70 *o;
    func_00250850();
    o = SPR(Obj70 *, 0x1D0);
    for (i = 0; i < n; i++, o++) {
        *p++ = o->f69;
    }
    for (; i < 0x2800; i++) {
        *p++ = 0;
    }
    func_002508E0();
    return p;
}

/* load them back (objects whose id func_00208210 accepts keep theirs) */
//@ func_00197790 0x197790
u8 *func_00197790(u8 *p) {
    u32 n = func_00196F70();
    u32 i;      /* declared before o: o gets the lower register (s2) */
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    for (i = 0; i < n; i++, o++) {
        if (func_00208210(o->f54)) {
            p++;
        } else {
            o->f69 = *p++;
        }
    }
    for (; i < 0x2800; i++) {
        p++;
    }
    return p;
}

//@ func_00197850 0x197850
static void func_00197850(void) {
}

//@ func_00197860 0x197860
static void func_00197860(T196Pack *h) {
    u32 i;
    func_00118BC0(&T196, sizeof(T196Mats));
    for (i = 0; i < h->n; i++) {
        h->p[i] += (u32)h;
    }
    T196.n = *(u32 *)h->p[0];
    T196.f04 = (u16 *)h->p[1];
    T196.f08 = (QVec *)h->p[2];
    T196.f0C = (f32 *)h->p[3];
    T196.f10 = (u8 *)h->p[4];
    T196.f14 = T196.n;
    if (D_004E2DC0[0] == 2) {
        T196.f18 = 40000;
        T196.f1C = 5000;
        func_001FEA60(1200, T196.f18, T196.f1C);
    } else {
        T196.f2C = 1;
        func_00196EE0();
        T196.f2C = 0;
        func_001FEA60(T196.f14, T196.f18, T196.f1C);
    }
}

//@ func_00197980 0x197980
void func_00197980(void) {
    func_001FE9B0();
    func_00208170();
    func_00250DB0();
    func_002BB610();
    func_00197850();
    func_00208B40();
    func_002109D0();
}

//@ func_001979D0 0x1979d0
void func_001979D0(T196Pack *h) {
    func_00197860(h);
    func_002BB640();
    func_00250E60();
    func_00208180();
}

//@ func_00197A10 0x197a10
void func_00197A10(T196Pack *h) {
    u32 i;
    for (i = 0; i < h->n; i++) {
        h->p[i] += (u32)h;
    }
    func_00208B50(h->p[0], h->p[2]);
    func_00210A30(h->p[1], h->p[3]);
    if (D_004E2DC0[0] != 2) {
        func_00197860((T196Pack *)h->p[4]);
    }
    func_002BB7B0();
    func_00250E00();
    func_00208180();
}
