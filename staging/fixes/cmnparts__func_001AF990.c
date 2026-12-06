/* Fix file, batch 96 (study: which value gets which s-register).
   func_001AF990 (0x1AF990, 0x5D0, VU0 + FPU, leaf) -- NOT A MATCH, an improvement only: 83.2%
   (was 67.6%, 139 bad, in the parked attempt nonmatching/cmnparts/func_001AF990.c of batch 52),
   but 375 instructions where the original has 372.
   What changed (batch 96's web rule): `CpFont *fn;` without initialiser, set by a statement
   `fn = &D_00361E70;` before `if (id < 0x298)` and AGAIN before `c = id | 0x80000000;`. The second
   assignment makes the font pointer of the cell / ST part a later web of fn, numbered after the
   other values and coloured first, so the colouring from the code on follows the original much
   more closely (the font pointer and the code in the original's low registers).
   Caveat: the original keeps fn in v1 as ONE web (one lui / addiu); here the second assignment
   rebuilds the address (the extra lui / addiu are wrong code), so this is a pointer to the right
   colour order, not the final source. Batch 96 tried the extra assignment at four places
   (after the width, before the code, before the RGBAQ word, before the cell part; 16
   combinations, 1 run): before the code 83.2%, before the RGBAQ word 74.9%, before the cell
   part 73.5% (with several, the last one decides), after the width 67.2%. Untried: making
   the code's web later instead (a reused variable for the code, e.g. the code first held in a
   variable used by the width test), so fn needs no second web.
   Checked against src/cmnparts.c (commit 93ef307, INCLUDE_ASM line) with batch 96's snapshot of
   include/, and against the live src/cmnparts.c / include/ at the end of batch 96:
     tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants staging/fixes/cmnparts__func_001AF990.c
     -> fix  diff  65 bad  comp 375  83.2%
   Use: keep the function parked; put this version (or its idea) into
   nonmatching/cmnparts/func_001AF990.c's notes. The head is the parked file's helpers
   (vu0.h, CpIVec, D_00376C80, CP_ST, cp_font_tex). */
#include "vu0.h"
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) CpIVec;
extern u8 D_00376C80[][4]; /* .rodata: glyph colours (r, g, b, -) */
/* GS ST word from two floats' bits (stack locals read back with lwu; as im_manager.c) */
#define CP_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))
/* the font texture for character code c (bit 31 set: c & 0x7FFFFFFF indexes the cell table;
   below 0x191 they are in the first texture) */
static inline u64 cp_font_tex(u32 c) {
    int n = D_00361E98[0] * D_00361E9A[0];
    if (c & 0x80000000) {
        if ((c & 0x7FFFFFFF) < 0x191) {
            return D_00361E70.tex;
        }
    } else {
        if (D_00361E78[0] == -1) {
            return D_00361E70.tex;
        }
        if (c < n) {
            return D_00361E70.tex;
        }
    }
    return D_00361E78[0];
}

/* one glyph into the packet p (texture, RGBAQ, ST, XYZ2 words): id = character code, pos =
   top left, col = index into D_00376C80, f != 0: integer XYZ with the 640/480 * 448/512 y
   scale (else VU0 ftoi4); returns its advance sx * width / 20. Static: func_001B0150 keeps p
   in a0 across the call (MWCC knew this leaf's register use). */
//@ func_001AF990 0x1af990
//== fix
f32 func_001AF990(u64 *p, int id, QVec *pos, int col, int alpha, int f, f32 sx, f32 sy) {
    f32 s;
    f32 t;
    CpFont *fn;
    f32 w = 0.0f;
    QVec a;
    QVec b;
    CpIVec ia;
    CpIVec ib;
    u32 c;
    int u;
    int v;

    fn = &D_00361E70;
    if (id < 0x298) {
        w = sx * fn->width[id] / 20.0f;
    }
    vu0CopyVector(&a, pos);
    vu0CopyVector(&b, pos);
    if (f != 0) {
        b.x += w;
        b.y += sy;
    } else {
        b.x += 0.8f * w;
        b.y += 0.5f * sy;
    }
    fn = &D_00361E70;
    c = id | 0x80000000;
    p[3] = cp_font_tex(c);
    p[4] = SCE_GS_SET_RGBAQ(D_00376C80[col][0], D_00376C80[col][1], D_00376C80[col][2], alpha,
                            0x3F800000);
    if (c & 0x80000000) {
        v = fn->cell[c & 0x7FFFFFFF][1];
        u = fn->cell[c & 0x7FFFFFFF][0];
    } else if (fn->tex2 == -1) {
        u = fn->cw * (c % fn->cols);
        v = fn->ch * (c / fn->cols);
    } else {
        u32 r = c % (fn->cols * fn->rows);
        u = fn->cw * (r % fn->cols);
        v = fn->ch * (r / fn->cols);
    }
    s = (f32)u / (int)fn->tw + 0.001f;
    t = (f32)(v + 1) / (int)fn->th;
    p[5] = CP_ST(s, t);
    s = (f32)(u + fn->width[id]) / (int)fn->tw;
    t = (f32)(v + fn->ch) / (int)fn->th - 0.001f;
    p[7] = CP_ST(s, t);
    if (f != 0) {
        p[6] = SCE_GS_SET_XYZ(((int)a.x << 4) + 0x7000,
                              ((((int)a.y * 640 / 480 * 448 / 512) << 4) - 0xE00) / *(int *)0x70000154 + 0x8000,
                              (int)(65534.0f - a.z));
        p[8] = SCE_GS_SET_XYZ(((int)b.x << 4) + 0x7000,
                              ((((int)b.y * 640 / 480 * 448 / 512) << 4) - 0xE00) / *(int *)0x70000154 + 0x8000,
                              (int)(65534.0f - b.z));
    } else {
        vu0FTOI4Vector(&ia, &a);
        ia.z >>= 4;
        p[6] = SCE_GS_SET_XYZ(ia.x, ia.y, ia.z);
        vu0FTOI4Vector(&ib, &b);
        ib.z >>= 4;
        p[8] = SCE_GS_SET_XYZ(ib.x, ib.y, ib.z);
    }
    return w;
}
