/* tu_001B5390: written from scratch in staging (batch 192, harness only). The file map's row
   0x1B5390-0x1BF8E0 (44 functions); boundary: docs/notes/batch192.md, "Unit boundary -
   tu_001B5390".

   The message windows and the screen fade: five window slots (0 / 1 the two players' message
   boxes, 2 a centred box, 3 the help line, 4 the side box), each a record W.e[i] (position,
   size, the laid-out text, margins, a state byte with its timer) and one GS packet buffer per
   slot and frame (W.a .. W.d, double-buffered on the scratchpad index SPR 0x150); slots 2..4
   have a sub-record whose byte 1 picks the draw (func_001BEFC0). func_001BF890 is the frame
   step: pad input / state machine (func_001B6D10), the option list D_004E5BD0
   (func_001BF3A0), the window draws (func_001BEFC0) and the fade D_004E5BCC (func_001BF630).

   All 44 functions in C (func_001BF3A0 last, batch 313).

   Data: .rodata 0x377D50-0x377DD0 (the four jump tables of func_001BBBA0, batch 309).
   The .bss is the extern `T1B5Work D_004E3090` (0x4E3090-0x4E5BCC: it starts at 0x4E3090,
   not at the file map's 0x4E3390 - notes) and D_004E5BCC (the fade), D_004E5BD0 (the option
   list), D_004E5BD8 (a layout flag). */

#include "common.h"
#include "macros.h"         /* SPR, SCE_GS_SET_RGBAQ / UV / XYZ */
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "types.h"          /* Pad68 D_0043FA00 + padn_trig / padn_rep, D_004E2F70, D_004E5BCC / 5BCE + ready_4E5BCE, D_0058DBA0, D_0058DE23, func_00120C98, func_00105A20 / 51D0 / 5510 / 55B0 / 5310 / 7040, func_001BF220; D_004E3090 (struct T1B5Work, completed below) and func_001BF590 (batch 191) */
#include "font.h"           /* D_0047C0A4 .. D_0047C0C4, func_001475B0, func_00146630, func_001471D0 */
#include "SeManager.h"      /* func_00244890 */
#include "vu0.h"            /* vu0CopyVector, vu0FTOI4Vector (func_001B70C0, batch 223) */

/* ---- types ---- */

/* a textured sprite: texture header (func_00105910) + RGBAQ / UV / XYZ2 / UV / XYZ2 (MiniMap.c's
   MnQuad) */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} T1B5Quad;             /* 0x50 */

/* a GIF tag (func_00105190) + one A+D pair */
typedef struct {
    u64 tag[2];         /* 0x00 */
    u64 f10;            /* 0x10 data */
    u64 f18;            /* 0x18 register */
} T1B5Tag;              /* 0x20 */

/* the packet of slots 0 / 1: a nine-part frame (texture 0x3EF4) and two quads (0x3F39) */
typedef struct {
    T1B5Quad q[11];
} T1B5Win;              /* 0x370 */

/* the packet of slot 3 (func_001B5E40): two untextured strips (two colours each), two quads
   (0x3F21), two font quads, a quad (0x3F0F) and four quads (0x3EED) */
typedef struct {
    u64 strip[2][12];   /* 0x000 */
    T1B5Quad a[2];      /* 0x0C0 */
    T1B5Quad c[2];      /* 0x160 font quads */
    T1B5Quad e;         /* 0x200 */
    T1B5Quad d[4];      /* 0x250 */
} T1B5Pk3;              /* 0x390 */

/* the packet of slot 2: three untextured strips (func_001056F0), two rows of four quads
   with a GIF tag after each */
typedef struct {
    u64 strip[3][12];   /* 0x000 */
    T1B5Quad q1[4];     /* 0x120 */
    T1B5Tag t1;         /* 0x260 */
    T1B5Quad q2[4];     /* 0x280 */
    T1B5Tag t2;         /* 0x3C0 */
} T1B5Pk2;              /* 0x3E0 */

/* the packet of slot 4 */
typedef struct {
    T1B5Quad a[2];      /* 0x000 frame (0x3EF3) */
    T1B5Quad b[2];      /* 0x0A0 frame (0x3EF3) */
    T1B5Quad c[2];      /* 0x140 font quads */
    T1B5Quad e[2];      /* 0x1E0 font quads */
    T1B5Quad f[3];      /* 0x280 (0x3F3E) */
} T1B5Pk4;              /* 0x370 */

/* the head of the sub-records of slots 2..4 */
typedef struct {
    u8 f0;              /* 0x0 colour of the window (func_001A9A20's last argument) */
    u8 f1;              /* 0x1 draw kind (func_001BEFC0) */
    u8 f2;
    u8 f3;
} T1B5Sub;              /* 4 */

/* slot 3's sub-record */
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x2E0 - 2];
    int f2E0;           /* 0x2E0 */
    int f2E4;           /* 0x2E4 */
    s16 f2E8;           /* 0x2E8 */
    s16 f2EA;           /* 0x2EA */
    u8 f2EC;            /* 0x2EC */
    u8 f2ED;            /* 0x2ED */
    u8 f2EE;            /* 0x2EE */
    u8 f2EF;            /* 0x2EF */
    u8 f2F0;            /* 0x2F0 */
    u8 pad2F1[0x300 - 0x2F1];
} T1B5Sub3;             /* 0x300 */

/* slot 4's sub-record */
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x5C0 - 2]; /* 0x000 four cmnparts objects (CpObj, 0x170 each) */
    u16 f5C0;           /* 0x5C0 (u16: func_001BE520 loads them with lhu) */
    u16 f5C2;
    u16 f5C4;
    u16 f5C6;
    u16 f5C8;           /* 0x5C8 */
    u16 f5CA;
    u8 f5CC;            /* 0x5CC side (0 = left) */
    u8 pad5CD[3];
} T1B5Sub4;             /* 0x5D0 */

/* cmnparts object k (0 / 2: the two portraits) of slot 4's sub-record, frame buffer SPR 0x150 */
#define T1B5_OBJ(s, k) ((void *)((u8 *)(s) + SPR(int, 0x150) * 0x170 + (k) * 0x170))

/* a window slot (types.h's Ent128 is a view of it) */
typedef struct {
    int x;              /* 0x000 (-1 = centred) */
    int y;              /* 0x004 (-1 = centred) */
    int z;              /* 0x008 */
    int w;              /* 0x00C (-1 = from the text) */
    int h;              /* 0x010 (-1 = from the text) */
    int tw;             /* 0x014 text width */
    int th;             /* 0x018 text height */
    u8 text[0xFF];      /* 0x01C the laid-out text */
    u8 mt;              /* 0x11B margin top */
    u8 mb;              /* 0x11C margin bottom */
    u8 ml;              /* 0x11D margin left */
    u8 mr;              /* 0x11E margin right */
    u8 st;              /* 0x11F state (0 = off, bit 7 = hidden) */
    u8 res;             /* 0x120 result of the frame */
    u8 pri;             /* 0x121 */
    u8 time;            /* 0x122 */
    u8 lines;           /* 0x123 */
    u8 col;             /* 0x124 text colour */
    u8 f125;            /* 0x125 no input */
    u8 f126;            /* 0x126 */
    u8 pad;             /* 0x127 pad index */
} T1B5Ent;              /* 0x128 */

/* the unit's .bss block D_004E3090 (types.h declares it as the incomplete struct T1B5Work) */
typedef struct T1B5Work {
    T1B5Win a[2];       /* 0x0000 slots 0 / 1, per frame */
    T1B5Pk3 b[2];       /* 0x06E0 slot 3 */
    T1B5Pk2 c[2];       /* 0x0E00 slot 2 */
    T1B5Pk4 d[2];       /* 0x15C0 slot 4 */
    T1B5Sub3 s3;        /* 0x1CA0 D_004E4D30 */
    T1B5Sub4 s4;        /* 0x1FA0 D_004E5030 */
    T1B5Sub s2;         /* 0x2570 D_004E5600 */
    T1B5Ent e[5];       /* 0x2574 */
    u8 fade[4];         /* 0x2B3C D_004E5BCC (T1B5Fade; the unit keeps its own label for it) */
    u8 msg[8];          /* 0x2B40 D_004E5BD0 (T1B5Msg; the same) */
    u8 flag;            /* 0x2B48 D_004E5BD8 the layout flag (batch 208: read as W.flag, a
                           member's load is killed by pointer stores - func_001BB4A0 /
                           func_001B6660; the other functions keep D_004E5BD8[0]) */
    u8 pad2B49[7];
} T1B5Work;             /* 0x2B50 (to the end of the unit's .bss row 0x4E5BE0) */
extern T1B5Work D_004E3090;
#define W D_004E3090

/* the option list D_004E5BD0 */
typedef struct {
    int x;              /* 0x00 */
    int y;              /* 0x04 */
    u8 pad8[8];
    u8 *s;              /* 0x10 */
} T1B5Txt;
typedef struct {
    T1B5Quad *pk;       /* 0x0 */
    u8 n;               /* 0x4 */
    u8 pri;             /* 0x5 */
} T1B5Spr;
typedef struct {
    void *a;            /* 0x0 normal */
    void *b;            /* 0x4 selected */
    u8 kind;            /* 0x8 0 = text (T1B5Txt), 1 = sprites (T1B5Spr) */
} T1B5Item;             /* 0xC */
typedef struct {
    T1B5Item *list;     /* 0x0 */
    u8 n;               /* 0x4 */
    u8 sel;             /* 0x5 */
    u8 c6;              /* 0x6 colour */
    u8 c7;              /* 0x7 colour of the selected one */
} T1B5Msg;              /* 0x8 */
/* reached through a pointer (`lui; addiu` + offsets): a struct view of a byte array, as
   ScenePreBattle.c's lists (a T1B5Msg [] folds the offsets into %lo) */
extern u8 D_004E5BD0[];
#define T1B5_MSG ((T1B5Msg *)D_004E5BD0)

/* the fade D_004E5BCC (types.h: u8 [], D_004E5BCE = alpha; reached through a pointer) */
typedef struct {
    u8 mode;            /* 0 / 1 fade in / out (subtractive), 2 / 3 (additive), 4 = keep */
    u8 b;               /* 1 draw priority */
    u8 alpha;           /* 2 */
    u8 step;            /* 3 */
} T1B5Fade;

extern u8 D_004E5BD8[];             /* .bss layout flag */
extern u64 D_004E3070[];            /* .bss texture pack handle (cmnparts.c CpTex) */
extern u64 D_004E3080[];            /* .bss third texture handle (cmnparts.c CpTex.h[2]) */
extern void *D_0047C0A0[];          /* .bss font.c's FontState.cb */
extern u64 D_00361E70[];            /* .data font 1 (cmnparts.c CpFont) tex */
extern u64 D_00361E78[];            /*        second handle (-1 = none) */
extern u16 D_00361E98[];            /*        cols */
extern u16 D_00361E9A[];            /*        rows */

/* MiniMap.c's flag byte 0x283 of the first map (bit 3: scrolling map) */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 rest : 4;
} T1B5MnFl;
/* MiniMap.c's MnMap, the part read here */
typedef struct {
    u8 pad0[0x24C];
    f32 f24C;           /* 0x24C map height */
} T1B5Mn;

/* font.c's FontRec / FontCtx / FontState, the parts the font callbacks read (func_001B70C0,
   func_001B97C0, func_001BA1F0, func_001BDA90; batch 193, the types of the parked
   func_001B70C0 moved here in batch 209) */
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
    void *f00;          /* 0x00 the caller's argument (slot 2: the window entry T1B5Ent) */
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

/* ---- functions of other units ---- */

int func_001474C0(u8 *s);                       /* font.c: number of lines */
int func_00244330(void);                        /* SeManager.c */
void func_001A9A20(T1B5Pk2 *p, int x, int y, int z, int w, int h, int col);   /* tu_001A9210 */
void func_001AA7E0(T1B5Quad *q, int x, int y, int z, int w, int h, int a);  /* tu_001A9210 */
void func_001A9DE0(u64 *p, int x, int y, int z, int w, int h, int a, int f);  /* tu_001A9210 */
void func_001AA340(u64 *p, int x, int y, int z, int w, int h, int a, int f, int g); /* tu_001A9210 */
int func_0019CEC0(int a, int b, f32 sc);        /* the width of a name (SceneTitle.c) */
/* cmnparts.c (cmnparts.h has them with CpObj * and u16 c; func_001AFF60's two f32 scales sit
   after alpha, as in cmnparts.h since batch 215 - only their place in the list sets the
   scheduling of the argument set-up in func_001BE520, the registers are the same) */
int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col, int alpha, f32 sx, f32 sy, int f,
                  u32 *out);
void func_001AF1F0(void *o, int c, int sel);
void func_001AF330(void *o, int x, int y, int z, int w, int h, int a, int f, int g);
void func_001AF920(void *o);
void func_001AF930(void *o, int a);

/* ---- this unit ---- */

void func_001B5390(int i, u8 *s, int lay);
void func_001B5750(int i, int x, int y, int z);
void func_001B5780(int i, int w, int h);
void func_001B57B0(int i, int t, int b, int l, int r);
static void func_001B57F0(int i);
void func_001AEAF0(void *o, int a, int b, int c, int d, int e, int f, int g, int h); /* cmnparts.h (CpObj *) */
static void func_001B5C00(int i);
static void func_001B5D90(T1B5Win *a);
static void func_001B5E40(T1B5Pk3 *b);
static void func_001B62C0(T1B5Pk2 *c);
static void func_001B6460(T1B5Pk4 *d);
void func_001B6640(int i);
void func_001B6660(int i, int k);
void func_001B6810(int i);
void func_001B68B0(int i);
void func_001B69A0(int i);
static int func_001B6A40(T1B5Ent *e, int i);
static void func_001B6D10(void);
void func_001B70C0(void *c, void *s);           /* font callback */
static void func_001B8CB0(T1B5Ent *e, int i);
void func_001B97C0(void *c, void *s);           /* font callback */
void func_001BA1F0(void *c, void *s);           /* font callback */
static void func_001BABD0(T1B5Ent *e, int i);
static void func_001BAF20(T1B5Ent *e, int i);
static void func_001BB4A0(T1B5Ent *e, int i);
static void func_001BBBA0(T1B5Ent *e, int i);
void func_001BDA90(void *c, void *s);           /* font callback */
static void func_001BE520(T1B5Ent *e, int i);
void func_001BEED0(char *s, int x, int y, int k);
void func_001BEF60(char *s, int *w, int *h);
static void func_001BEFC0(void);
static void func_001BF130(void);
static void func_001BF1E0(void);
void func_001BF250(int f);
void func_001BF340(void);
static void func_001BF370(void);
static void func_001BF3A0(void);
static void func_001BF560(void);
int func_001BF590(int m, int b, int c);
static void func_001BF630(void);
void func_001BF830(void);
void func_001BF860(void);
void func_001BF890(void);

/* the sub-record of slot i (NULL for 0 / 1) */
static inline T1B5Sub *t1b5_sub(int i) {
    T1B5Sub *s = NULL;
    switch (i) {
    case 3:
        s = (T1B5Sub *)&W.s3;
        break;
    case 2:
        s = &W.s2;
        break;
    case 4:
        s = (T1B5Sub *)&W.s4;
        break;
    }
    return s;
}

/* the font texture (cmnparts.c func_001B0B10 has the same test as if / else if; here an inline
   returning from each arm: each arm ends `b join; ld; nop`) */
static inline u64 t1b5_ftex(void) {
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    if (t == -1) {
        return D_00361E70[0];
    }
    if (n != 0) {
        return D_00361E70[0];
    }
    return t;
}

//@ func_001B5390 0x1b5390
void func_001B5390(int i, u8 *s, int lay) {
    T1B5Ent *e = &W.e[i];
    int fit = 0;
    if (e->w == -1) {
        fit = 1;
        e->w = 0x1AC;
    }
    e->lines = func_001474C0(s);
    if (lay) {
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_001475B0(s, e->text, e->w - e->ml - e->mr, &e->tw, &e->th);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        if (fit) {
            e->w = e->tw + e->ml + e->mr;
        }
    } else {
        func_00120C98(e->text, s);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_001471D0(s, &e->tw, &e->th);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        if (fit) {
            e->w = e->tw + e->ml + e->mr;
        }
    }
    if (e->h == -1) {
        e->h = e->th + e->mt + e->mb;
        if (i == 1) {
            e->h += 0x20;
        } else if (i == 2) {
            if (D_004E5BD8[0] == 1) {
                e->y = 0xCC - e->h;
            } else {
                e->y = 0x120 - e->h;
            }
        }
    }
    if (e->x == -1) {
        e->x = (0x200 - e->w) >> 1;
    }
    if (e->y == -1) {
        e->y = (0x180 - e->h) >> 1;
    }
    if (i == 3) {
    } else if (i == 2) {
        if (W.s2.f1 == 0) {
            e->ml = (e->w - e->tw) >> 1;
            if (e->h < e->th + e->mt + e->mb) {
                e->h = e->th + e->mt + e->mb;
            }
        } else if (W.s2.f1 == 1 || W.s2.f1 == 2) {
            e->ml = (e->w - e->tw) >> 1;
        }
    } else if (i == 4) {
        if (W.s4.f5CC == 0) {
            e->ml = 0x10;
            e->mr = 0xC;
            e->w = e->tw + e->ml + e->mr;
            e->h = e->th + e->mt + e->mb;
            e->x = 0x3E;
        } else {
            e->ml = 0xC;
            e->mr = 0x10;
            e->w = e->tw + e->ml + e->mr;
            e->h = e->th + e->mt + e->mb;
            e->x = 0x1C2 - e->w;
        }
    } else if (i == 1) {
        e->w = e->w > 0x1AC ? e->w : 0x1AC;
        e->x = (0x200 - e->w) >> 1;
    }
}

//@ func_001B5750 0x1b5750
void func_001B5750(int i, int x, int y, int z) {
    T1B5Ent *e = &W.e[i];
    e->x = x;
    e->y = y;
    e->z = z;
}

//@ func_001B5780 0x1b5780
void func_001B5780(int i, int w, int h) {
    T1B5Ent *e = &W.e[i];
    e->w = w;
    e->h = h;
}

//@ func_001B57B0 0x1b57b0
void func_001B57B0(int i, int t, int b, int l, int r) {
    T1B5Ent *e = &W.e[i];
    e->mt = t;
    e->mb = b;
    e->ml = l;
    e->mr = r;
}

//@ func_001B57F0 0x1b57f0
static void func_001B57F0(int i) {
    T1B5Ent *e = &W.e[i];
    e->mt = 0xC;
    e->mb = 0xC;
    e->ml = 0x20;
    e->mr = 0x20;
    e->w = -1;
    e->h = -1;
    e->tw = -1;
    e->th = -1;
    e->x = -1;
    e->y = -1;
    e->z = 0;
    e->text[0] = 0;
    e->st = 0;
    e->res = 8;
    e->pri = 5;
    e->time = 0;
    e->lines = 0;
    e->col = 6;
    e->f125 = 0;
    e->f126 = 0;
    e->pad = 0;
    switch (i) {
    case 2:
        e->col = 6;
        W.s2.f0 = 3;
        W.s2.f1 = 0;
        W.s2.f2 = 0x14;
        W.s2.f3 = 0;
        break;
    case 3:
        W.s3.f2E0 = 0;
        W.s3.f2E4 = 0;
        W.s3.f2E8 = 0x298;
        W.s3.f2EA = 0x298;
        W.s3.f2EC = 0x87;
        if (D_004E5BD8[0] == 1) {
            func_001AEAF0(&W.s3, 0x224, 0xA5, 0, 0x20, 0x24, 0x80, 0, 1);
            func_001AEAF0((u8 *)&W.s3 + 0x170, 0x224, 0xA5, 0, 0x20, 0x24, 0x80, 0, 1);
        } else {
            func_001AEAF0(&W.s3, 0x224, 0x92, 0, 0x20, 0x24, 0x80, 0, 1);
            func_001AEAF0((u8 *)&W.s3 + 0x170, 0x224, 0x92, 0, 0x20, 0x24, 0x80, 0, 1);
        }
        W.s3.f2ED = 8;
        W.s3.f2EE = 3;
        W.s3.f2EF = 0;
        W.s3.f2F0 = 0x30;
        break;
    case 4:
        e->col = 6;
        W.s4.f5C0 = 0x298;
        W.s4.f5C2 = 0x298;
        W.s4.f5C4 = 0x298;
        W.s4.f5C6 = 0x298;
        W.s4.f5C8 = 0x87;
        W.s4.f5CA = 0x87;
        W.s4.f5CC = 2;
        W.s4.f5C8 |= 0x8000;
        W.s4.f5CA |= 0x8000;
        if (D_004E5BD8[0] == 1) {
            func_001AEAF0(&W.s4, 0xC, 0xA4, 0, 0x80, 0x32, 0x39, 0, 1);
            func_001AEAF0((u8 *)&W.s4 + 0x170, 0xC, 0xA4, 0, 0x80, 0x32, 0x39, 0, 1);
            func_001AEAF0((u8 *)&W.s4 + 0x2E0, 0x1C2, 0xA4, 0, 0x80, 0x32, 0x39, 1, 1);
            func_001AEAF0((u8 *)&W.s4 + 0x450, 0x1C2, 0xA4, 0, 0x80, 0x32, 0x39, 1, 1);
        } else {
            func_001AEAF0(&W.s4, 0xC, 0xE6, 0, 0x80, 0x32, 0x39, 0, 1);
            func_001AEAF0((u8 *)&W.s4 + 0x170, 0xC, 0xE6, 0, 0x80, 0x32, 0x39, 0, 1);
            func_001AEAF0((u8 *)&W.s4 + 0x2E0, 0x1C2, 0xE6, 0, 0x80, 0x32, 0x39, 1, 1);
            func_001AEAF0((u8 *)&W.s4 + 0x450, 0x1C2, 0xE6, 0, 0x80, 0x32, 0x39, 1, 1);
        }
        break;
    }
}

//@ func_001B5C00 0x1b5c00
static void func_001B5C00(int i) {
    T1B5Ent *e = &W.e[i];
    T1B5Win *a;
    e->st = 0;
    e->res = 0;
    e->text[0] = 0;
    e->pri = 5;
    e->time = 0;
    e->lines = 0;
    e->col = 6;
    e->tw = -1;
    e->th = -1;
    e->pad = 0;
    switch (i) {
    case 0:
    case 1:
        e->mt = 0xC;
        e->mb = 0xC;
        e->ml = 0x20;
        e->mr = 0x20;
        e->w = -1;
        e->h = -1;
        e->x = -1;
        e->y = -1;
        e->z = 0;
        a = &W.a[0];
        a->q[9].xyz0 = 0;
        a->q[9].xyz1 = 0;
        a->q[10].xyz0 = 0;
        a->q[10].xyz1 = 0;
        a = &W.a[1];
        a->q[9].xyz0 = 0;
        a->q[9].xyz1 = 0;
        a->q[10].xyz0 = 0;
        a->q[10].xyz1 = 0;
        break;
    case 2:
        e->col = 6;
        W.s2.f0 = 0;
        W.s2.f1 = 0;
        W.s2.f2 = 0x14;
        W.s2.f3 = 0;
        break;
    case 3:
        W.s3.f2E0 = 0;
        W.s3.f2E4 = 0;
        W.s3.f2E8 = 0x298;
        W.s3.f2EA = 0x298;
        W.s3.f2EC = 0;
        W.s3.f2ED = 8;
        W.s3.f2EE = 3;
        W.s3.f2EF = 0;
        W.s3.f2F0 = 0x30;
        break;
    case 4:
        e->col = 6;
        break;
    }
}

//@ func_001B5D90 0x1b5d90
static void func_001B5D90(T1B5Win *a) {
    int k;
    u64 t = func_00107040(D_004E3070[0], 0x3EF4);
    for (k = 0; k < 9; k++) {
        func_00105910(a->q[k].hdr, t, 0);
    }
    t = func_00107040(D_004E3070[0], 0x3F39);
    func_00105910(a->q[9].hdr, t, 0);
    func_00105910(a->q[10].hdr, t, 0);
}

/* the screen's top-left corner in GS coordinates (SceneLoading.c func_00355150 writes the
   same xyz); the quads start empty with both corners there */
#define T1B5_XYZ_TOP SCE_GS_SET_XYZ(0x7000, -0xE00 / *(int *)0x70000154 + 0x8000, 0xFFFE)

//@ func_001B5E40 0x1b5e40
static void func_001B5E40(T1B5Pk3 *b) {
    T1B5Quad *q;        /* declared before k: b / k / the IV get s3 / s1 / s0 (97.2% the other way) */
    int k;
    func_001056F0(b->strip[0]);
    b->strip[0][3] = SCE_GS_SET_RGBAQ(0xC1, 0xBA, 0xB0, 0x80, 0x3F800000);
    b->strip[0][5] = SCE_GS_SET_RGBAQ(0xC1, 0xBA, 0xB0, 0x80, 0x3F800000);
    b->strip[0][7] = SCE_GS_SET_RGBAQ(0x81, 0x7A, 0x6D, 0x80, 0x3F800000);
    b->strip[0][9] = SCE_GS_SET_RGBAQ(0x81, 0x7A, 0x6D, 0x80, 0x3F800000);
    b->strip[0][4] = 0;
    b->strip[0][6] = 0;
    b->strip[0][8] = 0;
    b->strip[0][10] = 0;
    func_001056F0(b->strip[1]);
    b->strip[1][3] = SCE_GS_SET_RGBAQ(0xC1, 0xBA, 0xB0, 0x80, 0x3F800000);
    b->strip[1][5] = SCE_GS_SET_RGBAQ(0xC1, 0xBA, 0xB0, 0x80, 0x3F800000);
    b->strip[1][7] = SCE_GS_SET_RGBAQ(0x81, 0x7A, 0x6D, 0x80, 0x3F800000);
    b->strip[1][9] = SCE_GS_SET_RGBAQ(0x81, 0x7A, 0x6D, 0x80, 0x3F800000);
    b->strip[1][4] = 0;
    b->strip[1][6] = 0;
    b->strip[1][8] = 0;
    b->strip[1][10] = 0;
    /* members through b (a quad pointer for a[] / e keeps its address in a register) */
    func_00105910(b->a[0].hdr, func_00107040(D_004E3070[0], 0x3F21), 0);
    b->a[0].rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    b->a[0].uv0 = SCE_GS_SET_UV(0x808, 0x988);
    b->a[0].uv1 = SCE_GS_SET_UV(0xE88, 0xB08);
    b->a[0].xyz0 = T1B5_XYZ_TOP;
    b->a[0].xyz1 = T1B5_XYZ_TOP;
    func_00105910(b->a[1].hdr, func_00107040(D_004E3070[0], 0x3F21), 0);
    b->a[1].rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    b->a[1].uv0 = SCE_GS_SET_UV(0xE88, 0x988);
    b->a[1].uv1 = SCE_GS_SET_UV(0xEF8, 0xB08);
    b->a[1].xyz0 = T1B5_XYZ_TOP;
    b->a[1].xyz1 = T1B5_XYZ_TOP;
    for (k = 0; k < 2; k++) {
        q = &b->c[k];
        func_00105910(q->hdr, t1b5_ftex(), 1);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
    func_00105910(b->e.hdr, func_00107040(D_004E3070[0], 0x3F0F), 0);
    b->e.rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    b->e.uv0 = SCE_GS_SET_UV(0x808, 0x748);
    b->e.uv1 = SCE_GS_SET_UV(0x988, 0x988);
    b->e.xyz0 = T1B5_XYZ_TOP;
    b->e.xyz1 = T1B5_XYZ_TOP;
    for (k = 0; k < 4; k++) {
        q = &b->d[k];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EED), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
}

//@ func_001B62C0 0x1b62c0
static void func_001B62C0(T1B5Pk2 *c) {
    u64 t = func_00107040(D_004E3080[0], 0x3F97);
    int k;
    T1B5Quad *q;
    T1B5Tag *g;
    for (k = 0; k < 3; k++) {
        func_001056F0(c->strip[k]);
        func_00105910(c->q1[k].hdr, t, 0);
        func_00105910(c->q2[k].hdr, t, 0);
    }
    t = func_00107040(D_004E3070[0], 0x3EE5);
    q = &c->q1[3];
    func_00105910(q->hdr, t, 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x248, 0x608);
    q->uv1 = SCE_GS_SET_UV(0xC88, 0x748);
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &c->q2[3];
    func_00105910(q->hdr, t, 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x248, 0x608);
    q->uv1 = SCE_GS_SET_UV(0xC88, 0x748);
    q->xyz0 = 0;
    q->xyz1 = 0;
    g = &c->t1;
    func_00105190(g->tag);
    g->f10 = 0x48;
    g->f18 = 0x43;
    g = &c->t2;
    func_00105190(g->tag);
    g->f10 = ((u64)0x80 << 32) | 0x44;
    g->f18 = 0x43;
}

//@ func_001B6460 0x1b6460
static void func_001B6460(T1B5Pk4 *d) {
    int k;
    u64 t0 = func_00107040(D_004E3070[0], 0x3EF3);
    u64 t1 = func_00107040(D_004E3070[0], 0x3F3E);
    u64 t;
    for (k = 0; k < 3; k++) {
        func_00105910(d->f[k].hdr, t1, 0);
    }
    for (k = 0; k < 2; k++) {
        func_00105910(d->a[k].hdr, t0, 0);
        func_00105910(d->b[k].hdr, t0, 0);
    }
    for (k = 0; k < 2; k++) {
        T1B5Quad *q = &d->c[k];
        t = t1b5_ftex();
        func_00105910(q->hdr, t, 1);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->xyz0 = 0;
        q->xyz1 = 0;
        q = &d->e[k];
        t = t1b5_ftex();
        func_00105910(q->hdr, t, 1);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
}

//@ func_001B6640 0x1b6640
void func_001B6640(int i) {
    func_001B6660(i, 0);
}

/* Opens window i. Batch 207 (study 208's fix, was parked at 93.3%): the layout flag as the
   member W.flag keeps slot 3's `e->time = 0` above the flag's load (a pointer store may
   alias a member of the symbol it points into; the incomplete array D_004E5BD8 never). */
static inline f32 t1b5_fmax(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline void t1b5_mapy(int *y) {
    T1B5Mn *m = (T1B5Mn *)D_0058DBA0;
    if (y != NULL) {
        if (((T1B5MnFl *)&D_0058DE23)->b3) {
            *y = 0x98;
        } else {
            *y = 32.0f + t1b5_fmax(100.0f, m->f24C);
        }
    }
}
//@ func_001B6660 0x1b6660
void func_001B6660(int i, int k) {
    T1B5Ent *e = &W.e[i];
    switch (i) {
    case 0:
    case 1:
        e->time = 1;
        break;
    case 2:
        if (t1b5_sub(i)->f1 == 0) {
            e->time = 10;
        } else {
            e->time = 20;
        }
        break;
    case 3:
        func_00244890(0xC, 0, 0, 0x3FFF, 0x1000);
        e->time = 0;
        if (W.flag != 1) {
            t1b5_mapy(&e->y);
        }
        break;
    case 4:
        e->time = 10;
        break;
    }
    e->st = 1;
    e->pad = k;
}


//@ func_001B6810 0x1b6810
void func_001B6810(int i) {
    T1B5Ent *e = &W.e[i];
    switch (i) {
    case 0:
    case 1:
        e->time = 1;
        break;
    case 2:
        e->time = 10;
        break;
    case 3:
        e->time = 0;
        break;
    case 4:
        e->time = 5;
        break;
    }
    e->st = 8;
}

//@ func_001B68B0 0x1b68b0
void func_001B68B0(int i) {
    T1B5Ent *e = &W.e[i];
    switch (i) {
    case 0:
    case 1:
        e->time = e->lines;
        break;
    case 2:
        if (t1b5_sub(i)->f1 == 0) {
            e->time = 10;
        } else {
            e->time = 20;
        }
        break;
    case 3:
        e->time = 10;
        break;
    case 4:
        e->time = e->lines;
        break;
    }
    e->st = 2;
}

//@ func_001B69A0 0x1b69a0
void func_001B69A0(int i) {
    T1B5Ent *e = &W.e[i];
    switch (i) {
    case 0:
    case 1:
        e->time = 1;
        break;
    case 2:
        e->time = 5;
        break;
    case 3:
        e->time = 5;
        break;
    case 4:
        e->time = 5;
        break;
    }
    e->st = 7;
}

/* types.h padn_trig with a (u32) index: the second pad index is computed again, not CSE'd
   with padn_rep's (as t27_padok / t27_padtrig, guide "A loop over the five pads") */
static inline int t1b5_okw(int k) {
    Pad68 *pd = &D_0043FA00[(u32)k];
    if (pd->f64 & 1) {
        return (pd->f65 & 1) == 1;
    }
    return 0;
}
static inline u16 t1b5_trigw(int k) {
    if (t1b5_okw(k)) {
        return D_0043FA00[(u32)k].trig;
    }
    return 0;
}

//@ func_001B6A40 0x1b6a40
static int func_001B6A40(T1B5Ent *e, int i) {
    u16 rep = padn_rep(e->pad);
    u16 trig = t1b5_trigw(e->pad);
    int r;
    if (e->f125) {
        return 0;
    }
    r = 0;
    if (i == 1) {
        if (trig & 0x40) {
            if (e->st == 6) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                r = 5;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                r = 4;
            }
            e->st = 7;
            e->time = 1;
        } else if (trig & 0x10) {
            if (e->st == 5) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            e->st = 6;
            r = 3;
        } else if (rep & 0x2000) {
            if (e->st == 5) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            e->st = 6;
            r = 3;
        } else if (rep & 0x8000) {
            if (e->st == 6) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            e->st = 5;
            r = 3;
        }
    } else if (i == 0) {
        if (trig & 0x40) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            e->st = 7;
            r = 1;
            e->time = 1;
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            e->st = 7;
            r = 2;
            e->time = 1;
        }
    }
    return r;
}

//@ func_001B6D10 0x1b6d10
static void func_001B6D10(void) {
    int i;
    for (i = 0; i < 5; i++) {
        T1B5Ent *e = &W.e[i];
        int trig = padn_trig(e->pad);
        e->res = 0;
        if (e->st == 0 || (e->st & 0x80)) {
            continue;
        }
        e->time -= e->time > 1 ? 1 : e->time;
        if (e->time > 0) {
            if (e->f126 == 1 || ((i == 0 || i == 1) && trig != 0)) {
                e->time = 0;
            } else {
                if (e->st == 8 || e->st == 1) {
                    e->res = 6;
                } else if (e->st == 7 || e->st == 2) {
                    e->res = 7;
                }
                continue;
            }
        }
        if (e->st == 1) {
            if ((i == 0 || i == 1)) {
                e->st = 2;
                e->time = 1;
            } else {
                e->st = 3;
            }
        } else if (e->st == 2) {
            if (i == 1) {
                e->st = 6;
            } else {
                e->st = 4;
                if (i == 2) {
                    if (W.s2.f3 > 0) {
                        e->time = 0xFA;
                    } else {
                        e->time = 0x96;
                    }
                } else if (i == 3) {
                    e->time = 0x96;
                } else if (i == 4) {
                    e->time = 0x78;
                }
            }
        } else if (e->st == 4) {
            if (i == 2) {
                if (W.s2.f1 == 1) {
                    if (func_00244330() == 0) {
                        e->st = 7;
                        e->time = 5;
                    }
                } else {
                    e->st = 7;
                    e->time = 5;
                }
            } else if (i == 3) {
                e->st = 7;
                e->time = 5;
            } else if (i == 4) {
                if (func_00244330() == 0) {
                    e->st = 7;
                    e->time = 5;
                }
            }
        } else if (e->st == 7) {
            if ((i == 0 || i == 1)) {
                e->st = 8;
                e->time = 1;
            } else if (i == 4) {
                e->st = 8;
                e->time = 5;
            } else {
                e->st = 3;
            }
        } else if (e->st == 8) {
            func_001B5C00(i);
            if (i == 2) {
                e->h = -1;
            }
        }
        if ((i == 0 || i == 1) && (e->st == 4 || e->st == 5 || e->st == 6)) {
            e->res = func_001B6A40(e, i);
        }
    }
}

/* the font callbacks' glyph: texture handle and u / v of code in rec (font.c's mode 0,
   func_00144830) */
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
/* a screen y in GS units: 640 / 480 * 448 / 512 */
#define T1B5_SY(y) ((y) * 640 / 480 * 448 / 512)

/* The font callback of the help line (func_001BEED0 sets D_0047C0A0.cb = func_001B70C0): one
   glyph sprite as font.c's mode 0, the two XYZ words through VU0 (t1b5_scr: a copy, + (1792, yo),
   z = 65534 - z, vftoi4, z >>= 4; halved y when D_0039C3C8 == 1). Parked at 94.1% in batches
   193 / 207 (an s-register rotation); matched by study 224's declaration orders, both needed
   together (docs/notes/batch224.md, member 1): the initialised declarations c, code, rec and fs
   LAST, and u declared before v. Applied in batch 223. */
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

//@ func_001B70C0 0x1b70c0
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

/* d = the GS XYZ word of the text point pos (640 x 480): a copy, y * 7 / 6 (halved when
   D_0039C3C8 == 1), then t1b5_scr */
#define T1B5_PT(d)                                      \
    {                                                   \
        QVec q;                                         \
        u64 r;                                          \
        vu0CopyVector(&q, &pos);                        \
        if (D_0039C3C8 == 1) {                          \
            q.y = 0.5f * (f32)(1.1666666f * q.y);       \
            r = t1b5_scr(&q, 1936.0f);                  \
        } else {                                        \
            q.y = (f32)(1.1666666f * q.y);              \
            r = t1b5_scr(&q, 1824.0f);                  \
        }                                               \
        d = r;                                          \
    }

/* the font callback of the text in the windows of slots 0 / 1 */
//@ func_001B75D0 0x1b75d0
static void func_001B75D0(void *cp, void *s)
{
    T1B5FSt *fs = (T1B5FSt *)D_0047C0A0;
    T1B5FCtx *c = cp;
    T1B5Ent *e = &W.e[*(int *)c->f00];
    u32 code = c->code;
    T1B5FRec *rec = c->rec;
    u32 u;
    u32 v;
    u32 n;
    u64 *p;
    f32 k;
    int x;
    int y;
    QVec pos;
    T1B5_GLYPH_UV(rec, code, u, v)
    n = rec->cols * rec->rows;
    p = func_00105C70(t1b5_gtex(rec, code, n), 0);
    p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[8] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, (v << 4) | 8);
    p[11] = SCE_GS_SET_UV((u << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    p[14] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    if (e->st == 2) {
        pos.x = (f32)c->x;
        pos.y = (f32)c->y;
        pos.z = (f32)fs->f1C;
        pos.w = 0.0f;
        T1B5_PT(p[6])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[9])
        pos.x -= (f32)(u32)c->w;
        pos.y += (f32)(u32)c->h;
        T1B5_PT(p[12])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[15])
    } else if (e->st == 7) {
        k = (f32)(u32)e->time;
        x = c->x;
        y = c->y + (int)((f32)(u32)c->h * (1.0f - k));
        pos.x = (f32)x;
        pos.y = (f32)y;
        pos.z = (f32)fs->f1C;
        pos.w = 0.0f;
        T1B5_PT(p[6])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[9])
        pos.x -= (f32)(u32)c->w;
        pos.y += (f32)(u32)c->h * k;
        T1B5_PT(p[12])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[15])
    } else if ((u32)(e->st - 4) < 3) {
        pos.x = (f32)c->x;
        pos.y = (f32)c->y;
        pos.z = (f32)fs->f1C;
        pos.w = 0.0f;
        T1B5_PT(p[6])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[9])
        pos.x -= (f32)(u32)c->w;
        pos.y += (f32)(u32)c->h;
        T1B5_PT(p[12])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[15])
    } else {
        return;
    }
    func_00105D10(p, c->pri);
}

void func_001A9210(u64 *p, int x, int y, int z, int w, int h, int a);   /* tu_001A9210 */

/* the corner words of a sprite (tu_001A9210.c's T1A9_PX / T1A9_PY) and one sprite of quad k of
   the window packet pk: texture tex of the pack D_004E3070, grey 0x80, texel corners u0 / v0 -
   u1 / v1, screen corners xa / ya - xb / yb at depth 0xFFFE - e->z */
#define T1B5_PX(v) (((v) << 4) + 0x7000)
#define T1B5_PY(v) (((v) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000)
#define T1B5_QUAD(k, tex, u0, v0, u1, v1, xa, ya, xb, yb)                 \
    t = func_00107040(D_004E3070[0], tex);                                 \
    p = (u64 *)&pk->q[k];                                                  \
    p[3] = t;                                                              \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);           \
    p[5] = SCE_GS_SET_UV(u0, v0);                                          \
    p[7] = SCE_GS_SET_UV(u1, v1);                                          \
    p[6] = SCE_GS_SET_XYZ(T1B5_PX(xa), T1B5_PY(ya), 0xFFFE - e->z);        \
    p[8] = SCE_GS_SET_XYZ(T1B5_PX(xb), T1B5_PY(yb), 0xFFFE - e->z);

//@ func_001B8CB0 0x1b8cb0
static void func_001B8CB0(T1B5Ent *e, int i) {
    int w;
    int h;
    T1B5Win *pk;
    int mode;
    int col;
    u64 t;
    u64 *p;
    pk = NULL;
    switch (i) {
    case 0:
    case 1:
        pk = &W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = (T1B5Win *)&W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = (T1B5Win *)&W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = (T1B5Win *)&W.d[SPR(int, 0x150)];
        break;
    }
    if (e->st == 1) {
        w = e->w * (1 - e->time);
        h = e->h * (1 - e->time);
        if (e->f126 == 1) {
            w = e->w;
            h = e->h;
        }
    } else if (e->st == 8) {
        w = e->w * e->time;
        h = e->h * e->time;
    } else {
        w = e->w;
        h = e->h;
    }
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    func_001A9210((u64 *)pk, e->x + (e->w - w) / 2, e->y + (e->h - h) / 2, e->z, w, h, 0x80);
    func_00105040(pk, 0x370, e->pri);
    if (e->st == 2 || (u32)(e->st - 4) < 4) {
        D_0047C0A0[0] = (void *)func_001B75D0;
        mode = D_0047C0B8[0];
        D_0047C0B8[0] = 5;
        col = D_0047C0A4[0];
        D_0047C0A4[0] = e->col;
        D_0047C0A8[0] = e->col;
        D_0047C0AC[0] = e->col;
        D_0047C0B0[0] = e->col;
        if (i == 1) {
            func_00146630(e->text, e->x + e->ml, e->y + e->mt, e->pri, &i);
            if (e->st == 5) {
                T1B5_QUAD(9, 0x3F3A, 0x1B48, 8, 0x1FC8, 0x1B8,
                          e->x + w / 2 - 0x4C, T1B5_SY(e->y + h - 0x28),
                          e->x + w / 2 - 4, T1B5_SY(e->y + h - 0x28) + 0x20)
                T1B5_QUAD(10, 0x3F39, 0x1B48, 0x1C8, 0x1FC8, 0x378,
                          e->x + w / 2 + 4, T1B5_SY(e->y + h - 0x28),
                          e->x + w / 2 + 0x4C, T1B5_SY(e->y + h - 0x28) + 0x20)
            } else if (e->st == 6) {
                T1B5_QUAD(9, 0x3F39, 0x1B48, 8, 0x1FC8, 0x1B8,
                          e->x + w / 2 - 0x4C, T1B5_SY(e->y + h - 0x28),
                          e->x + w / 2 - 4, T1B5_SY(e->y + h - 0x28) + 0x20)
                T1B5_QUAD(10, 0x3F3A, 0x1B48, 0x1C8, 0x1FC8, 0x378,
                          e->x + w / 2 + 4, T1B5_SY(e->y + h - 0x28),
                          e->x + w / 2 + 0x4C, T1B5_SY(e->y + h - 0x28) + 0x20)
            }
        } else {
            func_00146630(e->text, e->x + e->ml, e->y + e->mt, e->pri, &i);
        }
        D_0047C0A4[0] = col;
        D_0047C0A8[0] = col;
        D_0047C0AC[0] = col;
        D_0047C0B0[0] = col;
        D_0047C0B8[0] = mode;
    }
}

/* func_001B97C0: the font callback of the windows of slots 0 / 1 (func_001BABD0 sets it): the
   glyph as a four-vertex strip (func_00105C70 / func_00105D10, colour col[0] at every vertex,
   the four UV corners), by e->st the top edge sliding in from the right (2: x + 640 * time /
   10), out to the left and down (7: r = 1 - time / 5, x - 640 * r clamped at -w, the top y +
   h * r) or plain (4) - the bottom edge stays at x, y + h; nothing drawn in any other state.
   func_001BA1F0's form (u32 u / v, `else return;`) at the first compile (92.0%); then three
   orders: case 2 time / 10 first, y before x; case 4 x before y; case 7 the clamp as a
   ternary and c->h in a local read before c->y (the original loads h, then y). Batch 209. */
//@ func_001B97C0 0x1b97c0
void func_001B97C0(void *cp, void *s)
{
    T1B5FSt *fs = (T1B5FSt *)D_0047C0A0;
    T1B5FCtx *c = cp;
    T1B5Ent *e = c->f00;
    u32 code = c->code;
    T1B5FRec *rec = c->rec;
    u32 u;
    u32 v;
    u32 n;
    u64 *p;
    int x;
    int y;
    int t;
    int b;
    int h;
    f32 r;
    T1B5_GLYPH_UV(rec, code, u, v)
    n = rec->cols * rec->rows;
    p = func_00105C70(t1b5_gtex(rec, code, n), 0);
    p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[8] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, (v << 4) | 8);
    p[11] = SCE_GS_SET_UV((u << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    p[14] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    if (e->st == 2) {
        r = (f32)(u32)e->time / 10.0f;
        y = c->y;
        x = c->x;
        t = x + (int)(640.0f * r);
        p[6] = SCE_GS_SET_XYZ(t * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[9] = SCE_GS_SET_XYZ((t + c->w) * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y + c->h) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[15] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y + c->h) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else if (e->st == 7) {
        r = 1.0f - (f32)(u32)e->time / 5.0f;
        x = c->x;
        t = x - (int)(640.0f * r);
        t = t < -c->w ? -c->w : t;
        h = c->h;
        y = c->y;
        b = y + h;
        y = y + (int)((f32)(u32)h * r);
        p[6] = SCE_GS_SET_XYZ(t * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[9] = SCE_GS_SET_XYZ((t + c->w) * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(b) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[15] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(b) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else if (e->st == 4) {
        x = c->x;
        y = c->y;
        p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[9] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y + c->h) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[15] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y + c->h) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else {
        return;
    }
    func_00105D10(p, c->pri);
}

/* func_001BA1F0: the font callback of slot 2's pop-up (func_001BAF20 sets it for st 2 / 7 /
   4; c->f00 is the window entry): the glyph as func_001B70C0, then by e->st the opening (2:
   r = time / 20, growing, alpha 128 * (1 - r)), the closing (7: r = time / 10) or the plain
   sprite (4); nothing drawn in any other state. The y offset subtracts c->w, not c->h, in
   the original. Three forms decided it (92.9% at the first compile, 3 template runs): u / v
   as u32 declared u first (the UV words zero-extend: dsrl32); the default arm `else return;`
   with one call after the chain (the original's two `b` to a shared jal); alpha in a local
   assigned after h (inside the RGBAQ macro the colour bytes and the float constants swap
   registers). Batch 209. */
//@ func_001BA1F0 0x1ba1f0
void func_001BA1F0(void *cp, void *s)
{
    T1B5FSt *fs = (T1B5FSt *)D_0047C0A0;
    T1B5FCtx *c = cp;
    T1B5Ent *e = c->f00;
    u32 code = c->code;
    T1B5FRec *rec = c->rec;
    u32 u;
    u32 v;
    u32 n;
    u64 *p;
    int x;
    int y;
    int w;
    int h;
    int a;
    f32 r;
    T1B5_GLYPH_UV(rec, code, u, v)
    n = rec->cols * rec->rows;
    p = func_00105980(t1b5_gtex(rec, code, n), 0);
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[7] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    x = c->x;
    y = c->y;
    if (e->st == 2) {
        r = (f32)(u32)e->time / 20.0f;
        w = c->w + (int)(r * ((f32)(u32)c->w * r));
        h = c->h + (int)((f32)(u32)c->h * r);
        a = (int)(128.0f * (1.0f - r));
        p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, a, 0x3F800000);
        p[6] = SCE_GS_SET_XYZ((x - (w - c->w) / 2) * 16 + 0x7000, T1B5_SY(y - (h - c->w) / 2) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[8] = SCE_GS_SET_XYZ((w + (x - (w - c->w) / 2)) * 16 + 0x7000, (T1B5_SY(h) + T1B5_SY(y - (h - c->w) / 2)) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else if (e->st == 7) {
        r = (f32)(u32)e->time / 10.0f;
        w = c->w + (int)((f32)(u32)c->w * (1.0f - r * r));
        h = (int)((f32)(u32)c->h * r);
        a = (int)(128.0f * r);
        p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, a, 0x3F800000);
        p[6] = SCE_GS_SET_XYZ((x - (w - c->w) / 2) * 16 + 0x7000, T1B5_SY(y - (h - c->w) / 2) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[8] = SCE_GS_SET_XYZ((w + (x - (w - c->w) / 2)) * 16 + 0x7000, (T1B5_SY(h) + T1B5_SY(y - (h - c->w) / 2)) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else if (e->st == 4) {
        p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, 0x80, 0x3F800000);
        p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[8] = SCE_GS_SET_XYZ((c->w + x) * 16 + 0x7000, (T1B5_SY(c->h) + T1B5_SY(y)) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else {
        return;
    }
    func_00105A20(p, c->pri);
}

//@ func_001BABD0 0x1babd0
static void func_001BABD0(T1B5Ent *e, int i) {
    T1B5Sub *s = t1b5_sub(i);
    T1B5Pk2 *pk = NULL;
    int h;
    int w;
    int k;
    switch (i) {
    case 0:
    case 1:
        pk = (T1B5Pk2 *)&W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = (T1B5Pk2 *)&W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = &W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = (T1B5Pk2 *)&W.d[SPR(int, 0x150)];
        break;
    }
    if (e->st == 1 || e->st == 2) {
        h = e->h * (10 - e->time) / 10;
        w = e->w;
    } else if (e->st == 8) {
        h = e->h * e->time / 10;
        w = e->w;
    } else {
        h = e->h;
        w = e->w;
    }
    func_001A9A20(pk, e->x, e->y + (e->h - h), e->z, w, h, s->f0);
    for (k = 0; k < 4; k++) {
        pk->q1[k].xyz0 = 0;
        pk->q1[k].xyz1 = 0;
        pk->q2[k].xyz0 = 0;
        pk->q2[k].xyz1 = 0;
    }
    func_00105040(pk, 0x3E0, e->pri);
    if (e->st == 2 || e->st == 7 || e->st == 4) {
        int mode;
        int col;
        D_0047C0A0[0] = (void *)func_001B97C0;
        mode = D_0047C0B8[0];
        D_0047C0B8[0] = 5;
        col = D_0047C0A4[0];
        D_0047C0A4[0] = e->col;
        D_0047C0A8[0] = e->col;
        D_0047C0AC[0] = e->col;
        D_0047C0B0[0] = e->col;
        func_00146630(e->text, e->x + e->ml, e->y + e->mt, e->pri, (int *)e);
        D_0047C0A4[0] = col;
        D_0047C0A8[0] = col;
        D_0047C0AC[0] = col;
        D_0047C0B0[0] = col;
        D_0047C0B8[0] = mode;
    }
}

/* the draw of slot 2 in the pop-up style (func_001BABD0's sibling; batch 193): the box grows
   in from 96 % alpha while opening (st 1 / 2), shrinks out (st 7 / 8), and in st 4 a second box
   (q2) swells out from it over 20 frames (s->f2). `s->f2 = 0` is the LAST statement of the
   opening case (it kills e->w / e->h for the join, which reloads them: first: 86%); in every
   case w, h, a in that order (the order of the temps' registers; perm of 216). The time is
   converted as a u32 (the sign-test form of cvt.s.w). */
//@ func_001BAF20 0x1baf20
static void func_001BAF20(T1B5Ent *e, int i) {
    T1B5Sub *s = t1b5_sub(i);
    T1B5Pk2 *pk = NULL;
    int w;
    int h;
    int a;
    f32 r;
    int k;
    switch (i) {
    case 0:
    case 1:
        pk = (T1B5Pk2 *)&W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = (T1B5Pk2 *)&W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = &W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = (T1B5Pk2 *)&W.d[SPR(int, 0x150)];
        break;
    }
    if (e->st == 1 || e->st == 2) {
        r = (f32)(u32)e->time / 20.0f;
        w = e->w + (int)(r * ((f32)e->w * r));
        h = e->h + (int)((f32)e->h * r);
        a = (int)(96.0f * (1.0f - r));
        s->f2 = 0;
    } else if (e->st == 7 || e->st == 8) {
        r = (f32)(u32)e->time / 10.0f;
        w = e->w + (int)((f32)e->w * (1.0f - r * r));
        h = (int)((f32)e->h * r);
        a = (int)(96.0f * r);
    } else {
        w = e->w;
        a = 0x60;
        h = e->h;
    }
    func_001AA7E0(pk->q1, e->x - (w - e->w) / 2, e->y - (h - e->h) / 2, e->z, w, h, a);
    if (e->st == 4 && s->f2 < 0x14) {
        s->f2++;
        r = (f32)(u32)s->f2 / 20.0f;
        w = e->w + (int)(0.5f * (f32)e->w * r);
        h = e->h;
        a = (int)(64.0f * (1.0f - r));
        func_001AA7E0(pk->q2, e->x - (w - e->w) / 2, e->y, e->z, w, h, a);
    } else {
        for (k = 0; k < 3; k++) {
            pk->q2[k].xyz0 = 0;
            pk->q2[k].xyz1 = 0;
        }
    }
    pk->q1[3].xyz0 = 0;
    pk->q1[3].xyz1 = 0;
    pk->q2[3].xyz0 = 0;
    pk->q2[3].xyz1 = 0;
    for (k = 0; k < 3; k++) {
        pk->strip[k][4] = 0;
        pk->strip[k][6] = 0;
        pk->strip[k][8] = 0;
        pk->strip[k][10] = 0;
    }
    func_00105040(pk, 0x3E0, e->pri);
    if (e->st == 2 || e->st == 7 || e->st == 4) {
        int mode;
        int col;
        D_0047C0A0[0] = (void *)func_001BA1F0;
        mode = D_0047C0B8[0];
        D_0047C0B8[0] = 5;
        col = D_0047C0A4[0];
        D_0047C0A4[0] = e->col;
        D_0047C0A8[0] = e->col;
        D_0047C0AC[0] = e->col;
        D_0047C0B0[0] = e->col;
        func_00146F10(e->text, e->x + e->ml, e->y + e->mt, 0x1B0, e->h, e->pri, (int)e);
        D_0047C0A4[0] = col;
        D_0047C0A8[0] = col;
        D_0047C0AC[0] = col;
        D_0047C0B0[0] = col;
        D_0047C0B8[0] = mode;
    }
}

/* the arrow of slot 2's pop-up (batch 193): func_001BAF20, then one sprite in quad 3 of q1
   (moved up 0x14 when the text has a line break), and in st 4 a second one in q2[3] over the
   swelling box. Three forms decided it (first run 76.6%): the sub-record switch written out
   with s declared before pk (t1b5_sub()'s own local is numbered after pk: a2 / a3 swapped);
   the screen y as T1B5_SY(...) in each word, no local (`SY(h) + SY(y)` / `SY(y) + SY(0x14)`);
   and both reads of the layout flag as the member W.flag (batch 207, study 208's fix; batch
   193 had a volatile view for the second read) - the original reloads it after the q1
   stores: a member's load is killed by pointer stores, the incomplete array is not.
   (T1B5_SY is defined above func_001B70C0 since batch 209.) */
//@ func_001BB4A0 0x1bb4a0
static void func_001BB4A0(T1B5Ent *e, int i) {
    int nl;
    int k;
    int y;
    int w;
    int h;
    T1B5Sub *s;
    T1B5Pk2 *pk;
    int x;
    int a;
    f32 r;
    u64 *p;
    nl = 0;
    for (k = 0; e->text[k] != 0; k++) {
        if (e->text[k] == '\n') {
            nl = 1;
            break;
        }
    }
    func_001BAF20(e, i);
    s = NULL;
    switch (i) {
    case 3:
        s = (T1B5Sub *)&W.s3;
        break;
    case 2:
        s = &W.s2;
        break;
    case 4:
        s = (T1B5Sub *)&W.s4;
        break;
    }
    pk = NULL;
    switch (i) {
    case 0:
    case 1:
        pk = (T1B5Pk2 *)&W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = (T1B5Pk2 *)&W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = &W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = (T1B5Pk2 *)&W.d[SPR(int, 0x150)];
        break;
    }
    if (e->st == 1 || e->st == 2) {
        r = (f32)(u32)e->time / 20.0f;
        w = (int)(164.0f * r * r) + 0xA4;
        h = (int)(20.0f * r) + 0x14;
        a = (int)(128.0f * (1.0f - r));
    } else if (e->st == 7 || e->st == 8) {
        r = (f32)(u32)e->time / 10.0f;
        w = (int)(164.0f * (1.0f - r * r)) + 0xA4;
        h = (int)(20.0f * r);
        a = (int)(128.0f * r);
    } else {
        w = 0xA4;
        h = 0x14;
        a = 0x60;
    }
    x = 0x18 - (w - 0xA4) / 2;
    if (W.flag == 1) {
        y = 0xB4 - (h - 0x14) / 2;
    } else {
        y = 0xF0 - (h - 0x14) / 2;
    }
    if (nl) {
        y -= 0x14;
    }
    p = (u64 *)&pk->q1[3];
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - e->z);
    p[8] = SCE_GS_SET_XYZ((w + x) * 16 + 0x7000, (T1B5_SY(h) + T1B5_SY(y)) * 8 + 0x7900, 0xFFFE - e->z);
    if (e->st == 4 && s->f2 < 0x14) {
        r = (f32)(u32)s->f2 / 20.0f;
        w = (int)(82.0f * r) + 0xA4;
        a = (int)(64.0f * (1.0f - r));
        x = 0x18 - (w - 0xA4) / 2;
        if (W.flag == 1) {
            y = 0xB4;
        } else {
            y = 0xF0;
        }
        if (nl) {
            y -= 0x14;
        }
        p = (u64 *)&pk->q2[3];
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - e->z);
        p[8] = SCE_GS_SET_XYZ((w + x) * 16 + 0x7000, (T1B5_SY(y) + T1B5_SY(0x14)) * 8 + 0x7900, 0xFFFE - e->z);
    } else {
        pk->q2[3].xyz0 = 0;
        pk->q2[3].xyz1 = 0;
    }
}

extern u8 *D_00361E88[];            /* .data font 1's glyph widths (cmnparts.h) */
/* cmnparts.c; the two f32 scales stand before out (the order of the argument set-up), as in
   func_001AFF60 */
int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, f32 sx, f32 sy, int e, u32 *out);

/* a map object D_0058DBA0[2] (MiniMap.c's MnMap), the part read here */
typedef struct {
    u8 pad000[0x240];
    f32 f240;           /* 0x240 zoom */
    f32 f244;           /* 0x244 = f240 / 500 */
    f32 f248;
    f32 f24C;
    f32 f250;           /* 0x250 screen x */
    f32 f254;           /* 0x254 screen y */
    f32 f258;           /* 0x258 view centre */
    f32 f25C;           /* 0x25C */
    u8 pad260[0x283 - 0x260];
    T1B5MnFl fl;        /* 0x283 */
    u8 pad284[0x290 - 0x284];
} T1B5Map;              /* 0x290 */
#define T1B5_MAP ((T1B5Map *)D_0058DBA0)

/* a corner word: screen x, y scaled to GS lines */
#define T1B5_XY(x, sy) SCE_GS_SET_XYZ((x) * 16 + 0x7000, (sy) * 8 + 0x7900, 0xFFFE - e->z)

/* slot 3's map point (the unit's T1B5Sub3 has the two words as int) */
#define T1B5_FX (*(f32 *)&s->f2E0)
#define T1B5_FZ (*(f32 *)&s->f2E4)

/* strip k: the line from the map point (s->f2E0, s->f2E4) to the window, cleared when the
   map is hidden, there is no point or (scrolling map) it lies outside the view; F = the map's
   flags, l = a name for the strip */
#define T1B5_LINE(k, l, F) { \
    u64 *l = pk->strip[k]; \
    if ((F).b0 || (F).b2) { \
        l[4] = 0; \
        l[6] = 0; \
        l[8] = 0; \
        l[10] = 0; \
    } else if (!(0.0f <= T1B5_FX) || !(0.0f <= T1B5_FZ)) { \
        l[4] = 0; \
        l[6] = 0; \
        l[8] = 0; \
        l[10] = 0; \
    } else { \
        T1B5Map *m = &T1B5_MAP[k]; \
        if ((F).b3) { \
            p.x = 0.0f + m->f258 - 500.0f * (40.0f * m->f240); \
            p.y = 0.0f + m->f258 + 500.0f * (40.0f * m->f240); \
            p.z = 0.0f + m->f25C - 500.0f * (20.0f * m->f240); \
            p.w = 0.0f + m->f25C + 500.0f * (20.0f * m->f240); \
            if (p.x <= T1B5_FX && p.y >= T1B5_FX && p.z <= T1B5_FZ && p.w >= T1B5_FZ) { \
                p.x = 0.0f + m->f250 + T1B5_FX * m->f244; \
                p.y = 0.0f + m->f254 - T1B5_FZ * m->f244; \
                l[4] = T1B5_XY((int)p.x, T1B5_SY((int)p.y)); \
                l[6] = T1B5_XY((int)(1.0f + p.x), T1B5_SY((int)p.y)); \
                l[8] = T1B5_XY(x + 0x16, T1B5_SY(y)); \
                l[10] = T1B5_XY(x + 0x1A, T1B5_SY(y)); \
            } else { \
                l[4] = 0; \
                l[6] = 0; \
                l[8] = 0; \
                l[10] = 0; \
            } \
        } else { \
            p.x = 0.0f + m->f250 + T1B5_FX * m->f244; \
            p.y = 0.0f + m->f254 - T1B5_FZ * m->f244; \
            l[4] = T1B5_XY((int)p.x, T1B5_SY((int)p.y)); \
            l[6] = T1B5_XY((int)(1.0f + p.x), T1B5_SY((int)p.y)); \
            l[8] = T1B5_XY(x + 0x16, T1B5_SY(y)); \
            l[10] = T1B5_XY(x + 0x1A, T1B5_SY(y)); \
        } \
    } \
}

/* the icon in front of the text: texture 0x3EE3 + tex, texel corners (u0, 0x74) - (u1, 0x98) */
#define T1B5_ICON(tex, u0, u1) \
    t = (tex); \
    q->hdr[3] = func_00107040(D_004E3070[0], t + 0x3EE3); \
    q->uv0 = SCE_GS_SET_UV(u0, 0x748); \
    q->uv1 = SCE_GS_SET_UV(u1, 0x988); \
    q->xyz0 = T1B5_XY(x + 0xA, T1B5_SY(y - 0xF)); \
    q->xyz1 = T1B5_XY(x + 0x22, T1B5_SY(y - 0xF) + 0x2A);

/* Draws the plate of slot 3 (the side line): an icon or a portrait, then one glyph, a name or a
   number of up to four digits, sliding in at the right edge, and on each mini-map the line from
   the plate to its map point */
//@ func_001BBBA0 0x1bbba0
static void func_001BBBA0(T1B5Ent *e, int i) {
    T1B5Pk3 *pk;
    int d;
    T1B5Sub3 *s;
    int n;
    int face;
    int num;
    int k;
    int t;
    int j;
    int w;
    int x;
    int y;
    int col;
    int xx;
    T1B5Quad *q;
    QVec p;
    pk = NULL;
    switch (i) {
    case 0:
    case 1:
        pk = (T1B5Pk3 *)&W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = &W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = (T1B5Pk3 *)&W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = (T1B5Pk3 *)&W.d[SPR(int, 0x150)];
        break;
    }
    s = NULL;
    switch (i) {
    case 3:
        s = &W.s3;
        break;
    case 2:
        s = (T1B5Sub3 *)&W.s2;
        break;
    case 4:
        s = (T1B5Sub3 *)&W.s4;
        break;
    }
    face = 0;
    switch (s->f2ED) {
    case 0:
    case 6:
    case 7:
        n = 0x28;
        break;
    case 5:
        d = 1;
        num = s->f2EF * 0x32;
        for (k = 0; k < 4; k++) {
            num /= 10;
            if (num == 0) {
                break;
            }
            d++;
        }
        n = d * 16 + 0x24;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        face = 1;
        n = 0x48;
        break;
    }
    switch (s->f2ED) {
    case 0:
    case 6:
    case 7:
        if (s->f2F0 + 0x297 >= 0x2C8) {
            t = 0;
        } else {
            t = 16.0f * D_00361E88[0][s->f2F0 + 0x297] / 20.0f;
        }
        e->tw = t;
        e->x = 0x1F0 - t - n;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        t = func_0019CEC0((u16)s->f2E8, (u16)s->f2EA, 16.0f);
        e->tw = t;
        e->x = 0x1F0 - t - n;
        break;
    }
    w = e->tw + n + 0x10;
    if (w < 0x68) {
        w = 0x68;
    }
    if (e->st == 2) {
        x = e->x + (int)((f32)(u32)e->time / 10.0f * (f32)w);
        y = e->y;
    } else if (e->st == 7) {
        x = e->x + (int)((1.0f - (f32)(u32)e->time / 5.0f) * (f32)w);
        y = e->y;
    } else if (e->st == 4) {
        x = e->x;
        y = e->y;
    } else {
        return;
    }
    T1B5_LINE(0, l0, *(T1B5MnFl *)&D_0058DE23)
    if (D_004E5BD8[0] == 1) {
        T1B5_LINE(1, l1, T1B5_MAP[1].fl)
    }
    q = &pk->a[0];
    q->xyz0 = T1B5_XY(x, T1B5_SY(y));
    q->xyz1 = T1B5_XY(x + 0x68, T1B5_SY(y) + 0x1C);
    pk->a[1].xyz0 = T1B5_XY(x + 0x68, T1B5_SY(y));
    pk->a[1].xyz1 = T1B5_XY(x + w, T1B5_SY(y) + 0x1C);
    switch (s->f2EE) {
    case 0:
        col = 3;
        break;
    case 1:
        col = 1;
        break;
    case 2:
        col = 4;
        break;
    }
    p.x = (f32)(x + n);
    p.y = (f32)(y + 4);
    p.z = 0.0f;
    p.w = 0.0f;
    switch (s->f2ED) {
    case 0:
    case 6:
    case 7:
        j = func_001B04F0(pk->c[0].hdr, s->f2F0, &p, col, 0x80, 16.0f, 16.0f, 1, NULL);
        for (k = j; k < 2; k++) {
            pk->c[k].xyz0 = 0;
            pk->c[k].xyz1 = 0;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        j = func_001AFF60(pk->c[0].hdr, (u16)s->f2E8, (u16)s->f2EA, &p.x, col, 0x80, 16.0f, 16.0f, 1,
                          NULL);
        for (k = j; k < 2; k++) {
            pk->c[k].xyz0 = 0;
            pk->c[k].xyz1 = 0;
        }
        break;
    }
    for (k = 0; k < 4; k++) {
        pk->d[3 - k].xyz0 = 0;
        pk->d[3 - k].xyz1 = 0;
    }
    q = &pk->e;
    switch (s->f2ED) {
    case 0:
        T1B5_ICON(s->f2EE + 0x34, 0x808, 0x988)
        break;
    case 1:
        T1B5_ICON(0x37, 0x988, 0xB08)
        break;
    case 2:
        T1B5_ICON(s->f2EE + 0x31, 0xB08, 0xC88)
        break;
    case 3:
    case 6:
        T1B5_ICON(s->f2EE + 0x3B, 0xC88, 0xE08)
        break;
    case 4:
    case 7:
        T1B5_ICON(s->f2EE + 0x38, 0xE08, 0xF88)
        break;
    case 5:
        xx = x + 0xA + d * 16;
        q->hdr[3] = func_00107040(D_004E3070[0], 0x3EF2);
        q->uv0 = SCE_GS_SET_UV(8, 0x748);
        q->uv1 = SCE_GS_SET_UV(0x388, 0xA48);
        q->xyz0 = T1B5_XY(xx, T1B5_SY(y));
        q->xyz1 = T1B5_XY(xx + 0x1C, T1B5_SY(y) + 0x1C);
        num = s->f2EF * 0x32;
        xx -= 0x10;
        for (k = 0; k < d; k++) {
            int g = num % 10;
            int u = g % 5 * 0x28 + 0xC8;
            int v = g / 5 * 0x30;
            T1B5Quad *h;
            int z;
            num /= 10;
            h = &pk->d[3 - k];
            z = 0xFFFE - e->z;
            h->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            h->uv0 = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
            h->uv1 = SCE_GS_SET_UV(((u + 0x28) << 4) | 8, ((v + 0x30) << 4) | 8);
            h->xyz0 = SCE_GS_SET_XYZ(T1B5_PX(xx), T1B5_PY(T1B5_SY(y)), z);
            h->xyz1 = SCE_GS_SET_XYZ(T1B5_PX(xx + 0x14), T1B5_PY(T1B5_SY(y) + 0x1C), z);
            xx -= 0x10;
        }
        break;
    }
    func_00105040(pk, 0x390, e->pri);
    if (face && s->f2EC != 0x87) {
        void *o = T1B5_OBJ(s, 0);
        func_001AF1F0(o, s->f2EC, 1);
        ((u64 *)o)[0x2A] = T1B5_XY(x + 0x24, T1B5_SY(e->y - 0xF));
        ((u64 *)o)[0x2C] = T1B5_XY(x + 0x44, T1B5_SY(e->y - 0xF) + 0x2A);
        func_001AF930(o, e->pri);
    }
}

/* func_001BDA90: the font callback of slot 4's side box text (func_001BE520 sets it as
   D_0047C0A0[0]): the glyph strip of func_001B97C0, drawn plain in st 2 once
   lines - time reaches c->n (the character count shown so far; unsigned compare), in st 4..6
   (one unsigned range test), and in st 7 squeezed toward the bottom (r = time / 5: the top at
   y + h * (1 - r), the bottom h * r below it); nothing in any other state. func_001B97C0's
   form matched at the first compile with r computed before c->x is read (12 versions: the
   range as `(u32)(e->st - 4) < 3`, the count test as `... < (u32)c->n` then return). Batch 209. */
//@ func_001BDA90 0x1bda90
void func_001BDA90(void *cp, void *s)
{
    T1B5FSt *fs = (T1B5FSt *)D_0047C0A0;
    T1B5FCtx *c = cp;
    T1B5Ent *e = c->f00;
    u32 code = c->code;
    T1B5FRec *rec = c->rec;
    u32 u;
    u32 v;
    u32 n;
    u64 *p;
    int x;
    int y;
    f32 r;
    T1B5_GLYPH_UV(rec, code, u, v)
    n = rec->cols * rec->rows;
    p = func_00105C70(t1b5_gtex(rec, code, n), 0);
    p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[8] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, (v << 4) | 8);
    p[11] = SCE_GS_SET_UV((u << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    p[14] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    if (e->st == 2) {
        if ((u32)(e->lines - e->time) < (u32)c->n) {
            return;
        }
        x = c->x;
        y = c->y;
        p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[9] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y + c->h) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[15] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y + c->h) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else if (e->st == 7) {
        r = (f32)(u32)e->time / 5.0f;
        x = c->x;
        y = c->y + (int)((f32)(u32)c->h * (1.0f - r));
        p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[9] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y + (int)((f32)(u32)c->h * r)) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[15] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y + (int)((f32)(u32)c->h * r)) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else if ((u32)(e->st - 4) < 3) {
        x = c->x;
        y = c->y;
        p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[9] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, T1B5_SY(y + c->h) * 8 + 0x7900, 0xFFFE - fs->f1C);
        p[15] = SCE_GS_SET_XYZ((x + c->w) * 16 + 0x7000, T1B5_SY(y + c->h) * 8 + 0x7900, 0xFFFE - fs->f1C);
    } else {
        return;
    }
    func_00105D10(p, c->pri);
}

/* slot 4's side box (func_001BEFC0 case 4): the two names of the sub-record (f5C2 / f5C0 on the
   left at x 74, f5C6 / f5C4 right-aligned to 438; func_001AFF60 glyph quads c / e, the unused
   ones hidden) on a bar (func_001AA340, a / b) as wide as the name + 0x36, the swelling frame
   (func_001A9DE0, f: st 1 grows over 10 frames, st 8 shrinks over 5; from the right edge when
   f5CC is set), the packet, the two portraits (the cmnparts objects of the sub-record, glyph
   f5C8 / f5CA, bit 15 = none) and in st 2 / 7 / 4 the text with func_001BDA90 as the font
   callback. Batch 207, first draft 73.9%; four forms decided it: the hide loops with their own
   counter from n and a quad pointer (`q = &pk->c[k]`, 88.1% -> 96.3%); the second x through a
   u32 local (`uw = func_0019CEC0(..); p.x = 438.0f - uw`, the constant loaded before the
   conversion); func_001AFF60 declared with the two f32 scales after alpha (the prototype above;
   their place only moves the scheduling of the argument set-up, 98.2%); and the font
   state saved in the order col, the four colours, mode, B8 = 5 (a 1260-order sweep). */
//@ func_001BE520 0x1be520
static void func_001BE520(T1B5Ent *e, int i) {
    T1B5Sub4 *s;
    T1B5Pk4 *pk;
    QVec p;
    u32 w;
    int n;
    int t;
    int k;
    void *o;
    T1B5Quad *q;
    u32 uw;
    s = NULL;
    switch (i) {
    case 3:
        s = (T1B5Sub4 *)&W.s3;
        break;
    case 2:
        s = (T1B5Sub4 *)&W.s2;
        break;
    case 4:
        s = &W.s4;
        break;
    }
    pk = NULL;
    switch (i) {
    case 0:
    case 1:
        pk = (T1B5Pk4 *)&W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = (T1B5Pk4 *)&W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = (T1B5Pk4 *)&W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = &W.d[SPR(int, 0x150)];
        break;
    }
    p.z = 0.0f;
    p.w = 0.0f;
    if (!(s->f5C8 & 0x8000)) {
        p.x = 74.0f;
        if (D_004E5BD8[0] == 1) {
            p.y = 172.0f;
        } else {
            p.y = 238.0f;
        }
        n = func_001AFF60(pk->c[0].hdr, s->f5C2, s->f5C0, &p.x, 5, 0x80, 16.0f, 16.0f, 1, &w);
        for (k = n; k < 2; k++) {
            q = &pk->c[k];
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
        w += 0x36;
        if (D_004E5BD8[0] == 1) {
            func_001AA340(pk->a[0].hdr, 0x32, 0xAA, 0, w, 0x18, 0x80, 1, 0);
        } else {
            func_001AA340(pk->a[0].hdr, 0x32, 0xEC, 0, w, 0x18, 0x80, 1, 0);
        }
    } else {
        pk->a[0].xyz0 = 0;
        pk->a[0].xyz1 = 0;
        pk->a[1].xyz0 = 0;
        pk->a[1].xyz1 = 0;
        pk->c[0].xyz0 = 0;
        pk->c[0].xyz1 = 0;
        pk->c[1].xyz0 = 0;
        pk->c[1].xyz1 = 0;
    }
    if (!(s->f5CA & 0x8000)) {
        uw = func_0019CEC0(s->f5C6, s->f5C4, 16.0f);
        p.x = 438.0f - uw;
        if (D_004E5BD8[0] == 1) {
            p.y = 172.0f;
        } else {
            p.y = 238.0f;
        }
        n = func_001AFF60(pk->e[0].hdr, s->f5C6, s->f5C4, &p.x, 5, 0x80, 16.0f, 16.0f, 1, &w);
        for (k = n; k < 2; k++) {
            q = &pk->e[k];
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
        w += 0x36;
        if (D_004E5BD8[0] == 1) {
            func_001AA340(pk->b[0].hdr, 0x1CE - w, 0xAA, 0, w, 0x18, 0x80, 0, 0);
        } else {
            func_001AA340(pk->b[0].hdr, 0x1CE - w, 0xEC, 0, w, 0x18, 0x80, 0, 0);
        }
    } else {
        pk->b[0].xyz0 = 0;
        pk->b[0].xyz1 = 0;
        pk->b[1].xyz0 = 0;
        pk->b[1].xyz1 = 0;
        pk->e[0].xyz0 = 0;
        pk->e[0].xyz1 = 0;
        pk->e[1].xyz0 = 0;
        pk->e[1].xyz1 = 0;
    }
    if (e->st == 1) {
        t = e->w * (10 - e->time) / 10;
    } else if (e->st == 8) {
        t = e->w * e->time / 5;
    } else {
        t = e->w;
    }
    if (s->f5CC == 0) {
        func_001A9DE0(pk->f[0].hdr, e->x, e->y, e->z, t, e->h, 0x80, 1);
    } else {
        func_001A9DE0(pk->f[0].hdr, e->x + (e->w - t), e->y, e->z, t, e->h, 0x80, 0);
    }
    func_00105040(pk, 0x370, e->pri);
    o = T1B5_OBJ(s, 0);
    if (!(s->f5C8 & 0x8000)) {
        func_001AF1F0(o, s->f5C8 & ~0x8000, 1);
        if (D_004E5BD8[0] == 1) {
            func_001AF330(o, 0xC, 0xA4, 0, 0x32, 0x39, 0x80, 0, 1);
        } else {
            func_001AF330(o, 0xC, 0xE6, 0, 0x32, 0x39, 0x80, 0, 1);
        }
        func_001AF930(o, e->pri);
    } else {
        func_001AF920(o);
    }
    o = T1B5_OBJ(s, 2);
    if (!(s->f5CA & 0x8000)) {
        func_001AF1F0(o, s->f5CA & ~0x8000, 1);
        if (D_004E5BD8[0] == 1) {
            func_001AF330(o, 0x1C2, 0xA4, 0, 0x32, 0x39, 0x80, 1, 1);
        } else {
            func_001AF330(o, 0x1C2, 0xE6, 0, 0x32, 0x39, 0x80, 1, 1);
        }
        func_001AF930(o, e->pri);
    } else {
        func_001AF920(o);
    }
    if (e->st == 2 || e->st == 7 || e->st == 4) {
        int mode;
        int col;
        D_0047C0A0[0] = (void *)func_001BDA90;
        col = D_0047C0A4[0];
        D_0047C0A4[0] = e->col;
        D_0047C0A8[0] = e->col;
        D_0047C0AC[0] = e->col;
        D_0047C0B0[0] = e->col;
        mode = D_0047C0B8[0];
        D_0047C0B8[0] = 5;
        func_00146630(e->text, e->x + e->ml, e->y + e->mt, e->pri, (int *)e);
        D_0047C0B8[0] = mode;
        D_0047C0A4[0] = col;
        D_0047C0A8[0] = col;
        D_0047C0AC[0] = col;
        D_0047C0B0[0] = col;
    }
}

//@ func_001BEED0 0x1beed0
void func_001BEED0(char *s, int x, int y, int k) {
    f32 w = D_0047C0C0[0];
    int mode = D_0047C0B8[0];
    D_0047C0B8[0] = 5;
    D_0047C0A0[0] = (void *)func_001B70C0;
    D_0047C0C0[0] = 512.0f * w / 640.0f;
    func_00146630(s, x, y, k, NULL);
    D_0047C0B8[0] = mode;
    D_0047C0C0[0] = w;
}

//@ func_001BEF60 0x1bef60
void func_001BEF60(char *s, int *w, int *h) {
    f32 sw = D_0047C0C0[0];
    D_0047C0C0[0] = 512.0f * sw / 640.0f;
    func_001471D0(s, w, h);
    D_0047C0C0[0] = sw;
}

//@ func_001BEFC0 0x1befc0
static void func_001BEFC0(void) {
    int i;
    for (i = 0; i < 5; i++) {
        T1B5Ent *e = &W.e[i];
        if (e->st != 0 && !(e->st & 0x80)) {
            switch (i) {
            case 0:
            case 1:
                func_001B8CB0(e, i);
                break;
            case 2: {
                u8 f = t1b5_sub(i)->f1;
                if (f == 0) {
                    func_001BABD0(e, i);
                } else if (f == 1) {
                    func_001BAF20(e, i);
                } else if (f == 2) {
                    func_001BB4A0(e, i);
                }
                break;
            }
            case 3:
                func_001BBBA0(e, i);
                break;
            case 4:
                func_001BE520(e, i);
                break;
            }
        }
    }
}

//@ func_001BF130 0x1bf130
static void func_001BF130(void) {
    int k;
    for (k = 0; k < 2; k++) {
        func_001B5D90(&W.a[k]);
        func_001B5E40(&W.b[k]);
        func_001B62C0(&W.c[k]);
        func_001B6460(&W.d[k]);
    }
    for (k = 0; k < 5; k++) {
        func_001B57F0(k);
    }
    func_001BF250(D_004E2F70[0] & 2);
}

//@ func_001BF1E0 0x1bf1e0
static void func_001BF1E0(void) {
    int i;
    for (i = 0; i < 5; i++) {
        func_001B5C00(i);
    }
}

//@ func_001BF220 0x1bf220
void func_001BF220(void) {
    func_001BF1E0();
    func_001BF130();
}

//@ func_001BF250 0x1bf250
void func_001BF250(int f) {
    D_004E5BD8[0] = f != 0;
    func_001B57B0(3, 4, 4, 0x28, 0x10);
    func_001B5780(3, 0x98, 0x18);
    if (D_004E5BD8[0] == 1) {
        func_001B5750(3, 0x200, 0xB4, 0);
    } else {
        func_001B5750(3, 0x200, 0xA1, 0);
    }
    func_001B57B0(4, 6, 6, 0x10, 0xC);
    if (D_004E5BD8[0] == 1) {
        func_001B5750(4, 0x3E, 0xC4, 0);
    } else {
        func_001B5750(4, 0x3E, 0x106, 0);
    }
}

//@ func_001BF340 0x1bf340
void func_001BF340(void) {
    T1B5Msg *m = T1B5_MSG;
    m->c6 = 5;
    m->list = NULL;
    m->c7 = 1;
    m->n = 0;
    m->sel = 0;
}

//@ func_001BF370 0x1bf370
static void func_001BF370(void) {
    T1B5Msg *m = T1B5_MSG;
    m->c6 = 5;
    m->list = NULL;
    m->c7 = 1;
    m->n = 0;
    m->sel = 0;
}

/* draws the option list D_004E5BD0: a text in the colour of its state (the four font colour
   words saved and restored), or a list of sprite packets */
//@ func_001BF3A0 0x1bf3a0
static void func_001BF3A0(void) {
    T1B5Msg *m = T1B5_MSG;
    int i;
    for (i = 0; i < m->n; i++) {
        T1B5Item *it = &m->list[i];
        switch (it->kind) {
        case 0: {
            int col;
            if (i == m->sel) {
                T1B5Txt *t = it->b;
                col = D_0047C0A4[0];
                D_0047C0A4[0] = m->c7;
                D_0047C0A8[0] = m->c7;
                D_0047C0AC[0] = m->c7;
                D_0047C0B0[0] = m->c7;
                func_00146630(t->s, t->x, t->y, 5, NULL);
            } else {
                T1B5Txt *t;
                int c = m->c6;
                col = D_0047C0A4[0];
                D_0047C0A4[0] = c;
                D_0047C0A8[0] = c;
                D_0047C0AC[0] = c;
                D_0047C0B0[0] = c;
                t = it->a;
                func_00146630(t->s, t->x, t->y, 5, NULL);
            }
            D_0047C0A4[0] = col;
            D_0047C0A8[0] = col;
            D_0047C0AC[0] = col;
            D_0047C0B0[0] = col;
            break;
        }
        case 1: {
            T1B5Spr *p;
            int j;
            if (i == m->sel) {
                p = it->b;
            } else {
                p = it->a;
            }
            for (j = 0; j < p->n; j++) {
                func_00105A20(p->pk[j].hdr, p->pri);
            }
            break;
        }
        }
    }
}

//@ func_001BF560 0x1bf560
static void func_001BF560(void) {
    D_004E5BCC[0] = 1;
    D_004E5BCC[1] = 6;
    D_004E5BCC[2] = 0;
    D_004E5BCC[3] = 0;
}

//@ func_001BF590 0x1bf590
int func_001BF590(int m, int b, int c) {
    u8 *f = D_004E5BCC;
    int busy = 1;
    if (!ready_4E5BCE()) {
        busy = 0;
        if ((u8)m != 4) {
            f[0] = (s8)m;
        }
        f[3] = c;
        f[1] = b;
    } else if ((u8)m == 4) {
        f[3] = c;
        f[1] = b;
        f[2] = 0;
    } else {
        if ((u8)m != 4) {
            f[0] = (s8)m;
        }
        f[3] = c;
        f[1] = b;
    }
    return !busy;
}


//@ func_001BF630 0x1bf630
static void func_001BF630(void) {
    T1B5Fade *f = (T1B5Fade *)D_004E5BCC;
    u64 al;
    int v;
    switch (f->mode) {
    case 0:
        v = f->alpha + f->step;
        if (v < 0xFF) {
            f->alpha = v;
        } else {
            f->alpha = 0xFF;
        }
        al = ((u64)f->alpha << 32) | 0x62;
        break;
    case 1:
        v = f->alpha - f->step;
        if (v < 0) {
            v = 0;
        }
        f->alpha = v;
        al = ((u64)f->alpha << 32) | 0x62;
        break;
    case 2:
        v = f->alpha + f->step;
        if (v < 0xFF) {
            f->alpha = v;
        } else {
            f->alpha = 0xFF;
        }
        al = ((u64)f->alpha << 32) | 0x68;
        break;
    case 3:
        v = f->alpha - f->step;
        if (v < 0) {
            v = 0;
        }
        f->alpha = v;
        al = ((u64)f->alpha << 32) | 0x68;
        break;
    }
    if (f->alpha != 0) {
        u64 *p = func_00105510();
        u64 *a = func_001051D0();
        u64 *b = func_001051D0();
        a[2] = al;
        a[3] = 0x43;
        func_00105310(a, f->b);
        p[4] = SCE_GS_SET_XYZ(0x7000, 0x7200, 0xFFFF);
        p[5] = SCE_GS_SET_XYZ(0x9000, 0x8E00, 0xFFFF);
        p[3] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, f->alpha, 0x3F800000);
        func_001055B0(p, f->b);
        b[2] = ((u64)0x80 << 32) | 0x44;
        b[3] = 0x43;
        func_00105310(a, f->b);
    }
}

//@ func_001BF830 0x1bf830
void func_001BF830(void) {
    D_004E5BD8[0] = 0;
    func_001BF130();
    func_001BF340();
    func_001BF560();
}

//@ func_001BF860 0x1bf860
void func_001BF860(void) {
    func_001BF1E0();
    func_001BF370();
}

//@ func_001BF890 0x1bf890
void func_001BF890(void) {
    if (!(D_004E2F70[0] & 0x200)) {
        func_001B6D10();
        func_001BF3A0();
        func_001BEFC0();
        func_001BF630();
    }
}
