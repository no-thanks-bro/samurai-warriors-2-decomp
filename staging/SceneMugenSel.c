/* SceneMugenSel.c -- 0x323930-0x327170 (31 functions, 0x3840 bytes).
   Staging copy (harness only, not in the build; batch 64): the stage select of the shop's
   "mugen" mode (StateShop.c calls func_00326E30 / 0x326EE0 / 0x326FC0 / 0x3270C0 / 0x326250 and
   the asm func_002DD770 the rest). One work block D_005EC680 (MsWork: the parts pack, 16
   interpolators drawn with the cmnparts API through the wrappers func_00323930..func_00323A80,
   the phase / cursor bytes and the stage list), the stage records of D_00378680 + 0x1E60.
   Functions in address order; a function still in asm is a placeholder comment.
   Notes: docs/notes/batch64.md.

   Status: 27 of 31 functions MATCH (harness, --data clean), 6,160 of 14,400 bytes; nothing
   parked; 4 not attempted (func_00323DE0 0x8F0, func_003246D0 0x750, func_00324F80 0x420,
   func_00326250 0xBD0). Static: func_00325B50 / 0x325C20 / 0x325CB0 (their only caller
   func_00325E50 keeps a0 / a1 / t-registers across the calls); everything else global. No
   pragmas.

   Data (docs/notes/batch64.md):
     .rodata 0x398E28-0x398E70 (this unit's): "%s" (func_00325450 / 0x3255E0), jtbl_00398E30
             (func_00326250, asm), "SceneMugenSel.c" (func_00326E30) - the two literals from C
     .bss    0x5EC680-0x5EC810 D_005EC680 (MsWork); the file map's row starts at 0x5EC684, but
             D_005EC680 (the "set up" word) is used only by this unit and StateShop's asm
             func_002DD770
     .rodata of other units: D_00378680 (stage records), D_00381E00 (stage names),
             D_00389390 / 94 / 98 / D_00389740 (string pointers) */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "linkdata.h"     /* func_001026A0 / func_00102930 / func_00102E90 */
#include "cmnparts.h"     /* CpBuf, CP_IMG, func_001B1460 / 0x1B1890 / 0x1B18F0 */
#include "font.h"         /* func_00146F10, the draw state D_0047C0A4 .. D_0047C0B0 */

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0 (= SceneTitle.c StLerp, ScenePreBattle.c PbLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} MsLerp;

/* D_005EC680 (0x190): the unit's work block */
typedef struct {
    int f0;             /* 0x000 D_005EC680 1 = set up (func_00326EE0) */
    CpBuf *buf;         /* 0x004 D_005EC684 parts pack (LINKDATA 1/0x33 or 1/0x34) */
    MsLerp lerp[16];    /* 0x008 D_005EC688 .. D_005EC7B4 */
    u8 mode;            /* 0x148 D_005EC7C8 1 = the second pack (StateShop.c: extern u8 D_005EC7C8[]) */
    u8 phase;           /* 0x149 D_005EC7C9 */
    u8 prev;            /* 0x14A D_005EC7CA phase before the last step */
    u8 timer;           /* 0x14B D_005EC7CB */
    u8 f14C;            /* 0x14C 1 / 2 = last step back / forward, 3 = reset */
    u8 sel;             /* 0x14D D_005EC7CD floor group (x 10) */
    u8 cur;             /* 0x14E D_005EC7CE cursor in list */
    u8 old;             /* 0x14F previous sel / cur */
    u8 list[0x38];      /* 0x150 stage ids (func_00325E50) */
    u8 n;               /* 0x188 D_005EC808 entries in list */
    u8 top;             /* 0x189 D_005EC809 first entry shown */
    u8 pad18A[6];
} MsWork;
extern MsWork D_005EC680;
#define W D_005EC680

/* stage record at D_00378680 + 0x1E60 (34 bytes; StateShop.c ShopSt, ScenePreBattle.c PbSt) */
typedef struct {
    u8 pad0[4];
    u8 f4;          /* 0x04 index into D_00381E00 (name) */
    u8 pad5[0x14 - 5];
    u8 f14[2];      /* 0x14 game-state bits that must be set (0xFF = none) */
    u8 f16;         /* 0x16 required level + 1 (0xFF = any) */
    u8 f17;         /* 0x17 lowest level */
    u8 f18;         /* 0x18 highest level */
    u8 f19[2];      /* 0x19 excluded values of D_004E2DF0 */
    u8 f1B;         /* 0x1B group (0xFF = not a mugen stage) */
    u8 f1C[2];      /* 0x1C stages that must not be in the list */
    u8 f1E;         /* 0x1E item whose count must be >= 2 */
    u8 pad1F[0x22 - 0x1F];
} MsSt;
typedef struct {
    u8 pad0[0x1E60];
    MsSt st[1];     /* 0x1E60 */
} MsTblSt;
#define MST(i) (&((MsTblSt *)D_00378680)->st[i])

/* the game state block D_004DEAB0 as this unit reads it */
typedef struct {
    u8 pad0[0x2542];
    u8 bits[6];             /* 0x2542 bit array */
    u8 f2548[0x18][4];      /* 0x2548 item records, [k][3] = count */
} MsGs;
#define MGS ((MsGs *)&D_004DEAB0)

/* ---- data ---- */

extern s16 D_004E0FF0[];        /* .bss game-state word (D_004DEAB0 + 0x2540): highest floor */
extern CpBuf *D_005C1B04[];     /* .bss another scene's parts pack */
extern u8 D_005C1CD6[];         /* .bss (SceneCharaSel) */
extern u8 D_005C1CDC[];         /* .bss (SceneCharaSel) */
extern u8 D_0039C29C[];         /* .sdata colour bytes (only the address is used) */
extern char *D_00381E00[];      /* .rodata stage name pointers */
extern char *const D_00389390;  /* .rodata string pointers (another unit's) */
extern char *const D_00389394;
extern char *const D_00389398;
extern char *const D_00389740;

/* ---- functions of other units ---- */

int func_001B4EF0(MsLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
void func_002A6F90(void);                                       /* SceneTitle.c */
void func_002A75A0(int i, s16 *r, s16 *uv, int a, int c, int b);  /* SceneTitle.c */
void func_001013D0(int a);
void func_001AD6D0(char *s, int a, int b);                     /* (PartsSugo6.c, StateConfig.c) */
void func_0030DBC0(int x, int y, int z, int w, int h, int alpha, int k);    /* window */
void func_0030E9A0(int x, int y, int z, int w, int h, int alpha, int k);
void func_0030EE30(int x, int y, int z, int w, int h, int alpha, int k);
void func_0030F700(int x, int y, int z, int w, int h, void *col, int a, int b, int c);
int func_00323850(int a, u8 b);                                 /* tu_00323850 (price) */
void func_002AABA0(s16 *r, int a, int c);                       /* SceneCharaSel (asm) */
void func_002A93F0(int i, s16 *r, int a, int c, int b);         /* SceneCharaSel (asm) */

/* ---- functions of this unit ---- */

void func_00323970(int i, s16 *r, int a, int c, int b);
void func_00323A30(s16 *r, int a, int b);
void func_00323DE0(void);
void func_003246D0(void);
void func_00324F80(int a, int sel, int x, int y, int alpha);
void func_00325450(int st, int sel, int x, int y, int a);
void func_003255E0(int sel, int x, int y, int a);
void func_00326250(int k);

/* ======================================================================= functions ==== */

/* cmnparts wrappers on the unit's parts pack (SceneTitle.c func_002A7550.. on its own pack);
   the last two int arguments come in the opposite order of the cmnparts parameters */
//@ func_00323930 0x323930
void func_00323930(int i, f32 *pos, int a, int c, f32 sx, f32 sy)
{
    func_001B1460(W.buf, i, pos, a, 1, c, sx, sy);
}

//@ func_00323970 0x323970
void func_00323970(int i, s16 *r, int a, int c, int b)
{
    func_001B1890(W.buf, i, r[0], r[1], 0, r[2], r[3], a, b, c);
}

//@ func_003239C0 0x3239c0
void func_003239C0(int i, s16 *r, s16 *uv, int a, int c, int b)
{
    func_001B18F0(W.buf, i, r[0], r[1], 0, r[2], r[3], uv[0], uv[1], uv[2], uv[3], a, b, c);
}

//@ func_00323A30 0x323a30
void func_00323A30(s16 *r, int a, int b)
{
    func_001B1890(D_005C1B04[0], D_004E2DF0[0], r[0], r[1], 0, r[2], r[3], a, b, 0);
}

//@ func_00323A80 0x323a80
u64 func_00323A80(int i, int a)
{
    CpBuf *b = W.buf;

    return func_00104F90(CP_IMG(b, i), 0x1D00, 0x3FFC, a);
}

//@ func_00323AD0 0x323ad0
void func_00323AD0(void)
{
    u8 a;
    s16 r[4];

    func_002A6F90();
    func_001B4EF0(&W.lerp[6], r, &a, 0, 1.0f);
    func_00323A30(r, a, 0);
}

//@ func_00323B20 0x323b20
void func_00323B20(void)
{
    f32 pos[4];

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_00323930(0x3D, pos, 0x80, 0, 1.0f, 1.0f);
}

//@ func_00323B70 0x323b70
void func_00323B70(void)
{
    MsWork *const w = &W;
    u8 a;
    s16 r[4];
    s16 uv[4];

    func_001B4EF0(&W.lerp[2], r, &a, 0, 1.0f);
    func_00323970(5, r, a, 0, 2);
    func_001B4EF0(&W.lerp[3], r, &a, 0, 1.0f);
    func_00323970(4, r, a, 0, 2);
    func_001B4EF0(&W.lerp[0], r, &a, 0, 1.0f);
    func_00323970(1, r, a, 0, 2);
    func_001B4EF0(&W.lerp[1], r, &a, 0, 1.0f);
    func_00323970(0, r, a, 0, 2);
    func_001B4EF0(&W.lerp[4], r, &a, 0, 1.0f);
    if (W.phase == 3) {
        func_00323970(0x15, r, a, 0, 2);
    } else if (w->phase == 4) {
        func_00323970(0x16, r, a, 0, 2);
    }
    if (W.mode != 1) {
        func_001B4EF0(&w->lerp[5], r, &a, 0, 1.0f);
        uv[0] = 0;
        uv[1] = 0x48;
        uv[2] = 0xA8;
        uv[3] = 0x18;
        func_002A75A0(0x51, r, uv, a, 0, 2);
    }
    if (w->phase == 3) {
        func_001AD6D0(D_00389390, 0x80, 2);
    } else if (w->phase == 4) {
        if (w->cur < w->n) {
            func_001AD6D0(D_00389394, 0x80, 2);
        } else {
            func_001AD6D0(D_00389398, 0x80, 2);
        }
    }
}

/* func_00323DE0: asm */

/* func_003246D0: asm */

//@ func_00324E20 0x324e20
void func_00324E20(void)
{
    u8 a;
    s16 r[4];

    func_001B4EF0(&W.lerp[12], r, &a, 0, 1.0f);
    func_0030DBC0(r[0], r[1], 0, r[2], r[3], a, 4);
    func_001B4EF0(&W.lerp[10], r, &a, 0, 1.0f);
    func_00323970(0x10, r, a, 0, 4);
    func_001B4EF0(&W.lerp[11], r, &a, 0, 1.0f);
    func_002AABA0(r, a, 0);
    func_001B4EF0(&W.lerp[7], r, &a, 0, 1.0f);
    func_002A93F0(D_005C1CDC[D_005C1CD6[0]] + 0x68, r, a, 0, 1);
    r[2] = 0x40;
    r[3] = 0x40;
    r[0] -= 3;
    r[1] -= 0x10;
    func_002A93F0(D_005C1CDC[D_005C1CD6[0]] + 0x82, r, a, 0, 1);
}

/* func_00324F80: asm */

//@ func_003253A0 0x3253a0
void func_003253A0(void)
{
    MsWork *const w = &W;
    int i;
    int n = D_004E0FF0[0];

    /* y first: the IVs get their s-registers in the order of the expressions in the body */
    for (i = 0; i <= 5; i++) {
        int y = i * 0x22 + 0x97;
        if (n < i * 10) {
            break;
        }
        func_00324F80(i * 10 + 1, w->sel == i, 0x1C, y, 0x80);
    }
}

//@ func_00325450 0x325450
void func_00325450(int st, int sel, int x, int y, int a)
{
    int save;
    u8 buf[0x100];

    if (sel) {
        func_0030EE30(x, y, 0, 0xE0, 0x18, a, 1);
    } else {
        func_0030E9A0(x, y, 0, 0xE0, 0x18, a, 1);
        if (D_004E0BF8[0] < func_00323850(D_004E2FA8[0], st)) {
            func_0030F700(x, y, 0, 0xE0, 0x18, D_0039C29C, 0x4A, 0x4A, 1);
        }
    }
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    func_00120820(buf, "%s", D_00381E00[MST(st)->f4]);
    func_00146F10(buf, x + 8, y + 4, 0xC8, 0x10, 1, 0);
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
}

//@ func_003255E0 0x3255e0
void func_003255E0(int sel, int x, int y, int a)
{
    int save;
    u8 buf[0x100];

    if (sel) {
        func_0030EE30(x, y, 0, 0xE0, 0x18, a, 1);
    } else {
        func_0030E9A0(x, y, 0, 0xE0, 0x18, a, 1);
    }
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    func_00120820(buf, "%s", D_00389740);
    func_00146F10(buf, x + 8, y + 4, 0xC8, 0x10, 1, 0);
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
}

/* the stage list: scroll top so that cur is shown, draw up to 6 entries (the one equal to the
   entry under the cursor highlighted), the "back" entry, and the two scroll arrows (uv v = 0x20
   on the side that just scrolled). A PLAIN pointer w (a `const` one keeps the first two reads
   in s1 too; here they are folded `%lo`, the loops use the hoisted base) */
//@ func_003256E0 0x3256e0
void func_003256E0(void)
{
    MsWork *w = &W;
    int old = W.top;
    int i;
    int y;
    s16 r[4];
    s16 uv[4];

    while (w->cur < w->top) {
        w->top--;
    }
    while (w->cur >= w->top + 6) {
        w->top++;
    }
    for (y = 0x8E, i = 0; (w->n > 6 ? 6 : w->n) > i; y += 0x20, i++) {
        int k = w->list[i + w->top];
        func_00325450(k, w->cur < w->n ? w->list[w->cur] == k : 0, 8, y, 0x80);
    }
    func_003255E0(w->cur == i, 8, 0x110, 0x80);
    if (w->top > 0) {
        r[0] = 0x5E;
        r[1] = 0x48;
        r[2] = 0x28;
        r[3] = 0x20;
        uv[0] = 0;
        if (w->top < old) {
            uv[1] = 0x20;
        } else {
            uv[1] = 0;
        }
        uv[2] = 0x28;
        uv[3] = 0x20;
        func_003239C0(8, r, uv, 0x80, 0, 1);
    }
    if (w->n > w->top + 6) {
        r[0] = 0x5E;
        r[1] = 0x127;
        r[2] = 0x28;
        r[3] = 0x20;
        uv[0] = 0;
        if (old < w->top) {
            uv[1] = 0x20;
        } else {
            uv[1] = 0;
        }
        uv[2] = 0x28;
        uv[3] = 0x20;
        func_003239C0(7, r, uv, 0x80, 0, 1);
    }
}

//@ func_00325920 0x325920
u8 func_00325920(void)
{
    return W.sel * 10;
}

//@ func_00325940 0x325940
u8 func_00325940(void)
{
    MsWork *const w = &W;

    if (W.n == W.cur) {
        return 0x38;
    }
    return w->list[w->cur];
}

/* step the selection back (phase 3: floor group, phase 4: list cursor), wrapping */
//@ func_00325980 0x325980
void func_00325980(void)
{
    MsWork *const w = &W;

    if (W.phase != 5) {
        u8 p = w->phase;
        w->f14C = 1;
        w->prev = p;
        if (p == 3) {
            int m = D_004E0FF0[0];
            m -= m % 10;
            m = m > 0x32 ? 0x32 : m;
            w->old = w->sel;
            w->sel = (w->sel + m / 10) % (m / 10 + 1);
            w->timer = 0xF;
        } else if (p == 4) {
            int k = w->n + 1;
            w->old = w->cur;
            w->cur = (w->cur + k - 1) % k;
            w->timer = 0xF;
        }
    }
}

/* step the selection forward */
//@ func_00325A70 0x325a70
void func_00325A70(void)
{
    MsWork *const w = &W;

    if (W.phase != 5) {
        u8 p = w->phase;
        w->f14C = 2;
        w->prev = p;
        if (p == 3) {
            int m = D_004E0FF0[0];
            m = m > 0x32 ? 0x32 : m;
            w->old = w->sel;
            w->sel = (w->sel + 1) % (m / 10 + 1);
            w->timer = 0xF;
        } else if (p == 4) {
            int k = w->n + 1;
            w->old = w->cur;
            w->cur = (w->cur + 1) % k;
            w->timer = 0xF;
        }
    }
}

/* the scratchpad LCG (PartsSugo6.c ps_rand, MotionManager.c rand_sp) and a roll below n */
static inline u32 ms_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}
static inline u32 ms_roll(u32 n)
{
    if (n != 0) {
        return ms_rand() % n;
    }
    return 0;
}

/* shuffle t[0..n-1] with 100 random swaps (static: func_00325E50 keeps a1 / t-registers
   across the call) */
//@ func_00325B50 0x325b50
static void func_00325B50(int *t, int n)
{
    int i;

    for (i = 0; i < 100; i++) {
        int a = ms_roll(n);
        int b = ms_roll(n);
        int v = t[a];
        t[a] = t[b];
        t[b] = v;
    }
}

/* 0 when one of stage st's two excluded stages is in list[0..n-1] */
//@ func_00325C20 0x325c20
static int func_00325C20(int st, int n, int *list)
{
    MsSt *s = MST(st);
    int k;
    int j;

    for (k = 0; k < 2; k++) {
        if (s->f1C[k] != 0xFF) {
            for (j = 0; j < n; j++) {
                if (s->f1C[k] == list[j]) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* 1 when stage st can be offered now */
//@ func_00325CB0 0x325cb0
static int func_00325CB0(int st)
{
    MsSt *s = MST(st);
    int k;
    int lv;

    if (s->f1B == 0xFF) {
        return 0;
    }
    for (k = 0; k < 2; k++) {
        int b = s->f14[k];
        if (b != 0xFF) {
            if (!(MGS->bits[b >> 3] & (u8)(1 << (b % 8)))) {
                return 0;
            }
        }
    }
    lv = D_004E2FA8[0] + 1;
    if (s->f16 != 0xFF && lv != s->f16) {
        return 0;
    }
    if (s->f17 != 0xFF && lv < s->f17) {
        return 0;
    }
    if (s->f18 != 0xFF && s->f18 < lv) {
        return 0;
    }
    for (k = 0; k < 2; k++) {
        if (s->f19[k] != 0xFF && s->f19[k] == D_004E2DF0[0]) {
            return 0;
        }
    }
    if (s->f1E != 0xFF && MGS->f2548[s->f1E][3] < 2) {
        return 0;
    }
    return 1;
}

/* builds the stage list: every stage that can be offered (func_00325CB0) and does not clash
   with another candidate (func_00325C20), group 0 then group 1 shuffled; when fewer than 4,
   four slots get group 2 (30%) or 3 and are filled from those groups, shuffled; at most 4 */
//@ func_00325E50 0x325e50
void func_00325E50(void)
{
    MsWork *const w = &W;
    int cand[0x38];
    int grp[0x38];
    int g4[4];
    int cnt;
    int i;
    int n;
    int g;
    int m;
    int ct;

    /* one counter i for every loop; `i = m = 0` / `i = ct = 0` (chained) keep the original's
       unfolded `&cand[i]` / `&g4[i]` set-up from the zero register */
    cnt = 0;
    for (i = 0; i < 0x38; i++) {
        if (func_00325CB0(i)) {
            cand[cnt] = i;
            cnt++;
        }
    }
    for (i = 0; i < cnt; i++) {
        if (!func_00325C20(cand[i], cnt, cand)) {
            cand[i] = 0x38;
        }
    }
    n = 0;
    for (g = 0; g < 2; g++) {
        for (i = m = 0; i < cnt; i++) {
            int v = cand[i];
            if (v != 0x38 && g == MST(v)->f1B) {
                grp[m] = v;
                m++;
            }
        }
        func_00325B50(grp, m);
        for (i = 0; i < m; i++) {
            w->list[n] = grp[i];
            n++;
        }
    }
    if (n < 4) {
        for (i = 0; i < 4; i++) {
            if (i < n) {
                g4[i] = 0;
            } else {
                g4[i] = ms_rand() % 100 < 30 ? 2 : 3;
            }
        }
        for (g = 2; g < 4; g++) {
            for (i = m = 0; i < cnt; i++) {
                int v = cand[i];
                if (v != 0x38 && g == MST(v)->f1B) {
                    grp[m] = v;
                    m++;
                }
            }
            func_00325B50(grp, m);
            for (i = ct = 0; i < 4; i++) {
                if (g4[i] == g) {
                    w->list[n] = grp[ct];
                    ct++;
                    n++;
                    if (ct >= m) {
                        for (; i < 4; i++) {
                            g4[i] = 3;
                        }
                        break;
                    }
                }
            }
        }
    }
    n = n > 4 ? 4 : n;
    w->n = n;
}

/* func_00326250: asm */

//@ func_00326E20 0x326e20
u8 func_00326E20(void)
{
    return W.phase;
}

//@ func_00326E30 0x326e30
void func_00326E30(void)
{
    MsWork *const w = &W;

    if (W.buf == NULL) {
        if (W.mode == 1) {
            w->buf = func_001026A0(1, 0x34, NULL, 0, 0, 0, "SceneMugenSel.c", 0x48F);
        } else {
            w->buf = func_001026A0(1, 0x33, NULL, 0, 0, 0, "SceneMugenSel.c", 0x492);
        }
        func_00102930(0);
        w->f0 = 0;
    }
}

//@ func_00326EE0 0x326ee0
void func_00326EE0(void)
{
    MsWork *const w = &W;

    if (W.f0 != 0) {
        if (W.mode == 1) {
            func_00326250(1);
        } else {
            func_00326250(0);
        }
        return;
    }
    func_00102930(1);
    func_001013D0(0);
    w->timer = 0x1E;
    w->phase = 0;
    w->f14C = 3;
    w->prev = 0;
    w->sel = 0;
    w->cur = 0;
    w->old = 0;
    w->top = 0;
    if (W.mode == 1) {
        func_00326250(1);
    } else {
        func_00326250(0);
    }
    func_0030C100();
    w->f0 = 1;
}

//@ func_00326FC0 0x326fc0
void func_00326FC0(void)
{
    MsWork *const w = &W;

    if (W.buf != NULL) {
        func_00102930(1);
        func_00102E90(w->buf);
        w->buf = NULL;
        w->f0 = 0;
    }
}

//@ func_00327010 0x327010
void func_00327010(void)
{
    MsWork *const w = &W;

    if (W.timer > 0) {
        w->timer--;
        if (w->timer == 0) {
            if (w->phase == 2) {
                func_00326250(3);
            } else if (w->phase == 6) {
                func_00326250(8);
            } else if (w->phase == 7) {
                func_00326250(8);
            } else if (w->phase == 1) {
                func_00326250(4);
            }
        }
    }
}

//@ func_003270C0 0x3270c0
void func_003270C0(void)
{
    MsWork *const w = &W;

    if (W.mode == 1) {
        func_00323B20();
    } else {
        func_00323AD0();
    }
    if (w->phase == 3) {
        func_003253A0();
        func_00323DE0();
    }
    if (w->phase == 4) {
        func_003256E0();
        func_003246D0();
    }
    if (w->phase == 5) {
        func_00324E20();
    }
    func_00323B70();
}
