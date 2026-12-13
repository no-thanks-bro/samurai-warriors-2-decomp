/* tu_00310490: staging file (batch 212), written from scratch. The file map's rows
   tu_00310490 (0x310490-0x312030, 15 functions, the ten jump tables 0x398410-0x3985EC),
   tu_00312030 (0x312030-0x3126C0), tu_003126C0 (0x3126C0-0x312BE0, .sdata D_0039C294) and
   tu_00312BE0 (0x312BE0-0x313FD0): 27 functions, written as the front of the source file whose
   unit is tu_00313FD0 (0x313FD0-0x31D9C0; docs/notes/batch202.md "Unit boundary -
   staging/tu_00313FD0.c", docs/notes/batch212.md "Unit boundary").

   tu_00310490: a character's / an officer's ten values by index (0..7 the eight stats with
   their item bonuses, 8 the experience, 9 the level; as words, as floats scaled to the bars'
   maximum, as "reached the limit" tests against the .rodata rows at D_00378680 + 0x340 /
   + 0xD40), the player's item list (func_00311E40) and the two shop lists (func_00311EE0 /
   0x311F70) - StatePreBattle.c, StatePostBattle.c, StateShop.c, ScenePreBattle.c,
   tu_002C2160.c, tu_002ED2E0.c, tu_002F9D10.c and tu_00313FD0.c call them.
   tu_00312030 / tu_003126C0 / tu_00312BE0: GS packet functions of the result pages (a frame of
   0x1C-byte parts, the pack-image sprite with a colour, the quad's XYZ / UV / RGBAQ words - the
   twins of im_manager.c's func_00223760 / im_uv -, a texture sprite like cmnparts.c's
   func_001B0E20). All 27 functions are C.

   Data from C: the ten jump tables (.rodata 0x398410-0x3985EC, every one of a function of this
   file) and func_003126C0's initialiser template (.sdata 0x39C294-0x39C298, 80 80 80 00 - no
   extern form gives its `lh` + `lbu` copy). Everything else is extern. */

#include "common.h"
#include "types.h"          /* GcItem, D_004DEAB0, D_00378680, TexInfo, func_001072C0,
                               func_00105980, func_00105A20, func_00104F90, func_00105730,
                               func_00105890 */
#include "macros.h"         /* SPR, SCE_GS_SET_RGBAQ / UV / XYZ */
#include "vu0.h"            /* vu0FTOI4Vector */
#include "cmnparts.h"       /* CpBuf, CP_IMG */

/* ---- types ---- */

/* eight stats (tu_001A1EB0.c's T1ASt) */
typedef struct {
    u32 v[8];
} T310St; /* 0x20 */

/* a character as tu_001A1EB0.c's T1AChr sees it: D_004DEAB0 + 4 + 0xEC * c (types.h's
   GameChara starts 4 bytes earlier: its f04 / f08[7] / f24 / f28 / r[8] / fC4 are st / exp / lv
   / r / sel here) */
typedef struct {
    T310St st;          /* 0x00 */
    int exp;            /* 0x20 experience */
    u8 lv;              /* 0x24 level - 1 */
    u8 pad25[3];
    GcItem r[8];        /* 0x28 items */
    u8 sel;             /* 0xC0 the selected item */
    u8 padC1[0xEC - 0xC1];
} T310Chr; /* 0xEC */

/* an officer (tu_001A1EB0.c's T1AOff; 0x36 of them after the characters) */
typedef struct {
    T310St st;          /* 0x00 */
    int exp;            /* 0x20 */
    u8 lv;              /* 0x24 */
    u8 pad25[0x2C - 0x25];
} T310Off; /* 0x2C */

/* the game state through a cast view (tu_001A1EB0.c's T1AGs): the record offsets stay in the
   loads' displacement */
typedef struct {
    u8 pad0[4];
    T310Chr chr[0x1A];          /* 0x0004 */
    T310Off off[0x36];          /* 0x17FC */
    u8 pad2144[0x2E0A - 0x2144];
    u8 l2E0A[8];                /* 0x2E0A item list (types.h GameState.l2E0A) */
    u8 l2E12[3];                /* 0x2E12 list; bits 6 / 7 = StateShop's marks */
} T310Gs;
#define T310_GS ((T310Gs *)&D_004DEAB0)

/* rows of 8 limits in D_00378680 (by character / officer, 32 bytes) at +0x340 and +0xD40
   (tu_002C2160.c's T2C2Tbl340 / T2C2TblD40) */
typedef struct {
    u32 v[8];
} T310Row;
typedef struct {
    u8 pad0[0x340];
    T310Row r[1];   /* 0x340 */
} T310Tbl340;
typedef struct {
    u8 pad0[0xD40];
    T310Row r[1];   /* 0xD40 */
} T310TblD40;

/* the ten values of a character / an officer: level, experience, the eight stats */
typedef struct {
    int lv;         /* 0x00 level */
    int exp;        /* 0x04 */
    u32 st[8];      /* 0x08 */
} T310Val; /* 0x28 */

/* a player's item list (StatePreBattle.c SpbPl, StatePostBattle.c SpoPl, StateShop.c ShopPl) */
typedef struct {
    GcItem r[8];    /* 0x00 */
    u8 n;           /* 0x98 items in use */
    u8 sel;         /* 0x99 */
} T310Pl;

/* a colour: (r, g, b) copied as one 3-byte struct (`lh` + `lbu` from the .sdata template
   D_0039C294 that MWCC makes of the initialiser), then the alpha (func_003126C0) */
typedef struct {
    u8 r, g, b;
} T310Rgb;
typedef struct {
    T310Rgb c;
    u8 a;
} T310Col;

/* a frame part of the result pages (tu_002C2160.c's D_0036D030 / D_0036D04C, 0x1C bytes): a
   rectangle in the colour (r, g, b) with an alpha gradient a0 -> a1, k = its direction */
typedef struct {
    int x, y, w, h;     /* 0x00 */
    int k;              /* 0x10 0 / 1: left to right / right to left, 2 / 3: top to bottom /
                           bottom to top */
    u8 r, g, b;         /* 0x14 */
    u8 a0;              /* 0x17 */
    u8 a1;              /* 0x18 */
    u8 pad19[3];
} T310Part; /* 0x1C */

/* a line end for func_00313BB0: position and colour (tu_002F9D10.c's T2F9Vtx) */
typedef struct {
    int x, y, z;
    u8 c[4];
} T310Vtx;

/* GS 12.4 coordinates (im_manager.c's ImIVec) */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T310IVec;

/* ---- data (all extern) ---- */

extern int D_0039C3C8;      /* .sbss: 1 = the texture goes to VRAM 0x1320 instead of 0x1D00
                               (cmnparts.c) */

/* ---- functions of other units ---- */

int func_001A5660(int ch);          /* tu_001A1EB0.c: the eight stats of a character */
int func_001A5740(int ch);
int func_001A5820(int ch);
int func_001A5900(int ch);
int func_001A59E0(int ch);
int func_001A5AC0(int ch);
int func_001A5BA0(int ch);
int func_001A5C80(int ch);
int func_001A5D60(int i);           /* tu_001A1EB0.c: the eight stats of an officer */
int func_001A5DD0(int i);
int func_001A5E40(int i);
int func_001A5EB0(int i);
int func_001A5F20(int i);
int func_001A5F90(int i);
int func_001A6000(int i);
int func_001A6070(int i);
void func_001056F0(u64 *p);         /* (ScenePreBattle.c, tu_00313FD0.c) */
void func_001057D0(void *h, int k);  /* (PartsSugo6.c, im_manager.c, tu_00313FD0.c) */

/* ---- this file, defined later ---- */

/* func_00312720's only caller is func_003126C0 above it: static matches too (batch 212);
   func_00312030 (only func_00312670) must stay global - static gives func_00312670 84.2% */
void func_00312720(CpBuf *b, int i, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, u8 *col, int c);

/* ---- functions ---- */

/* the ten values of character ch into p (level, experience, the eight stats) */
//@ func_00310490 0x310490
void func_00310490(int ch, T310Val *p)
{
    p->lv = T310_GS->chr[ch].lv + 1;
    p->exp = T310_GS->chr[ch].exp;
    p->st[0] = T310_GS->chr[ch].st.v[0];
    p->st[1] = T310_GS->chr[ch].st.v[1];
    p->st[2] = T310_GS->chr[ch].st.v[2];
    p->st[3] = T310_GS->chr[ch].st.v[3];
    p->st[4] = T310_GS->chr[ch].st.v[4];
    p->st[5] = T310_GS->chr[ch].st.v[5];
    p->st[6] = T310_GS->chr[ch].st.v[6];
    p->st[7] = T310_GS->chr[ch].st.v[7];
}

/* value i of character ch: 0..7 the stats with their bonuses (tu_001A1EB0.c), 8 the
   experience, 9 the level */
//@ func_00310510 0x310510
int func_00310510(u8 ch, u8 i)
{
    switch (i) {
    case 9:
        return T310_GS->chr[ch].lv + 1;
    case 8:
        return T310_GS->chr[ch].exp;
    case 0:
        return func_001A5660(ch);
    case 1:
        return func_001A5740(ch);
    case 2:
        return func_001A5820(ch);
    case 3:
        return func_001A5900(ch);
    case 4:
        return func_001A59E0(ch);
    case 5:
        return func_001A5AC0(ch);
    case 6:
        return func_001A5BA0(ch);
    case 7:
        return func_001A5C80(ch);
    }
    return 0;
}

/* the same without the bonuses: the stored stats */
//@ func_00310630 0x310630
int func_00310630(u8 ch, u8 i)
{
    switch (i) {
    case 9:
        return T310_GS->chr[ch].lv + 1;
    case 8:
        return T310_GS->chr[ch].exp;
    case 0:
        return T310_GS->chr[ch].st.v[0];
    case 1:
        return T310_GS->chr[ch].st.v[1];
    case 2:
        return T310_GS->chr[ch].st.v[2];
    case 3:
        return T310_GS->chr[ch].st.v[3];
    case 4:
        return T310_GS->chr[ch].st.v[4];
    case 5:
        return T310_GS->chr[ch].st.v[5];
    case 6:
        return T310_GS->chr[ch].st.v[6];
    case 7:
        return T310_GS->chr[ch].st.v[7];
    }
    return 0;
}

/* the ten values of officer id into p */
//@ func_00310830 0x310830
void func_00310830(int id, T310Val *p)
{
    p->lv = T310_GS->off[id].lv + 1;
    p->exp = T310_GS->off[id].exp;
    p->st[0] = T310_GS->off[id].st.v[0];
    p->st[1] = T310_GS->off[id].st.v[1];
    p->st[2] = T310_GS->off[id].st.v[2];
    p->st[3] = T310_GS->off[id].st.v[3];
    p->st[4] = T310_GS->off[id].st.v[4];
    p->st[5] = T310_GS->off[id].st.v[5];
    p->st[6] = T310_GS->off[id].st.v[6];
    p->st[7] = T310_GS->off[id].st.v[7];
}

/* value j of officer id with the bonuses (tu_001A1EB0.c). `int id` with `(u8)id` at each use
   gives the original's `andi` per case and keeps tu_00313FD0.c's prototype; `u8 id` matches too */
//@ func_003108B0 0x3108B0
int func_003108B0(int id, int j)
{
    switch (j) {
    case 9:
        return T310_GS->off[(u8)id].lv + 1;
    case 8:
        return T310_GS->off[(u8)id].exp;
    case 0:
        return func_001A5D60((u8)id);
    case 1:
        return func_001A5DD0((u8)id);
    case 2:
        return func_001A5E40((u8)id);
    case 3:
        return func_001A5EB0((u8)id);
    case 4:
        return func_001A5F20((u8)id);
    case 5:
        return func_001A5F90((u8)id);
    case 6:
        return func_001A6000((u8)id);
    case 7:
        return func_001A6070((u8)id);
    }
    return 0;
}

/* value j of officer id, the stored stats (int id, `(u8)id` at each use: the callers'
   prototype, tu_002C2160.c / tu_002ED2E0.c / tu_00313FD0.c) */
//@ func_003109D0 0x3109D0
int func_003109D0(int id, int j)
{
    switch (j) {
    case 9:
        return T310_GS->off[(u8)id].lv + 1;
    case 8:
        return T310_GS->off[(u8)id].exp;
    case 0:
        return T310_GS->off[(u8)id].st.v[0];
    case 1:
        return T310_GS->off[(u8)id].st.v[1];
    case 2:
        return T310_GS->off[(u8)id].st.v[2];
    case 3:
        return T310_GS->off[(u8)id].st.v[3];
    case 4:
        return T310_GS->off[(u8)id].st.v[4];
    case 5:
        return T310_GS->off[(u8)id].st.v[5];
    case 6:
        return T310_GS->off[(u8)id].st.v[6];
    case 7:
        return T310_GS->off[(u8)id].st.v[7];
    }
    return 0;
}

/* value i of character ch as a bar fraction (the stats over 430 / 350 / 300, the experience
   over 99999; -1 = no such value) */
//@ func_00310BC0 0x310BC0
f32 func_00310BC0(int ch, int i)
{
    switch (i) {
    case 8:
        return (f32)(u32)T310_GS->chr[ch].exp / 99999.0f;
    case 0:
        return (f32)(u32)func_001A5660(ch) / 430.0f;
    case 1:
        return (f32)(u32)func_001A5740(ch) / 430.0f;
    case 2:
        return (f32)(u32)func_001A5820(ch) / 350.0f;
    case 3:
        return (f32)(u32)func_001A5900(ch) / 300.0f;
    case 4:
        return (f32)(u32)func_001A59E0(ch) / 300.0f;
    case 5:
        return (f32)(u32)func_001A5AC0(ch) / 300.0f;
    case 6:
        return (f32)(u32)func_001A5BA0(ch) / 300.0f;
    case 7:
        return (f32)(u32)func_001A5C80(ch) / 300.0f;
    }
    return -1.0f;
}

/* value i of character ch as a bar fraction of the stored stats (over 320 / 200, the experience
   over 99999; -1 = no such value; tu_002F9D10.c) */
//@ func_00310F40 0x310F40
f32 func_00310F40(int ch, int i)
{
    switch (i) {
    case 8:
        return (f32)(u32)T310_GS->chr[ch].exp / 99999.0f;
    case 0:
        return (f32)T310_GS->chr[ch].st.v[0] / 320.0f;
    case 1:
        return (f32)T310_GS->chr[ch].st.v[1] / 320.0f;
    case 2:
        return (f32)T310_GS->chr[ch].st.v[2] / 200.0f;
    case 3:
        return (f32)T310_GS->chr[ch].st.v[3] / 200.0f;
    case 4:
        return (f32)T310_GS->chr[ch].st.v[4] / 200.0f;
    case 5:
        return (f32)T310_GS->chr[ch].st.v[5] / 200.0f;
    case 6:
        return (f32)T310_GS->chr[ch].st.v[6] / 200.0f;
    case 7:
        return (f32)T310_GS->chr[ch].st.v[7] / 200.0f;
    }
    return -1.0f;
}

/* the same for officer id */
//@ func_00311390 0x311390
f32 func_00311390(int id, int j)
{
    switch (j) {
    case 8:
        return (f32)(u32)T310_GS->off[id].exp / 99999.0f;
    case 0:
        return (f32)(u32)func_001A5D60(id) / 430.0f;
    case 1:
        return (f32)(u32)func_001A5DD0(id) / 430.0f;
    case 2:
        return (f32)(u32)func_001A5E40(id) / 350.0f;
    case 3:
        return (f32)(u32)func_001A5EB0(id) / 300.0f;
    case 4:
        return (f32)(u32)func_001A5F20(id) / 300.0f;
    case 5:
        return (f32)(u32)func_001A5F90(id) / 300.0f;
    case 6:
        return (f32)(u32)func_001A6000(id) / 300.0f;
    case 7:
        return (f32)(u32)func_001A6070(id) / 300.0f;
    }
    return -1.0f;
}

/* the same for officer id (stat 2 over 250; tu_002ED2E0.c, tu_00313FD0.c) */
//@ func_00311710 0x311710
f32 func_00311710(int id, int j)
{
    switch (j) {
    case 8:
        return (f32)(u32)T310_GS->off[id].exp / 99999.0f;
    case 0:
        return (f32)T310_GS->off[id].st.v[0] / 320.0f;
    case 1:
        return (f32)T310_GS->off[id].st.v[1] / 320.0f;
    case 2:
        return (f32)T310_GS->off[id].st.v[2] / 250.0f;
    case 3:
        return (f32)T310_GS->off[id].st.v[3] / 200.0f;
    case 4:
        return (f32)T310_GS->off[id].st.v[4] / 200.0f;
    case 5:
        return (f32)T310_GS->off[id].st.v[5] / 200.0f;
    case 6:
        return (f32)T310_GS->off[id].st.v[6] / 200.0f;
    case 7:
        return (f32)T310_GS->off[id].st.v[7] / 200.0f;
    }
    return -1.0f;
}

/* value i of character ch reached its limit (the row at D_00378680 + 0x340; 8 / 9: fixed;
   tu_002C2160.c's func_002C4BC0 is the same test on a value it is given). The compares are
   unsigned (`sltu`): `(u32)` of the int result (or a u32 return type: same code) */
//@ func_00311B60 0x311B60
int func_00311B60(int ch, int i)
{
    u32 *t = ((T310Tbl340 *)D_00378680)->r[ch].v;
    switch (i) {
    case 8:
        return (u32)func_00310630(ch, i) >= 99999;
    case 9:
        return (u32)func_00310630(ch, i) >= 50;
    case 0:
        return (u32)func_00310630(ch, i) >= t[0];
    case 1:
        return (u32)func_00310630(ch, i) >= t[1];
    case 2:
        return (u32)func_00310630(ch, i) >= t[2];
    case 3:
        return (u32)func_00310630(ch, i) >= t[3];
    case 4:
        return (u32)func_00310630(ch, i) >= t[4];
    case 5:
        return (u32)func_00310630(ch, i) >= t[5];
    case 6:
        return (u32)func_00310630(ch, i) >= t[6];
    case 7:
        return (u32)func_00310630(ch, i) >= t[7];
    }
    return 0;
}

/* the same for officer id (the row at D_00378680 + 0xD40; level limit 20); both arguments are
   masked at the call although func_003109D0 does not mask j itself: `(u8)id, (u8)j` */
//@ func_00311CD0 0x311CD0
int func_00311CD0(int id, int j)
{
    u32 *t = ((T310TblD40 *)D_00378680)->r[id].v;
    switch (j) {
    case 8:
        return (u32)func_003109D0((u8)id, (u8)j) >= 99999;
    case 9:
        return (u32)func_003109D0((u8)id, (u8)j) >= 20;
    case 0:
        return (u32)func_003109D0((u8)id, (u8)j) >= t[0];
    case 1:
        return (u32)func_003109D0((u8)id, (u8)j) >= t[1];
    case 2:
        return (u32)func_003109D0((u8)id, (u8)j) >= t[2];
    case 3:
        return (u32)func_003109D0((u8)id, (u8)j) >= t[3];
    case 4:
        return (u32)func_003109D0((u8)id, (u8)j) >= t[4];
    case 5:
        return (u32)func_003109D0((u8)id, (u8)j) >= t[5];
    case 6:
        return (u32)func_003109D0((u8)id, (u8)j) >= t[6];
    case 7:
        return (u32)func_003109D0((u8)id, (u8)j) >= t[7];
    }
    return 0;
}

/* player list p: a copy of character ch's eight items, the number in use and the selected one */
//@ func_00311E40 0x311E40
void func_00311E40(T310Pl *p, int ch)
{
    int i;
    p->n = 0;
    for (i = 0; i < 8; i++) {
        p->r[i] = T310_GS->chr[ch].r[i];
        if (p->r[i].id < 0x7F) {
            p->n++;
        }
    }
    p->sel = T310_GS->chr[ch].sel;
}

/* shop list l: the ids of the item list GS + 0x2E0A below 0x36 (0x36 = empty) */
//@ func_00311EE0 0x311EE0
void func_00311EE0(u8 *l)
{
    u8 i;
    u8 v;
    l[0] = 0x36;
    l[1] = 0x36;
    l[2] = 0x36;
    l[3] = 0x36;
    l[4] = 0x36;
    l[5] = 0x36;
    l[6] = 0x36;
    l[7] = 0x36;
    l[8] = 0;
    for (i = 0; i < 8; i++) {
        v = T310_GS->l2E0A[i];
        if (v < 0x36) {
            l[l[8]] = v;
            l[8]++;
        }
    }
}

/* shop list l (v[3], n, f4, f5): the ids of the list GS + 0x2E12 below 0x10 (bits 6 / 7
   masked off), l[4] / l[5] = the entries marked with bit 7 / bit 6 (3 = none) */
//@ func_00311F70 0x311F70
void func_00311F70(u8 *l)
{
    u8 i;
    u8 v;
    l[5] = 3;
    l[4] = 3;
    l[3] = 0;
    l[3] = 0;
    l[0] = 0x10;
    l[1] = 0x10;
    l[2] = 0x10;
    l[3] = 0;
    for (i = 0; i < 3; i++) {
        v = T310_GS->l2E12[i] & ~0xC0;
        if (v < 0x10) {
            l[l[3]] = v;
            l[3]++;
            if (T310_GS->l2E12[i] & 0x80) {
                l[4] = i;
            } else if (T310_GS->l2E12[i] & 0x40) {
                l[5] = i;
            }
        }
    }
}

/* GS XYZ of screen point (x, y) at depth 0xFFFE (y scaled 640/480 * 448/512 and divided by the SPR
   0x154 word), and the RGBAQ word of a frame part with alpha member a */
#define T310_XYZ(x, y) SCE_GS_SET_XYZ(((x) << 4) + 0x7000, \
    ((((y) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000), 0xFFFE)
#define T310_RGBA(p, a) SCE_GS_SET_RGBAQ((p)->r, (p)->g, (p)->b, (p)->a, 0x3F800000)

/* frame part p into packet q: the four corners' XYZ, then their RGBAQ by the gradient's
   direction (a switch: MWCC tests 3, 2, 1, 0 and lays the cases out in source order) */
//@ func_00312030 0x312030
void func_00312030(u64 *q, T310Part *p)
{
    q[4] = T310_XYZ(p->x, p->y);
    q[6] = T310_XYZ(p->x + p->w, p->y);
    q[8] = T310_XYZ(p->x, p->y + p->h);
    q[10] = T310_XYZ(p->x + p->w, p->y + p->h);
    switch (p->k) {
    case 0:
        q[3] = T310_RGBA(p, a0);
        q[5] = T310_RGBA(p, a1);
        q[7] = T310_RGBA(p, a0);
        q[9] = T310_RGBA(p, a1);
        break;
    case 1:
        q[3] = T310_RGBA(p, a1);
        q[5] = T310_RGBA(p, a0);
        q[7] = T310_RGBA(p, a1);
        q[9] = T310_RGBA(p, a0);
        break;
    case 2:
        q[3] = T310_RGBA(p, a0);
        q[5] = T310_RGBA(p, a0);
        q[7] = T310_RGBA(p, a1);
        q[9] = T310_RGBA(p, a1);
        break;
    case 3:
        q[3] = T310_RGBA(p, a1);
        q[5] = T310_RGBA(p, a1);
        q[7] = T310_RGBA(p, a0);
        q[9] = T310_RGBA(p, a0);
        break;
    }
}

/* frame part p drawn in its own full-screen packet */
//@ func_00312670 0x312670
void func_00312670(void *p)
{
    u64 *q = func_00105730();
    func_001056F0(q);
    func_00312030(q, p);
    func_00105890(q);
}

/* pack image i of b as a sprite in the grey 0x808080 with alpha a (cmnparts.c's
   func_001B1300 with the colour from its .sdata template) */
//@ func_003126C0 0x3126C0
void func_003126C0(CpBuf *b, int i, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, u8 a, int c)
{
    T310Col col = {{0x80, 0x80, 0x80}, a};
    func_00312720(b, i, x, y, z, w, h, u, v, uw, vh, (u8 *)&col, c);
}

/* pack image i of b as a sprite (cmnparts.c's func_001B0E20 for a pack image: texel rectangle
   (u, v)-(u + uw, v + vh), -1 = the image size - 1; size w x h, -1 = the image size; colour col;
   c != 0: (x, y) is the centre), the texture to VRAM 0x1320 or 0x1D00 by D_0039C3C8 */
//@ func_00312720 0x312720
void func_00312720(CpBuf *b, int i, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, u8 *col, int c)
{
        void *img = CP_IMG(b, i);
        TexInfo *t = func_001072C0(img);
        u64 *p;
        u64 tex;
        if (D_0039C3C8 == 1) {
            tex = func_00104FF0(img, 0x1320, 0x3FFC);
        } else {
            tex = func_00104FF0(img, 0x1D00, 0x3FFC);
        }
        p = func_00105980(tex, 0);
    p[4] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], col[3], 0x3F800000);
    if (uw == -1) {
        uw = t->w - 1;
    }
    if (vh == -1) {
        vh = t->h - 1;
    }
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[7] = SCE_GS_SET_UV(((uw + u) << 4) | 8, ((vh + v) << 4) | 8);
    if (w == -1) {
        w = t->w;
    }
    if (h == -1) {
        h = t->h;
    }
    if (c != 0) {
        int y0 = y - h / 2;
        int x0 = x - w / 2;
        p[6] = SCE_GS_SET_XYZ((x0 << 4) + 0x7000,
                              ((y0 * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((w + x0) << 4) + 0x7000,
                              (((h + y0) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
    } else {
        p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000,
                              ((y * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000,
                              (((h + y) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
    }
    func_00105AE0(p);
}

/* GS XYZ of screen point (x, y) at depth 0xFFFE - z (im_manager.c's im_xyz) */
static inline u64 t310_xyz(QVec *v, T310IVec *iv, f32 x, f32 y, int z)
{
    v->x = x;
    v->y = y;
    v->z = 0.0f;
    v->w = 0.0f;
    vu0FTOI4Vector(iv, v);
    return SCE_GS_SET_XYZ(iv->x + 0x7000, (iv->y * 640 / 480 * 448 / 512 - 0xE00) / SPR(int, 0x154) + 0x8000, 0xFFFE - z);
}

/* GS UV word of texel (s, t) (im_manager.c's im_uv) */
static inline u64 t310_uv(QVec *v, T310IVec *iv, f32 s, f32 t)
{
    v->x = s;
    v->y = t;
    v->z = 0.0f;
    v->w = 0.0f;
    vu0FTOI4Vector(iv, v);
    return SCE_GS_SET_UV(iv->x, iv->y);
}

/* the four XYZ words of a quad (im_manager.c's func_00223760) */
//@ func_00312BE0 0x312BE0
void func_00312BE0(u64 *p, int z, f32 x0, f32 y0, f32 x1, f32 y1)
{
    T310IVec iv;
    QVec v;
    p[6] = t310_xyz(&v, &iv, x0, y0, z);
    p[9] = t310_xyz(&v, &iv, x1, y0, z);
    p[12] = t310_xyz(&v, &iv, x0, y1, z);
    p[15] = t310_xyz(&v, &iv, x1, y1, z);
}

/* the four UV words of a quad */
//@ func_00312F30 0x312F30
void func_00312F30(u64 *p, f32 u0, f32 v0, f32 u1, f32 v1)
{
    T310IVec iv;
    QVec v;
    p[5] = t310_uv(&v, &iv, u0, v0);
    p[8] = t310_uv(&v, &iv, u1, v0);
    p[11] = t310_uv(&v, &iv, u0, v1);
    p[14] = t310_uv(&v, &iv, u1, v1);
}

/* the four RGBAQ words of a quad: (r, g, b) with alpha a0 at the top, a1 at the bottom */
//@ func_00313010 0x313010
void func_00313010(u64 *p, u8 r, u8 g, u8 b, u8 a0, u8 a1)
{
    p[4] = SCE_GS_SET_RGBAQ(r, g, b, a0, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(r, g, b, a0, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(r, g, b, a1, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(r, g, b, a1, 0x3F800000);
}

/* texture tim as a sprite at x, y, size w x h (-1 = the texture's), depth z, alpha a
   (cmnparts.c's func_001B0E20 with the whole texture) */
//@ func_00313070 0x313070
void func_00313070(void *tim, int x, int y, int z, int w, int h, int k, u8 a)
{
    u64 *p;
    TexInfo *t;
    p = func_00105980(func_00104F90(tim, 0x1320, 0x3FFC, k), 0);
    t = func_001072C0(tim);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(((t->w - 1) << 4) | 8, ((t->h - 1) << 4) | 8);
    if (w == -1) {
        w = t->w;
    }
    if (h == -1) {
        h = t->h;
    }
    p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000,
                          ((y * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                          0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000,
                          (((h + y) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                          0xFFFE - z);
    func_00105A20(p, k);
}

/* pack image k of pk: its texture into *p, its header returned */
//@ func_003132F0 0x3132F0
TexInfo *func_003132F0(u64 *p, CpBuf *pk, u8 k, int d)
{
    void *img = CP_IMG(pk, k);
    *p = func_00104F90(img, 0x1320, 0x3FFC, d);
    return func_001072C0(img);
}

/* texture t (already loaded as pk) as a sprite at x, y, size w x h (-1 = the texture's),
   depth z, alpha a; c != 0: (x, y) is the centre */
//@ func_00313350 0x313350
void func_00313350(TexInfo *t, u64 pk, int x, int y, int z, int w, int h, int a, int b, int c)
{
    u64 *p = func_00105980(pk, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(((t->w - 1) << 4) | 8, ((t->h - 1) << 4) | 8);
    if (w == -1) {
        w = t->w;
    }
    if (h == -1) {
        h = t->h;
    }
    if (c != 0) {
        p[6] = SCE_GS_SET_XYZ(((x - w / 2) << 4) + 0x7000,
                              (((y - h / 2) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((w + x - w / 2) << 4) + 0x7000,
                              (((h + y - h / 2) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
    } else {
        p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000,
                              ((y * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000,
                              (((h + y) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
    }
    func_00105A20(p, b);
}

/* texture t (already loaded as pk) as a sprite of the texel rectangle (u, v)-(u + uw, v + vh)
   (-1 = the texture size - 1) at x, y, size w x h (-1 = the texture's), depth z, alpha a; c != 0:
   (x, y) is the centre; d == 1: submitted with func_00105AE0 instead of func_00105A20(p, b)
   (tu_002C2160.c, tu_0034D1E0) */
//@ func_00313740 0x313740
void func_00313740(TexInfo *t, u64 pk, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, int a, int b, int c, int d)
{
    u64 *p = func_00105980(pk, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    if (uw == -1) {
        uw = t->w - 1;
    }
    if (vh == -1) {
        vh = t->h - 1;
    }
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[7] = SCE_GS_SET_UV(((uw + u) << 4) | 8, ((vh + v) << 4) | 8);
    if (w == -1) {
        w = t->w;
    }
    if (h == -1) {
        h = t->h;
    }
    if (c != 0) {
        p[6] = SCE_GS_SET_XYZ(((x - w / 2) << 4) + 0x7000,
                              (((y - h / 2) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((w + x - w / 2) << 4) + 0x7000,
                              (((h + y - h / 2) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
    } else {
        p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000,
                              ((y * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000,
                              (((h + y) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                              0xFFFE - z);
    }
    if (d == 1) {
        func_00105AE0(p);
    } else {
        func_00105A20(p, b);
    }
}

/* a line from a to b, w pixels thick, as a full-screen packet: XYZ of the four corners (the
   third one takes b's depth, as the original does) and RGBAQ of each end (tu_002F9D10.c's help
   page) */
//@ func_00313BB0 0x313BB0
void func_00313BB0(T310Vtx *a, T310Vtx *b, int w)
{
    u64 *q = func_00105730();
    func_001056F0(q);
    q[4] = SCE_GS_SET_XYZ((a->x << 4) + 0x7000,
                          ((a->y * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                          0xFFFE - a->z);
    q[6] = SCE_GS_SET_XYZ((b->x << 4) + 0x7000,
                          ((b->y * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                          0xFFFE - b->z);
    q[8] = SCE_GS_SET_XYZ((a->x << 4) + 0x7000,
                          (((a->y + w) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                          0xFFFE - b->z);
    q[10] = SCE_GS_SET_XYZ((b->x << 4) + 0x7000,
                          (((b->y + w) * 640 / 480 * 448 / 512) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000,
                          0xFFFE - b->z);
    q[3] = SCE_GS_SET_RGBAQ(a->c[0], a->c[1], a->c[2], a->c[3], 0x3F800000);
    q[5] = SCE_GS_SET_RGBAQ(b->c[0], b->c[1], b->c[2], b->c[3], 0x3F800000);
    q[7] = SCE_GS_SET_RGBAQ(a->c[0], a->c[1], a->c[2], a->c[3], 0x3F800000);
    q[9] = SCE_GS_SET_RGBAQ(b->c[0], b->c[1], b->c[2], b->c[3], 0x3F800000);
    func_001057D0(q, 0);
}
