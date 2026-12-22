/* tu_002691D0: the file map's rows tu_002691D0 (0x2691D0-0x26A1B0, 2 functions) and
   tu_0026A1B0 (0x26A1B0-0x277F50, 23 functions) joined in batch 227 (one file: the same
   per-player record and buffer part, the same callers - docs/notes/batch226.md, "Unit
   boundary"). 25 functions, all in C; written from scratch as the staging file tu_0026A1B0.c (batch
   226), promoted in batch 227. .rodata 0x38BC80-0x38BCF8 holds only the four jump tables of
   func_00270C00 and func_00273AA0; no .data / .bss of its own in C (its
   records lie in tu_001FEBA0's HUD block D_00583100 and stay extern).

   The battle HUD's per-player panels: each player k has a state record of 0x2C bytes at
   D_00583100 + 0x3E8 (T26ARec) and a part of 0x1740 bytes at 0xA310 of each of tu_001FEBA0's two
   frame buffers (T26APart; the first 0x3C0 bytes are the head's, func_002691D0 /
   func_002696A0). tu_001FEBA0's func_00204350 sets the sprites up at the start of a battle
   (func_002691D0, func_0026AA90 / func_0026B060, func_002706D0 / func_00270910,
   func_00276A30: one player / two players) and its func_00204790 draws them each frame
   (func_002696A0, func_0026EBA0 / func_0026F750, func_00270C00 / func_00273AA0,
   func_00276CA0 / func_00277330); tu_001A1EB0's func_001A36D0 reports a new KO count
   (func_00270420), tu_001D5740's func_001D7530 / func_001D75E0 start and stop a panel
   (func_002704E0 / func_00270570). */

#include "common.h"
#include "types.h"          /* D_004DEAB0 (GameState), D_004E2F70, func_00107040 */
#include "macros.h"         /* SCE_GS_SET_* */
#include "vu0.h"            /* vu0CopyVector, vu0FTOI4Vector */
#include "tu_00104290.h"  /* the packet functions (batch 257) */

/* ---- types ---- */

/* GIF tag (func_00105190) and one A+D pair (tu_001FEBA0.c's T1FEHdr) */
typedef struct {
    u64 tag[2];         /* 0x00 */
    u64 val;            /* 0x10 */
    u64 reg;            /* 0x18 */
} T26AHdr;              /* 0x20 */

/* textured sprite (tu_001FEBA0.c's T1FEQuad): texture header (func_00105910), RGBAQ,
   UV / XYZ2 twice */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} T26AQuad;             /* 0x50 */

/* textured strip of four vertices (func_00105B60; tu_001FEBA0.c's T1FEStrip) */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    struct {
        u64 uv;
        u64 xyz;
    } v[4];             /* 0x28 */
    u64 pad68;
} T26AStrip;            /* 0x70 */

/* a player's part of a frame buffer (tu_001FEBA0's T1FEBuf + 0xA310 + k * 0x1740) */
typedef struct {
    T26AQuad f000[8];       /* 0x000 the time left: mm : ss . cc */
    T26AQuad f280[4];       /* 0x280 mm ss again: old digits, shrinking after a change */
    T26AQuad f3C0;          /* 0x3C0 */
    T26AStrip f410[5];      /* 0x410 */
    T26AStrip f640[5][2];   /* 0x640 */
    T26AQuad fAA0[5];       /* 0xAA0 */
    T26AQuad fC30;          /* 0xC30 image 0x3F02 */
    T26AQuad fC80[5];       /* 0xC80 image 0x3EEF */
    T26AHdr fE10;           /* 0xE10 ALPHA */
    T26AQuad fE30[5];       /* 0xE30 image 0x3EEF */
    T26AHdr fFC0;           /* 0xFC0 ALPHA */
    T26AQuad fFE0;          /* 0xFE0 image 0x3EFE */
    T26AStrip f1030[5];     /* 0x1030 image 0x3EF1 */
    T26AHdr f1260;          /* 0x1260 ALPHA */
    T26AStrip f1280[5];     /* 0x1280 image 0x3EF1 */
    T26AHdr f14B0;          /* 0x14B0 ALPHA */
    T26AHdr f14D0;          /* 0x14D0 SCISSOR (the player's half of the screen) */
    T26AStrip f14F0[5];     /* 0x14F0 image 0x3EED */
    T26AHdr f1720;          /* 0x1720 SCISSOR (the whole screen) */
} T26APart;                 /* 0x1740 */

/* a frame buffer of tu_001FEBA0 (T1FEBuf, 0xDDD0) as this unit uses it */
typedef struct {
    u8 pad0000[0xA310];
    T26APart part[2];       /* 0xA310 a part per player (up to 0xD190) */
} T26ABuf;

/* a player's state record (D_00583100 + 0x3E8 + k * 0x2C) */
typedef struct {
    int f00;            /* 0x00 the frames left shown last (func_002696A0) */
    int f04;            /* 0x04 the third panel's frames left in its mode f2A */
    int f08;            /* 0x08 the third panel's count shown */
    int f0C;            /* 0x0C the count it runs to */
    int f10;            /* 0x10 the KO count shown */
    int f14;            /* 0x14 the timed panel's KO count */
    int f18;            /* 0x18 the KO count shown before */
    int f1C;            /* 0x1C the timed panel's KO count shown before */
    int f20;            /* 0x20 the KO count when the panel started */
    u8 f24;             /* 0x24 frames left */
    u8 f25;             /* 0x25 frames left */
    u8 f26;             /* 0x26 mode of the timed panel (0 start, 1 counting, 2 and 3 the end, 4 off) */
    u8 f27;             /* 0x27 */
    u8 f28;             /* 0x28 the KO count's number of digits */
    u8 f29;             /* 0x29 the KO count's timer (func_00276CA0), 105 = not shown */
    u8 f2A;             /* 0x2A mode of the third panel (func_00270C00), 5 = off */
    u8 f2B;             /* 0x2B frames left of the changed digits' effect */
} T26ARec;              /* 0x2C */

/* the HUD block at 0x583100 (tu_001FEBA0's T1FEHud) as this unit uses it */
typedef struct {
    u8 pad000[0x2E0];   /* 0x000 the parts objects (CpObj cp[2]) */
    T26ABuf *buf[2];    /* 0x2E0 the two frame buffers (= D_005833E0) */
    u8 pad2E8[0x3E8 - 0x2E8];
    T26ARec r[2];       /* 0x3E8 a record per player */
} T26AHud;

/* a player's KO count (GameState pl[k] + 4; sc_ctrl.c reads the low half as GsPlayer.f04) */
#define T26A_KO(k) (*(u32 *)&D_004DEAB0.pl[k].f04)
#define T26A_COUNT(k) (*(int *)&D_004DEAB0.pl[k].f08)   /* the count func_00273AA0 shows */
/* screen positions (tu_001FEBA0.c's T1FE_X / T1FE_Y8 / T1FE_SY) */
#define T26A_X(v) ((v) * 16 + 0x7000)
#define T26A_Y8(v) ((v) * 8 + 0x7900)
#define T26A_SY(y) ((y) * 640 / 480 * 448 / 512)
#define T26A_XYZ(x, y) SCE_GS_SET_XYZ(x, y, 0xFFFE)
/* the GS ALPHA register: A, B, C, D (2 bits each), FIX at bit 32 */
#define T26A_ALPHA(a, b, c, d, fix) ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | \
    ((u64)(d) << 6) | ((u64)(fix) << 32))
/* a texture coordinate: 12.4 fixed point, the texel centre */
#define T26A_TO(t) ((t) << 4 | 8)
#define T26A_GREY SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000)

/* ---- data ---- */

extern T26AHud D_00583100;      /* .bss (tu_001FEBA0) */
extern T26ABuf *D_005833E0[];   /* .bss = D_00583100.buf (a second symbol) */
extern int D_004E2DF8[];        /* .bss game state word: the count func_00270C00 shows */
extern u64 D_004E3070[];        /* .bss texture pack handles (cmnparts.c CpTex) */

/* ---- other units' functions ---- */

int func_001A7980(int v);                       /* tu_001A7980: the number of digits */
void func_001A79D0(int n, u64 *p);              /* tu_001A7980: the UV corners of a large digit */
void func_001A7AA0(int n, u64 *p);              /* tu_001A7980: the UV corners of a small digit */

/* ---- this unit's functions ---- */

static void func_0026A520(int k);
void func_0026AA90(int k, int a);
void func_0026B060(int k, int a);
void func_0026B6D0(int k);
static void func_0026B840(int k);
static void func_0026D1D0(int k);
void func_0026EBA0(int k);
void func_0026F750(int k);
void func_00270420(int k);
void func_002704E0(int k);
void func_00270570(int k);
void func_002706D0(int k);
void func_00270910(int k);
void func_00270C00(int k);
void func_00273AA0(int k);
void func_00276A30(int k);
void func_00276CA0(int k);
void func_00277330(int k);
static void func_00277A00(int k, int v);

/* ---- functions ---- */

//@ func_002691D0 0x2691d0
void func_002691D0(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26AHud *const h = &D_00583100;
    int split;
    int ofs;
    int v;
    int i;
    T26AQuad *q;
    int j;
    s64 ya;
    s64 yb;
    int a;
    int n;

    split = 0;
    ofs = 0;
    if (D_004E2F70[0] & 2) {
        split = 1;
        if (k == 0) {
            ofs = 0;
        } else {
            ofs = 0xC0;
        }
    }
    v = D_004E2FB0[0] - D_004E2FAC[0];
    if (v < 0) {
        v = 0;
    }
    r->f00 = v;
    r->f2B = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            q = &h->buf[i]->part[k].f000[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F42), 0);
            q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
            if (split) {
                ya = (s64)T26A_Y8(T26A_SY(ofs + 0x10)) << 16;
                a = T26A_X(0x10 + j * 0xE);
                q->xyz0 = (u64)a | ya | ((u64)0xFFFE << 32);
                yb = (s64)T26A_Y8(T26A_SY(ofs + 0x10) + 0x12) << 16;
                a = T26A_X(0x20 + j * 0xE);
                q->xyz1 = (u64)a | yb | ((u64)0xFFFE << 32);
            } else {
                q->xyz0 = T26A_XYZ(T26A_X(0x180 + j * 0xE), T26A_Y8(0x146));
                q->xyz1 = T26A_XYZ(T26A_X(0x190 + j * 0xE), T26A_Y8(0x158));
            }
            if (j == 2) {
                q->uv0 = SCE_GS_SET_UV(0x1B88, 0xC08);
                q->uv1 = SCE_GS_SET_UV(0x1C88, 0xD08);
            } else if (j == 5) {
                q->uv0 = SCE_GS_SET_UV(0x1B88, 0xD08);
                q->uv1 = SCE_GS_SET_UV(0x1C88, 0xE08);
            } else {
                func_001A7AA0(0, q->hdr);
            }
        }
        for (j = 0; j < 4; j++) {
            q = &h->buf[i]->part[k].f280[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F42), 0);
            q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
            if (j < 2) {
                if (split) {
                    ya = (s64)T26A_Y8(T26A_SY(ofs + 0x10)) << 16;
                    a = T26A_X(0x10 + j * 0xE);
                    q->xyz0 = (u64)a | ya | ((u64)0xFFFE << 32);
                    yb = (s64)T26A_Y8(T26A_SY(ofs + 0x10) + 0x12) << 16;
                    a = T26A_X(0x20 + j * 0xE);
                    q->xyz1 = (u64)a | yb | ((u64)0xFFFE << 32);
                } else {
                    q->xyz0 = T26A_XYZ(T26A_X(0x180 + j * 0xE), T26A_Y8(0x146));
                    q->xyz1 = T26A_XYZ(T26A_X(0x190 + j * 0xE), T26A_Y8(0x158));
                }
            } else {
                q->xyz0 = T26A_XYZ(T26A_X(0x180 + (j + 1) * 0xE), T26A_Y8(0x146));
                q->xyz1 = T26A_XYZ(T26A_X(0x190 + (j + 1) * 0xE), T26A_Y8(0x158));
            }
            func_001A7AA0(0, q->hdr);
        }
    }
}

/* the battle time left, in frames */
#define T26A_LEFT (D_004E2FB0[0] - D_004E2FAC[0] < 0 ? 0 : D_004E2FB0[0] - D_004E2FAC[0])

/* frames (60 per second) to minutes, seconds, milliseconds (SceneTitle.c's st_time) */
static inline void t26a_time(int t, int *ms, int *sec, int *min) {
    if (ms != NULL) {
        *ms = t % 60 * 1000 / 60;
    }
    if (sec != NULL) {
        *sec = t / 60 % 60;
    }
    if (min != NULL) {
        *min = t / 60 / 60;
    }
}

typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T26AIVec;
/* screen position -> GS XYZ (MiniMap.c's mn_scr / mn_xyz) */
static inline u64 t26a_scr(QVec *s) {
    T26AIVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += 1936.0f;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
static inline u64 t26a_xyz(QVec *p) {
    QVec v;
    vu0CopyVector(&v, p);
    v.y = 0.5f * (f32)(1.1666666f * v.y);
    return t26a_scr(&v);
}

/* Draws the battle time left on player k's screen each frame: mm : ss . cc in small digits (not
   from 10 minutes on); for 30 frames after a digit changed the old one shrinks away over it. */
//@ func_002696A0 0x2696a0
void func_002696A0(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26AHud *const h = &D_00583100;
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    int min;
    int sec;
    int ms;
    int min0;
    int sec0;
    int ms0;
    int split;
    int ofs;
    int i;
    int j;
    T26ABuf *bb;
    f32 size;
    f32 t;
    T26AQuad *q;
    QVec v;

    /* the time now, and the time shown last (this function draws that one) */
    split = 0;
    t26a_time(T26A_LEFT, &ms, &sec, &min);
    t26a_time(r->f00, &ms0, &sec0, &min0);
    ofs = 0;
    if (D_004E2F70[0] & 2) {
        split = 1;
        ofs = (k == 0) ? 0 : 0xC0;
    }
    if (min >= 10) {
        r->f00 = T26A_LEFT;
        return;
    }
    q = &b->part[k].f000[0];
    if (min0 < 10) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
    } else {
        q->rgbaq = T26A_GREY;
        func_001A7AA0(min0 / 10, q->hdr);
    }
    q = &b->part[k].f000[1];
    q->rgbaq = T26A_GREY;
    func_001A7AA0(min0 % 10, q->hdr);
    q = &b->part[k].f000[2];
    q->rgbaq = T26A_GREY;
    q = &b->part[k].f000[3];
    q->rgbaq = T26A_GREY;
    func_001A7AA0(sec0 / 10, q->hdr);
    q = &b->part[k].f000[4];
    q->rgbaq = T26A_GREY;
    func_001A7AA0(sec0 % 10, q->hdr);
    q = &b->part[k].f000[5];
    q->rgbaq = T26A_GREY;
    q = &b->part[k].f000[6];
    q->rgbaq = T26A_GREY;
    func_001A7AA0(ms0 / 100, q->hdr);
    q = &b->part[k].f000[7];
    q->rgbaq = T26A_GREY;
    func_001A7AA0(ms0 / 10 % 10, q->hdr);
    if (r->f2B > 0) {
        /* the old digits, 16 high at first, shrink to nothing at the middle of their height */
        t = (f32)(u32)r->f2B / 30.0f;
        r->f2B--;
        v.z = 0.0f;
        v.w = 1.0f;
        /* size set in the for-init, after i: before the loop or in its body it is not a match */
        for (i = 0, size = 16.0f * t; i < 4; i++) {
            q = &b->part[k].f280[i];
            if (i < 2) {
                if (split) {
                    v.x = i * 0xE + 0x10;
                    v.y = (f32)(ofs + 0x10) + 0.5f * (16.0f - size);
                } else {
                    v.x = i * 0xE + 0x180;
                    v.y = 280.0f + 0.5f * (16.0f - size);
                }
                q->xyz0 = t26a_xyz(&v);
                v.x += 16.0f;
                v.y += size;
                q->xyz1 = t26a_xyz(&v);
            } else {
                if (split) {
                    v.x = (i + 1) * 0xE + 0x10;
                    v.y = (f32)(ofs + 0x10) + 0.5f * (16.0f - size);
                } else {
                    v.x = (i + 1) * 0xE + 0x180;
                    v.y = 280.0f + 0.5f * (16.0f - size);
                }
                q->xyz0 = t26a_xyz(&v);
                v.x += 16.0f;
                v.y += size;
                q->xyz1 = t26a_xyz(&v);
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            bb = h->buf[i];
            for (j = 0; j < 4; j++) {
                q = &bb->part[k].f280[j];
                q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
            }
            if (min / 10 != min0 / 10) {
                r->f2B = 30;
                q = &bb->part[k].f280[0];
                q->rgbaq = T26A_GREY;
                func_001A7AA0(min0 / 10, q->hdr);
            }
            if (min % 10 != min0 % 10) {
                r->f2B = 30;
                q = &bb->part[k].f280[1];
                q->rgbaq = T26A_GREY;
                func_001A7AA0(min0 % 10, q->hdr);
            }
            if (sec / 10 != sec0 / 10) {
                r->f2B = 30;
                q = &bb->part[k].f280[2];
                q->rgbaq = T26A_GREY;
                func_001A7AA0(sec0 / 10, q->hdr);
            }
            if (sec % 10 != sec0 % 10) {
                r->f2B = 30;
                q = &bb->part[k].f280[3];
                q->rgbaq = T26A_GREY;
                func_001A7AA0(sec0 % 10, q->hdr);
            }
        }
    }
    r->f00 = T26A_LEFT;
}

//@ func_0026A1B0 0x26a1b0
static void func_0026A1B0(int k) {
    T26ARec *r = &D_00583100.r[k];
    int i;
    int j;
    int x;
    T26AQuad *q;
    T26AHdr *t;
    r->f14 = 0;
    r->f1C = 0;
    r->f20 = 0;
    r->f25 = 0;
    r->f26 = 4;
    for (i = 0; i < 2; i++) {
        q = &D_00583100.buf[i]->part[k].fC30;
        x = 0x1BF;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F02), 0);
        q->rgbaq = T26A_GREY;
        q->uv0 = SCE_GS_SET_UV(0x8, 0x748);
        q->uv1 = SCE_GS_SET_UV(0x388, 0xA48);
        q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(0x16C));
        q->xyz1 = T26A_XYZ(T26A_X(x + 0x3C), T26A_Y8(0x16C + 0x3B));
        q->xyz0 = 0;
        q->xyz1 = 0;
        x -= 0x9B;
        for (j = 0; j < 5; j++) {
            q = &D_00583100.buf[i]->part[k].fC80[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EEF), 0);
            q->rgbaq = T26A_GREY;
            q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
            q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
            q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(0x16C));
            q->xyz1 = T26A_XYZ(T26A_X(x + 0x2B), T26A_Y8(0x16C + 0x3B));
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = &D_00583100.buf[i]->part[k].fE30[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EEF), 0);
            q->rgbaq = T26A_GREY;
            q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
            q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
            q->xyz0 = T26A_XYZ(T26A_X(x + 0x20), T26A_Y8(0x16C));
            q->xyz1 = T26A_XYZ(T26A_X(x + 0x4B), T26A_Y8(0x16C + 0x3B));
            q->xyz0 = 0;
            q->xyz1 = 0;
            x += 0x3B;
            t = &D_00583100.buf[i]->part[k].fFC0;
            func_00105190(t->tag);
            t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
            t->reg = 0x43;
            t = &D_00583100.buf[i]->part[k].fE10;
            func_00105190(t->tag);
            t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
            t->reg = 0x43;
        }
    }
}

//@ func_0026A520 0x26a520
static void func_0026A520(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26AHud *const h = &D_00583100;
    int i;
    int off;
    int j;
    int x;
    int y;
    T26AQuad *q;
    T26AHdr *t;
    off = 0;
    if (D_004E2F70[0] & 2) {
        off = (k == 0) ? 0 : 0xC0;
    }
    r->f14 = 0;
    r->f1C = 0;
    r->f20 = 0;
    r->f25 = 0;
    r->f26 = 4;
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->part[k].fC30;
        x = 0x1DD;
        y = off + 0x99;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F02), 0);
        q->rgbaq = T26A_GREY;
        q->uv0 = SCE_GS_SET_UV(0x8, 0x748);
        q->uv1 = SCE_GS_SET_UV(0x388, 0xA48);
        q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
        q->xyz1 = T26A_XYZ(T26A_X(x + 0x1E), T26A_Y8(T26A_SY(y) + 0x1C));
        q->xyz0 = 0;
        q->xyz1 = 0;
        x -= 0x4D;
        y = off + 0x99;
        for (j = 0; j < 5; j++) {
            q = &h->buf[i]->part[k].fC80[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EEF), 0);
            q->rgbaq = T26A_GREY;
            q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
            q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
            q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
            q->xyz1 = T26A_XYZ(T26A_X(x + 0x15), T26A_Y8(T26A_SY(y) + 0x1C));
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = &h->buf[i]->part[k].fE30[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EEF), 0);
            q->rgbaq = T26A_GREY;
            q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
            q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
            q->xyz0 = T26A_XYZ(T26A_X(x + 0x10), T26A_Y8(T26A_SY(y)));
            q->xyz1 = T26A_XYZ(T26A_X(x + 0x25), T26A_Y8(T26A_SY(y) + 0x1C));
            q->xyz0 = 0;
            q->xyz1 = 0;
            x += 0x1D;
            t = &h->buf[i]->part[k].fFC0;
            func_00105190(t->tag);
            t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
            t->reg = 0x43;
            t = &h->buf[i]->part[k].fE10;
            func_00105190(t->tag);
            t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
            t->reg = 0x43;
        }
    }
}

//@ func_0026A9A0 0x26a9a0
static void func_0026A9A0(int k) {
    T26ARec *r = &D_00583100.r[k];
    int i;
    int j;
    T26AQuad *q;
    r->f14 = 0;
    r->f1C = 0;
    r->f20 = 0;
    r->f25 = 0;
    r->f26 = 4;
    for (i = 0; i < 2; i++) {
        q = &D_00583100.buf[i]->part[k].fC30;
        q->xyz0 = 0;
        q->xyz1 = 0;
        for (j = 0; j < 5; j++) {
            q = &D_00583100.buf[i]->part[k].fC80[j];
            q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
            q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = &D_00583100.buf[i]->part[k].fE30[j];
            q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
            q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
}

//@ func_0026AA90 0x26aa90
void func_0026AA90(int k, int a) {
    T26AHud *const h = &D_00583100;
    T26ARec *r;
    u32 n;
    int i;
    u64 tex;
    int j;
    int x;
    T26AQuad *q;
    T26AStrip *s;
    r = &h->r[k];
    n = T26A_KO(k);
    r->f24 = 0;
    r->f10 = n;
    r->f18 = n;
    r->f27 = a;
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->part[k].f3C0;
        x = 0x1C7;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EF2), 0);
        q->rgbaq = T26A_GREY;
        q->uv0 = SCE_GS_SET_UV(0x8, 0x748);
        q->uv1 = SCE_GS_SET_UV(0x388, 0xA48);
        q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(0x173));
        q->xyz1 = T26A_XYZ(T26A_X(x + 0x32), T26A_Y8(0x1A4));
        if (r->f27 == 1) {
            q->hdr[3] = func_00107040(D_004E3070[0], 0x3F01);
            q->uv0 = SCE_GS_SET_UV(0x808, 0xB88);
            q->uv1 = SCE_GS_SET_UV(0xA88, 0xE08);
        } else if (r->f27 == 2) {
            q->hdr[3] = func_00107040(D_004E3070[0], 0x3EFF);
            q->uv0 = SCE_GS_SET_UV(0x308, 0xB88);
            q->uv1 = SCE_GS_SET_UV(0x588, 0xE08);
        }
        x -= 0x83;
        if (r->f27 == 1) {
            tex = func_00107040(D_004E3070[0], 0x3EF0);
        } else if (r->f27 == 2) {
            tex = func_00107040(D_004E3070[0], 0x3EF0);
        } else {
            tex = func_00107040(D_004E3070[0], 0x3EED);
        }
        for (j = 0; j < 5; j++) {
            s = &h->buf[i]->part[k].f410[j];
            func_00105B60(s->hdr, tex, 0);
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[1].uv = SCE_GS_SET_UV(0xF08, 0x8);
            s->v[2].uv = SCE_GS_SET_UV(0xC88, 0x308);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x174));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x174));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x1A5));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x1A5));
            if (j < 4) {
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            }
            s = &h->buf[i]->part[k].f640[j][0];
            func_00105B60(s->hdr, tex, 0);
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[1].uv = SCE_GS_SET_UV(0xF08, 0x8);
            s->v[2].uv = SCE_GS_SET_UV(0xC88, 0x308);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x174));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x174));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x1A5));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x1A5));
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &h->buf[i]->part[k].f640[j][1];
            func_00105B60(s->hdr, tex, 0);
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[1].uv = SCE_GS_SET_UV(0xF08, 0x8);
            s->v[2].uv = SCE_GS_SET_UV(0xC88, 0x308);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x174));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x174));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x1A5));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x1A5));
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            q = &h->buf[i]->part[k].fAA0[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F3B), 0);
            q->rgbaq = T26A_GREY;
            q->uv0 = SCE_GS_SET_UV(0x1E88, 0x388);
            q->uv1 = SCE_GS_SET_UV(0x1FF8, 0x548);
            q->xyz0 = T26A_XYZ(T26A_X(x - 0x24), T26A_Y8(0x150));
            q->xyz1 = T26A_XYZ(T26A_X(x + 0x3C), T26A_Y8(0x1D2));
            q->xyz0 = 0;
            q->xyz1 = 0;
            x += 0x1B;
        }
    }
    func_0026A1B0(k);
}

//@ func_0026B060 0x26b060
void func_0026B060(int k, int a) {
    T26AHud *const h = &D_00583100;
    T26ARec *r;
    u32 n;
    int i;
    u64 tex;
    int j;
    int x;
    int off;
    int y;
    T26AQuad *q;
    T26AStrip *s;
    r = &h->r[k];
    off = 0;
    if (D_004E2F70[0] & 2) {
        off = (k == 0) ? 0 : 0xC0;
    }
    r->f24 = 0;
    n = T26A_KO(k);
    r->f10 = n;
    r->f18 = n;
    r->f27 = a;
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->part[k].f3C0;
        x = 0x1E0;
        y = off + 0x9D;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EF2), 0);
        q->rgbaq = T26A_GREY;
        q->uv0 = SCE_GS_SET_UV(0x8, 0x748);
        q->uv1 = SCE_GS_SET_UV(0x388, 0xA48);
        q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
        q->xyz1 = T26A_XYZ(T26A_X(x + 0x19), T26A_Y8(T26A_SY(y) + 0x18));
        if (r->f27 == 1) {
            q->hdr[3] = func_00107040(D_004E3070[0], 0x3F01);
            q->uv0 = SCE_GS_SET_UV(0x808, 0xB88);
            q->uv1 = SCE_GS_SET_UV(0xA88, 0xE08);
        } else if (r->f27 == 2) {
            q->hdr[3] = func_00107040(D_004E3070[0], 0x3EFF);
            q->uv0 = SCE_GS_SET_UV(0x308, 0xB88);
            q->uv1 = SCE_GS_SET_UV(0x588, 0xE08);
        }
        x -= 0x40;
        if (r->f27 == 1) {
            tex = func_00107040(D_004E3070[0], 0x3EF0);
        } else if (r->f27 == 2) {
            tex = func_00107040(D_004E3070[0], 0x3EF0);
        } else {
            tex = func_00107040(D_004E3070[0], 0x3EED);
        }
        for (j = 0; j < 5; j++) {
            s = &h->buf[i]->part[k].f410[j];
            func_00105B60(s->hdr, tex, 0);
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[1].uv = SCE_GS_SET_UV(0xF08, 0x8);
            s->v[2].uv = SCE_GS_SET_UV(0xC88, 0x308);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0xB6));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x12), T26A_Y8(0xB6));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0xCE));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x12), T26A_Y8(0xCE));
            if (j < 4) {
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            }
            s = &h->buf[i]->part[k].f640[j][0];
            func_00105B60(s->hdr, tex, 0);
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[1].uv = SCE_GS_SET_UV(0xF08, 0x8);
            s->v[2].uv = SCE_GS_SET_UV(0xC88, 0x308);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0xB6));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x12), T26A_Y8(0xB6));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0xCE));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x12), T26A_Y8(0xCE));
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &h->buf[i]->part[k].f640[j][1];
            func_00105B60(s->hdr, tex, 0);
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[1].uv = SCE_GS_SET_UV(0xF08, 0x8);
            s->v[2].uv = SCE_GS_SET_UV(0xC88, 0x308);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0xB6));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x12), T26A_Y8(0xB6));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0xCE));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x12), T26A_Y8(0xCE));
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            q = &h->buf[i]->part[k].fAA0[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F3B), 0);
            q->rgbaq = T26A_GREY;
            q->uv0 = SCE_GS_SET_UV(0x1E88, 0x388);
            q->uv1 = SCE_GS_SET_UV(0x1FF8, 0x548);
            q->xyz0 = T26A_XYZ(T26A_X(x - 0x12), T26A_Y8(0xA4));
            q->xyz1 = T26A_XYZ(T26A_X(x + 0x1E), T26A_Y8(0xE4));
            q->xyz0 = 0;
            q->xyz1 = 0;
            x += 0xD;
        }
    }
    func_0026A520(k);
}

//@ func_0026B6D0 0x26b6d0
void func_0026B6D0(int k) {
    T26ARec *r = &D_00583100.r[k];
    int i;
    int j;
    T26AQuad *q;
    T26AStrip *s;
    r->f24 = 0;
    r->f10 = 0;
    r->f18 = 0;
    r->f27 = 0;
    for (i = 0; i < 2; i++) {
        q = &D_00583100.buf[i]->part[k].f3C0;
        q->xyz0 = 0;
        q->xyz1 = 0;
        for (j = 0; j < 5; j++) {
            s = &D_00583100.buf[i]->part[k].f410[j];
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &D_00583100.buf[i]->part[k].f640[j][0];
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &D_00583100.buf[i]->part[k].f640[j][1];
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            q = &D_00583100.buf[i]->part[k].fAA0[j];
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
    func_0026A9A0(k);
}

/* EE max.s through one-instruction inline asm (as fx_max in effect.c) */
static inline f32 t26a_fmax(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* EE min.s the same way */
static inline f32 t26a_fmin(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Draws the count of player k's timed KO panel on the one-player screen each frame while it is
   on (f26: 0 start, 1 counting, 2 and 3 the end, 4 off): the panel and the digits, which step to
   the next count (100 / 10 / 1); then runs the mode's frame counter. func_0026D1D0 is the
   two-player version. */
//@ func_0026B840 0x26b840
static void func_0026B840(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    T26AQuad *q;
    T26AQuad *q2;
    u64 *hd;
    int n;
    int i;
    int a;
    int c;
    int dd;
    int t;
    int d;
    int e;
    int u;
    int tv;
    f32 p;
    f32 f;
    f32 w;
    f32 h;
    f32 fx;
    int x;
    int y;
    f32 fy;
    QVec v;
    QVec v2;
    n = func_001A7980(r->f1C);
    v.z = 0.0f;
    v.w = 0.0f;
    /* the panel behind the digits: grows in, fades out, or stands still */
    if (r->f26 == 0) {
        p = 1.0f - (f32)(u32)r->f25 / 20.0f;
        w = 50.0f + 50.0f * 0.3f * p;
        h = 43.0f + 43.0f * 0.3f * p;
        v.x = 455.0f - 0.5f * (w - 50.0f);
        v.y = 319.0f - 0.5f * (h - 43.0f);
        q = &b->part[k].fC30;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
    } else if (r->f26 == 4) {
        p = (f32)(u32)r->f25 / 120.0f;
        w = 50.0f + 0.2f * p;
        h = 43.0f + 0.2f * p;
        v.x = 455.0f - 0.5f * (w - 50.0f);
        v.y = 319.0f - 0.5f * (h - 43.0f);
        q = &b->part[k].fC30;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
    } else {
        w = 60.0f;
        h = 51.0f;
        v.x = 447.0f;
        v.y = 312.0f;
        q = &b->part[k].fC30;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = T26A_GREY;
    }
    /* the digits of the count shown now (a) and of the next step (c) */
    a = r->f1C;
    dd = r->f14 - a;
    if (dd >= 100) {
        c = a + 100;
    } else if (dd >= 10) {
        c = a + 10;
    } else if (dd > 0) {
        c = a + 1;
    } else {
        c = a;
    }
    t = r->f25;
    for (i = 0; n > i; i++) {
        if (r->f26 == 0) {
            /* the start: the 0 grows and fades in */
            p = 1.0f - (f32)t / 20.0f;
            w = 36.0f + 36.0f * 0.3f * p;
            h = 43.0f + 43.0f * 0.3f * p;
            v.x = 428.0f - (w - 36.0f);
            v.y = 320.0f - (h - 43.0f);
            q = &b->part[k].fC80[4 - i];
            q->xyz0 = t26a_xyz(&v);
            v.x += w;
            v.y += h;
            q->xyz1 = t26a_xyz(&v);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
        } else if (r->f26 == 2) {
            /* the end: the count shrinks from 3.2 to 2.2 times its size and fades in, with an
               additive copy over it */
            p = 1.0f - (f32)t / 30.0f;
            v.x = 407 - i * 67;
            v.y = 276.0f;
            q = &b->part[k].fC80[4 - i];
            q2 = &b->part[k].fE30[4 - i];
            w = 43.0f * (2.2f + (1.0f - p));
            h = 51.0f * (2.2f + (1.0f - p));
            v.x -= 0.5f * (w - 43.0f * 2.2f);
            v.y -= 0.5f * (h - 51.0f * 2.2f);
            q->xyz0 = t26a_xyz(&v);
            q2->xyz0 = t26a_xyz(&v);
            v.x += w;
            v.y += h;
            q->xyz1 = t26a_xyz(&v);
            q2->xyz1 = t26a_xyz(&v);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
            q2->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(32.0f * p), 0x3F800000);
            d = a % 10;
            u = d % 5 * 40 + 200;
            tv = d / 5 * 48;
            q->uv0 = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(tv));
            q->uv1 = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(tv + 48));
            q2->uv0 = q->uv0;
            q2->uv1 = q->uv1;
            /* the copy's ALPHA_2: Cs * As + Cd */
            hd = &b->part[k].fE10.val;
            hd[0] = T26A_ALPHA(0, 2, 0, 1, 0);
            hd[1] = 0x43;
        } else if (r->f26 == 3) {
            /* the big count stands and fades out, while the copy grows and fades */
            v.x = 407 - i * 67;
            v.y = 276.0f;
            vu0CopyVector(&v2, &v);
            q = &b->part[k].fC80[4 - i];
            q2 = &b->part[k].fE30[4 - i];
            p = 1.0f - (f32)t / 120.0f;
            w = 43.0f * (2.2f + 1.4f * p);
            h = 51.0f * (2.2f + 1.4f * p);
            v2.x -= 0.5f * (w - 43.0f * 2.2f);
            v2.y -= 0.5f * (h - 51.0f * 2.2f);
            q2->xyz0 = t26a_xyz(&v2);
            v2.x += w;
            v2.y += h;
            q2->xyz1 = t26a_xyz(&v2);
            q2->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(32.0f * (1.0f - p)), 0x3F800000);
            /* set here, clamped in place below: written at its use the spill slots swap */
            f = (1.0f - p) * (1.0f - p);
            w = 43.0f * 2.2f;
            h = 51.0f * 2.2f;
            v.x -= 0.5f * (w - 43.0f * 2.2f);
            v.y -= 0.5f * (h - 51.0f * 2.2f);
            q->xyz0 = t26a_xyz(&v);
            v.x += w;
            v.y += h;
            q->xyz1 = t26a_xyz(&v);
            f = t26a_fmax(0.0f, f);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * f), 0x3F800000);
        } else {
            v.x = 420 - i * 32;
            v.y = 312.0f;
            fx = v.x;
            fy = v.y;
            d = a % 10;
            u = d % 5 * 40 + 200;
            tv = d / 5 * 48;
            e = c % 10;
            if (e == d) {
                /* a digit that stays */
                q = &b->part[k].fC80[4 - i];
                q->rgbaq = T26A_GREY;
                q->uv0 = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(tv));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(tv + 48));
                x = fx;
                y = fy;
                q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
                q->xyz1 = T26A_XYZ(T26A_X(x + 43), T26A_Y8(T26A_SY(y) + 0x3B));
                q = &b->part[k].fE30[4 - i];
                q->xyz0 = 0;
                q->xyz1 = 0;
            } else {
                /* a digit that changes: the old one fades out, the new one unfolds over it */
                q = &b->part[k].fC80[4 - i];
                p = 1.0f - (f32)t / 20.0f;
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - p)), 0x3F800000);
                q->uv0 = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(tv));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(tv + 48));
                x = fx;
                y = fy;
                q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
                q->xyz1 = T26A_XYZ(T26A_X(x + 43), T26A_Y8(T26A_SY(y) + 0x3B));
                u = e % 5 * 40 + 200;
                tv = e / 5 * 48;
                w = 43.0f + 43.0f * (1.0f - p);
                h = 51.0f * p;
                v.x += 92.0f * (1.0f - p);
                v.y += 0.5f * (51.0f - h);
                q = &b->part[k].fE30[4 - i];
                q->xyz0 = t26a_xyz(&v);
                v.x += w;
                v.y += h;
                q->xyz1 = t26a_xyz(&v);
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
                q->uv0 = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(tv));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(tv + 48));
            }
        }
        a /= 10;
        c /= 10;
    }
    if (r->f25 > 0) {
        r->f25--;
        if (r->f25 == 0) {
            if (r->f26 == 0) {
                r->f26 = 1;
            } else if (r->f26 == 2) {
                r->f1C = r->f14;
                r->f25 = 0x78;
                r->f26 = 3;
            } else if (r->f26 == 3) {
                r->f26 = 4;
                func_00270420(k);
            } else {
                dd = r->f14 - r->f1C;
                if (dd >= 100) {
                    r->f1C += 100;
                } else if (dd >= 10) {
                    r->f1C += 10;
                } else if (dd > 0) {
                    r->f1C += 1;
                }
                if (r->f1C < r->f14) {
                    r->f25 = 0x14;
                }
            }
        }
    }
}

/* Draws the count of player k's timed KO panel on the two-player screen each frame while it is
   on: func_0026B840 with a panel about half the size; k = 1 sits 0xC0 lower. */
//@ func_0026D1D0 0x26d1d0
static void func_0026D1D0(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    T26AQuad *q;
    T26AQuad *q2;
    u64 *hd;
    int ofs;
    int n;
    int i;
    int a;
    int c;
    int dd;
    int t;
    int d;
    int e;
    int u;
    int tv;
    f32 p;
    f32 f;
    f32 w;
    f32 h;
    f32 fx;
    int x;
    int y;
    f32 fy;
    QVec v;
    QVec v2;
    ofs = 0;
    if (D_004E2F70[0] & 2) {
        ofs = (k == 0) ? 0 : 0xC0;
    }
    n = func_001A7980(r->f1C);
    v.z = 0.0f;
    v.w = 0.0f;
    /* the panel behind the digits: grows in, fades out, or stands still */
    if (r->f26 == 0) {
        p = 1.0f - (f32)(u32)r->f25 / 20.0f;
        w = 25.0f + 25.0f * 0.3f * p;
        h = 21.0f + 21.0f * 0.3f * p;
        v.x = 480.0f - 0.5f * (w - 25.0f);
        v.y = 157.0f + ofs - 0.5f * (h - 21.0f);
        q = &b->part[k].fC30;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
    } else if (r->f26 == 4) {
        p = (f32)(u32)r->f25 / 120.0f;
        w = 25.0f + 0.2f * p;
        h = 21.0f + 0.2f * p;
        v.x = 480.0f - 0.5f * (w - 25.0f);
        v.y = 157.0f + ofs - 0.5f * (h - 21.0f);
        q = &b->part[k].fC30;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
    } else {
        w = 30.0f;
        h = 25.0f;
        v.x = 477.0f;
        v.y = 153.0f + ofs;
        q = &b->part[k].fC30;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = T26A_GREY;
    }
    /* the digits of the count shown now (a) and of the next step (c) */
    a = r->f1C;
    dd = r->f14 - a;
    if (dd >= 100) {
        c = a + 100;
    } else if (dd >= 10) {
        c = a + 10;
    } else if (dd > 0) {
        c = a + 1;
    } else {
        c = a;
    }
    t = r->f25;
    for (i = 0; n > i; i++) {
        if (r->f26 == 0) {
            /* the start: the 0 grows and fades in */
            p = 1.0f - (f32)t / 20.0f;
            w = 18.0f + 18.0f * 0.3f * p;
            h = 21.0f + 21.0f * 0.3f * p;
            v.x = 467.0f - (w - 18.0f);
            v.y = 157.0f + ofs - (h - 21.0f);
            q = &b->part[k].fC80[4 - i];
            q->xyz0 = t26a_xyz(&v);
            v.x += w;
            v.y += h;
            q->xyz1 = t26a_xyz(&v);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
        } else if (r->f26 == 2) {
            /* the end: the count shrinks from 3.2 to 2.2 times its size and fades in, with an
               additive copy over it */
            p = 1.0f - (f32)t / 30.0f;
            v.x = 437 - i * 33;
            v.y = 120.0f + ofs;
            q = &b->part[k].fC80[4 - i];
            q2 = &b->part[k].fE30[4 - i];
            w = 21.0f * (2.2f + (1.0f - p));
            h = 25.0f * (2.2f + (1.0f - p));
            v.x -= 0.5f * (w - 21.0f * 2.2f);
            v.y -= 0.5f * (h - 25.0f * 2.2f);
            q->xyz0 = t26a_xyz(&v);
            q2->xyz0 = t26a_xyz(&v);
            v.x += w;
            v.y += h;
            q->xyz1 = t26a_xyz(&v);
            q2->xyz1 = t26a_xyz(&v);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
            q2->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(32.0f * p), 0x3F800000);
            d = a % 10;
            u = d % 5 * 40 + 200;
            tv = d / 5 * 48;
            q->uv0 = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(tv));
            q->uv1 = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(tv + 48));
            q2->uv0 = q->uv0;
            q2->uv1 = q->uv1;
            /* the copy's ALPHA_2: Cs * As + Cd */
            hd = &b->part[k].fE10.val;
            hd[0] = T26A_ALPHA(0, 2, 0, 1, 0);
            hd[1] = 0x43;
        } else if (r->f26 == 3) {
            /* the big count stands and fades out, while the copy grows and fades */
            v.x = 437 - i * 33;
            v.y = 120.0f + ofs;
            vu0CopyVector(&v2, &v);
            q = &b->part[k].fC80[4 - i];
            q2 = &b->part[k].fE30[4 - i];
            p = 1.0f - (f32)t / 120.0f;
            w = 21.0f * (2.2f + 1.4f * p);
            h = 25.0f * (2.2f + 1.4f * p);
            v2.x -= 0.5f * (w - 21.0f * 2.2f);
            v2.y -= 0.5f * (h - 25.0f * 2.2f);
            q2->xyz0 = t26a_xyz(&v2);
            v2.x += w;
            v2.y += h;
            q2->xyz1 = t26a_xyz(&v2);
            q2->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(32.0f * (1.0f - p)), 0x3F800000);
            /* set here, clamped in place below: written at its use the spill slots swap */
            f = (1.0f - p) * (1.0f - p);
            w = 21.0f * 2.2f;
            h = 25.0f * 2.2f;
            v.x -= 0.5f * (w - 21.0f * 2.2f);
            v.y -= 0.5f * (h - 25.0f * 2.2f);
            q->xyz0 = t26a_xyz(&v);
            v.x += w;
            v.y += h;
            q->xyz1 = t26a_xyz(&v);
            f = t26a_fmax(0.0f, f);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * f), 0x3F800000);
        } else {
            v.x = 464 - i * 16;
            v.y = 153.0f + ofs;
            fx = v.x;
            fy = v.y;
            d = a % 10;
            u = d % 5 * 40 + 200;
            tv = d / 5 * 48;
            e = c % 10;
            if (e == d) {
                /* a digit that stays */
                x = fx;
                y = fy;
                q = &b->part[k].fC80[4 - i];
                q->rgbaq = T26A_GREY;
                q->uv0 = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(tv));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(tv + 48));
                q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
                q->xyz1 = T26A_XYZ(T26A_X(x + 21), T26A_Y8(T26A_SY(y) + 0x1C));
                q = &b->part[k].fE30[4 - i];
                q->xyz0 = 0;
                q->xyz1 = 0;
            } else {
                /* a digit that changes: the old one fades out, the new one unfolds over it */
                /* the position before the pointer: y set lower down shifts the loop's preheader */
                x = fx;
                y = fy;
                q = &b->part[k].fC80[4 - i];
                p = 1.0f - (f32)t / 20.0f;
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - p)), 0x3F800000);
                q->uv0 = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(tv));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(tv + 48));
                q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
                q->xyz1 = T26A_XYZ(T26A_X(x + 21), T26A_Y8(T26A_SY(y) + 0x1C));
                u = e % 5 * 40 + 200;
                tv = e / 5 * 48;
                w = 21.0f + 21.0f * (1.0f - p);
                h = 25.0f * p;
                v.x += 46.0f * (1.0f - p);
                v.y += 0.5f * (25.0f - h);
                q = &b->part[k].fE30[4 - i];
                q->xyz0 = t26a_xyz(&v);
                v.x += w;
                v.y += h;
                q->xyz1 = t26a_xyz(&v);
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
                q->uv0 = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(tv));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(tv + 48));
            }
        }
        a /= 10;
        c /= 10;
    }
    if (r->f25 > 0) {
        r->f25--;
        if (r->f25 == 0) {
            if (r->f26 == 0) {
                r->f26 = 1;
            } else if (r->f26 == 2) {
                r->f1C = r->f14;
                r->f25 = 0x78;
                r->f26 = 3;
            } else if (r->f26 == 3) {
                r->f26 = 4;
                func_00270420(k);
            } else {
                dd = r->f14 - r->f1C;
                if (dd >= 100) {
                    r->f1C += 100;
                } else if (dd >= 10) {
                    r->f1C += 10;
                } else if (dd > 0) {
                    r->f1C += 1;
                }
                if (r->f1C < r->f14) {
                    r->f25 = 0x14;
                }
            }
        }
    }
}

/* Draws player k's KO counter on the one-player screen each frame: the digits stand still or
   roll to the next count (steps of 100 / 10 / 1); func_0026F750 is the two-player version. */
//@ func_0026EBA0 0x26eba0
void func_0026EBA0(int k) {
    T26ABuf *b;
    T26ARec *r;
    int j;
    int a;
    int c;
    int n;
    int dd;
    int t;
    int d;
    int e;
    int u;
    int w;
    int x;
    f32 f;
    T26AStrip *s;
    T26AQuad *q;
    r = &D_00583100.r[k];
    b = D_005833E0[SPR(int, 0x150)];
    if (r->f26 < 4) {
        func_0026B840(k);
    } else {
        func_0026A9A0(k);
    }
    /* the digits of the count shown now (a) and of the next step (c) */
    n = func_001A7980(r->f18);
    a = r->f18;
    dd = r->f10 - a;
    if (dd >= 100) {
        c = a + 100;
    } else if (dd >= 10) {
        c = a + 10;
    } else if (dd > 0) {
        c = a + 1;
    } else {
        c = a;
    }
    for (j = 0; j < n; j++) {
        d = a % 10;
        u = d % 5 * 40 + 200;
        w = d / 5 * 48;
        x = 432 - j * 27;
        e = c % 10;
        if (e == d || r->f24 == 0 || r->f26 < 4) {
            /* a digit that stays: no flash, no roll */
            q = &b->part[k].f3C0;
            if (r->f26 < 4) {
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x20, 0x3F800000);
            } else {
                q->rgbaq = T26A_GREY;
            }
            s = &b->part[k].f410[4 - j];
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
            /* the two halves in this order here only: the original's `or` has them swapped */
            s->v[1].uv = (u64)T26A_TO(w) << 16 | (u64)T26A_TO(u + 40);
            s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
            s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x174));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x174));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x1A5));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x1A5));
            if (r->f26 < 4) {
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x20, 0x3F800000);
            }
            q = &b->part[k].fAA0[4 - j];
            q->xyz0 = 0;
            q->xyz1 = 0;
            s = &b->part[k].f640[4 - j][0];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &b->part[k].f640[4 - j][1];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        } else {
            /* a digit that changes: t = the step of its roll, two frames later per place */
            t = 11 - r->f24 - j * 2;
            /* 0-3: the flash */
            if (t >= 0 && t < 4) {
                q = &b->part[k].fAA0[4 - j];
                q->uv0 = SCE_GS_SET_UV(T26A_TO(0x1E8), T26A_TO(t * 28 + 0x38));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(0x1FF), T26A_TO(t * 28 + 0x54));
                q->xyz0 = T26A_XYZ(T26A_X(x - 0x24), T26A_Y8(0x150));
                q->xyz1 = T26A_XYZ(T26A_X(x + 0x3C), T26A_Y8(0x1D2));
            } else {
                q = &b->part[k].fAA0[4 - j];
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            /* 3-9: the old digit splits in two halves that drift apart and fade out */
            if (t >= 3 && t < 10) {
                f = (f32)(t - 3) / 7.0f;
                s = &b->part[k].f640[4 - j][0];
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - f)), 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                s->v[0].xyz = T26A_XYZ(T26A_X(x + (int)(16.0f * f * f)), T26A_Y8(T26A_SY(320 - (int)(24.0f * f * f))));
                s->v[1].xyz = T26A_XYZ(T26A_X(x + (int)(16.0f * f * f) + 0x24), T26A_Y8(T26A_SY(320 - (int)(24.0f * f * f))));
                s->v[2].xyz = T26A_XYZ(T26A_X(x + (int)(16.0f * f * f)), T26A_Y8(T26A_SY(320 - (int)(24.0f * f * f)) + 0x31));
                s->v[3].xyz = T26A_XYZ(T26A_X(x + (int)(16.0f * f * f) + 0x24), T26A_Y8(T26A_SY(320 - (int)(24.0f * f * f)) + 0x31));
                s->v[3].xyz = s->v[2].xyz;
                s = &b->part[k].f640[4 - j][1];
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - f)), 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                s->v[0].xyz = T26A_XYZ(T26A_X(x - (int)(16.0f * f * f)), T26A_Y8(T26A_SY(320 + (int)(24.0f * f * f))));
                s->v[1].xyz = T26A_XYZ(T26A_X(x - (int)(16.0f * f * f) + 0x24), T26A_Y8(T26A_SY(320 + (int)(24.0f * f * f))));
                s->v[2].xyz = T26A_XYZ(T26A_X(x - (int)(16.0f * f * f)), T26A_Y8(T26A_SY(320 + (int)(24.0f * f * f)) + 0x31));
                s->v[3].xyz = T26A_XYZ(T26A_X(x - (int)(16.0f * f * f) + 0x24), T26A_Y8(T26A_SY(320 + (int)(24.0f * f * f)) + 0x31));
                s->v[0].xyz = s->v[1].xyz;
                s = &b->part[k].f410[4 - j];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            } else {
                s = &b->part[k].f640[4 - j][0];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
                s = &b->part[k].f640[4 - j][1];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            }
            /* 8-11: the new digit fades in */
            if (t >= 8 && t < 12) {
                u = e % 5 * 40 + 200;
                w = e / 5 * 48;
                f = (f32)(t - 8) / 4.0f;
                s = &b->part[k].f410[4 - j];
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * f), 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                s->v[0].xyz = T26A_XYZ(T26A_X(x - (int)(4.0f * f)), T26A_Y8(T26A_SY(320 + (int)(4.0f * f))));
                s->v[1].xyz = T26A_XYZ(T26A_X(x - (int)(4.0f * f) + 0x24), T26A_Y8(T26A_SY(320 + (int)(4.0f * f))));
                s->v[2].xyz = T26A_XYZ(T26A_X(x - (int)(4.0f * f)), T26A_Y8(T26A_SY(320 + (int)(4.0f * f)) + 0x31));
                s->v[3].xyz = T26A_XYZ(T26A_X(x - (int)(4.0f * f) + 0x24), T26A_Y8(T26A_SY(320 + (int)(4.0f * f)) + 0x31));
            }
        }
        a /= 10;
        c /= 10;
    }
    if (r->f24 > 0) {
        r->f24--;
        if (r->f24 == 0) {
            a = r->f18;
            dd = r->f10 - a;
            if (dd >= 100) {
                r->f18 = a + 100;
            } else if (dd >= 10) {
                r->f18 = a + 10;
            } else if (dd > 0) {
                r->f18 = a + 1;
            }
            if (r->f18 < r->f10) {
                r->f24 = 11;
            }
            if (a / 50 != r->f18 / 50) {
                func_00277A00(k, r->f18);
            }
        }
    }
}

/* Draws player k's KO counter on the two-player screen each frame: the digits stand still or
   roll to the next count (steps of 100 / 10 / 1); k = 1 sits 0xC0 lower. */
//@ func_0026F750 0x26f750
void func_0026F750(int k) {
    T26ABuf *b;
    T26ARec *r;
    int j;
    int a;
    int c;
    int n;
    int dd;
    int y;
    int off;
    int t;
    int d;
    int e;
    int u;
    int w;
    int x;
    f32 f;
    T26AStrip *s;
    T26AQuad *q;
    r = &D_00583100.r[k];
    b = D_005833E0[SPR(int, 0x150)];
    off = 0;
    if (D_004E2F70[0] & 2) {
        off = (k == 0) ? 0 : 0xC0;
    }
    if (r->f26 < 4) {
        func_0026D1D0(k);
    } else {
        func_0026A9A0(k);
    }
    /* the digits of the count shown now (a) and of the next step (c) */
    n = func_001A7980(r->f18);
    a = r->f18;
    dd = r->f10 - a;
    if (dd >= 100) {
        c = a + 100;
    } else if (dd >= 10) {
        c = a + 10;
    } else if (dd > 0) {
        c = a + 1;
    } else {
        c = a;
    }
    for (j = 0; j < n; j++) {
        y = off + 0x9D;
        d = a % 10;
        u = d % 5 * 40 + 200;
        w = d / 5 * 48;
        x = 468 - j * 13;
        e = c % 10;
        if (e == d || r->f24 == 0 || r->f26 < 4) {
            /* a digit that stays: no flash, no roll */
            q = &b->part[k].f3C0;
            if (r->f26 < 4) {
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x20, 0x3F800000);
            } else {
                q->rgbaq = T26A_GREY;
            }
            s = &b->part[k].f410[4 - j];
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
            /* the two halves in this order here only: the original's `or` has them swapped */
            s->v[1].uv = (u64)T26A_TO(w) << 16 | (u64)T26A_TO(u + 40);
            s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
            s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x12), T26A_Y8(T26A_SY(y)));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y) + 0x18));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x12), T26A_Y8(T26A_SY(y) + 0x18));
            if (r->f26 < 4) {
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x20, 0x3F800000);
            }
            q = &b->part[k].fAA0[4 - j];
            q->xyz0 = 0;
            q->xyz1 = 0;
            s = &b->part[k].f640[4 - j][0];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &b->part[k].f640[4 - j][1];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        } else {
            /* a digit that changes: t = the step of its roll, two frames later per place */
            t = 11 - r->f24 - j * 2;
            /* 0-3: the flash */
            if (t >= 0 && t < 4) {
                q = &b->part[k].fAA0[4 - j];
                q->uv0 = SCE_GS_SET_UV(T26A_TO(0x1E8), T26A_TO(t * 28 + 0x38));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(0x1FF), T26A_TO(t * 28 + 0x54));
                q->xyz0 = T26A_XYZ(T26A_X(x - 0x12), T26A_Y8(T26A_SY(y - 0x10)));
                q->xyz1 = T26A_XYZ(T26A_X(x + 0x1E), T26A_Y8(T26A_SY(y - 0x10) + 0x40));
            } else {
                q = &b->part[k].fAA0[4 - j];
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            /* 3-9: the old digit splits in two halves that drift apart and fade out */
            if (t >= 3 && t < 10) {
                f = (f32)(t - 3) / 7.0f;
                s = &b->part[k].f640[4 - j][0];
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - f)), 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                s->v[0].xyz = T26A_XYZ(T26A_X(x + (int)(8.0f * f * f)), T26A_Y8(T26A_SY(y - (int)(12.0f * f * f))));
                s->v[1].xyz = T26A_XYZ(T26A_X(x + (int)(8.0f * f * f) + 0x12), T26A_Y8(T26A_SY(y - (int)(12.0f * f * f))));
                s->v[2].xyz = T26A_XYZ(T26A_X(x + (int)(8.0f * f * f)), T26A_Y8(T26A_SY(y - (int)(12.0f * f * f)) + 0x18));
                s->v[3].xyz = T26A_XYZ(T26A_X(x + (int)(8.0f * f * f) + 0x12), T26A_Y8(T26A_SY(y - (int)(12.0f * f * f)) + 0x18));
                s->v[3].xyz = s->v[2].xyz;
                s = &b->part[k].f640[4 - j][1];
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - f)), 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                s->v[0].xyz = T26A_XYZ(T26A_X(x - (int)(8.0f * f * f)), T26A_Y8(T26A_SY(y + (int)(12.0f * f * f))));
                s->v[1].xyz = T26A_XYZ(T26A_X(x - (int)(8.0f * f * f) + 0x12), T26A_Y8(T26A_SY(y + (int)(12.0f * f * f))));
                s->v[2].xyz = T26A_XYZ(T26A_X(x - (int)(8.0f * f * f)), T26A_Y8(T26A_SY(y + (int)(12.0f * f * f)) + 0x18));
                s->v[3].xyz = T26A_XYZ(T26A_X(x - (int)(8.0f * f * f) + 0x12), T26A_Y8(T26A_SY(y + (int)(12.0f * f * f)) + 0x18));
                s->v[0].xyz = s->v[1].xyz;
                s = &b->part[k].f410[4 - j];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            } else {
                s = &b->part[k].f640[4 - j][0];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
                s = &b->part[k].f640[4 - j][1];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            }
            /* 8-11: the new digit fades in */
            if (t >= 8 && t < 12) {
                u = e % 5 * 40 + 200;
                f = (f32)(t - 8) / 4.0f;
                w = e / 5 * 48;
                s = &b->part[k].f410[4 - j];
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * f), 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                s->v[0].xyz = T26A_XYZ(T26A_X(x - (int)(2.0f * f)), T26A_Y8(T26A_SY(y + (int)(2.0f * f))));
                s->v[1].xyz = T26A_XYZ(T26A_X(x - (int)(2.0f * f) + 0x12), T26A_Y8(T26A_SY(y + (int)(2.0f * f))));
                s->v[2].xyz = T26A_XYZ(T26A_X(x - (int)(2.0f * f)), T26A_Y8(T26A_SY(y + (int)(2.0f * f)) + 0x18));
                s->v[3].xyz = T26A_XYZ(T26A_X(x - (int)(2.0f * f) + 0x12), T26A_Y8(T26A_SY(y + (int)(2.0f * f)) + 0x18));
            }
        }
        a /= 10;
        c /= 10;
    }
    if (r->f24 > 0) {
        r->f24--;
        if (r->f24 == 0) {
            a = r->f18;
            dd = r->f10 - a;
            if (dd >= 100) {
                r->f18 = a + 100;
            } else if (dd >= 10) {
                r->f18 = a + 10;
            } else if (dd > 0) {
                r->f18 = a + 1;
            }
            if (r->f18 < r->f10) {
                r->f24 = 11;
            }
            if (a / 50 != r->f18 / 50) {
                func_00277A00(k, r->f18);
            }
        }
    }
}

//@ func_00270420 0x270420
void func_00270420(int k) {
    u32 n = T26A_KO(k);
    T26ARec *r = &D_00583100.r[k];
    if (r->f26 == 1) {
            if (r->f25 > 0) {
                r->f14 = n - r->f20;
            } else {
                r->f1C = r->f14;
                r->f14 = n - r->f20;
                r->f25 = 0x14;
            }
            return;
        }
        if (r->f24 > 0) {
            r->f10 = n;
        } else {
            r->f18 = r->f10;
            r->f10 = n;
            r->f24 = 0xB;
        }
}

//@ func_002704E0 0x2704e0
void func_002704E0(int k) {
    T26ARec *r = &D_00583100.r[k];
    if (!(D_004E2F70[0] & 8)) {
        func_0026A9A0(k);
        r->f26 = 0;
        r->f1C = 0;
        r->f20 = T26A_KO(k);
        r->f14 = 0;
        r->f25 = 0x14;
    }
}

//@ func_00270570 0x270570
void func_00270570(int k) {
    T26ARec *r = &D_00583100.r[k];
    if (!(D_004E2F70[0] & 8)) {
        r->f26 = 2;
        r->f14 = T26A_KO(k) - r->f20;
        r->f1C = r->f14;
        r->f25 = 0x1E;
    }
}

//@ func_002705F0 0x2705f0
static void func_002705F0(int k) {
    T26ARec *r = &D_00583100.r[k];
    int i;
    int j;
    T26AQuad *q;
    T26AStrip *s;
    r->f04 = 0;
    r->f2A = 5;
    r->f08 = 1;
    for (i = 0; i < 2; i++) {
        q = &D_00583100.buf[i]->part[k].fFE0;
        q->xyz0 = 0;
        q->xyz1 = 0;
        for (j = 0; j < 5; j++) {
            s = &D_00583100.buf[i]->part[k].f1030[j];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &D_00583100.buf[i]->part[k].f1280[j];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
    }
}

//@ func_002706D0 0x2706d0
void func_002706D0(int k) {
    T26ARec *r = &D_00583100.r[k];
    int i;
    int j;
    T26AQuad *q;
    T26AStrip *s;
    T26AHdr *t;
    r->f04 = 0;
    r->f0C = 1;
    r->f08 = 1;
    r->f2A = 5;
    for (i = 0; i < 2; i++) {
        q = &D_00583100.buf[i]->part[k].fFE0;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EFE), 0);
        q->rgbaq = T26A_GREY;
        q->uv0 = SCE_GS_SET_UV(0x8, 0xB88);
        q->uv1 = SCE_GS_SET_UV(0x308, 0xE08);
        q->xyz0 = T26A_XYZ(T26A_X(0x1D1), T26A_Y8(0xE5));
        q->xyz1 = T26A_XYZ(T26A_X(0x1FA), T26A_Y8(0x10C));
        q->xyz0 = 0;
        q->xyz1 = 0;
        for (j = 0; j < 5; j++) {
            s = &D_00583100.buf[i]->part[k].f1030[j];
            func_00105B60(s->hdr, func_00107040(D_004E3070[0], 0x3EF1), 0);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &D_00583100.buf[i]->part[k].f1280[j];
            func_00105B60(s->hdr, func_00107040(D_004E3070[0], 0x3EF1), 0);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
        t = &D_00583100.buf[i]->part[k].f14B0;
        func_00105190(t->tag);
        t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
        t->reg = 0x43;
        t = &D_00583100.buf[i]->part[k].f1260;
        func_00105190(t->tag);
        t->val = T26A_ALPHA(0, 2, 0, 1, 0);
        t->reg = 0x43;
    }
}

//@ func_00270910 0x270910
void func_00270910(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26AHud *const h = &D_00583100;
    int y;
    int off;
    int i;
    int j;
    T26AQuad *q;
    T26AStrip *s;
    T26AHdr *t;
    off = 0;
    if (D_004E2F70[0] & 2) {
        off = (k == 0) ? 0 : 0xC0;
    }
    r->f04 = 0;
    r->f0C = 1;
    r->f08 = 1;
    r->f2A = 5;
    y = off + 0x8F;
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->part[k].fFE0;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EFE), 0);
        q->rgbaq = T26A_GREY;
        q->uv0 = SCE_GS_SET_UV(0x8, 0xB88);
        q->uv1 = SCE_GS_SET_UV(0x308, 0xE08);
        q->xyz0 = T26A_XYZ(T26A_X(0x1B0), T26A_Y8(T26A_SY(y)));
        q->xyz1 = T26A_XYZ(T26A_X(0x1C4), T26A_Y8(T26A_SY(y) + 0x13));
        q->xyz0 = 0;
        q->xyz1 = 0;
        for (j = 0; j < 5; j++) {
            s = &h->buf[i]->part[k].f1030[j];
            func_00105B60(s->hdr, func_00107040(D_004E3070[0], 0x3EF1), 0);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &h->buf[i]->part[k].f1280[j];
            func_00105B60(s->hdr, func_00107040(D_004E3070[0], 0x3EF1), 0);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
        t = &h->buf[i]->part[k].f14B0;
        func_00105190(t->tag);
        t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
        t->reg = 0x43;
        t = &h->buf[i]->part[k].f1260;
        func_00105190(t->tag);
        t->val = T26A_ALPHA(0, 2, 0, 1, 0);
        t->reg = 0x43;
    }
}

/* Draws player k's third counter panel (it follows the game state word D_004E2DF8) on the
   one-player screen each frame while it is on: the panel and the digits in the mode f2A (0 start,
   1 counting by one, 2 at each 50, 3 reached, 4 the end, 5 off); then runs the mode's frame
   counter f04. func_00273AA0 is the two-player version. */
//@ func_00270C00 0x270c00
void func_00270C00(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    int total = D_004E2DF8[0];
    QVec pos;
    QVec v;
    QVec d;
    QVec m[4];
    f32 ang;
    int next;
    int n;
    int i;
    int a;
    int c;
    T26AQuad *q;
    T26AStrip *s;
    f32 z;
    f32 p;
    f32 z2;
    f32 w;
    f32 h;
    f32 w2;
    f32 h2;
    if (r->f2A == 5) {
        if (r->f0C < total) {
            r->f0C = total;
            r->f2A = 0;
            r->f04 = 5;
        } else {
            if (total == 0) {
                r->f0C = 1;
            }
            return;
        }
    }
    if (r->f2A == 3 && r->f0C < total) {
        r->f0C = total;
        r->f2A = 1;
        r->f04 = 4;
    }
    if (r->f2A != 4 && total == 0) {
        r->f2A = 4;
        r->f04 = 0x2D;
        return;
    }
    /* the count shown (a) and the next one (c), digit by digit from the right */
    n = func_001A7980(r->f08);
    next = r->f08 + 1 > r->f0C ? r->f0C : r->f08 + 1;
    a = r->f08;
    c = next;
    pos.x = 465.0f;
    pos.y = 197.0f;
    pos.z = 0.0f;
    pos.w = 0.0f;
    switch (r->f2A) {
    case 0:
        /* the start (5 frames): the panel grows by a fifth and fades in, the digits with it */
        p = (f32)(5 - r->f04) / 5.0f;
        z = 1.0f + 0.2f * p;
        w = 41.0f * z;
        h = 34.0f * z;
        vu0CopyVector(&v, &pos);
        v.x -= 0.5f * (w - 41.0f);
        v.y -= 0.5f * (h - 34.0f);
        q = &b->part[k].fFE0;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * t26a_fmin(1.0f, 2.0f * p)), 0x3F800000);
        z = 1.0f + 0.2f * p;
        w = 28.0f * z;
        h = 34.0f * z;
        vu0CopyVector(&v, &pos);
        v.x -= 0.5f * (w - 28.0f);
        v.y -= 0.5f * (h - 34.0f);
        for (i = 0; n > i; i++, a /= 10) {
            v.x -= 20.0f;
            s = &b->part[k].f1030[4 - i];
            func_001A79D0(a % 10, s->hdr);
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w;
            v.y += h;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
            s = &b->part[k].f1280[4 - i];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
        break;
    case 1:
        /* a step of the count (4 frames): a digit that stays is drawn as it is; of one that changes
           the old digit fades out and the new one turns a quarter round into its place */
        p = (f32)(4 - r->f04) / 4.0f;
        w = 41.0f;
        h = 34.0f;
        vu0CopyVector(&v, &pos);
        q = &b->part[k].fFE0;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = T26A_GREY;
        z = 1.0f + 0.3f * (1.0f - p);
        pos.x += 14.0f;
        pos.y += 17.0f;
        w = 28.0f * z;
        h = 34.0f * z;
        for (i = 0; n > i; i++, a /= 10, c /= 10) {
            pos.x -= 20.0f;
            if (c % 10 == a % 10) {
                vu0CopyVector(&v, &pos);
                w2 = 28.0f;
                h2 = 34.0f;
                s = &b->part[k].f1030[4 - i];
                v.x -= 0.5f * w2;
                v.y -= 0.5f * h2;
                s->v[0].xyz = t26a_xyz(&v);
                v.x += w2;
                s->v[1].xyz = t26a_xyz(&v);
                v.x -= w2;
                v.y += h2;
                s->v[2].xyz = t26a_xyz(&v);
                v.x += w2;
                s->v[3].xyz = t26a_xyz(&v);
                s->rgbaq = T26A_GREY;
                func_001A79D0(a % 10, s->hdr);
                s = &b->part[k].f1280[4 - i];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            } else {
                ang = 1.5707964f * (1.0f - p);
                vu0Micro70(m, (void *)0x70000000, ang);
                v.x = 0.5f * w;
                v.y = 0.0f;
                v.z = 0.5f * h;
                v.w = 1.0f;
                vu0ApplyMatrix(&d, m, &v);
                s = &b->part[k].f1280[4 - i];
                v.x = pos.x - d.x;
                v.y = pos.y - d.z;
                v.z = pos.z;
                v.w = 0.0f;
                func_001A79D0(c % 10, s->hdr);
                s->v[0].xyz = t26a_xyz(&v);
                v.x = pos.x + d.z;
                v.y = pos.y - d.x;
                v.z = pos.z;
                v.w = 0.0f;
                s->v[1].xyz = t26a_xyz(&v);
                v.x = pos.x - d.z;
                v.y = pos.y + d.x;
                v.z = pos.z;
                v.w = 0.0f;
                s->v[2].xyz = t26a_xyz(&v);
                v.x = pos.x + d.x;
                v.y = pos.y + d.z;
                v.z = pos.z;
                v.w = 0.0f;
                s->v[3].xyz = t26a_xyz(&v);
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(255.0f * p * p), 0x3F800000);
                vu0CopyVector(&v, &pos);
                w2 = 28.0f;
                h2 = 34.0f;
                s = &b->part[k].f1030[4 - i];
                func_001A79D0(a % 10, s->hdr);
                v.x -= 0.5f * w2;
                v.y -= 0.5f * h2;
                s->v[0].xyz = t26a_xyz(&v);
                v.x += w2;
                s->v[1].xyz = t26a_xyz(&v);
                v.x -= w2;
                v.y += h2;
                s->v[2].xyz = t26a_xyz(&v);
                v.x += w2;
                s->v[3].xyz = t26a_xyz(&v);
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - p)), 0x3F800000);
            }
        }
        break;
    case 2:
        /* at each 50 (30 frames): the count stands out, a second copy grows over it and fades out */
        p = (f32)(0x1E - r->f04) / 30.0f;
        z2 = 1.0f + 3.0f * (p * p);
        w2 = 28.0f * z2;
        h2 = 34.0f * z2;
        z = 1.0f + p;
        w = 28.0f * z;
        h = 34.0f * z;
        vu0CopyVector(&v, &pos);
        v.x += 14.0f;
        v.y += 17.0f;
        for (i = 0; n > i; i++, a /= 10) {
            v.x -= 20.0f * z;
            s = &b->part[k].f1030[4 - i];
            func_001A79D0(a % 10, s->hdr);
            v.x -= 0.5f * w;
            v.y -= 0.5f * h;
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w;
            v.y += h;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = T26A_GREY;
            v.x -= 0.5f * w;
            v.y -= 0.5f * h;
            s = &b->part[k].f1280[4 - i];
            func_001A79D0(a % 10, s->hdr);
            v.x -= 0.5f * w2;
            v.y -= 0.5f * h2;
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w2;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w2;
            v.y += h2;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w2;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(192.0f * (1.0f - p * p)), 0x3F800000);
            v.x -= 0.5f * w2;
            v.y -= 0.5f * h2;
        }
        break;
    case 3:
        /* the count is reached (90 frames): it stands and fades out */
        p = (f32)(0x5A - r->f04) / 90.0f;
        w = 41.0f;
        h = 34.0f;
        vu0CopyVector(&v, &pos);
        q = &b->part[k].fFE0;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - p)), 0x3F800000);
        vu0CopyVector(&v, &pos);
        w = 28.0f;
        h = 34.0f;
        for (i = 0; n > i; i++, a /= 10) {
            v.x -= 20.0f;
            s = &b->part[k].f1030[4 - i];
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w;
            v.y += h;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - p)), 0x3F800000);
            func_001A79D0(a % 10, s->hdr);
            v.x -= w;
            v.y -= h;
            s = &b->part[k].f1280[4 - i];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
        break;
    case 4:
        /* the end (45 frames): it flashes once, a copy grows over it */
        p = (f32)(0x2D - r->f04) / 45.0f;
        z = 1.0f + p * p;
        p = p * 2.0f;
        /* the constant first: `p >= 1.0f` compiles to the other branch */
        if (1.0f <= p) {
            p = 2.0f - p;
        }
        w = 28.0f;
        h = 34.0f;
        w2 = w * z;
        h2 = h * z;
        vu0CopyVector(&v, &pos);
        q = &b->part[k].fFE0;
        q->xyz0 = t26a_xyz(&v);
        v.x += 41.0f;
        v.y += 34.0f;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
        vu0CopyVector(&v, &pos);
        v.x += 0.5f * w;
        v.y += 0.5f * h;
        for (i = 0; n > i; i++, a /= 10) {
            v.x -= 20.0f;
            s = &b->part[k].f1030[4 - i];
            v.x -= 0.5f * w;
            v.y -= 0.5f * h;
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w;
            v.y += h;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
            func_001A79D0(a % 10, s->hdr);
            v.x -= 0.5f * w;
            v.y -= 0.5f * h;
            s = &b->part[k].f1280[4 - i];
            func_001A79D0(a % 10, s->hdr);
            v.x -= 0.5f * w2;
            v.y -= 0.5f * h2;
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w2;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w2;
            v.y += h2;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w2;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(64.0f * p * p), 0x3F800000);
            v.x -= 0.5f * w2;
            v.y -= 0.5f * h2;
        }
        break;
    case 5:
        break;
    }
    if (D_004E2F70[0] & 0x2800000) {
        return;
    }
    if (r->f26 == 1 && r->f2A == 3) {
        return;
    }
    if (r->f04 > 0) {
        r->f04--;
        if (r->f04 == 0) {
            switch (r->f2A) {
            case 0:
                r->f2A = 1;
                r->f04 = 4;
                break;
            case 1:
                r->f08 = next;
                if (next % 50 == 0 && next > 0) {
                    r->f2A = 2;
                    r->f04 = 0x1E;
                } else if (r->f08 >= r->f0C) {
                    r->f2A = 3;
                    r->f04 = 0x5A;
                } else {
                    r->f04 = 4;
                }
                break;
            case 2:
                if (r->f08 >= r->f0C) {
                    r->f2A = 3;
                    r->f04 = 0x5A;
                } else {
                    r->f2A = 1;
                    r->f04 = 4;
                    r->f08 = r->f0C;
                }
                break;
            case 3:
                r->f2A = 4;
                r->f04 = 0x2D;
                break;
            case 4:
                r->f2A = 5;
                func_002705F0(k);
                r->f0C = total;
                break;
            case 5:
                break;
            }
        }
    }
}

/* func_00270C00 for the two-player screen: a panel half the size, the player's own count
   (T26A_COUNT; D_004E2DF8 is that of player 0); k = 1 sits 0xC0 lower. The end does not store the count
   reached again. */
//@ func_00273AA0 0x273aa0
void func_00273AA0(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    int total;
    f32 ofs = 0.0f;
    QVec pos;
    QVec v;
    QVec d;
    QVec m[4];
    f32 ang;
    int next;
    int n;
    int i;
    int a;
    int c;
    T26AQuad *q;
    T26AStrip *s;
    f32 z;
    f32 p;
    f32 z2;
    f32 w;
    f32 h;
    f32 w2;
    f32 h2;
    total = T26A_COUNT(k);
    if (D_004E2F70[0] & 2) {
        ofs = (k == 0) ? 0 : 0xC0;
    }
    if (r->f2A == 5) {
        if (r->f0C < total) {
            r->f0C = total;
            r->f2A = 0;
            r->f04 = 5;
        } else {
            if (total == 0) {
                r->f0C = 1;
            }
            return;
        }
    }
    if (r->f2A == 3 && r->f0C < total) {
        r->f0C = total;
        r->f2A = 1;
        r->f04 = 4;
    }
    if (r->f2A != 4 && total == 0) {
        r->f2A = 4;
        r->f04 = 0x2D;
        return;
    }
    /* the count shown (a) and the next one (c), digit by digit from the right */
    n = func_001A7980(r->f08);
    next = r->f08 + 1 > r->f0C ? r->f0C : r->f08 + 1;
    a = r->f08;
    c = next;
    pos.x = 432.0f;
    pos.y = 143.0f + ofs;
    pos.z = 0.0f;
    pos.w = 0.0f;
    switch (r->f2A) {
    case 0:
        /* the start (5 frames): the panel grows by a fifth and fades in, the digits with it */
        p = (f32)(5 - r->f04) / 5.0f;
        z = 1.0f + 0.2f * p;
        w = 20.0f * z;
        h = 17.0f * z;
        vu0CopyVector(&v, &pos);
        v.x -= 0.5f * (w - 20.0f);
        v.y -= 0.5f * (h - 17.0f);
        q = &b->part[k].fFE0;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * t26a_fmin(1.0f, 2.0f * p)), 0x3F800000);
        z = 1.0f + 0.2f * p;
        w = 14.0f * z;
        h = 17.0f * z;
        vu0CopyVector(&v, &pos);
        v.x -= 0.5f * (w - 14.0f);
        v.y -= 0.5f * (h - 17.0f);
        for (i = 0; n > i; i++, a /= 10) {
            v.x -= 10.0f;
            s = &b->part[k].f1030[4 - i];
            func_001A79D0(a % 10, s->hdr);
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w;
            v.y += h;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
            s = &b->part[k].f1280[4 - i];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
        break;
    case 1:
        /* a step of the count (4 frames): a digit that stays is drawn as it is; of one that changes
           the old digit fades out and the new one turns a quarter round into its place */
        p = (f32)(4 - r->f04) / 4.0f;
        w = 20.0f;
        h = 17.0f;
        vu0CopyVector(&v, &pos);
        q = &b->part[k].fFE0;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = T26A_GREY;
        z = 1.0f + 0.3f * (1.0f - p);
        pos.x += 7.0f;
        pos.y += 8.5f;
        w = 14.0f * z;
        h = 17.0f * z;
        for (i = 0; n > i; i++, a /= 10, c /= 10) {
            pos.x -= 10.0f;
            if (c % 10 == a % 10) {
                vu0CopyVector(&v, &pos);
                w2 = 14.0f;
                h2 = 17.0f;
                s = &b->part[k].f1030[4 - i];
                v.x -= 0.5f * w2;
                v.y -= 0.5f * h2;
                s->v[0].xyz = t26a_xyz(&v);
                v.x += w2;
                s->v[1].xyz = t26a_xyz(&v);
                v.x -= w2;
                v.y += h2;
                s->v[2].xyz = t26a_xyz(&v);
                v.x += w2;
                s->v[3].xyz = t26a_xyz(&v);
                s->rgbaq = T26A_GREY;
                func_001A79D0(a % 10, s->hdr);
                s = &b->part[k].f1280[4 - i];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            } else {
                ang = 1.5707964f * (1.0f - p);
                vu0Micro70(m, (void *)0x70000000, ang);
                v.x = 0.5f * w;
                v.y = 0.0f;
                v.z = 0.5f * h;
                v.w = 1.0f;
                vu0ApplyMatrix(&d, m, &v);
                s = &b->part[k].f1280[4 - i];
                v.x = pos.x - d.x;
                v.y = pos.y - d.z;
                v.z = pos.z;
                v.w = 0.0f;
                func_001A79D0(c % 10, s->hdr);
                s->v[0].xyz = t26a_xyz(&v);
                v.x = pos.x + d.z;
                v.y = pos.y - d.x;
                v.z = pos.z;
                v.w = 0.0f;
                s->v[1].xyz = t26a_xyz(&v);
                v.x = pos.x - d.z;
                v.y = pos.y + d.x;
                v.z = pos.z;
                v.w = 0.0f;
                s->v[2].xyz = t26a_xyz(&v);
                v.x = pos.x + d.x;
                v.y = pos.y + d.z;
                v.z = pos.z;
                v.w = 0.0f;
                s->v[3].xyz = t26a_xyz(&v);
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(255.0f * p * p), 0x3F800000);
                vu0CopyVector(&v, &pos);
                w2 = 14.0f;
                h2 = 17.0f;
                s = &b->part[k].f1030[4 - i];
                func_001A79D0(a % 10, s->hdr);
                v.x -= 0.5f * w2;
                v.y -= 0.5f * h2;
                s->v[0].xyz = t26a_xyz(&v);
                v.x += w2;
                s->v[1].xyz = t26a_xyz(&v);
                v.x -= w2;
                v.y += h2;
                s->v[2].xyz = t26a_xyz(&v);
                v.x += w2;
                s->v[3].xyz = t26a_xyz(&v);
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - p)), 0x3F800000);
            }
        }
        break;
    case 2:
        /* at each 50 (30 frames): the count stands out, a second copy grows over it and fades out */
        p = (f32)(0x1E - r->f04) / 30.0f;
        z2 = 1.0f + 3.0f * (p * p);
        w2 = 14.0f * z2;
        h2 = 17.0f * z2;
        z = 1.0f + p;
        w = 14.0f * z;
        h = 17.0f * z;
        vu0CopyVector(&v, &pos);
        v.x += 7.0f;
        v.y += 8.5f;
        for (i = 0; n > i; i++, a /= 10) {
            v.x -= 10.0f * z;
            s = &b->part[k].f1030[4 - i];
            func_001A79D0(a % 10, s->hdr);
            v.x -= 0.5f * w;
            v.y -= 0.5f * h;
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w;
            v.y += h;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = T26A_GREY;
            v.x -= 0.5f * w;
            v.y -= 0.5f * h;
            s = &b->part[k].f1280[4 - i];
            func_001A79D0(a % 10, s->hdr);
            v.x -= 0.5f * w2;
            v.y -= 0.5f * h2;
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w2;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w2;
            v.y += h2;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w2;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(192.0f * (1.0f - p * p)), 0x3F800000);
            v.x -= 0.5f * w2;
            v.y -= 0.5f * h2;
        }
        break;
    case 3:
        /* the count is reached (90 frames): it stands and fades out */
        p = (f32)(0x5A - r->f04) / 90.0f;
        w = 20.0f;
        h = 17.0f;
        vu0CopyVector(&v, &pos);
        q = &b->part[k].fFE0;
        q->xyz0 = t26a_xyz(&v);
        v.x += w;
        v.y += h;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - p)), 0x3F800000);
        vu0CopyVector(&v, &pos);
        w = 14.0f;
        h = 17.0f;
        for (i = 0; n > i; i++, a /= 10) {
            v.x -= 10.0f;
            s = &b->part[k].f1030[4 - i];
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w;
            v.y += h;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - p)), 0x3F800000);
            func_001A79D0(a % 10, s->hdr);
            v.x -= w;
            v.y -= h;
            s = &b->part[k].f1280[4 - i];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
        break;
    case 4:
        /* the end (45 frames): it flashes once, a copy grows over it */
        p = (f32)(0x2D - r->f04) / 45.0f;
        z = 1.0f + p * p;
        p = p * 2.0f;
        /* the constant first: `p >= 1.0f` compiles to the other branch */
        if (1.0f <= p) {
            p = 2.0f - p;
        }
        w = 14.0f;
        h = 17.0f;
        w2 = w * z;
        h2 = h * z;
        vu0CopyVector(&v, &pos);
        q = &b->part[k].fFE0;
        q->xyz0 = t26a_xyz(&v);
        v.x += 20.0f;
        v.y += 17.0f;
        q->xyz1 = t26a_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
        vu0CopyVector(&v, &pos);
        v.x += 0.5f * w;
        v.y += 0.5f * h;
        for (i = 0; n > i; i++, a /= 10) {
            v.x -= 10.0f;
            s = &b->part[k].f1030[4 - i];
            v.x -= 0.5f * w;
            v.y -= 0.5f * h;
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w;
            v.y += h;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * p), 0x3F800000);
            func_001A79D0(a % 10, s->hdr);
            v.x -= 0.5f * w;
            v.y -= 0.5f * h;
            s = &b->part[k].f1280[4 - i];
            func_001A79D0(a % 10, s->hdr);
            v.x -= 0.5f * w2;
            v.y -= 0.5f * h2;
            s->v[0].xyz = t26a_xyz(&v);
            v.x += w2;
            s->v[1].xyz = t26a_xyz(&v);
            v.x -= w2;
            v.y += h2;
            s->v[2].xyz = t26a_xyz(&v);
            v.x += w2;
            s->v[3].xyz = t26a_xyz(&v);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(64.0f * p * p), 0x3F800000);
            v.x -= 0.5f * w2;
            v.y -= 0.5f * h2;
        }
        break;
    case 5:
        break;
    }
    if (D_004E2F70[0] & 0x2800000) {
        return;
    }
    if (r->f26 == 1 && r->f2A == 3) {
        return;
    }
    if (r->f04 > 0) {
        r->f04--;
        if (r->f04 == 0) {
            switch (r->f2A) {
            case 0:
                r->f2A = 1;
                r->f04 = 4;
                break;
            case 1:
                r->f08 = next;
                if (next % 50 == 0 && next > 0) {
                    r->f2A = 2;
                    r->f04 = 0x1E;
                } else if (r->f08 >= r->f0C) {
                    r->f2A = 3;
                    r->f04 = 0x5A;
                } else {
                    r->f04 = 4;
                }
                break;
            case 2:
                if (r->f08 >= r->f0C) {
                    r->f2A = 3;
                    r->f04 = 0x5A;
                } else {
                    r->f2A = 1;
                    r->f04 = 4;
                    r->f08 = r->f0C;
                }
                break;
            case 3:
                r->f2A = 4;
                r->f04 = 0x2D;
                break;
            case 4:
                r->f2A = 5;
                func_002705F0(k);
                break;
            case 5:
                break;
            }
        }
    }
}

//@ func_00276980 0x276980
static void func_00276980(f32 *px, f32 *py, f32 w, f32 h, f32 sx, f32 sy) {
    if (px != NULL) {
        *px = (512.0f - w * sx) * 0.5f;
    }
    if (py != NULL) {
        if (D_004E2F70[0] & 2) {
            *py = (192.0f - h * sy) * 0.5f;
        } else {
            *py = (384.0f - h * sy) * 0.5f;
        }
    }
}

//@ func_00276A30 0x276a30
void func_00276A30(int k) {
    T26ARec *r = &D_00583100.r[k];
    int i;
    int j;
    T26AStrip *s;
    T26AHdr *t;
    u64 v;
    r->f28 = 0;
    r->f29 = 0;
    for (i = 0; i < 2; i++) {
        t = &D_00583100.buf[i]->part[k].f14D0;
        func_00105190(t->tag);
        if (D_004E2F70[0] & 2) {
                    if (k == 0) {
                        v = SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x6F);
                    } else if (k == 1) {
                        v = SCE_GS_SET_SCISSOR(0, 0x1FF, 0x70, 0xDF);
                    } else {
                        v = SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0xDF);
                    }
                    t->val = v;
                    t->reg = 0x41;
                } else {
                    t->val = SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0xDF);
                    t->reg = 0x41;
                }
        t = &D_00583100.buf[i]->part[k].f1720;
        func_00105190(t->tag);
        t->val = SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0xDF);
        t->reg = 0x41;
        for (j = 0; j < 5; j++) {
            s = &D_00583100.buf[i]->part[k].f14F0[j];
            func_00105B60(s->hdr, func_00107040(D_004E3070[0], 0x3EED), 0);
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(0xC88, 0x8);
            s->v[1].uv = SCE_GS_SET_UV(0xF08, 0x8);
            s->v[2].uv = SCE_GS_SET_UV(0xC88, 0x308);
            s->v[3].uv = SCE_GS_SET_UV(0xF08, 0x308);
            s->v[0].xyz = T26A_XYZ(T26A_X(0), T26A_Y8(0));
            s->v[1].xyz = T26A_XYZ(T26A_X(0x28), T26A_Y8(0));
            s->v[2].xyz = T26A_XYZ(T26A_X(0), T26A_Y8(0x38));
            s->v[3].xyz = T26A_XYZ(T26A_X(0x28), T26A_Y8(0x38));
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
    }
}

/* The KO count's digits while they are shown, each frame (one player): r->f29 (0..105) grows them from
   3.2 to 3.5 times their size, then blows them up flat; at 105 the strips of both buffers are cleared. */
//@ func_00276CA0 0x276ca0
void func_00276CA0(int k) {
    T26AHud *const h = &D_00583100;
    T26ARec *r = &h->r[k];
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    T26AStrip *s;
    QVec v;
    QVec pos;
    f32 f;
    f32 c;
    f32 sx;
    f32 sy;
    int a;
    int n;
    int j;
    int i;
    if ((int)r->f29 < 30) {
        f = (f32)(int)r->f29 / 30.0f;
        c = f * f * f;
        sx = sy = 12.8f + (3.2f - 12.8f) * c;
        a = (int)(80.0f * c);
    } else if ((int)r->f29 < 90) {
        c = (f32)((int)r->f29 - 30) / 60.0f;
        sx = sy = 3.2f + (3.5f - 3.2f) * c;
        a = (int)(-30.0f * c) + 80;
    } else {
        f = (f32)((int)r->f29 - 90) / 15.0f;
        c = f * f * f;
        sx = 3.5f + (9.6f - 3.5f) * c;
        sy = 3.5f + (0.0f - 3.5f) * c;
        a = (int)(-50.0f * c) + 50;
    }
    n = r->f28;
    pos.z = 0.0f;
    pos.w = 0.0f;
    func_00276980(&pos.x, &pos.y, 40.0f + 36.0f * (f32)(n - 1), 48.0f, sx, sy);
    pos.x += 36.0f * (f32)(n - 1) * sx;
    for (j = 0; n > j; j++) {
        vu0CopyVector(&v, &pos);
        s = &b->part[k].f14F0[4 - j];
        s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        s->v[0].xyz = t26a_xyz(&v);
        v.x += 40.0f * sx;
        s->v[1].xyz = t26a_xyz(&v);
        v.x -= 40.0f * sx;
        v.y += 48.0f * sy;
        s->v[2].xyz = t26a_xyz(&v);
        v.x += 40.0f * sx;
        s->v[3].xyz = t26a_xyz(&v);
        pos.x -= 36.0f * sx;
    }
    if (r->f29 < 0x69) {
        r->f29++;
        if (r->f29 == 0x69) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    s = &h->buf[i]->part[k].f14F0[j];
                    s->v[0].xyz = 0;
                    s->v[1].xyz = 0;
                    s->v[2].xyz = 0;
                    s->v[3].xyz = 0;
                }
            }
        }
    }
}

/* The same on the two-player screen, at half the size; k = 1 sits 0xC0 lower on the split screen. */
//@ func_00277330 0x277330
void func_00277330(int k) {
    T26AHud *const h = &D_00583100;
    T26ARec *r = &h->r[k];
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    f32 fo = 0.0f;
    T26AStrip *s;
    QVec v;
    QVec pos;
    f32 f;
    f32 c;
    f32 sx;
    f32 sy;
    int a;
    int n;
    int j;
    int i;
    if (D_004E2F70[0] & 2) {
        fo = (k == 0) ? 0 : 0xC0;
    }
    if ((int)r->f29 < 30) {
        f = (f32)(int)r->f29 / 30.0f;
        c = f * f * f;
        sx = sy = 6.4f + (1.6f - 6.4f) * c;
        a = (int)(80.0f * c);
    } else if ((int)r->f29 < 90) {
        c = (f32)((int)r->f29 - 30) / 60.0f;
        sx = sy = 1.6f + (2.0f - 1.6f) * c;
        a = (int)(-30.0f * c) + 80;
    } else {
        f = (f32)((int)r->f29 - 90) / 15.0f;
        c = f * f * f;
        sx = 2.0f + (5.0f - 2.0f) * c;
        sy = 2.0f + (0.0f - 2.0f) * c;
        a = (int)(-50.0f * c) + 50;
    }
    n = r->f28;
    pos.z = 0.0f;
    pos.w = 0.0f;
    func_00276980(&pos.x, &pos.y, 40.0f + 36.0f * (f32)(n - 1), 48.0f, sx, sy);
    pos.y += fo;
    pos.x += 36.0f * (f32)(n - 1) * sx;
    for (j = 0; n > j; j++) {
        vu0CopyVector(&v, &pos);
        s = &b->part[k].f14F0[4 - j];
        s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        s->v[0].xyz = t26a_xyz(&v);
        v.x += 40.0f * sx;
        s->v[1].xyz = t26a_xyz(&v);
        v.x -= 40.0f * sx;
        v.y += 48.0f * sy;
        s->v[2].xyz = t26a_xyz(&v);
        v.x += 40.0f * sx;
        s->v[3].xyz = t26a_xyz(&v);
        pos.x -= 36.0f * sx;
    }
    if (r->f29 < 0x69) {
        r->f29++;
        if (r->f29 == 0x69) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    s = &h->buf[i]->part[k].f14F0[j];
                    s->v[0].xyz = 0;
                    s->v[1].xyz = 0;
                    s->v[2].xyz = 0;
                    s->v[3].xyz = 0;
                }
            }
        }
    }
}

/* Starts player k's KO count display: v rounded down to a multiple of 50, its digits laid out at
   their first size with alpha 0 in both frame buffers (one player / two players at half the
   size) */
//@ func_00277A00 0x277a00
static void func_00277A00(int k, int v) {
    T26AHud *const h = &D_00583100;
    T26ARec *r = &h->r[k];
    int off = 0;
    int two = 0;
    f32 px;
    f32 py;
    int x;
    int y;
    int d;
    int u;
    int w;
    int n;
    int i;
    int j;
    T26AStrip *s;
    if (D_004E2F70[0] & 2) {
        off = (k == 0) ? 0 : 0xC0;
        two = 1;
    }
    r->f29 = 0;
    v = v / 50 * 50;
    r->f28 = func_001A7980(v);
    n = r->f28;
    if (two) {
        func_00276980(&px, &py, 40.0f + 36.0f * (f32)(n - 1), 48.0f, 6.4f, 6.4f);
        px += 6.4f * (36.0f * (f32)(n - 1));
    } else {
        func_00276980(&px, &py, 40.0f + 36.0f * (f32)(n - 1), 48.0f, 12.8f, 12.8f);
        px += 12.8f * (36.0f * (f32)(n - 1));
    }
    py += (f32)off;
    for (j = 0; j < n; j++) {
        d = v % 10;
        u = d % 5 * 40 + 200;
        w = d / 5 * 48;
        v /= 10;
        for (i = 0; i < 2; i++) {
            s = &h->buf[i]->part[k].f14F0[4 - j];
            if (two) {
                x = (int)px;
                y = (int)py;
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                /* the two halves in this order here only, as in func_0026EBA0 */
                s->v[1].uv = (u64)T26A_TO(w) << 16 | (u64)T26A_TO(u + 39);
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 47));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 39), T26A_TO(w + 47));
                s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
                s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x100), T26A_Y8(T26A_SY(y)));
                s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y) + 0x165));
                s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x100), T26A_Y8(T26A_SY(y) + 0x165));
                px -= 36.0f * 6.4f;
            } else {
                x = (int)px;
                y = (int)py;
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = (u64)T26A_TO(w) << 16 | (u64)T26A_TO(u + 39);
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 47));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 39), T26A_TO(w + 47));
                s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
                s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x200), T26A_Y8(T26A_SY(y)));
                s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y) + 0x2CB));
                s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x200), T26A_Y8(T26A_SY(y) + 0x2CB));
                px -= 36.0f * 12.8f;
            }
        }
    }
}
