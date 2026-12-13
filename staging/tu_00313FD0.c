/* tu_00313FD0: staging file (batch 202), written from scratch. The file map's row
   0x313FD0-0x314CC0 (10 functions); .rodata 0x3985F0-0x398650 (map: the glyph table
   D_003985F0 of func_00313FD0). Boundary: docs/notes/batch202.md, "Unit boundary".

   The sprite digits of the post-battle / pre-battle pages (tu_002C2160.c, ScenePreBattle.c call
   them): a symbol glyph (func_00313FD0 / 0x3142B0) and a digit glyph (func_00314080, the glyph
   UVs by tu_001A7980's func_001A7AA0) of the common texture pack D_004E3070, a number drawn
   left- or right-aligned digit by digit (func_00314660 / 0x314810, the digits by double
   arithmetic: pow), a number with leading zeros (func_00314500), the time mm'ss"cc
   (func_00314A80, the sprite twin of tu_00314CC0's func_00314CC0) and the number roll-up of
   tu_002C2160.c (func_003149C0 / 0x3149E0 / 0x314A70). All data is extern. */

#include "common.h"
#include "types.h"          /* func_00105980, func_00105A20, func_00107040 */
#include "macros.h"         /* SPR, SCE_GS_SET_RGBAQ / UV / XYZ */
#include "SeManager.h"      /* func_00244890 */

/* ---- types ---- */

/* the number roll-up (tu_002C2160.c's T2C2Cnt, 0x70; only the four words are used here):
   value f0 -> f4 in steps of fC, f8 counts the steps */
typedef struct {
    int f0;         /* 0x00 */
    int f4;         /* 0x04 */
    int f8;         /* 0x08 */
    int fC;         /* 0x0C */
} T313Cnt;

/* the symbol glyphs at .rodata 0x3985F0 (six of 16 bytes: texel corner u, v and size w, h) */
typedef struct {
    int u;          /* 0x0 */
    int v;          /* 0x4 */
    int w;          /* 0x8 */
    int h;          /* 0xC */
} T313Glyph;

/* GS sprite coordinates (tu_00315390.c's T315_PX / PY / SY) */
#define T313_PX(v) ((v) * 16 + 0x7000)
#define T313_PY(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T313_SY(y) ((y) * 640 / 480 * 448 / 512)

/* ---- data (all extern) ---- */

extern const T313Glyph D_003985F0[]; /* .rodata the six symbol glyphs (the row's only item);
                                       const: func_00313FD0 loads v before u only so (guide §6
                                       "A .rodata table declared const") */
extern int D_00398318[];            /* .rodata texture ids (+ 0x3EE3) of the glyph sets; in the map's
                                       tu_00300360 .rodata row, right before tu_00315390's tables
                                       D_00398320.. (docs/notes/batch202.md "Unit boundary") */
extern u64 D_004E3070[];            /* .bss texture pack handle (cmnparts.c CpTex.h[0]) */

/* ---- functions of other units ---- */

void func_001A7AA0(int d, u64 *p);  /* tu_001A7980 (asm): the texel corners of digit d */
int func_001A7980(int v);           /* tu_001A7980 (asm): number of digits (tu_002C2160.c) */
double func_00137068(double x, double y);  /* gcclib_00137068: pow */

/* ---- this file ---- */

/* the texel corners of symbol glyph k into GS packet p (p[5] / p[7]; the four values as
   locals, v read first, `w + u` / `h + v`: tu_00315390.c's func_0031D430 reads v first too) */
//@ func_00313FD0 0x313FD0
static void func_00313FD0(int k, u64 *p)
{
    int u;
    int v;
    int w;
    int h;
    v = D_003985F0[k].v;
    u = D_003985F0[k].u;
    w = D_003985F0[k].w;
    h = D_003985F0[k].h;
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((w + u) << 4 | 8, (h + v) << 4 | 8);
}

/* digit d of glyph set j at x, y, size w x h, depth z, alpha a; `h = T313_SY(h)` then
   `h + sy` gives the far corner's `addu` its operand order (func_00315AF0 converts h so too) */
//@ func_00314080 0x314080
static void func_00314080(int d, int j, int x, int y, int z, int w, int h, int a, int b)
{
    u64 *p;
    int sy;
    p = func_00105980(func_00107040(D_004E3070[0], D_00398318[j] + 0x3EE3), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    func_001A7AA0(d, p);
    sy = T313_SY(y);
    p[6] = SCE_GS_SET_XYZ(T313_PX(x), T313_PY(sy), 0xFFFE - z);
    h = T313_SY(h);
    p[8] = SCE_GS_SET_XYZ(T313_PX(w + x), T313_PY(h + sy), 0xFFFE - z);
    func_00105A20(p, b);
}

/* symbol glyph k of glyph set j at x, y, size w x h, depth z, alpha a (tu_002C2160.c) */
//@ func_003142B0 0x3142B0
void func_003142B0(int k, int j, int x, int y, int z, int w, int h, int a, int b)
{
    u64 *p;
    int t;
    int sy;
    t = D_00398318[j] + 0x3EE3;
    p = func_00105980(func_00107040(D_004E3070[0], t), 0);
    p[3] = func_00107040(D_004E3070[0], t);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    func_00313FD0(k, p);
    sy = T313_SY(y);
    p[6] = SCE_GS_SET_XYZ(T313_PX(x), T313_PY(sy), 0xFFFE - z);
    h = T313_SY(h);
    p[8] = SCE_GS_SET_XYZ(T313_PX(w + x), T313_PY(h + sy), 0xFFFE - z);
    func_00105A20(p, b);
}

void func_00314660(int v, int j, int x, int y, int z, int w, int h, int a, int b);

/* the number n with leading zeros to len digits (sprite twin of tu_00314CC0's func_00314F00) */
//@ func_00314500 0x314500
static void func_00314500(int x, int y, int j, int b, int n, int len, int w)
{
    int d;
    int v;
    int i;
    int z;
    d = 1;
    for (v = n / 10; (f32)v >= 1.0f; v /= 10) {
        d++;
    }
    z = len - d;
    for (i = 0; i < z; i++) {
        func_00314080(0, j, x + i * w, y, 0, w, w, 0x80, b);
    }
    func_00314660(n, j, x + w * i, y, 0, w, w, 0x80, b);
}

/* 10 to the e */
static inline int t313_pow10(int e)
{
    int r = 1;
    for (; e > 0; e--) {
        r *= 10;
    }
    return r;
}

/* the number v from x to the right, digit by digit (tu_002C2160.c) */
//@ func_00314660 0x314660
void func_00314660(int v, int j, int x, int y, int z, int w, int h, int a, int b)
{
    int n;
    int i;
    n = func_001A7980(v);
    for (i = n; i > 0; i--) {
        func_00314080(v / func_00137068(10.0, i - 1), j, x + w * (n - i), y, z, w, h, a, b);
        v %= t313_pow10(i - 1);
    }
}

/* the number v ending at x, digit by digit (tu_002C2160.c) */
//@ func_00314810 0x314810
void func_00314810(int v, int j, int x, int y, int z, int w, int h, int a, int b)
{
    int n;
    n = func_001A7980(v);
    for (; n > 0; n--) {
        func_00314080(v / func_00137068(10.0, n - 1), j, x - w * n, y, z, w, h, a, b);
        v %= t313_pow10(n - 1);
    }
}

/* start a roll-up from a to b in steps of n (tu_002C2160.c) */
//@ func_003149C0 0x3149C0
void func_003149C0(T313Cnt *c, int a, int b, int n)
{
    c->f0 = a;
    c->f4 = b;
    c->f8 = 0;
    c->fC = n;
}

/* one step of the roll-up: 0 when it has reached f4 (and sets it), else 1, with a tick every
   second step */
//@ func_003149E0 0x3149E0
int func_003149E0(T313Cnt *c)
{
    if (c->f0 >= c->f4) {
        c->f0 = c->f4;
        return 0;
    }
    c->f0 += c->fC;
    c->f8++;
    if (c->f8 % 2 == 0) {
        func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    return 1;
}

/* end the roll-up at once */
//@ func_00314A70 0x314A70
void func_00314A70(T313Cnt *c)
{
    c->f0 = c->f4;
}

/* frames (60 a second) to 1/1000 s, s, min (tu_00314CC0's t315_time) */
static inline void t313_time(f32 t, int *ms, int *sec, int *min)
{
    if (ms != NULL) {
        *ms = (int)t % 60 * 1000 / 60;
    }
    if (sec != NULL) {
        *sec = (int)t / 60 % 60;
    }
    if (min != NULL) {
        *min = (int)t / 60 / 60;
    }
}

/* the time t (frames) as mm'ss"cc in sprite digits of glyph set j, digit size w
   (ScenePreBattle.c, tu_002C2160.c) */
//@ func_00314A80 0x314A80
void func_00314A80(int x, int y, int w, int b, int j, f32 t)
{
    int min;
    int sec;
    int ms;
    t313_time(t, &ms, &sec, &min);
    func_00314500(x, y, j, b, min, 2, w);
    func_003142B0(4, 0, x + w * 2, y, 0, w, w, 0x80, b);
    func_00314500(x + w * 3, y, j, b, sec, 2, w);
    func_003142B0(5, 0, x + w * 5, y, 0, w, w, 0x80, b);
    func_00314500(x + w * 6, y, j, b, ms / 10, 2, w);
}
