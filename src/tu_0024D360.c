/* tu_0024D360: written from scratch in staging (batch 242). The file map's rows tu_0024D360
   (0x24D360-0x24D480) and tu_0024D480 (0x24D480-0x24DAA0) as one file (7 functions, no data
   of its own); boundary: docs/notes/batch242.md, "Unit boundary".

   Two item effects of a character that rain effect objects around it:
   - func_0024D360 (tu_00151020's func_0015AEF0) starts the first one from an item record t:
     the effect record index c->f183 = t->f18, the kind bit b19D_6 (t->f2C bit 0) or b19D_7,
     and the time c->f15E by the level bits;
   - func_0024D9A0 (tu_00151020's func_0015EE50) drops one object every 16 frames of the time
     while it runs: func_0024D480 (b19D_6: from above and behind, aimed at a point in front)
     or func_0024D7D0 (falling straight down);
   - func_0024DA00 / func_0024DA10 (func_0015AEF0) set the record indices c->f1CC / c->f1CE
     of the second one, which func_0024DA20 (func_0015EE50) runs every 16 battle frames
     (D_0039C4C8) until the index is -1.
   The objects are tu_00151020's effect parameter records (0x48 bytes at D_0039C4F0 + 0x10)
   started through MotionManager's func_001776A0 / tu_001B2E80's func_001B3410. */

#include "common.h"
#include "types.h"          /* Chara, QVec, D_0039C4F0, D_0039C4C8, func_002EACD0 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0ScaleVector, vu0AddVector, vu0SubVector, vu0Normalize */
#include "MotionManager.h"  /* Eff, func_001776A0 */

/* ---- types ---- */

/* the item record the start functions read (tu_00151020's func_0015AEF0 passes it) */
typedef struct {
    u8 pad00[0x18];
    u8 f18;             /* 0x18 effect record index */
    u8 pad19[3];
    u16 f1C;            /* 0x1C flags (2: the long times) */
    u8 pad1E[0x2C - 0x1E];
    u32 f2C;            /* 0x2C flags (1: kind of the rain; 0x20 / 0x10: level) */
} T24DItem;

/* an effect parameter record (0x48) at D_0039C4F0 + 0x10 (tu_00151020.c's Rec48) */
typedef struct {
    u8 pad00[0x1A];
    u8 f1A;             /* 0x1A sound id, 0xFF = none */
    u8 pad1B[0x48 - 0x1B];
} T24DFx;

#define T24D_FXT ((T24DFx *)((u8 *)D_0039C4F0 + 0x10))

/* the index is added inside the inline (two addiu: + 0x10, + k * 0x48; tu_00151020.c's fx) */
inline T24DFx *t24d_fx(T24DFx *t, int k) {
    return &t[k];
}

/* the record indices of the second effect (Chara 0x1CC / 0x1CE, -1 = off) */
#define T24D_F1CC(c) (*(s16 *)((u8 *)(c) + 0x1CC))
#define T24D_F1CE(c) (*(s16 *)((u8 *)(c) + 0x1CE))

/* ---- functions of other units ---- */

int func_0015E9D0(int *out, int id);                /* tu_00151020.c */
void func_001B3410(Eff *e, void *a, QVec *b, QVec *c, Chara *o);    /* tu_001B2E80 (asm) */

inline u32 t24d_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* ---- functions ---- */

//@ func_0024D360 0x24D360
void func_0024D360(Chara *c, T24DItem *t) {
    c->f183 = t->f18;
    if (t->f2C & 1) {
        c->b19D_6 = 1;
        c->b19D_7 = 0;
    } else {
        c->b19D_6 = 0;
        c->b19D_7 = 1;
    }
    if (t->f1C & 2) {
        if (t->f2C & 0x20) {
            c->f15E = 0x180;
        } else if (t->f2C & 0x10) {
            c->f15E = 0x120;
        } else {
            c->f15E = 0xC0;
        }
    } else {
        if (t->f2C & 0x20) {
            c->f15E = 0x190;
        } else if (t->f2C & 0x10) {
            c->f15E = 0x140;
        } else {
            c->f15E = 0xF0;
        }
    }
}

//@ func_0024D480 0x24D480
static void func_0024D480(Chara *c, int k) {
    int id;
    QVec p;
    QVec q;
    QVec d;
    T24DFx *r = t24d_fx(T24D_FXT, k);
    vu0ScaleVector(&d, &c->f70, -400.0f);
    p.x = (f32)(t24d_rand() % 100) - 50.0f;
    p.z = (f32)(t24d_rand() % 100) - 50.0f;
    p.y = 0.0f;
    p.w = 0.0f;
    p.y -= 400.0f;
    vu0AddVector(&d, &d, &c->f40);
    vu0AddVector(&p, &p, &d);
    vu0ScaleVector(&d, &c->f70, 600.0f);
    q.x = (f32)(t24d_rand() % 400) - 200.0f;
    q.z = (f32)(t24d_rand() % 400) - 200.0f;
    q.y = 0.0f;
    q.w = 0.0f;
    vu0AddVector(&d, &d, &c->f40);
    vu0AddVector(&q, &q, &d);
    vu0SubVector(&d, &q, &p);
    vu0Normalize(&d, &d);
    if (r->f1A != 0xFF) {
        func_0015E9D0(&id, r->f1A);
        func_002EACD0(id, 0, &p);
    }
    func_001B3410(func_001776A0(), r, &p, &d, c);
}

//@ func_0024D7D0 0x24D7D0
static void func_0024D7D0(Chara *c, int k) {
    int id;
    QVec q;
    QVec d;
    T24DFx *r = t24d_fx(T24D_FXT, k);
    vu0ScaleVector(&d, &c->f70, 300.0f);
    q.x = (f32)(t24d_rand() % 800) - 400.0f;
    q.z = (f32)(t24d_rand() % 800) - 400.0f;
    q.y = 0.0f;
    q.w = 0.0f;
    vu0AddVector(&d, &d, &c->f40);
    vu0AddVector(&q, &q, &d);
    if (r->f1A != 0xFF) {
        func_0015E9D0(&id, r->f1A);
        func_002EACD0(id, 0, &q);
    }
    func_001B3410(func_001776A0(), r, &q, &c->f70, c);
}

//@ func_0024D9A0 0x24D9A0
void func_0024D9A0(Chara *c) {
    if ((u16)c->f15E % 16 == 0) {
        if (c->b19D_6) {
            func_0024D480(c, c->f183);
        } else {
            func_0024D7D0(c, c->f183);
        }
    }
}

//@ func_0024DA00 0x24DA00
void func_0024DA00(Chara *c, T24DItem *t) {
    T24D_F1CC(c) = t->f18;
}

//@ func_0024DA10 0x24DA10
void func_0024DA10(Chara *c, T24DItem *t) {
    T24D_F1CE(c) = t->f18;
}

//@ func_0024DA20 0x24DA20
void func_0024DA20(Chara *c) {
    int n = D_0039C4C8 + 1;
    if (T24D_F1CC(c) != -1 && (n & 0xF) == 0) {
        func_0024D480(c, T24D_F1CC(c));
    }
    if (T24D_F1CE(c) != -1 && (n & 0xF) == 0) {
        func_0024D7D0(c, T24D_F1CE(c));
    }
}
