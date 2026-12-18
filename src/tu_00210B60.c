/* tu_00210B60: written from scratch in staging (batch 248). The file map's row tu_00210B60:
   0x210B60-0x211A80, the weapon trails (six slots of 0x17C0 at D_005844E0, a count per
   character in D_00584450, the four Catmull-Rom weights at D_00584410). Boundary:
   docs/notes/batch248.md, "Unit boundary". func_00211270 (0x670, the trail update) is C
   since batch 247 (its jump table 0x37BD10 from C). Data: .data 0x369190-0x3693E0 (the GS packet words the set-up copies),
   .sdata D_0039C0D8 (free slots), .sbss D_0039C5F4 (first free slot), .bss 0x584410-0x58D384.

   - func_00210E40 (effect.c): clears the slots, fills the fixed words of their two vertex
     packets, the per-character counts and the weights;
   - func_00211090 / func_00211110 / func_002111B0 / func_00211A50 (tu_00167600, Weapon.c):
     take a slot, start it on a character, free it, the "both players have trails" test;
   - func_002118E0 (effect.c; C since batch 247): draws them with func_00210D60 (the matrix packet),
     func_00210B60 (one trail) and func_00210E20 (the end tag). */

#include "common.h"
#include "types.h"          /* Chara, D_00484350, QVec, func_00118BC0, D_0039C4C0, D_004E2F70 */
#include "vu0.h"            /* vu0CopyVector, vu0CopyMatrix */
#include "macros.h"         /* SPR */

/* ---- types ---- */

/* the unit's enum, a boolean (func_002118E0: a 0 / 1 built with branches) */
typedef enum { T211_FALSE, T211_TRUE } T211Bool;

/* a vertex of a trail packet: ST, RGBAQ, XYZ (the GIF tag's registers 0x412) */
typedef struct {
    f32 s;              /* 0x00 */
    f32 t;              /* 0x04 */
    f32 q;              /* 0x08 */
    u32 padC;           /* 0x0C */
    u32 rgba[4];        /* 0x10 */
    f32 x;              /* 0x20 */
    f32 y;              /* 0x24 */
    f32 z;              /* 0x28 */
    f32 w;              /* 0x2C */
} T211Vtx; /* 0x30 */

/* one of the two vertex packets of a slot */
typedef struct {
    u32 vif[4];         /* 0x00 VIF codes (the last one the UNPACK, its count set per draw) */
    u64 tag;            /* 0x10 GIF tag */
    u64 regs;           /* 0x18 */
    T211Vtx v[62];      /* 0x20 */
} T211Half; /* 0xBC0 */

/* a trail slot (D_005844E0[6]) */
typedef struct {
    u64 f0;             /* 0x00 */
    u8 f8;              /* 0x08 slot number */
    u8 f9;              /* 0x09 number of points */
    u8 fA;              /* 0x0A */
    u8 fB;              /* 0x0B the packet drawn (0 / 1) */
    int fC;             /* 0x0C in use */
    int f10;            /* 0x10 */
    u32 f14;            /* 0x14 the texture's DMA address (a .data block per kind) */
    void *f18;          /* 0x18 the first vertex's colour (16 bytes, per kind) */
    u8 f1C;             /* 0x1C the character (index into D_00484350) */
    u8 pad1D[3];
    QVec f20;           /* 0x20 */
    QVec f30;           /* 0x30 */
    T211Half h[2];      /* 0x40 */
} T211Trail; /* 0x17C0 */

/* ---- data ---- */

extern T211Trail D_005844E0[6];
extern u8 D_00584450[143];          /* trails per character */
extern QVec D_00584410[4];          /* Catmull-Rom weights at t = 0.2, 0.4, 0.6, 0.8 */
extern u32 D_0039C5F4;              /* .sbss: the first free slot */
extern int D_0039C0D8;              /* .sdata: free slots */
extern u64 D_00368BE8;
extern u64 D_00368BF0;
extern u64 D_00368BF8;
extern u64 D_00368C00;
extern u64 D_003691C0;
extern u64 D_00369200;
extern u64 D_00369240;
extern u64 D_00369280;
extern u64 D_003692C0;
extern u64 D_00369300;
extern u64 D_00369340;
extern u8 D_0035D2F0[];             /* the trail microcode's DMA block */
extern u32 D_00369190[];            /* .data: the VU1 header block of the draw */
extern u8 D_003691B0[];              /* .data: the texture blocks of the seven kinds (func_00211270) */
extern u8 D_003691F0[];
extern u8 D_00369230[];
extern u8 D_00369270[];
extern u8 D_003692B0[];
extern u8 D_003692F0[];
extern u8 D_00369330[];
extern u8 D_00369370[];              /* .data: their first colours (16 bytes each) */
extern u8 D_00369380[];
extern u8 D_00369390[];
extern u8 D_003693A0[];
extern u8 D_003693B0[];
extern u8 D_003693C0[];
extern u8 D_003693D0[];
extern int D_0039C568;              /* .sbss (effect.c): the pass (0 / 1) whose hidden trails are skipped */

/* ---- helpers ---- */

/* the character's "has a trail" bit (Chara 0x19E bit 5): an inline, its 0 argument leaves
   the original's `andi v1, zero, 1` (func_002111B0) */
inline void t211_mark(u8 k, int on) {
    D_00484350[k].b19E_5 = on;
}

/* a pair of packet words: the arguments are evaluated before the two stores, which keeps the
   original's constants first and its `addiu 8` chain of pointer steps (func_00210D60) */
static inline u32 *t211_w2b(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}

/* a vertex's position as a QVec (the 16-aligned x / y / z / w at 0x20 of T211Vtx) */
#define T211_P(h, i) ((QVec *)&(h)->v[i].x)

/* four points blended with the weights w (x, y, z, w) into d's xyz: the Catmull-Rom step of
   func_00211270 (vu0ApplyMatrix's mula / madd chain with four separate points, d's w kept) */
static inline void t211_blend(void *d, void *a, void *b, void *c, void *e, void *w)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "lqc2 $vf3, 0x0(%3)\n"
        "lqc2 $vf4, 0x0(%4)\n"
        "lqc2 $vf5, 0x0(%5)\n"
        "lqc2 $vf6, 0x0(%0)\n"
        "vmulax.xyz $ACC, $vf1, $vf5x\n"
        "vmadday.xyz $ACC, $vf2, $vf5y\n"
        "vmaddaz.xyz $ACC, $vf3, $vf5z\n"
        "vmaddw.xyz $vf6, $vf4, $vf5w\n"
        "sqc2 $vf6, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b), "r"(c), "r"(e), "r"(w) : "memory");
}

/* ---- data ---- */

/* .rodata 0x37BCF0 (batch 251, the join of the row tu_00211A80): the two parts (base, tip) of
   each weapon kind's blade, func_00211A80's table. A file-scope object: MWCC puts it before the
   functions' jump tables (jtbl_0037BD10 of func_00211270), as in the original. Global while
   func_00211A80 is asm (it reads D_0037BCF0 and the folded label D_0037BCF1 = [0][1], an absolute
   entry through config/symbol_addrs.txt; a static object is emitted too, but its local name
   would not resolve the asm reference); static once that function is C. */
const u8 D_0037BCF0[10][2] = {
    { 0x10, 0x12 }, { 0x11, 0x13 }, { 0x0E, 0x12 }, { 0x0F, 0x13 }, { 0x04, 0x06 },
    { 0x05, 0x07 }, { 0x02, 0x06 }, { 0x03, 0x07 }, { 0x0B, 0x01 }, { 0x0A, 0x0B },
};

/* ---- functions ---- */

static u32 *func_00210E20(u32 *p);
u32 *func_00210B60(u32 *p, T211Trail *t);  /* asm, parked */

/* func_00210B60: NON-MATCHING (21.5%, scheduling and registers all through - the shape is right), best attempt in nonmatching/tu_00210B60/func_00210B60.c */
INCLUDE_ASM("asm/nonmatchings/tu_00210B60", func_00210B60);

/* static in the original (func_00210E40 keeps a0 / a2 across the call); global here while
   func_00210E40 is asm, or MWCC drops it */
//@ func_00210CD0 0x210cd0
void func_00210CD0(QVec *out, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t * t2;
    out->x = -0.5f * t3 + t2 + -0.5f * t + 0.0f;
    out->y = 1.5f * t3 + -2.5f * t2 + 1.0f;
    out->z = -1.5f * t3 + 2.0f * t2 + 0.5f * t;
    out->w = 0.5f * t3 + -0.5f * t2;
}


//@ func_00210D60 0x210d60
static u32 *func_00210D60(u32 *p) {
    u32 *n;
    p = t211_w2b(p, 0x50000000, (u32)D_0035D2F0);
    p = t211_w2b(p, 0x11000000, 0);
    p = t211_w2b(p, 0x10000008, 0);
    p = t211_w2b(p, 0x11000000, 0x6C080000);
    n = p + 16;
    vu0CopyMatrix(p, (u8 *)D_0039C4C0 + 0x100);
    p = n + 16;
    vu0CopyMatrix(n, (u8 *)D_0039C4C0 + 0xC0);
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;
    return p + 4;
}

//@ func_00210E20 0x210e20
static u32 *func_00210E20(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* func_00210E40: NON-MATCHING (34.7% with func_00210CD0 static, the vertex loop), best attempt in nonmatching/tu_00210B60/func_00210E40.c */
INCLUDE_ASM("asm/nonmatchings/tu_00210B60", func_00210E40);

//@ func_00211090 0x211090
T211Trail *func_00211090(void) {
    T211Trail *t = NULL;
    if (D_0039C5F4 < 6) {
        t = &D_005844E0[D_0039C5F4];
        t->fC = 1;
        D_0039C0D8--;
        for (; D_0039C5F4 < 6; D_0039C5F4++) {
            if (D_005844E0[D_0039C5F4].fC == 0) {
                break;
            }
        }
    }
    return t;
}

//@ func_00211110 0x211110
void func_00211110(T211Trail *t, QVec *a, QVec *b, u8 c) {
    if (t != NULL) {
        t->f0 = 0;
        t->f9 = 0;
        t->fA = 0;
        t->fB = 0;
        vu0CopyVector(&t->f20, a);
        vu0CopyVector(&t->f30, b);
        t->f10 = 1;
        t->f1C = c;
        D_00584450[c]++;
        t211_mark(c, 1);
    }
}

//@ func_002111B0 0x2111b0
void func_002111B0(T211Trail *t) {
    if (t != NULL) {
        t->fC = 0;
        if (D_0039C5F4 >= t->f8) {
            D_0039C5F4 = t->f8;
        }
        D_0039C0D8++;
        if (D_00584450[t->f1C] > 0) {
            D_00584450[t->f1C]--;
        }
        if (D_00584450[t->f1C] == 0) {
            u8 k = t->f1C;
            t211_mark(k, 0);
        }
    }
}

/* the update of one trail (tu_00167600 calls it each frame with the weapon's matrix m and its
   kind k): the kind's texture block and first colour, the other packet half becomes the
   current one, the age bits f0 move up by 10; a new trail fills all 62 points with the two
   blade ends (f20 / f30 through m), a running one keeps 10 more points (max 62): the old
   half's points 0..1 and 10..51 shifted by 10, the new ends at 0 / 1, 2..9 copies of them,
   12..19 the Catmull-Rom points between the new and the last three pairs (the weights
   D_00584410); then the count of age bits, the colour and the s coordinates. The copies are
   vu0CopyVector; the loops that the original neither unrolls nor strength-reduces have a
   u32 counter with an (int) test (guide 6, "Loop pragmas as plain C" (C)), the unrolled bit
   loop and the first fill an int one; the parity of the 2..9 copy is a local set before
   the call; the body is one if-block (two early returns restore f20 earlier) */
//@ func_00211270 0x211270
void func_00211270(T211Trail *t, void *m, u32 k) {
    T211Half *h;
    T211Half *o;
    u32 i;
    u32 j;
    int b;
    int n;
    f32 f;
    union { f32 f; u32 u; } a;
    if (t != NULL && m != NULL) {
        switch (k) {
        case 0:
            t->f14 = (u32)D_003691B0;
            t->f18 = D_00369370;
            break;
        case 1:
            t->f14 = (u32)D_003691F0;
            t->f18 = D_00369380;
            break;
        case 2:
            t->f14 = (u32)D_00369230;
            t->f18 = D_00369390;
            break;
        case 4:
            t->f14 = (u32)D_003692B0;
            t->f18 = D_003693B0;
            break;
        case 3:
            t->f14 = (u32)D_00369270;
            t->f18 = D_003693A0;
            break;
        case 5:
            t->f14 = (u32)D_003692F0;
            t->f18 = D_003693C0;
            break;
        case 6:
            t->f14 = (u32)D_00369330;
            t->f18 = D_003693D0;
            break;
        default:
            t->f14 = (u32)D_003691B0;
            t->f18 = D_00369370;
            break;
        }
        t->fB = (t->fB + 1) % 2;
        h = &t->h[t->fB];
        o = &t->h[t->fB ^ 1];
        t->f0 <<= 10;
        if (t->f9 == 0) {
            t->f9 = 2;
            t->f0 |= 1;
            t->f0 |= 2;
            vu0ApplyMatrix(T211_P(h, 0), m, &t->f20);
            vu0ApplyMatrix(T211_P(h, 1), m, &t->f30);
            vu0ScaleVector(T211_P(h, 0), T211_P(h, 0), 1.0f / h->v[0].w);
            vu0ScaleVector(T211_P(h, 1), T211_P(h, 1), 1.0f / h->v[1].w);
            for (b = 2; b < 62; b += 2) {
                vu0CopyVector(T211_P(h, b), T211_P(h, 0));
                vu0CopyVector(T211_P(h, b + 1), T211_P(h, 1));
            }
        } else {
            n = t->f9 + 10;
            if (n > 62) {
                n = 62;
            }
            t->f9 = n;
            if (t->f10 != 0) {
                for (b = 0; b < 10; b++) {
                    t->f0 |= 1L << b;
                }
            }
            vu0CopyVector(T211_P(h, 10), T211_P(o, 0));
            vu0CopyVector(T211_P(h, 11), T211_P(o, 1));
            for (j = 10, i = 20; (int)i < 62; i++, j++) {
                vu0CopyVector(T211_P(h, i), T211_P(o, j));
            }
            vu0ApplyMatrix(T211_P(h, 0), m, &t->f20);
            vu0ApplyMatrix(T211_P(h, 1), m, &t->f30);
            vu0ScaleVector(T211_P(h, 0), T211_P(h, 0), 1.0f / h->v[0].w);
            vu0ScaleVector(T211_P(h, 1), T211_P(h, 1), 1.0f / h->v[1].w);
            for (i = 2; (int)i < 10; i++) {
                j = (int)i % 2;
                vu0CopyVector(T211_P(h, i), T211_P(h, j));
            }
            for (i = 12; (int)i < 20; i++) {
                j = (int)i % 2;
                t211_blend(T211_P(h, i), T211_P(h, j), T211_P(h, j + 10), T211_P(h, j + 20),
                           T211_P(h, j + 30), &D_00584410[((int)i - 12) / 2]);
            }
        }
        t->fA = 0;
        for (i = 0; (int)i < 62; i++) {
            if (t->f0 & (1L << i)) {
                t->fA++;
            }
        }
        func_00118E30(h->v[0].rgba, t->f18, 0x10);
        f = 1.0f / (f32)(int)((u32)t->f9 >> 1);
        for (i = 0; (int)i < t->f9; i++) {
            a.f = f * (f32)((int)i / 2);
            *(u32 *)&h->v[i].s = a.u;
        }
    }
}

/* the draw (effect.c calls it, asm): while a slot is in use, the VU1 header (D_00369190) and
   the matrix packet, then one packet per used slot whose character is not hidden in the
   current pass (D_0039C568 0 / 1: Chara 0x198 bit 6 / 7). The flag is an enum set in an
   if / else chain (the original builds the 0 / 1 with branches); the slot pointer is
   declared after the counter and set first in the for-init (t in s0, i in s1) */
//@ func_002118E0 0x2118e0
void func_002118E0(void) {
    u32 *p = SPR(u32 *, 0x158);
    if ((u32)D_0039C0D8 < 6) {
        u32 i;
        T211Trail *t;
        p[0] = 0x30000002;
        p[1] = (u32)D_00369190;
        p[2] = 0x13000000;
        p[3] = 0x51000002;
        p = func_00210D60(p + 4);
        for (t = D_005844E0, i = 0; i < 6; i++, t++) {
            if (t->fC != 0) {
                T211Bool skip;
                if (D_0039C568 == 0 && D_00484350[t->f1C].b198_6) {
                    skip = T211_TRUE;
                } else if (D_0039C568 == 1 && D_00484350[t->f1C].b198_7) {
                    skip = T211_TRUE;
                } else {
                    skip = T211_FALSE;
                }
                if (!skip) {
                    p = func_00210B60(p, t);
                }
            }
        }
    }
    SPR(u32 *, 0x158) = p;
}

//@ func_00211A50 0x211a50
int func_00211A50(void) {
    return D_00584450[0] > 0 && D_00584450[1] > 0;
}

/* func_00211A80 (the row tu_00211A80, joined in batch 251): NON-MATCHING (84.4%, registers: the
   original keeps the Chara pointer in a0 for the first call), best attempt in
   nonmatching/tu_00210B60/func_00211A80.c */
INCLUDE_ASM("asm/nonmatchings/tu_00210B60", func_00211A80);
