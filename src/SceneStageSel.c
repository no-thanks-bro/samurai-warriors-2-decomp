/* SceneStageSel.c -- 0x2B03C0-0x2B6E30 (38 functions, 0x6A70 bytes).
   Written in staging by batch 66 (harness only), promoted in batch 69: the stage select
   (tu_00278E50 calls the set-up / step / draw entry points). One work block D_005C1D30 (SsWork:
   the parts pack, 22 interpolators, the phase / cursor bytes, a group list and a stage list),
   the stage info table D_004C7844, the game state D_004DEAB0 (per-stage records at 0x2150, item
   records at 0x254A). Functions in address order; a function still in asm is an INCLUDE_ASM line.
   Notes: docs/notes/batch66.md, batch69.md, batch73.md, batch320.md.

   Status: 38 of 38 functions MATCH (func_002B5960 last, batch 313). Batch 73 added the large func_002B0730 (0x420),
   func_002B0B50 (0x600), func_002B49C0 (0x470) and the phase switch func_002B5D10 (0xDC0).
   func_002B4460 (0x560) matched in
   batch 77 from batch 76's fix; the VU0 func_002B1360 (0x9A0) in batch 85.
   The VU0 functions func_002B1D00 (0x1290) and func_002B2F90 (0x14D0), the rings of the group and
   the stage pictures, in batch 309 from study 320's fix files. Static: the functions only this unit
   calls (the C callers of func_002B0670, func_002B06D0 and func_002B5B30 keep argument / temp
   registers across the calls). No pragmas.

   Data:
     .bss    0x5C1D30-0x5C1F20 D_005C1D30 (SsWork); D_005C1EF4 / D_005C1EF5 also read by the asm
             tu_00278E50
     .sbss   0x39C718 D_0039C718 (u8)
     .rodata 0x38DD60-0x38DDA0 from C (config/units.csv, batch 73): "%d" (func_002B49C0) and the
             jump table of func_002B5D10. Externs: D_0038DC10 / D_0038DD1C (the path and the
             places of the picture rings), 0x38DC50-0x38DCF0 the position tables of
             func_002B1150, D_0038DCF0 (stage ids, also func_002B4460), "SceneStageSel.c"
             D_0038DDA0 (its last byte is the folded label D_0038DDAF of ObjAction.c, so no C
             literal) */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "linkdata.h"     /* func_001026A0 / func_00102930 / func_00102E90 */
#include "cmnparts.h"     /* CpBuf, func_001B1460 .. func_001B1AF0 */
#include "font.h"         /* the draw state D_0047C0A4 .. D_0047C0B0 (batch 73) */
#include "SceneTitle.h"   /* func_002A6F90 */
#include "SceneCharaSel.h" /* func_002ABF20, D_005C1B04 (batch 73) */
#include "SceneStageSel.h"
#include "vu0.h"          /* vu0Micro00 (func_002B1360, batch 85) */

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0: SceneTitle.h's StLerp (batch 73: func_002B5D10 also
   sets the title object's, D_005C1830.lerp; SceneMugenSel.c's MsLerp is the same typedef) */
typedef StLerp SsLerp;

/* D_005C1D30 (0x1F0): the unit's work block */
typedef struct {
    int f0;             /* 0x000 D_005C1D30 1 = set up (func_002B6B50) */
    CpBuf *buf;         /* 0x004 D_005C1D34 parts pack (LINKDATA 1/7) */
    SsLerp lerp[22];    /* 0x008 */
    u8 phase;           /* 0x1C0 D_005C1EF0 */
    u8 prev;            /* 0x1C1 D_005C1EF1 phase before the last step */
    u8 timer;           /* 0x1C2 */
    u8 dir;             /* 0x1C3 D_005C1EF3 1 / 2 = last step forward / back, 3 = reset, 4 = back out */
    u8 grp;             /* 0x1C4 D_005C1EF4 cursor in glist */
    u8 cur;             /* 0x1C5 D_005C1EF5 cursor in list */
    u8 f1C6;            /* 0x1C6 phase-5 choice (0..3) */
    u8 old;             /* 0x1C7 previous cursor */
    u8 glist[0x16];     /* 0x1C8 D_005C1EF8 group ids (0x15 = all) */
    u8 gn;              /* 0x1DE D_005C1F0E entries in glist */
    u8 list[0xC];       /* 0x1DF D_005C1F0F stage ids (0x54 = none) */
    u8 n;               /* 0x1EB D_005C1F1B entries in list */
    u8 top;             /* 0x1EC D_005C1F1C first entry shown */
    u8 pad1ED[3];
} SsWork;
extern SsWork D_005C1D30;
#define W D_005C1D30

/* the game state block D_004DEAB0 as this unit reads it */
typedef struct {
    int f0;             /* 0x0 nonzero = cleared (func_002B5500); best time in frames (func_002B49C0) */
    int f4;             /* 0x4 a count shown with "%d" (func_002B49C0) */
    u8 f8;              /* 0x8 nonzero = open (func_002B5B30) */
    u8 f9;              /* 0x9 rank picture row (func_002B49C0: v = f9 * 16) */
    u8 padA[2];
} SsSt; /* 0xC */
typedef struct {
    u8 pad0[0x2150];
    SsSt st[0x54];          /* 0x2150 per stage */
    u8 pad2540[0x254A - 0x2540];
    u8 f254A[0x18][4];      /* 0x254A item records ([k][1] = count; SceneMugenSel.c's
                               f2548[k][3]) */
} SsGs;
#define SGS ((SsGs *)&D_004DEAB0)

/* a rectangle x, y, w, h copied by value (func_002B49C0) */
typedef struct { s16 v[4]; } SsRect;

/* the parts pack and its entry table, kept in a local struct (func_002B1360: the original
   stores both to the stack and never reads them back) */
typedef struct { CpBuf *b; CpEnt *e; } SsPk;

/* ---- data ---- */

extern u8 D_0039C718;           /* .sbss the group to start on (func_002B4FB0) */
/* D_004E5723: types.h (batch 71) */
extern s16 D_0038DC50[][2];     /* .rodata x, y per group (func_002B1150) */
extern s16 D_0038DCB0[];        /* .rodata x, y of special cases */
extern s16 D_0038DCB4[];
extern s16 D_0038DCB8[];
extern s16 D_0038DCBC[];
extern s16 D_0038DCC0[];
extern s16 D_0038DCC4[];
extern s16 D_0038DCC8[];
extern s16 D_0038DCCC[];
extern s16 D_0038DCD0[];
extern s16 D_0038DCD4[];
extern s16 D_0038DCD8[];
extern s16 D_0038DCDC[];
extern s16 D_0038DCE0[];
extern s16 D_0038DCE4[];
extern u8 D_0038DCF0[];         /* .rodata 0x28 stage ids (func_002B5B30) */
extern char D_0038DDA0[];       /* .rodata "SceneStageSel.c" */
/* .rodata "%d" (0x38DD60, func_002B49C0) and func_002B5D10's jump table (0x38DD70) come from C:
   config/units.csv range 0x38DD60-0x38DDA0 (batch 73) */
extern char *const D_00398210;  /* .rodata the time format (another unit's; func_002B49C0) */
extern u8 *const D_00389110;    /* .rodata message pointer (another unit's; func_002B5D10) */
/* D_004E18C8 (ShopBits flag byte, func_002B5D10): types.h (batch 73) */

/* ---- functions of other units ---- */

int func_001B4EF0(SsLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
/* func_0030B380 (text, asm): types.h (batch 73) */
/* func_0030C130: types.h; func_002ABF20, D_005C1B04: SceneCharaSel.h (batch 73) */

/* ---- functions of this unit ---- */

static void func_002B0730(void);
static void func_002B0B50(void);
static void func_002B1150(int c, int k, int *x, int *y);
static void func_002B1360(int k);
static void func_002B1D00(void);
static void func_002B2F90(void);
static void func_002B4460(void);
static void func_002B49C0(void);
u8 func_002B5090(void);
u8 func_002B5100(void);
static void func_002B5190(int k);
static void func_002B5330(int st);
static u8 func_002B5960(int k);                    /* the story's stage list */
void func_002B5D10(int k);

/* ---- helpers ---- */

/* the game's min / max spellings (macros.h MIN gives the other compare for these) */
#define SS_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SS_MAX(a, b) ((a) < (b) ? (b) : (a))

/* interpolator commands (SceneTitle.c st_lerp_put / st_lerp_at / st_lerp_to; put = at rect r
   with alpha a at once, func_002B5D10) */
static inline void ss_put(SsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->len = 0;
    l->time = 0;
    l->a0 = a;
    l->a1 = a;
}

static inline void ss_at(SsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void ss_to(SsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* the cursor of the active list is on its first entry (above its first user,
   func_002B0730: an inline used before its definition compiles as a call) */
static inline int ss_at0(void)
{
    if (D_004E2DC0[0] == 0) {
        return W.cur == 0;
    }
    if (D_004E2DC0[0] == 1) {
        return W.grp == 0;
    }
    return 0;
}

/* ======================================================================= functions ==== */

/* cmnparts wrappers on the unit's parts pack (SceneTitle.c func_002A7550.. on its own pack);
   the last two int arguments come in the opposite order of the cmnparts parameters */
//@ func_002B03C0 0x2b03c0
static void func_002B03C0(int i, s16 *r, int a, int c, int b)
{
    func_001B1890(W.buf, i, r[0], r[1], 0, r[2], r[3], a, b, c);
}

//@ func_002B0410 0x2b0410
static void func_002B0410(int i, s16 *r, s16 *uv, int a, int c, int b)
{
    func_001B18F0(W.buf, i, r[0], r[1], 0, r[2], r[3], uv[0], uv[1], uv[2], uv[3], a, b, c);
}

/* the floats before c / b (batch 73, as func_002B04E0): the same code here, and the caller
   func_002B0B50 evaluates its arguments in this order (t0 = b lands in the jal delay slot) */
//@ func_002B0480 0x2b0480
static void func_002B0480(int i, s16 *pt, int a, f32 sx, f32 sy, int c, int b)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1460(W.buf, i, pos, a, b, c, sx, sy);
}

/* the floats before c / b (batch 73): the same code here, and the caller func_002B4460
   evaluates its arguments in this order (t1 = b lands in the jal delay slot) */
//@ func_002B04E0 0x2b04e0
static void func_002B04E0(int i, int j, s16 *pt, int a, f32 sx, f32 sy, int c, int b)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1970(W.buf, i, j, pos, a, b, c, sx, sy);
}

/* the floats before c / b (batch 85): the same code here, and the caller func_002B1360 sets
   f13 early and t0 = b last (func_002B1D00 / func_002B2F90 call it the same way) */
//@ func_002B0550 0x2b0550
static void func_002B0550(int i, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B15B0(W.buf, i, pos, col, b, c, sx, sy);
}

/* Draws image i / j of the unit's parts pack at a point with a colour and two scales */
//@ func_002B05B0 0x2b05b0
static void func_002B05B0(int i, int j, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1710(W.buf, i, j, pos, col, b, c, sx, sy);
}

/* another scene's parts pack (SceneMugenSel.c func_00323A30) */
//@ func_002B0620 0x2b0620
static void func_002B0620(s16 *r, int a, int b)
{
    func_001B1890(D_005C1B04[0], D_004E2DF0[0], r[0], r[1], 0, r[2], r[3], a, b, 0);
}

/* bytes 4 / 0 of stage st's info record (0x54 / 0x55 in game modes 2 / 3); static: callers
   keep a1 .. t0 across the calls */
//@ func_002B0670 0x2b0670
static int func_002B0670(int st)
{
    Info64 *r;

    if (D_004E2DC0[0] == 2) {
        st = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        st = 0x55;
    }
    /* through a record pointer (or a cast of the table); the plain D_004C7844[0][st].f04
       multiplies in other registers (batch 69) */
    r = &D_004C7844[0][st];
    return r->f04;
}

//@ func_002B06D0 0x2b06d0
static int func_002B06D0(int st)
{
    if (D_004E2DC0[0] == 2) {
        st = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        st = 0x55;
    }
    return D_004C7844[0][st].f0;
}

/* the background panels: interpolator 1 (SceneTitle image 0xC), 10 (the other scene's pack),
   12 (the previous entry's group picture), 11 (the current one's) and 9 (image 0xFC) */
//@ func_002B0730 0x2b0730
static void func_002B0730(void)
{
    SsWork *const w = &W;
    u8 a;
    s16 r[4];

    func_001B4EF0(&W.lerp[1], r, &a, 0, 1.0f);
    func_002A7550(0xC, r, a, 0, 0);
    func_001B4EF0(&W.lerp[10], r, &a, 0, 1.0f);
    func_002B0620(r, a, 0);
    func_001B4EF0(&W.lerp[12], r, &a, 0, 1.0f);
    if (W.phase == 2) {
        if (w->list[w->old] < 0x54) {
            if (func_002B06D0(w->list[w->old]) == 0x13) {
                if (w->list[w->old] == 0x4E) {
                    func_002B03C0(0x13, r, a, 0, 0);
                } else {
                    func_002B03C0(0x16, r, a, 0, 0);
                }
            } else if (func_002B06D0(w->list[w->old]) == 0xD) {
                if (w->list[w->old] == 0x37 || w->list[w->old] == 0x38) {
                    func_002B03C0(0x15, r, a, 0, 0);
                } else {
                    func_002B03C0(0xD, r, a, 0, 0);
                }
            } else {
                func_002B03C0(func_002B06D0(w->list[w->old]), r, a, 0, 0);
            }
        } else if (w->old == 0) {
            func_002B03C0(0x17, r, a, 0, 0);
        }
    } else if (w->phase == 3 || w->phase == 4 || w->phase == 5) {
        func_002B03C0(w->glist[w->old], r, a, 0, 0);
    }
    func_001B4EF0(&w->lerp[11], r, &a, 0, 1.0f);
    if (ss_at0()) {
        func_002B03C0(0x17, r, a, 0, 0);
    } else if (func_002B5090() < 0x15) {
        if (func_002B06D0(w->list[w->cur]) == 0x13) {
            if (w->list[w->cur] == 0x4E) {
                func_002B03C0(0x13, r, a, 0, 0);
            } else {
                func_002B03C0(0x16, r, a, 0, 0);
            }
        } else if (func_002B06D0(w->list[w->cur]) == 0xD) {
            if (w->list[w->cur] == 0x37 || w->list[w->cur] == 0x38) {
                func_002B03C0(0x15, r, a, 0, 0);
            } else {
                func_002B03C0(0xD, r, a, 0, 0);
            }
        } else {
            func_002B03C0(func_002B5090(), r, a, 0, 0);
        }
    }
    func_001B4EF0(&w->lerp[9], r, &a, 0, 1.0f);
    func_002B03C0(0xFC, r, a, 0, 0);
}

/* the foreground: frames 0x45 .. 0x48, the mode label, the picture of the entry under the
   cursor (phase 2: the stage, 3 .. 5: the group), the character, the help line */
//@ func_002B0B50 0x2b0b50
static void func_002B0B50(void)
{
    SsWork *const w = &W;
    int img;
    u8 a;
    s16 r[4];
    s16 uv[4];
    int msg;

    func_001B4EF0(&W.lerp[5], r, &a, 0, 1.0f);
    func_002A7550(0x48, r, a, 0, 2);
    func_001B4EF0(&W.lerp[6], r, &a, 0, 1.0f);
    func_002A7550(0x46, r, a, 0, 2);
    func_001B4EF0(&W.lerp[3], r, &a, 0, 1.0f);
    func_002A7550(0x47, r, a, 0, 2);
    func_001B4EF0(&W.lerp[4], r, &a, 0, 1.0f);
    func_002A7550(0x45, r, a, 0, 2);
    func_001B4EF0(&W.lerp[7], r, &a, 0, 1.0f);
    if (D_004E2DC0[0] == 0) {
        func_002B03C0(0xFA, r, a, 0, 2);
    } else {
        func_002B03C0(0xF9, r, a, 0, 2);
    }
    if (w->phase == 2) {
        if (ss_at0() || func_002B5100() < 0x54) {
            func_001B4EF0(&w->lerp[15], r, &a, 0, 1.0f);
            func_002B03C0(0xFF, r, a, 0, 0);
            func_001B4EF0(&w->lerp[13], r, &a, 0, 1.0f);
            if (ss_at0()) {
                img = 0xAB;
            } else if (func_002B5100() < 0x54) {
                img = (u8)func_002B0670(func_002B5100()) + 0x30;
            }
            func_002B0480(img, r, a, 1.0f, 1.0f, 0, 2);
        }
    } else if ((u32)(w->phase - 3) < 3) {
        func_001B4EF0(&w->lerp[15], r, &a, 0, 1.0f);
        func_002B03C0(0xFF, r, a, 0, 0);
        func_001B4EF0(&w->lerp[13], r, &a, 0, 1.0f);
        if (ss_at0()) {
            img = 0xAB;
        } else if (func_002B5090() < 0x15) {
            img = func_002B5090() + 0x96;
        }
        func_002B03C0(img, r, a, 0, 2);
    }
    if (w->phase == 2) {
        func_001B4EF0(&w->lerp[16], r, &a, 0, 1.0f);
        func_002B03C0(0x100, r, a, 0, 0);
        func_001B4EF0(&w->lerp[14], r, &a, 0, 1.0f);
        func_002B03C0(D_004E2DC4[0] + 0x18, r, a, 0, 2);
    }
    func_001B4EF0(&w->lerp[8], r, &a, 0, 1.0f);
    uv[0] = 0;
    uv[1] = 0;
    if (D_004E2DC0[0] == 1) {
        uv[1] = 0x18;
    }
    uv[2] = 0xA8;
    uv[3] = 0x18;
    func_002A75A0(0x51, r, uv, a, 0, 2);
    msg = -1;
    if (w->phase == 2) {
        if (ss_at0()) {
            msg = 0x110;
        } else {
            msg = 0x10F;
        }
    } else if (w->phase == 3) {
        if (ss_at0()) {
            msg = 0x15A;
        } else {
            msg = 0x132;
        }
    } else if (w->phase == 4) {
        msg = 0x133;
    } else if (w->phase == 5) {
        msg = 0x10E;
    }
    if (msg != -1) {
        func_001AD6D0(D_00388EC0[msg], 0x80, 2);
    }
}

/* position of group k on the map for character c (D_004E2DC4), special cases per character */
//@ func_002B1150 0x2b1150
static void func_002B1150(int c, int k, int *x, int *y)
{
    s16 *p = D_0038DC50[k];

    if (D_004E2DC0[0] == 1) {
        c = 0x18;
    }
    switch (k) {
    case 1:
        if (c == 9) {
            p = D_0038DCB0;
        }
        break;
    case 7:
        if (c == 6) {
            p = D_0038DCB4;
        }
        break;
    case 0xD:
        if (c == 0xF || (u32)(c - 0x11) < 3) {
            p = D_0038DCB8;
        } else if (c == 0xC || c == 0xD) {
            p = D_0038DCBC;
        }
        break;
    case 0x10:
        if (c == 1) {
            p = D_0038DCC0;
        } else if (c == 7) {
            p = D_0038DCC4;
        } else if (c == 8) {
            p = D_0038DCC8;
        } else if (c == 0x15) {
            p = D_0038DCCC;
        }
        break;
    case 0x11:
        if (c == 4) {
            p = D_0038DCD0;
        } else if (c == 9) {
            p = D_0038DCD4;
        } else if (c == 0xD) {
            p = D_0038DCD8;
        } else if (c == 0x17) {
            p = D_0038DCDC;
        } else if (c == 5) {
            p = D_0038DCE0;
        }
        break;
    case 0x14:
        if (c == 5 || c == 0x10) {
            p = D_0038DCE4;
        }
        break;
    }
    if (x != NULL) {
        *x = p[0];
    }
    if (y != NULL) {
        *y = p[1];
    }
}

/* func_002B1360 (0x9A0, VU0; batch 85): the map panel - its size scaled by the phase's timer
   (in / out), a GS clear, the map picture (image 0xF5 of the pack, a TEST / ALPHA pair around
   it), the frame, the stage markers of the list (phase 2), the cursor with a pulsing alpha
   (112 + 16 sin(pi * rand % 60 / 60), vu0Micro00). One float local for the scale and the
   random phase (the original keeps both in f20); `w->n > i` for the loop's `slt at`; the
   pack pointer and entry table as a local struct (two dead stack stores in the original) */
/* GS screen coordinates (ScenePreBattle.c PB_SY / PB_X / PB_Y) */
#define SS_SY(y) ((y) * 640 / 480 * 448 / 512)
#define SS_X(v) ((v) * 16 + 0x7000)
#define SS_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)

//@ func_002B1360 0x2b1360
static void func_002B1360(int k)
{
    SsWork *const w = &W;
    u8 a;
    int px;
    int py;
    u8 col[4];
    s16 r[4];
    s16 r3[4];
    s16 r2[4];
    SsPk pk;
    f32 t;
    f32 s;
    TexInfo *ti;
    void *img;
    u64 h;
    u64 *p;
    int i;

    t = 1.0f;
    if (w->phase == 1) {
        t = 1.0f - (f32)w->timer / 30.0f;
    } else if (w->phase == 6) {
        t = (f32)w->timer / 30.0f;
    } else if (w->phase == 7) {
        t = (f32)w->timer / 15.0f;
    } else if (w->phase == 8) {
        t = 0.0f;
    }
    r[2] = 328.0f * t;
    r[3] = 164.0f * t;
    r[0] = (0x148 - r[2]) / 2 + 0x5C;
    r[1] = (0xA4 - r[3]) / 2 + 0x61;
    p = func_001051D0();
    p[2] = 0x32001;
    p[3] = 0x48;
    func_00105310(p, k);
    p = func_00105510();
    p[3] = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
    p[4] = SCE_GS_SET_XYZ(SS_X(0), SS_Y(0), 0xFFFE);
    p[5] = SCE_GS_SET_XYZ(SS_X(0x200), SS_Y(0x1C0), 0xFFFE);
    func_001055B0(p, k);
    pk.b = w->buf;
    pk.e = pk.b->e;
    img = (u8 *)pk.b + pk.b->size * pk.e[0xF5].idx;
    ti = func_001072C0(img);
    h = func_00104F90(img, 0x1D00, 0x3FFC, k);
    p = func_001051D0();
    p[2] = 0x3000D;
    p[3] = 0x48;
    func_00105310(p, k);
    p = func_00105980(h, 0);
    p[4] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x30, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(((ti->w - 1) * 16) | 8, ((ti->h - 1) * 16) | 8);
    p[6] = SCE_GS_SET_XYZ(SS_X(r[0]), SS_Y(SS_SY(r[1])), 0xFFFC);
    p[8] = SCE_GS_SET_XYZ(SS_X(r[2] + r[0]), SS_Y(SS_SY(r[3]) + SS_SY(r[1])), 0xFFFC);
    func_00105A20(p, k);
    p = func_001051D0();
    p[2] = 0x5000D;
    p[3] = 0x48;
    func_00105310(p, k);
    func_001B4EF0(&w->lerp[2], r2, &a, 0, 1.0f);
    func_001B1890(w->buf, 0xF3, r2[0], r2[1], 1, r2[2], r2[3], a, k, 0);
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, k);
    func_002B03C0(0xF4, r, a, 0, k);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
    if (w->phase != 1 && w->phase != 6 && w->phase != 7 && w->phase != 8) {
        r3[2] = -1;
        r3[3] = -1;
        if (w->phase == 2) {
            for (i = 1; w->n > i; i++) {
                int c = D_004E2DC4[0];
                u8 *tb = D_00378680 + c * 14 + 0x1400;
                int m = SGS->f254A[c][0];
                int st;

                if (m < 6) {
                    st = tb[m];
                    if (st >= 0x54) {
                        st = tb[6];
                    }
                } else {
                    st = tb[6];
                }
                if (w->list[i] == st) {
                    break;
                }
                func_002B1150(D_004E2DC4[0], func_002B06D0(w->list[i]), &px, &py);
                r3[0] = r2[0] + px;
                r3[1] = r2[1] + py;
                func_001B1890(w->buf, 0xF6, r3[0], r3[1], 1, r3[2], r3[3], a, k, 0);
            }
        }
        if (func_002B5090() < 0x15) {
            {
                int c = D_004E2DC4[0];

                func_002B1150(c, func_002B5090(), &px, &py);
            }
            r3[0] = r2[0] + px;
            r3[1] = r2[1] + py;
            t = (f32)((u32)func_00102090() % 60) / 60.0f;
            s = vu0Micro00(3.1415927f * t);
            a = 16.0f * s + 112.0f;
            r[2] = -1;
            r[3] = -1;
            col[0] = a;
            col[1] = a;
            col[2] = a;
            col[3] = a;
            r[0] = r3[0] - 0x30;
            r[1] = r3[1] - 0x22;
            func_002B0550(0xF8, r, col, 1.0f, 1.0f, 0, k);
            if (w->phase == 2) {
                r[0] = r3[0] - 8;
                r[1] = r3[1] - 0x1F + (int)(4.0f * t);
                func_002B03C0(0xF7, r, a, 0, k);
                r[0] = r3[0] - 8;
                r[1] = r3[1] - 0x1B;
                func_002B03C0(0xF6, r3, a, 0, k);
            }
        }
    }
}

/* a point of the group carousel's path (SceneTitle.c StPt) */
typedef struct {
    s16 x, y;
} SsPt;
typedef struct {
    QVec r[4];
} SsMat;
/* a record of the draw order: tu_00118670's T118Rec, the key first */
typedef struct {
    f32 key;            /* 0x0 */
    int k;              /* 0x4 the entry */
    int f8, fC;
} SsKey;
extern const SsPt D_0038DC10[]; /* .rodata the path: four cubic Bezier segments, closed */
void func_00118670(int n, SsKey *a);    /* tu_00118670: sorts by the key */

/* the point as ints; the NULL tests stay in the code for the caller's locals (SceneTitle.c st_out) */
static inline void ss_out(int *x, int *y, QVec *o)
{
    if (x != NULL) {
        *x = (int)o->x;
    }
    if (y != NULL) {
        *y = (int)o->y;
    }
}

/* the four control points from point n on into the matrix M */
#define SS_CSEG(M, n)                                                                   \
    for (j = 0; j < 4; j++) {                                                           \
        M.r[j].x = D_0038DC10[n + j].x;                                                 \
        M.r[j].y = D_0038DC10[n + j].y;                                                 \
        M.r[j].z = 0.0f;                                                                \
        M.r[j].w = 0.0f;                                                                \
    }
/* the point of the path at t (a variable, 0..4, wrapped round) into xN, yN (SceneTitle.c ST_CURVE);
   N = the number of the function's locals q, out, m, mc */
#define SS_CURVE(N, t)                                                                  \
    {                                                                                   \
        f32 u;                                                                          \
        int j;                                                                          \
                                                                                        \
        if (0.0f > t) {                                                                 \
            t += 4.0f;                                                                  \
        }                                                                               \
        if (4.0f <= t) {                                                                \
            t -= 4.0f;                                                                  \
        }                                                                               \
        if (1.0f >= t) {                                                                \
            SS_CSEG(m##N, 0)                                                            \
        } else if (2.0f >= t) {                                                         \
            t -= 1.0f;                                                                  \
            SS_CSEG(m##N, 3)                                                            \
        } else if (3.0f >= t) {                                                         \
            t -= 2.0f;                                                                  \
            SS_CSEG(m##N, 6)                                                            \
        } else if (4.0f >= t) {                                                         \
            t -= 3.0f;                                                                  \
            SS_CSEG(m##N, 9)                                                            \
        }                                                                               \
        u = 1.0f - t;                                                                   \
        q##N.x = u * u * u;                                                             \
        q##N.y = 3.0f * t * u * u;                                                      \
        q##N.z = 3.0f * t * t * u;                                                      \
        q##N.w = t * t * t;                                                             \
        vu0CopyMatrix(&mc##N, &m##N);                                                   \
        vu0ApplyMatrix(&out##N, &mc##N, &q##N);                                         \
        ss_out(&x##N, &y##N, &out##N);                                                  \
    }

/* Draws the ring of the group pictures: every entry of glist on a closed Bezier path (dir 1 / 2,
   4: the ring turns by one entry with the timer, 3 / 5: the entries' distance from the first
   point is scaled by it), drawn in the order of their y, the chosen entry last, larger and
   bright; in phases 2 / 3 a pulsing image on the chosen entry and the images 0x4D / 0x4E left
   and right of the path's first point */
//@ func_002B1D00 0x2b1d00
static void func_002B1D00(void)
{
    u8 col[4];
    u8 col2[4];
    int x1, y1;
    int x2, y2;
    int x3, y3;
    SsRect r;
    SsRect pt[22];      /* each entry's place on the path (w, h -1: the image's own size) */
    SsKey key[22];      /* the draw order, by y */
    QVec q1, out1;
    SsMat m1;
    QVec q2, out2;
    SsMat m2;
    QVec q3, out3;
    SsMat m3;
    SsMat mc1, mc2, mc3;
    SsWork *const w = &W;
    int i;
    int k;
    f32 sc;     /* the entry's scale */
    f32 s;      /* the step's timer as 0..1; later the glow's random phase */
    f32 t;      /* the entry's place on the path, 0..4; declared before step (their registers) */
    f32 step;
    u64 *p;

    s = (f32)w->timer / 15.0f;
    step = 4.0f / (f32)w->gn;
    for (i = 0; w->gn > i; i++) {
        t = step * (f32)i;
        if (w->dir == 1) {
            t = step * ((f32)i + s);
        } else if (w->dir == 2) {
            t = step * ((f32)i - s);
        } else if (w->dir == 3) {
            s = (f32)w->timer / 30.0f;
            t = t * (1.0f - s);
        } else if (w->dir == 5) {
            s = (f32)w->timer / 30.0f;
            t = t * s;
        } else if (w->dir == 4) {
            s = (f32)w->timer / 15.0f;
            t = step * ((f32)i + s);
        }
        pt[i].v[2] = -1;
        pt[i].v[3] = -1;
        SS_CURVE(1, t)
        pt[i].v[0] = x1;
        pt[i].v[1] = y1;
        if (i == 0) {
            key[i].key = 448.0f;
        } else {
            key[i].key = pt[i].v[1];
        }
        key[i].k = i;
    }
    func_00118670(w->gn, key);
    for (i = 0; w->gn > i; i++) {
        int g;

        k = key[i].k;
        sc = 0.4f + 0.3f * ((f32)i / (f32)w->gn);
        if (k == 0) {
            if (w->dir == 3 || w->dir == 5) {
                sc = 1.0f;
            } else {
                sc = 0.7f + 0.3f * (1.0f - s);
            }
        }
        g = w->glist[(w->grp + k) % w->gn];
        pt[k].v[0] -= (s16)(64.0f * sc);
        pt[k].v[1] -= (s16)(100.0f * sc);
        if (k != 0) {
            col[0] = 0x30;
            col[1] = 0x30;
            col[2] = 0x30;
            col[3] = 0x80;
        } else {
            col[0] = 0x80;
            col[1] = 0x80;
            col[2] = 0x80;
            col[3] = 0x80;
        }
        if (g < 0x15) {
            func_002B0550(g + 0xC2, pt[k].v, col, sc, sc, 0, w->gn / 2 <= i ? 3 : 1);
        } else {
            r = pt[k];
            r.v[0] += (s16)(32.0f * sc);
            r.v[1] += (s16)(-28.0f * sc);
            func_002B0550(0xFE, r.v, col, sc, sc, 0, w->gn / 2 <= i ? 3 : 1);
            func_002B0550(0xD9, pt[k].v, col, sc, sc, 0, w->gn / 2 <= i ? 3 : 1);
        }
    }
    if (w->phase == 2 || w->phase == 3) {
        u8 a;
        f32 e;      /* not the loop's t: a variable of its own */

        r = pt[k];
        r.v[0] -= (s16)(12.0f * sc);
        r.v[1] -= (s16)(12.0f * sc);
        s = (f32)((u32)func_00102090() % 60) / 60.0f;
        a = 128.0f * vu0Micro00(3.1415927f * s);
        p = func_001051D0();
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105310(p, 3);
        func_002B0480(0xF2, r.v, a, sc, sc, 0, 3);
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);
        p[3] = 0x43;
        func_00105310(p, 3);
        e = 0.0f;
        SS_CURVE(2, e)
        r.v[0] = x2;
        r.v[1] = y2;
        r.v[2] = -1;
        r.v[3] = -1;
        r.v[0] -= 0x59;
        r.v[1] -= 0x41;
        a = 64.0f + 128.0f * vu0Micro00(3.1415927f * s);
        col2[0] = a;
        col2[1] = a;
        col2[2] = a;
        col2[3] = 0x80;
        func_002A76E0(0x4D, r.v, col2, 1.0f, 1.0f, 0, 3);
        e = 0.0f;
        SS_CURVE(3, e)
        r.v[0] = x3;
        r.v[1] = y3;
        r.v[0] += 0x41;
        r.v[1] -= 0x41;
        func_002A76E0(0x4E, r.v, col2, 1.0f, 1.0f, 0, 3);
    }
}

extern const f32 D_0038DD1C[];  /* .rodata places on the path by distance from the cursor ([8] = on it) */
/* EE min.s through one-instruction inline asm (cmnparts.c cp_min) */
static inline f32 ss_min(f32 a, f32 b)
{
    f32 r;

    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Draws the ring of the stage pictures: every entry of list on the closed Bezier path of
   func_002B1D00, its place read from a table by its distance from the cursor (dir 1 / 2, 4:
   between two table places with the timer, 3 / 5: capped by it), drawn in the order of their y,
   the cursor's entry last, larger and bright; entry 0 and stage tb[6] get a second image; in
   phases 2 / 3 a pulsing image on the cursor's entry and the images 0x4D / 0x4E beside it while
   there is an entry on that side */
//@ func_002B2F90 0x2b2f90
static void func_002B2F90(void)
{
    u8 col[4];
    u8 col2[4];
    int x1, y1;
    int x2, y2;
    int x3, y3;
    SsRect r;
    SsRect pt[9];       /* each entry's place on the path (w, h -1: the image's own size) */
    SsKey key[8];       /* the draw order, by y */
    QVec q1, out1;
    SsMat m1;
    QVec q2, out2;
    SsMat m2;
    QVec q3, out3;
    SsMat m3;
    SsMat mc1, mc2, mc3;
    SsWork *const w = &W;
    u8 *tb;     /* the character's stage ids (as in func_002B1360); [6] = its fallback there */
    int i;
    int k;      /* the table index - 1; later the entry drawn */
    f32 sc;     /* the entry's scale */
    f32 s;      /* the step's timer as 0..1; later the glow's random phase */
    f32 t;      /* the entry's place on the path (SS_CURVE wraps it into 0..4) */
    u64 *p;

    tb = D_00378680 + D_004E2DC4[0] * 14 + 0x1400;
    s = (f32)w->timer / 15.0f;
    for (i = 0; w->n > i; i++) {
        k = i + 7 - w->cur;
        t = D_0038DD1C[k + 1];
        if (w->dir == 1) {
            t = (1.0f - s) * D_0038DD1C[k + 1] + s * D_0038DD1C[k + 2];
        } else if (w->dir == 2) {
            t = (1.0f - s) * D_0038DD1C[k + 1] + s * D_0038DD1C[k];
        } else if (w->dir == 3) {
            s = (f32)w->timer / 30.0f;
            t = ss_min(4.0f * (1.0f - s) - 2.0f, D_0038DD1C[k + 1]);
        } else if (w->dir == 5) {
            s = (f32)w->timer / 30.0f;
            t = ss_min(4.0f * s - 2.0f, D_0038DD1C[k + 1]);
        } else if (w->dir == 4) {
            s = (f32)w->timer / 15.0f;
            t = (1.0f - s) * D_0038DD1C[k + 1] + s * D_0038DD1C[k];
        }
        pt[i].v[2] = -1;
        pt[i].v[3] = -1;
        SS_CURVE(1, t)
        pt[i].v[0] = x1;
        pt[i].v[1] = y1;
        if (w->cur == i) {
            key[i].key = 448.0f;
        } else {
            key[i].key = pt[i].v[1];
        }
        key[i].k = i;
    }
    func_00118670(w->n, key);
    for (i = 0; w->n > i; i++) {
        k = key[i].k;
        sc = 0.5f + 0.2f * ((f32)i / (f32)w->n);
        if (w->cur == k) {
            if (w->dir == 3 || w->dir == 5) {
                sc = 1.0f;
            } else {
                sc = 0.7f + 0.3f * (1.0f - s);
            }
        }
        pt[k].v[0] -= (s16)(64.0f * sc);
        pt[k].v[1] -= (s16)(100.0f * sc);
        r = pt[k];
        if (w->cur != k) {
            col[0] = 0x30;
            col[1] = 0x30;
            col[2] = 0x30;
            col[3] = 0x80;
        } else {
            col[0] = 0x80;
            col[1] = 0x80;
            col[2] = 0x80;
            col[3] = 0x80;
        }
        if (w->list[k] < 0x54) {
            int g = func_002B06D0(w->list[k]);

            if (w->list[k] == tb[6]) {
                if (func_002B06D0(w->list[k]) == 0x13) {
                    if (w->list[k] == 0x4E) {
                        func_002B05B0(0xD5, 0xED, r.v, col, sc, sc, 0, 3);
                    } else {
                        func_002B05B0(0xD8, 0xF0, r.v, col, sc, sc, 0, 3);
                    }
                } else {
                    func_002B05B0(g + 0xC2, g + 0xDA, r.v, col, sc, sc, 0, 3);
                }
            } else if (func_002B06D0(w->list[k]) == 0x13) {
                if (w->list[k] == 0x4E) {
                    func_002B0550(0xD5, r.v, col, sc, sc, 0, 3);
                } else {
                    func_002B0550(0xD8, r.v, col, sc, sc, 0, 3);
                }
            } else if (func_002B06D0(w->list[k]) == 0xD) {
                if (w->list[k] == 0x37 || w->list[k] == 0x38) {
                    func_002B0550(0xD7, r.v, col, sc, sc, 0, 3);
                } else {
                    func_002B0550(0xCF, r.v, col, sc, sc, 0, 3);
                }
            } else {
                func_002B0550(g + 0xC2, r.v, col, sc, sc, 0, 3);
            }
        } else if (k == 0) {
            func_002B0550(0xD9, r.v, col, sc, sc, 0, 3);
        } else {
            func_002B0550(0xF1, r.v, col, sc, sc, 0, 3);
        }
        r = pt[k];
        r.v[0] += (s16)(32.0f * sc);
        r.v[1] += (s16)(-28.0f * sc);
        if (k == 0) {
            func_002B0550(0xFE, r.v, col, sc, sc, 0, 3);
        } else if (w->list[k] == tb[6]) {
            func_002B0550(0xFD, r.v, col, sc, sc, 0, 3);
        }
    }
    if (w->phase == 2 || w->phase == 3) {
        u8 a;
        f32 e;      /* not the loop's t: a variable of its own */

        r = pt[k];
        r.v[0] -= (s16)(12.0f * sc);
        r.v[1] -= (s16)(12.0f * sc);
        s = (f32)((u32)func_00102090() % 60) / 60.0f;
        a = 128.0f * vu0Micro00(3.1415927f * s);
        p = func_001051D0();
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105310(p, 3);
        func_002B0480(0xF2, r.v, a, sc, sc, 0, 3);
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);
        p[3] = 0x43;
        func_00105310(p, 3);
        e = D_0038DD1C[8];
        SS_CURVE(2, e)
        r.v[0] = x2;
        r.v[1] = y2;
        r.v[2] = -1;
        r.v[3] = -1;
        r.v[0] -= 0x59;
        r.v[1] -= 0x41;
        a = 64.0f + 128.0f * vu0Micro00(3.1415927f * s);
        col2[0] = a;
        col2[1] = a;
        col2[2] = a;
        col2[3] = 0x80;
        if (w->cur != 0) {
            func_002A76E0(0x4D, r.v, col2, 1.0f, 1.0f, 0, 3);
        }
        e = 0.0f;
        SS_CURVE(3, e)
        r.v[0] = x3;
        r.v[1] = y3;
        r.v[0] += 0x41;
        r.v[1] -= 0x41;
        if (w->cur != w->n - 1) {
            func_002A76E0(0x4E, r.v, col2, 1.0f, 1.0f, 0, 3);
        }
    }
}

/* stage st's info record (0x54 / 0x55 in game modes 2 / 3: func_002B0670's remap) */
static inline Info64 *ss_inf(int st)
{
    if (D_004E2DC0[0] == 2) {
        st = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        st = 0x55;
    }
    return &D_004C7844[0][st];
}

/* the stage list panel of phase 4 (scroll, frames, entries, stars, message).
   `int d = W.top; d = W.cur - d;` (and the same in the first loop): two definitions keep the
   top load first and d in its register (batch 76 scheduling rule, guide section 6) */
//@ func_002B4460 0x2b4460
static void func_002B4460(void)
{
    SsWork *const w = &W;
    u8 a;
    s16 r[4];
    s16 q[4];
    u8 buf[0x100];
    int save;
    int save2;
    int i;
    int y;
    int n;


    {
        int d = W.top;
    
        d = W.cur - d;
        while (d < 0) {
            w->top--;
            d = w->top;
            d = w->cur - d;
        }
        while (d >= 3) {
            w->top++;
            d = w->cur - w->top;
        }
    }
    func_001B4EF0(&w->lerp[18], r, &a, 0, 1.0f);
    r[2] -= 0x4B;
    r[1] -= 0x12;
    func_002A7790(r[0], r[1], 0, r[2], r[3], a, 4);
    q[2] = -1;
    q[0] = r[0] + 0x10;
    q[3] = 0xE;
    q[1] = r[1] + 8;
    func_002A7550(0x59, q, a, 0, 4);
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    save2 = D_0047C0CC[0];
    D_0047C0CC[0] = 0x12;
    for (i = 0, y = 0; MIN(w->n, 3) > i; i++) {
        if (w->cur == i + w->top) {
            func_0030F810(r[0] + 8, r[1] + 0x20 + y, 0, 0xB5, 0x10, 0x80, 4);
        }
        func_001B0B10(ss_inf(w->list[i + w->top])->f08, r[0] + 0x10, r[1] + 0x20 + y, 0, 4, 6, 0x80, 16.0f, 16.0f);
        y += 0x12;
    }
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
    D_0047C0CC[0] = save2;
    func_001B4EF0(&w->lerp[19], r, &a, 0, 1.0f);
    r[0] -= 0x4B;
    r[1] -= 0x12;
    r[2] += 0x4B;
    r[3] += 0x12;
    func_002A7F90(r[0], r[1], 0, r[2], r[3], a, 4);
    q[0] = r[0] + 0x10;
    q[2] = -1;
    q[3] = -1;
    q[1] = r[1] + 0xC;
    func_002A7550(0x58, q, a, 0, 4);
    n = ss_inf(w->list[w->cur])->f06;
    q[0] = r[0] + 0x52;
    q[1] = r[1] + 0xC;
    q[2] = -1;
    q[3] = -1;
    for (i = 0; i < 8; i++) {
        if (n >= i) {
            func_002B04E0(0x101, 0x101, q, 0x80, 1.0f, 1.0f, 0, 4);
        } else {
            func_002B04E0(0x101, 0x102, q, 0x80, 1.0f, 1.0f, 0, 4);
        }
        q[0] += 0x10;
    }
    save2 = D_0047C0CC[0];
    D_0047C0CC[0] = 0x12;
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    {
        int k = ((u8 *)w + 0x1DF)[w->cur];

        for (i = 0; i < 0x28; i++) {
            if (k == D_0038DCF0[i]) {
                break;
            }
        }
    }
    {
        int j = i + 0x1DC;
    
        func_001475B0(D_00388EC0[j], buf, r[2] - 0x20, NULL, NULL);
    }
    func_00146630(buf, r[0] + 0x10, r[1] + 0x24, 4, NULL);
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
    D_0047C0CC[0] = save2;
}

/* frames -> 1/1000 s, s, min (at 60 frames a second) */
static inline void ss_hms(int t, int *ms, int *s, int *m)
{
    if (ms != NULL) {
        *ms = (t % 60) * 1000 / 60;
    }
    if (s != NULL) {
        *s = t / 60 % 60;
    }
    if (m != NULL) {
        *m = t / 60 / 60;
    }
}

/* the stage record panel of phase 4: best time (min / s / 1/100 s from frames), rank picture
   row, a count; three rows in frames 0x4B with image 0x103 */
//@ func_002B49C0 0x2b49c0
static void func_002B49C0(void)
{
    u8 a;
    int m;
    int s;
    int ms;
    s16 r[4];
    SsRect q;
    s16 uv[4];
    u8 buf[0x80];
    int save;

    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    func_001B4EF0(&W.lerp[17], r, &a, 0, 1.0f);
    q.v[0] = r[0];
    q.v[1] = r[1];
    q.v[2] = r[2];
    q.v[3] = r[3];
    func_001A9110(q.v[0], q.v[1], 0, q.v[2], q.v[3], a, 4);
    q.v[2] = 0x70;
    q.v[3] = 0x10;
    q.v[0] = r[0] + 0x10;
    q.v[1] = r[1] + 4;
    uv[0] = 0;
    uv[1] = 0;
    uv[2] = 0x70;
    uv[3] = 0x10;
    func_002B0410(0x103, q.v, uv, a, 0, 4);
    ss_hms(SGS->st[func_002B5100()].f0, &ms, &s, &m);
    func_00120820(buf, D_00398210, m, s, ms / 10);
    func_0030B380(buf, q.v[0] + 0x78, q.v[1], 4, 0, 14.0f);
    r[1] += 0x1C;
    q.v[0] = r[0];
    q.v[1] = r[1];
    q.v[2] = r[2];
    q.v[3] = r[3];
    func_001A9110(q.v[0], q.v[1], 0, q.v[2], q.v[3], a, 4);
    q.v[2] = 0x70;
    q.v[3] = 0x10;
    q.v[0] = r[0] + 0x10;
    q.v[1] = r[1] + 4;
    uv[0] = 0;
    uv[1] = 0x10;
    uv[2] = 0x70;
    uv[3] = 0x10;
    func_002B0410(0x103, q.v, uv, a, 0, 4);
    q.v[2] = 0x10;
    q.v[3] = 0x10;
    q.v[0] += 0x78;
    uv[0] = 0;
    uv[1] = SGS->st[func_002B5100()].f9 * 0x10;
    uv[2] = 0x10;
    uv[3] = 0x10;
    func_002B0410(0xFB, q.v, uv, a, 0, 4);
    r[1] += 0x1C;
    q.v[0] = r[0];
    q.v[1] = r[1];
    q.v[2] = r[2];
    q.v[3] = r[3];
    func_001A9110(q.v[0], q.v[1], 0, q.v[2], q.v[3], a, 4);
    q.v[2] = 0x70;
    q.v[3] = 0x10;
    q.v[0] = r[0] + 0x10;
    q.v[1] = r[1] + 4;
    uv[0] = 0;
    uv[1] = 0x20;
    uv[2] = 0x70;
    uv[3] = 0x10;
    func_002B0410(0x103, q.v, uv, a, 0, 4);
    func_00120820(buf, "%d", SGS->st[func_002B5100()].f4);
    func_0030B380(buf, q.v[0] + 0x78, q.v[1], 4, 0, 14.0f);
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
}

/* the map panel: interpolator 2 moves to (0x3C, 0x71), shifted so that the current group's
   map position stays inside image 0xF3 */
//@ func_002B4E30 0x2b4e30
static void func_002B4E30(void)
{
    SsWork *const w = &W;
    int px;
    int py;
    int iw;
    int ih;
    s16 y;  /* y before x: x gets s1, y s2 */
    s16 x;

    func_001B1AF0(W.buf, 0xF3, &iw, &ih);
    x = 0x3C;
    y = 0x71;
    if (func_002B5090() < 0x15) {
        {
            /* read before the call (s3) */
            int c = D_004E2DC4[0];

            func_002B1150(c, func_002B5090(), &px, &py);
        }
        x += (s16)(0x78 - MIN(px, 0x78));
        y += (s16)(0x3C - MIN(py, 0x3C));
        x += (s16)((iw - 0x78) - SS_MAX(px, iw - 0x78));
        y += (s16)((ih - 0x3C) - SS_MAX(py, ih - 0x3C));
    }
    ss_to(&w->lerp[2], x, y, -1, -1, 0x80, 0xF);
}

//@ func_002B4FB0 0x2b4fb0
void func_002B4FB0(int g)
{
    D_0039C718 = g;
}

//@ func_002B4FC0 0x2b4fc0
void func_002B4FC0(void)
{
    D_0039C718 = 0;
}

/* back out of the list (phase 2) / the groups (phase 3) to entry 0; 0 = already there */
//@ func_002B4FD0 0x2b4fd0
int func_002B4FD0(void)
{
    SsWork *const w = &W;

    if (W.phase == 2) {
        if (w->cur == 0) {
            return 0;
        }
        w->cur = 0;
        w->dir = 4;
        w->timer = 0xF;
        w->old = 1;
        func_002B5330(0x54);
    } else if (w->phase == 3) {
        if (w->grp == 0) {
            return 0;
        }
        w->grp = 0;
        w->dir = 4;
        w->timer = 0xF;
        w->old = 1;
        func_002B5190(0x15);
    }
    return 1;
}

/* the group under the cursor (mode 0: of the stage under the cursor, 0x15 = none) */
//@ func_002B5090 0x2b5090
u8 func_002B5090(void)
{
    SsWork *const w = &W;

    if (D_004E2DC0[0] == 0) {
        int k = w->list[w->cur];

        if (k < 0x54) {
            return func_002B06D0(k);
        }
        return 0x15;
    }
    return w->glist[w->grp];
}

/* the stage under the cursor */
//@ func_002B5100 0x2b5100
u8 func_002B5100(void)
{
    return W.list[W.cur];
}

//@ func_002B5120 0x2b5120
u8 func_002B5120(void)
{
    SsWork *const w = &W;

    if (ss_at0()) {
        return 7;
    }
    return w->cur - 1;
}

/* the group picture (image 0x96 + k, 0xAB on the first entry) slides in, the background
   cross-fades */
//@ func_002B5190 0x2b5190
static void func_002B5190(int k)
{
    SsWork *const w = &W;
    int img;
    int iw;
    int ih;

    if (ss_at0()) {
        img = 0xAB;
    } else if (k < 0x15) {
        img = k + 0x96;
    } else {
        img = 0x96;
    }
    func_001B1AF0(w->buf, img, &iw, &ih);
    ss_at(&w->lerp[13], -iw, 0x36, -1, -1, 0);
    ss_to(&w->lerp[13], 0x16, 0x36, -1, -1, 0x80, 0xF);
    ss_at(&w->lerp[15], -0x1A4, 0x30, 0x1A4, 0x50, 0);
    ss_to(&w->lerp[15], iw - 0x13C, 0x30, -1, -1, 0x80, 0xF);
    ss_at(&w->lerp[11], -0x100, 0, 0x100, 0x100, 0);
    ss_to(&w->lerp[11], 0, 0, 0x100, 0x100, 0x80, 0xF);
    ss_at(&w->lerp[12], 0, 0, 0x100, 0x100, 0x80);
    ss_to(&w->lerp[12], 0, 0, 0x100, 0x100, 0, 0xF);
}

/* the same for stage st (image 0x30 + its info byte 4; none for st >= 0x54) */
//@ func_002B5330 0x2b5330
static void func_002B5330(int st)
{
    SsWork *const w = &W;
    int img;
    int iw;
    int ih;

    if (ss_at0()) {
        img = 0xAB;
    } else if (st < 0x54) {
        img = (u8)func_002B0670(st) + 0x30;
        func_002B0670(st);
    } else {
        img = -1;
    }
    if (img != -1) {
        func_001B1AF0(w->buf, img, &iw, &ih);
        ss_at(&w->lerp[13], -iw, 0x36, -1, -1, 0);
        ss_to(&w->lerp[13], 0x16, 0x36, -1, -1, 0x80, 0xF);
        ss_at(&w->lerp[15], -0x1A4, 0x30, 0x1A4, 0x50, 0);
        ss_to(&w->lerp[15], iw - 0x13C, 0x30, -1, -1, 0x80, 0xF);
    }
    ss_at(&w->lerp[11], -0x100, 0, 0x100, 0x100, 0);
    ss_to(&w->lerp[11], 0, 0, 0x100, 0x100, 0x80, 0xF);
    ss_at(&w->lerp[12], 0, 0, 0x100, 0x100, 0x80);
    ss_to(&w->lerp[12], 0, 0, 0x100, 0x100, 0, 0xF);
}

/* stage k is cleared */
static inline int ss_done(int k)
{
    if (k >= 0x54) {
        return 0;
    }
    if (SGS->st[k].f0 == 0) {
        return 0;
    }
    return 1;
}

/* step forward (phase 3: groups, 2: list, 4: list wrapping, 5: the choice) */
//@ func_002B5500 0x2b5500
void func_002B5500(void)
{
    SsWork *const w = &W;
    u8 p = W.phase;
    int n;

    W.prev = p;
    W.dir = 1;
    if (p == 3) {
        w->old = w->grp;
        w->grp = (w->grp + 1) % w->gn;
        func_002B4E30();
        w->timer = 0xF;
        func_002B5190(func_002B5090());
        return;
    }
    if (w->phase == 2) {
        if (w->cur < w->n - 1) {
            w->old = w->cur;
            w->cur = w->cur + 1;
            func_002B4E30();
            w->timer = 0xF;
            func_002B5330(func_002B5100());
        }
    } else if (w->phase == 4) {
        w->cur = (w->cur + 1) % w->n;
        if (ss_done(func_002B5100())) {
            ss_to(&w->lerp[17], 0xE0, 0x98, 0x118, 0x18, 0x80, 0x1E);
        } else {
            ss_to(&w->lerp[17], 0x200, 0x98, 0x118, 0x18, 0, 0x1E);
        }
    } else if (w->phase == 5) {
        n = 3;
        if (SGS->f254A[2][1] >= 2 && SGS->f254A[11][1] >= 2 && SGS->f254A[14][1] >= 2) {
            n = 4;
        }
        w->f1C6 = (w->f1C6 + 1) % n;
    }
}

/* step back */
//@ func_002B5730 0x2b5730
void func_002B5730(void)
{
    SsWork *const w = &W;
    u8 p = W.phase;
    int n;

    W.prev = p;
    W.dir = 2;
    if (p == 3) {
        w->old = w->grp;
        w->grp = (w->grp + w->gn - 1) % w->gn;
        func_002B4E30();
        w->timer = 0xF;
        func_002B5190(func_002B5090());
        return;
    }
    if (w->phase == 2) {
        if (w->cur > 0) {
            w->old = w->cur;
            w->cur = w->cur - 1;
            func_002B4E30();
            w->timer = 0xF;
            func_002B5330(func_002B5100());
        }
    } else if (w->phase == 4) {
        w->cur = (w->cur + w->n - 1) % w->n;
        if (ss_done(func_002B5100())) {
            ss_to(&w->lerp[17], 0xE0, 0x98, 0x118, 0x18, 0x80, 0x1E);
        } else {
            ss_to(&w->lerp[17], 0x200, 0x98, 0x118, 0x18, 0, 0x1E);
        }
    } else if (w->phase == 5) {
        n = 3;
        if (SGS->f254A[2][1] >= 2 && SGS->f254A[11][1] >= 2 && SGS->f254A[14][1] >= 2) {
            n = 4;
        }
        w->f1C6 = (w->f1C6 + n - 1) % n;
    }
}

typedef struct { u8 id[14]; } SsStory;
typedef struct { u8 pad0[0x1400]; SsStory r[1]; } SsTbl;
/* the place of stage id in the story's list, 6 or the list's end for the bonus stage, else -1 */
static inline int ss_posc(u8 *t, int id)
{
    int j;

    for (j = 0; j < 6; j++) {
        if (t[j] >= 0x54) {
            break;
        }
        if (t[j] == id) {
            return j;
        }
    }
    if ((u8)id == t[6]) {
        return j;
    }
    return -1;
}

/* Builds the stage list of story k: none, its stages up to the progress index, then the bonus
   stage when it is open */
//@ func_002B5960 0x2b5960
static u8 func_002B5960(int k)
{
    SsWork *const w = &W;
    int i;
    int s;
    int f;      /* 0 = past the progress index: the stage is shown as locked */
    u8 *t;
    u8 *e;
    int a;
    int b;
    int p;

    t = ((SsTbl *)D_00378680)->r[k].id;
    f = 1;
    e = SGS->f254A[k];
    a = SGS->f254A[k][0];
    b = SGS->f254A[k][2];
    W.list[0] = 0x54;
    W.n = 1;
    for (i = 0; i < 6; i++) {
        s = t[i];
        if (s >= 0x54) {
            break;
        }
        if (!f) {
            w->list[w->n] = 0x54;
        } else {
            w->list[w->n] = s;
        }
        if (a == i) {
            f = 0;
        }
        if (b == i) {
            w->cur = w->n;
            w->old = w->cur;
        }
        w->n++;
    }
    if (SGS->f254A[k][1] < 2) {
        return w->n;
    }
    s = t[6];
    if (SGS->st[s].f8 > 0 && (p = e[0], p >= ss_posc(t, s))) {
        w->list[w->n] = s;
    } else {
        w->list[w->n] = 0x54;
    }
    if (b + 1 == w->n) {
        w->cur = w->n;
        w->old = w->cur;
    }
    w->n++;
    return w->n;
}

/* the stage list of group g: the open stages of D_0038DCF0 in that group; cursor clamped,
   top scrolled so the cursor is within 3 of it; returns the count. static: func_002B5C50
   keeps t1 / t2 across the call */
//@ func_002B5B30 0x2b5b30
static int func_002B5B30(int g)
{
    SsWork *const w = &W;
    int i;
    int j;

    W.top = 0;
    W.n = 0;
    for (i = 0; i < 0x54; i++) {
        if (SGS->st[i].f8 != 0) {
            for (j = 0; j < 0x28; j++) {
                if (i == D_0038DCF0[j]) {
                    break;
                }
            }
            if (j < 0x28 && g == func_002B06D0(i)) {
                w->list[w->n] = i;
                w->n++;
            }
        }
    }
    w->cur = SS_MIN(w->cur, w->n - 1);
    {
        int c = w->cur;

        while (c - w->top >= 3) {
            w->top++;
        }
    }
    return w->n;
}

/* the group list: 0x15 (all) first, then every group with an open stage; cursor on the
   group D_0039C718 */
//@ func_002B5C50 0x2b5c50
static u8 func_002B5C50(void)
{
    SsWork *const w = &W;
    int i;

    W.glist[0] = 0x15;
    W.gn = 1;
    for (i = 0; i < 0x15; i++) {
        if (func_002B5B30(i)) {
            w->glist[w->gn] = i;
            if (D_0039C718 == i) {
                w->grp = w->gn;
            }
            w->gn++;
        }
    }
    w->grp = SS_MIN(w->grp, w->gn - 1);
    w->old = w->grp;
    return w->gn;
}

/* the phase switch: sets up the 22 interpolators (and the title object's) for phase k. A store
   blast of constants, written per case in the order of each record's LAST store - and in case
   1's "to" block before the func_001B1AF0 call in the order of the last NONZERO store: the
   `sh $zero` stores all float down to the call (tools/case_stores.py --nonzero; batch 73). Case
   0 (reset) falls into case 1 (opening). The phase byte is re-read after its store (volatile),
   as in SceneMugenSel.c's func_00326250 */
#define L(k) (&w->lerp[k])
//@ func_002B5D10 0x2b5d10
void func_002B5D10(int k)
{
    SsWork *const w = &W;
    StObj *const o = &D_005C1830;
    int iw;
    int ih;

    W.prev = W.phase;
    W.phase = k;
    switch (*(volatile u8 *)&W.phase) {
    case 0:
        ss_put(&o->lerp, -0x50, 0, 0x2A0, 0x190, 0x80);
        ss_put(L(1), 0, 0x180, 0x200, 0x58, 0x80);
        ss_put(L(3), 0, 0, 0x168, 0x28, 0x80);
        ss_put(L(5), 0, 0, 0x130, 0x38, 0x80);
        ss_put(L(4), 0x98, 0x158, 0x168, 0x28, 0x80);
        ss_put(L(6), 0xD0, 0x148, 0x130, 0x38, 0x80);
        ss_put(L(8), 0x149, 0xB, 0xA8, 0x18, 0x80);
        ss_put(L(10), 0xD0, 0, 0x130, 0x180, 0x80);
        ss_put(L(7), 0xC, -0x28, -1, -1, 0);
        ss_put(L(9), 8, 0x8D, 0x1F0, 0xC8, 0);
        ss_put(L(11), -0x100, 0, 0x100, 0x100, 0);
        ss_put(L(12), -0x100, 0, 0x100, 0x100, 0);
        ss_put(L(13), -0xF8, 0x36, -1, -1, 0);
        ss_put(L(15), -0x1A4, 0x30, 0x1A4, 0x50, 0);
        ss_put(L(14), 0x200, 0x130, -1, -1, 0);
        ss_put(L(16), 0x200, 0x12E, -1, -1, 0);
        ss_put(L(2), 0x3C, 0x71, -1, -1, 0);
        ss_put(L(17), 0x200, 0x98, 0x118, 0x18, 0);
        ss_put(L(18), 8, 0xFE, 0x110, 0x5C, 0);
        ss_put(L(19), 0x118, 0xFA, 0xE0, 0x64, 0);
        ss_put(L(21), 0x90, 0x93, -1, -1, 0);
        ss_put(L(20), 8, 0x122, 0xF0, 0x38, 0);
        /* fall through */
    case 1:
        w->dir = 3;
        w->phase = 1;
        w->timer = 0x1E;
        if (D_004E2DC0[0] == 0) {
            func_002B5960(D_004E2DC4[0]);
            func_002B5330(func_002B5100());
            func_002B4E30();
        } else if (D_004E2DC0[0] == 1) {
            func_002B5C50();
            func_002B5190(func_002B5090());
            func_002B4E30();
        } else {
            ss_to(L(2), 0x3C, 0x71, -1, -1, 0x80, 0x1E);
        }
        ss_to(&o->lerp, -0x50, 0, 0x2A0, 0x190, 0x80, 0x1E);
        ss_to(L(1), 0, 0x180, 0x200, 0x58, 0x80, 0x1E);
        ss_to(L(3), 0, 0, 0x168, 0x28, 0x80, 0x1E);
        ss_to(L(5), 0, 0, 0x130, 0x38, 0x80, 0x1E);
        ss_to(L(4), 0x98, 0x158, 0x168, 0x28, 0x80, 0x1E);
        ss_to(L(6), 0xD0, 0x148, 0x130, 0x38, 0x80, 0x1E);
        ss_to(L(7), 0xC, 0xC, -1, -1, 0x80, 0x1E);
        ss_to(L(8), 0x149, 0xB, 0xA8, 0x18, 0x80, 0x1E);
        ss_to(L(9), 8, 0x8D, 0x1F0, 0xC8, 0x80, 0x1E);
        ss_to(L(10), 0xD0, 0, 0x130, 0x180, 0x80, 0x1E);
        func_001B1AF0(w->buf, D_004E2DC4[0] + 0x18, &iw, &ih);
        ss_to(L(14), 0x1F8 - iw, 0x130, -1, -1, 0x80, 0x1E);
        ss_to(L(16), 0x1B4 - iw, 0x12E, -1, -1, 0x80, 0x1E);
        break;
    case 2:
        if (!D_004E18C8[0].b0 && D_004E0BF8[0] != 0) {
            func_001B5390(0, D_00389110, 1);
            func_001B6640(0);
        }
        func_002B5960(D_004E2DC4[0]);
        break;
    case 3:
        if (!D_004E18C8[0].b0 && D_004E0BF8[0] != 0) {
            func_001B5390(0, D_00389110, 1);
            func_001B6640(0);
        }
        func_002B5C50();
        ss_put(L(18), 8, 0xFE, 0x110, 0x5C, 0);
        ss_put(L(19), 0x118, 0xFA, 0xE0, 0x64, 0);
        ss_put(L(17), 0x200, 0x98, 0x118, 0x18, 0);
        break;
    case 4:
        func_002B5B30(func_002B5090());
        ss_to(L(18), 8, 0xFE, 0x110, 0x5C, 0x80, 0x1E);
        ss_to(L(19), 0x118, 0xFA, 0xE0, 0x64, 0x80, 0x1E);
        if (ss_done(func_002B5100())) {
            ss_to(L(17), 0xE0, 0x98, 0x118, 0x18, 0x80, 0x1E);
        } else {
            ss_to(L(17), 0x200, 0x98, 0x118, 0x18, 0, 0x1E);
        }
        break;
    case 5:
        ss_to(L(20), 8, 0x122, 0xF0, 0x38, 0x80, 0x1E);
        break;
    case 6:
        w->dir = 5;
        w->timer = 0x1E;
        ss_to(L(3), 0, -0x28, 0x168, 0x28, 0x80, 0x1E);
        ss_to(L(5), 0, -0x38, 0x130, 0x38, 0x80, 0x1E);
        ss_to(L(4), 0x98, 0x180, 0x168, 0x28, 0x80, 0x1E);
        ss_to(L(6), 0xD0, 0x180, 0x130, 0x38, 0x80, 0x1E);
        ss_to(L(8), 0x149, 0xB, 0xA8, 0x18, 0, 0x1E);
        ss_to(L(10), 0xD0, 0, 0x130, 0x180, 0, 0x1E);
        ss_to(L(7), 0xC, -0x28, -1, -1, 0, 0x1E);
        ss_to(L(9), 8, 0x8D, 0x1F0, 0xC8, 0, 0x1E);
        ss_to(L(11), -0x100, 0, 0x100, 0x100, 0, 0x1E);
        ss_to(L(13), -0x150, 0x30, -1, -1, 0, 0x1E);
        ss_to(L(14), 0x200, 0x130, -1, -1, 0, 0x1E);
        ss_to(L(17), 0x200, 0x98, 0x118, 0x18, 0, 0x1E);
        ss_to(L(18), 8, 0xFE, 0x110, 0x5C, 0, 0x1E);
        ss_to(L(19), 0x118, 0xFA, 0xE0, 0x64, 0, 0x1E);
        ss_to(L(21), 0x90, 0x93, -1, -1, 0, 0x1E);
        ss_to(L(20), 8, 0x122, 0xF0, 0x38, 0, 0x1E);
        break;
    case 7:
        w->timer = 0xF;
        w->dir = 5;
        ss_to(L(7), 0xC, -0x28, -1, -1, 0, 0x1E);
        ss_to(L(9), 9, 0x92, 0x1F0, 0xB0, 0, 0x1E);
        ss_to(L(11), -0x100, 0, 0x100, 0x100, 0, 0x1E);
        ss_to(L(13), -0x150, 0x30, -1, -1, 0, 0x1E);
        ss_to(L(14), 0x200, 0x130, -1, -1, 0, 0x1E);
        if (D_004E2DC0[0] == 1) {
            func_002B4E30();
        }
        break;
    case 8:
        break;
    }
}
#undef L

//@ func_002B6AD0 0x2b6ad0
u8 func_002B6AD0(void)
{
    return W.phase;
}

//@ func_002B6AE0 0x2b6ae0
void func_002B6AE0(void)
{
    SsWork *const w = &W;

    if (W.buf == NULL) {
        w->buf = func_001026A0(1, 7, NULL, 0, 0, 0, D_0038DDA0, 0x7CA);
        func_00102930(0);
        w->f0 = 0;
    }
}

//@ func_002B6B50 0x2b6b50
void func_002B6B50(void)
{
    SsWork *const w = &W;

    if (W.f0 != 0) {
        func_002B5D10(0);
        return;
    }
    func_00102930(1);
    func_001013D0(0);
    w->timer = 0x1E;
    w->phase = 0;
    w->dir = 3;
    w->prev = 0;
    w->grp = 1;
    w->cur = 1;
    w->f1C6 = D_004E18C5[0];
    w->old = 1;
    if (SGS->f254A[2][1] < 2 || SGS->f254A[11][1] < 2 || SGS->f254A[14][1] < 2) {
        w->f1C6 = w->f1C6 > 3 ? 3 : w->f1C6;
    }
    func_002B5D10(0);
    func_0030C130();
    w->f0 = 1;
}

//@ func_002B6C40 0x2b6c40
void func_002B6C40(void)
{
    SsWork *const w = &W;

    if (W.buf != NULL) {
        func_00102930(1);
        func_00102E90(w->buf);
        w->buf = NULL;
        w->f0 = 0;
    }
}

//@ func_002B6C90 0x2b6c90
void func_002B6C90(void)
{
    SsWork *const w = &W;

    if (D_004E5723[0] == 0 && w->timer > 0) {
        w->timer--;
        if (w->timer == 0) {
            if (w->phase == 1) {
                if (D_004E2DC0[0] == 0) {
                    func_002B5D10(2);
                } else if (D_004E2DC0[0] == 1) {
                    func_002B5D10(3);
                }
            } else if (w->phase == 6) {
                func_002B5D10(8);
            } else if (w->phase == 7) {
                func_002B5D10(8);
            }
        }
    }
}

//@ func_002B6D50 0x2b6d50
void func_002B6D50(void)
{
    SsWork *const w = &W;
    u8 a;
    s16 r[4];

    func_002A6F90();
    func_002B0730();
    if (D_004E2DC0[0] == 0) {
        func_002B2F90();
    } else if (D_004E2DC0[0] == 1) {
        func_002B1D00();
    }
    if (w->phase == 4) {
        func_002B4460();
        func_002B49C0();
    }
    if (w->phase == 5) {
        func_001B4EF0(&w->lerp[20], r, &a, 0, 1.0f);
        func_002ABF20(r, a, w->f1C6, 4);
    }
    func_002B1360(2);
    func_002B0B50();
}
