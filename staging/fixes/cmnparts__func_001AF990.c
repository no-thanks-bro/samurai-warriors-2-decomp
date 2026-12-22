/* Writes one glyph (character code id) into the sprite packet p and returns its advance.
   func_001AF990 (cmnparts, 0x1AF990, 0x5D0, VU0 + FPU, leaf) -- MATCH (batch 316 Part G).
   Static, with the two scales between col and alpha: its own code is the same for either linkage
   and order, but func_001AFF60 and func_001B0150 need the static, func_001AFF60 the order.
   Edits outside the function come first, in the prototypes near the top of src/cmnparts.c:
       static f32 func_001AF990(u64 *p, int id, QVec *pos, int col, f32 sx, f32 sy, int alpha, int f);
       int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, int e, u32 *out, f32 sx, f32 sy);
   (the second one is for cmnparts__func_001B04F0.c).
   Check: tools/dk.sh python3 tools/check_fixes.py --unit-file <copy with those edits>
          staging/fixes/cmnparts__func_001AF990.c staging/fixes/cmnparts__func_001AFF60.c
          staging/fixes/cmnparts__func_001B04F0.c */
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
/* the XYZ2 word of a screen vector through the VU0 (12.4 fixed point) */
static inline u64 cp_xyz(QVec *q) {
    CpIVec i;
    vu0FTOI4Vector(&i, q);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}

/* p[3] texture, p[4] RGBAQ, p[5] / p[7] ST, p[6] / p[8] XYZ2; pos = top left, col = index into
   D_00376C80; f != 0: integer XYZ with the 640/480 * 448/512 y scale, else cp_xyz. The advance is
   sx * width / 20, 0 for id >= 0x298. */
//@ func_001AF990 0x1af990
//== fix
static f32 func_001AF990(u64 *p, int id, QVec *pos, int col, f32 sx, f32 sy, int alpha, int f) {
    f32 s, t;
    f32 w = 0.0f;
    u32 c;
    QVec va, vb;
    int tu, tv;
    CpFont *fn = &D_00361E70;

    if (id < 0x298) {
        w = sx * fn->width[id] / 20.0f;
    }
    vu0CopyVector(&va, pos);
    vu0CopyVector(&vb, pos);
    if (f != 0) {
        vb.x += w;
        vb.y += sy;
    } else {
        vb.x += 0.8f * w;
        vb.y += 0.5f * sy;
    }
    c = id | 0x80000000;
    p[3] = cp_font_tex(c);
    p[4] = SCE_GS_SET_RGBAQ(D_00376C80[col][0], D_00376C80[col][1], D_00376C80[col][2], alpha,
                            0x3F800000);
    c = id | 0x80000000; /* set again: the second web gives the original's registers */
    if (c & 0x80000000) {
        u16 *g = (u16 *)((u8 *)fn->cell + (c & 0x7FFFFFFF) * 4);
        tu = g[0];
        tv = g[1];
    } else if (fn->tex2 == -1) {
        tu = fn->cw * (c % fn->cols);
        tv = fn->ch * (c / fn->cols);
    } else {
        u32 r = c % (fn->cols * fn->rows);
        tu = fn->cw * (r % fn->cols);
        tv = fn->ch * (r / fn->cols);
    }
    s = (f32)tu / (int)fn->tw + 0.001f;
    t = (f32)(tv + 1) / (int)fn->th;
    p[5] = CP_ST(s, t);
    s = (f32)(tu + fn->width[id]) / (int)fn->tw;
    t = (f32)(tv + fn->ch) / (int)fn->th - 0.001f;
    p[7] = CP_ST(s, t);
    if (f != 0) {
        p[6] = SCE_GS_SET_XYZ(((int)va.x << 4) + 0x7000,
                              CP_YD((int)va.y * 640 / 480 * 448 / 512),
                              (int)(65534.0f - va.z));
        p[8] = SCE_GS_SET_XYZ(((int)vb.x << 4) + 0x7000,
                              CP_YD((int)vb.y * 640 / 480 * 448 / 512),
                              (int)(65534.0f - vb.z));
    } else {
        p[6] = cp_xyz(&va);
        p[8] = cp_xyz(&vb);
    }
    return w;
}
