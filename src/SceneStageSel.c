/* SceneStageSel.c -- 0x2B03C0-0x2B6E30 (38 functions, 0x6A70 bytes).
   Staging copy (harness only, not in the build; batch 66): the stage select (tu_00278E50
   calls the set-up / step / draw entry points). One work block D_005C1D30 (SsWork: the parts
   pack, 22 interpolators, the phase / cursor bytes, a group list and a stage list), the stage
   info table D_004C7844, the game state D_004DEAB0 (per-stage records at 0x2150, item records
   at 0x254A). Functions in address order; a function still in asm is a placeholder comment.
   Notes: docs/notes/batch66.md.

   Status: 29 of 38 functions MATCH (harness, --data clean: the C emits no data), all 30
   functions under 0x400 bytes attempted, 1 parked (func_002B5960, 63.8%, in
   staging/nonmatching/SceneStageSel/); 8 large ones not attempted (func_002B0730 0x420,
   func_002B0B50 0x600, func_002B1360 0x9A0 VU0, func_002B1D00 0x1290 VU0, func_002B2F90 0x14D0
   VU0, func_002B4460 0x560, func_002B49C0 0x470, func_002B5D10 0xDC0). Static: func_002B0670,
   func_002B06D0, func_002B5B30 (their C callers keep argument / temp registers across the
   calls); everything else global. No pragmas.

   Data (docs/notes/batch66.md): everything stays an extern (no rodata range):
     .bss    0x5C1D30-0x5C1F20 D_005C1D30 (SsWork); D_005C1EF4 / D_005C1EF5 also read by the asm
             tu_00278E50
     .sbss   0x39C718 D_0039C718 (u8)
     .rodata 0x38DC50-0x38DCF0 the position tables of func_002B1150, D_0038DCF0 (stage ids,
             also func_002B4460), "SceneStageSel.c" D_0038DDA0 (its last byte is the folded
             label D_0038DDAF of ObjAction.c, so no C literal) */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "linkdata.h"     /* func_001026A0 / func_00102930 / func_00102E90 */
#include "cmnparts.h"     /* CpBuf, func_001B1460 .. func_001B1AF0 */
#include "SceneTitle.h"   /* func_002A6F90, D_005C1B04 */
#include "SceneStageSel.h"

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0 (= SceneTitle.c StLerp, SceneMugenSel.c MsLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} SsLerp;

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
    int f0;             /* 0x0 nonzero = cleared (func_002B5500) */
    u8 pad4[4];
    u8 f8;              /* 0x8 nonzero = open (func_002B5B30) */
    u8 pad9[3];
} SsSt; /* 0xC */
typedef struct {
    u8 pad0[0x2150];
    SsSt st[0x54];          /* 0x2150 per stage */
    u8 pad2540[0x254A - 0x2540];
    u8 f254A[0x18][4];      /* 0x254A item records ([k][1] = count; SceneMugenSel.c's
                               f2548[k][3]) */
} SsGs;
#define SGS ((SsGs *)&D_004DEAB0)

/* ---- data ---- */

extern u8 D_0039C718;           /* .sbss the group to start on (func_002B4FB0) */
extern u8 D_004E5723[];         /* .bss */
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

/* ---- functions of other units ---- */

int func_001B4EF0(SsLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
void func_002ABF20(s16 *r, int a, int b, int c);                /* SceneCharaSel (asm) */
/* func_0030C130: types.h; D_005C1B04: SceneTitle.h (batch 69) */

/* ---- functions of this unit ---- */

void func_002B0730(void);
void func_002B0B50(void);
void func_002B1150(int c, int k, int *x, int *y);
void func_002B1360(int k);
void func_002B1D00(void);
void func_002B2F90(void);
void func_002B4460(void);
void func_002B49C0(void);
u8 func_002B5090(void);
u8 func_002B5100(void);
void func_002B5190(int k);
void func_002B5330(int st);
void func_002B5D10(int k);

/* ---- helpers ---- */

/* the game's min / max spellings (macros.h MIN gives the other compare for these) */
#define SS_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SS_MAX(a, b) ((a) < (b) ? (b) : (a))

/* interpolator commands (SceneTitle.c st_lerp_at / st_lerp_to) */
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

/* ======================================================================= functions ==== */

/* cmnparts wrappers on the unit's parts pack (SceneTitle.c func_002A7550.. on its own pack);
   the last two int arguments come in the opposite order of the cmnparts parameters */
//@ func_002B03C0 0x2b03c0
void func_002B03C0(int i, s16 *r, int a, int c, int b)
{
    func_001B1890(W.buf, i, r[0], r[1], 0, r[2], r[3], a, b, c);
}

//@ func_002B0410 0x2b0410
void func_002B0410(int i, s16 *r, s16 *uv, int a, int c, int b)
{
    func_001B18F0(W.buf, i, r[0], r[1], 0, r[2], r[3], uv[0], uv[1], uv[2], uv[3], a, b, c);
}

//@ func_002B0480 0x2b0480
void func_002B0480(int i, s16 *pt, int a, int c, int b, f32 sx, f32 sy)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1460(W.buf, i, pos, a, b, c, sx, sy);
}

//@ func_002B04E0 0x2b04e0
void func_002B04E0(int i, int j, s16 *pt, int a, int c, int b, f32 sx, f32 sy)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1970(W.buf, i, j, pos, a, b, c, sx, sy);
}

//@ func_002B0550 0x2b0550
void func_002B0550(int i, s16 *pt, u8 *col, int c, int b, f32 sx, f32 sy)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B15B0(W.buf, i, pos, col, b, c, sx, sy);
}

//@ func_002B05B0 0x2b05b0
void func_002B05B0(int i, int j, s16 *pt, u8 *col, int c, int b, f32 sx, f32 sy)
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
void func_002B0620(s16 *r, int a, int b)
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

INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B0730);

INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B0B50);

/* position of group k on the map for character c (D_004E2DC4), special cases per character */
//@ func_002B1150 0x2b1150
void func_002B1150(int c, int k, int *x, int *y)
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

INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B1360);

INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B1D00);

INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B2F90);

INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B4460);

INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B49C0);

/* the map panel: interpolator 2 moves to (0x3C, 0x71), shifted so that the current group's
   map position stays inside image 0xF3 */
//@ func_002B4E30 0x2b4e30
void func_002B4E30(void)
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

/* the cursor of the active list is on its first entry */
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
void func_002B5190(int k)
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
void func_002B5330(int st)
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

/* func_002B5960: NON-MATCHING (63.8% (entry / first-loop colouring)), best attempt in nonmatching/SceneStageSel/func_002B5960.c */
INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B5960);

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
u8 func_002B5C50(void)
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

INCLUDE_ASM("asm/nonmatchings/SceneStageSel", func_002B5D10);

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
