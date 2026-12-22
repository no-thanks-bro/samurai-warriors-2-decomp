/* StgAmbient.c -- 0x21E350-0x221B50 (24 functions, 0x3800 bytes; the one-function row tu_00221AA0,
   the fog colour packet func_00221AA0, joined as its tail in batch 255). Written as a staging file
   (batch 88), promoted in batch 89.
   The stage ambience: the LINKDATA file D_0039C640 (one per stage, six in game mode 3) holds a
   light direction, a default parameter set and two alternative sets (AmbSet: six vectors) and
   three sub-sets (AmbSub: four vectors). 30 parameter slots, each with six vectors
   D_0058EF30[k][i] (the current value), D_0058FA70[k][i] (the step towards a target),
   D_0058E3F0[k][i] (the copy the other units read through func_002210F0), the slot's step rate
   D_0058E260[i] / progress D_0058E2E0[i] / busy flag D_00590630[i] / dirty flag D_005905B0[i],
   and per-slot colours D_0058F4D0[i] (floats) / D_0058E370[i] (bytes, = 128 * float).
   All functions in C (func_0021F9B0 last, batch 313).
   Notes: docs/notes/batch88.md, docs/notes/batch93.md (func_0021FE00), docs/notes/batch307.md
   (func_0021EB30). */

#include "common.h"
#include "types.h"
#include "macros.h"
#include "linkdata.h"       /* func_001026A0, func_00102E90, func_00102FD0 */
#include "effect.h"         /* func_001CEB30 */
#include "SecretsScene.h"   /* func_001FA700 */
#include "vu0.h"
#include "StgAmbient.h"     /* what other units use of this unit (batch 89) */
#include "tu_00342260.h"    /* func_00343660 (batch 173) */
#include "tu_002E9440.h"    /* func_002E9E20 */
#include "tu_00346AD0.h"    /* func_00346AD0 / 6AE0 / 7440 (batch 179) */

/* ---- the ambience file (types.h: `extern struct Obj1E8 *D_0039C640;`, tu_001E2F60.c reads
   f10 through its own one-member definition) ---- */
typedef struct {
    int mode;           /* 0x00 2 / 3: special sets (D_004E2FB4, D_0039C66C) */
    u8 pad04[0xC];
    QVec v[6];          /* 0x10 */
} AmbSet;               /* 0x70 */

typedef struct {
    QVec v[4];          /* 0x00 */
} AmbSub;               /* 0x40 */

struct Obj1E8 {
    QVec dir;           /* 0x000 light direction (normalised and * 3800 by func_0021F9B0) */
    QVec f10;           /* 0x010 copied to D_0058E360 (tu_001E2F60.c f10) */
    QVec off;           /* 0x020 offset added to a set's vectors */
    AmbSet def;         /* 0x030 */
    AmbSet set[2];      /* 0x0A0 */
    AmbSub sub[3];      /* 0x180 */
};                      /* 0x240 */
typedef struct Obj1E8 AmbFile;

/* effect record (effect.c's pooled 0x120 record; func_001CEB30 returns it as an int) */
typedef struct {
    u8 pad00[0x34];
    u32 f34;            /* 0x34 flags, bit 0 = running */
    u32 f38;            /* 0x38 flags, 8 = end */
    u8 pad3C[4];
    int f40;            /* 0x40 state */
} AmbFx;

/* one record per player (D_0058E1B0[2]) */
typedef struct {
    AmbFx *w[11];       /* 0x00 [1..9]: func_00221860's effects, [7] func_002213B0's, [10] */
} AmbFxSet;             /* 0x2C */

/* second per-player record (D_0058E210[2]): [2] = func_0021F9B0's effect */
typedef struct {
    int f[5];
} AmbFx2;               /* 0x14 */

/* the type of a slot counter whose loop the original does not reduce: an enum-typed counter
   keeps the loop's constant-init guard, recomputes every access it indexes and is never
   unrolled (guide §6 "Loop pragmas as plain C (batch 90)"; func_0021E350, func_00220860) */
typedef enum { AMB_SLOT0, AMB_SLOTS = 30 } AmbSlot;

/* ---- data of this unit (all extern: .data / .sdata / .sbss / .bss) ---- */
extern int D_00369930[];        /* .data effect ids per slot 1..9 (0x17E = none) */
extern u32 D_00369960[];        /* .data effect flags per slot (index 0 unused) */
extern u32 D_00369964[];        /* .data effect flags per slot 1..9 */
extern u32 D_0036997C[];        /* .data */
extern int D_00369990[];        /* .data stage variant per stage texture set */
extern f32 D_00369A00[];        /* .data per stage texture set (func_002213B0) */
extern int D_00369A90[];        /* .data slot -> source slot */
extern int D_00369B10[];        /* .data slot map, camera 0 */
extern int D_00369B40[];        /* .data slot map, camera 1 */
extern QVec D_00369B70;         /* .data */

extern QVec D_00369920;         /* .data (func_0021FE00 reads it) */
extern QVec D_00369B80;         /* .data (func_0021FE00 writes it) */
extern int D_00369A70[];        /* .data effect id per stage variant */
extern f32 D_0039C0DC;          /* .sdata */
extern f32 D_0039C0E0;          /* .sdata */
/* D_0039C0E8 (.sdata): StgAmbient.h */

extern int D_0039C628;          /* .sbss */
extern f32 D_0039C62C;          /* .sbss */
extern int D_0039C630;          /* .sbss */
extern int D_0039C634;          /* .sbss */
extern f32 D_0039C638;          /* .sbss */
/* D_0039C644 (.sbss, the stage variant): StgAmbient.h */
extern int D_0039C658;          /* .sbss */
extern int D_0039C65C;          /* .sbss */
extern int D_0039C660[2];       /* .sbss per camera */
extern int D_0039C668;          /* .sbss current set */
extern int D_0039C66C;          /* .sbss current set's mode */

extern QVec D_0058E0C0;         /* .bss */
extern QVec D_0058E0D0;         /* .bss */
extern QVec D_0058E0E0;         /* .bss */
extern QVec D_0058E0F0;         /* .bss */
extern void *D_0058E100[];      /* .bss [6] the files of game mode 3 */
extern QVec *D_0058E120[];      /* .bss [10] -> D_0058EF30[5][k] (tu_002AF810 reads it) */
extern QVec *D_0058E150[];      /* .bss [10] -> D_0058EF30[4][k] (tu_002AF810 reads it) */
extern QVec D_0058E180[];       /* .bss [2] per player: position + light direction */
extern AmbFxSet D_0058E1B0[];   /* .bss [2] */
extern AmbFx2 D_0058E210[];     /* .bss [2] */
extern QVec D_0058E240[];       /* .bss [2] effect positions */
extern f32 D_0058E260[];        /* .bss [30] step rate */
extern f32 D_0058E2E0[];        /* .bss [30] progress */
extern QVec D_0058E360;         /* .bss copy of the file's f10 */
extern u8 D_0058E370[][4];      /* .bss [30] colour bytes */
extern QVec D_0058E3F0[][30];   /* .bss [6][30] the published values */
extern QVec D_0058EF30[][30];   /* .bss [6][30] current values */
extern QVec D_0058F4D0[];       /* .bss [30] colours */
extern QVec D_0058FA70[][30];   /* .bss [6][30] steps */
extern int D_005905B0[];        /* .bss [30] */
extern int D_00590630[];        /* .bss [30] */

extern int D_0058D678[];        /* .bss ev_config.c: second event (0xB0 = none) */

extern int D_004E2FB4[];        /* game state word: the current set's mode */

/* ---- other units ---- */
QVec *func_001DF460(int c);                 /* tu_001DEA00, asm */
int func_00190910(void *pos, int mask);     /* tu_00190780, asm */
void func_001CF670(AmbFx *p);               /* effect.c */
/* func_00346AD0 / 6AE0 / 7440: tu_00346AD0.h (batch 179) */
/* func_00343660: tu_00342260.h (batch 173; types.h before) */
f32 func_00136F08(f32 a);                   /* gcclib_00134350 (a sine), asm */

/* ---- this unit ---- */
static void func_0021E410(int i, AmbSet *s, AmbSub *b, int add);   /* only callers: this unit */
static void func_0021EB30(int s, Chara *c); /* c = &D_00484350[s] in a1 (func_0021FE00) */
static void func_0021F550(void);
static void func_00220860(int k);

/* ---- functions ---- */

/* the loop keeps its constant-init guard, recomputes &D_005905B0[i] (no IV) and the lui in
   every iteration: the counter is an AmbSlot (batch 90; it replaced the ObjAction trio of
   pragmas) */
//@ func_0021E350 0x21E350
static void func_0021E350(void) {
    AmbFile *o = D_0039C640;
    AmbSlot i;
    if (D_0039C66C == o->set[0].mode) {
        D_0039C668 = 0;
    } else {
        D_0039C668 = 1;
    }
    {
        AmbSet *s = &o->set[D_0039C668];   /* block-local: s gets the lower s-register */
        for (i = 0; i < 30; i++) {
            if (D_005905B0[i]) {
                func_0021E410(i, s, 0, 0);
            }
        }
    }
}

/* the six vectors of a set into slot i, in the original's order 0, 1, 2, 4, 5, 3 (a #define: in
   a large function a vu0.h helper inside an inline is called, not inlined) */
#define AMB_COPY6(i, v)                                 \
    do {                                                \
        vu0CopyVector(&D_0058EF30[0][i], &(v)[0]);      \
        vu0CopyVector(&D_0058EF30[1][i], &(v)[1]);      \
        vu0CopyVector(&D_0058EF30[2][i], &(v)[2]);      \
        vu0CopyVector(&D_0058EF30[4][i], &(v)[4]);      \
        vu0CopyVector(&D_0058EF30[5][i], &(v)[5]);      \
        vu0CopyVector(&D_0058EF30[3][i], &(v)[3]);      \
    } while (0)

/* sets slot i from set s (and sub-set b for slots 10..29; the default set where s is not used),
   adding the file's offset when add; then publishes the slot (D_0058E3F0) and its colour bytes.
   static: its only callers are this unit's, and func_00221290 (defined below) matches only with
   a static C callee above it (v0 is not written here) */
//@ func_0021E410 0x21e410
static void func_0021E410(int i, AmbSet *s, AmbSub *b, int add) {
    u32 k;
    QVec t;
    D_0058E2E0[i] = 1.0f;
    D_0058E260[i] = 0.0f;
    switch (i) {
    case 0:
        AMB_COPY6(i, s->v);
        D_0058E1A0[i] = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        if (add) {
            vu0AddVector(&D_0058EF30[0][i], &s->v[0], &D_0039C640->off);
            vu0AddVector(&D_0058EF30[1][i], &s->v[1], &D_0039C640->off);
            vu0AddVector(&D_0058EF30[2][i], &s->v[2], &D_0039C640->off);
            vu0AddVector(&D_0058EF30[3][i], &s->v[3], &D_0039C640->off);
            vu0ScaleVector(&t, &D_0039C640->off, 128.0f);
            vu0AddVector(&D_0058EF30[4][i], &s->v[4], &t);
            vu0AddVector(&D_0058EF30[5][i], &s->v[5], &t);
            D_0058E1A0[i] = 1;
        } else {
            AMB_COPY6(i, s->v);
            D_0058E1A0[i] = 0;
        }
        break;
    case 9:
        AMB_COPY6(i, D_0039C640->def.v);
        D_0058E1A0[i] = 0;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        if (add) {
            vu0AddVector(&D_0058EF30[0][i], &D_0039C640->def.v[0], &D_0039C640->off);
            vu0AddVector(&D_0058EF30[1][i], &D_0039C640->def.v[1], &D_0039C640->off);
            vu0AddVector(&D_0058EF30[2][i], &D_0039C640->def.v[2], &D_0039C640->off);
            vu0AddVector(&D_0058EF30[3][i], &D_0039C640->def.v[3], &D_0039C640->off);
            vu0ScaleVector(&t, &D_0039C640->off, 128.0f);
            vu0AddVector(&D_0058EF30[4][i], &D_0039C640->def.v[4], &t);
            vu0AddVector(&D_0058EF30[5][i], &D_0039C640->def.v[5], &t);
            D_0058E1A0[i] = 1;
        } else {
            AMB_COPY6(i, D_0039C640->def.v);
            D_0058E1A0[i] = 0;
        }
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
        if (b) {
            vu0CopyVector(&D_0058EF30[0][i], &b->v[0]);
            vu0CopyVector(&D_0058EF30[1][i], &b->v[1]);
            vu0CopyVector(&D_0058EF30[2][i], &b->v[2]);
            vu0CopyVector(&D_0058EF30[4][i], &s->v[4]);
            vu0CopyVector(&D_0058EF30[5][i], &s->v[5]);
            vu0CopyVector(&D_0058EF30[3][i], &b->v[3]);
        } else {
            AMB_COPY6(i, s->v);
        }
        break;
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
        if (b) {
            vu0CopyVector(&D_0058EF30[0][i], &b->v[0]);
            vu0CopyVector(&D_0058EF30[1][i], &b->v[1]);
            vu0CopyVector(&D_0058EF30[2][i], &b->v[2]);
            vu0CopyVector(&D_0058EF30[4][i], &D_0039C640->def.v[4]);
            vu0CopyVector(&D_0058EF30[5][i], &D_0039C640->def.v[5]);
            vu0CopyVector(&D_0058EF30[3][i], &b->v[3]);
        } else {
            AMB_COPY6(i, D_0039C640->def.v);
        }
        break;
    }
    for (k = 0; k < 6; k++) {
        vu0CopyVector(&D_0058E3F0[k][i], &D_0058EF30[k][i]);
    }
    D_0058E370[i][0] = (int)(128.0f * D_0058F4D0[i].x);
    D_0058E370[i][1] = (int)(128.0f * D_0058F4D0[i].y);
    D_0058E370[i][2] = (int)(128.0f * D_0058F4D0[i].z);
    D_0058E370[i][3] = (int)(128.0f * D_0058F4D0[i].w);
    D_005905B0[i] = 0;      /* after the colour bytes (before them: 93.4%) */
}

/* EE min.s / max.s through one-instruction inline asm (as fx_min / fx_max in effect.c) */
static inline f32 amb_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 amb_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* scratchpad LCG (0x7000015C, as shop_rand in StateShop.c) and a roll below 0xFFFF: the two
   nested inlines build the 0xFFFF divisor before the seed is read, as the original does (the
   modulo written in the caller builds it after the multiplier) */
static inline u32 amb_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}
static inline u32 amb_rnd(void) {
    return amb_rand() % 0xFFFF;
}

/* the per-player camera (types.h Rec240 = D_004C4130[c]; D_0039C4C0 points at the current one) */
typedef struct {
    u8 pad000[0x230];
    s8 b0 : 1;          /* 0x230 */
    s8 b1 : 1;
    s8 b2 : 1;          /* far view */
    s8 rest : 5;
    u8 pad231[7];
    f32 f238;           /* 0x238 */
    f32 f23C;           /* 0x23C */
} AmbCam;
/* the game mode word read again after stg_cur(): a second symbol for D_004E2DC0 */
#define AMB_MODE (D_004DEAB0.f4310)
/* w[k] of player c (k a constant), the member offset folded into the symbol: %lo(D_0058E1B0 + 0x1C) + c * 0x2C;
   D_0058E1CC is splat's label of the same word (the second symbol keeps the two addresses apart) */
extern AmbFx *D_0058E1CC[];
#define AMB_W(c, k) (((AmbFxSet *)&D_0058E1B0[0].w[k])[c].w[0])
#define AMB_W7(c) AMB_W(c, 7)
/* the camera's view distance (written out twice in the original: the tails are not merged) */
#define AMB_CAM(cam, r)                             \
    do {                                            \
        (cam)->f238 = (r);                          \
        if ((cam)->b2) {                            \
            (cam)->f23C = 4500.0f * (r);            \
        } else {                                    \
            (cam)->f23C = 10000.0f * (r);           \
        }                                           \
    } while (0)

/* one roll of n in 100 (0 / 1) */
static inline int amb_chance(u32 n) {
    if (amb_rand() % 100 < n) {
        return 1;
    }
    return 0;
}
/* the camera distance of a stage texture set */
static inline f32 amb_far(u32 t) {
    f32 r = 1.0f;
    if (t < 0x1A) {
        r = D_00369A00[t];
    }
    return r;
}
/* chara k is in the battle; the pointer local keeps the record's address in a register
   (`addiu %lo(D); lb 0x198`, not folded; batch 307) */
static inline int amb_present(int k) {
    Chara *c = &D_00484350[k];
    return c->b198_1;
}

/* a vector copied from a .data template: lq / sq, then every word twice (guide section 6,
   "Template double copy") */
typedef struct {
    f32 x, y, z, w;
} AmbV4;
typedef union {
    f32 a[4];
    QVec q;
    AmbV4 s;
} AmbVU;
extern AmbVU D_00369B90;        /* .data (0, 0, 100, 1) */

/* the per-frame step of player s (c = its Chara), p = its position or func_001DF460's point: in
   sets 0 / 1 starts / ends the effects of slots 1..9 by func_00190910's test of p; in set 3 (no
   second player, two rolls of 2 in 100) starts effect 0x127 with sound 0x60B and func_0021FE00's
   fade-in, D_0058E0E0 = its direction; effect 0x111 (w[10]) runs while D_0058E1A0 of the chara's
   slot is set. Then the position + light direction, and the camera distance: a step towards the
   stage's value while the slot 7 effect is on, back towards 1.0 while it is off (batch 307) */
static void func_0021EB30(int s, Chara *c) {
    int id;
    AmbSlot i;
    u32 fl;
    QVec *p;
    int bit;
    bit = 0x100;        /* a local: the original keeps it in s6 from the entry on */
    if (s == 0) {
        fl = 0x40;
    } else {
        fl = 0x80;
    }
    if ((D_004E2F70[0] & 0x100000) && D_0058D678[0] != 0xB0) {
        p = func_001DF460(s);
    } else {
        p = &c->f40;
    }
    if (!(D_004E2F70[0] & 0x100000)) {
        if (D_0039C66C == 0 || D_0039C66C == 1) {
            for (i = 1; i < 10u; i++) {
                id = D_00369930[i];
                if (id != 0x17E) {
                    int hit;
                    if (i == 7 && (D_004E2F70[0] & 2)) {
                        hit = 0;
                    } else {
                        hit = func_00190910(p, bit << i);
                    }
                    if (hit) {
                        if (!D_0058E1B0[s].w[i]) {
                            SPR(int, 0xD60) = 2;
                            vu0CopyVector(&D_0058E240[s], p);
                            D_0058E240[s].y = func_001FA700(p);
                            D_0058E1B0[s].w[i] = (AmbFx *)func_001CEB30(id, &D_0058E240[s], 0, fl | 0x31 | D_00369960[i]);
                        }
                    } else if (D_0058E1B0[s].w[i]) {
                        D_0058E1B0[s].w[i]->f34 &= ~1;
                        D_0058E1B0[s].w[i] = NULL;
                    }
                }
            }
        } else if (D_0039C66C == 3) {
            if (!(D_004E2F70[0] & 0x100000) && !amb_present(1) && amb_chance(2) && amb_chance(2)) {
                int h;
                QVec d;
                QVec m[4];
                AmbVU v = D_00369B90;
                SPR(int, 0xD60) = 4;
                vu0CopyVector(&d, (void *)0x700000C0);
                d.y = 3.1415927f * ((f32)(int)(amb_rand() % 90) - 45.0f) / 180.0f;
                func_001CE720(0x127, &D_0058E240[s], &d, fl | 0x80020);
                vu0Micro70(m, (void *)0x70000000, d.y);
                vu0ApplyMatrix(&v, m, &v);
                D_0039C630 = 1;
                D_0039C0E0 = 0.0f;
                D_0039C634 = 0;
                vu0ScaleVector(&D_0058E0E0, &v, -1.0f);
                D_0058E0E0.y = 0.0f;
                vu0Normalize(&D_0058E0E0, &D_0058E0E0);
                vu0AddVector(&v, &D_0058E240[s], &v);
                h = func_002EACD0(0x60B, 0, &v);
                if (h != 0x107) {
                    func_002E9E20(h, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
                }
            }
        }
        if (D_0058E1A0[c->pad0D0[0x1D]]) {
            if (!AMB_W(s, 10)) {
                SPR(int, 0xD60) = 2;
                vu0CopyVector(&D_0058E240[s], p);
                D_0058E240[s].y = func_001FA700(p);
                AMB_W(s, 10) = (AmbFx *)func_001CEB30(0x111, &D_0058E240[s], 0, fl | 0x31 | D_00369960[10]);
                if ((D_004E2F70[0] & 0x100000) && AMB_W(s, 10)) {
                    func_001CF670(AMB_W(s, 10));
                }
            }
        } else if (AMB_W(s, 10)) {
            AMB_W(s, 10)->f34 &= ~1;
            AMB_W(s, 10) = NULL;
        }
    }
    vu0CopyVector(&D_0058E240[s], p);
    D_0058E240[s].y = func_001FA700(p);
    vu0AddVector(&D_0058E180[s], &c->f40, D_0039C640);
    D_0039C0E8 = D_0058F4D0[0].w;
    {
        u32 t;
        int k = stg_cur();
        if (AMB_MODE == 2) {
            k = 0x54;
        } else if (AMB_MODE == 3) {
            k = 0x55;
        }
        {
            Info64 *rec = &D_004C7844[0][k];
            t = rec->f2;
        }
        if (t < 0x1A) {
            f32 v;
            f32 r;
            v = ((AmbCam *)&D_004C4130[s])->f238;
            r = amb_far(t);
            if (AMB_W7(s)) {
                if (v > r) {
                    AmbCam *cam;
                    v = amb_max(v - 1.0f / 240.0f, r);
                    cam = (AmbCam *)&D_004C4130[s];
                    AMB_CAM(cam, v);
                    if (r >= 1.0f) {
                        D_0039C648[s] = 0.0f;
                    } else {
                        D_0039C648[s] = 1.0f - (v - r) / (1.0f - r);
                    }
                }
            } else if (v < 1.0f) {
                AmbCam *cam;
                v += 1.0f / 240.0f;     /* its own statement: `add.s v, k` */
                v = amb_min(v, 1.0f);
                cam = (AmbCam *)&D_004C4130[s];
                AMB_CAM(cam, v);
                if (r >= 1.0f) {
                    D_0039C648[s] = 0.0f;
                } else {
                    D_0039C648[s] = 1.0f - (v - r) / (1.0f - r);
                }
            }
        }
    }
    SPR(int, 0xD60) = 0;
}

//@ func_0021F550 0x21F550
static void func_0021F550(void) {
    u32 i;
    int s;
    for (i = 0; i < 30; i++) {
        D_0058FA70[0][i].x = 0.0f;
        D_0058FA70[0][i].y = 0.0f;
        D_0058FA70[0][i].z = 0.0f;
        D_0058FA70[0][i].w = 0.0f;
        D_0058FA70[1][i].x = 0.0f;
        D_0058FA70[1][i].y = 0.0f;
        D_0058FA70[1][i].z = 0.0f;
        D_0058FA70[1][i].w = 0.0f;
        D_0058FA70[2][i].x = 0.0f;
        D_0058FA70[2][i].y = 0.0f;
        D_0058FA70[2][i].z = 0.0f;
        D_0058FA70[2][i].w = 0.0f;
        D_0058FA70[3][i].x = 0.0f;
        D_0058FA70[3][i].y = 0.0f;
        D_0058FA70[3][i].z = 0.0f;
        D_0058FA70[3][i].w = 0.0f;
        D_0058FA70[4][i].x = 0.0f;
        D_0058FA70[4][i].y = 0.0f;
        D_0058FA70[4][i].z = 0.0f;
        D_0058FA70[4][i].w = 0.0f;
        D_0058FA70[5][i].x = 0.0f;
        D_0058FA70[5][i].y = 0.0f;
        D_0058FA70[5][i].z = 0.0f;
        D_0058FA70[5][i].w = 0.0f;
        D_0058E2E0[i] = 1.0f;
        D_0058E260[i] = 0.0f;
        D_00590630[i] = 0;
        D_005905B0[i] = 1;
    }
    D_0039C660[0] = 3;
    D_0039C660[1] = 3;
    D_0039C658 = 0;
    D_0039C65C = 0;
    if (D_004E2DC0[0] == 2 || D_004E2DC0[0] == 3) {
        D_0039C668 = 0;
    } else {
        s = stg_cur();
        switch (s) {        /* two compares (an `if` with || becomes a range test) */
        case 4:
        case 5:
            D_0039C668 = 1;
            break;
        default:
            D_0039C668 = 0;
            break;
        }
    }
    D_0039C66C = D_004E2FB4[0] = D_0039C640->set[D_0039C668].mode;
    func_0021E350();
}

//@ func_0021F700 0x21f700
void func_0021F700(void) {
    int id;
    u32 i;
    void **f;
    if ((u32)D_004E2DC0[0] < 2) {
        int k = stg_cur();
        if (D_004E2DC0[0] == 2) {
            k = 0x54;
        } else if (D_004E2DC0[0] == 3) {
            k = 0x55;
        }
        {
            Info64 *r = &D_004C7844[0][k];  /* through a record pointer: one lhu 2(rec) */
            int t = r->f2;
            id = t + 0x6DB;
            D_0039C644 = D_00369990[t];
        }
    } else if (D_004E2DC0[0] == 2) {
        id = 0x6FB;
        D_0039C644 = 7;
    } else if (D_004E2DC0[0] == 3) {
        id = 0x6F5;
        D_0039C644 = 7;
    } else {
        id = 0x6DB;
        D_0039C644 = 7;
    }
    if (!D_0039C640) {
        func_00102FD0(1);
        if (id == 0x6F5) {
            /* u32 i (sltiu) but an int sum: `id + i` with u32 is strength-reduced */
            for (i = 0, f = D_0058E100; i < 6; i++, f++) {
                *f = func_001026A0(1, id + (int)i, NULL, 1, 0, 0, "StgAmbient.c", 0x355);
            }
            D_0039C640 = D_0058E100[0];
        } else {
            D_0039C640 = func_001026A0(1, id, NULL, 1, 0, 0, "StgAmbient.c", 0x35B);
        }
    }
    vu0Normalize(&D_00369B70, &D_00369B70);
    func_0021F550();
}

//@ func_0021F920 0x21F920
void func_0021F920(void) {
    u32 i;
    void **f;
    if (D_0039C640) {
        func_00102FD0(1);
        if (D_0058E100[0]) {
            for (i = 0, f = D_0058E100; i < 6; i++, f++) {
                func_00102E90(*f);
                *f = NULL;
            }
            D_0039C640 = NULL;
        } else {
            func_00102E90(D_0039C640);
            D_0039C640 = NULL;
        }
    }
}

/* The ambience's start of a battle: the module state cleared, the stage's light direction
   normalised, each player's effect records reset */
//@ func_0021F9B0 0x21f9b0
void func_0021F9B0(void) {
    u32 s;
    u32 k;
    if (D_004E2DC0[0] == 3) {
        if (D_004E2DC8[0] < 6) {
            D_0039C640 = D_0058E100[D_004E2DC8[0]];
        } else {
            D_0039C640 = D_0058E100[0];
        }
        func_0021F550();
    }
    func_00346AE0(0);
    D_00369920.x = 50.0f;
    D_00369920.y = 0.0f;
    D_00369920.z = 0.0f;
    D_00369920.w = 0.0f;
    D_0058E0C0.x = 0.0f;
    D_0058E0C0.y = 0.0f;
    D_0058E0C0.z = 0.0f;
    D_0058E0C0.w = 0.0f;
    D_0058E0D0.x = 0.0f;
    D_0058E0D0.y = 0.0f;
    D_0058E0D0.z = 0.0f;
    D_0058E0D0.w = 0.0f;
    D_0058E0E0.x = 0.0f;
    D_0058E0E0.y = 0.0f;
    D_0058E0E0.z = 0.0f;
    D_0058E0E0.w = 0.0f;
    D_0058E0F0.x = 0.0f;
    D_0058E0F0.y = 0.0f;
    D_0058E0F0.z = 0.0f;
    D_0058E0F0.w = 0.0f;
    D_0039C0DC = 1.0f;
    D_0039C0E0 = 2.0f;
    D_0039C648[0] = 0.0f;
    D_0039C648[1] = 0.0f;
    D_0039C628 = 0;
    D_0039C62C = 0.0f;
    D_0039C638 = 0.0f;
    D_0039C630 = 0;
    D_0039C634 = 0;
    if (D_0039C640) {
        SPR(int, 0xD60) = 2;
        D_0039C650 = 0;
        vu0CopyVector(&D_0058E360, &D_0039C640->f10);
        if (D_0039C66C == 2 || D_0039C66C == 3) {
            func_00346AE0(1);
            func_00343660();
        } else if (func_00346AD0()) {
            func_00346AE0(0);
        }
        vu0Normalize(&D_0039C640->dir, &D_0039C640->dir);
        vu0ScaleVector(&D_0039C640->dir, &D_0039C640->dir, 3800.0f);
    }
    for (s = 0; s < 2; s++) {
        int fl;
        if (s == 0) {
            fl = 0x40;
        } else {
            fl = 0x80;
        }
        D_0058E210[s].f[0] = 0;
        D_0058E210[s].f[1] = 0;
        D_0058E210[s].f[2] = 0;
        D_0058E210[s].f[3] = 0;
        D_0058E210[s].f[4] = 0;
        for (k = 0; k < 11; k++) {
            D_0058E1B0[s].w[k] = NULL;
        }
        if (D_00484350[s].b198_1) {
            AmbFile *o = D_0039C640;
            vu0AddVector(&D_0058E180[s], &D_00484350[s].f40, o);
            D_0058E180[s].w = 1.0f;
            if (D_004E2DC0[0] != 2) {
                if (D_0039C644 >= 5 && D_0039C644 < 7) {
                    SPR(int, 0xD60) = 4;
                    D_0058E210[s].f[2] = func_001CEB30(D_00369A70[D_0039C644], &D_0058E180[s], 0, fl | 0x80009);
                    SPR(int, 0xD60) = 0;
                }
            }
        }
    }
    {
        u32 j;  /* a counter of its own: k gives the loop's pointers other registers */
        for (j = 0; j < 10; j++) {
            D_0058E150[j] = &D_0058EF30[4][j];
            D_0058E120[j] = &D_0058EF30[5][j];
        }
    }
}

/* the camera sub-set toggle of slot 10 / 20 when its blend ends: the index m is an AmbSlot (an
   int m, every if / else or ternary spelling, is if-converted to `xori; sltu`; the enum keeps the
   original's branches), and the block as an inline function gives the dead nop before it */
static inline void amb_toggle(AmbSlot i) {
    AmbSlot m;
    if (i == 10) {
        m = 0;
    } else {
        m = 1;
    }
    if ((&D_0039C658)[m] == 1) {
        (&D_0039C658)[m] = 0;
        D_0039C660[m] = 3;
    } else {
        (&D_0039C658)[m] = 1;
    }
}

/* the per-frame update (StateBattle.c): the fade-in level v (f21, read again in the slot loop
   even when this frame did not set it), two phases (D_0039C638, D_0039C62C, both wrapped into
   -pi..pi; the second with a random rate D_0039C0DC in 4..16 restarted at every zero crossing),
   the 30 slots (step, colour bytes, end of a blend; the published copies D_0058E3F0), then the
   two players' matrix copies. Batch 93, 12 runs (docs/notes/batch93.md): the operand read in an
   earlier statement takes the higher f-register, so each phase's old value and D_0039C0DC are
   read into a local first (a = ..., g = ...); `b = c + a` as its own statement keeps the step
   constant ahead of wrap_h's pi; func_0021EB30 takes the Chara pointer as its 2nd argument */
//@ func_0021FE00 0x21FE00
void func_0021FE00(void) {
    AmbSlot i;
    u32 k;
    f32 v;
    f32 a;
    QVec t;
    AmbSlot s;
    int fl;
    f32 b;
    f32 g;
    if (D_0039C0E0 < 1.0f) {
        if (D_0039C634 == 0 && D_0039C0E0 > 0.75f) {
            D_0039C0E0 = 0.0f;
            D_0039C634 = 1;
        }
        v = amb_max(0.0f, amb_min(1.0f, 1.0f - D_0039C0E0 * D_0039C0E0));
        D_0058E0D0.x = v;
        D_0058E0D0.y = v;
        D_0058E0D0.z = v;
        D_0039C0E0 += 1.0f / 18.0f;
    }
    a = D_0039C638;
    D_0039C638 = wrap_h(0.023809526f + a);
    D_0058E0F0.x = 0.078125f * func_00136F08(D_0039C638);
    a = D_0039C62C;
    b = 0.023809526f + a;
    D_0039C62C = wrap_h(b);
    if (D_0039C628 == 0 && (int)wrap_h(D_0039C62C * D_0039C0DC) == 0) {
        D_0039C628 = 1;
        D_0039C0DC = 4.0f + (12.0f / 65535.0f) * (f32)amb_rnd();
        D_0039C62C = 0.0f;
    } else if (D_0039C628 == 1) {
        if (wrap_h(D_0039C62C * D_0039C0DC) >= 1.5707964f) {
            D_0039C628 = 0;
        }
    }
    g = D_0039C0DC;
    D_0058E0C0.x = 20.0f * func_00136F08(wrap_h(D_0039C62C * g));
    vu0AddVector(&D_00369B80, &D_00369920, &D_0058E0C0);
    for (i = 0; i < 30; i++) {
        if (D_00590630[i]) {
            D_0058E2E0[i] += D_0058E260[i];
            vu0AddVector(&D_0058EF30[0][i], &D_0058FA70[0][i], &D_0058EF30[0][i]);
            vu0AddVector(&D_0058EF30[1][i], &D_0058FA70[1][i], &D_0058EF30[1][i]);
            vu0AddVector(&D_0058EF30[2][i], &D_0058FA70[2][i], &D_0058EF30[2][i]);
            vu0AddVector(&D_0058EF30[3][i], &D_0058FA70[3][i], &D_0058EF30[3][i]);
            vu0AddVector(&D_0058EF30[4][i], &D_0058FA70[4][i], &D_0058EF30[4][i]);
            vu0AddVector(&D_0058EF30[5][i], &D_0058FA70[5][i], &D_0058EF30[5][i]);
            D_0058E370[i][0] = (int)(128.0f * D_0058EF30[3][i].x);
            D_0058E370[i][1] = (int)(128.0f * D_0058EF30[3][i].y);
            D_0058E370[i][2] = (int)(128.0f * D_0058EF30[3][i].z);
            D_0058E370[i][3] = (int)(128.0f * D_0058EF30[3][i].w);
            if (D_0058E2E0[i] >= 0.99f) {
                D_00590630[i] = 0;
                if (i == 10 || i == 20) {
                    amb_toggle(i);
                }
            }
        }
        fl = 0;
        if (i < 10) {
            fl = D_0058E1A0[i];
        }
        if (fl) {
            for (k = 0; k < 6; k++) {
                vu0AddVector(&D_0058E3F0[k][i], &D_0058EF30[k][i], &D_0058E0F0);
            }
        } else if (D_0039C0E0 < 1.0f) {
            D_0058E3F0[0][i].x = amb_min(2.0f, D_0058E0D0.x + D_0058EF30[0][i].x);
            D_0058E3F0[0][i].y = amb_min(2.0f, D_0058E0D0.y + D_0058EF30[0][i].y);
            D_0058E3F0[0][i].z = amb_min(2.0f, D_0058E0D0.z + D_0058EF30[0][i].z);
            D_0058E3F0[1][i].x = amb_min(2.0f, D_0058EF30[1][i].x + D_0058E0D0.x);
            D_0058E3F0[1][i].y = amb_min(2.0f, D_0058EF30[1][i].y + D_0058E0D0.y);
            D_0058E3F0[1][i].z = amb_min(2.0f, D_0058EF30[1][i].z + D_0058E0D0.z);
            D_0058E3F0[2][i].x = amb_min(2.0f, D_0058EF30[2][i].x + D_0058E0D0.x);
            D_0058E3F0[2][i].y = amb_min(2.0f, D_0058EF30[2][i].y + D_0058E0D0.y);
            D_0058E3F0[2][i].z = amb_min(2.0f, D_0058EF30[2][i].z + D_0058E0D0.z);
            D_0058E3F0[5][i].x = amb_min(255.0f, D_0058EF30[5][i].x + 128.0f * D_0058E0D0.x);
            D_0058E3F0[5][i].y = amb_min(255.0f, D_0058EF30[5][i].y + 128.0f * D_0058E0D0.y);
            D_0058E3F0[5][i].z = amb_min(255.0f, D_0058EF30[5][i].z + 128.0f * D_0058E0D0.z);
            vu0ScaleVector(&D_0039C640->f10, &D_0058E0E0, v);
            vu0ScaleVector(&t, &D_0058E360, 1.0f - v);
            vu0AddVector(&D_0039C640->f10, &t, &D_0039C640->f10);
            vu0Normalize(&D_0039C640->f10, &D_0039C640->f10);
        } else if (D_0039C630) {
            D_0039C630 = 0;
            vu0CopyVector(&D_0058E3F0[0][i], &D_0058EF30[0][i]);
            vu0CopyVector(&D_0058E3F0[1][i], &D_0058EF30[1][i]);
            vu0CopyVector(&D_0058E3F0[2][i], &D_0058EF30[2][i]);
            vu0CopyVector(&D_0058E3F0[5][i], &D_0058EF30[5][i]);
            vu0CopyVector(&D_0039C640->f10, &D_0058E360);
        } else if (D_00590630[i]) {
            for (k = 0; k < 6; k++) {
                vu0CopyVector(&D_0058E3F0[k][i], &D_0058EF30[k][i]);
            }
        }
    }
    for (s = 0; s < 2; s++) {
        if (D_00484350[s].b198_1) {
            func_0021EB30(s, &D_00484350[s]);
        }
    }
}

//@ func_002207E0 0x2207E0
void func_002207E0(void) {
    AmbFile *o = D_0039C640;
    int k = 2;
    if (o->set[0].mode == 2) {
        k = 0;
    } else if (o->set[0].mode == 3) {
        k = 0;
    } else if (o->set[1].mode == 2) {
        k = 1;
    } else if (o->set[1].mode == 3) {
        k = 1;
    }
    if (k < 2) {
        func_00220860(k);
    }
}

/* select set k: the slot counter is an AmbSlot (its loop keeps the guard and recomputes i*4 /
   i*16), the rest is compiled normally, which gives the set address in the original's order (m
   read through o->set[k] first) - batch 90; before, 97.9% with two pragmas */
//@ func_00220860 0x220860
static void func_00220860(int k) {
    AmbFile *o = D_0039C640;
    AmbSet *s;
    AmbSlot i;
    int m;
    QVec t;
    D_0039C668 = k;
    m = o->set[k].mode;
    s = &o->set[k];
    D_0039C66C = D_004E2FB4[0] = m;
    if (m == 2 || m == 3) {
        func_00346AE0(1);
        func_00347440();
    } else if (func_00346AD0()) {
        func_00346AE0(0);
    }
    for (i = 0; i < 5; i++) {
        D_0058E2E0[i] = 0.0f;
        D_0058E260[i] = 1.0f / 90.0f;
        D_00590630[i] = 1;
        vu0SubVector(&t, &s->v[0], &D_0058EF30[0][i]);
        vu0ScaleVector(&D_0058FA70[0][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[1], &D_0058EF30[1][i]);
        vu0ScaleVector(&D_0058FA70[1][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[2], &D_0058EF30[2][i]);
        vu0ScaleVector(&D_0058FA70[2][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[3], &D_0058EF30[3][i]);
        vu0ScaleVector(&D_0058FA70[3][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[4], &D_0058EF30[4][i]);
        vu0ScaleVector(&D_0058FA70[4][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[5], &D_0058EF30[5][i]);
        vu0ScaleVector(&D_0058FA70[5][i], &t, D_0058E260[i]);
    }
}

//@ func_00220AA0 0x220AA0
void func_00220AA0(int k) {
    u32 i;
    D_0039C668 = k;
    D_0039C66C = D_004E2FB4[0] = D_0039C640->set[k].mode;
    for (i = 0; i < 10; i++) {
        D_005905B0[i] = 1;
    }
    func_0021E350();
    if (D_0039C66C == 2 || D_0039C66C == 3) {
        func_00346AE0(1);
    } else if (func_00346AD0()) {
        func_00346AE0(0);
    }
}

//@ func_00220B60 0x220b60
void func_00220B60(int i) {
    QVec t;
    D_0058E2E0[i] = 0.0f;
    D_0058E260[i] = 1.0f / 150.0f;
    D_00590630[i] = 1;
    vu0ScaleVector(&D_0058FA70[0][i], &D_0039C640->off, D_0058E260[i]);
    vu0ScaleVector(&D_0058FA70[1][i], &D_0039C640->off, D_0058E260[i]);
    vu0ScaleVector(&D_0058FA70[2][i], &D_0039C640->off, D_0058E260[i]);
    vu0ScaleVector(&D_0058FA70[3][i], &D_0039C640->off, D_0058E260[i]);
    vu0ScaleVector(&t, &D_0039C640->off, 128.0f);
    vu0ScaleVector(&D_0058FA70[4][i], &t, D_0058E260[i]);
    vu0ScaleVector(&D_0058FA70[5][i], &t, D_0058E260[i]);
    D_0058E1A0[i] = 1;
}

static void func_00221290(int i, int k, int m, int add);

//@ func_00220C90 0x220c90
void func_00220C90(int i) {
    func_00221290(i, D_0039C668, 3, 1);
    D_0058E2E0[i] = 1.0f;
    D_0058E260[i] = 0.0f;
    D_00590630[i] = 0;
    D_0058E1A0[i] = 1;
}

//@ func_00220D10 0x220D10
void func_00220D10(int i) {
    u32 k;
    AmbFxSet *e;
    func_00221290(i, D_0039C668, 3, 0);
    D_0058E2E0[i] = 1.0f;
    D_0058E260[i] = 0.0f;
    D_00590630[i] = 0;
    D_0058E1A0[i] = 0;
    for (k = 0, e = D_0058E1B0; k < 2; k++, e++) {
        if (e->w[10]) {
            e->w[10]->f38 |= 8;
            e->w[10] = NULL;
        }
    }
}

//@ func_00220DC0 0x220dc0
void func_00220DC0(int a, int b) {
    AmbSub *s;
    int i, n, j;
    QVec t;
    D_0039C660[a] = b;
    s = &D_0039C640->sub[b];
    if (a == 0) {
        i = 10;
        n = 20;
    } else {
        i = 20;
        n = 30;
    }
    for (; i < n; i++) {
        D_0058E2E0[i] = 0.0f;
        D_0058E260[i] = 1.0f / 18.0f;
        D_00590630[i] = 1;
        j = D_00369A90[i];
        vu0SubVector(&t, &s->v[0], &D_0058EF30[0][j]);
        vu0ScaleVector(&D_0058FA70[0][i], &t, 1.0f / 18.0f);
        vu0SubVector(&t, &s->v[1], &D_0058EF30[1][j]);
        vu0ScaleVector(&D_0058FA70[1][i], &t, 1.0f / 18.0f);
        vu0SubVector(&t, &s->v[2], &D_0058EF30[2][j]);
        vu0ScaleVector(&D_0058FA70[2][i], &t, 1.0f / 18.0f);
        vu0SubVector(&t, &s->v[3], &D_0058EF30[3][j]);
        vu0ScaleVector(&D_0058FA70[3][i], &t, 1.0f / 18.0f);
    }
}

//@ func_00220F70 0x220f70
void func_00220F70(int a) {
    int i, n, j;
    QVec t;
    if (a == 0) {
        i = 10;
        n = 20;
    } else {
        i = 20;
        n = 30;
    }
    for (; i < n; i++) {
        D_0058E2E0[i] = 0.0f;
        D_0058E260[i] = 1.0f / 18.0f;
        D_00590630[i] = 1;
        j = D_00369A90[i];
        vu0SubVector(&t, &D_0058EF30[0][j], &D_0058EF30[0][i]);
        vu0ScaleVector(&D_0058FA70[0][i], &t, 1.0f / 18.0f);
        vu0SubVector(&t, &D_0058EF30[1][j], &D_0058EF30[1][i]);
        vu0ScaleVector(&D_0058FA70[1][i], &t, 1.0f / 18.0f);
        vu0SubVector(&t, &D_0058EF30[2][j], &D_0058EF30[2][i]);
        vu0ScaleVector(&D_0058FA70[2][i], &t, 1.0f / 18.0f);
        vu0SubVector(&t, &D_0058EF30[3][j], &D_0058EF30[3][i]);
        vu0ScaleVector(&D_0058FA70[3][i], &t, 1.0f / 18.0f);
    }
}

/* slot map of slots 0..9 for the camera (0: D_00369B10, 1: D_00369B40; none with the flag 0x100000,
   for camera 2, or when that camera's sub-set is 3 = off). The early return for camera 2 gives
   the original's `bne; b join` shape (an if / else-if gives `beq`); the flag test belongs in here:
   outside, the branch ends at the inline's empty exit block and its delay slot stays a nop. */
static inline int amb_slot(int b) {
    if (!(D_004E2F70[0] & 0x100000)) {
        int c = D_0039C650;
        if (c == 2) {
            return b;
        }
        if (D_0039C660[c] < 3) {
            if (c == 0) {
                b = D_00369B10[b];
            } else {
                b = D_00369B40[b];
            }
        }
    }
    return b;
}

/* Returns the published vector D_0058E3F0[a][slot] of vector a (0..5) and slot b (0..9), the
   slot mapped per camera by amb_slot; out of range: D_0058EF30[0] */
//@ func_002210F0 0x2210f0
QVec *func_002210F0(int a, int b) {
    if (a >= 0 && a < 6 && b < 10) {
        return &D_0058E3F0[a][amb_slot(b)];
    }
    return D_0058EF30[0];
}

//@ func_002211D0 0x2211D0
u8 *func_002211D0(int a, int b) {
    if (a == 7 && b < 10) {
        return D_0058E370[amb_slot(b)];
    }
    return D_0058E370[0];
}

//@ func_00221290 0x221290
static void func_00221290(int i, int k, int m, int add) {
    AmbSet *s;
    AmbSub *b;
    if (k < 2) {
        s = &D_0039C640->set[k];
    } else {
        s = NULL;
    }
    if (m < 3) {
        b = &D_0039C640->sub[m];
    } else {
        b = NULL;
    }
    func_0021E410(i, s, b, add);
}

//@ func_00221300 0x221300
void func_00221300(f32 *r, f32 *g, f32 *b, f32 *a) {
    QVec *const c = D_0058F4D0;
    *r = c->x;
    *g = c->y;
    *b = c->z;
    *a = c->w;
}

//@ func_00221330 0x221330
void func_00221330(f32 r, f32 g, f32 b, f32 a) {
    QVec *const c = D_0058F4D0;
    D_0058E370[0][0] = (int)(128.0f * r);
    D_0058E370[0][1] = (int)(128.0f * g);
    D_0058E370[0][2] = (int)(128.0f * b);
    D_0058E370[0][3] = (int)(128.0f * a);
    c->x = r;
    c->y = g;
    c->z = b;
    c->w = a;
    D_0039C0E8 = a;
}

/* effect 0x109 (slot 7) of player c and the camera distance from the stage's texture set.
   opt_propagation off keeps the store pointer q computed before the call (in m's register);
   the inner loop then needs do / while (a for keeps its constant-init guard) */
#pragma push
#pragma opt_propagation off
//@ func_002213B0 0x2213b0
void func_002213B0(int c, int sel) {
    QVec *p;
    u32 m;
    AmbCam *cam;
    AmbCam *cam2;
    int hit;
    u32 n;
    u32 t;
    f32 r;
    int k = stg_cur();
    if (AMB_MODE == 2) {
        k = 0x54;
    } else if (AMB_MODE == 3) {
        k = 0x55;
    }
    {
        Info64 *rec = &D_004C7844[0][k];
        t = rec->f2;
    }
    r = 1.0f;
    if (t < 0x1A) {
        r = D_00369A00[t];
    }
    m = D_0036997C[0];
    if (sel) {
        m &= 0xEFFFFFFF;
        p = func_001DF460(c);
        cam = D_0039C4C0;
        cam2 = (AmbCam *)&D_004C4130[c];
        hit = func_00190910(p, 0x8000);
    } else {
        p = &D_00484350[c].f40;
        cam = (AmbCam *)&D_004C4130[c];
        cam2 = cam;
        if (D_00484350[1].b198_1) {
            hit = 0;
        } else {
            hit = func_00190910(p, 0x8000);
        }
    }
    if (c == 1) {
        m |= 0x80;
    } else {
        m |= 0x40;
    }
    vu0CopyVector(&D_0058E240[c], p);
    D_0058E240[c].y = func_001FA700(p);
    if (hit) {
        AmbFx **w = &D_0058E1CC[c * 11];
        if (*w) {
            (*w)->f38 |= 8;
            *w = NULL;
        }
        SPR(int, 0xD60) = 2;
        {
            AmbFx **const q = &AMB_W7(c);
            if ((*q = (AmbFx *)func_001CEB30(0x109, &D_0058E240[c], 0, m | 0x31)) != NULL) {
                n = 0;
                do {
                    (*w)->f40 = 0;
                    func_001CF670(*w);
                } while (++n < 2);
            }
        }
        AMB_CAM(cam, r);
        AMB_CAM(cam2, r);
    } else if (AMB_W7(c)) {
        AMB_W7(c)->f38 |= 8;
        AMB_W7(c) = NULL;
        AMB_CAM(cam, 1.0f);
        AMB_CAM(cam2, 1.0f);
    } else {
        AMB_CAM(cam, 1.0f);
        AMB_CAM(cam2, 1.0f);
    }
    if (cam2->f238 >= 1.0f) {
        D_0039C648[c] = 0.0f;
    } else {
        D_0039C648[c] = 1.0f;
    }
}
#pragma pop

/* effect slots 1..9 of player c around its position (a chara, or func_001DF460's point when sel):
   the index of D_00369930 is recomputed through its (int) conversion (batch 90; it replaced
   opt_strength_reduction off), f / w are the source's own pointers; the
   jal result through its own block local and the f / w / pos set-up in the for-init give the
   original's s-registers */
//@ func_00221860 0x221860
void func_00221860(int c, int sel) {
    u32 j;
    u32 m;
    int id;
    u32 k;
    QVec *p;
    if (sel) {
        QVec *q = func_001DF460(c);
        p = q;
    } else {
        p = &D_00484350[c].f40;
    }
    vu0CopyVector(&D_0058E240[c], p);
    D_0058E240[c].y = func_001FA700(p);
    if ((u32)D_0039C66C < 2) {
        u32 *f;
        AmbFx **w;
        QVec *pos;
        for (j = 1, f = D_00369964, w = &D_0058E1B0[c].w[1], pos = &D_0058E240[c]; j < 10;
             j++, f++, w++) {
            m = *f;
            if (sel) {
                m &= 0xEFFFFFFF;
            }
            if (c == 1) {
                m |= 0x80;
            } else {
                m |= 0x40;
            }
            id = D_00369930[(int)j];   /* the conversion keeps this access un-reduced */
            if (id != 0x17E && j != 7) {
                if (func_00190910(p, 0x100 << j)) {
                    if (*w) {
                        (*w)->f38 |= 8;
                        *w = NULL;
                    }
                    SPR(int, 0xD60) = 2;
                    if ((*w = (AmbFx *)func_001CEB30(id, pos, 0, m | 0x31)) != NULL) {
                        for (k = 0; k < 2; k++) {
                            (*w)->f40 = 0;
                            func_001CF670(*w);
                        }
                    }
                } else if (*w) {
                    (*w)->f38 |= 8;
                    *w = NULL;
                }
            }
        }
    }
}

/* the packet's word groups (tu_00221B50.c's t221_w4 / t221_w2 form) */
static inline u32 *sa_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}
static inline u32 *sa_d2(u32 *p, u64 a, u64 b) {
    ((u64 *)p)[0] = a;
    ((u64 *)p)[1] = b;
    return p + 4;
}
/* the fog colour packet of slot 7 (func_002211D0(7, 0)) at the scratchpad's packet pointer: the
   word groups through inlines that return the advanced pointer keep the original's chain of
   three `addiu 0x10` with the stores on the base (batch 259; written out, 81.0%) */
//@ func_00221AA0 0x221aa0
void func_00221AA0(void) {
    u32 *p = SPR(u32 *, 0x158);
    u8 *c = func_002211D0(7, 0);
    p = sa_w4(p, 0x10000002, 0, 0x11000000, 0x50000002);
    p = sa_d2(p, 0x8001 | ((u64)0x10000000 << 32), 0xE);
    p = sa_d2(p, (u64)c[0] | ((u64)c[1] << 8) | ((u64)c[2] << 16), 0x3D);
    SPR(u32 *, 0x158) = p;
}
