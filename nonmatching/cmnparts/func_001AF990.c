/* func_001AF990 (0x1AF990, 0x5D0, VU0 + FPU, leaf) -- parked, best 83.2% (65 bad, orig 372 /
   comp 375; batch 96's fix file, put here in batch 97); batch 52's draft: 67.6% (139 bad, orig
   372 / comp 373), 8 runs (whole draft + 6 variants runs + this file's check).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants nonmatching/cmnparts/func_001AF990.c --short
   (the version is non-static so it compiles against src/cmnparts.c's extern prototype; as `static`
   - with the prototype at the top of src/cmnparts.c made static too - it compiles identically.)
   Residual (pattern: register colouring that survives the linkage): every block is right - width
   (u8 -> float through the unsigned path), the two vu0CopyVector, the texture pick (an inline with
   early returns gives the original's three E70 loads and the shared E78 tail), RGBAQ from the
   colour table, cell position, the two ST words (u16 fields converted through (int)), integer
   XYZ and the vftoi4 XYZ - but the colouring differs from the first instruction on: original
   font pointer v1 / pos copy t2 / code a2 / flag v0; ours t2 / t3 / v1 / v0. Declaration order (6
   orders), `fn` as statement / const / inline getter / parameter of an inline, the code as an
   explicit flag variable or a bitfield union: no change (67.6%) or worse. The cell + ST part as an
   inline with its OWN `CpFont *fn` puts the code in a2 (73.5%) but loads the pointer twice.
   Blocks func_001B0150 (p kept in a0 across this leaf) and probably func_001AFF60 (delay slots
   at both calls).
   Batch 96 (register numbering rule, docs/notes/batch96.md): `CpFont *fn;` without initialiser,
   set by a statement `fn = &D_00361E70;` before `if (id < 0x298)` and AGAIN before
   `c = id | 0x80000000;`. The second assignment makes the font pointer of the cell / ST part a
   later web of fn (numbered after the other values, coloured first), so the colouring from the
   code on follows the original much more closely. Caveat: the original keeps fn in v1 as ONE web
   (one lui / addiu); the second assignment rebuilds the address (3 extra instructions), so this
   `//== best` is a pointer to the right colour order, not the final source. The extra
   assignment at four places (16 combinations): before the code 83.2%, before the RGBAQ word
   74.9%, before the cell part 73.5% (with several, the last one decides), after the width 67.2%.
   Untried: make the code's web later instead (the code in a reused variable, e.g. one that first
   holds a value used by the width test), so fn stays one web. */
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
//== best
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
