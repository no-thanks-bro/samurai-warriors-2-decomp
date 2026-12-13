/* func_001B70C0 (0x1B70C0, 0x510) -- PARKED, batch 193 / 207: best 94.1% (20 bad, 321 insns for
   321; batch 193 had 92.5%, 25 bad). Batch 207: v declared before u (a perm of the declarations u, v, n, p, r:
   v then takes its register; a second perm of fs, c, code, rec, u, v as plain declarations, 720
   versions, nothing better - fs, c and u stay rotated).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001B5390.c --variants nonmatching/tu_001B5390/func_001B70C0.c --short
   Diff class: registers only - one s-register rotation, every instruction and stack slot exact.
   The font callback of the help line (func_001BEED0 sets D_0047C0A0.cb = func_001B70C0): one
   glyph sprite as font.c's mode 0 (func_00144830: the same glyph u / v macro and texture
   inline, RGBAQ of colour 0, the two UV words), but the two XYZ words through VU0: pos =
   (x, y * 1.1666667f, depth fs->f1C, 0); per corner a copy, halved y when D_0039C3C8 == 1,
   + (1792, 1936) or + (1792, 1824), z = 65534 - z, vftoi4, z >>= 4; the second corner
   pos.x += w, pos.y += h (h not scaled).
   What decided the shape (10 runs + the pragma sweep, 58 versions, nothing better):
   - the copy and the D_0039C3C8 test written in the body, the screen part a static inline with
     its own i / b (stack: pos 0xF0, the two copies 0xE0 / 0xD0, then the four i / b pairs);
     nested inlines (a "xyz" inline holding the test) leave vu0FTOI4Vector or the inner inline
     as a `jal` (the inline budget of a 0x500-byte function), a macro gives the other stack order;
   - the result through a local r and one store after the if (p[6] = in both arms: 88%);
   - the constant 1.1666667f (0x3F955556; 1.1666666f is 0x3F955555); pos x, y, z, w in that
     order.
   Residual (25 bad): the original has fs (&D_0047C0A0) in s3, c in s2, u / v in s1 / s0; ours
   c s3, u s2, v s1, fs s0 - fs is numbered last (a constant address used once, the hoisted
   value), the original numbers it first. Tried: fs declared first / last / as a const pointer /
   volatile / `&D_0047C0A0`, assigned as a statement, the second parameter reassigned, the
   context through an int or void * parameter copied into c, a cast view without fs, an inline
   wrapper taking (fs, c) (budget: jal), a dead `if (fs == NULL) return;` - none moves fs.
   Next: find a matched function with a once-used global address in the highest s-register
   (font.c func_001475B0 has fs early, but it is used in a loop); try fs used twice. */
//@ func_001B70C0 0x1b70c0
//== best
#include "vu0.h"
extern int D_0039C3C8;
/* font.c's FontRec / FontCtx / FontState, the parts read here */
typedef struct {
    u64 tex;            /* 0x00 texture handle */
    u64 clut;           /* 0x08 second handle (-1 = none) */
    void *f10;          /* 0x10 non-NULL: 2-byte codes (glyph = code | 0x80000000) */
    u32 n;              /* 0x14 */
    u8 *wtab;           /* 0x18 */
    u16 tw;             /* 0x1C */
    u16 th;             /* 0x1E */
    u16 gw;             /* 0x20 */
    u16 f22;            /* 0x22 */
    u16 cw;             /* 0x24 */
    u16 ch;             /* 0x26 */
    u16 cols;           /* 0x28 */
    u16 rows;           /* 0x2A */
    int f2C;
} T1B5FRec;             /* 0x30 */
typedef struct {
    u8 r, g, b, a;
} T1B5Rgba;
typedef struct T1B5FCtx {
    int *f00;           /* 0x00 */
    T1B5FRec *rec;      /* 0x04 */
    int code;           /* 0x08 */
    int x;              /* 0x0C */
    int y;              /* 0x10 */
    int w;              /* 0x14 */
    int h;              /* 0x18 */
    int pri;            /* 0x1C */
    T1B5Rgba col[4];    /* 0x20 */
    int n;              /* 0x30 */
} T1B5FCtx;             /* 0x34 */
typedef struct {
    void *cb;           /* 0x00 */
    int col[4];         /* 0x04 */
    int col2;           /* 0x14 */
    int mode;           /* 0x18 */
    int f1C;            /* 0x1C depth */
} T1B5FSt;
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T1B5IVec;
static inline u64 t1b5_gtex(T1B5FRec *rec, u32 code, u32 n) {
    if (code & 0x80000000) {
        if ((code & 0x7FFFFFFF) < 0x191) {
            return rec->tex;
        }
    } else if (rec->clut == -1) {
        return rec->tex;
    } else if (code < n) {
        return rec->tex;
    }
    return rec->clut;
}
#define T1B5_GLYPH_UV(rec, code, u, v)                                  \
    if ((code) & 0x80000000) {                                          \
        u16 *g = (u16 *)((u8 *)(rec)->f10 + ((code) & 0x7FFFFFFF) * 4); \
        u = g[0];                                                       \
        v = g[1];                                                       \
    } else if ((rec)->clut == -1) {                                     \
        u = (rec)->gw * ((code) % (rec)->cols);                         \
        v = (rec)->f22 * ((code) / (rec)->cols);                        \
    } else {                                                            \
        u32 k = (code) % ((rec)->cols * (rec)->rows);                   \
        u = (rec)->gw * (k % (rec)->cols);                              \
        v = (rec)->f22 * (k / (rec)->cols);                             \
    }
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

void func_001B70C0(void *cp, void *s)
{
    T1B5FSt *fs = (T1B5FSt *)D_0047C0A0;
    T1B5FCtx *c = cp;
    u32 code = c->code;
    T1B5FRec *rec = c->rec;
    int v;
    int u;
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
