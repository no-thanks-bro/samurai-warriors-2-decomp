/* tu_001AABA0 (0x1AABA0-0x1AD1A0, 26 functions): written from scratch in batch 183
   (staging), promoted in batch 184. The file map's old rows tu_001AABA0 (0x1AABA0-0x1ACA90,
   22 functions), tu_001ACA90 (0x1ACA90-0x1ACD60, 2) and tu_001ACD60 (0x1ACD60-0x1AD1A0, 2)
   are one family and one file (joined in batch 184); boundary: docs/notes/batch183.md,
   "Unit boundary - tu_001AABA0".

   The button icons of the font's message text (font.c func_001463B0 picks one by the
   control code): each draws one sprite of the common texture pack D_004E3070 (cmnparts.c
   CpTex.h[0]) - texture id, texel rectangle, position x / y (y scaled 640/480 * 448/512 and
   divided by the SPR 0x154 word, as cmnparts.c func_001B0E20), depth z, alpha a, size
   w x h, GS argument pri. Twelve pairs of a packet filler and a wrapper, then two
   functions that do both in one body.

   Data: none of its own. D_004E3070 is cmnparts.c's .bss (extern, as MiniMap.c has it). */

#include "common.h"
#include "types.h"          /* func_00105980, func_00105A20, func_00107040 */
#include "macros.h"         /* SCE_GS_SET_RGBAQ / UV / XYZ */
#include "tu_001AABA0.h"    /* the fourteen draw functions (wrappers) */

extern u64 D_004E3070[];    /* .bss texture pack handle (cmnparts.c CpTex.h[0]) */

/* y in 640 x 480 screen units -> 640 x 448 */
#define T1AA_Y(y) ((y) * 640 / 480 * 448 / 512)

/* the sprite words of packet p: colour (0x80 grey, alpha a), texel rectangle
   (u0, v0)-(u1, v1) at texel centres, corners (x, y)-(x + w, y + h) at depth z */
#define T1AA_SPRITE(u0, v0, u1, v1)                                                         \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);                               \
    p[5] = SCE_GS_SET_UV(((u0) << 4) | 8, ((v0) << 4) | 8);                                 \
    p[7] = SCE_GS_SET_UV(((u1) << 4) | 8, ((v1) << 4) | 8);                                 \
    p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000,                                                \
                          (T1AA_Y(y) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z); \
    p[8] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000,                                          \
                          ((T1AA_Y(h) + T1AA_Y(y)) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, \
                          0xFFFE - z)

/* the filler: texture word of icon tex, then the sprite */
#define T1AA_FILL(tex, u0, v0, u1, v1)                  \
    p[3] = func_00107040(D_004E3070[0], (tex));         \
    T1AA_SPRITE(u0, v0, u1, v1)

/* the wrapper: a packet for icon tex, filled by fill, drawn with pri */
#define T1AA_DRAW(fill, tex)                                            \
    u64 *p = func_00105980(func_00107040(D_004E3070[0], (tex)), 0);     \
    fill(p, x, y, z, a, w, h);                                          \
    func_00105A20(p, pri)

//@ func_001AABA0 0x1aaba0
static void func_001AABA0(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F03, 200, 96, 220, 116);
}

//@ func_001AADB0 0x1aadb0
void func_001AADB0(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AABA0, 0x3F03);
}

//@ func_001AAE70 0x1aae70
static void func_001AAE70(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F04, 220, 96, 240, 116);
}

//@ func_001AB080 0x1ab080
void func_001AB080(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AAE70, 0x3F04);
}

//@ func_001AB140 0x1ab140
static void func_001AB140(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F05, 240, 96, 260, 116);
}

//@ func_001AB350 0x1ab350
void func_001AB350(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AB140, 0x3F05);
}

//@ func_001AB410 0x1ab410
static void func_001AB410(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F06, 260, 96, 280, 116);
}

//@ func_001AB620 0x1ab620
void func_001AB620(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AB410, 0x3F06);
}

//@ func_001AB6E0 0x1ab6e0
static void func_001AB6E0(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F07, 280, 96, 300, 116);
}

//@ func_001AB8F0 0x1ab8f0
void func_001AB8F0(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AB6E0, 0x3F07);
}

//@ func_001AB9B0 0x1ab9b0
static void func_001AB9B0(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F07, 300, 96, 320, 116);
}

//@ func_001ABBC0 0x1abbc0
void func_001ABBC0(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AB9B0, 0x3F07);
}

//@ func_001ABC80 0x1abc80
static void func_001ABC80(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F07, 320, 96, 340, 116);
}

//@ func_001ABE90 0x1abe90
void func_001ABE90(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001ABC80, 0x3F07);
}

//@ func_001ABF50 0x1abf50
static void func_001ABF50(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F08, 340, 96, 360, 116);
}

//@ func_001AC160 0x1ac160
void func_001AC160(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001ABF50, 0x3F08);
}

//@ func_001AC220 0x1ac220
static void func_001AC220(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3F09, 360, 96, 380, 116);
}

//@ func_001AC430 0x1ac430
void func_001AC430(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AC220, 0x3F09);
}

//@ func_001AC4F0 0x1ac4f0
static void func_001AC4F0(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3EF9, 0, 164, 20, 184);
}

//@ func_001AC700 0x1ac700
void func_001AC700(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AC4F0, 0x3EF9);
}

//@ func_001AC7C0 0x1ac7c0
static void func_001AC7C0(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3EFA, 20, 164, 40, 184);
}

//@ func_001AC9D0 0x1ac9d0
void func_001AC9D0(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001AC7C0, 0x3EFA);
}

//@ func_001ACA90 0x1aca90
static void func_001ACA90(u64 *p, int x, int y, int z, int a, int w, int h)
{
    T1AA_FILL(0x3EFB, 40, 164, 80, 184);
}

//@ func_001ACCA0 0x1acca0
void func_001ACCA0(int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    T1AA_DRAW(func_001ACA90, 0x3EFB);
}

/* the last two do the wrapper's and the filler's work in one body (no texture word).
   The parameters are u32 as the header has them (font.c's caller needs that type, batch 184);
   the sprite math divides signed, so the body works on int copies (same code). */
//@ func_001ACD60 0x1acd60
void func_001ACD60(int x, int y, int z, int a, int pri, u32 uw, u32 uh)
{
    int w = uw;
    int h = uh;
    u64 *p = func_00105980(func_00107040(D_004E3070[0], 0x3EFC), 0);
    T1AA_SPRITE(80, 164, 120, 184);
    func_00105A20(p, pri);
}

//@ func_001ACF80 0x1acf80
void func_001ACF80(int x, int y, int z, int a, int pri, u32 uw, u32 uh)
{
    int w = uw;
    int h = uh;
    u64 *p = func_00105980(func_00107040(D_004E3070[0], 0x3F43), 0);
    T1AA_SPRITE(380, 96, 420, 116);
    func_00105A20(p, pri);
}
