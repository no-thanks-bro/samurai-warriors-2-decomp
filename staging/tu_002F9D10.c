/* tu_002F9D10: staging file (batch 170), written from scratch. The file map's row
   0x2F9D10-0x300360 (31 functions); boundary: docs/notes/batch170.md, "Unit boundary".

   The options screen's windows (StateConfig.c's func_001EE000 draws one per mode) and the
   UI sound / window set-up func_002F9D10 (StateConfig.c, StateTreasures.c, PartsSugo6.c).
   Everything is drawn from the cmnparts image pack the caller passes (CpBuf *b):
   - list windows: func_002FB0F0 draws a list of up to 8 items (T2F9Item, the template
     copies of .data) in a box (T2F9Box, MWCC's .sdata templates); func_002FCF30 /
     func_002FE450 / func_002FE4E0 are its callers for the small menus;
   - 3-part bars and frames: func_002FB870 / func_002FC410 / func_002FC800 fill three sprite
     packets (func_00105980) of an image (T2F9_BAR3), func_002FBC70 nine (a frame);
     func_002FBB50 / func_002FC300 / func_002FC6F0 / func_002FCAE0 make the packets and send
     them (func_00105A20);
   - the work block D_005E7100 (T2F9Work, the unit's whole .bss row): the interpolators
     (func_001B4EF0) of every window part, two cursor records, a frame counter.

   Data: .bss D_005E7100 (T2F9Work) is the whole .bss row, extern. .data: the item lists and
   the word tables the functions copy (D_0036DAC0 ...) stay extern (labels of splat); the
   .sdata boxes 0x39C228-0x39C288 are read through their labels (MWCC's initialiser templates:
   the C reads the members the original's template copy kept). The C object emits no data. */

#include "common.h"
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "types.h"          /* func_00104F90 / 0x105980 / 0x105A20 / 0x1051D0 / 0x105310, Pad68 D_0043FA00 + padn_ok, func_001A9110, func_0030F810 */
#include "cmnparts.h"       /* CpBuf / CP_IMG, func_001B1890 / func_001B18F0 */
#include "font.h"           /* func_00146630, D_0047C0A4 .. D_0047C0C4 */
#include "ScenePreBattle.h" /* func_002DA280 */

/* ---- types ---- */

/* the interpolator of Bullet.c's func_001B4EF0 (= SceneTitle.h StLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} T2F9Lerp;         /* 0x14 */

/* a cursor record (func_0030C1B0) */
typedef struct {
    int f0;         /* 0x00 */
    s16 f4;         /* 0x04 */
    s16 f6;         /* 0x06 */
    int f8;         /* 0x08 */
    u8 fC[0xC];     /* 0x0C */
} T2F9Cur;          /* 0x18 */

/* the unit's .bss row 0x5E7100-0x5E7BD0 as one object */
typedef struct {
    u8 f000[0x8A0];     /* 0x000 D_005E7100 */
    T2F9Lerp a[19];     /* 0x8A0 D_005E79A0 */
    T2F9Cur cur[2];     /* 0xA1C D_005E7B1C */
    T2F9Lerp pl[2];     /* 0xA4C D_005E7B4C per pad (func_002FF0C0) */
    T2F9Lerp plk[2];    /* 0xA74 D_005E7B74 */
    T2F9Lerp c[2];      /* 0xA9C D_005E7B9C */
    u32 frame;          /* 0xAC4 D_005E7BC4 */
    u8 fAC8[8];
} T2F9Work;             /* 0xAD0 */
extern T2F9Work D_005E7100;

/* a list item: position and the pack image of its label */
typedef struct {
    int x;
    int y;
    int id;
} T2F9Item;
typedef struct {
    T2F9Item e[8];
} T2F9List;             /* 0x60 */

/* a box (x, y, w, h) */
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} T2F9Box;

/* word tables copied element by element (lwc1 / swc1) */
typedef struct {
    int v[2];
} T2F9I2;
typedef struct {
    int v[3];
} T2F9I3;
typedef struct {
    int v[6];
} T2F9I6;
typedef struct {
    int v[8];
} T2F9I8;
typedef struct {
    int v[14];
} T2F9I14;
typedef struct {
    T2F9Item e[4];
} T2F9L4;

/* the work copy of one pad set-up (StateConfig.c's PadW) */
typedef struct {
    int key[8]; /* 0x00 */
    u8 f20;     /* 0x20 */
    u8 f21;     /* 0x21 */
    u8 pad22[2];
} T2F9Pad;     /* 0x24 */

/* the shared icon table (12-byte records {u, v, texture - 0x3F53}; ScenePreBattle.c's PbPos) */
typedef struct {
    int f0;
    int f4;
    int f8;
} T2F9Ico;

/* a line end for func_00313BB0: position and colour */
typedef struct {
    int x, y, z;
    u8 c[4];
} T2F9Vtx;

/* ---- data ---- */
/* .data 0x36D9E0-0x36DDE0 (this unit's; templates of MWCC aggregate initialisers and tables,
   read through the splat labels while asm functions still use the range) */
extern void (*D_0036DA60[])(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon draws (func_002FCC00) */
extern int D_0036DA80[];        /* the title image of each mode (func_002FADD0) */
extern int D_0036DAC0[];        /* item lists (T2F9List; func_002FCF30) */
extern int D_0036DB20[];        /* label ids 0..7 (func_002FCFA0) */
extern int D_0036DB40[];        /* label ids 9, 8, 10 (func_002FD1A0) */
extern int D_0036DB50[];        /* their x / y pairs */
extern int D_0036DB80[];        /* item list (func_002FE450) */
extern int D_0036DBE0[];        /* item list (func_002FE4E0) */
/* the two ends of the rule of func_002FEE90 (a template read member by member) */
extern int D_0036DCA0[], D_0036DCA4[], D_0036DCA8[];
extern u8 D_0036DCAC[], D_0036DCAD[], D_0036DCAE[], D_0036DCAF[];
extern int D_0036DCB0[], D_0036DCB4[], D_0036DCB8[];
extern u8 D_0036DCBC[], D_0036DCBD[], D_0036DCBE[], D_0036DCBF[];
extern int D_0036DCC0[];        /* item list (func_002FF2A0) */
/* .sdata 0x39C228-0x39C288: the templates of the item-list boxes */
extern T2F9Box D_0039C228;      /* func_002FCF30 */
extern s16 D_0039C232;          /* func_002FE450 */
extern s16 D_0039C236;
extern u16 D_0039C238;
extern u16 D_0039C23C;
extern s16 D_0039C242;          /* func_002FE4E0 */
extern s16 D_0039C246;
extern u16 D_0039C248;
extern u16 D_0039C24C;
extern int D_0039C260[2];       /* the two pads {0, 4} (func_002FF0C0) */
extern s16 D_0039C26A, D_0039C26E, D_0039C270, D_0039C274; /* func_002FF2A0 */
extern s16 D_0039C27C;          /* func_002FF640 */
extern s16 D_0039C27E;
/* .rodata */
extern char *D_00382020[];      /* strings */
extern s16 D_0038D800[][2];     /* (SceneCharaSel.c's): [k] = an image's offset */
extern char D_0038FA20[];       /* "%d" (func_002FCFA0, func_002FD1A0) */
extern T2F9Ico D_003983F0[];    /* icon table (another unit's; ScenePreBattle.c) */

/* ---- other units ---- */
int func_001B4EF0(T2F9Lerp *l, s16 *out, u8 *outb, int linear, f32 scale);  /* Bullet.c */
void func_001AB080(int x, int y, int z, int a, int pri, u32 w, u32 h);       /* tu_001AABA0 (asm) */
int func_0030C1B0(void *o);
void func_00313BB0(T2F9Vtx *a, T2F9Vtx *b, int w); /* tu_00312BE0 (asm): a line */
int func_00311B60(int ch, int i);                /* tu_00310490 (asm; as ScenePreBattle.c) */
int func_00310510(u8 ch, u8 i);
int func_00310630(u8 ch, u8 i);
f32 func_00310F40(int ch, int i);
void func_0030B420(void *buf, int x, int y, int k, int a, int c, f32 sc);
char *func_0019D370(int ch);

/* ---- this unit ---- */
void func_002FB0F0(CpBuf *b, T2F9Item *it, T2F9Box *r, u32 n, u8 sel, int a, int c);
void func_002FBC70(u64 *p, int x, int y, int z, int w, int h, int alpha);
void func_002FC410(u64 *p, int x, int y, int z, int w, int h, int alpha);
void func_002FC800(u64 *p, int x, int y, int z, int w, int h, int alpha);
void func_002FCAE0(CpBuf *b, int i, int x, int y, int z, int w, int h, int alpha, int k, u8 j);
void func_002FD460(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int a, int *l, int n,
                   u8 c, u8 sel);

/* func_002F9D10: asm */

//@ func_002FABC0 0x2FABC0
void func_002FABC0(CpBuf *b) {
    s16 r[4];
    u8 a;
    func_001B4EF0(&D_005E7100.a[4], r, &a, 0, 1.0f);
    func_001B1890(b, 0x45, r[0], r[1], 0, r[2], r[3], a, 0, 0);
    func_001B4EF0(&D_005E7100.a[5], r, &a, 0, 1.0f);
    func_001B1890(b, 0x46, r[0], r[1], 0, r[2], r[3], a, 0, 0);
    func_001B4EF0(&D_005E7100.a[6], r, &a, 0, 1.0f);
    func_001B1890(b, 0x43, r[0], r[1], 0, r[2], r[3], a, 0, 0);
    func_001B4EF0(&D_005E7100.a[7], r, &a, 0, 1.0f);
    func_001B1890(b, 0x44, r[0], r[1], 0, r[2], r[3], a, 0, 0);
}

//@ func_002FAD10 0x2FAD10
void func_002FAD10(int k, CpBuf *b, int x, int y, int z, int c, u8 a) {
    func_001B1890(b, k + 0x6A, x, y, z, -1, -1, a, c, 0);
    func_001B1890(b, k + 0x50, x + 3, y + 0x10, z, -1, -1, a, c, 0);
}

/* GS sprite coordinates (PartsSugo6.c's PF_SPRITE, ScenePreBattle.c's PB_X / PB_Y / PB_SY) */
#define T2F9_PX(v) ((v) * 16 + 0x7000)
#define T2F9_PY(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T2F9_SY(y) ((y) * 640 / 480 * 448 / 512)

/* the page title: image D_0036DA80[mode] + 0x39 (none for mode 4 and from 14 on), and for the
   modes 9 and 10 the icon pl of the shared table D_003983F0 (texture 0x3F53 + f8 at f0, f4) at
   the lerp a[3], as ScenePreBattle.c func_002D13E0 */
//@ func_002FADD0 0x2FADD0
void func_002FADD0(CpBuf *b, int mode, int x, int y, int z, int w, int h, u8 a, int pl) {
    T2F9I14 t = *(T2F9I14 *)D_0036DA80;
    s16 r[4];
    u64 *p;
    if (mode < 14 && mode != 4) {
        func_001B1890(b, t.v[mode] + 0x39, x, y, z, w, h, a, 0, 0);
        if (mode == 9 || mode == 10) {
            func_001B4EF0(&D_005E7100.a[3], r, &a, 0, 1.0f);
            {
                int tex = D_003983F0[pl].f8 + 0x3F53;
                p = func_00105980(func_00107040(D_004E3078[0], tex), 0);
                p[3] = func_00107040(D_004E3078[0], tex);
            }
            {
                /* all four read before the first packet store */
                int ry = r[1];
                int v = D_003983F0[pl].f4;
                int u = D_003983F0[pl].f0;
                int rx = r[0];
                p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
                p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
                p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
                p[6] = SCE_GS_SET_XYZ(T2F9_PX(rx), T2F9_PY(T2F9_SY(ry)), 0xFFFE);
                p[8] = SCE_GS_SET_XYZ(T2F9_PX(rx + 0x20), T2F9_PY(T2F9_SY(ry + 0x18)), 0xFFFE);
            }
            func_00105A20(p, 1);
        }
    }
}

/* func_002FB0F0: asm */

/* a 3-part bar of one image in three sprite packets (p, p + 10, p + 20; the caller makes and
   sends them): the left part xl wide, the middle w - wsub, the right part; texels u0 = v0 = 8,
   columns u1 / u2 / u3, bottom row v1. y and h are scaled 640/480 * 448/512 and divided by the
   SPR 0x154 word (PartsSugo6.c's PF_SPRITE). The bottom y of the first sprite is h + sy (the
   operand order of its addu), of the others sy + h. */
#define T2F9_BAR3(xl, wsub, u1, u2, u3, v1)                                         \
    int sy = y * 640 / 480 * 448 / 512;                                            \
    int cw;                                                                        \
    int x2;                                                                        \
    int x3;                                                                        \
    h = h * 640 / 480 * 448 / 512;                                                 \
    cw = w - (wsub);                                                               \
    x2 = cw + (x + (xl));                                                          \
    x3 = x + (wsub) + cw;                                                          \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);                  \
    p[5] = SCE_GS_SET_UV(8, 8);                                                    \
    p[7] = SCE_GS_SET_UV(u1, v1);                                                  \
    p[6] = SCE_GS_SET_XYZ(T2F9_PX(x), T2F9_PY(sy), 0xFFFE - z);                    \
    p[8] = SCE_GS_SET_XYZ(T2F9_PX(x + (xl)), T2F9_PY(h + sy), 0xFFFE - z);         \
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);                 \
    p[15] = SCE_GS_SET_UV(u1, 8);                                                  \
    p[17] = SCE_GS_SET_UV(u2, v1);                                                 \
    p[16] = SCE_GS_SET_XYZ(T2F9_PX(x + (xl)), T2F9_PY(sy), 0xFFFE - z);            \
    p[18] = SCE_GS_SET_XYZ(T2F9_PX(x2), T2F9_PY(sy + h), 0xFFFE - z);              \
    p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);                 \
    p[25] = SCE_GS_SET_UV(u2, 8);                                                  \
    p[27] = SCE_GS_SET_UV(u3, v1);                                                 \
    p[26] = SCE_GS_SET_XYZ(T2F9_PX(x2), T2F9_PY(sy), 0xFFFE - z);                  \
    p[28] = SCE_GS_SET_XYZ(T2F9_PX(x3), T2F9_PY(sy + h), 0xFFFE - z);

//@ func_002FB870 0x2FB870
void func_002FB870(u64 *p, int i, int x, int y, int z, int w, int h, int alpha) {
    T2F9_BAR3(0x18, 0x30, 0x188, 0x208, 0x388, 0x88)
}

//@ func_002FBB50 0x2FBB50
void func_002FBB50(CpBuf *b, int i, int x, int y, int z, int w, int h, int alpha, int k) {
    u64 tex = func_00104F90(CP_IMG(b, (u8)i), 0x1D00, 0x3FFC, k);
    u64 *p[3];
    int j;
    for (j = 0; j < 3; j++) {
        p[j] = func_00105980(tex, 0);
        p[j][3] = tex;
    }
    func_002FB870(p[0], i, x, y, z, w, h, alpha);
    for (j = 0; j < 3; j++) {
        func_00105A20(p[j], k);
    }
}

/* func_002FBC70: asm */

//@ func_002FC300 0x2FC300
void func_002FC300(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k) {
    u64 tex = func_00104F90(CP_IMG(b, 0x4D), 0x1D00, 0x3FFC, k);
    u64 *p[9];
    int j;
    for (j = 0; j < 9; j++) {
        p[j] = func_00105980(tex, 0);
        p[j][3] = tex;
    }
    func_002FBC70(p[0], x, y, z, w, h, alpha);
    for (j = 0; j < 9; j++) {
        func_00105A20(p[j], k);
    }
}

//@ func_002FC410 0x2FC410
void func_002FC410(u64 *p, int x, int y, int z, int w, int h, int alpha) {
    T2F9_BAR3(0x20, 0x40, 0x208, 0x4E8, 0x6E8, 0x3F8)
}

//@ func_002FC6F0 0x2FC6F0
void func_002FC6F0(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k) {
    u64 tex = func_00104F90(CP_IMG(b, 0x4C), 0x1D00, 0x3FFC, k);
    u64 *p[3];
    int j;
    for (j = 0; j < 3; j++) {
        p[j] = func_00105980(tex, 0);
        p[j][3] = tex;
    }
    func_002FC410(p[0], x, y, z, w, h, alpha);
    for (j = 0; j < 3; j++) {
        func_00105A20(p[j], k);
    }
}

//@ func_002FC800 0x2FC800
void func_002FC800(u64 *p, int x, int y, int z, int w, int h, int alpha) {
    T2F9_BAR3(8, 0x10, 0x88, 0x108, 0x188, 0x1C8)
}

//@ func_002FCAE0 0x2FCAE0
void func_002FCAE0(CpBuf *b, int i, int x, int y, int z, int w, int h, int alpha, int k, u8 j) {
    u64 tex = func_00104F90(CP_IMG(b, i + j), 0x1D00, 0x3FFC, k);
    u64 *p[3];
    int n;
    for (n = 0; n < 3; n++) {
        p[n] = func_00105980(tex, 0);
        p[n][3] = tex;
    }
    func_002FC800(p[0], x, y, z, w, h, alpha);
    for (n = 0; n < 3; n++) {
        func_00105A20(p[n], k);
    }
}

//@ func_002FCC00 0x2FCC00
void func_002FCC00(CpBuf *b, int i, int x, int y, int w, int h, int icon, int str, int k, u8 hl,
                   u8 a) {
    func_002FCAE0(b, i, x, y, 0, w, h, a, k, hl);
    if (hl) {
        u8 v = func_0030C1B0(&D_005E7100.cur[0]);
        u64 *p = func_001051D0();
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105310(p, 0);
        func_002FCAE0(b, i, x, y, 0, w, h, v, k, hl);
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);
        p[3] = 0x43;
        func_00105310(p, 0);
    }
    D_0036DA60[icon](x + 8, y + 2, 0, a, k, 0x14, 0x14);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 14.0f;
    D_0047C0C4[0] = 14.0f;
    func_00146630(D_00382020[(u8)str], x + 0x1E, y + 6, k, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
}

//@ func_002FCE20 0x2FCE20
void func_002FCE20(CpBuf *b, int x, int y, int a, int n, int c) {
    int w;
    if (n < 16) {
        w = (n - 1) * 14 + 0x12;
    } else if (n == 16) {
        w = 0xE8;
    }
    func_001B18F0(b, 0x2E, x, y, 0, w, 0x18, 0, 0, w, 0x18, a, c, 0);
    func_001B18F0(b, 0x2D, x + w, y, 0, 0xE8 - w, 0x18, w, 0, 0xE8 - w, 0x18, a, c, 0);
}

//@ func_002FCF30 0x2FCF30
int func_002FCF30(CpBuf *b, u8 sel) {
    T2F9List l = *(T2F9List *)D_0036DAC0;
    T2F9Box r = D_0039C228;
    func_002FB0F0(b, l.e, &r, 4, sel, 0, 1);
    return 0;
}

//@ func_002FCFA0 0x2FCFA0
void func_002FCFA0(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k, int ch) {
    T2F9I8 t = *(T2F9I8 *)D_0036DB20;
    u8 buf[0x40];
    u8 i;
    int c;
    int n;
    func_002FC300(b, x, y, z, w, h, alpha, k);
    for (i = 0; i < 8; i++) {
        c = func_00311B60(ch, i) ? 1 : 6;
        func_00120820(buf, D_0038FA20, func_00310630(ch, i));
        func_0030B610(buf, x + 0xCE, y + 0xA + i * 18, k, 0, c, 14.0f);
        n = i + 5;
        n = n > 9 ? 9 : n;
        func_001ADFA0(x + 0x44, y + 0xC + i * 18, 0, n, 0, 0x60, k, func_00310F40(ch, i), 0.0f,
                      1.0f);
    }
    for (i = 0; i < 8; i++) {
        func_0031DC50(t.v[i], x + 0x10, y + 8 + i * 18, 0, k, 0x80);
    }
}

//@ func_002FD1A0 0x2FD1A0
void func_002FD1A0(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k, int ch) {
    T2F9I3 ids = *(T2F9I3 *)D_0036DB40;
    T2F9I6 pos = *(T2F9I6 *)D_0036DB50;
    u8 buf[0x40];
    int c;
    int i;
    func_002FC300(b, x, y, z, w, h, alpha, k);
    c = func_00311B60(ch, 9) ? 1 : 6;
    func_00120820(buf, D_0038FA20, func_00310510(ch, 9));
    func_0030B420(buf, x + 0x34, y + 8, k, 0, c, 14.0f);
    c = func_00311B60(ch, 8) ? 1 : 6;
    func_00120820(buf, D_0038FA20, func_00310510(ch, 8));
    func_0030B420(buf, x + 0x34, y + 0x1A, k, 0, c, 14.0f);
    func_001ADFA0(x + 0x34, y + 0x2C, 0, 4, 0, 0x60, k, func_00310BC0(ch, 8), 0.0f, 1.0f);
    func_00120C98(buf, func_0019D370(ch));
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(buf, x + 0x34, y + 0x36, 0x78, 0x10, k, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    for (i = 0; i < 3; i++) {
        func_0031DC50(ids.v[i], x + pos.v[i * 2], y + pos.v[i * 2 + 1], z, k, 0x80);
    }
}

/* func_002FD460: asm */

//@ func_002FD9E0 0x2FD9E0
int func_002FD9E0(CpBuf *b, CpBuf *pk, int *l, int n, u8 c, u8 sel) {
    s16 r[4];
    u8 a;
    int ch = l[sel];
    func_001B4EF0(&D_005E7100.a[16], r, &a, 0, 1.0f);
    func_001B1890(pk, ch, r[0], r[1], 0, r[2], r[3], a, 0, 0);
    func_001B4EF0(&D_005E7100.a[17], r, &a, 0, 1.0f);
    if (ch == 0x11) {
        func_001B1890(pk, ch + 0x1A, r[0] - 0x46, r[1] - 0x102, 0, r[2], r[3], a, 0, 0);
    } else {
        func_001B1890(pk, ch + 0x1A, r[0] - D_0038D800[ch][0], r[1] - D_0038D800[ch][1], 0, r[2],
                      r[3], a, 0, 0);
    }
    func_001B4EF0(&D_005E7100.a[18], r, &a, 0, 1.0f);
    func_002FAD10(ch, b, 0x30, 0x104, 0, 0, a);
    func_001B4EF0(&D_005E7100.a[14], r, &a, 0, 1.0f);
    func_002FCFA0(b, r[0], r[1], 0, r[2] + 4, r[3], a, 0, ch);
    func_001B4EF0(&D_005E7100.a[13], r, &a, 0, 1.0f);
    func_002FD1A0(b, r[0] - 0x18, r[1], 0, r[2] + 0x1C, r[3], a, 0, ch);
    func_001B4EF0(&D_005E7100.a[2], r, &a, 0, 1.0f);
    func_002FD460(b, r[0], r[1], 0, r[2], r[3], a, 0, l, n, c, sel);
    return 0;
}

//@ func_002FDCA0 0x2FDCA0
int func_002FDCA0(CpBuf *b, int *l, int n, u8 c, u8 side, u8 sel) {
    int ch = l[sel];
    func_002FD460(b, 0xCC, 0x12, 0, 0x138, 0x44, 0x80, 0, l, n, c, sel);
    func_002DA280(ch, side);
    return 0;
}

/* func_002FDD20: asm */

//@ func_002FE450 0x2FE450
int func_002FE450(CpBuf *b, u8 sel) {
    T2F9Box r;
    T2F9List l;
    r.y = D_0039C232 - 2;
    r.h = D_0039C236 + 4;
    l = *(T2F9List *)D_0036DB80;
    r.w = D_0039C23C;
    r.x = D_0039C238;
    func_002FB0F0(b, l.e, &r, 3, sel, 0, 1);
    return 0;
}

//@ func_002FE4E0 0x2FE4E0
int func_002FE4E0(CpBuf *b, u8 sel) {
    T2F9Box r;
    T2F9List l;
    r.y = D_0039C242 - 2;
    r.h = D_0039C246 + 4;
    l = *(T2F9List *)D_0036DBE0;
    r.w = D_0039C24C;
    r.x = D_0039C248;
    func_002FB0F0(b, l.e, &r, 2, sel, 0, 1);
    return 0;
}

/* func_002FE570: asm */

/* the help page: background, a rule between two ends, a window, five images */
//@ func_002FEE90 0x2FEE90
int func_002FEE90(CpBuf *b) {
    T2F9Vtx e0;
    T2F9Vtx e1;
    e0.x = D_0036DCA0[0];
    e0.y = D_0036DCA4[0];
    e0.z = D_0036DCA8[0];
    e0.c[0] = D_0036DCAC[0];
    e0.c[1] = D_0036DCAD[0];
    e0.c[2] = D_0036DCAE[0];
    e0.c[3] = D_0036DCAF[0];
    e1.x = D_0036DCB0[0];
    e1.y = D_0036DCB4[0];
    e1.z = D_0036DCB8[0];
    e1.c[0] = D_0036DCBC[0];
    e1.c[1] = D_0036DCBD[0];
    e1.c[2] = D_0036DCBE[0];
    e1.c[3] = D_0036DCBF[0];
    func_001B1890(b, 0x32, 0x58, 0x48, 0, 0x150, 0x90, 0x80, 0, 0);
    func_00313BB0(&e0, &e1, 2);
    func_0030DBC0(0x58, 0xF2, 0, 0x150, 0x5C, 0x80, 0);
    func_001B1890(b, 0x27, 0x60, 0xF4, 0, 0x140, 0x54, 0x80, 0, 0);
    func_001B1890(b, 0x34, 0xB, 0xB, 0, 0x40, 0x40, 0x80, 0, 0);
    func_001B1890(b, 0x35, 0x1B5, 0xB, 0, 0x40, 0x40, 0x80, 0, 0);
    func_001B1890(b, 0x36, 0xB, 0x135, 0, 0x40, 0x40, 0x80, 0, 0);
    func_001B1890(b, 0x37, 0x1B5, 0x135, 0, 0x40, 0x40, 0x80, 0, 0);
    func_001B1890(b, 0x38, 0xE0, 0xA0, 0, 0x40, 0x40, 0x80, 0, 0);
    return 0;
}

//@ func_002FF0C0 0x2FF0C0
int func_002FF0C0(CpBuf *b) {
    u8 a;
    s16 r[4];
    T2F9I2 pads = *(T2F9I2 *)D_0039C260;
    int i;
    int ret = 0;
    for (i = 0; i < 2; i++) {
        if (padn_ok(pads.v[i])) {
            func_001B4EF0(&D_005E7100.pl[i], r, &a, 0, 1.0f);
            func_001B1890(b, 0x33, r[0], r[1], 0, r[2], r[3], a, 0, 0);
            ret = !func_001B4EF0(&D_005E7100.plk[i], r, &a, 0, 1.0f);
            func_001B18F0(b, 2, r[0], 0x6E, 0, 0x28, 0x1C, 0, i * 0x1C, 0x28, 0x1C, a, 0, 0);
            func_001AB080(r[0] + 0x28, 0x73, 0, 0x80, 0, 0x14, 0x14);
            func_001B1890(b, 0x2A, r[0] + 0x3C, 0x71, 0, 0x50, 0x1C, 0x80, 0, 0);
        }
    }
    return ret;
}

/* the pad page: the pad list window, the lerped title, for both pads the two arrows of the
   vibration and the button set (pd->f20 / f21), a rule, the window and the eight key rows */
//@ func_002FF2A0 0x2FF2A0
int func_002FF2A0(CpBuf *b, T2F9Pad *pd, u8 sel) {
    u8 a;
    s16 r[4];
    T2F9Box q;
    T2F9L4 l;
    int i;
    q.x = D_0039C270;
    q.w = D_0039C274;
    q.y = D_0039C26A - 2;
    q.h = D_0039C26E + 4;
    l = *(T2F9L4 *)D_0036DCC0;
    func_002FB0F0(b, l.e, &q, 4, sel, 0, 1);
    func_001B4EF0(&D_005E7100.c[0], r, &a, 0, 1.0f);
    func_001B1890(b, 0x33, r[0], r[1], 0, r[2], r[3], a, 0, 0);
    func_001B4EF0(&D_005E7100.a[0], NULL, &a, 0, 1.0f);
    func_001B18F0(b, 0x29 - pd->f20, 0x11E, 0x4B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
    func_001B18F0(b, pd->f20 + 0x28, 0x16A, 0x4B, 0, 0x60, 0x24, 0, 0x24, 0x60, 0x24, a, 0, 0);
    func_001B18F0(b, 0x29 - pd->f21, 0x11E, 0x6B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
    func_001B18F0(b, pd->f21 + 0x28, 0x16A, 0x6B, 0, 0x60, 0x24, 0, 0x24, 0x60, 0x24, a, 0, 0);
    func_002FBB50(b, 1, 8, 0x89, 0, 0x1F0, 8, a, 0);
    func_001B1890(b, 0x31, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
    for (i = 0; i < 2; i++) {
        func_002FCC00(b, 0x4A, 0xD, 0xC2 + i * 0x1A, 0x96, 0x1C, i, pd->key[i], 0, 0, a);
    }
    for (i = 0; i < 6; i++) {
        func_002FCC00(b, 0x4A, 0x15A, 0xA4 + i * 0x1A, 0x96, 0x1C, i + 2, pd->key[i + 2], 0, 0,
                      a);
    }
    return 0;
}

//@ func_002FF640 0x2FF640
void func_002FF640(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int a, u8 sel) {
    s16 ry = y + 6;
    s16 rw = D_0039C27C;
    s16 rh = D_0039C27E;
    T2F9Box e = {0};
    int i;
    e.x = x;
    e.y = ry - 2;
    e.w = rw;
    e.h = rh + 4;
    func_001A9110(x, y, z, w, h, alpha, a);
    func_0030F810(x + 6, y + 6 + sel * 24, z, 0x98, 0x18, alpha, a);
    for (i = 0; i < 8; i++) {
        func_001B1890(b, i + 3, x + 0xE, y + 6 + i * 0x18, 0, -1, -1, alpha, a, 0);
    }
}

//@ func_002FF790 0x2FF790
int func_002FF790(CpBuf *b, T2F9Pad *pd, u8 sel, u8 cur, int mode) {
    int i;
    func_001B1890(b, 0x33, 0xA8, 0xAB, 0, 0xB0, 0x80, 0x80, 0, 0);
    func_001B1890(b, 0x31, 0x9F, 0x94, 0, 0xC0, 0xA0, 0x80, 0, 0);
    for (i = 0; i < 2; i++) {
        func_002FCC00(b, 0x4A, 0xD, 0xC2 + i * 0x1A, 0x96, 0x1C, i, pd->key[i], 0, i == sel, 0x80);
    }
    for (i = 0; i < 6; i++) {
        func_002FCC00(b, 0x4A, 0x15A, 0xA4 + i * 0x1A, 0x96, 0x1C, i + 2, pd->key[i + 2], 0,
                      i + 2 == sel, 0x80);
    }
    if (mode == 1) {
        func_002FF640(b, 0xB0, 0x5B, 0, 0xA0, 0xC8, 0x80, 0, cur);
    }
    return 0;
}

/* func_002FF940: asm */
