/* func_00217F50 - NON-MATCHING (batch 270): best 15.0% (182 bad, orig 153 / compiled 149 insns),
 * standalone. STANDALONE since batch 263: the row tu_00217F50 (0x217F50-0x218550, this
 * function and func_002181C0, hand-written VU0, not attempted) stays an asm row - no unit
 * (queue item 263); the head of the former staging/tu_00217F50.c (its comment, types,
 * externs, written in batch 270) is part of this file now. A unit for the row is made when the
 * function matches; its row then: `tu_00217F50,c,0x217F50-0x218550,,0x369490-0x3697E0,`
 * (the three .data tables are read only here; .bss 0x58D690-0x58DBA0 stays extern).
 * The unit: a VU1 pass of the stage (the packet shapes of tu_00208EC0.c / tu_00204B00.c);
 * func_00217F50 fills the two double-buffered pass headers D_0058D690 (0xE0 each: DMA words +
 * seven floats of the stage's row k = D_0039C644 of D_00369750), the GS packet D_0058D850
 * (GIF tag, ALPHA_1, TEX0_1 from D_003689F0[0]) and seven 0x70-byte strip records D_0058D880
 * (GIF tag + two PACKED vertices: ST, RGBA from row k of D_00369490, XYZ from +-x, +-x / 2 of
 * row k of D_003696C0); func_002181C0 sends them per frame when the camera sees the point.
 * Both are called from effect.c; boundary: docs/notes/batch270.md, "Unit boundary".
 * The statements, the loops, the data rows and the records'
 * layout are the original's (every store lands at the original's offset); the score is low
 * because the schedule differs throughout. Diff class: (1) the three GIF packet pairs
 * D_0058D850 / 860 / 870: the original builds each address in a register (lui + addiu,
 * then sd 0 / 8) and interleaves them with the pass loop's set-up, ours stores through
 * %lo (a pointer local, an inline, volatile, q[0..5] or *q++ all fold to the direct form);
 * (2) the two 1.0f words of the second vertex's ST (+0x40 / +0x44 of a record) come from a
 * register made at the very top (lui in the k clamp's delay slot) and sign-extended
 * (dsll32 / dsra32) after the first loop, the third 1.0f and the first vertex's Q from a
 * second plain lui - ours uses one register for all four; (3) the original saves s0 (frame
 * 0x20) for the GIF tag 0x302F400000008002, ours fits in temporaries (frame 0x10);
 * (4) k * 28 is computed once and reused for both float tables.
 * What it took (4 runs + the full pragma sweep: no pragma helps; markcounterloops is an
 * internal compiler error): the record as T217FRec (0x70 from D_0058D880 + 0x10), the colour
 * words copied one by one (a struct copy goes through the FPU), the two floats through
 * *(u32 *)& of locals a / b (the original's stack slots 0x14 / 0x10).
 * Lead: (2) says the first two 1.0f are a 64-bit value truncated (e.g. a u64 / long
 * expression or a value made before the k clamp); the base-register stores look like a
 * packet macro on a 128-bit type or a function-like macro with its own pointer.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_00217F50/func_00217F50.c --short
 */
#include "common.h"
#include "types.h"          /* QVec */
#include "StgAmbient.h"     /* D_0039C644 (the stage variant) */

/* ---- types ---- */

/* a pass header (one per frame buffer), 0xE0 */
typedef struct {
    u32 w[4];           /* 0x00 DMA / VIF words */
    u8 pad10[0xB4];
    f32 fC4[7];         /* 0xC4 the stage's seven pass values */
} T217FPass;

typedef struct { u32 w[4]; } T217FW4;

/* a strip record: GIF tag (PACKED ST / RGBA / XYZ2, two loops) and two vertices, 0x70 */
typedef struct {
    u64 tag;            /* 0x00 */
    u64 regs;           /* 0x08 */
    f32 st0[4];         /* 0x10 */
    u32 col0[4];        /* 0x20 */
    u32 xyz0[4];        /* 0x30 */
    f32 st1[4];         /* 0x40 */
    u32 col1[4];        /* 0x50 */
    u32 xyz1[4];        /* 0x60 */
} T217FRec;

typedef struct {
    u32 w[4];           /* 0x00 DMA / VIF words */
    T217FRec r[7];      /* 0x10 */
} T217FStrip;

/* ---- data ---- */
extern T217FPass D_0058D690[2];     /* .bss */
extern u64 D_0058D850[2];           /* .bss GIF tag */
extern u64 D_0058D860[2];           /* .bss ALPHA_1 */
extern u64 D_0058D870[2];           /* .bss TEX0_1 */
extern T217FStrip D_0058D880;       /* .bss */
extern u64 D_003689F0[];            /* .data TEX0 per texture id (effect.c) */
extern T217FW4 D_00369490[5][7];    /* .data strip colours per stage row */
extern f32 D_003696C0[5][7];        /* .data strip half widths per stage row */
extern f32 D_00369750[5][7];        /* .data pass values per stage row */

/* ---- this unit's functions ---- */
void func_00217F50(void);
void func_002181C0(void);

/* ---- functions ---- */

//@ func_00217F50 0x217F50
void func_00217F50(void)
{
    int k;
    u32 i;
    T217FPass *p;
    f32 *f;
    T217FRec *r;
    T217FW4 *c;
    f32 *s;
    f32 a;
    f32 b;
    u64 *q;

    k = D_0039C644;
    if (k >= 5) {
        k = 0;
    }
    q = D_0058D850;
    q[0] = 0x1000000000008002;
    q[1] = 0xE;
    q = D_0058D860;
    q[0] = 0x48 | ((u64)0x80 << 32);
    q[1] = 0x42;
    q = D_0058D870;
    q[0] = D_003689F0[0];
    q[1] = 6;
    f = D_00369750[k];
    for (i = 0, p = D_0058D690; i < 2; i++, p++) {
        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0x13000000;
        p->w[3] = 0x6C0D0000;
        p->fC4[0] = f[0];
        p->fC4[1] = f[1];
        p->fC4[2] = f[2];
        p->fC4[3] = f[3];
        p->fC4[4] = f[4];
        p->fC4[5] = f[5];
        p->fC4[6] = f[6];
    }
    D_0058D880.w[0] = 0;
    D_0058D880.w[1] = 0;
    D_0058D880.w[2] = 0x13000000;
    D_0058D880.w[3] = 0x6C318000;
    c = D_00369490[k];
    s = D_003696C0[k];
    r = D_0058D880.r;
    for (i = 0; i < 7; i++, r++, c++, s++) {
        r->tag = 0x302F400000008002;
        r->regs = 0x412;
        a = -1.0f * *s;
        b = a / 2.0f;
        r->xyz0[0] = *(u32 *)&a;
        r->xyz0[1] = *(u32 *)&b;
        r->xyz0[2] = 0xFFF50;
        r->xyz0[3] = 0;
        a = *s;
        b = *s / 2.0f;
        r->xyz1[0] = *(u32 *)&a;
        r->xyz1[1] = *(u32 *)&b;
        r->xyz1[2] = 0xFFF50;
        r->xyz1[3] = 0;
        r->st0[0] = 0.0f;
        r->st0[1] = 0.0f;
        r->st0[2] = 1.0f;
        r->st0[3] = 0.0f;
        r->st1[0] = 1.0f;
        r->st1[1] = 1.0f;
        r->st1[2] = 1.0f;
        r->st1[3] = 0.0f;
        r->col0[0] = c->w[0];
        r->col0[1] = c->w[1];
        r->col0[2] = c->w[2];
        r->col0[3] = c->w[3];
        r->col1[0] = c->w[0];
        r->col1[1] = c->w[1];
        r->col1[2] = c->w[2];
        r->col1[3] = c->w[3];
    }
}
