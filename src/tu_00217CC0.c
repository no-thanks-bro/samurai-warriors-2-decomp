/* tu_00217CC0: written from scratch in staging (batch 270). The file map's row
   0x217CC0-0x217F50 (2 functions, no data).
   The 2D elements' draw: func_00217CC0 sends the GS register pair that turns texturing on
   (the twin of tu_002179F0.c's func_00217C60, which sends 0x3000D), func_00217D00 draws one
   element (tu_002179F0.c's O217, tu_0025CDA0.c's T25CEl) as a textured strip of four
   vertices from an image part (tu_0025CDA0.c's T25CImg): texture coordinates lo / hi as raw
   float bits, the corners at the element's position plus the part's offsets, through vftoi4
   (12.4 fixed point) to GS XYZ around 0x7000 / 0x7900 (y halved: field rendering).
   The only C caller is tu_0025CDA0.c; boundary: docs/notes/batch270.md, "Unit boundary". */
#include "common.h"
#include "types.h"          /* QVec, func_001051D0 / func_00105490 / func_00105C70 */
#include "macros.h"         /* SCE_GS_SET_XYZ */
#include "vu0.h"            /* vu0FTOI4Vector */

/* ---- types ---- */

/* a moving 2D element (tu_002179F0.c's O217, tu_0025CDA0.c's T25CEl), 0x30 */
typedef struct {
    QVec a;             /* 0x00 position */
    QVec b;             /* 0x10 */
    f32 t;              /* 0x20 */
} T217El;

/* an image part (tu_0025CDA0.c's T25CImg): x / y offsets of the four corners */
typedef struct {
    f32 f[8];
} T217Img; /* 0x20 */

/* the vftoi4 result (im_manager.c's ImIVec) */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T217IVec;

/* ---- other units' functions ---- */
void func_00105DD0(u64 *p);         /* tu_00104290.c: send a packet of func_00105C70 */

/* ---- this unit's functions ---- */
void func_00217CC0(void);
void func_00217D00(T217El *e, T217Img *img, u64 tex, f32 lo, f32 hi);

/* GS ST word of the raw float bits s / t */
#define T217_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))

//@ func_00217CC0 0x217CC0
void func_00217CC0(void)
{
    u64 *p = func_001051D0();
    p[2] = 0x5000D;
    p[3] = 0x48;
    func_00105490(p);
}

//@ func_00217D00 0x217D00
void func_00217D00(T217El *e, T217Img *img, u64 tex, f32 lo, f32 hi)
{
    QVec v;             /* declared before iv: v at sp + 0x50, iv at sp + 0x40 */
    T217IVec iv;
    u64 *p;

    v.z = 0.0f;
    v.w = 0.0f;
    p = func_00105C70(tex, 1);
    p[4] = 0x3F80000080000000;
    p[7] = 0x3F80000080000000;
    p[10] = 0x3F80000080000000;
    p[13] = 0x3F80000080000000;
    p[5] = T217_ST(lo, lo);
    p[8] = T217_ST(hi, lo);
    p[11] = T217_ST(lo, hi);
    p[14] = T217_ST(hi, hi);
    v.x = img->f[0] + e->a.x;
    v.y = img->f[1] + e->a.y;
    vu0FTOI4Vector(&iv, &v);
    p[6] = SCE_GS_SET_XYZ(iv.x + 0x7000, (iv.y >> 1) + 0x7900, iv.z);
    v.x = img->f[2] + e->a.x;
    v.y = img->f[3] + e->a.y;
    vu0FTOI4Vector(&iv, &v);
    p[9] = SCE_GS_SET_XYZ(iv.x + 0x7000, (iv.y >> 1) + 0x7900, iv.z);
    v.x = img->f[4] + e->a.x;
    v.y = img->f[5] + e->a.y;
    vu0FTOI4Vector(&iv, &v);
    p[12] = SCE_GS_SET_XYZ(iv.x + 0x7000, (iv.y >> 1) + 0x7900, iv.z);
    v.x = img->f[6] + e->a.x;
    v.y = img->f[7] + e->a.y;
    vu0FTOI4Vector(&iv, &v);
    p[15] = SCE_GS_SET_XYZ(iv.x + 0x7000, (iv.y >> 1) + 0x7900, iv.z);
    func_00105DD0(p);
}
