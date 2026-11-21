/* func_001B4BD0 - NON-MATCHING: 16 bad of 103 (84.8%). First VU0 function tried.
 * Harness now (exact original length, score = equal insns / longer side): 16 bad, orig 103 / compiled 105 insns, 90.5%.
 * What works [V]: GCC-style __asm__ __volatile__ VU0 helpers (operands are evaluated in
 * operand-list order d, a, b like the original); 16-byte struct copies come from an asm
 * copy helper "lq $6 / sq $6"; vector type = struct with __attribute__((aligned(16)))
 * BEFORE the typedef name; "pos" declared before the 0x50-byte local gives the stack layout.
 * #pragma peephole off is REQUIRED here: with it on, MWCC folds "addiu rX, base, off" into
 * the asm memory operand ("lq $6, 0x40($s0)"); the original keeps the address in a register.
 * (peephole off breaks 1-2 functions in every other matched unit, so it would have to be
 * scoped to this function.)  #pragma volatileasm on stops MWCC from optimising CW-style
 * asm {} blocks (it turned sqc2+lqc2 into vmove); with GCC-style asm it changes nothing here.
 * Residual: (1) MWCC inserts a nop between "mfc1 $8, %2" and "qmtc2.ni $8" in VecScale
 * (2 nops); the original has none (.set noreorder/nomacro/noat/asm_nonvolatile, #pragma
 * nomacro, an "r" operand instead of "f": no change). (2) the scheduler hoists the source
 * address addiu above the destination addiu in 3 copies and in VecSub/the 2nd block;
 * lui 0x4000 placed earlier. #pragma schedule off: much worse.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/Bullet/func_001B4BD0.c --diff
 */
#include "common.h"
#include "linkdata.h"
#pragma volatileasm on

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) BulletVec;

/* Model instance (0x170 bytes) from the 0x14Fxxx module; same "used" bit as
 * HorseInst in HorseModel.c. */
typedef struct {
    u8 pad000[0x168];
    s8 used : 1;        /* 0x168 bit 0 */
    u8 pad169[7];
} BulletInst;

typedef struct {
    u8 pad00[0x30];
    int f30;            /* 0x30: bit 25 tested by func_001B4A30 */
} BulletOwner;

/* Bullet object (size >= 0xBC) [V offsets]. */
typedef struct {
    u8 pad00[0x30];
    BulletVec f30;      /* 0x30: position (passed as a vector) */
    u8 pad40[0x30];
    BulletOwner *f70;   /* 0x70 */
    u8 pad74[4];
    f32 f78;            /* 0x78 */
    u8 pad7C[4];
    f32 f80;            /* 0x80 */
    u8 pad84[4];
    void *f88;          /* 0x88: handle released with func_0016B1C0 */
    s8 b0 : 1;          /* 0x8C bit 0 */
    s8 b1 : 1;          /* 0x8C bit 1 */
    s8 b2 : 1;          /* 0x8C bit 2 */
    s8 b3 : 1;          /* 0x8C bit 3 */
    int f90;            /* 0x90 */
    s16 pad94;
    s16 f96;            /* 0x96 */
    int f98;            /* 0x98 */
    int f9C;            /* 0x9C */
    BulletInst *fA0;    /* 0xA0 */
    int fA4;            /* 0xA4 */
    int padA8;
    int fAC;            /* 0xAC */
    u64 fB0;            /* 0xB0 */
    int fB8;            /* 0xB8 */
} Bullet;


typedef struct {
    u8 pad00[0x20];
    BulletVec f20;
    BulletVec f30;
    BulletVec f40;
    BulletVec f50;
} Seg;
typedef struct { u8 pad[0x50]; Seg *f50; } Hit;
typedef struct { BulletVec a, b, c, d, e; } Five;

extern int func_0016C7B0(Five *, BulletVec *, int, f32, f32);

static inline void VecCopy(BulletVec *d, BulletVec *a) {
    __asm__ __volatile__(
    "lq $6, 0x0(%1)
"
    "sq $6, 0x0(%0)
"
    : : "r"(d), "r"(a) : "memory", "$6");
}
static inline void VecSub(BulletVec *d, BulletVec *a, BulletVec *b) {
    __asm__ __volatile__(
    "lqc2 $vf1, 0x0(%1)
"
    "lqc2 $vf2, 0x0(%2)
"
    "vsub.xyzw $vf3, $vf1, $vf2
"
    "sqc2 $vf3, 0x0(%0)
"
    : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void VecAdd(BulletVec *d, BulletVec *a, BulletVec *b) {
    __asm__ __volatile__(
    "lqc2 $vf1, 0x0(%1)
"
    "lqc2 $vf2, 0x0(%2)
"
    "vadd.xyzw $vf3, $vf1, $vf2
"
    "sqc2 $vf3, 0x0(%0)
"
    : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void VecScale(BulletVec *d, BulletVec *a, f32 f) {
    __asm__ __volatile__(
    "lqc2 $vf1, 0x0(%1)
"
    "mfc1 $8, %2
"
    "qmtc2.ni $8, $vf2
"
    "vmulx.xyzw $vf3, $vf1, $vf2x
"
    "sqc2 $vf3, 0x0(%0)
"
    : : "r"(d), "r"(a), "f"(f) : "memory", "$8");
}
static inline void VecNormalize(BulletVec *d, BulletVec *a) {
    __asm__ __volatile__(
    "lqc2 $vf1, 0x0(%1)
"
    "vmul.xyz $vf2, $vf1, $vf1
"
    "vaddy.x $vf2, $vf2, $vf2y
"
    "vaddz.x $vf2, $vf2, $vf2z
"
    "vsqrt $Q, $vf2x
"
    "vwaitq
"
    "vaddq.x $vf2, $vf0, $Q
"
    "vnop
"
    "vnop
"
    "vdiv $Q, $vf0w, $vf2x
"
    "vsub.xyzw $vf3, $vf0, $vf0
"
    "vwaitq
"
    "vmulq.xyz $vf3, $vf1, $Q
"
    "sqc2 $vf3, 0x0(%0)
"
    : : "r"(d), "r"(a) : "memory");
}

#pragma peephole off
//@ func_001B4BD0 0x1b4bd0
void func_001B4BD0(Bullet *p, Hit *h, BulletVec *out, int arg3) {
    BulletVec pos;
    Five s;
    BulletVec m1;
    BulletVec m2;
    Seg *g = h->f50;
    VecCopy(&s.a, &g->f40);
    VecCopy(&s.e, &g->f40);
    VecCopy(&s.b, &g->f50);
    VecCopy(&s.c, &g->f30);
    VecCopy(&s.d, &g->f20);
    VecCopy(&pos, &p->f30);
    pos.y += 2.0f * p->f80;
    if (func_0016C7B0(&s, &pos, arg3, 2.0f * (2.0f * p->f80), 2.0f * p->f78)) {
        VecSub(&m1, &g->f20, &g->f30);
        VecScale(&m1, &m1, 0.5f);
        VecAdd(&m1, &m1, &g->f30);
        VecSub(&m2, &g->f40, &g->f50);
        VecScale(&m2, &m2, 0.5f);
        VecAdd(&m2, &m2, &g->f50);
        VecSub(out, &m1, &m2);
        VecNormalize(out, out);
    }
}
