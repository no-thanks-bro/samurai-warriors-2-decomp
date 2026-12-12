/* tu_002ECBE0: written from scratch in staging (batch 182, harness only). The file map's row
   0x2ECBE0-0x2ED2E0 (6 functions); boundary: docs/notes/batch182.md, "Unit boundary".

   A pool of 48 trails (D_005CFB10, 0x110 each): every trail keeps the last n (1..16)
   positions of a moving matrix (its translation row at 0x30) in a ring buffer. effect.c and
   tu_00257480.c use it: func_002ECBE0 clears the pool, func_002ECC40 takes a free trail
   (returns its index, 0x30 = none), func_002ECD50 gives it back, func_002ECDB0 adds the
   current position when the matrix moved at least 1.0, func_002ECEE0 / func_002ED0E0 write
   one packet per segment (effect.c's VU1 programs through func_001D30C0 / 30F0 and
   func_001D3300 / 3330).

   Data: the unit's .sbss (0x39C754-0x39C75C) and .bss (0x5CFB10-0x5D2E10) stay extern. */

#include "common.h"
#include "macros.h"         /* MIN / MAX */
#include "types.h"          /* QVec, func_00118BC0 */
#include "vu0.h"

/* ---- types ---- */

/* one trail (0x110) */
typedef struct {
    u32 idx;            /* 0x00 its own index in the pool */
    int used;           /* 0x04 */
    u8 cur;             /* 0x08 newest point */
    u8 n;               /* 0x09 ring size (1..16) */
    u8 fill;            /* 0x0A points in use */
    u8 padB[5];
    QVec p[16];         /* 0x10 the ring */
} T2ECTrail;

/* ---- data ---- */

extern int D_0039C754;              /* .sbss free trails */
extern u32 D_0039C758;              /* .sbss lowest free index */
extern T2ECTrail D_005CFB10[0x30];  /* .bss the pool */

/* ---- callees ---- */

u32 *func_001D30C0(u32 *p, u32 *q);     /* effect.c */
u32 *func_001D30F0(u32 *p);             /* effect.c */
u32 *func_001D3300(u32 *p, u32 *q);     /* effect.c */
u32 *func_001D3330(u32 *p);             /* effect.c */

/* ---- this unit ---- */

void func_002ECBE0(void);
int func_002ECC40(u8 k, void *m);
void func_002ECD50(u32 idx);
void func_002ECDB0(u32 idx, void *m);
u32 *func_002ECEE0(u32 *p, void *v, u32 idx, f32 f);
u32 *func_002ED0E0(u32 *p, void *v, u32 idx, f32 f);

//@ func_002ECBE0 0x2ecbe0
void func_002ECBE0(void) {
    u32 i;
    D_0039C758 = 0;
    D_0039C754 = 0x30;
    for (i = 0; i < 0x30; i++) {
        func_00118BC0(&D_005CFB10[i], sizeof(T2ECTrail));
        D_005CFB10[i].idx = i;
    }
}

/* the ring size is clamped to 1..16 as `(k <= 0 ? 1 : k)` (bgtz to the k path; MIN / MAX of
   macros.h give other branches); the result 0x30 is preset (one exit) */
//@ func_002ECC40 0x2ecc40
int func_002ECC40(u8 k, void *m) {
    T2ECTrail *t;
    u32 i;
    int r = 0x30;
    if (D_0039C758 < 0x30) {
        t = &D_005CFB10[D_0039C758];
        t->used = 1;
        t->n = (k <= 0 ? 1 : k) < 0x10 ? (k <= 0 ? 1 : k) : 0x10;
        t->cur = 0;
        t->fill = 0;
        D_0039C754--;
        for (i = 0; i < t->n; i++) {
            vu0CopyVector(&t->p[i], (u8 *)m + 0x30);
        }
        r = t->idx;
        for (; D_0039C758 < 0x30; D_0039C758++) {
            if (D_005CFB10[D_0039C758].used == 0) {
                break;
            }
        }
    }
    return r;
}

//@ func_002ECD50 0x2ecd50
void func_002ECD50(u32 idx) {
    T2ECTrail *t;
    if (idx < 0x30) {
        t = &D_005CFB10[idx];
        t->used = 0;
        if (D_0039C758 >= t->idx) {
            D_0039C758 = t->idx;
        }
        D_0039C754++;
    }
}

/* the copy's source is spelt through an integer, `(u32)m + 0x30`: the original computes
   m + 0x30 a second time instead of keeping the first one (two pointer spellings are merged
   by MWCC); `n > fill + 1 ? ...` puts fill + 1 / n in a0 / v1 (MIN gave them swapped) */
//@ func_002ECDB0 0x2ecdb0
void func_002ECDB0(u32 idx, void *m) {
    T2ECTrail *t;
    if (idx < 0x30) {
        t = &D_005CFB10[idx];
        if (vu0Distance((u8 *)m + 0x30, &t->p[t->cur]) >= 1.0f) {
            t->cur++;
            if (t->cur >= t->n) {
                t->cur = 0;
            }
            t->fill = t->n > t->fill + 1 ? t->fill + 1 : t->n;
            vu0CopyVector(&t->p[t->cur], (void *)((u32)m + 0x30));
        } else if (t->fill > 1) {
            t->fill--;
        }
    }
}

/* two packet words */
static inline u32 *t2ec_w2(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}

/* The two draw functions (twins: K = 3 or 16, effect.c's two VU1 kick pairs): one packet per
   segment of the ring, newest first - DMA cnt + VIF UNPACK of three qwords {f, f / n / K, ?,
   f} (the fading width), the point, (older - newer) / K; f drops by f / n per segment.
   Declaration order i, a, b sets their registers (s4 / s3 / s2); the (int) of the u8 ring
   size keeps the conversion signed (cvt.s.w without the unsigned fix-up). */
#define T2EC_DRAW(NAME, K, KICK, END)                                       \
u32 *NAME(u32 *p, void *v, u32 idx, f32 f) {                                \
    T2ECTrail *t;                                                           \
    u32 i;                                                                  \
    int a, b;                                                               \
    f32 s;                                                                  \
    QVec c, d;                                                              \
    QVec *q;                                                                \
    if (idx < 0x30 && !(f <= 0.01f)) {                                      \
        t = &D_005CFB10[idx];                                               \
        a = t->cur;                                                         \
        b = a - 1;                                                          \
        s = f / (int)t->n;                                                  \
        c.w = f;                                                            \
        c.x = f;                                                            \
        c.y = s / (K);                                                      \
        if (b < 0) {                                                        \
            b = t->n - 1;                                                   \
        }                                                                   \
        for (i = 0; i < t->fill; i++) {                                     \
            if (a < 0) {                                                    \
                a = t->n - 1;                                               \
            } else if (b < 0) {                                             \
                b = t->n - 1;                                               \
            }                                                               \
            vu0SubVector(&d, &t->p[b], &t->p[a]);                           \
            vu0ScaleVector(&d, &d, 1.0f / (K));                             \
            p = t2ec_w2(p, 0x10000003, 0);                                  \
            p = t2ec_w2(p, 0x11000000, 0x6C038000);                         \
            q = (QVec *)p;                                                  \
            vu0CopyVector(q++, &c);                                         \
            vu0CopyVector(q++, &t->p[a]);                                   \
            vu0CopyVector(q++, &d);                                         \
            p = KICK((u32 *)q, v);                                          \
            p = END(p);                                                     \
            c.x -= s;                                                       \
            c.w -= s;                                                       \
            a--;                                                            \
            b--;                                                            \
        }                                                                   \
    }                                                                       \
    return p;                                                               \
}

//@ func_002ECEE0 0x2ecee0
T2EC_DRAW(func_002ECEE0, 3.0f, func_001D30C0, func_001D30F0)

//@ func_002ED0E0 0x2ed0e0
T2EC_DRAW(func_002ED0E0, 16.0f, func_001D3300, func_001D3330)
