/* tu_00250FD0: written from scratch in staging (batch 166), promoted in batch 167. The file map's row
   0x250FD0-0x254C10 (30 functions); boundary: docs/notes/batch166.md, "Unit boundary".
   Status: 30 of 30 match (the last four in batch 313, from study 334).

   The battle HUD's floating markers, drawn into the per-frame packet buffers
   D_00583100.buf[2] (= D_005833E0[SPR 0x150] for the frame being built; T250Buf):
   - 61 gauge records (T250Bar, 0x170): the life bar of an officer / unit over its head (a
     Gouraud strip, a textured fill, two digit packets of cmnparts' func_001AFF60);
     func_00254AB0 runs them each frame through func_00254A10 / func_00254440.
   - 10 item records (T250Item, 0x390): the name of an item a player picked up
     (func_002513E0, called by ItemModel.c), shown for 120 frames over the player
     (func_002525D0 -> func_00252440 -> func_002520D0 -> func_002515F0 / func_00251A80).
   - 2 player records (T250Side, 0x250, seven quads): short-lived icons over a player or the
     unit it targets (func_002526A0 / 252940 / 252D40 / 253490 / 2535C0 set a request,
     func_00253AD0 draws it).
   The state of all three is D_005833E8 (T250St). func_00250FD0 / func_00251250 project a
   character's head / a point to the screen through the camera D_0039C4C0 and test it
   against the screen (ModelSugo6.c's func_002E6190 with other bounds).

   Data: .data 0x36C3B0-0x36C568 (the texture rectangles D_0036C3B0 u16[0x1C][3], the item
   textures D_0036C460, the glyph rows D_0036C480 u8[][7], D_0036C550 u8[6][4]) stays extern
   (game data, only read). .rodata D_00377CD0 (the side colours, shared with cmnparts'
   neighbours) extern. .bss D_005833E8 (T250St) is used only by this unit but lies in the
   file map's StgTexture.c row; D_00583100 / D_005833E0 are shared with tu_001FEBA0 and
   others. */

#include "common.h"
#include "types.h"          /* Chara D_00484350, Big4E5BE0 D_004E5BE0, Unit88, Rec240 D_004C4130, D_0039C4C0, D_004E2F70, D_004E18F0, func_00107040 */
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "vu0.h"
#include "tu_00250FD0.h"     /* this unit's functions other units call (batch 167) */

/* ---- types ---- */

/* textured sprite (MiniMap.c's MnQuad): texture header (func_00105910; hdr[3] = the
   texture), RGBAQ, ST / XYZ2 twice */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 ST */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 ST */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} T250Quad;             /* 0x50 */

/* GIF tag (func_00105190) and one A+D pair: the scissor */
typedef struct {
    u64 tag[2];         /* 0x00 */
    u64 sc;             /* 0x10 SCISSOR value */
    u64 reg;            /* 0x18 0x41 (SCISSOR_2) */
} T250Hdr;              /* 0x20 */

/* Gouraud strip (func_001056F0): four RGBAQ / XYZ2 pairs */
typedef struct {
    u64 hdr[3];         /* 0x00 */
    struct {
        u64 rgbaq;
        u64 xyz;
    } v[4];             /* 0x18 */
    u64 pad58;
} T250Strip;            /* 0x60 */

/* a gauge over an officer (func_00254790) */
typedef struct {
    T250Hdr h;          /* 0x000 */
    T250Strip bar;      /* 0x020 the background */
    T250Quad fill;      /* 0x080 texture 0x3F24, the side's colour */
    T250Quad num[2];    /* 0x0D0 the digits (func_001AFF60) */
} T250Bar;              /* 0x170 */

/* an item name (func_00252270) */
typedef struct {
    T250Hdr h;          /* 0x000 */
    T250Quad a[2];      /* 0x020 texture 0x3EE4 */
    T250Quad b[5];      /* 0x0C0 texture 0x3EE5 */
    T250Quad c[4];      /* 0x250 texture 0x3EE6: the level */
} T250Item;             /* 0x390 */

/* a player's icons (func_00253700) */
typedef struct {
    T250Hdr h;          /* 0x000 */
    T250Quad q[7];      /* 0x020 */
} T250Side;             /* 0x250 */

/* one frame's packet buffer */
typedef struct {
    T250Bar bar[61];    /* 0x0000 */
    T250Item item[10];  /* 0x57B0 */
    T250Side side[2];   /* 0x7B50 */
    T250Hdr end;        /* 0x7FF0 */
} T250Buf;              /* 0x8010 */

/* the HUD block at 0x583100 (other units use the rest) */
typedef struct {
    u8 pad000[0x2E0];
    T250Buf *buf[2];    /* 0x2E0 the two frames' buffers (= D_005833E0) */
} T250Hud;

/* a player's icon request */
typedef struct {
    u8 a[2];            /* +0 per player: the character / argument, 0xFF = none */
    u8 t[2];            /* +2 per player: frames left */
} T250Req;

/* the unit's state D_005833E8 */
typedef struct {
    int n;              /* 0x00 gauges written this frame (mod 61) */
    int cnt[2];         /* 0x04 gauges written into each buffer */
    int time[10];       /* 0x0C item frames shown, -1 = none */
    u8 kind[10];        /* 0x34 item kind, 0x1D = none */
    u8 lv[10];          /* 0x3E level, 6 = none */
    u8 chara[10];       /* 0x48 the player's character, 0xFF = none */
    u8 f52;             /* 0x52 1 while request 3 / 4 runs */
    u8 f53;             /* 0x53 1 = the item list is locked */
    T250Req e[5];       /* 0x54 */
} T250St;               /* 0x68 */

/* the officer record a unit record points to (+0x68) */
typedef struct {
    u16 id;             /* 0x00 name id, < 0x298 = a named officer */
    u16 f2;             /* 0x02 */
    u8 pad04[0x24];
    u32 f28;            /* 0x28 flags: 2 = show the name */
} T250Off;

/* a D_004E5BE0.e[] record (Obj4F5940, 0xC0) */
typedef struct {
    u8 pad00[0x10];
    Unit88 *f10;        /* 0x10 the unit (f79 = side) */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x50];
    T250Off *f68;       /* 0x68 */
    u8 pad6C[0x14];
    s16 f80;            /* 0x80 the gauge's cap */
    s16 f82;            /* 0x82 the gauge's value */
    u8 pad84[0x34];
    u32 fB8;            /* 0xB8 flags */
    u8 padBC[4];
} T250E;                /* 0xC0 */
#define T250_E(i) ((T250E *)&D_004E5BE0.e[i])

/* the 1-bit flags of Chara byte 0x198 (types.h names b198_0 / b198_1 only) */
typedef struct {
    s8 b0 : 1;
    s8 b1 : 1;
    s8 b2 : 1;
    s8 b3 : 1;
    s8 b4 : 1;
    s8 b5 : 1;
    s8 b6 : 1;          /* hidden from player 1's view */
    s8 b7 : 1;          /* hidden from player 2's view */
} T250Bits;
#define T250_B198(c) ((T250Bits *)((u8 *)(c) + 0x198))

typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T250IVec;

/* cmnparts' font state (cmnparts.c CpFont): the texture handles */
typedef struct {
    u64 tex;            /* 0x00 */
    u64 tex2;           /* 0x08 -1 = none */
} T250Font;

/* ---- data ---- */

extern T250Hud D_00583100;
extern T250Buf *D_005833E0[];      /* = D_00583100.buf; no size: not gp-relative */
extern T250St D_005833E8;
extern u16 D_0036C3B0[][3];      /* .data: per glyph {s, t, width} in texels */
extern u8 D_0036C460[];          /* .data: per item kind, the texture (0x3EE3 + n) */
extern u8 D_0036C480[][7];       /* .data: per item kind, the glyphs of a[2] and b[5] */
extern u8 D_0036C550[][4];       /* .data: per level, the glyphs of c[4] */
extern u8 D_00377CD0[][4];       /* .rodata: the side colours (tu_001AD7E0, tu_001FEBA0) */
extern u64 D_004E3070[];         /* .bss texture pack handle (cmnparts.c CpTex) */
extern T250Font D_00361E70;
extern u64 D_00361E78[];
extern u16 D_00361E98[];
extern u16 D_00361E9A[];

/* ---- other units' functions ---- */

void *func_0014FBE0(int m, u8 k);          /* tu_00147B30: a model's bone matrix k */
int func_0019CEC0(int a, int b, f32 sc);    /* the width of a name (SceneTitle.c) */
int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col, int alpha, f32 sx, f32 sy, int f,
                  u32 *out);                  /* cmnparts.h (the same order there since
                                               batch 215) */

/* ---- this unit's functions ---- */

static int func_00250FD0(int k, QVec *out, Chara *c, f32 h);
static int func_00251560(int a, int b);    /* static (batch 171): its one caller, func_00251A80,
                                               keeps x / y and five constants in $f0..$f12 across it */
static void func_002515F0(int i, T250St *s, T250Buf *b);
static int func_00251A80(int k, int i, Chara *c, T250St *s, T250Buf *b);
static void func_002520D0(int k, int i, T250St *s, T250Buf *b);
static void func_00252440(int i, int k);
static void func_002526C0(int i, u8 ch, u8 t);
static void func_00252AB0(int i, u8 ch, u8 t);
static void func_00252D60(int i, u8 ch, u8 t);
static int func_00252FC0(int i, Chara *c, int t, int f);
static void func_002534C0(int i, u8 ch, u8 t);
static void func_002535F0(int i, u8 ch, u8 t);
static void func_00253D10(u16 a, u16 b, QVec *pos, int col, u8 al);
static void func_00254090(int side, int v, int cap, QVec *pos, u8 al);
static void func_00254440(int k, int e);
static void func_00254790(T250Bar *r);
static void func_00254A10(int k);

/* ---- helpers ---- */

/* GS ST word from two float locals' bits (MiniMap.c MN_ST / MN_ST2) */
#define T250_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))
#define T250_ST2(a, b) (s = (a), t = (b), T250_ST(s, t))

/* the scissor of view k: 0 / 1 = the upper / lower half (split screen), 2 = full */
#define T250_SC_P1 SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x6F)
#define T250_SC_P2 SCE_GS_SET_SCISSOR(0, 0x1FF, 0x70, 0xDF)
#define T250_SC_ALL SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0xDF)

/* abs.s into another register (StgTexture's / ModelSugo6.c's fabsf_ee) */
static inline f32 t250_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
static inline f32 t250_fmax(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* player i's icon block in buffer b: the original's accessor (an inline call puts the
   buffer first in the addu; &b->side[i] written out puts the index first) */
static inline T250Side *t250_side(T250Buf *b, int i) {
    return &b->side[i];
}

/* view-space clip test against w (ModelSugo6.c sg_clip_out) */
static inline int t250_clip_out(QVec *v) {
    if (!(v->x <= v->w) || v->x < -v->w) {
        return 1;
    }
    if (!(v->y <= v->w) || v->y < -v->w) {
        return 1;
    }
    if (!(v->z <= v->w) || v->z < -v->w) {
        return 1;
    }
    return 0;
}

/* ---- functions ---- */

/* the screen point h above character c's bone 10 (its head) in view k (0 / 1 = player 1 /
   2 when the screen is split); 0 = hidden from that view or off screen */
//@ func_00250FD0 0x250FD0
static int func_00250FD0(int k, QVec *out, Chara *c, f32 h) {
    QVec t;
    void *m;
    if (c->f118 >= 0x3C) {
        return 0;
    }
    if (!c->f11C) {
        return 0;
    }
    if (k == 0) {
        if (T250_B198(c)->b6) {
            return 0;
        }
    } else if (k == 1) {
        if (T250_B198(c)->b7) {
            return 0;
        }
    }
    out->x = 0.0f;
    out->y = -h;
    out->z = 0.0f;
    out->w = 0.0f;
    t.x = 0.0f;
    t.y = 0.0f;
    t.z = 0.0f;
    t.w = 1.0f;
    m = func_0014FBE0(c->f11C, 10);
    vu0ApplyMatrix(&t, m, &t);
    vu0AddVector(out, out, &t);
    vu0CopyVector(&t, out);
    vu0ApplyMatrix(&t, (u8 *)D_0039C4C0 + 0xC0, &t);
    if (t250_clip_out(&t)) {
        return 0;
    }
    vu0ApplyMatrix(out, (u8 *)D_0039C4C0 + 0x100, out);
    vu0ScaleVector(out, out, 1.0f / out->w);
    if (256.0f < t250_fabs(out->x - 2048.0f)) {
        return 0;
    }
    return !(112.0f < t250_fabs(out->y - 2048.0f));
}

/* the screen point of pos; 0 = off screen (PartsSugo6.c) */
//@ func_00251250 0x251250
int func_00251250(QVec *out, QVec *pos) {
    QVec t;
    vu0CopyVector(&t, pos);
    vu0ApplyMatrix(&t, (u8 *)D_0039C4C0 + 0xC0, &t);
    if (t250_clip_out(&t)) {
        return 0;
    }
    vu0ApplyMatrix(out, (u8 *)D_0039C4C0 + 0x100, pos);
    vu0ScaleVector(out, out, 1.0f / out->w);
    if (256.0f < t250_fabs(out->x - 2048.0f)) {
        return 0;
    }
    return !(112.0f < t250_fabs(out->y - 2048.0f));
}

/* item kind picked up by character ch at level lv (ItemModel.c): into the first free slot,
   else over the oldest; split screen: slots 0..4 and a copy in 5..9. Kind 0x1C locks the
   list and drops every other item that is not shown yet */
//@ func_002513E0 0x2513E0
void func_002513E0(int ch, int kind, int lv) {
    T250St *const s = &D_005833E8;
    int i;
    int j;
    int best;
    int n;
    n = 10;
    if (D_004E2F70[0] & 2) {
        n = 5;
    }
    if (s->f53 == 1) {
        return;
    }
    for (i = 0; i < n; i++) {
        if (s->chara[i] == 0xFF) {
            break;
        }
    }
    if (n <= i) {
        best = 0;
        i = 0;
        for (j = 0; j < n; j++) {
            if (best < s->time[j]) {
                best = s->time[j];
                i = j;
            }
        }
    }
    if (i < n) {
        s->chara[i] = ch;
                s->kind[i] = kind;
                s->time[i] = 0;
                s->lv[i] = lv;
        if (*(volatile u32 *)D_004E2F70 & 2) {   /* read again: volatile (batch 167) */
            s->time[i + 5] = s->time[i];
                        s->kind[i + 5] = s->kind[i];
                        s->lv[i + 5] = s->lv[i];
                        s->chara[i + 5] = s->chara[i];
        }
        if (kind == 0x1C) {
            s->f53 = 1;
            for (j = 0; j < 10; j++) {
                if (s->kind[j] != 0x1C && s->time[j] == 0) {
                    s->chara[j] = 0xFF;
                    s->kind[j] = 0x1D;
                    s->lv[j] = 6;
                }
            }
        }
    }
}

/* the alpha of an item name at frame a of its 120, starting at frame b */
//@ func_00251560 0x251560
static int func_00251560(int a, int b) {
    if (a < b) {
        return 0;
    }
    if (a > 0x66) {
        return (0x78 - a) * 128 / 18;
    }
    if (b + 0x12 < a) {
        return 0x80;
    }
    return (a - b) * 128 / 18;
}

/* the texture coordinates of item i's name: a[2] / b[5] glyphs of its kind, c[4] of its level */
#define T250_GLYPH(q, g) \
    { \
        u16 *r = D_0036C3B0[g]; \
        u = (f32)(int)r[0] / 512.0f; \
        v = (f32)(int)r[1] / 256.0f; \
        (q)->uv0 = T250_ST(u, v); \
        u = (f32)(r[0] + r[2]) / 512.0f; \
        if ((g) < 0xD) { \
            v = (f32)(r[1] + 0x10) / 256.0f; \
        } else { \
            v = (f32)(r[1] + 0x14) / 256.0f; \
        } \
        (q)->uv1 = T250_ST(u, v); \
    }

//@ func_002515F0 0x2515f0
static void func_002515F0(int i, T250St *s, T250Buf *b) {
    f32 u;
    f32 v;
    int j;
    int g;
    T250Quad *q;
    int kind = s->kind[i];
    int lv = s->lv[i];
    for (j = 0; j < 2; j++) {
        g = D_0036C480[kind][j];
        q = &b->item[i].a[j];
        q->hdr[3] = func_00107040(D_004E3070[0], D_0036C460[kind] + 0x3EE3);
        if (g < 0x1C) {
            T250_GLYPH(q, g);
        } else {
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
    for (j = 0; j < 5; j++) {
        g = D_0036C480[kind][j + 2];
        q = &b->item[i].b[j];
        q->hdr[3] = func_00107040(D_004E3070[0], D_0036C460[kind] + 0x3EE3);
        if (g < 0x1C) {
            T250_GLYPH(q, g);
        } else {
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
    if (lv < 6) {
        for (j = 0; j < 4; j++) {
            g = D_0036C550[lv][j];
            q = &b->item[i].c[j];
            q->hdr[3] = func_00107040(D_004E3070[0], 0x3EE5);
            T250_GLYPH(q, g);
        }
    } else {
        for (j = 0; j < 4; j++) {
            q = &b->item[i].c[j];
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
}

/* item i's name in view k over character c: a[2] (the kind's glyphs; glyph 0x19 drawn 1.4
   times as large) from x = -46 / -50 / -40 by kind, then b[5] from x = 10 (0 for kinds
   0x17-0x1A; 18 lower for other kinds) and c[4] (the level) after b; it rises 100 in over its
   first 48 frames and fades in / out with func_00251560 (batch 171) */
//@ func_00251A80 0x251a80
static int func_00251A80(int k, int i, Chara *c, T250St *s, T250Buf *b) {
    u8 kind = s->kind[i];
    int lv = s->lv[i];
    int tm = s->time[i];
    f32 y0 = c->f114->f80.y;
    f32 h = 0.3f * y0;
    int al;
    int j;
    int g;
    T250Quad *q;
    f32 x;
    f32 y;
    f32 sc;
    f32 wd;
    QVec w;
    QVec v;
    T250IVec p0;
    T250IVec p1;
    T250IVec p2;
    T250IVec p3;
    T250IVec p4;
    T250IVec p5;
    if (tm < 48) {
        h = h - 100.0f + 100.0f * (f32)tm / 48.0f;
    }
    if (!func_00250FD0(k, &w, c, h)) {
        return 0;
    }
    if (kind >= 0x10 && kind < 0x17) {
        x = -46.0f;
    } else if (kind >= 0x17 && kind < 0x1B) {
        x = -50.0f;
    } else {
        x = -40.0f;
    }
    y = -30.0f;
    al = func_00251560(tm, 6);
    for (j = 0; j < 2; j++) {
        q = &b->item[i].a[j];
        g = D_0036C480[kind][j];
        if (g == 0x19) {
            sc = 1.4f;
        } else {
            sc = 1.0f;
        }
        if (g < 0x1C) {
            u16 *r = D_0036C3B0[g];
            vu0CopyVector(&v, &w);
            v.x = v.x + x;
            v.y = v.y + 1.1666666f * (0.5f * y);
            vu0FTOI4Vector(&p0, &v);
            v.y = v.y + 1.1666666f * 10.0f * sc;
            p0.z >>= 4;
            q->xyz0 = SCE_GS_SET_XYZ(p0.x, p0.y, p0.z);
            wd = (f32)(int)r[2] * sc;
            v.x = v.x + wd;
            x = x + wd;
            vu0FTOI4Vector(&p1, &v);
            p1.z >>= 4;
            q->xyz1 = SCE_GS_SET_XYZ(p1.x, p1.y, p1.z);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
        }
    }
    x = 10.0f;
    if (kind >= 0x10 && kind < 0x17) {
        y = -30.0f;
    } else if (kind >= 0x17 && kind < 0x1B) {
        x = 0.0f;
    } else {
        y = -12.0f;
    }
    al = func_00251560(tm, 0x12);
    for (j = 0; j < 5; j++) {
        q = &b->item[i].b[j];
        g = D_0036C480[kind][j + 2];
        if (g < 0x1C) {
            u16 *r = D_0036C3B0[g];
            vu0CopyVector(&v, &w);
            v.x = v.x + x;
            v.y = v.y + 1.1666666f * (0.5f * y);
            vu0FTOI4Vector(&p2, &v);
            v.y = v.y + 1.1666666f * 10.0f;
            p2.z >>= 4;
            q->xyz0 = SCE_GS_SET_XYZ(p2.x, p2.y, p2.z);
            wd = (f32)(int)r[2];
            v.x = v.x + wd;
            x = x + wd;
            vu0FTOI4Vector(&p3, &v);
            p3.z >>= 4;
            q->xyz1 = SCE_GS_SET_XYZ(p3.x, p3.y, p3.z);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
        }
    }
    if (lv < 6) {
        for (j = 0; j < 4; j++) {
            q = &b->item[i].c[j];
            g = D_0036C550[lv][j];
            if (g < 0x1C) {
                u16 *r = D_0036C3B0[g];
                vu0CopyVector(&v, &w);
                v.x = v.x + x;
                v.y = v.y + 1.1666666f * (0.5f * y);
                vu0FTOI4Vector(&p4, &v);
                v.y = v.y + 1.1666666f * 10.0f;
                p4.z >>= 4;
                q->xyz0 = SCE_GS_SET_XYZ(p4.x, p4.y, p4.z);
                wd = (f32)(int)r[2];
                v.x = v.x + wd;
                x = x + wd;
                vu0FTOI4Vector(&p5, &v);
                p5.z >>= 4;
                q->xyz1 = SCE_GS_SET_XYZ(p5.x, p5.y, p5.z);
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
            }
        }
    }
    return 1;
}

/* one item name per frame: set up on its first two frames, then drawn; cleared when the
   player is off screen or after 120 frames */
static inline u64 t250_scissor(int k) {
    if (k == 0) {
        return T250_SC_P1;
    } else if (k == 1) {
        return T250_SC_P2;
    } else {
        return T250_SC_ALL;
    }
}

//@ func_002520D0 0x2520d0
static void func_002520D0(int k, int i, T250St *s, T250Buf *b) {
    Chara *c = &D_00484350[s->chara[i]];
    if (s->time[i] < 2) {
        T250Hdr *h = &b->item[i].h;
        h->sc = t250_scissor(k);
        h->reg = 0x41;
        func_002515F0(i, s, b);
    }
    if (!func_00251A80(k, i, c, s, b)) {
        s->chara[i] = 0xFF;
        s->kind[i] = 0x1D;
        s->lv[i] = 6;
    } else if (++s->time[i] >= 0x78) {
        s->chara[i] = 0xFF;
        s->kind[i] = 0x1D;
        s->lv[i] = 6;
    }
}

/* clear the item list and set up its packets in both buffers */
/* Parked at 94.0% in batches 166 / 167 (the b[] loop's counter against its compiler-made
   pointer IV); matched by study 224 (docs/notes/batch224.md, scan): ONE counter k for the a[] and
   b[] loops (and c[]) - the b[] loop's counter is then a later web, numbered after the IV, and
   takes the lower register as in the original. Applied in batch 223. */
//@ func_00252270 0x252270
void func_00252270(void) {
    T250St *const s = &D_005833E8;
    int k;
    int j;
    int i;
    s->f52 = 0;
    s->f53 = 0;
    for (i = 0; i < 10; i++) {
        s->chara[i] = 0xFF;
        s->kind[i] = 0x1D;
        s->time[i] = -1;
        s->lv[i] = 6;
        for (j = 0; j < 2; j++) {
            T250Buf *b = D_00583100.buf[j];
            T250Hdr *h = &b->item[i].h;
            T250Quad *q;
            func_00105190(h->tag);
            h->sc = T250_SC_ALL;
            h->reg = 0x41;
            for (k = 0; k < 2; k++) {
                q = &b->item[i].a[k];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE4), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            for (k = 0; k < 5; k++) {
                q = &b->item[i].b[k];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE5), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            for (k = 0; k < 4; k++) {
                q = &b->item[i].c[k];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE6), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
        }
    }
}

/* item slot i in view k */
//@ func_00252440 0x252440
static void func_00252440(int i, int k) {
    T250St *const s = &D_005833E8;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    if (s->chara[i] == 0xFF) {
        if (s->time[i] != -1) {
            int j;
            s->time[i] = -1;
            for (j = 0; j < 2; j++) {
                T250Item *it = &D_00583100.buf[j]->item[i];
                int m;
                it->h.sc = T250_SC_ALL;
                it->h.reg = 0x41;
                for (m = 0; m < 2; m++) {
                    it->a[m].xyz0 = 0;
                    it->a[m].xyz1 = 0;
                }
                for (m = 0; m < 5; m++) {
                    it->b[m].xyz0 = 0;
                    it->b[m].xyz1 = 0;
                }
                for (m = 0; m < 4; m++) {
                    it->c[m].xyz0 = 0;
                    it->c[m].xyz1 = 0;
                }
            }
        }
    } else {
        Chara *c = &D_00484350[s->chara[i]];
        if (!c->f11C || !c->b198_1) {
            s->chara[i] = 0xFF;
            s->time[i] = 0;
        } else {
            func_002520D0(k, i, s, b);
        }
    }
}

/* the item names of this frame (tu_001FEBA0) */
//@ func_002525D0 0x2525D0
void func_002525D0(void) {
    T250St *const s = &D_005833E8;
    int i;
    s->f53 = 0;
    if (s->f52 == 1) {
        return;
    }
    if (D_004E2F70[0] & 2) {
        D_0039C4C0 = &D_004C4130[0];
        for (i = 0; i < 5; i++) {
            func_00252440(i, 0);
        }
        D_0039C4C0 = &D_004C4130[1];
        for (i = 5; i < 10; i++) {
            func_00252440(i, 1);
        }
    } else {
        for (i = 0; i < 10; i++) {
            func_00252440(i, 2);
        }
    }
}

/* request 0 for player i: icon over character k for 12 frames (StateBattle.c) */
//@ func_002526A0 0x2526A0
void func_002526A0(int i, int k) {
    T250St *const s = &D_005833E8;
    s->e[0].a[i] = k;
    s->e[0].t[i] = 12;
}

/* hide quad n (and m) of player i's icons in both buffers */
#define T250_HIDE(i, n)                     \
    {                                       \
        T250Buf *b_ = hud->buf[0];          \
        t250_side(b_, i)->q[n].xyz0 = 0;          \
        t250_side(b_, i)->q[n].xyz1 = 0;          \
        b_ = hud->buf[1];                   \
        t250_side(b_, i)->q[n].xyz0 = 0;          \
        t250_side(b_, i)->q[n].xyz1 = 0;          \
    }
#define T250_HIDE2(i, n, m)                 \
    {                                       \
        T250Buf *b_ = hud->buf[0];          \
        t250_side(b_, i)->q[n].xyz0 = 0;          \
        t250_side(b_, i)->q[n].xyz1 = 0;          \
        t250_side(b_, i)->q[m].xyz0 = 0;          \
        t250_side(b_, i)->q[m].xyz1 = 0;          \
        b_ = hud->buf[1];                   \
        t250_side(b_, i)->q[n].xyz0 = 0;          \
        t250_side(b_, i)->q[n].xyz1 = 0;          \
        t250_side(b_, i)->q[m].xyz0 = 0;          \
        t250_side(b_, i)->q[m].xyz1 = 0;          \
    }

/* request 0: a 38 x 24 icon 100 above character ch's position, fading out */
//@ func_002526C0 0x2526C0
static void func_002526C0(int i, u8 ch, u8 t) {
    T250Hud *const hud = &D_00583100;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 h = 100.0f;
    QVec w;
    QVec v;
    T250IVec p0;
    T250IVec p1;
    if (t == 1) {
        T250_HIDE(i, 0)
        return;
    }
    vu0CopyVector(&v, &D_00484350[ch].f90);
    v.y -= h;
    if (!func_00251250(&w, &v)) {
        T250_HIDE(i, 0)
        return;
    }
    {
        int al = t * 128 / 12;
        T250Quad *q = &b->side[i].q[0];
        w.x -= 19.2f;
        w.y -= 12.0f;
        vu0FTOI4Vector(&p0, &w);
        p0.z >>= 4;
        q->xyz0 = SCE_GS_SET_XYZ(p0.x, *(volatile int *)&p0.y, p0.z);  /* y pinned first (batch 167) */
        w.x += 38.4f;
        w.y += 24.0f;
        vu0FTOI4Vector(&p1, &w);
        p1.z >>= 4;
        q->xyz1 = SCE_GS_SET_XYZ(p1.x, p1.y, p1.z);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    }
}

/* request 1 for player i: icon over character k, f selects the picture (StateBattle.c) */
//@ func_00252940 0x252940
void func_00252940(int i, int k, int f) {
    T250St *const st = &D_005833E8;
    T250Hud *const hud = &D_00583100;
    f32 s;
    f32 t;
    st->e[1].a[i] = k;
    st->e[1].t[i] = 12;
    if (!f) {
        u64 tex = func_00107040(D_004E3070[0], 0x3F0A);
        T250Buf *b = hud->buf[0];
        t250_side(b, i)->q[1].hdr[3] = tex;
        t250_side(b, i)->q[1].uv0 = T250_ST2(0.0f, 0.87890625f);
        t250_side(b, i)->q[1].uv1 = T250_ST2(0.0625f, 0.99609375f);
        b = hud->buf[1];
        t250_side(b, i)->q[1].hdr[3] = tex;
        t250_side(b, i)->q[1].uv0 = T250_ST2(0.0f, 0.87890625f);
        t250_side(b, i)->q[1].uv1 = T250_ST2(0.0625f, 0.99609375f);
    } else {
        u64 tex = func_00107040(D_004E3070[0], 0x3F0A);
        T250Buf *b = hud->buf[0];
        t250_side(b, i)->q[1].hdr[3] = tex;
        t250_side(b, i)->q[1].uv0 = T250_ST2(0.0625f, 0.87890625f);
        t250_side(b, i)->q[1].uv1 = T250_ST2(0.125f, 0.99609375f);
        b = hud->buf[1];
        t250_side(b, i)->q[1].hdr[3] = tex;
        t250_side(b, i)->q[1].uv0 = T250_ST2(0.0625f, 0.87890625f);
        t250_side(b, i)->q[1].uv1 = T250_ST2(0.125f, 0.99609375f);
    }
}

/* request 1: the icon over character ch's head (40 above for characters 0x7A..0x88) */
//@ func_00252AB0 0x252AB0
static void func_00252AB0(int i, u8 ch, u8 t) {
    T250Hud *const hud = &D_00583100;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 h = 100.0f;
    int f;
    QVec w;
    T250IVec p0;
    T250IVec p1;
    if (t == 1) {
        T250_HIDE(i, 1)
        return;
    }
    f = (u32)ch >= 0x7A && (u32)ch < 0x89;
    if (f) {
        h = 40.0f;
    }
    if (!func_00250FD0(i, &w, &D_00484350[ch], h)) {
        T250_HIDE(i, 1)
        return;
    }
    {
        int al = t * 128 / 12;
        T250Quad *q = &b->side[i].q[1];
        w.x -= 19.2f;
        w.y -= 12.0f;
        vu0FTOI4Vector(&p0, &w);
        p0.z >>= 4;
        q->xyz0 = SCE_GS_SET_XYZ(p0.x, *(volatile int *)&p0.y, p0.z);  /* y pinned first (batch 167) */
        w.x += 38.4f;
        w.y += 24.0f;
        vu0FTOI4Vector(&p1, &w);
        p1.z >>= 4;
        q->xyz1 = SCE_GS_SET_XYZ(p1.x, p1.y, p1.z);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    }
}

/* request 2 for player i (StateBattle.c) */
//@ func_00252D40 0x252D40
void func_00252D40(int i, int k) {
    T250St *const s = &D_005833E8;
    s->e[2].a[i] = k;
    s->e[2].t[i] = 12;
}

/* request 2: the icon 100 above character ch's head */
//@ func_00252D60 0x252D60
static void func_00252D60(int i, u8 ch, u8 t) {
    T250Hud *const hud = &D_00583100;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 h = 100.0f;
    QVec w;
    T250IVec p0;
    T250IVec p1;
    if (t == 1) {
        T250_HIDE(i, 2)
        return;
    }
    if (!func_00250FD0(i, &w, &D_00484350[ch], h)) {
        T250_HIDE(i, 2)
        return;
    }
    {
        int al = t * 128 / 12;
        T250Quad *q = &b->side[i].q[2];
        w.x -= 19.2f;
        w.y -= 12.0f;
        vu0FTOI4Vector(&p0, &w);
        p0.z >>= 4;
        q->xyz0 = SCE_GS_SET_XYZ(p0.x, *(volatile int *)&p0.y, p0.z);  /* y pinned first (batch 167) */
        w.x += 38.4f;
        w.y += 24.0f;
        vu0FTOI4Vector(&p1, &w);
        p1.z >>= 4;
        q->xyz1 = SCE_GS_SET_XYZ(p1.x, p1.y, p1.z);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    }
}

/* requests 3 / 4: the two-part banner over character c (f = 1: q[3] / q[4], 168 wide; f = 0:
   q[5] / q[6], 144 wide), grown in over its first 20 frames, rising, faded out after 80.
   Batch 171: the head's float local hy (the original loads the height before the 0.3), the
   y of three XYZ words read through a volatile pointer, x0's update after the FTOI4 */
//@ func_00252FC0 0x252fc0
static int func_00252FC0(int i, Chara *c, int t, int f) {
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 hy = c->f114->f80.y;
    f32 base = 0.3f * hy;
    f32 sc;
    f32 h;
    f32 r;
    int al;
    f32 x0;
    f32 y0;
    f32 ht;
    f32 wd;
    T250Quad *q;
    QVec w;
    QVec v;
    T250IVec p0;
    T250IVec p1;
    T250IVec p2;
    T250IVec p3;
    if (t < 20) {
        f32 k = (f32)t / 20.0f;
        r = 1.0f - k;
        h = base - 30.0f * r;
        al = 128.0f * k;
        sc = 1.0f + r;
    } else if (t < 80) {
        r = (f32)(t - 20) / 60.0f;
        h = base + 6.0f * r;
        al = 0x80;
        sc = 1.0f;
    } else {
        r = (f32)(t - 80) / 20.0f;
        h = base + 6.0f + 6.0f * r;
        sc = 1.0f;
        al = 128.0f * (sc - r);
    }
    if (!func_00250FD0(i, &w, c, h)) {
        return 0;
    }
    if (f) {
        wd = 168.0f * sc;
    } else {
        wd = 144.0f * sc;
    }
    ht = 32.0f * sc;
    x0 = 0.5f * -wd;
    y0 = 0.5f * -ht;
    if (f) {
        q = &b->side[i].q[3];
    } else {
        q = &b->side[i].q[5];
    }
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    vu0CopyVector(&v, &w);
    v.x = v.x + x0;
    v.y = v.y + 1.1666666f * (0.5f * y0);
    vu0FTOI4Vector(&p0, &v);
    p0.z >>= 4;
    q->xyz0 = SCE_GS_SET_XYZ(p0.x, *(volatile int *)&p0.y, p0.z);
    v.x = v.x + 64.0f * sc;
    v.y = v.y + 1.1666666f * (0.5f * ht);
    vu0FTOI4Vector(&p1, &v);
    x0 = x0 + 64.0f * sc;
    p1.z >>= 4;
    q->xyz1 = SCE_GS_SET_XYZ(p1.x, *(volatile int *)&p1.y, p1.z);
    if (f) {
        q = &b->side[i].q[4];
    } else {
        q = &b->side[i].q[6];
    }
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    vu0CopyVector(&v, &w);
    v.x = v.x + x0;
    v.y = v.y + 1.1666666f * (0.5f * y0);
    vu0FTOI4Vector(&p2, &v);
    p2.z >>= 4;
    q->xyz0 = SCE_GS_SET_XYZ(p2.x, *(volatile int *)&p2.y, p2.z);
    if (f) {
        v.x = v.x + 104.0f * sc;
    } else {
        v.x = v.x + 80.0f * sc;
    }
    v.y = v.y + 1.1666666f * (0.5f * ht);
    vu0FTOI4Vector(&p3, &v);
    p3.z >>= 4;
    q->xyz1 = SCE_GS_SET_XYZ(p3.x, p3.y, p3.z);
    return 1;
}

/* request 3 for player i: 100 frames (tu_001FEBA0) */
//@ func_00253490 0x253490
void func_00253490(int i, int k) {
    T250St *const s = &D_005833E8;
    s->e[3].a[i] = k;
    s->e[3].t[i] = 100;
    s->f52 = 1;
}

/* request 3: the banner pair q[3] / q[4] */
//@ func_002534C0 0x2534C0
static void func_002534C0(int i, u8 ch, u8 t) {
    T250Hud *const hud = &D_00583100;
    if (t == 1) {
        T250_HIDE2(i, 3, 4)
        return;
    }
    if (!func_00252FC0(i, &D_00484350[ch], 100 - t, 1)) {
        T250_HIDE2(i, 3, 4)
    }
}

/* request 4 for player i: 100 frames (tu_001FEBA0) */
//@ func_002535C0 0x2535C0
void func_002535C0(int i, int k) {
    T250St *const s = &D_005833E8;
    s->e[4].a[i] = k;
    s->e[4].t[i] = 100;
    s->f52 = 1;
}

/* request 4: the banner pair q[5] / q[6] */
//@ func_002535F0 0x2535F0
static void func_002535F0(int i, u8 ch, u8 t) {
    T250Hud *const hud = &D_00583100;
    if (t == 1) {
        T250_HIDE2(i, 5, 6)
        return;
    }
    if (!func_00252FC0(i, &D_00484350[ch], 100 - t, 0)) {
        T250_HIDE2(i, 5, 6)
    }
}

/* clear the requests and set up the players' icon packets in both buffers (tu_001FEBA0) */
/* quad n of player i's icons in buffer b */
#define T250_Q7(n) (&b->side[i].q[n])
//@ func_00253700 0x253700
void func_00253700(void) {
    T250St *const s = &D_005833E8;
    T250Hud *const hud = &D_00583100;
    int i;
    int j;
    f32 u;
    f32 v;
    for (i = 0; i < 2; i++) {
        s->e[0].a[i] = 0xFF;
        s->e[0].t[i] = 0;
        s->e[1].a[i] = 0xFF;
        s->e[1].t[i] = 0;
        s->e[2].a[i] = 0xFF;
        s->e[2].t[i] = 0;
        s->e[3].a[i] = 0xFF;
        s->e[3].t[i] = 0;
        s->e[4].a[i] = 0xFF;
        s->e[4].t[i] = 0;
        for (j = 0; j < 2; j++) {
            T250Buf *b = hud->buf[j];
            T250Quad *q;
            q = T250_Q7(0);
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0A), 1);
            q->uv0 = (u = 0.125f, v = 0.87890625f, T250_ST(u, v));
            q->uv1 = (u = 0.1875f, v = 0.99609375f, T250_ST(u, v));
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = T250_Q7(1);
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0A), 1);
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = T250_Q7(2);
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0A), 1);
            q->uv0 = (u = 0.1875f, v = 0.87890625f, T250_ST(u, v));
            q->uv1 = (u = 0.25f, v = 0.99609375f, T250_ST(u, v));
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = T250_Q7(5);
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0E), 1);
            q->uv0 = (u = 0.84375f, v = 0.87890625f, T250_ST(u, v));
            q->uv1 = (u = 0.966796875f, v = 1.0f, T250_ST(u, v));
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = T250_Q7(6);
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0D), 1);
            q->uv0 = (u = 0.6875f, v = 0.87890625f, T250_ST(u, v));
            q->uv1 = (u = 0.841796875f, v = 1.0f, T250_ST(u, v));
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = T250_Q7(3);
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0E), 1);
            q->uv0 = (u = 0.84375f, v = 0.87890625f, T250_ST(u, v));
            q->uv1 = (u = 0.966796875f, v = 1.0f, T250_ST(u, v));
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = T250_Q7(4);
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0D), 1);
            q->uv0 = (u = 0.484375f, v = 0.87890625f, T250_ST(u, v));
            q->uv1 = (u = 0.685546875f, v = 1.0f, T250_ST(u, v));
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
}

/* the players' icons of this frame (tu_001FEBA0): camera and scissor per player, then
   every running request */
//@ func_00253AD0 0x253ad0
void func_00253AD0(void) {
    int i;
    T250St *const s = &D_005833E8;
    void *cam = D_0039C4C0;
    for (i = 0; i < 2; i++) {
        T250Hdr *h;
        D_0039C4C0 = &D_004C4130[i];
        h = &D_00583100.buf[SPR(int, 0x150)]->side[i].h;
        func_00105190(h->tag);
        if (D_004E2F70[0] & 2) {
            h->sc = t250_scissor(i);
            h->reg = 0x41;
        } else {
            h->sc = T250_SC_ALL;
            h->reg = 0x41;
        }
        if (s->e[0].t[i] > 0) {
            func_002526C0(i, s->e[0].a[i], s->e[0].t[i]);
            s->e[0].t[i]--;
        }
        if (s->e[1].t[i] > 0) {
            func_00252AB0(i, s->e[1].a[i], s->e[1].t[i]);
            s->e[1].t[i]--;
        }
        if (s->e[2].t[i] > 0) {
            func_00252D60(i, s->e[2].a[i], s->e[2].t[i]);
            s->e[2].t[i]--;
        }
        if (s->e[3].t[i] > 0) {
            func_002534C0(i, s->e[3].a[i], s->e[3].t[i]);
            s->e[3].t[i]--;
        }
        if (s->e[4].t[i] > 0) {
            func_002535F0(i, s->e[4].a[i], s->e[4].t[i]);
            s->e[4].t[i]--;
        }
        if (s->e[4].t[i] == 0 && s->e[3].t[i] == 0) {
            s->f52 = 0;
        }
    }
    D_0039C4C0 = cam;
}

/* the name (a / b, width from func_0019CEC0) 10 above pos in colour col; the unused digit
   packets of the gauge are hidden */
//@ func_00253D10 0x253d10
static void func_00253D10(u16 a, u16 bb, QVec *pos, int col, u8 al) {
    T250St *const s = &D_005833E8;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    QVec p;
    f32 w;
    int i;
    int k;
    vu0CopyVector(&p, pos);
    w = func_0019CEC0(a, bb, 16.0f);
    p.x = p.x - 0.5f * w;
    p.y -= 10.0f;
    k = func_001AFF60(b->bar[s->n].num[0].hdr, a, bb, &p.x, col, al, 20.0f, 20.0f, 0, NULL);
    for (i = k; i < 2; i++) {
        T250Quad *q = &b->bar[s->n].num[i];
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
}

/* the gauge of value v of cap (150 wide at 1000) under pos, in the colour of side */
//@ func_00254090 0x254090
static void func_00254090(int side, int v, int cap, QVec *pos, u8 al) {
    T250St *const s = &D_005833E8;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 w = 150.0f * cap / 1000.0f;
    f32 x = 150.0f * v / 1000.0f;
    if (v) {
        T250Bar *r = &b->bar[s->n];
        T250Strip *g = &r->bar;
        T250Quad *q = &r->fill;
        QVec p;
        T250IVec i0;
        T250IVec i1;
        T250IVec i2;
        T250IVec i3;
        T250IVec i4;
        T250IVec i5;
        u64 c;
        u8 *cl;
        vu0CopyVector(&p, pos);
        /* from here on the width on screen */
        w = 0.8f * (4.0f + w);
        p.x = p.x - 0.5f * w;
        vu0FTOI4Vector(&i0, &p);
        i0.z >>= 4;
        p.x += w;
        g->v[0].xyz = SCE_GS_SET_XYZ(i0.x, *(volatile int *)&i0.y, i0.z);
        vu0FTOI4Vector(&i1, &p);
        i1.z >>= 4;
        g->v[1].xyz = SCE_GS_SET_XYZ(i1.x, *(volatile int *)&i1.y, i1.z);
        p.x -= w;
        p.y += 3.0f;
        vu0FTOI4Vector(&i2, &p);
        i2.z >>= 4;
        g->v[2].xyz = SCE_GS_SET_XYZ(i2.x, *(volatile int *)&i2.y, i2.z);
        p.x += w;
        vu0FTOI4Vector(&i3, &p);
        i3.z >>= 4;
        g->v[3].xyz = SCE_GS_SET_XYZ(i3.x, *(volatile int *)&i3.y, i3.z);
        c = SCE_GS_SET_RGBAQ(8, 8, 8, al / 2, 0x3F800000);
        g->v[0].rgbaq = c;
        g->v[1].rgbaq = c;
        g->v[2].rgbaq = c;
        g->v[3].rgbaq = c;
        if (side == 0) {
            cl = D_00377CD0[0];
        } else if (side == 1) {
            cl = D_00377CD0[1];
        } else if (side == 2) {
            cl = D_00377CD0[2];
        }
        q->rgbaq = SCE_GS_SET_RGBAQ(cl[0], cl[1], cl[2], al, 0x3F800000);
        vu0CopyVector(&p, pos);
        p.x = p.x - 0.5f * w;
        p.x += 1.6f;
        p.y += 1.0f;
        vu0FTOI4Vector(&i4, &p);
        i4.z >>= 4;
        q->xyz0 = SCE_GS_SET_XYZ(i4.x, *(volatile int *)&i4.y, i4.z);
        p.x += t250_fmax(1.0f, 0.8f * x);
        p.y += 1.0f;
        vu0FTOI4Vector(&i5, &p);
        i5.z >>= 4;
        q->xyz1 = SCE_GS_SET_XYZ(i5.x, i5.y, i5.z);
    }
}

/* the gauge (and name) of D_004E5BE0.e[e] in view k */
//@ func_00254440 0x254440
static void func_00254440(int k, int e) {
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    T250St *const s = &D_005833E8;
    T250E *r = T250_E(e);
    T250Off *o = r->f68;
    u16 id = o->id;
    int gauge = 0;
    int name = 0;
    Chara *c;
    u8 al;
    int side;
    u16 nm;
    QVec pos;
    if (id >= 0x298 && !D_004E18F0.b1) {
        return;
    }
    c = r->f14;
    if (!func_00250FD0(k, &pos, c, 60.0f)) {
        return;
    }
    {
        T250Hdr *h = &b->bar[s->n].h;
        func_00105190(h->tag);
        h->sc = t250_scissor(k);
        h->reg = 0x41;
    }
    al = c->f14D;
    side = r->f10->f79;
    nm = o->f2;
    if (id < 0x298 && (o->f28 & 2)) {
        int col;
        if (r->fB8 & 0x60) {
            col = 0xF;
        } else if (side == 0) {
            col = 0xC;
        } else if (side == 1) {
            col = 0xD;
        } else {
            col = 0xE;
        }
        func_00253D10(id, nm, &pos, col, al);
        name = 1;
    }
    if (D_004E18F0.b1 && (side != 0 || ((r->fB8 & 0x180) && (o->f28 & 2))) &&
        !(r->fB8 & 2) && r->f10) {
        func_00254090(r->f10->f79, r->f82, r->f80, &pos, al);
        gauge = 1;
    }
    if (!gauge) {
        T250Quad *q = &b->bar[s->n].fill;
        T250Strip *g;
        q->xyz0 = 0;
        q->xyz1 = 0;
        g = &b->bar[s->n].bar;
        g->v[0].xyz = 0;
        g->v[1].xyz = 0;
        g->v[2].xyz = 0;
        g->v[3].xyz = 0;
    }
    if (!name) {
        T250Quad *q = &b->bar[s->n].num[0];
        q->xyz0 = 0;
        q->xyz1 = 0;
        q = &b->bar[s->n].num[1];
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
    if (gauge || name) {
        s->n = (u32)(s->n + 1) % 61;
    }
}

/* set up gauge record r */
static inline u64 t250_font_tex(void) {
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 tex = D_00361E78[0];
    if (tex == -1) {
        return D_00361E70.tex;
    }
    if (n != 0) {
        return D_00361E70.tex;
    }
    return tex;
}

//@ func_00254790 0x254790
static void func_00254790(T250Bar *r) {
    T250Strip *g;
    T250Quad *q;
    int j;
    f32 s;
    f32 t;
    func_00105190(r->h.tag);
    r->h.sc = T250_SC_ALL;
    r->h.reg = 0x41;
    g = &r->bar;
    func_001056F0(g->hdr);
    g->v[0].rgbaq = SCE_GS_SET_RGBAQ(8, 8, 8, 0x40, 0x3F800000);
    g->v[1].rgbaq = SCE_GS_SET_RGBAQ(8, 8, 8, 0x40, 0x3F800000);
    g->v[2].rgbaq = SCE_GS_SET_RGBAQ(8, 8, 8, 0x40, 0x3F800000);
    g->v[3].rgbaq = SCE_GS_SET_RGBAQ(8, 8, 8, 0x40, 0x3F800000);
    g->v[0].xyz = 0;
    g->v[1].xyz = 0;
    g->v[2].xyz = 0;
    g->v[3].xyz = 0;
    q = &r->fill;
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F24), 1);
    q->uv0 = T250_ST2(0.5f, 0.6875f);
    q->uv1 = T250_ST2(0.513671875f, 0.75f);
    q->xyz0 = 0;
    q->xyz1 = 0;
    for (j = 0; j < 2; j++) {
        T250Quad *d = &r->num[j];
        func_00105910(d->hdr, t250_font_tex(), 1);
        d->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        d->xyz0 = 0;
        d->xyz1 = 0;
    }
}

/* clear the gauges and set up their packets in both buffers (tu_001FEBA0) */
/* the HUD block with the unit's state D_005833E8 behind it, as one object */
typedef struct {
    T250Hud h;          /* 0x000 */
    T250St st;          /* 0x2E8 (= D_005833E8) */
} T250HudSt;

/* resets the gauges of both frames' packet buffers (count 0, 61 hidden bars, the end scissor) */
//@ func_00254940 0x254940
void func_00254940(void) {
    T250Hud *const hud = &D_00583100;
    T250St *const s = &((T250HudSt *)&D_00583100)->st;
    int i;
    int j;
    s->n = 0;
    for (i = 0; i < 2; i++) {
        T250Buf *b;
        T250Hdr *h;
        s->cnt[i] = 0;
        b = hud->buf[i];
        for (j = 0; j < 61; j++) {
            func_00254790(&b->bar[j]);
        }
        h = &b->end;
        func_00105190(h->tag);
        h->sc = T250_SC_ALL;
        h->reg = 0x41;
    }
}

/* the gauges of every active officer in view k */
//@ func_00254A10 0x254a10
static void func_00254A10(int k) {
    int i;
    for (i = 0; i < 143; i++) {
        u32 f = T250_E((u32)i)->fB8;
        if (!(f & 0xC) && (f & 1) && !(f & 0x8400)) {
            func_00254440(k, i);
        }
    }
}

/* the gauges of this frame (tu_001FEBA0): split screen, each view also shows the other
   player's gauge; the records left over from the last time this buffer was used are hidden */
//@ func_00254AB0 0x254ab0
void func_00254AB0(void) {
    T250St *const s = &((T250HudSt *)&D_00583100)->st;
    T250Buf *b = D_00583100.buf[SPR(int, 0x150)];
    int e0 = D_00484350[0].f178;
    int e1 = D_00484350[1].f178;
    int j;
    int n;
    D_0039C4C0 = &D_004C4130[0];
    s->n = 0;
    if (D_004E2F70[0] & 2) {
        func_00254A10(0);
        func_00254440(0, e1);
        D_0039C4C0 = &D_004C4130[1];
        func_00254A10(1);
        func_00254440(1, e0);
    } else {
        func_00254A10(2);
    }
    n = s->cnt[SPR(int, 0x150)];
    for (j = s->n; j < n; j++) {
        b->bar[j].num[0].xyz0 = 0;
        b->bar[j].num[0].xyz1 = 0;
        b->bar[j].num[1].xyz0 = 0;
        b->bar[j].num[1].xyz1 = 0;
        b->bar[j].fill.xyz0 = 0;
        b->bar[j].fill.xyz1 = 0;
        b->bar[j].bar.v[0].xyz = 0;
        b->bar[j].bar.v[1].xyz = 0;
        b->bar[j].bar.v[2].xyz = 0;
        b->bar[j].bar.v[3].xyz = 0;
    }
    s->cnt[SPR(int, 0x150)] = s->n;
}
