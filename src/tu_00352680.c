/* tu_00352680: written from scratch as a staging file (batch 230). The file map's row
   0x352680-0x352ED0 (6 functions). Boundary: docs/notes/batch230.md, "Unit boundary:
   tu_003524F0 / tu_00352680".

   A pool of eight screen effects of 0x70 bytes (D_00614230): func_00352BB0 starts one for
   player p's character (its kind k picks the effect ids of D_0036FD40 / D_0036FD90): up to
   four effects at the character's screen position; func_00352E70 (each frame) moves each one
   along a cubic Bezier curve from there to the player's gauge on the screen (D_005BE100 /
   D_005BE0E0), starts the arrival effects and frees the slot (func_00352700).
   func_00352680 takes a free slot, func_00352B50 resets the pool.

   Data used:
     .data   0x36FD40-0x36FF30  D_0036FD40 (ids [5][4]), D_0036FD90 (base ids), six QVec[4]
                                control point tables D_0036FDB0 .. D_0036FEF0 - extern
     .sdata  0x39C320 / 0x39C328 the free count D_0039C320, the part list D_0039C328 - extern
     .sbss   0x39C844           the first free slot D_0039C844 - extern
     .bss    0x614230-0x6145B0  the pool D_00614230[8] - extern */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* Chara, QVec, D_00484350, D_004E2F70, func_00169350, func_00118BC0 */
#include "vu0.h"            /* vu0ApplyMatrix, vu0ScaleVector */
#include "effect.h"         /* func_001CE720, func_001CEB30, func_001CEF70 */

/* ---- types ---- */

/* a pool entry */
typedef struct {
    int f00;                /* 0x00 in use */
    f32 f04;                /* 0x04 the time: 1/18 a frame; 1 = arrived */
    u8 pad08[4];
    int h[4];               /* 0x0C the effect records (func_001CEB30) */
    u8 f1C;                 /* 0x1C the player */
    u8 f1D;                 /* 0x1D the kind (row of D_0036FD40; 5 = none) */
    u8 f1E;                 /* 0x1E the entry's own index */
    u8 pad1F;
    QVec pos[4];            /* 0x20 the effects' positions */
    QVec base;              /* 0x60 the start point */
} T3526E; /* 0x70 */

/* an effect record (func_001CEB30's 0x120 record) */
typedef struct {
    u8 pad00[0x34];
    u32 f34;                /* 0x34 flags (0x400: end) */
} T3526Fx;

/* the curve's four control points */
typedef struct {
    QVec r[4];
} T3526Mat;

/* ---- data (all extern) ---- */

extern T3526E D_00614230[8];        /* .bss */
extern u32 D_0039C844;              /* .sbss the first free slot */
extern int D_0039C320;              /* .sdata the free slots (8) */
extern u8 D_0039C328[7];            /* .sdata the character parts of the start effects */
extern int D_0036FD40[5][4];        /* .data the effect ids per kind (0x17E: none) */
extern int D_0036FD90[];            /* .data the start effect id per kind */
extern QVec D_0036FDB0[4];          /* .data the middle control points: mode 0 */
extern QVec D_0036FDF0[4];
extern QVec D_0036FE30[4];          /* player 0 */
extern QVec D_0036FE70[4];
extern QVec D_0036FEB0[4];          /* player 1 */
extern QVec D_0036FEF0[4];
extern int D_005BE100[][4];         /* .bss the gauge points per player: x */
extern int D_005BE0E0[][4];         /* .bss y (twice) */
extern QVec D_004C4230[4];          /* .bss the screen matrices of player 0 / 1 */
extern QVec D_004C4470[4];

/* ---- prototypes ---- */

void func_00352B50(void);
void func_00352BB0(int p, int k);
void func_00352E70(void);

/* the effect id i of kind k (the u8 index: the original's `andi 0xFF`) */
static inline int T3526_ID(int k, u8 i)
{
    return D_0036FD40[k][i];
}

/* ---- functions ---- */

/* take a free entry (NULL: none); the search indexes the pool by the global itself */
//@ func_00352680 0x352680
static T3526E *func_00352680(void)
{
    T3526E *e = NULL;

    if (D_0039C844 < 8) {
        e = &D_00614230[D_0039C844];
        e->f00 = 1;
        D_0039C320--;
        for (; D_0039C844 < 8; D_0039C844++) {
            if (D_00614230[D_0039C844].f00 == 0) {
                break;
            }
        }
    }
    return e;
}

/* free entry e (`>=`: the compare as a value in v1, `<=` gives `sltu at`) */
//@ func_00352700 0x352700
static void func_00352700(T3526E *e)
{
    if (e != NULL) {
        e->f00 = 0;
        if (D_0039C844 >= e->f1E) {
            D_0039C844 = e->f1E;
        }
        D_0039C320++;
    }
}

/* one frame of entry e: the control points copied with vu0CopyVector and the matrix with
   vu0CopyMatrix (the original's lq / sq through a2..t1); v, w, m, m2 declared in that order
   for the stack layout */
//@ func_00352740 0x352740
static void func_00352740(T3526E *e)
{
    QVec v;
    QVec w;
    T3526Mat m;
    T3526Mat m2;
    u32 i;

    for (i = 0; i < 4; i++) {
        f32 t;
        f32 u;

        if (T3526_ID(e->f1D, i) == 0x17E) {
            continue;
        }
        t = e->f04;
        t = (1.0f > t) ? t : 1.0f;
        u = 1.0f - t;
        w.x = u * u * u;
        w.y = 3.0f * t * u * u;
        w.z = 3.0f * t * t * u;
        w.w = t * t * t;
        vu0CopyVector(&m.r[0], &e->base);
        if (!(D_004E2F70[0] & 2)) {
            vu0CopyVector(&m.r[1], &D_0036FDB0[i]);
            vu0CopyVector(&m.r[2], &D_0036FDF0[i]);
        } else if (e->f1C == 0) {
            vu0CopyVector(&m.r[1], &D_0036FE30[i]);
            vu0CopyVector(&m.r[2], &D_0036FE70[i]);
        } else if (e->f1C == 1) {
            vu0CopyVector(&m.r[1], &D_0036FEB0[i]);
            vu0CopyVector(&m.r[2], &D_0036FEF0[i]);
        }
        m.r[3].x = D_005BE100[e->f1C][i];
        m.r[3].y = D_005BE0E0[e->f1C][i] / 2;
        m.r[3].z = 0.0f;
        m.r[3].w = 1.0f;
        vu0CopyMatrix(&m2, &m);
        vu0ApplyMatrix(&e->pos[i], &m2, &w);
    }
    e->f04 += 1.0f / 18.0f;
    if (e->f04 < 1.0f) {
        return;
    }
    SPR(int, 0xD60) = 6;
    for (i = 0; i < 4; i++) {
        int id;

        if (e->h[i] == 0) {
            continue;
        }
        if (e->f04 >= 20.0f / 18.0f) {
            ((T3526Fx *)e->h[i])->f34 |= 0x400;
            e->h[i] = 0;
        }
        id = T3526_ID(e->f1D, i);
        if (id != 0x17E) {
            v.x = D_005BE100[e->f1C][i];
            v.y = D_005BE0E0[e->f1C][i] / 2;
            v.z = 0.0f;
            v.w = 1.0f;
            func_001CE720(id + 1, &v, NULL, 0x200);
        }
    }
    SPR(int, 0xD60) = 0;
    if (e->f04 >= 25.0f / 18.0f) {
        func_00352700(e);
    }
}

/* reset the pool (index loop: the pointer IV in s0, i in s1) */
//@ func_00352B50 0x352B50
void func_00352B50(void)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        T3526E *e = &D_00614230[i];

        func_00118BC0(e, sizeof(T3526E));
        e->f1E = i;
        e->f1C = 2;
        e->f1D = 5;
    }
}

/* start the effects of kind k for player p's character. The two tests as if-blocks (early
   returns move the epilogue's lwc1 restores, guide section 6), the locals at the top in this
   order and the matrix pointer set in the loop's for-init (the original's LICM'd address) */
//@ func_00352BB0 0x352BB0
void func_00352BB0(int p, int k)
{
    Chara *c = &D_00484350[p];
    T3526E *e = func_00352680();
    u32 j;
    int base;
    int id;
    QVec *pos;
    QVec *m1;
    u32 i;

    if (e != NULL) {
        e->f1C = p;
        e->f1D = k;
        e->f04 = 0.0f;
        if (c->f11C != 0) {
            base = D_0036FD90[k];
            SPR(int, 0xD60) = 0;
            for (j = 0; j < 7; j++) {
                func_001CEF70(base, c, D_0039C328[j], 0x208);
            }
            func_001CEF70(base + 1, c, 0, 0x208);
            func_001CEF70(base + 2, c, 0xB, 0x208);
            for (i = 0, m1 = D_004C4470; i < 4; i++) {
                id = T3526_ID(k, i);
                if (id != 0x17E) {
                    QVec *m;

                    pos = &e->pos[i];
                    m = (QVec *)func_00169350(c, 10);

                    if (p == 1) {
                        vu0ApplyMatrix(pos, m1, &m[3]);
                    } else {
                        vu0ApplyMatrix(pos, D_004C4230, &m[3]);
                    }
                    vu0ScaleVector(pos, pos, 1.0f / pos->w);
                    pos->x -= 1792.0f;
                    pos->y -= 1936.0f;
                    pos->z = 0.0f;
                    vu0CopyVector(&e->base, pos);
                    SPR(int, 0xD60) = 0xE;
                    e->h[i] = func_001CEB30(id, pos, NULL, 0x201);
                } else {
                    e->h[i] = 0;
                }
            }
        }
    }
}

/* each frame: run the entries in use (index loop) */
//@ func_00352E70 0x352E70
void func_00352E70(void)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        if (D_00614230[i].f00 != 0) {
            func_00352740(&D_00614230[i]);
        }
    }
    SPR(int, 0xD60) = 0;
}
