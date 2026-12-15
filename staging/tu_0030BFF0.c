/* tu_0030BFF0: staging file (batch 218), written from scratch. The file map's rows
   tu_0030BFF0 (0x30BFF0-0x30C0C0), tu_0030C0C0 (0x30C0C0-0x30CAD0), tu_0030CAD0, tu_0030CDE0,
   tu_0030D340, tu_0030EAA0, tu_0030F010, tu_0030F810, tu_0030FB80 and tu_00310000
   (0x30BFF0-0x310490): 31 functions, written as the front of the source file whose unit is
   tu_00310490 (0x310490-0x31D9C0; docs/notes/batch212.md "Unit boundary", batch218.md). The
   types and macros the two parts share are tu_00310490.c's (T315_PX / T315_PY / T315_SY).

   What the code is: a player's pad set-up (the button of an action, its icon and its glyph
   string), three "blink" objects in .bss (an alpha that moves between two bounds; D_005EC590 /
   0x5EC5A8 / 0x5EC5C0), and the windows / cursor frames of the menus as GS sprite packets of
   texture-pack images (0x3F5A .. 0x3F62, 0x3F77): one sprite, three slices (two ends and a
   stretched middle), nine slices, three gouraud quads, mostly drawn once at a fixed alpha and
   once more with the blink alpha in additive mode (ALPHA 0x48 / 0x44). The slices go through
   the inline helpers tbf_sl / tbf_slc / tbf_g4 (written out, the `or`s of some positions swap
   their operands). The functions only this file calls are static (the build matches either way
   except for func_0030BFF0, whose caller keeps t-registers across the call only when it is a
   static function defined above it).

   Data: nothing from C. D_0036E160 / D_0036E180 (.data tables), D_0039C290 (.sdata colour),
   D_003983F0 .. (.rodata) and the .bss D_005EC590 .. D_005EC5D0 stay extern. */

#include "common.h"
#include "types.h"          /* D_004DEAB0, D_004E3078, func_00107040, func_00105980 / 0x105A20,
                               func_001051D0 / 0x105310, func_00105C70 / 0x105D10 */
#include "macros.h"         /* SPR, SCE_GS_SET_RGBAQ / UV / XYZ */
#include "sc_ubase.h"       /* D_004C7850, func_0019A520 */

/* ---- types ---- */

/* a player's pad set-up (StateConfig.c PadRec, tu_001A1EB0.c T1APad): the button of each
   action */
typedef struct {
    u8 key[0x11];       /* 0x00 */
    u8 fl;              /* 0x11 */
} TbfPad; /* 0x12 */
typedef struct {
    u8 head[0x2E1C];
    TbfPad pad[2];      /* 0x2E1C */
} TbfGsPad;
#define TBF_PAD ((TbfGsPad *)&D_004DEAB0)

/* the counter of func_0030BFF0's search: an enum keeps the loop's constant-init guard and its
   recomputed access (guide §6 "Loop pragmas as plain C" (A)) */
typedef enum { TBF_I0 } TbfIdx;

/* a blink: the alpha a moves by (hi - lo) / 30 per step between lo and hi (func_0030C1B0) */
typedef struct {
    f32 t;              /* 0x00 */
    u8 a;               /* 0x04 the alpha */
    u8 hi;              /* 0x05 */
    u8 lo;              /* 0x06 */
    u8 pad7;
    int dir;            /* 0x08 1 = up */
    int hold;           /* 0x0C nonzero = stopped */
    u8 pad10[8];
} TbfBlink; /* 0x18 */

/* the file's .bss 0x5EC590-0x5EC5D8 (the map's row tu_0030C0C0; D_005EC5D8 after it is a global
   of its own): the three blinks */
typedef struct {
    TbfBlink bl[3];     /* 0x00 D_005EC590 / 0x18 D_005EC5A8 / 0x30 D_005EC5C0 */
} TbfBss;

/* a record of the shared .rodata icon table D_003983F0 (ScenePreBattle.c PbPos, tu_002BBF00.c
   TbPos): the corner u, v and the texture - 0x3F53 */
typedef struct {
    int f0;
    int f4;
    int f8;
} TbfIcon; /* 0x0C */

/* GS sprite coordinates (tu_00310490.c's macros, ScenePreBattle.c's PB_X / PB_Y / PB_SY) */
#define T315_PX(v) ((v) * 16 + 0x7000)
#define T315_PY(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T315_SY(y) ((y) * 640 / 480 * 448 / 512)

/* ---- data (extern) ---- */
extern TbfIcon D_003983F0[];        /* .rodata the shared icon table (another unit's; 6 users) */

extern TbfBss D_005EC590;           /* .bss the blinks */
extern void (*D_0036E160[])(int x, int y, int z, int a, int pri, u32 w, u32 h);
                                    /* .data the button icons' draw functions (tu_001AABA0.c) */
extern char *D_0036E180[];          /* .data the buttons' glyph strings */
extern u8 D_0039C290[4];            /* .sdata a colour (80 80 80 00) */

/* ---- functions ---- */

/* the button of action k in player pl's pad set-up (16 = none) */
//@ func_0030BFF0 0x30BFF0
static int func_0030BFF0(int pl, int k)
{
    TbfIdx i;
    for (i = 0; i < 16; i++) {
        if (k == TBF_PAD->pad[pl].key[i]) {
            break;
        }
    }
    return i;
}

/* the icon of that button (w / h are u32 as in tu_001AABA0.h; with `int` the stack argument is
   loaded first; the index in a local) */
//@ func_0030C040 0x30C040
void func_0030C040(int pl, int k, int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    int i = func_0030BFF0(pl, k);
    D_0036E160[i](x, y, z, a, pri, w, h);
}

/* its glyph string */
//@ func_0030C090 0x30C090
char *func_0030C090(int pl, int k)
{
    return D_0036E180[func_0030BFF0(pl, k)];
}

/* the blinks' resets */
//@ func_0030C0C0 0x30C0C0
void func_0030C0C0(void)
{
    D_005EC590.bl[0].a = 0x40;
    D_005EC590.bl[0].hi = 0x40;
    D_005EC590.bl[0].lo = 0;
    D_005EC590.bl[0].dir = 0;
    D_005EC590.bl[0].hold = 0;
    D_005EC590.bl[0].t = 1.0f;
}

//@ func_0030C100 0x30C100
void func_0030C100(void)
{
    TbfBlink *const o = &D_005EC590.bl[1];
    o->a = 0x40;
    o->hi = 0x40;
    o->lo = 0;
    o->dir = 0;
    o->hold = 0;
    o->t = 1.0f;
}

//@ func_0030C130 0x30C130
void func_0030C130(void)
{
    TbfBlink *const o = &D_005EC590.bl[2];
    o->a = 0x40;
    o->hi = 0x40;
    o->lo = 0;
    o->dir = 0;
    o->hold = 0;
    o->t = 1.0f;
}

//@ func_0030C160 0x30C160
void func_0030C160(TbfBlink *o)
{
    o->a = 0x80;
    o->hi = 0x80;
    o->lo = 0x80;
    o->dir = 1;
    o->hold = 0;
    o->t = 1.0f;
}

//@ func_0030C190 0x30C190
void func_0030C190(TbfBlink *o, f32 t, u8 a, u8 hi, u8 lo, int dir)
{
    o->a = a;
    o->hi = hi;
    o->lo = lo;
    o->dir = dir;
    o->hold = 0;
    o->t = t;
}

/* one step of blink o: the new alpha (types.h declares `void *o`) */
//@ func_0030C1B0 0x30C1B0
int func_0030C1B0(void *p)
{
    TbfBlink *o = p;
    u8 lo = o->lo;
    u8 hi = o->hi;
    u8 d = (f32)(hi - lo) / 30.0f;
    if (o->hold) {
        return o->a;
    }
    if (o->dir == 1) {
        int v = o->a + d;
        o->a = (hi < v) ? hi : v;
        if (o->a >= o->hi) {
            o->dir = 0;
        }
    } else {
        int v = o->a - d;
        o->a = (lo < v) ? v : lo;
        if (o->a <= o->lo) {
            o->dir = 1;
        }
    }
    return o->a;
}

/* the glyph of a character's base record */
//@ func_0030C2E0 0x30C2E0
u8 func_0030C2E0(int id)
{
    UBaseRec *r = &D_004C7850[0][func_0019A520(id)];
    return r->f06 & ~0x8000;
}

/* func_0030CD00's bar, then the icon k of the shared table D_003983F0 (texture 0x3F53 + f8, its
   corner at f0, f4; 0x20 x 0x18 at ix, iy) once plain and once additive at alpha. Matched with
   opt_dead_assignments off (the pragma sweep): plain, u and v get other registers (99.2% with
   the UV halves written the other way round) */
//@ func_0030C330 0x30C330
#pragma push
#pragma opt_dead_assignments off
void func_0030C330(int x, int y, int w, int h, int k, int ix, int iy, int pri, u8 alpha)
{
    u64 *p;
    int t;
    int v;
    int u;
    func_0030CD00(x, y, w, h, pri, alpha);
    t = D_003983F0[k].f8 + 0x3F53;
    p = func_00105980(func_00107040(D_004E3078[0], t), 0);
    p[3] = func_00107040(D_004E3078[0], t);
    v = D_003983F0[k].f4;
    u = D_003983F0[k].f0;
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(T315_PX(ix), T315_PY(T315_SY(iy)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(T315_PX(ix + 0x20), T315_PY(T315_SY(iy + 0x18)), 0xFFFE);
    func_00105A20(p, pri + 1);
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, pri + 1);
    p = func_00105980(func_00107040(D_004E3078[0], t), 0);
    p[3] = func_00107040(D_004E3078[0], t);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(T315_PX(ix), T315_PY(T315_SY(iy)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(T315_PX(ix + 0x20), T315_PY(T315_SY(iy + 0x18)), 0xFFFE);
    func_00105A20(p, pri + 1);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, pri + 1);
}
#pragma pop

/* the cursor bar (texture 0x3F5A) at alpha 0x80, then again with blink 0 in additive mode */
#define TBF_BAR(p, alpha)                                                                   \
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F5A), 0);                             \
    p[3] = func_00107040(D_004E3078[0], 0x3F5A);                                            \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);                           \
    p[5] = SCE_GS_SET_UV(0x8, 0x908);                                                       \
    p[7] = SCE_GS_SET_UV(0xFE8, 0xAE8);                                                     \
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE);                         \
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(T315_SY(h + y)), 0xFFFE);                 \
    func_00105A20(p, k);

//@ func_0030C740 0x30C740
void func_0030C740(int x, int y, int w, int h, int k, int a)
{
    u64 *p;
    u8 b;
    TBF_BAR(p, 0x80)
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, k);
    b = func_0030C1B0(&D_005EC590.bl[0]);
    TBF_BAR(p, (int)b)
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
}

/* the same bar at the given alpha */
//@ func_0030CAD0 0x30CAD0
static void func_0030CAD0(int x, int y, int w, int h, int k, u8 alpha)
{
    u64 *p;
    TBF_BAR(p, (int)alpha)
}

/* the bar at 0x80, then additive at alpha a */
//@ func_0030CD00 0x30CD00
void func_0030CD00(int x, int y, int w, int h, int k, u8 a)
{
    u64 *p;
    func_0030CAD0(x, y, w, h, k, 0x80);
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, k);
    func_0030CAD0(x, y, w, h, k, a);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
}

/* one slice of a frame: the sprite (x, y) - (x + w, y + h) in screen pixels (y, h already
   scaled), texel corners uv0 / uv1, depth 0xFFFE - z, into the packet p */
static inline void tbf_sl(u64 *p, u64 t, u64 c, u64 uv0, u64 uv1, int x, int y, int w, int h,
                          int z)
{
    p[3] = t;
    p[4] = c;
    p[5] = uv0;
    p[7] = uv1;
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(y), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(h + y), 0xFFFE - z);
}

/* the same with the colour read from col in the body (after the texture word is stored: the
   original reloads the three bytes for every slice) */
static inline void tbf_slc(u64 *p, u64 t, u8 *col, int a, u64 uv0, u64 uv1, int x, int y, int w,
                           int h, int z)
{
    p[3] = t;
    p[4] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[5] = uv0;
    p[7] = uv1;
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(y), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(h + y), 0xFFFE - z);
}

/* a frame of three slices side by side into the packets p, p + 10, p + 20: the ends 0x10 wide,
   the middle stretched (w at least 0x20, the screen height at least hmin) */
#define TBF_3H(name, tex, hmin, u0, u1, u2, u3, v0, v1)                                     \
    void name(u64 *p, int x, int y, int z, int w, int h, int a)                             \
    {                                                                                       \
        u64 t = func_00107040(D_004E3078[0], tex);                                          \
        u64 c;                                                                              \
        int mw;                                                                             \
        int sy;                                                                             \
        sy = T315_SY(y);                                                                    \
        h = T315_SY(h);                                                                     \
        if (w < 0x20) {                                                                     \
            w = 0x20;                                                                       \
        }                                                                                   \
        if (h < hmin) {                                                                     \
            h = hmin;                                                                       \
        }                                                                                   \
        mw = w - 0x20;                                                                      \
        c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);                              \
        tbf_sl(p, t, c, SCE_GS_SET_UV(u0, v0), SCE_GS_SET_UV(u1, v1), x, sy, 0x10, h, z);   \
        tbf_sl(p + 10, t, c, SCE_GS_SET_UV(u1, v0), SCE_GS_SET_UV(u2, v1), x + 0x10, sy, mw, \
               h, z);                                                                       \
        tbf_sl(p + 20, t, c, SCE_GS_SET_UV(u2, v0), SCE_GS_SET_UV(u3, v1), mw + (x + 0x10),  \
               sy, 0x10, h, z);                                                             \
    }

//@ func_0030CDE0 0x30CDE0
static TBF_3H(func_0030CDE0, 0x3F5B, 0x10, 0x8, 0x108, 0x188, 0x288, 0x788, 0x908)

/* the three-slice frame (texture 0x3F5B) at 0x80, then additive with blink 0 (no prototype:
   tu_00310490.c's callers pass seven or eight arguments - guide §6 "A call without its
   argument") */
//@ func_0030D170 0x30D170
void func_0030D170(x, y, z, w, h, a, k)
    int x, y, z, w, h, a, k;
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F5B);
    u8 b = func_0030C1B0(&D_005EC590.bl[0]);
    u64 *q;
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030CDE0(p[0], x, y, z, w, h, 0x80);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x48;
    q[3] = 0x43;
    func_00105310(q, k);
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030CDE0(p[0], x, y, z, w, h, b);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);
    q[3] = 0x43;
    func_00105310(q, k);
}

/* a window of nine slices in colour col at alpha a (texture 0x3F5D; as func_0030DCC0). The
   top-right corner is grey (0x80, 0x80, 0x80) instead of col in the original - kept */
//@ func_0030D340 0x30D340
static void func_0030D340(u64 *p, int x, int y, int z, int w, int h, u8 *col, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5D);
    int mw;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    mw = w - 0x20;
    tbf_slc(p, t, col, a, SCE_GS_SET_UV(0xA88, 0x488), SCE_GS_SET_UV(0xB88, 0x508), x, sy, 0x10, 8,
            z);
    tbf_slc(p + 10, t, col, a, SCE_GS_SET_UV(0xB88, 0x488), SCE_GS_SET_UV(0xC08, 0x508), x + 0x10,
            sy, mw, 8, z);
    tbf_sl(p + 20, t, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000),
           SCE_GS_SET_UV(0xC08, 0x488), SCE_GS_SET_UV(0xD08, 0x508), mw + (x + 0x10), sy, 0x10, 8,
           z);
    tbf_slc(p + 30, t, col, a, SCE_GS_SET_UV(0xA88, 0x508), SCE_GS_SET_UV(0xB88, 0x588), x, sy + 8,
            0x10, h - 0x10, z);
    tbf_slc(p + 40, t, col, a, SCE_GS_SET_UV(0xB88, 0x508), SCE_GS_SET_UV(0xC08, 0x588), x + 0x10,
            sy + 8, mw, h - 0x10, z);
    tbf_slc(p + 50, t, col, a, SCE_GS_SET_UV(0xC08, 0x508), SCE_GS_SET_UV(0xD08, 0x588),
            mw + (x + 0x10), sy + 8, 0x10, h - 0x10, z);
    tbf_slc(p + 60, t, col, a, SCE_GS_SET_UV(0xA88, 0x588), SCE_GS_SET_UV(0xB88, 0x608), x,
            sy + h - 8, 0x10, 8, z);
    tbf_slc(p + 70, t, col, a, SCE_GS_SET_UV(0xB88, 0x588), SCE_GS_SET_UV(0xC08, 0x608), x + 0x10,
            sy + h - 8, mw, 8, z);
    tbf_slc(p + 80, t, col, a, SCE_GS_SET_UV(0xC08, 0x588), SCE_GS_SET_UV(0xD08, 0x608),
            mw + (x + 0x10), sy + h - 8, 0x10, 8, z);
}

/* the window of nine slices (texture 0x3F5D, colour D_0039C290) */
//@ func_0030DBC0 0x30DBC0
void func_0030DBC0(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[9];
    u64 t = func_00107040(D_004E3078[0], 0x3F5D);
    int i;
    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030D340(p[0], x, y, z, w, h, D_0039C290, a);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], k);
    }
}

/* a window of nine slices (texture 0x3F5F): corners 0x10 x 8, the edges and the middle stretched
   (w at least 0x20, the screen height at least 0x10) */
//@ func_0030DCC0 0x30DCC0
static void func_0030DCC0(u64 *p, int x, int y, int z, int w, int h, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5F);
    u64 c;
    int mw;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    mw = w - 0x20;
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    tbf_sl(p, t, c, SCE_GS_SET_UV(0xD08, 0x488), SCE_GS_SET_UV(0xE08, 0x508), x, sy, 0x10, 8, z);
    tbf_sl(p + 10, t, c, SCE_GS_SET_UV(0xE08, 0x488), SCE_GS_SET_UV(0xE88, 0x508), x + 0x10, sy, mw,
           8, z);
    tbf_sl(p + 20, t, c, SCE_GS_SET_UV(0xE88, 0x488), SCE_GS_SET_UV(0xF88, 0x508), mw + (x + 0x10),
           sy, 0x10, 8, z);
    tbf_sl(p + 30, t, c, SCE_GS_SET_UV(0xD08, 0x508), SCE_GS_SET_UV(0xE08, 0x588), x, sy + 8, 0x10,
           h - 0x10, z);
    tbf_sl(p + 40, t, c, SCE_GS_SET_UV(0xE08, 0x508), SCE_GS_SET_UV(0xE88, 0x588), x + 0x10, sy + 8,
           mw, h - 0x10, z);
    tbf_sl(p + 50, t, c, SCE_GS_SET_UV(0xE88, 0x508), SCE_GS_SET_UV(0xF88, 0x588), mw + (x + 0x10),
           sy + 8, 0x10, h - 0x10, z);
    tbf_sl(p + 60, t, c, SCE_GS_SET_UV(0xD08, 0x588), SCE_GS_SET_UV(0xE08, 0x608), x, sy + h - 8,
           0x10, 8, z);
    tbf_sl(p + 70, t, c, SCE_GS_SET_UV(0xE08, 0x588), SCE_GS_SET_UV(0xE88, 0x608), x + 0x10,
           sy + h - 8, mw, 8, z);
    tbf_sl(p + 80, t, c, SCE_GS_SET_UV(0xE88, 0x588), SCE_GS_SET_UV(0xF88, 0x608), mw + (x + 0x10),
           sy + h - 8, 0x10, 8, z);
}

/* the nine-slice frame (texture 0x3F5F) at alpha a, then additive with blink 1 */
//@ func_0030E3D0 0x30E3D0
void func_0030E3D0(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[9];
    u64 t = func_00107040(D_004E3078[0], 0x3F5F);
    u8 b = func_0030C1B0(&D_005EC590.bl[1]);
    u64 *q;
    int i;
    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030DCC0(p[0], x, y, z, w, h, a);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x48;
    q[3] = 0x43;
    func_00105310(q, k);
    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030DCC0(p[0], x, y, z, w, h, b);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);
    q[3] = 0x43;
    func_00105310(q, k);
}

/* a window of three slices side by side in colour col at alpha a (texture 0x3F5C; the screen
   height at least 0x18) */
//@ func_0030E5A0 0x30E5A0
static void func_0030E5A0(u64 *p, int x, int y, int z, int w, int h, u8 *col, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5C);
    int mw;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x18) {
        h = 0x18;
    }
    mw = w - 0x20;
    tbf_slc(p, t, col, a, SCE_GS_SET_UV(0x808, 0x488), SCE_GS_SET_UV(0x908, 0x5F8), x, sy, 0x10,
            h, z);
    tbf_slc(p + 10, t, col, a, SCE_GS_SET_UV(0x908, 0x488), SCE_GS_SET_UV(0x988, 0x5F8), x + 0x10,
            sy, mw, h, z);
    tbf_slc(p + 20, t, col, a, SCE_GS_SET_UV(0x988, 0x488), SCE_GS_SET_UV(0xA88, 0x5F8),
            mw + (x + 0x10), sy, 0x10, h, z);
}

/* the three-slice window (texture 0x3F5C, colour D_0039C290) */
//@ func_0030E9A0 0x30E9A0
void func_0030E9A0(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F5C);
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030E5A0(p[0], x, y, z, w, h, D_0039C290, a);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
}

//@ func_0030EAA0 0x30EAA0
static TBF_3H(func_0030EAA0, 0x3F5E, 0x18, 0x808, 0x908, 0x988, 0xA88, 0x608, 0x778)

/* the three-slice frame (texture 0x3F5E) at alpha a, then additive with blink 1 (the original
   asks for the alpha packet twice and fills the second) */
//@ func_0030EE30 0x30EE30
void func_0030EE30(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F5E);
    u8 b = func_0030C1B0(&D_005EC590.bl[1]);
    u64 *q;
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030EAA0(p[0], x, y, z, w, h, a);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x48;
    q[3] = 0x43;
    func_00105310(q, k);
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030EAA0(p[0], x, y, z, w, h, b);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
    func_001051D0();
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);
    q[3] = 0x43;
    func_00105310(q, k);
}

/* one gouraud quad (four vertices: top-left, top-right, bottom-left, bottom-right; colour col,
   alpha a at the top, b at the bottom; the edges in screen pixels) into the packet p */
static inline void tbf_g4(u64 *p, u64 t, u8 *col, int a, int b, int u0, int u1, int v0, int v1,
                          int x0, int y0, int x1, int y1, int z)
{
    p[3] = t;
    p[4] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], b, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], b, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u0, v0);
    p[8] = SCE_GS_SET_UV(u1, v0);
    p[11] = SCE_GS_SET_UV(u0, v1);
    p[14] = SCE_GS_SET_UV(u1, v1);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x0), T315_PY(y0), 0xFFFE - z);
    p[9] = SCE_GS_SET_XYZ(T315_PX(x1), T315_PY(y0), 0xFFFE - z);
    p[12] = SCE_GS_SET_XYZ(T315_PX(x0), T315_PY(y1), 0xFFFE - z);
    p[15] = SCE_GS_SET_XYZ(T315_PX(x1), T315_PY(y1), 0xFFFE - z);
}

/* func_0030E5A0's window as three gouraud quads (alpha a at the top, b at the bottom) into the
   packets p, p + 16, p + 32 */
//@ func_0030F010 0x30F010
static void func_0030F010(u64 *p, int x, int y, int z, int w, int h, u8 *col, int a, int b)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5C);
    int mw;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x18) {
        h = 0x18;
    }
    mw = w - 0x20;
    tbf_g4(p, t, col, a, b, 0x808, 0x908, 0x488, 0x5F8, x, sy, x + 0x10, h + sy, z);
    tbf_g4(p + 16, t, col, a, b, 0x908, 0x988, 0x488, 0x5F8, x + 0x10, sy, mw + (x + 0x10), h + sy,
           z);
    tbf_g4(p + 32, t, col, a, b, 0x988, 0xA88, 0x488, 0x5F8, mw + (x + 0x10), sy, x + 0x20 + mw,
           h + sy, z);
}

/* the gradient window of func_0030F010 (texture 0x3F5C, colour col; packets of func_00105C70) */
//@ func_0030F700 0x30F700
void func_0030F700(int x, int y, int z, int w, int h, void *col, int a, int b, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F5C);
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105C70(t, 0);
    }
    func_0030F010(p[0], x, y, z, w, h, col, a, b);
    for (i = 0; i < 3; i++) {
        func_00105D10(p[i], k);
    }
}

/* a bar (texture 0x3F77) at alpha a, then additive with blink 2 (y and h scaled in place: with
   locals for them the parameters' registers rotate) */
//@ func_0030F810 0x30F810
void func_0030F810(int x, int y, int z, int w, int h, int a, int k)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F77);
    u8 b = func_0030C1B0(&D_005EC590.bl[2]);
    u64 *p;
    p = func_00105980(t, 0);
    y = T315_SY(y);
    h = T315_SY(h);
    tbf_sl(p, t, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000), SCE_GS_SET_UV(0x1088, 0x788),
           SCE_GS_SET_UV(0x1578, 0x878), x, y, w, h, z);
    func_00105A20(p, k);
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, k);
    p = func_00105980(t, 0);
    tbf_sl(p, t, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, b, 0x3F800000), SCE_GS_SET_UV(0x1088, 0x788),
           SCE_GS_SET_UV(0x1578, 0x878), x, y, w, h, z);
    func_00105A20(p, k);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
}

/* a frame of three slices stacked vertically into p, p + 10, p + 20: the ends 0x10 high, the
   middle stretched (w at least 0, the screen height at least 0x1A). The first slice is given the
   whole height h instead of 0x10 in the original - kept */
//@ func_0030FB80 0x30FB80
static void func_0030FB80(u64 *p, int x, int y, int z, int w, int h, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F62);
    u64 c;
    int mh;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0) {
        w = 0;
    }
    if (h < 0x1A) {
        h = 0x1A;
    }
    mh = h - 0x20;
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    tbf_sl(p, t, c, SCE_GS_SET_UV(0x1008, 0x908), SCE_GS_SET_UV(0x1088, 0xA08), x, sy, w, h, z);
    tbf_sl(p + 10, t, c, SCE_GS_SET_UV(0x1008, 0xA08), SCE_GS_SET_UV(0x1088, 0xA88), x,
           sy + 0x10, w, mh, z);
    tbf_sl(p + 20, t, c, SCE_GS_SET_UV(0x1008, 0xA88), SCE_GS_SET_UV(0x1088, 0xB88), x,
           mh + (sy + 0x10), w, 0x10, z);
}

/* the vertical frame (texture 0x3F62) */
//@ func_0030FF00 0x30FF00
void func_0030FF00(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F62);
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030FB80(p[0], x, y, z, w, h, a);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
}

//@ func_00310000 0x310000
static TBF_3H(func_00310000, 0x3F62, 0x4, 0x1008, 0x1108, 0x1188, 0x1288, 0x1548, 0x15C8)

/* the horizontal frame (texture 0x3F62) */
//@ func_00310390 0x310390
void func_00310390(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F62);
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_00310000(p[0], x, y, z, w, h, a);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
}
