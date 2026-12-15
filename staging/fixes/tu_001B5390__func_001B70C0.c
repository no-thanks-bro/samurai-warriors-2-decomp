/* Fix file, batch 224 (harness only; study: //%%perm sweeps over s-register numbering).
   func_001B70C0 (0x1B70C0, 0x510, tu_001B5390) -- MATCH (was parked at 94.1%, batches 193 / 207).
   The font callback of the help line (see the parked file's header for the content).
   What closed the s-register rotation (fs / c / u / v): two declaration changes together,
   found by one gen_variants run (docs/notes/batch224.md, member 1):
   (1) the font state pointer fs declared (with its initialiser) AFTER c, code and rec - the
       initialised declarations in the order c, code, rec, fs (fs first: 94.1%, alone: 96.6%);
   (2) u declared before v (batch 207's v-before-u is right only while fs comes first).
   The rest of the function is the parked file's best version unchanged.
   Checked (batch 224) against a scratch copy of src/tu_001B5390.c and include/ (as on
   2026-12-15), and again against the live src/ and include/:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_001B5390.c --variants staging/fixes/tu_001B5390__func_001B70C0.c
     -> fix  MATCH  0 bad  comp 321  100.0%
   Apply: `tools/apply_variant.py src/tu_001B5390.c staging/fixes/tu_001B5390__func_001B70C0.c
   fix` (the head's T1B5IVec / t1b5_scr / D_0039C3C8 go above the function), delete
   nonmatching/tu_001B5390/func_001B70C0.c and this file, update the unit's "Parked:" line,
   `mwcc_try.py --data`, ninja. */
//@ func_001B70C0 0x1b70c0
#include "vu0.h"
extern int D_0039C3C8;
/* T1B5FRec / T1B5Rgba / T1B5FCtx / T1B5FSt, t1b5_gtex and T1B5_GLYPH_UV are in the unit
   since batch 209 (func_001BA1F0 uses them) */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T1B5IVec;
static inline u64 t1b5_scr(QVec *s, f32 yo) {
    T1B5IVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += yo;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
//== fix
void func_001B70C0(void *cp, void *s)
{
    T1B5FCtx *c = cp;
    u32 code = c->code;
    T1B5FRec *rec = c->rec;
    T1B5FSt *fs = (T1B5FSt *)D_0047C0A0;
    int u;
    int v;
    u32 n;
    u64 *p;
    QVec pos;
    QVec q0;
    QVec q1;
    u64 r;
    T1B5_GLYPH_UV(rec, code, u, v)
    n = rec->cols * rec->rows;
    p = func_00105980(t1b5_gtex(rec, code, n), 0);
    p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[7] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);

    pos.x = (f32)c->x;
    pos.y = (f32)c->y;
    pos.z = (f32)fs->f1C;
    pos.w = 0.0f;
    pos.y = pos.y * 1.1666667f;
    vu0CopyVector(&q0, &pos);
    if (D_0039C3C8 == 1) {
        q0.y = q0.y * 0.5f;
        r = t1b5_scr(&q0, 1936.0f);
    } else {
        r = t1b5_scr(&q0, 1824.0f);
    }
    p[6] = r;
    pos.x += (f32)c->w;
    pos.y += (f32)c->h;
    vu0CopyVector(&q1, &pos);
    if (D_0039C3C8 == 1) {
        q1.y = q1.y * 0.5f;
        r = t1b5_scr(&q1, 1936.0f);
    } else {
        r = t1b5_scr(&q1, 1824.0f);
    }
    p[8] = r;
    func_00105A20(p, c->pri);
}
