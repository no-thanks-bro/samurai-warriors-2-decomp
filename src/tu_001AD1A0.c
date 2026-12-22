/* tu_001AD1A0: written from scratch in staging (batch 214), a C unit since batch 215. The file
   map's rows tu_001AD1A0 (0x1AD1A0-0x1AD7E0, 3 functions), tu_001AD7E0 (0x1AD7E0-0x1ADFD0, 4)
   and tu_001ADFD0 (0x1ADFD0-0x1AE940, 3), between tu_001AABA0.c and cmnparts.c, joined as one
   unit 0x1AD1A0-0x1AE940 in batch 215 (boundary: docs/notes/batch214.md, "Unit boundary -
   tu_001AD1A0"). All in C (func_001ADFD0 last, batch 313).

   Three common UI parts drawn as GS sprites from the common texture pack D_004E3070 (cmnparts.c
   CpTex.h[0]), each as a packet filler, a wrapper that allocates the packets and draws them,
   and the entry other units call (the shape of tu_001AABA0.c's button icons):
   - the message window (func_001AD6D0, 15 callers in 12 units): a dark band behind a
     one-line text, sized from the text's width, drawn with font.c's func_00146630;
   - the bar (func_001ADFA0 / func_001ADF40): a frame of three sprites plus two fill bars
     (a second value behind the value), colours from the side colour table D_00377CD0;
   - the three-part bar (func_001AE8F0): the same frame plus three fills, the last one drawn
     additively.

   Data: none of its own. D_004E3070 is cmnparts.c's .bss, D_00377CD0 a shared .rodata table
   (tu_001FEBA0.c, tu_00250FD0.c), D_0047C0C0 / C4 font.c's .bss (font.h). */

#include "common.h"
#include "types.h"          /* func_00107040, func_00105980 / A20 / C70 / D10, func_001051D0,
                               func_00105310, func_001ADFA0, func_001AD6D0 */
#include "macros.h"         /* MIN / MAX, SCE_GS_SET_RGBAQ / UV / XYZ */
#include "font.h"           /* D_0047C0C0 / C4, func_001471D0, func_00146630 */

extern u64 D_004E3070[];            /* .bss texture pack handle (cmnparts.c CpTex.h[0]) */
extern u8 D_00377CD0[][4];          /* .rodata: the side colours (tu_001FEBA0.c, tu_00250FD0.c) */

/* screen y (640 x 480 units) -> GS y as tu_001AABA0.c's T1AA_Y */
#define T1AD_Y(y) ((y) * 640 / 480 * 448 / 512)
/* GS window coordinates of x / of a scaled y (the SPR word 0x154 is the field divisor) */
#define T1AD_GX(x) (((x) << 4) + 0x7000)
#define T1AD_GY(y) (((y) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000)
/* texel centre (u, v) */
#define T1AD_UV(u, v) SCE_GS_SET_UV(((u) << 4) | 8, ((v) << 4) | 8)

/* ---- the message window ---- */

/* the window's packet: a band from x + 0xD8 to x + w (w kept in 0xF0..0x200) at alpha a, and
   in front of it a fade from x (alpha 0) to x + 0xD8 (alpha a), y .. y + h */
//@ func_001AD1A0 0x1ad1a0
static void func_001AD1A0(u64 *p, int x, int y, int z, int a, int w, int h)
{
    int r = MIN(0x200, MAX(w, 0xF0));
    u64 c;

    p[3] = func_00107040(D_004E3070[0], 0x3EFD);
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[4] = c;
    p[7] = c;
    p[10] = c;
    p[13] = c;
    p[5] = T1AD_UV(120, 164);
    p[8] = T1AD_UV(124, 164);
    p[11] = T1AD_UV(120, 184);
    p[14] = T1AD_UV(124, 184);
    p[6] = SCE_GS_SET_XYZ(T1AD_GX(x + 0xD8), T1AD_GY(T1AD_Y(y)), 0xFFFE - z);
    p[9] = SCE_GS_SET_XYZ(T1AD_GX(x + r), T1AD_GY(T1AD_Y(y)), 0xFFFE - z);
    p[12] = SCE_GS_SET_XYZ(T1AD_GX(x + 0xD8), T1AD_GY(T1AD_Y(h) + T1AD_Y(y)), 0xFFFE - z);
    p[15] = SCE_GS_SET_XYZ(T1AD_GX(x + r), T1AD_GY(T1AD_Y(h) + T1AD_Y(y)), 0xFFFE - z);
    p[19] = func_00107040(D_004E3070[0], 0x3EFD);
    p[20] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
    p[23] = c;
    p[26] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
    p[29] = c;
    p[21] = T1AD_UV(120, 164);
    p[24] = T1AD_UV(124, 164);
    p[27] = T1AD_UV(120, 184);
    p[30] = T1AD_UV(124, 184);
    p[22] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(T1AD_Y(y)), 0xFFFE - z);
    p[25] = SCE_GS_SET_XYZ(T1AD_GX(x + 0xD8), T1AD_GY(T1AD_Y(y)), 0xFFFE - z);
    p[28] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(T1AD_Y(h) + T1AD_Y(y)), 0xFFFE - z);
    p[31] = SCE_GS_SET_XYZ(T1AD_GX(x + 0xD8), T1AD_GY(T1AD_Y(h) + T1AD_Y(y)), 0xFFFE - z);
}

/* the window: two packets, the filler writes both (p[0] + 0x10 is the second); an array (or q
   declared before p) gives the original's colours, two plain locals p, q 76.7% */
//@ func_001AD5E0 0x1ad5e0
static void func_001AD5E0(int x, int y, int z, int a, int pri, int w, int h)
{
    u64 *p[2];
    p[0] = func_00105C70(func_00107040(D_004E3070[0], 0x3EFD), 0);
    p[1] = func_00105C70(func_00107040(D_004E3070[0], 0x3EFD), 0);
    func_001AD1A0(p[0], x, y, z, a, w, h);
    func_00105D10(p[0], pri);
    func_00105D10(p[1], pri);
}

/* the message window of text s at the bottom of the screen: alpha a, GS argument pri */
//@ func_001AD6D0 0x1ad6d0
void func_001AD6D0(char *s, int a, int pri)
{
    f32 ch;             /* declared before cw: the original's colours */
    f32 cw;
    int w;
    cw = D_0047C0C0[0];
    ch = D_0047C0C4[0];
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    w = func_001471D0(s, NULL, NULL);
    func_001AD5E0(0x200 - MIN(w + 0xF0, 0x200), 0x15C, 0, a, pri, MIN(w + 0xF0, 0x200), 0x14);
    func_00146630(s, 0x2D8 - (w + 0xF0), 0x15E, pri, NULL);
    D_0047C0C0[0] = cw;
    D_0047C0C4[0] = ch;
}

/* ---- the bar ---- */

/* the bar's five packets (p[10 * k], consecutive from one wrapper): the frame's left end, middle
   (w long) and right end in the grey of texture 0x3F23 at alpha c1[3], then the bar of v2 in
   colour c2 and in front of it the bar of v in colour c1 (texture 0x3EF7); s scales the height.
   The heights fh / fb are assigned again (same value) before their second use and the length l
   is a local used as `l + x`: with one definition each MWCC folds them, the products land in
   f0 instead of f1 and the add takes its operands the other way round (batch 214, 10 runs) */
//@ func_001AD7E0 0x1ad7e0
static void func_001AD7E0(u64 *p, int x, int y, int z, u8 *c1, u8 *c2, int w, f32 v, f32 v2,
                          f32 s)
{
    int ty = T1AD_Y(y);
    f32 fh;
    f32 fb;
    int l;

    p[3] = func_00107040(D_004E3070[0], 0x3F23);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, c1[3], 0x3F800000);
    p[5] = T1AD_UV(168, 176);
    p[7] = T1AD_UV(176, 192);
    p[6] = SCE_GS_SET_XYZ(T1AD_GX(x - 7), T1AD_GY(ty), 0xFFFE - z);
    fh = 16.0f * s;
    p[8] = SCE_GS_SET_XYZ(T1AD_GX(x + 1), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[13] = func_00107040(D_004E3070[0], 0x3F23);
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, c1[3], 0x3F800000);
    p[15] = T1AD_UV(176, 176);
    p[17] = T1AD_UV(183, 192);
    p[16] = SCE_GS_SET_XYZ(T1AD_GX(x + 1), T1AD_GY(ty), 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(T1AD_GX(w + (x + 1)), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[23] = func_00107040(D_004E3070[0], 0x3F23);
    p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, c1[3], 0x3F800000);
    p[25] = T1AD_UV(184, 176);
    p[27] = T1AD_UV(192, 192);
    p[26] = SCE_GS_SET_XYZ(T1AD_GX(w + (x + 1)), T1AD_GY(ty), 0xFFFE - z);
    fh = 16.0f * s;
    p[28] = SCE_GS_SET_XYZ(T1AD_GX(x + 9 + w), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[33] = func_00107040(D_004E3070[0], 0x3EF7);
    p[34] = SCE_GS_SET_RGBAQ(c2[0], c2[1], c2[2], c2[3], 0x3F800000);
    p[35] = T1AD_UV(120, 148);
    p[37] = T1AD_UV(127, 156);
    p[36] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(ty), 0xFFFE - z);
    fb = 8.0f * s;
    l = (f32)w * v2;
    p[38] = SCE_GS_SET_XYZ(T1AD_GX(l + x), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);

    p[43] = func_00107040(D_004E3070[0], 0x3EF7);
    p[44] = SCE_GS_SET_RGBAQ(c1[0], c1[1], c1[2], c1[3], 0x3F800000);
    p[45] = T1AD_UV(120, 148);
    p[47] = T1AD_UV(127, 156);
    p[46] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(ty), 0xFFFE - z);
    fb = 8.0f * s;
    l = (f32)w * v;
    p[48] = SCE_GS_SET_XYZ(T1AD_GX(l + x), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);
}

//@ func_001ADE10 0x1ade10
static void func_001ADE10(int x, int y, int z, u8 *c1, u8 *c2, int w, int pri, f32 v, f32 v2,
                          f32 s)
{
    u64 *p[5];
    int i;

    for (i = 0; i < 5; i++) {
        p[i] = func_00105980(func_00107040(D_004E3070[0], 0x3EFC), 0);
    }
    func_001AD7E0(p[0], x, y, z, c1, c2, w, v, v2, s);
    for (i = 0; i < 5; i++) {
        func_00105A20(p[i], pri);
    }
}

/* the bar of value v of w in colour c (ScenePreBattle.c) */
//@ func_001ADF40 0x1adf40
void func_001ADF40(int x, int y, int z, int c, int w, int v, int pri, f32 s)
{
    func_001ADE10(x, y, z, D_00377CD0[c], D_00377CD0[c], w, pri, (f32)v / (f32)w, 0.0f, s);
}

/* the bar of fraction v in colour c0, fraction v2 behind it in colour c1 */
//@ func_001ADFA0 0x1adfa0
void func_001ADFA0(int x, int y, int z, int c0, int c1, int w, int pri, f32 v, f32 v2, f32 s)
{
    func_001ADE10(x, y, z, D_00377CD0[c0], D_00377CD0[c1], w, pri, v, v2, s);
}

/* ---- the three-part bar ---- */

/* the three-part bar's six packets: the frame as func_001AD7E0's (alpha ca[3]), then the bar of
   va in colour ca, the bar of vb in cb's colour at alpha ab after it, and the bar of vc in cc's
   colour at alpha ac from x (the wrapper draws the last one additively); pri is not used */
static void func_001ADFD0(u64 *p, int x, int y, int z, u8 *ca, u8 *cb, u8 *cc, int w, int pri, u8 ab,
                   u8 ac, f32 va, f32 vb, f32 vc, f32 s);
/* the XYZ word of the point (x, y), y in GS lines; the const x keeps the word from being shared with an equal one */
static inline u64 t1ad_xyz(const int x, int y, int z) {
    return SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(y), 0xFFFE - z);
}

/* The three-part bar's six packets: the frame as func_001AD7E0's (alpha ca[3]), then the bars of
   va, vb and vc */
//@ func_001ADFD0 0x1adfd0
static void func_001ADFD0(u64 *p, int x, int y, int z, u8 *ca, u8 *cb, u8 *cc, int w, int pri, u8 ab,
                   u8 ac, f32 va, f32 vb, f32 vc, f32 s)
{
    int ty = T1AD_Y(y);
    f32 fh;
    f32 fb;
    int l;
    int m;

    p[3] = func_00107040(D_004E3070[0], 0x3F23);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[5] = T1AD_UV(168, 176);
    p[7] = T1AD_UV(176, 192);
    p[6] = SCE_GS_SET_XYZ(T1AD_GX(x - 7), T1AD_GY(ty), 0xFFFE - z);
    fh = 16.0f * s;
    p[8] = SCE_GS_SET_XYZ(T1AD_GX(x + 1), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[13] = func_00107040(D_004E3070[0], 0x3F23);
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[15] = T1AD_UV(176, 176);
    p[17] = T1AD_UV(183, 192);
    p[16] = SCE_GS_SET_XYZ(T1AD_GX(x + 1), T1AD_GY(ty), 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(T1AD_GX(w + (x + 1)), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[23] = func_00107040(D_004E3070[0], 0x3F23);
    p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[25] = T1AD_UV(184, 176);
    p[27] = T1AD_UV(192, 192);
    p[26] = SCE_GS_SET_XYZ(T1AD_GX(w + (x + 1)), T1AD_GY(ty), 0xFFFE - z);
    fh = 16.0f * s;
    p[28] = SCE_GS_SET_XYZ(T1AD_GX(x + 9 + w), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    l = (f32)w * va;
    p[33] = func_00107040(D_004E3070[0], 0x3EF7);
    p[34] = SCE_GS_SET_RGBAQ(ca[0], ca[1], ca[2], ca[3], 0x3F800000);
    p[35] = T1AD_UV(120, 148);
    p[37] = T1AD_UV(127, 156);
    p[36] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(ty), 0xFFFE - z);
    fb = 8.0f * s;
    l += x;
    p[38] = SCE_GS_SET_XYZ(T1AD_GX(l), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);

    p[43] = func_00107040(D_004E3070[0], 0x3EF7);
    p[44] = SCE_GS_SET_RGBAQ(cb[0], cb[1], cb[2], ab, 0x3F800000);
    p[45] = T1AD_UV(120, 148);
    p[47] = T1AD_UV(127, 156);
    p[46] = t1ad_xyz(l, ty, z);
    fb = 8.0f * s;
    m = (f32)w * vb;
    p[48] = SCE_GS_SET_XYZ(T1AD_GX(m + l), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);

    p[53] = func_00107040(D_004E3070[0], 0x3EF7);
    p[54] = SCE_GS_SET_RGBAQ(cc[0], cc[1], cc[2], ac, 0x3F800000);
    p[55] = T1AD_UV(120, 148);
    p[57] = T1AD_UV(127, 156);
    p[56] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(ty), 0xFFFE - z);

    m = (f32)w * vc;
    p[58] = SCE_GS_SET_XYZ(T1AD_GX(m + x), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);
}

//@ func_001AE730 0x1ae730
static void func_001AE730(int x, int y, int z, u8 *ca, u8 *cb, u8 *cc, int w, u8 ab, u8 ac,
                          int pri, f32 va, f32 vb, f32 vc, f32 s)
{
    u64 *p[6];
    u64 *q;
    int i;

    for (i = 0; i < 6; i++) {
        p[i] = func_00105980(func_00107040(D_004E3070[0], 0x3EFC), 0);
    }
    func_001ADFD0(p[0], x, y, z, ca, cb, cc, w, pri, ab, ac, va, vb, vc, s);
    for (i = 0; i < 5; i++) {
        func_00105A20(p[i], pri);
    }
    q = func_001051D0();
    q[2] = 0x48;    /* ALPHA (0, 2, 0, 1, 0): additive */
    q[3] = 0x43;    /* ALPHA_2 */
    func_00105310(q, pri);
    func_00105A20(p[5], pri);
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);   /* ALPHA (0, 1, 0, 1, 0x80): blend */
    q[3] = 0x43;
    func_00105310(q, pri);
}

/* the three-part bar (tu_002C2160's func_002C44C0 / func_002C4840) */
//@ func_001AE8F0 0x1ae8f0
void func_001AE8F0(int x, int y, int z, int a, int b, int c, int w, int pri, u8 ab, u8 ac,
                   f32 va, f32 vb, f32 vc, f32 s)
{
    func_001AE730(x, y, z, D_00377CD0[a], D_00377CD0[b], D_00377CD0[c], w, ab, ac, pri, va, vb,
                  vc, s);
}
