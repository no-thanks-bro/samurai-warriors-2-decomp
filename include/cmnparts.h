#ifndef CMNPARTS_H
#define CMNPARTS_H
/* cmnparts.c (0x1AE940-0x1B2E80): the game's common UI-parts drawing API (batch 50).
   Parameter widths are taken from each function's own entry code and from the pass-through
   chains (a register or stack argument passed on unmasked keeps its width); see
   docs/notes/batch50.md. */

/* cmnparts image pack (a loaded LINKDATA file): entry i's image is at buf + size * e[i].idx */
typedef struct {
    int idx;
    int f4;
} CpEnt;
typedef struct CpBuf {   /* tag: SceneTitle.h declares D_005C1B04 without this header */
    int f0;
    int f4;
    int size;     /* 0x08 */
    int fC;
    CpEnt e[1];   /* 0x10 */
} CpBuf;
#define CP_IMG(b, i) ((void *)((u8 *)(b) + (b)->size * (b)->e[i].idx))

/* the 0x170-byte parts object made by func_001AEA40 (func_00104290(0x170)) */
typedef struct {
    u8 f00[0x90];   /* packet set up by func_00104560, drawn by func_00104720 */
    u8 f90[0x90];   /* the same, second one */
    u64 f120[6];    /* packet for func_00105910 / func_00105A20 */
    u64 f150;       /* nonzero = func_001AF930 draws */
    u64 f158;
    u64 f160;
    u64 f168;
} CpObj;

CpObj *func_001AEA40(int a, int b, int c, int d, int e, int f, int g, int h);
void func_001AEAF0(CpObj *o, int a, int b, int c, int d, int e, int f, int g, int h);
void func_001AF1F0(CpObj *o, u16 c, int sel);  /* glyph c set-up (asm; SceneTitle.c, ScenePreBattle.c pass u8 values; u16 = the callee's andi 0xFFFF; batch 63) */
void func_001AF920(CpObj *o);
void func_001AF930(CpObj *o, int a);
/* text glyphs: id = character, pos / x, y, z = position and depth, k = the GS argument passed
   to func_00105A20, col = colour, alpha; the outline forms draw the glyph 8 times at the
   offsets of a .data table with colour ocol and alpha / 2, then once with col at k + 1 */
f32 func_001B0150(int id, void *pos, int k, int col, int alpha, int f, f32 sx, f32 sy); /* pos: QVec */
void func_001B0250(int a, int b, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy);
void func_001B03C0(int a, int b, int x, int y, int z, int k, int col, int ocol, int alpha, f32 sx,
                   f32 sy);
void func_001B0B10(int a, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy);
/* the font's glyph width table (cmnparts.c CpFont.width; ScenePreBattle.c 0x2D7E80 centres a
   name with it, as func_001B0D90; batch 87) */
extern u8 *D_00361E88[];
void func_001B0C70(int a, int x, int y, int z, int k, int col, int ocol, int alpha, f32 sx, f32 sy);
void func_001B0D90(int a, int x, int y, int z, int k, int col, int ocol, int alpha, f32 sx, f32 sy);
/* draw a sprite of a TIM2 image: tim / clut (callers pass the same image twice), position
   x, y, depth z, size w x h, texel rectangle u, v, uw, vh (-1 = whole image), RGBA col */
void func_001B0E20(void *tim, void *clut, int x, int y, int z, int w, int h, int u, int v,
                   int uw, int vh, u8 *col, int b, int c);
void func_001B13D0(void *img, int x, int y, int z, int w, int h, int a, int b, int c);
/* pack image i at pos[0..2] (x, y, depth; floats), scaled by sx / sy, alpha a or colour col */
void func_001B1460(CpBuf *p, int i, f32 *pos, int a, int b, int c, f32 sx, f32 sy);
void func_001B15B0(CpBuf *p, int i, f32 *pos, u8 *col, int b, int c, f32 sx, f32 sy);
/* the same with image j as the CLUT image */
void func_001B1710(CpBuf *p, int i, int j, f32 *pos, u8 *col, int b, int c, f32 sx, f32 sy);
void func_001B1970(CpBuf *p, int i, int j, f32 *pos, int a, int b, int c, f32 sx, f32 sy);
void func_001B1890(CpBuf *p, int i, int x, int y, int z, int w, int h, int a, int b, int c);
void func_001B18F0(CpBuf *p, int i, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, int a, int b, int c);
void func_001B1AF0(CpBuf *p, int i, int *w, int *h);
/* texel rect uv of tex at the screen rect r as two quads split by the phase k % n of n (depth z,
   layer b; batch 287) */
void func_001B1B30(s16 *r, s16 *uv, int z, int b, u64 tex, int k, int n);
/* glyph b (and glyph func_0019CDF0(a) from the second packet p + 0x50 if a != b) at pos,
   advancing pos->x; *out (may be NULL) = the width drawn; returns 1 or 2 glyphs (batch 52).
   The two f32 scales stand after alpha (batch 207: only their place in the list decides the
   scheduling of a caller's argument set-up, the registers are the same; this order since
   batch 215) */
int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col, int alpha, f32 sx, f32 sy, int f,
                  u32 *out); /* pos: a QVec (x, y, z) */
/* the window: func_001B2660 resets its four parts, func_001B2840 also sets up image i of p,
   func_001B2AA0 draws parts i0..i3 (and image i4 if img) and steps it (batch 52) */
void func_001B2660(void);
void func_001B2820(void);
void func_001B2840(CpBuf *p, int i);
int func_001B2AA0(CpBuf *p, int i0, int i1, int i2, int i3, int i4, int c, int img);
int func_001B2CC0(CpBuf *p, int i0, int i1, int i2, int i3, int i4, int c);
void func_001B2CE0(int k);
void func_001B2D40(void);
void func_001B2E60(void);

#endif
