/* tu_002F9D10 -- 0x2F9D10-0x300360 (31 functions). Written from scratch in staging (batch 170),
   promoted in batch 169 (29 of 31 C: + the large 2FB0F0 / 2FBC70 / 2FD460 / 2FDD20 /
   2FE570; func_002F9D10 from study 298 Part C, applied in batch 257 Part E, its jump table
   jtbl_0038F960 is the rodata range of units.csv; 2FF940 in batch 311: all C); boundary: docs/notes/batch170.md, "Unit boundary".
   Functions other C units call: include/tu_002F9D10.h.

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
#include "tu_002F9D10.h"    /* this unit's functions other units call; PadW (StateConfig.h) */
#include "tu_001AABA0.h"    /* func_001AB080 */
#include "tu_0030BFF0.h"    /* func_00313BB0, func_0030C2E0, func_0030C740 (batch 219) */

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

/* the work copy of one pad set-up: StateConfig.h's PadW */

/* the shared icon table (12-byte records {u, v, texture - 0x3F53}; ScenePreBattle.c's PbPos) */
typedef struct {
    int f0;
    int f4;
    int f8;
} T2F9Ico;

/* a colour record of the shared table D_003986B0 */
typedef struct {
    u8 r, g, b, a;
} T2F9Rgb;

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
extern s16 D_0039C252, D_0039C256, D_0039C258, D_0039C25C; /* func_002FE570 */
extern s16 D_0039C26A, D_0039C26E, D_0039C270, D_0039C274; /* func_002FF2A0 */
extern s16 D_0039C27C;          /* func_002FF640 */
extern s16 D_0039C27E;
extern int D_0036D9E0[][4][2];  /* .data: the four label positions of each kind (func_002FDD20) */
extern int D_0036DB68[];        /* .data: the kind label ids (3 words) */
extern int D_0036DC40[];        /* .data: the option list (T2F9List; func_002FE570) */
/* .rodata */
extern char *D_00382020[];      /* strings */
extern s16 D_0038D800[][2];     /* (SceneCharaSel.c's): [k] = an image's offset */
extern u8 D_0038F940[];         /* u8[7] tables per level of kind 1, 0, 2 (func_002FDD20) */
extern u8 D_0038F947[];
extern u8 D_0038F94E[];
extern char D_0038FA20[];       /* "%d" (func_002FCFA0, func_002FD1A0) */
extern T2F9Ico D_003983F0[];    /* icon table (another unit's; ScenePreBattle.c) */
extern T2F9Rgb D_003986B0[];    /* colours of the three kinds (shared with tu_00315390) */

/* ---- other units ---- */
int func_001B4EF0(T2F9Lerp *l, s16 *out, u8 *outb, int linear, f32 scale);  /* Bullet.c */
/* func_001AB080: tu_001AABA0.h */
/* func_0030C1B0, func_0030B420: types.h (batch 171) */
/* func_00313BB0 (T310Vtx *), func_0030C2E0, func_0030C740: tu_0030BFF0.h (batch 219) */
int func_00311B60(int ch, int i);                /* tu_00310490 (asm; as ScenePreBattle.c) */
int func_00310510(u8 ch, u8 i);
int func_00310630(u8 ch, u8 i);
f32 func_00310F40(int ch, int i);
void func_00318DB0(int x, int y, int z, u8 a, u8 lv);  /* tu_00315390 (asm; as ScenePreBattle.c) */
void func_00319220(int x, int y, int z, u8 a, u8 lv);
void func_00319710(int x, int y, int z, u8 a, u8 lv);

/* ---- this unit ---- */
static void func_002FB0F0(CpBuf *b, T2F9Item *it, T2F9Box *r, int n, u8 sel, int k, int c);
static void func_002FBC70(u64 *p, int x, int y, int z, int w, int h, int alpha);
static void func_002FC410(u64 *p, int x, int y, int z, int w, int h, int alpha);
static void func_002FC800(u64 *p, int x, int y, int z, int w, int h, int alpha);
static void func_002FCAE0(CpBuf *b, int i, int x, int y, int z, int w, int h, int alpha, int k, u8 j);
void func_002FD460(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int a, int *l, int n,
                   u8 c, u8 sel);

typedef struct {
    f32 t;          /* 0x00 */
    u8 a;           /* 0x04 the alpha */
    u8 hi;          /* 0x05 */
    u8 lo;          /* 0x06 */
    u8 pad7;
    int dir;        /* 0x08 1 = up */
    int hold;       /* 0x0C nonzero = stopped */
    u8 pad10[8];
} T2F9Bk;           /* 0x18 */
#define T2F9_BK(i) ((T2F9Bk *)&D_005E7100.cur[i])

static inline void t2f9_at(T2F9Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void t2f9_to(T2F9Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

static inline void t2f9_from(T2F9Lerp *l, s16 x0, s16 y0, s16 w0, s16 h0, s16 x1, s16 y1, s16 w1,
                             s16 h1, u8 a0, u8 a1, u8 n)
{
    l->cur[0] = x0;
    l->cur[1] = y0;
    l->cur[2] = w0;
    l->cur[3] = h0;
    l->tgt[0] = x1;
    l->tgt[1] = y1;
    l->tgt[2] = w1;
    l->tgt[3] = h1;
    l->time = 0;
    l->a0 = a0;
    l->a1 = a1;
    l->len = n;
}

//@ func_002F9D10 0x2f9d10
void func_002F9D10(int k) {
    D_005E7100.frame = 0;
    t2f9_from(&D_005E7100.a[1], 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x80, 0x28);
    switch (k) {
    case 21:
        func_0030C160((TbfBlink *)T2F9_BK(0));
        break;
    case 23:
        func_0030C190((TbfBlink *)T2F9_BK(0), 1.0f, 0, 0x40, 0, 1);
        break;
    case 22:
        func_0030C190((TbfBlink *)T2F9_BK(0), 1.0f, 0, 0x40, 0, 1);
        break;
    case 24:
        T2F9_BK(0)->a = T2F9_BK(0)->lo;
        T2F9_BK(0)->dir = 0;
        T2F9_BK(0)->hold = 1;
        break;
    case 25:
        T2F9_BK(0)->a = T2F9_BK(0)->lo;
        T2F9_BK(0)->dir = 1;
        T2F9_BK(0)->hold = 0;
        break;
    case 26:
        func_0030C160((TbfBlink *)T2F9_BK(1));
        func_0030C190((TbfBlink *)T2F9_BK(1), 1.0f, 0, 0x20, 0, 1);
        break;
    case 27:
        T2F9_BK(1)->a = T2F9_BK(1)->lo;
        T2F9_BK(1)->dir = 0;
        T2F9_BK(1)->hold = 1;
        break;
    case 28:
        T2F9_BK(1)->a = T2F9_BK(1)->lo;
        T2F9_BK(1)->dir = 1;
        T2F9_BK(1)->hold = 0;
        break;
    case 20:
        t2f9_at(&D_005E7100.a[1], 0, 0, 0, 0, 0x80);
        t2f9_to(&D_005E7100.a[1], 0, 0, 0, 0, 0, 0xF);
        break;
    case 19:
        t2f9_at(&D_005E7100.a[3], -0x20, 0x30, 0x20, 0x18, 0x80);
        t2f9_to(&D_005E7100.a[3], 0x10, 0x30, 0x20, 0x18, 0, 0xF);
        break;
    case 0:
        t2f9_at(&D_005E7100.a[4], 0, -0x28, 0x130, 0x38, 0);
        t2f9_to(&D_005E7100.a[4], 0, 0, 0x130, 0x38, 0x80, 0xF);
        t2f9_at(&D_005E7100.a[5], 0, -0x10, 0x168, 0x28, 0);
        t2f9_to(&D_005E7100.a[5], 0, 0, 0x168, 0x28, 0x80, 0xF);
        t2f9_at(&D_005E7100.a[6], 0xD0, 0x170, 0x130, 0x38, 0);
        t2f9_to(&D_005E7100.a[6], 0xD0, 0x148, 0x130, 0x38, 0x80, 0xF);
        t2f9_at(&D_005E7100.a[7], 0x98, 0x168, 0x168, 0x28, 0);
        t2f9_to(&D_005E7100.a[7], 0x98, 0x158, 0x168, 0x28, 0x80, 0xF);
        break;
    case 5:
        func_002CDBF0(8);
        break;
    case 6:
        func_002CDBF0(10);
        break;
    case 9:
        t2f9_at(&D_005E7100.a[13], 0x200, 0x5C, 0xA4, 0x4E, 0);
        t2f9_to(&D_005E7100.a[13], 0x154, 0x5C, 0xA4, 0x4E, 0x80, 10);
        t2f9_at(&D_005E7100.a[14], 0x200, 0xAC, 0xDC, 0x9E, 0);
        t2f9_to(&D_005E7100.a[14], 0x11C, 0xAC, 0xDC, 0x9E, 0x80, 10);
        t2f9_at(&D_005E7100.a[17], 0xE8, 0x14C, -1, -1, 0);
        t2f9_to(&D_005E7100.a[17], 0xE8, 0x14C, -1, -1, 0x70, 0x28);
        t2f9_at(&D_005E7100.a[16], -0x2C, 0x20, 0x100, 0x138, 0);
        t2f9_to(&D_005E7100.a[16], -0x2C, 0x20, 0x100, 0x138, 0x53, 0x28);
        t2f9_at(&D_005E7100.a[18], -0x2C, 0x20, 0x100, 0x138, 0);
        t2f9_to(&D_005E7100.a[18], -0x2C, 0x20, 0x100, 0x138, 0x70, 0x28);
        break;
    case 10:
        t2f9_at(&D_005E7100.a[17], 0xE8, 0x14C, -1, -1, 0);
        t2f9_to(&D_005E7100.a[17], 0xE8, 0x14C, -1, -1, 0x80, 0x28);
        t2f9_at(&D_005E7100.a[16], -0x2C, 0x20, 0x100, 0x138, 0);
        t2f9_to(&D_005E7100.a[16], -0x2C, 0x20, 0x100, 0x138, 0x53, 0x28);
        t2f9_at(&D_005E7100.a[18], -0x2C, 0x20, 0x100, 0x138, 0);
        t2f9_to(&D_005E7100.a[18], -0x2C, 0x20, 0x100, 0x138, 0x80, 0x28);
        break;
    case 8:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        break;
    case 11:
        t2f9_at(&D_005E7100.a[2], 0x338, 0x12, 0x138, 0x44, 0);
        t2f9_to(&D_005E7100.a[2], 0xCC, 0x12, 0x138, 0x44, 0x80, 10);
        break;
    case 13:
        t2f9_at(&D_005E7100.pl[0], -0xB0, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.pl[0], 0x3D, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.pl[1], 0x200, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.pl[1], 0x111, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.plk[0], -0x8C, 0, 0, 0, 0x80);
        t2f9_to(&D_005E7100.plk[0], 0x4B, 0, 0, 0, 0x80, 10);
        t2f9_at(&D_005E7100.plk[1], 0x200, 0, 0, 0, 0x80);
        t2f9_to(&D_005E7100.plk[1], 0x11E, 0, 0, 0, 0x80, 10);
        break;
    case 14:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        t2f9_at(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.c[1], 0, 0, 0, 0, 0);
        t2f9_to(&D_005E7100.c[1], 0, 0, 0, 0, 0x80, 10);
        break;
    case 15:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        t2f9_at(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.c[1], 0, 0, 0, 0, 0);
        t2f9_to(&D_005E7100.c[1], 0, 0, 0, 0, 0x80, 10);
        break;
    case 16:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        t2f9_at(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.c[1], 0, 0, 0, 0, 0x80);
        t2f9_to(&D_005E7100.c[1], 0, 0, 0, 0, 0x80, 0);
        break;
    case 17:
        D_005E7100.frame = 10000000;
        break;
    case 18:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        break;
    }
}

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

/* the entry table of a pack as a cast: b->e (CP_IMG) folds the 0x10 into each load, the
   original computes b + 0x10 once before the loop (ScenePreBattle.c's PB_ENT) */
#define T2F9_ENT(b) ((CpEnt *)((u8 *)(b) + 0x10))

/* the list window's entries: the cursor bar at entry sel (c == 1), then the first m entries
   (one more every second frame), each sliding in from the left two frames after the one before
   it, entry sel at full brightness (tu_002BBF00.c func_002BCC40's slide with pack images); an
   entry of image 15 also draws image 11 beside it. Matching forms (batch 169): the loop guarded
   twice (`i = 0; if (m > 0) for (; i < m; ...)`), x declared before i (s1 / s0), T2F9_ENT for
   the entry image, and the second sprite's y in a local y0 (the constant folded into the macro
   schedules the y half first: 91.6%) */
//@ func_002FB0F0 0x2fb0f0
static void func_002FB0F0(CpBuf *b, T2F9Item *it, T2F9Box *r, int n, u8 sel, int k, int c) {
    int x;
    int i;
    u32 fr = D_005E7100.frame;
    u8 m = MIN((fr >> 1) + 1, n);
    if (fr < n * 2 + 10) {
        D_005E7100.frame++;
    }
    if (c == 1 && sel < n) {
        func_0030C740(r->x, it[sel].y - 2, r->w, 0x1C, k, 0x80);
    }
    i = 0;
    if (m > 0) {
        for (; i < m; i++) {
            f32 s;
            u8 a;
            f32 v;
            T2F9Item *q = &it[i];
            void *img;
            TexInfo *ti;
            u64 *p;
            s = (i == sel) ? 1.0f : 0.45f;
            a = 128.0f * s;
            if (q->id == 0xF) {
                int y0 = 0xBD;
                v = -296.0f + (q->x - -296.0f) / 10.0f * (f32)(D_005E7100.frame - i * 2);
                v = (q->x > v) ? v : q->x;
                x = v;
                img = CP_IMG(b, 11);
                ti = func_001072C0(img);
                p = func_00105980(func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0)), 0);
                p[4] = SCE_GS_SET_RGBAQ(a, a, a, 0x80, 0x3F800000);
                p[5] = SCE_GS_SET_UV(8, 8);
                p[7] = SCE_GS_SET_UV((ti->w - 1) << 4 | 8, (ti->h - 1) << 4 | 8);
                p[6] = SCE_GS_SET_XYZ(T2F9_PX(x + 0x92), T2F9_PY(T2F9_SY(y0)), 0xFFFE);
                p[8] = SCE_GS_SET_XYZ(T2F9_PX(ti->w + x + 0x92), T2F9_PY(T2F9_SY(ti->h + y0)), 0xFFFE);
                func_00105A20(p, 0);
            } else {
                v = -168.0f + (q->x - -168.0f) / 10.0f * (f32)(D_005E7100.frame - i * 2);
                v = (q->x > v) ? v : q->x;
                x = v;
            }
            img = (u8 *)b + b->size * T2F9_ENT(b)[q->id].idx;
            ti = func_001072C0(img);
            p = func_00105980(func_00107000(func_00104B00(img, 0x1D00, k), func_00104E20(img, 0x3FFC, k)), 0);
            p[4] = SCE_GS_SET_RGBAQ(a, a, a, 0x80, 0x3F800000);
            p[5] = SCE_GS_SET_UV(8, 8);
            p[7] = SCE_GS_SET_UV((ti->w - 1) << 4 | 8, (ti->h - 1) << 4 | 8);
            p[6] = SCE_GS_SET_XYZ(T2F9_PX(x), T2F9_PY(T2F9_SY(q->y)), 0xFFFE);
            p[8] = SCE_GS_SET_XYZ(T2F9_PX(ti->w + x), T2F9_PY(T2F9_SY(ti->h + q->y)), 0xFFFE);
            func_00105A20(p, k);
        }
    }
}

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

/* sprite k of a packet run p, p + 10, ... (store order 4, 5, 7, 6, 8 as in T2F9_BAR3) */
#define T2F9_SPR(k, x0, y0, x1, y1, u0, v0, u1, v1)                                 \
    p[(k) * 10 + 4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);         \
    p[(k) * 10 + 5] = SCE_GS_SET_UV(u0, v0);                                         \
    p[(k) * 10 + 7] = SCE_GS_SET_UV(u1, v1);                                         \
    p[(k) * 10 + 6] = SCE_GS_SET_XYZ(T2F9_PX(x0), T2F9_PY(y0), 0xFFFE - z);          \
    p[(k) * 10 + 8] = SCE_GS_SET_XYZ(T2F9_PX(x1), T2F9_PY(y1), 0xFFFE - z);

/* a frame of nine sprites (3 x 3: 16 / w - 0x20 / 16 wide, 8 / h - 16 / 8 high; w and the
   scaled h at least 0x28 / 0x18). The bottom row's sy + h is written out each time: a local
   for it (or h = sy + h) takes sy's register, the CSE temp h's (97.8%, batch 169) */
//@ func_002FBC70 0x2fbc70
static void func_002FBC70(u64 *p, int x, int y, int z, int w, int h, int alpha) {
    int sy;
    int cw;
    int x2;
    int x3;
    int y2;
    sy = y * 640 / 480 * 448 / 512;
    h = h * 640 / 480 * 448 / 512;
    if (w < 0x28) {
        w = 0x28;
    }
    if (h < 0x18) {
        h = 0x18;
    }
    cw = w - 0x20;
    x2 = cw + (x + 0x10);
    x3 = x + 0x20 + cw;
    T2F9_SPR(0, x, sy, x + 0x10, sy + 8, 8, 8, 0x108, 0x88)
    T2F9_SPR(1, x + 0x10, sy, x2, sy + 8, 0x108, 8, 0x188, 0x88)
    T2F9_SPR(2, x2, sy, x3, sy + 8, 0x188, 8, 0x288, 0x88)
    y2 = h - 0x10 + (sy + 8);
    T2F9_SPR(3, x, sy + 8, x + 0x10, y2, 8, 0x88, 0x108, 0x108)
    T2F9_SPR(4, x + 0x10, sy + 8, x2, y2, 0x108, 0x88, 0x188, 0x108)
    T2F9_SPR(5, x2, sy + 8, x3, y2, 0x188, 0x88, 0x288, 0x108)
    T2F9_SPR(6, x, sy + h - 8, x + 0x10, sy + h, 8, 0x108, 0x108, 0x188)
    T2F9_SPR(7, x + 0x10, sy + h - 8, x2, sy + h, 0x108, 0x108, 0x188, 0x188)
    T2F9_SPR(8, x2, sy + h - 8, x3, sy + h, 0x188, 0x108, 0x288, 0x188)
}

//@ func_002FC300 0x2FC300
static void func_002FC300(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k) {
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
static void func_002FC410(u64 *p, int x, int y, int z, int w, int h, int alpha) {
    T2F9_BAR3(0x20, 0x40, 0x208, 0x4E8, 0x6E8, 0x3F8)
}

//@ func_002FC6F0 0x2FC6F0
static void func_002FC6F0(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k) {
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
static void func_002FC800(u64 *p, int x, int y, int z, int w, int h, int alpha) {
    T2F9_BAR3(8, 0x10, 0x88, 0x108, 0x188, 0x1C8)
}

//@ func_002FCAE0 0x2FCAE0
static void func_002FCAE0(CpBuf *b, int i, int x, int y, int z, int w, int h, int alpha, int k, u8 j) {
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
static void func_002FCE20(CpBuf *b, int x, int y, int a, int n, int c) {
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
static void func_002FCFA0(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k, int ch) {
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
static void func_002FD1A0(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k, int ch) {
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

/* the character list l: 26 ids (int), then the count as a byte at 0x68. The count read as a
   byte of the int element l[26] keeps the original's reload of l in the loop (a struct
   member or ((u8 *)l)[0x68] gets the address l + 0x68 hoisted: 91.8%, batch 169) */
#define T2F9_LN(l) (*(u8 *)&(l)[26])

/* the character list: two page arrows (not for n == 3), the cursor, six glyphs from l[] */
//@ func_002FD460 0x2fd460
void func_002FD460(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int a, int *l, int n,
                   u8 c, u8 sel) {
    CpObj *o[6];
    u8 v;
    u8 k0, k1, a0, a1;
    int i, j, id;
    u64 *p;
    func_002FC6F0(b, x, y, z, w, h, alpha, a);
    v = func_0030C1B0(&D_005E7100.cur[1]);
    switch (n) {
    case 0:
        a1 = v;
        k1 = 0;
        k0 = 0;
        a0 = a1;
        break;
    case 1:
        k1 = 1;
        a0 = v;
        k0 = 0;
        a1 = 0x40;
        break;
    case 2:
        a1 = v;
        k1 = 0;
        k0 = 1;
        a0 = 0x40;
        break;
    case 3:
        break;
    }
    if (n != 3) {
        func_001B18F0(b, 0x30, x + 0x10C, y + 8, 0, 0x20, 0x28, 0, k0 * 40, 0x20, 0x28, 0x80, 0, 0);
        func_001B18F0(b, 0x2F, x + 8, y + 8, 0, 0x20, 0x28, 0, k1 * 40, 0x20, 0x28, 0x80, 0, 0);
        p = func_001051D0();
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105310(p, 0);
        func_001B18F0(b, 0x30, x + 0x10C, y + 8, 0, 0x20, 0x28, 0, ((k0 + 1) % 2) * 40, 0x20, 0x28,
                      a0, 0, 0);
        func_001B18F0(b, 0x2F, x + 8, y + 8, 0, 0x20, 0x28, 0, ((k1 + 1) % 2) * 40, 0x20, 0x28, a1,
                      0, 0);
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);
        p[3] = 0x43;
        func_00105310(p, 0);
    }
    v = func_0030C1B0(&D_005E7100.cur[0]);
    func_001B1890(b, 0, x + 0x34 + c * 40, y + 0x1F, a, 0x40, 0x48, 0x80, 1, 1);
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, 1);
    func_001B1890(b, 0, x + 0x34 + c * 40, y + 0x1F, a, 0x40, 0x48, v, 1, 1);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, 1);
    j = (sel + T2F9_LN(l) - c) % T2F9_LN(l);
    for (i = 0; i < 6; i++) {
        id = l[j];
        if (id == 0x1A) {
            if (i == c) {
                func_001B1890(b, 0x84, x + 0x34 + i * 40, y + 0x1F, a, 0x34, 0x27, 0x80, 1, 1);
            } else {
                func_001B1890(b, 0x84, x + 0x34 + i * 40, y + 0x1F, a, 0x28, 0x1E, 0x80, 0, 1);
            }
        } else if (id <= 0x1A) {
            if (i == c) {
                o[i] = func_001AEA40(x + 0x1A + i * 40, y + 3, a, 0x34, 0x3A, 0x80, 0, 0);
                func_001AF1F0(o[i], func_0030C2E0(id), 0);
                func_001AF930(o[i], 1);
            } else {
                o[i] = func_001AEA40(x + 0x20 + i * 40, y + 9, 0, 0x28, 0x2D, 0x80, 0, 0);
                func_001AF1F0(o[i], func_0030C2E0(id), 0);
                func_001AF930(o[i], 0);
            }
        }
        j = (j + 1) % T2F9_LN(l);
    }
}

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

/* the character's status page (ScenePreBattle.c func_002DAAA0's kind switch): the kind labels,
   two sprites of texture 0x3F61, a gradient bar in the kind's colour, the name, the list.
   The second sprite goes through the packet pointer q (p[1] kept in a register; through
   p[1][k] it is reloaded: 88.3%), and the locals are declared a, r, tt, p (the original's
   stack layout; batch 169) */
//@ func_002FDD20 0x2fdd20
int func_002FDD20(CpBuf *b, int *l, int n, u8 c, u8 sel) {
    u8 a;
    s16 r[4];
    T2F9I3 tt;
    u64 *p[2];
    u64 tex;
    u64 *q;
    int kind;
    int ch;
    u8 col;
    u8 lv;
    u8 t;
    u8 *row;
    int i;
    tt = *(T2F9I3 *)D_0036DB68;
    ch = l[sel];
    row = D_00378680 + ch * 32;
    t = row[0x1551];
    lv = ((GameState *)&D_004DEAB0)->chara[ch].f28 / 3;
    lv = lv > 6 ? 6 : lv;
    D_005EC5D8[0] = 0;
    switch (t) {
    case 1: {
        int k = D_0038F940[lv];
        if (k < 10) {
            func_0031A050(0, 0x10, k, 0, 0, 0x80);
            kind = 0;
        } else {
            func_0031A050(0, 0x10, k, 0, 1, 0x80);
            kind = 1;
        }
        col = 0;
        func_00318DB0(0, 0x10, 0, 0x80, lv);
        break;
    }
    case 0:
        func_0031A050(0, 0x10, D_0038F947[lv], 0, 2, 0x80);
        func_00319220(0, 0x10, 0, 0x80, lv);
        kind = 2;
        col = 1;
        break;
    case 2:
        func_0031A050(0, 0x10, D_0038F94E[lv], 0, 3, 0x80);
        func_00319710(0, 0x10, 0, 0x80, lv);
        kind = 3;
        col = 2;
        break;
    }
    for (i = 0; i < 4; i++) {
        func_0031DC50(i + 0x1D, D_0036D9E0[kind][i][0], D_0036D9E0[kind][i][1] + 0x10, 0, 0, 0x80);
    }
    tex = func_00107040(D_004E3078[0], 0x3F61);
    for (i = 0; i < 2; i++) {
        p[i] = func_00105980(tex, 0);
        p[i][3] = tex;
    }
    p[0][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[0][5] = SCE_GS_SET_UV(0x8, 0x1D48);
    p[0][7] = SCE_GS_SET_UV(0x5F8, 0x1D78);
    p[0][6] = SCE_GS_SET_XYZ(T2F9_PX(0x110), T2F9_PY(T2F9_SY(53)), 0xFFFE);
    p[0][8] = SCE_GS_SET_XYZ(T2F9_PX(0xB0), T2F9_PY(T2F9_SY(99)), 0xFFFE);
    q = p[1];
    q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q[5] = SCE_GS_SET_UV(0x608, 0x1D48);
    q[7] = SCE_GS_SET_UV(0x678, 0x1D78);
    q[6] = SCE_GS_SET_XYZ(T2F9_PX(0xB0), T2F9_PY(T2F9_SY(53)), 0xFFFE);
    q[8] = SCE_GS_SET_XYZ(T2F9_PX(0), T2F9_PY(T2F9_SY(99)), 0xFFFE);
    for (i = 0; i < 2; i++) {
        func_00105A20(p[i], 0);
    }
    q = func_00105730();
    func_001056F0(q);
    q[3] = SCE_GS_SET_RGBAQ(D_003986B0[col].r, D_003986B0[col].g, D_003986B0[col].b, 0x33, 0x3F800000);
    q[5] = SCE_GS_SET_RGBAQ(D_003986B0[col].r, D_003986B0[col].g, D_003986B0[col].b, 0, 0x3F800000);
    q[7] = SCE_GS_SET_RGBAQ(D_003986B0[col].r, D_003986B0[col].g, D_003986B0[col].b, 0x33, 0x3F800000);
    q[9] = SCE_GS_SET_RGBAQ(D_003986B0[col].r, D_003986B0[col].g, D_003986B0[col].b, 0, 0x3F800000);
    q[4] = SCE_GS_SET_XYZ(T2F9_PX(0), T2F9_PY(T2F9_SY(53)), 0xFFFE);
    q[6] = SCE_GS_SET_XYZ(T2F9_PX(0xC8), T2F9_PY(T2F9_SY(53)), 0xFFFE);
    q[8] = SCE_GS_SET_XYZ(T2F9_PX(0), T2F9_PY(T2F9_SY(99)), 0xFFFE);
    q[10] = SCE_GS_SET_XYZ(T2F9_PX(0xC8), T2F9_PY(T2F9_SY(99)), 0xFFFE);
    func_001057D0(q, 0);
    func_001B0250(func_0019D220(ch), func_0019D1E0(ch), 0x18, 0x39, 0, 0, 6, 0x80, 16.0f, 16.0f);
    func_0031DC50(tt.v[t], 0x18, 0x4B, 0, 0, 0x80);
    func_0031A8D0(0, 0x10, 0x80, 0, ch, kind);
    func_001B4EF0(&D_005E7100.a[2], r, &a, 0, 1.0f);
    func_002FD460(b, r[0], r[1], 0, 0x138, 0x44, 0x80, 0, l, n, c, sel);
    return 0;
}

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

/* one option button of the option page: image row v (0x24 high) of the current texture at
   (x, y), 0x60 wide, drawn when c holds. Matching forms (batch 169): the alpha as `(int)a` (the
   original sign-extends it), y through a block local (with the constant in the macro the
   XYZ halves are or-ed the other way round: 96.7%), the right edge its own IV
   `i * 0x4C + 0x17E` (`x + 0x60` 67.2%) */
#define T2F9_OPT(c, y)                                                                       \
    if (c) {                                                                                 \
        int y0 = y;                                                                          \
        p = func_00105980(tex, 0);                                                           \
        p[3] = tex;                                                                          \
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);                       \
        p[5] = SCE_GS_SET_UV(8, v << 4 | 8);                                                 \
        p[7] = SCE_GS_SET_UV(0x60 << 4 | 8, (v + 0x24) << 4 | 8);                            \
        p[6] = SCE_GS_SET_XYZ(T2F9_PX(x), T2F9_PY(T2F9_SY(y0)), 0xFFFE);                     \
        p[8] = SCE_GS_SET_XYZ(T2F9_PX(i * 0x4C + 0x17E), T2F9_PY(T2F9_SY(y0 + 0x24)), 0xFFFE); \
        func_00105A20(p, 0);                                                                 \
    }

/* the option page: the option list window, then for the three options (o->f10..f12) both
   choices, image 0x28 for the ones not chosen and image 0x29 for the chosen one, and four
   rules. The rules' loop has its own counter j (with i the counter and the y IV swap s0 / s1) */
//@ func_002FE570 0x2fe570
int func_002FE570(CpBuf *b, CfgOpt *o, u8 sel) {
    u8 a;
    T2F9Box r;
    T2F9List l;
    u64 tex;
    u64 *p;
    int i;
    int j;
    r.x = D_0039C258;
    r.w = D_0039C25C;
    r.y = D_0039C252 - 2;
    r.h = D_0039C256 + 4;
    l = *(T2F9List *)D_0036DC40;
    func_002FB0F0(b, l.e, &r, 5, sel, 0, 1);
    func_001B4EF0(&D_005E7100.a[0], NULL, &a, 0, 1.0f);
    tex = func_00104F90(CP_IMG(b, 0x28), 0x1D00, 0x3FFC, 0);
    for (i = 0; i < 2; i++) {
        int v = i * 0x24;
        int x = i * 0x4C + 0x11E;
        T2F9_OPT(o->f10 != i, 0x5A)
        T2F9_OPT(o->f11 != i, 0x7B)
        T2F9_OPT(o->f12 != i, 0x9B)
    }
    tex = func_00104F90(CP_IMG(b, 0x29), 0x1D00, 0x3FFC, 0);
    for (i = 0; i < 2; i++) {
        int v = i * 0x24;
        int x = i * 0x4C + 0x11E;
        T2F9_OPT(o->f10 == i, 0x5A)
        T2F9_OPT(o->f11 == i, 0x7B)
        T2F9_OPT(o->f12 == i, 0x9B)
    }
    for (j = 0; j < 4; j++) {
        func_002FBB50(b, 1, 8, 0x79 + j * 0x20, 0, 0x1F0, 8, a, 0);
    }
    return 0;
}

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
    func_00313BB0((T310Vtx *)&e0, (T310Vtx *)&e1, 2);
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
int func_002FF2A0(CpBuf *b, PadW *pd, u8 sel) {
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
static void func_002FF640(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int a, u8 sel) {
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
int func_002FF790(CpBuf *b, PadW *pd, u8 sel, u8 cur, int mode) {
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

/* func_002FF940: the sound page */
typedef struct {
    T2F9Item e[6];
} T2F9L6;
/* an output button of the sound page (.rodata D_0038F9E0[4]) */
typedef struct {
    int x;
    int y;
    int h;
    int v;
} T2F9Snd;
extern int D_0036DD90[];        /* .data: the sound list (T2F9L6) */
extern char *const D_00380E20[]; /* .rodata: BGM names */
extern char *const D_00380EC0[]; /* .rodata: the name of a locked BGM */
extern const T2F9Snd D_0038F9E0[];  /* .rodata: const, the packets' stores do not wait for its loads */
extern char D_0038FA28[];       /* .rodata: the number format */
extern s16 D_0039C280, D_0039C282, D_0039C284, D_0039C286;

/* a button of the sound page, image tex: its four fields read first */
#define T2F9_SNDP(e, set)                                                                \
    {                                                                                    \
        q = func_00105980(tex, 0);                                                       \
        q[3] = tex;                                                                      \
        set;                                                                             \
        {                                                                                \
            int h = (e).h;                                                               \
            int x = (e).x;                                                               \
            int v = (e).v;                                                               \
            q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);               \
            q[5] = SCE_GS_SET_UV(8, v << 4 | 8);                                         \
            q[7] = SCE_GS_SET_UV(0x60 << 4 | 8, (h + v) << 4 | 8);                       \
            q[6] = SCE_GS_SET_XYZ(T2F9_PX(x), T2F9_PY(T2F9_SY((e).y)), 0xFFFE);          \
            q[8] = SCE_GS_SET_XYZ(T2F9_PX(x + 0x60), T2F9_PY(T2F9_SY((e).y) + T2F9_SY(h)), 0xFFFE); \
        }                                                                                \
        func_00105A20(q, 0);                                                             \
    }
/* the same with y in a local and the height read again for the last corner */
#define T2F9_SNDP2(e)                                                                    \
    {                                                                                    \
        q = func_00105980(tex, 0);                                                       \
        q[3] = tex;                                                                      \
        {                                                                                \
            int h = (e).h;                                                               \
            int y = (e).y;                                                               \
            int x = (e).x;                                                               \
            int v = (e).v;                                                               \
            q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);               \
            q[5] = SCE_GS_SET_UV(8, v << 4 | 8);                                         \
            q[7] = SCE_GS_SET_UV(0x60 << 4 | 8, (h + v) << 4 | 8);                       \
            q[6] = SCE_GS_SET_XYZ(T2F9_PX(x), T2F9_PY(T2F9_SY(y)), 0xFFFE);              \
            {                                                                            \
                int sh = T2F9_SY((e).h);                                                 \
                q[8] = SCE_GS_SET_XYZ(T2F9_PX(x + 0x60), T2F9_PY(T2F9_SY(y) + sh), 0xFFFE); \
            }                                                                            \
        }                                                                                \
        func_00105A20(q, 0);                                                             \
    }
/* the sound page: the list window, the four output buttons (image 0x29 for the chosen one
   s[0], 0x28 for the others), the three volume rows (func_002FCE20), a bar of image 0x4E, the
   sound-test entry (its BGM name when unlocked, else D_00380EC0's, and its number) and five
   rules */
//@ func_002FF940 0x2ff940
int func_002FF940(CpBuf *b, u8 *s, u8 sel) {
    u8 a;
    u64 *p[3];
    T2F9Box r;
    char name[0x88];
    char num[0x80];
    T2F9L6 l;
    u64 tex;
    u64 *q;
    int i;
    int k;
    r.x = D_0039C280;
    r.y = D_0039C282;
    r.w = D_0039C284;
    r.h = D_0039C286;
    l = *(T2F9L6 *)D_0036DD90;
    func_002FB0F0(b, l.e, &r, 6, sel, 0, 1);
    func_001B4EF0(&D_005E7100.a[0], NULL, &a, 0, 1.0f);
    tex = func_00104F90(CP_IMG(b, 0x29), 0x1D00, 0x3FFC, 0);
    T2F9_SNDP(D_0038F9E0[k], k = s[0])
    tex = func_00104F90(CP_IMG(b, 0x28), 0x1D00, 0x3FFC, 0);
    for (i = 0; i < 4; i++) {
        if (i != s[0]) {
            T2F9_SNDP2(D_0038F9E0[i])
        }
    }
    func_002FCE20(b, 0xFE, 0x81, 0x80, s[1] + 1, 0);
    func_002FCE20(b, 0xFE, 0xA1, 0x80, s[2] + 1, 0);
    func_002FCE20(b, 0xFE, 0xC1, 0x80, s[3] + 1, 0);
    tex = func_00104F90(CP_IMG(b, 0x4E), 0x1D00, 0x3FFC, 0);
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(tex, 0);
    }
    p[0][3] = tex;
    p[0][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[0][5] = SCE_GS_SET_UV(0x8, 0x8);
    p[0][7] = SCE_GS_SET_UV(0x128, 0x188);
    p[0][6] = SCE_GS_SET_XYZ(T2F9_PX(0xE8), T2F9_PY(T2F9_SY(0xE0)), 0xFFFE);
    p[0][8] = SCE_GS_SET_XYZ(T2F9_PX(0xFA), T2F9_PY(T2F9_SY(0xF8)), 0xFFFE);
    p[1][3] = tex;
    p[1][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[1][5] = SCE_GS_SET_UV(0x128, 0x8);
    p[1][7] = SCE_GS_SET_UV(0x2E8, 0x188);
    p[1][6] = SCE_GS_SET_XYZ(T2F9_PX(0xFA), T2F9_PY(T2F9_SY(0xE0)), 0xFFFE);
    p[1][8] = SCE_GS_SET_XYZ(T2F9_PX(0x1D6), T2F9_PY(T2F9_SY(0xF8)), 0xFFFE);
    p[2][3] = tex;
    p[2][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[2][5] = SCE_GS_SET_UV(0x2E8, 0x8);
    p[2][7] = SCE_GS_SET_UV(0x408, 0x188);
    p[2][6] = SCE_GS_SET_XYZ(T2F9_PX(0x1D6), T2F9_PY(T2F9_SY(0xE0)), 0xFFFE);
    p[2][8] = SCE_GS_SET_XYZ(T2F9_PX(0x1E8), T2F9_PY(T2F9_SY(0xF8)), 0xFFFE);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], 0);
    }
    k = D_0036DCF0[s[4]];
    if (D_004E1889[k >> 3] & (u8)(1 << (k % 8))) {
        func_00120C98(name, D_00380E20[(u8)k]);
        func_00120820((u8 *)num, D_0038FA28, s[4] + 1);
    } else {
        func_00120C98(name, D_00380EC0[0]);
        func_00120820((u8 *)num, D_0038FA28, s[4] + 1);
    }
    func_0030B420(num, 0x100, 0xE4, 0, 0, 6, 16.0f);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(name, 0x124, 0xE4, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    for (i = 0; i < 5; i++) {
        func_002FBB50(b, 1, 8, 0x79 + i * 0x20, 0, 0x1F0, 8, a, 0);
    }
    return 0;
}
