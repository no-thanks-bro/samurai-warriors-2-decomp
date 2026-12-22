/* tu_002ED2E0: the file map's row 0x2ED2E0-0x2F3750 (30 functions), written from scratch in
   staging by batch 172, promoted as a C unit in batch 171; boundary: docs/notes/batch172.md,
   "Unit boundary" (both rows stay).

   The shop's screens (StateShop.c's func_002E5BD0 calls one per mode; SceneMugenSel.c and
   tu_0034D1E0 use two of the parts): the frame func_002EED40, the money / mode header
   func_002EEE00, and the lists of items (func_002F1920 / func_002F2240 / func_002F2AC0 /
   func_002F26A0 / func_002F28E0 / func_002F32D0 / func_002F3540) with their rows. Everything
   is drawn from the cmnparts image pack the caller passes (CpBuf *b) and the windows of
   tu_0030D340 (func_0030DBC0 / func_0030E9A0 / func_0030EE30 / func_0030F700):
   - 3-part bars and 9-part frames: func_002EF1D0 fills three sprite packets
     (func_00105980) of an image, func_002EF4D0 makes and sends them; func_002EEA30 /
     func_002EE2A0 the same with nine (the message box of func_002EEBE0);
   - the work block D_005D2E10 (T2EDWork, the unit's whole .bss row): the interpolators
     (func_001B4EF0) of every window part and the "still moving" flag busy.
   As tu_002F9D10 (batch 170), the options screen's file, which has the same parts.

   Status (batch 173): 28 of 30 functions match (all 19 small ones and the large 0x2F01B0,
   0x2F07D0, 0x2F0FC0 (batch 171: the bar limit as `lim = (lim > 9) ? 9 : lim`), 0x2F1470,
   0x2F1920 (batch 171), 0x2F1E40, 0x2F2240, 0x2EF6A0 / 0x2F2AC0 (batch 173)); 29 of 30 since
   batch 287 Part E (0x2ED2E0, study 300 Part A); all 30 since
   batch 303 (0x2EE2A0, study 314 Part D).

   Data: .bss D_005D2E10 (T2EDWork) is the whole .bss row, extern. .data 0x36D870-0x36D950
   (templates of MWCC aggregate initialisers and tables) and the .sdata templates
   0x39C207-0x39C220 are read through their splat labels, still in the asm data.
   .rodata: "%d" D_0038F570 is extern too; the C emits
   func_002ED2E0's jump table jtbl_0038F510 (the row's .rodata range 0x38F510-0x38F570). */

#include "common.h"
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "types.h"          /* func_00104F90 / 0x105980 / 0x105A20 / 0x105C70 / 0x105D10, func_00107040, D_004E3078, D_004E0BF8, D_004E2F70, D_00378680, D_00388EC0, func_0030DBC0 / 0x30E9A0, func_0031DC50, func_0030B610, func_00120820 */
#include "cmnparts.h"       /* CpBuf / CP_IMG, func_001B1890, func_001B2CC0, func_001B0250 */
#include "font.h"           /* func_00146630 / 0x146F10 / 0x1471D0 / 0x1475B0, D_0047C0A4 .. D_0047C0C4 */
#include "tu_002ED2E0.h"    /* checked against its header (batch 171) */

/* ---- types ---- */

/* the interpolator of Bullet.c's func_001B4EF0 (= SceneTitle.h StLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} T2EDLerp;         /* 0x14 */

/* a cursor record (func_0030C1B0; tu_002F9D10's T2F9Cur) */
typedef struct {
    int f0;         /* 0x00 */
    s16 f4;         /* 0x04 */
    s16 f6;         /* 0x06 */
    int f8;         /* 0x08 */
    u8 fC[0xC];     /* 0x0C */
} T2EDCur;          /* 0x18 */

/* the unit's .bss row 0x5D2E10-0x5D3010 as one object */
typedef struct {
    T2EDCur c0;         /* 0x000 D_005D2E10 the blink of func_002F1470's cursor */
    T2EDCur cur[2];     /* 0x018 D_005D2E28 / D_005D2E40 (func_002F1E40) */
    T2EDLerp l48;       /* 0x048 */
    T2EDLerp l5C;       /* 0x05C D_005D2E6C */
    T2EDLerp l70;       /* 0x070 D_005D2E80 the header */
    T2EDLerp l84;       /* 0x084 D_005D2E94 */
    T2EDLerp row[8];    /* 0x098 D_005D2EA8 the list rows */
    T2EDLerp l138;      /* 0x138 D_005D2F48 the list's info line */
    T2EDLerp l14C;      /* 0x14C D_005D2F5C the player icon */
    T2EDLerp l160;      /* 0x160 D_005D2F70 the mode title */
    T2EDLerp l174[5];   /* 0x174 D_005D2F84 (func_002F1470: 4 used) */
    T2EDLerp l1D8;      /* 0x1D8 D_005D2FE8 */
    u8 pad1EC[4];
    int busy;           /* 0x1F0 D_005D3000 1 = an interpolator still moves */
    int f1F4;           /* 0x1F4 D_005D3004 (StateShop.c sets it) */
    u8 pad1F8[8];
} T2EDWork;             /* 0x200 */
extern T2EDWork D_005D2E10;
#define W D_005D2E10

/* an item slot of the shop's grid (StateShop.c's ShopItem) */
typedef struct T2EDItem {
    int id;         /* 0x0 */
    int price;      /* 0x4 */
    u8 f8;          /* 0x8 */
    u8 pad9[3];
    int fC;         /* 0xC == 1: the mark */
} T2EDItem;

/* an entry of the two sale lists (StateShop.c's ShopEnt) */
typedef struct T2EDEnt {
    int price;      /* 0x0 (StateShop.c: u32; the digit loop divides it signed) */
    u8 id;          /* 0x4 */
    u8 pad5[3];
    int f8;         /* 0x8 == 1: the mark */
} T2EDEnt;

/* a player's record list entry (StateShop.c's ShopRec) */
typedef struct T2EDRec {
    int price;      /* 0x00 */
    GcItem rec;     /* 0x04 copy of the chara's record */
    u8 f17;         /* 0x17 */
    int f18;        /* 0x18 */
} T2EDRec;          /* 0x1C */

/* word tables copied element by element (lwc1 / swc1) */
typedef struct {
    int v[9];
} T2EDI9;
typedef struct {
    int v[4];
} T2EDI4;
typedef struct {
    int v[6];
} T2EDI6;
typedef struct {
    int v[2];
} T2EDI2;
typedef struct {
    int v[11];
} T2EDI11;

/* the 0x1C-byte records of D_0036D870 (func_00312670) */
typedef struct {
    u8 b[0x1C];
} T2EDR1C;

/* the shared icon table (12-byte records {u, v, texture - 0x3F53}; ScenePreBattle.c's PbPos) */
typedef struct {
    int f0;
    int f4;
    int f8;
} T2EDIco;

/* D_00378680 (the big .rodata table) seen by the shop: the 0x36 item records at +0x1890
   (StateShop.c's ShopDef: f1 = level) and the 8-byte records at +0x1B98 (byte 5) */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[9];
} T2EDDef;
typedef struct {
    u8 pad[0x1890];
    T2EDDef r[0x36];
} T2EDTblDef;
#define T2ED_DEF ((T2EDTblDef *)D_00378680)
typedef struct {
    u8 b[8];
} T2EDR8;
typedef struct {
    u8 pad[0x1B98];
    T2EDR8 r[1];
} T2EDTblR8;
#define T2ED_R8 ((T2EDTblR8 *)D_00378680)
/* the 2-byte records at +0x1D06 (byte 1 = level; func_002F07D0) */
typedef struct {
    u8 f0;
    u8 f1;
} T2EDR2;
typedef struct {
    u8 pad[0x1D06];
    T2EDR2 r[1];
} T2EDTblR2;
#define T2ED_R2 ((T2EDTblR2 *)D_00378680)

/* ---- data ---- */
extern T2EDR1C D_0036D870[];    /* .data, 2 records (func_002EED40) */
extern int D_0036D8B0[];        /* .data, 9 image ids (func_002EEE00) */
extern int D_0036D8E0[];        /* .data, 4 message numbers (func_002F1470) */
extern int D_0036D900[];        /* .data, 6 message numbers by item kind (func_002F2240) */
extern int D_0036D920[];        /* .data, 11 message numbers by item kind (func_002F2AC0) */
extern int D_0039C210[2];       /* .sdata, 2 image ids (func_002F0FC0) */
extern T2EDDef D_00379F10[];    /* = D_00378680 + 0x1890 under its own label (func_002F0FC0) */
extern char *D_00381F40[];      /* .rodata kind names (another unit's) */
extern T2EDR2 D_0037A386[];     /* = D_00378680 + 0x1D06 under its own label (func_002F2240) */
extern u8 D_0039C298[];         /* .sdata colour bytes (only the address is used; SceneMugenSel.c) */
extern u8 D_0039C29C[];
extern u8 D_0039C207;
extern u8 D_0039C21B;
extern u8 D_0039C20B;
extern u8 D_0039C20F;           /* .sdata: byte 3 of the colour template of func_002F0C10 */
extern char D_0038F570[];       /* "%d" */
extern char D_0038F578[];       /* the price text of a record with price 0 (func_002F01B0) */
extern char *D_0037F7F0[];      /* .rodata record names (another unit's; ScenePreBattle.c) */
extern T2EDIco D_003983F0[];    /* icon table (another unit's; ScenePreBattle.c) */
extern char *const D_0038913C;  /* .rodata string pointers (D_00388EC0's entries) */
extern char *const D_00389158;
extern char *const D_0038920C;
extern char *const D_00389134;  /* .rodata (func_002F1920: a tab with items / an empty tab) */
extern char *const D_00389204;
extern int D_0036D8F0[];        /* .data, 4 message numbers (func_002F1920) */
extern u8 D_0039C21F;           /* .sdata: byte 3 of a colour template (func_002F1920) */
extern char *const D_00389174;
extern char *const D_00389208;  /* .rodata (func_002F2AC0: an empty list) */

/* ---- other units ---- */
int func_001B4EF0(T2EDLerp *l, s16 *out, u8 *outb, int linear, f32 scale);  /* Bullet.c */
void func_003126C0(CpBuf *b, int a, int c, int d, int e, int f, int g, int h, int i, int j,
                   int k, u8 l, int m);     /* tu_0030BFF0.c */
void func_00312670(void *p);                /* tu_0030BFF0.c */
/* func_0030EE30, func_0030F700, func_0030C1B0, func_0030C330, func_0030CD00, func_0030B420:
   types.h; func_001B15B0: cmnparts.h (batch 171) */
void func_0030E3D0(int x, int y, int z, int w, int h, int alpha, int k);    /* tu_0030BFF0 */
/* u8 a (tu_0030BFF0.h says int, as the definition): with int func_002EFE30 98.6% (batch 219) - a
   local copy, and the unit does not include tu_0030BFF0.h */
void func_0031B090(int x, int y, int z, int w, int h, u8 a, int b, int k, int id, u8 lv);
void func_00317C40(void *x, void *y, int z, int r0, int r1, int f, int w, int h, u8 a, int g,
                   int id, int b0, int b1);  /* tu_00315390 (ScenePreBattle.c: int x, int y) */
void func_00317F30(void *x, void *y, int z, int r0, int r1, int f, u8 id, int b);
void func_003151F0(CpBuf *b, QVec *pos, u8 *col, int k, int id, f32 sx, f32 sy); /* tu_00315070 */
void func_00315170(void *b, int x, int y, int w, int h, int k, int id);       /* tu_00315070 */
void func_003153E0(void *b, int x, int y, int w, int h, u8 a, int k);         /* tu_00315390 */
int func_00315240(int id);                  /* tu_0030BFF0.c: an item's image */
int func_003109D0(int id, int j);           /* tu_0030BFF0.c: masks id itself (a u8 there) */
int func_00311CD0(int id, int j);           /* tu_0030BFF0.c */
f32 func_00311710(int id, int j);           /* tu_0030BFF0.c */
void func_00316DE0(void *c, void *b, int x, int y, int z, GcItem *it, int m);  /* tu_0030BFF0.c */

/* ---- this unit (the functions other units call: tu_002ED2E0.h) ---- */
static void func_002EE2A0(void *img, u64 *p, int x, int y, int z, int w, int h, int alpha);
static void func_002EF6A0(u64 *p, int x, int y, int z, int w, int h, u8 *col, int a, int c);
static void func_002F07D0(CpBuf *b, CpBuf *b2, void *c2, int x, int y, int w, int h, T2EDEnt *e, int sel,
                   int k);
static void func_002F01B0(CpBuf *b, CpBuf *b2, int x, int y, int w, int h, T2EDRec *r, int sel, int k);
void func_002F0FC0(void *b, CpBuf *c, int x, int y, int w, int h, int id, int k, int m);

/* GS sprite coordinates (as tu_002F9D10's T2F9_PX / PY / SY) */
#define T2ED_PX(v) ((v) * 16 + 0x7000)
#define T2ED_PY(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T2ED_SY(y) ((y) * 640 / 480 * 448 / 512)

/* the game state D_004DEAB0 as a cast view (offsets stay in the load) */
#define T2ED_GS ((GameState *)&D_004DEAB0)

typedef struct TbfBlink TbfBlink;
void func_0030C190(TbfBlink *o, f32 t, u8 a, u8 hi, u8 lo, int dir);   /* tu_0030BFF0.h */
void func_002CDBF0(int k);                                              /* ScenePreBattle.h */

/* the interpolator commands (ScenePreBattle.c pb_put / pb_at / pb_to): put = start and target
   the same, at = start, to = target and length */
static inline void t2ed_put(T2EDLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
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

static inline void t2ed_at(T2EDLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void t2ed_to(T2EDLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* the windows of step k slide in: start and target of their interpolators, the cursor blinks */
//@ func_002ED2E0 0x2ed2e0
void func_002ED2E0(int k)
{
    int i;

    W.f1F4 = 0;
    switch (k) {
    case 0x14:
        t2ed_at(&W.l14C, -0x20, 0x27, 0x20, 0x18, 0x80);
        t2ed_to(&W.l14C, 0xE, 0x27, 0x20, 0x18, 0x80, 0xA);
        break;
    case 0x15:
        t2ed_at(&W.l160, 0x80, -0x24, 0xB8, 0x24, 0x80);
        t2ed_to(&W.l160, 0x80, 0xC, 0xB8, 0x24, 0x80, 0xA);
        break;
    case 0:
        for (i = 0; i < 4; i++) {
            t2ed_put(&W.l174[i], -0x80 - i * 0x12C / 10, i * 0x1C + 0xA8, 0x80, 0x18, 0x80);
            t2ed_to(&W.l174[i], 0x16, i * 0x1C + 0xA8, 0x80, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l5C, 0x34, 0x2E, 0, 0, 0);
        t2ed_to(&W.l5C, 0x34, 0x2E, 0, 0, 0x80, 0xA);
        t2ed_at(&W.l84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80);
        t2ed_to(&W.l84, 4, 0x13F, 0x1F8, 0x1C, 0x80, 0xA);
        t2ed_at(&W.l70, 0x200, 0x26, 0xE8, 0x1C, 0x80);
        t2ed_to(&W.l70, 0x110, 0x26, 0xE8, 0x1C, 0x80, 0xA);
        func_0030C190((TbfBlink *)&W.c0, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            t2ed_put(&W.l174[i], 0x16, i * 0x1C + 0xA8, 0x80, 0x18, 0x80);
            t2ed_to(&W.l174[i], -0x80, i * 0x1C + 0xA8, 0x80, 0x18, 0x80, 0xA);
        }
        t2ed_at(&W.l70, 0x110, 0x26, 0xE8, 0x1C, 0x80);
        t2ed_to(&W.l70, 0x200, 0x26, 0xE8, 0x1C, 0x80, 0xA);
        t2ed_at(&W.l84, 4, 0x13F, 0x1F8, 0x1C, 0x80);
        t2ed_to(&W.l84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80, 0xA);
        W.f1F4 = 1;
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            t2ed_put(&W.l174[i], -0x80 - i * 0x12C / 10, i * 0x1C + 0xA8, 0x80, 0x18, 0x80);
            t2ed_to(&W.l174[i], 0x16, i * 0x1C + 0xA8, 0x80, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l5C, 0x34, 0x2E, 0, 0, 0);
        t2ed_to(&W.l5C, 0x34, 0x2E, 0, 0, 0x80, 0xA);
        t2ed_at(&W.l84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80);
        t2ed_to(&W.l84, 4, 0x13F, 0x1F8, 0x1C, 0x80, 0xA);
        func_0030C190((TbfBlink *)&W.c0, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            t2ed_put(&W.l174[i], -0x80 - i * 0x12C / 10, i * 0x1C + 0xA8, 0x80, 0x18, 0x80);
            t2ed_to(&W.l174[i], 0x16, i * 0x1C + 0xA8, 0x80, 0x18, 0x80, i * 2 + 10);
        }
        for (i = 0; i < 5; i++) {
            t2ed_put(&W.row[i], 0x200 + i * 0x2FC / 10, i * 0x30 + 0x6C, 0x160, 0x2E, 0x80);
            t2ed_to(&W.row[i], 0x98, i * 0x30 + 0x6C, 0x160, 0x2E, 0x80, i * 2 + 10);
        }
        func_0030C190((TbfBlink *)&W.c0, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 4:
    case 0xB:
        for (i = 0; i < 8; i++) {
            t2ed_put(&W.row[i], -0xFA - i * 0x204 / 10, i * 0x18 + 0x7E, 0xFA, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x7E, 0xFA, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x4E, 0xE2, 0x10C, 0x80);
        t2ed_to(&W.l138, 0x116, 0x4E, 0xE2, 0x10C, 0x80, 0xA);
        break;
    case 5:
        for (i = 0; i < 8; i++) {
            t2ed_put(&W.row[i], -0xF8 - i * 0x200 / 10, i * 0x18 + 0x7E, 0xF8, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x7E, 0xF8, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x7C, 0xDC, 0xD6, 0x80);
        t2ed_to(&W.l138, 0x10C, 0x7C, 0xDC, 0xD6, 0x80, 0xA);
        break;
    case 6:
    case 0xC:
        for (i = 0; i < 8; i++) {
            t2ed_put(&W.row[i], -0xF8 - i * 0x200 / 10, i * 0x18 + 0x7E, 0xF8, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x7E, 0xF8, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x4E, 0xD8, 0xBC, 0x80);
        t2ed_to(&W.l138, 0x116, 0x4E, 0xD8, 0xBC, 0x80, 0xA);
        break;
    case 0xD:
        for (i = 0; i < 8; i++) {
            t2ed_put(&W.row[i], -0xE0 - i * 0x1D0 / 10, i * 0x18 + 0x50, 0xE0, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x50, 0xE0, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x4E, 0xE2, 0x10C, 0x80);
        t2ed_to(&W.l138, 0x116, 0x4E, 0xE2, 0x10C, 0x80, 0xA);
        break;
    case 0xE:
        for (i = 0; i < 3; i++) {
            t2ed_put(&W.row[i], -0xF8 - i * 0x200 / 10, i * 0x18 + 0x50, 0xF8, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x50, 0xF8, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x4E, 0xD8, 0xBC, 0x80);
        t2ed_to(&W.l138, 0x10C, 0x4E, 0xD8, 0xBC, 0x80, 0xA);
        break;
    case 0xF:
        func_002CDBF0(8);
        func_002CDBF0(0xA);
        break;
    case 0x10:
        for (i = 0; i < 5; i++) {
            t2ed_put(&W.row[i], 0x98, i * 0x30 + 0x6C, 0x160, 0x2E, 0x80);
            t2ed_to(&W.row[i], 0x98, i * 0x30 + 0x6C, 0x160, 0x2E, 0x80, 0);
        }
        break;
    case 0x11:
        func_002CDBF0(0xA);
        break;
    case 0x16:
        t2ed_at(&W.l1D8, -0x48, -0x14, 0xD8, 0x3C, 0x80);
        t2ed_to(&W.l1D8, 0, 0, 0x48, 0x14, 0x80, 0xA);
        func_0030C190((TbfBlink *)&W.cur[0], 1.0f, 0x26, 0x26, 0, 0);
        func_0030C190((TbfBlink *)&W.cur[1], 1.0f, 0x14, 0x14, 0, 0);
        break;
    }
}

//@ func_002EE250 0x2EE250
static void func_002EE250(CpBuf *b, int x, int y, int w, int h, u8 a, int c) {
    func_001B1890(b, 0xD, x, y, 0, w, h, a, c, 0);
}

/* The nine slices of the message box's frame (func_002EEA30), one packet of 10 words each */
//@ func_002EE2A0 0x2ee2a0
static void func_002EE2A0(void *img, u64 *p, int x, int y, int z, int w, int h, int alpha) {
    func_001072C0(img);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(0x108, 0x88);
    p[6] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(T2ED_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[15] = SCE_GS_SET_UV(0x108, 8);
    p[17] = SCE_GS_SET_UV(0x188, 0x88);
    p[16] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y)), 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[25] = SCE_GS_SET_UV(0x188, 8);
    p[27] = SCE_GS_SET_UV(0x208, 0x88);
    p[26] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y)), 0xFFFE - z);
    p[28] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x18 + w), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[34] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[35] = SCE_GS_SET_UV(8, 0x88);
    p[37] = SCE_GS_SET_UV(0x108, 0x148);
    p[36] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(T2ED_SY(y - 4 + h)), 0xFFFE - z);
    p[38] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[44] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[45] = SCE_GS_SET_UV(0x108, 0x88);
    p[47] = SCE_GS_SET_UV(0x188, 0x148);
    p[46] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[48] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[54] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[55] = SCE_GS_SET_UV(0x188, 0x88);
    p[57] = SCE_GS_SET_UV(0x208, 0x148);
    p[56] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[58] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x18 + w), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[64] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[65] = SCE_GS_SET_UV(8, 0x148);
    p[67] = SCE_GS_SET_UV(0x108, 0x1C8);
    p[66] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[68] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 0x10 + h)), 0xFFFE - z);
    p[74] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[75] = SCE_GS_SET_UV(0x108, 0x148);
    p[77] = SCE_GS_SET_UV(0x188, 0x1C8);
    p[76] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[78] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 0x10 + h)), 0xFFFE - z);
    p[84] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[85] = SCE_GS_SET_UV(0x188, 0x148);
    p[87] = SCE_GS_SET_UV(0x208, 0x1C8);
    p[86] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[88] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x18 + w), T2ED_PY(T2ED_SY(y + 0x10 + h)), 0xFFFE - z);
}

//@ func_002EEA30 0x2EEA30
static void func_002EEA30(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int k, int c) {
    void *img = CP_IMG(b, 10);
    u64 tex = func_00104F90(img, 0x1D00, 0x3FFC, k);
    u64 *p[9];
    int j;
    for (j = 0; j < 9; j++) {
        p[j] = func_00105980(tex, 0);
    }
    if (c) {
        func_002EE2A0(img, p[0], x - w / 2, y - h / 2, z, w, h, alpha);
    } else {
        func_002EE2A0(img, p[0], x, y, z, w, h, alpha);
    }
    for (j = 0; j < 9; j++) {
        func_00105A20(p[j], k);
    }
    if (h > 12) {
        func_001B1890(b, 0xB, x, y + 8, 0, -1, h - 12, 0x80, k, 0);
    }
}

/* a message box: the text laid out by the caller (func_001475B0), its box (func_002EEA30)
   above y, the text drawn in it with the font state set to 6 and back to 5 */
//@ func_002EEBE0 0x2EEBE0
static void func_002EEBE0(CpBuf *b, void *msg, int x, int y, int z, int alpha, int k) {
    int w;
    int h;
    int ty;
    func_001471D0(msg, &w, &h);
    h = (h / 16 - 1) * 20 + 12;
    ty = y - (h + 16);
    func_002EEA30(b, x, ty, z, w, h, alpha, k, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(msg, x + 16, ty + 6, k, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
}

/* the shop's frame (StateShop.c func_002E5BD0, first) */
//@ func_002EED40 0x2EED40
void func_002EED40(CpBuf *b, int a) {
    int i;
    T2EDR1C *p;
    func_003126C0(b, 0xC, 0, 0, 0, 0x200, 0x180, 0, 0, -1, -1, 0x80, 0);
    for (i = 0, p = D_0036D870; i < 2; i++, p++) {
        func_00312670(p);
    }
    func_001B2CC0(b, 0x13, 0x11, 0x12, 0x10, 5, a);
}

/* the header: the money window at l70, the mode's title image at l160 (mode m > 0), the
   player icon p of the shared table at l14C (the D_004E2F70 bit 1 game) */
//@ func_002EEE00 0x2EEE00
void func_002EEE00(CpBuf *b, int m, int pl) {
    u8 a;
    s16 r[4];
    T2EDI9 t = *(T2EDI9 *)D_0036D8B0;
    u64 *p;
    func_001B4EF0(&W.l70, r, &a, 0, 1.0f);
    func_002EF4D0(b, 0x33, r[0], r[1], r[2], r[3], D_004E0BF8[0], 1);
    if (m > 0) {
        func_001B4EF0(&W.l160, r, &a, 0, 1.0f);
        func_001B1890(b, t.v[m - 1] + 6, r[0], r[1], 0, 0xB8, 0x24, 0x80, 1, 0);
        if (D_004E2F70[0] & 2) {
            func_001B4EF0(&W.l14C, r, &a, 0, 1.0f);
            {
                int tex = D_003983F0[pl].f8 + 0x3F53;
                p = func_00105980(func_00107040(D_004E3078[0], tex), 0);
                p[3] = func_00107040(D_004E3078[0], tex);
            }
            {
                int ry = r[1];
                int v = D_003983F0[pl].f4;
                int u = D_003983F0[pl].f0;
                int rx = r[0];
                p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
                p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
                p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
                p[6] = SCE_GS_SET_XYZ(T2ED_PX(rx), T2ED_PY(T2ED_SY(ry)), 0xFFFE);
                p[8] = SCE_GS_SET_XYZ(T2ED_PX(rx + 0x20), T2ED_PY(T2ED_SY(ry + 0x18)), 0xFFFE);
            }
            func_00105A20(p, 1);
        }
    }
}

/* a 3-part bar of one image in three sprite packets (p, p + 10, p + 20): the ends 0x18 wide,
   the middle w - 0x30; w and the scaled h clamped at 0 (tu_002F9D10's T2F9_BAR3) */
//@ func_002EF1D0 0x2EF1D0
static void func_002EF1D0(u64 *p, int x, int y, int z, int w, int h, int alpha) {
    int sy = y * 640 / 480 * 448 / 512;
    int cw;
    int x2;
    int x3;
    h = h * 640 / 480 * 448 / 512;
    if (w < 0) {
        w = 0;
    }
    if (h < 0) {
        h = 0;
    }
    cw = w - 0x30;
    x2 = cw + (x + 0x18);
    x3 = x + 0x30 + cw;
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(0x188, 0x1B8);
    p[6] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(sy), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x18), T2ED_PY(h + sy), 0xFFFE - z);
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[15] = SCE_GS_SET_UV(0x188, 8);
    p[17] = SCE_GS_SET_UV(0x208, 0x1B8);
    p[16] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x18), T2ED_PY(sy), 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(T2ED_PX(x2), T2ED_PY(sy + h), 0xFFFE - z);
    p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[25] = SCE_GS_SET_UV(0x208, 8);
    p[27] = SCE_GS_SET_UV(0x388, 0x1B8);
    p[26] = SCE_GS_SET_XYZ(T2ED_PX(x2), T2ED_PY(sy), 0xFFFE - z);
    p[28] = SCE_GS_SET_XYZ(T2ED_PX(x3), T2ED_PY(sy + h), 0xFFFE - z);
}

/* a value window: the bar of image i, the value v ("%d") with its two end marks; the digit
   count loop of the original is computed and dropped */
//@ func_002EF4D0 0x2EF4D0
void func_002EF4D0(CpBuf *b, int i, int x, int y, int w, int h, int v, int k) {
    char s[12];
    u64 *p[3];
    u64 tex;
    int j;
    int d;
    for (d = v / 10; d > 0; d /= 10) {
    }
    tex = func_00104F90(CP_IMG(b, (u8)i), 0x1D00, 0x3FFC, k);
    for (j = 0; j < 3; j++) {
        p[j] = func_00105980(tex, 0);
        p[j][3] = tex;
    }
    func_002EF1D0(p[0], x, y, 0, w, h, 0x80);
    for (j = 0; j < 3; j++) {
        func_00105A20(p[j], k);
    }
    func_0031DC50(0x1C, x + 0x18, y + 6, 0, k, 0x80);
    func_00120820((u8 *)s, D_0038F570, v);
    func_0030B610(s, x + 0xC0, y + 5, k, 0, 6, 16.0f);
    func_0031DC50(0x1B, x + 0xC0, y + 6, 0, k, 0x80);
}

/* the 3-part bar of func_002EFD10 in three sprite packets of 16 words: a vertical gradient (the
   colour col, alpha a at the top and c at the bottom), the ends 0x10 wide and the middle
   w - 0x20; no clamps. As func_002EF1D0, the packet words written in groups (the four RGBAQ,
   the four UV, then the four XYZ of a part: written per vertex 20%) and the bottom `sy + h` */
//@ func_002EF6A0 0x2EF6A0
static void func_002EF6A0(u64 *p, int x, int y, int z, int w, int h, u8 *col, int a, int c) {
    int sy = y * 640 / 480 * 448 / 512;
    int cw;
        int x2;
        int x3;
    h = h * 640 / 480 * 448 / 512;
    cw = w - 0x20;
        x2 = x + 0x10 + cw;
        x3 = x + 0x20 + cw;
    p[4] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], c, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], c, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[8] = SCE_GS_SET_UV(0x108, 8);
    p[11] = SCE_GS_SET_UV(8, 0x2F8);
    p[14] = SCE_GS_SET_UV(0x108, 0x2F8);
    p[6] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(sy), 0xFFFE - z);
    p[9] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(sy), 0xFFFE - z);
    p[12] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(sy + h), 0xFFFE - z);
    p[15] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(sy + h), 0xFFFE - z);
    p[20] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[23] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[26] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], c, 0x3F800000);
    p[29] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], c, 0x3F800000);
    p[21] = SCE_GS_SET_UV(0x108, 8);
    p[24] = SCE_GS_SET_UV(0x188, 8);
    p[27] = SCE_GS_SET_UV(0x108, 0x2F8);
    p[30] = SCE_GS_SET_UV(0x188, 0x2F8);
    p[22] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(sy), 0xFFFE - z);
    p[25] = SCE_GS_SET_XYZ(T2ED_PX(x2), T2ED_PY(sy), 0xFFFE - z);
    p[28] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(sy + h), 0xFFFE - z);
    p[31] = SCE_GS_SET_XYZ(T2ED_PX(x2), T2ED_PY(sy + h), 0xFFFE - z);
    p[36] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[39] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[42] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], c, 0x3F800000);
    p[45] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], c, 0x3F800000);
    p[37] = SCE_GS_SET_UV(0x188, 8);
    p[40] = SCE_GS_SET_UV(0x288, 8);
    p[43] = SCE_GS_SET_UV(0x188, 0x2F8);
    p[46] = SCE_GS_SET_UV(0x288, 0x2F8);
    p[38] = SCE_GS_SET_XYZ(T2ED_PX(x2), T2ED_PY(sy), 0xFFFE - z);
    p[41] = SCE_GS_SET_XYZ(T2ED_PX(x3), T2ED_PY(sy), 0xFFFE - z);
    p[44] = SCE_GS_SET_XYZ(T2ED_PX(x2), T2ED_PY(sy + h), 0xFFFE - z);
    p[47] = SCE_GS_SET_XYZ(T2ED_PX(x3), T2ED_PY(sy + h), 0xFFFE - z);
}

//@ func_002EFD10 0x2EFD10
static void func_002EFD10(CpBuf *b, int x, int y, int z, int w, int h, u8 *col, int a, int c, int k) {
    u64 tex = func_00104F90(CP_IMG(b, 0x31), 0x1D00, 0x3FFC, k);
    u64 *p[3];
    int j;
    for (j = 0; j < 3; j++) {
        p[j] = func_00105C70(tex, 0);
        p[j][3] = tex;
    }
    func_002EF6A0(p[0], x, y, z, w, h, col, a, c);
    for (j = 0; j < 3; j++) {
        func_00105D10(p[j], k);
    }
}

/* one slot of the item grid (func_002F1920's rows) */
//@ func_002EFE30 0x2EFE30
static void func_002EFE30(CpBuf *b, int a1, T2EDItem *e, int x, int y, int w, int h, int sel, int k) {
    char s[16];
    int lv = T2ED_R8->r[e->id].b[5];
    int d;
    int col;
    for (d = e->price / 10; d > 0; d /= 10) {
    }
    if (sel == 1) {
        func_0030E3D0(x, y, 0, w, h, 0x80, k);
    } else {
        func_0030DBC0(x, y, 0, w, h, 0x80, k);
        if (D_004E0BF8[0] < e->price) {
            func_002EFD10(b, x, y, 0, w, h, D_0039C29C, 0x4A, 0x4A, k);
        } else if (lv == 3) {
            func_002EFD10(b, x, y, 0, w, h, D_0039C298, 0, 0x32, k);
            D_0047C0B8[0] = 3;
            D_0047C0B4[0] = 0x16;
        }
    }
    col = (lv == 3) ? 0x17 : 6;
    /* `price > money` (not `money < price`): the money word gets the lower register */
    func_0031B090(x + 0xC, y + 5, 0, 0x70, 0x14, (e->price > D_004E0BF8[0]) ? 0x4A : 0x80, 0x80, k,
                  e->id, e->f8);
    func_00120820((u8 *)s, D_0038F570, e->price);
    func_0030B610(s, x + 0x140, y + 7, k, 0, col, 16.0f);
    func_0031DC50(0x1B, x + 0x140, y + 7, 0, k, 0x80);
    if (e->fC == 1) {
        func_001B1890(b, 4, x + 0x140, y - 1, 0, -1, -1, 0x80, k, 0);
    }
    D_0047C0A4[0] = col;
    D_0047C0A8[0] = col;
    D_0047C0AC[0] = col;
    D_0047C0B0[0] = col;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    {
        /* the index in its own local: in place 0xD4 * 4 folds into the address */
        int j = e->id + 0xD4;
        func_00146F10(D_00388EC0[j], x + 0xC, y + 0x19, 0x146, 0x10, k, 0);
    }
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0B8[0] = 1;
}

/* one row of a player's record list (func_002F1E40): picture, name, price; dimmed when the
   money is short or the price is 0, marked when the record's rank (id % 4) is 3 */
//@ func_002F01B0 0x2F01B0
static void func_002F01B0(CpBuf *b, CpBuf *b2, int x, int y, int w, int h, T2EDRec *r, int sel, int k) {
    u8 c[4];
    char s[12];
    int d;
    int col;
    int a;
    for (d = r->price / 10; d > 0; d /= 10) {
    }
    if (sel == 1) {
        func_0030EE30(x, y, 0, w, h, 0x80, k);
    } else {
        func_0030E9A0(x, y, 0, w, h, 0x80, k);
        /* `price > money` (not `money < price`): inside || the compare goes to $at only so */
        if (r->price > D_004E0BF8[0] || r->price == 0) {
            func_0030F700(x, y, 0, w, h, D_0039C29C, 0x4A, 0x4A, k);
        } else if ((u8)(r->rec.id % 4) >= 3) {
            func_0030F700(x, y, 0, w, h, D_0039C298, 0x4A, 0x4A, k);
            D_0047C0B8[0] = 3;
            D_0047C0B4[0] = 0x16;
        }
    }
    a = (r->price > D_004E0BF8[0] || r->price == 0) ? 0x4A : 0x80;
    c[0] = a;
    c[1] = a;
    c[2] = a;
    c[3] = D_0039C207;
    {
        QVec pos = {0};
        pos.x = x + 0xC;
        pos.y = y;
        func_001B15B0(b, r->rec.id, &pos.x, c, k + 1, 0, 0.30769232f, 0.275f);
    }
    col = ((u8)(r->rec.id % 4) >= 3) ? 0x17 : 6;
    D_0047C0A4[0] = col;
    D_0047C0A8[0] = col;
    D_0047C0AC[0] = col;
    D_0047C0B0[0] = col;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(D_0037F7F0[r->rec.id], x + 0x30, y + 3, 0x98, 0x10, k + 1, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    if (r->price > 0) {
        func_00120820((u8 *)s, D_0038F570, r->price);
    } else {
        func_00120820((u8 *)s, D_0038F578, r->price);
    }
    func_0030B610(s, x + 0xEC, y + 3, k + 1, 0, col, 16.0f);
    func_0031DC50(0x1B, x + 0xEC, y + 3, 0, k + 1, 0x80);
    if (r->f18 == 1) {
        func_001B1890(b2, 4, x + 0xE8, y - 5, 0, 0x20, 0x20, 0x80, k + 1, 0);
    }
    if ((u8)(r->rec.id % 4) >= 3) {
        D_0047C0B8[0] = 1;
    }
}

//@ func_002F0610 0x2F0610
static void func_002F0610(CpBuf *b, int x, int y, int w, int h, int sel, int k) {
    if (sel == 1) {
        func_0030EE30(x, y, 0, w, h, 0x80, k);
    } else {
        func_0030E9A0(x, y, 0, w, h, 0x80, k);
    }
    func_001B1890(b, 0xF, x + w / 2, y + h / 2, 0, -1, -1, 0x80, k, 1);
}

//@ func_002F0700 0x2F0700
static void func_002F0700(CpBuf *b, int x, int y, int w, int h, int k) {
    func_0030DBC0(x, y, 0, w, h, 0x80, k);
    func_001B1890(b, 0xF, x + w / 2, y + h / 2, 0, -1, -1, 0x80, k, 1);
}

/* one entry of a sale list (func_002F2AC0's rows) */
/* one row of the item list (func_002F2240): the item's picture, name and price; dimmed when
   the money is short, marked when the level (+0x1D06 table) is 4 or more */
//@ func_002F07D0 0x2F07D0
static void func_002F07D0(CpBuf *b, CpBuf *b2, void *c2, int x, int y, int w, int h, T2EDEnt *e, int sel,
                   int k) {
    int v = e->price;   /* read before z's clear loop */
    u8 z[4] = {0};      /* not used */
    u8 c[4];
    char s[12];
    int d;
    int col;
    int a;
    for (d = v / 10; d > 0; d /= 10) {
    }
    if (sel == 1) {
        func_0030EE30(x, y, 0, w, h, 0x80, k);
    } else {
        func_0030E9A0(x, y, 0, w, h, 0x80, k);
        if (D_004E0BF8[0] < e->price) {
            func_0030F700(x, y, 0, w, h, D_0039C29C, 0x4A, 0x4A, k);
        } else if (T2ED_R2->r[e->id].f1 >= 4) {
            func_0030F700(x, y, 0, w, h, D_0039C298, 0, 0x32, k);
            D_0047C0B8[0] = 3;
            D_0047C0B4[0] = 0x16;
        }
    }
    col = (T2ED_R2->r[e->id].f1 >= 4) ? 0x17 : 6;
    a = (D_004E0BF8[0] < e->price) ? 0x4A : 0x80;
    c[0] = a;
    c[1] = a;
    c[2] = a;
    c[3] = D_0039C20B;
    {
        QVec pos = {0};
        pos.x = x + 0x10;
        pos.y = y;
        func_001B15B0(b, func_00315240(e->id), &pos.x, c, k, 0, 0.30769232f, 0.275f);
    }
    D_0047C0A4[0] = col;
    D_0047C0A8[0] = col;
    D_0047C0AC[0] = col;
    D_0047C0B0[0] = col;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(D_0037FAE0[e->id], x + 0x34, y + 3, k, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_00120820((u8 *)s, D_0038F570, e->price);
    func_0030B610(s, x + 0xD8, y + 3, k, 0, col, 16.0f);
    func_0031DC50(0x1B, x + 0xD8, y + 3, 0, k, 0x80);
    if (e->f8 == 1) {
        func_001B1890(b2, 4, x + 0xE2, y - 5, 0, 0x20, 0x20, 0x80, k, 0);
    }
    if (T2ED_R2->r[e->id].f1 >= 4) {
        D_0047C0B8[0] = 1;
    }
}

//@ func_002F0C10 0x2F0C10
static void func_002F0C10(CpBuf *b, CpBuf *b2, int x, int y, int w, int h, T2EDEnt *e, int sel, int k) {
    u8 c[4];
    char s[12];
    int d;
    int col;
    int a;
    for (d = e->price / 10; d > 0; d /= 10) {
    }
    if (sel == 1) {
        func_0030EE30(x, y, 0, w + 0xE, h, 0x80, k);
    } else {
        func_0030E9A0(x, y, 0, w + 0xE, h, 0x80, k);
        if (D_004E0BF8[0] < e->price) {
            func_0030F700(x, y, 0, w + 0xE, h, D_0039C29C, 0x4A, 0x4A, k);
        }
        if (T2ED_DEF->r[e->id].f1 >= 5) {
            func_0030F700(x, y, 0, w + 0xE, h, D_0039C298, 0, 0x32, k);
            D_0047C0B8[0] = 3;
            D_0047C0B4[0] = 0x16;
        }
    }
    col = (T2ED_DEF->r[e->id].f1 >= 5) ? 0x17 : 6;
    a = (D_004E0BF8[0] < e->price) ? 0x4A : 0x80;
    c[0] = a;
    c[1] = a;
    c[2] = a;
    c[3] = D_0039C20F;
    {
        QVec pos = {0};
        pos.x = x + 0xC;
        pos.y = y + 2;
        func_003151F0(b, &pos, c, k, e->id, 1.0f, 1.0f);
    }
    func_001B0250(func_0019D340(e->id), func_0019D310(e->id), x + 0x22, y + 5, k, k, col, 0x80,
                  16.0f, 16.0f);
    func_00120820((u8 *)s, D_0038F570, e->price);
    func_0030B610(s, x + 0xEC, y + 3, k, 0, col, 16.0f);
    func_0031DC50(0x1B, x + 0xEC, y + 3, 0, k, 0x80);
    if (e->f8 == 1) {
        func_001B1890(b2, 4, x + 0xF1, y - 5, 0, 0x20, 0x20, 0x80, k, 0);
    }
    if (T2ED_DEF->r[e->id].f1 >= 5) {
        D_0047C0B8[0] = 1;
    }
}

//@ func_002F0FC0 0x2F0FC0
void func_002F0FC0(void *b, CpBuf *c, int x, int y, int w, int h, int id, int k, int m) {
    u8 i;
    T2EDI2 t = *(T2EDI2 *)D_0039C210;
    char s[128];
    int kind = D_00379F10[(u8)id].f0;
    int j;
    int q;
    int col;
    int lim;
    func_0030DBC0(x, y, 0, w, h, 0x80, k);
    i = id;
    if (T2ED_DEF->r[i].f1 >= 5) {
        func_001B03C0(func_0019D340(i), func_0019D310(i), x + 0x10, y + 0xC, k, k, 0x17, 0x16,
                      0x80, 20.0f, 20.0f);
    } else {
        func_001B0250(func_0019D340(i), func_0019D310(i), x + 0x10, y + 0xC, k, k, 6, 0x80,
                      20.0f, 20.0f);
    }
    func_00315170(b, x + 0x10, y + 0x2C, -1, -1, k, i);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(D_00381F40[(u8)kind], x + 0x26, y + 0x30, k, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_001B1890(c, i, x + 0x96, y + 0x20, 0, 0x3C, 0x44, 0x80, k, 0);
    for (j = 0; j < 2; j++) {
        func_0031DC50(t.v[j], x + 0x10, y + 0x42 + j * 0x12, 0, k, 0x80);
        q = 9 - j;
        col = func_00311CD0(i, q) ? 1 : 6;
        func_00120820((u8 *)s, D_0038F570, func_003109D0(id, q));
        func_0030B420(s, x + 0x46, y + 0x42 + j * 0x12, k, 0, col, 16.0f);
    }
    func_001ADFA0(x + 0x46, y + 0x66, 0, 4, 0, 0x50, k, func_00311710(i, 8), 0.0f, 1.0f);
    for (j = 0; j < 8; j++) {
        func_0031DC50(j, x + 0x10, y + 0x76 + j * 0x12, 0, k, 0x80);
        lim = j + 5;
        lim = (lim > 9) ? 9 : lim;     /* not `lim < 10 ? lim : 9` (beqz / b) or an if (registers) */
        func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, lim, 0, 0x50, k, func_00311710(i, j), 0.0f,
                      1.0f);
        col = func_00311CD0(i, j) ? 1 : 6;
        func_00120820((u8 *)s, D_0038F570, func_003109D0(id, j));
        func_0030B610(s, x + 0xC9, y + 0x78 + j * 0x12, k, 0, col, 14.0f);
    }
    if (m) {
        func_001B1890(b, 0x29, x + 0xA0, y - 8, 0, -1, -1, 0x80, k, 0);
    }
}

/* the four-part picture of the shop's front menu (f[0] / f[1] the selected parts, id the
   message while W.f1F4 is set) and its cursor(s) */
//@ func_002F1470 0x2F1470
void func_002F1470(CpBuf *buf, u8 *f, int id) {
    u8 a;
    u8 c[4];
    s16 r[4];
    T2EDI4 t = *(T2EDI4 *)D_0036D8E0;
    char msg[256];
    int i;
    int d;
    u8 al;
    u8 bl;
    W.busy = !func_001B4EF0(&W.l5C, r, &a, 0, 1.0f);
    func_002EE250(buf, 0x34, 0x2E, 0x78, 0x78, a, 0);
    if (W.f1F4) {
        func_001475B0(D_00388EC0[id], msg, 0x118, 0, 0);
        func_002EEBE0(buf, msg, 0xA4, 0xA4, 0, 0x80, 0);
    } else {
        func_001475B0(D_00388EC0[t.v[f[0]]], msg, 0x118, 0, 0);
        func_002EEBE0(buf, msg, 0xA4, 0xA4, 0, 0x80, 0);
    }
    for (i = 0; i < 4; i++) {
        if (D_004E2F70[0] & 2) {
            al = 128.0f * ((!W.f1F4 && (i == f[0] || i == f[1])) ? 1.0f : 0.45f);
        } else {
            al = 128.0f * ((!W.f1F4 && i == f[0]) ? 1.0f : 0.45f);
        }
        d = !func_001B4EF0(&W.l174[i], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        c[0] = al;
        c[1] = al;
        c[2] = al;
        c[3] = D_0039C21B;
        {
            QVec pos = {0};
            pos.x = r[0];
            pos.y = r[1];
            func_001B15B0(buf, i + 0x2C, &pos.x, c, 1, 0, 1.0f, 1.0f);
        }
    }
    if (!W.busy) {
        /* a switch: `if (W.f1F4) return;` (any if / goto / else form) becomes one `bnez` to
           the epilogue; the original's `beqz` over `b` + `ld ra` comes from the switch */
        switch (W.f1F4) {
        case 0:
            break;
        default:
            return;
        }
        bl = func_0030C1B0(&W.c0);
        if (D_004E2F70[0] & 2) {
            func_0030C330(-0x3C, f[0] * 0x1C + 0xA6, 0x100, 0x1C, 0, 0x9E, f[0] * 0x1C + 0xA8, 0,
                          bl);
            func_0030C330(-0x3C, f[1] * 0x1C + 0xA6, 0x100, 0x1C, 1, 0xBE, f[1] * 0x1C + 0xA8, 0,
                          bl);
        } else {
            func_0030CD00(-0x3C, f[0] * 0x1C + 0xA6, 0x100, 0x1C, 0, bl);
        }
    }
}

/* the item grid of the buy / sell screen: the info line (mode 2: the message of tab sel,
   else whether the tab has items), the four tab icons (the selected one 1.0, the others
   0.45), the rows (func_002EFE30, an id 0x28 a plain bar) and the tab cursor */
//@ func_002F1920 0x2F1920
void func_002F1920(CpBuf *buf, void *b, int m, T2EDItem *row, u8 *f, int sel, u8 c) {
    u8 a;
        u8 cl[4];
        s16 r[4];
        T2EDI4 t = *(T2EDI4 *)D_0036D8F0;
        int i;
        int d;
        int sl;
        u8 al;
        u8 bl;
    W.busy = 0;
    func_002EE250(buf, 8, 0x30, 0x60, 0x60, 0x80, 0);
    if (m == 2) {
        func_002EEBE0(buf, D_00388EC0[t.v[(u8)sel]], 0x58, 0x6A, 0, 0x80, 0);
    } else if (f[(u8)sel] <= 0) {
        func_002EEBE0(buf, D_00389204, 0x58, 0x6A, 0, 0x80, 0);
    } else {
        func_002EEBE0(buf, D_00389134, 0x58, 0x6A, 0, 0x80, 0);
    }
    for (i = 0; i < 4; i++) {
        al = 128.0f * ((i == (u8)sel) ? 1.0f : 0.45f);
        d = !func_001B4EF0(&W.l174[i], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        cl[0] = al;
        cl[1] = al;
        cl[2] = al;
        cl[3] = D_0039C21F;
        {
            QVec pos = {0};
            pos.x = r[0];
            pos.y = r[1];
            func_001B15B0(buf, i, &pos.x, cl, 1, 0, 1.0f, 1.0f);
        }
    }
    if (f[(u8)sel] <= 0) {
        d = !func_001B4EF0(&W.row[0], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        i = 0;
        sl = i == c && m >= 5;
        func_002F0610(buf, 0x98, 0x6C, 0x160, 0x2E, sl, 0);
    } else {
        for (i = 0; i < f[(u8)sel]; i++) {
            d = !func_001B4EF0(&W.row[i], r, &a, 0, 1.0f);
            W.busy = d || W.busy;
            /* in two steps: `i == c && m >= 5` (bne / b) or an if (a nop moves) */
            sl = (i == c);
            sl = sl ? m >= 5 : sl;
            if (row[i].id == 0x28) {
                func_002F0610(buf, r[0], r[1], r[2], r[3], sl, 0);
            } else if (row[i].id < 0x28) {
                func_002EFE30(buf, (int)b, &row[i], r[0], r[1], r[2], r[3], sl, 0);
            }
        }
    }
    if (!W.busy) {
        bl = func_0030C1B0(&W.c0);
        func_0030CD00(-0x3C, (u8)sel * 0x1C + 0xA6, 0xD3, 0x1C, 0, bl);
    }
}

/* image 0x14 + k; j is passed by func_002F1E40 and not read */
//@ func_002F1DF0 0x2F1DF0
static void func_002F1DF0(CpBuf *b, int x, int y, int z, int w, int h, u8 a, int c, int k, int j) {
    func_001B1890(b, k + 0x14, x, y, z, w, h, a, c, 0);
}

/* the record list of player p (StateShop.c's D.rec[p], n entries, s the cursor) under its
   message box; the cursor's record r[s] in a window, and with k <= its pair count the k-th
   (kind, value) pair marked by the blinking cursor records cur[0] / cur[1] */
//@ func_002F1E40 0x2F1E40
void func_002F1E40(CpBuf *buf, void *b, void *c, T2EDRec *r, u8 n, u8 s, u8 k, int p) {
    u8 a;
    s16 rr[4];
    u8 t;
    int i;
    int d;
    int m;
    W.busy = 0;
    func_002EE250(buf, 8, 0x30, 0x60, 0x60, 0x80, 0);
    func_002EEBE0(buf, D_0038913C, 0x58, 0x6A, 0, 0x80, 0);
    for (i = 0; i < n; i++) {
        int b1 = i == s;
        d = !func_001B4EF0(&W.row[i], rr, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_002F01B0(b, buf, rr[0], rr[1], rr[2] + 0x10, rr[3], &r[i], b1, 0);
    }
    m = s == T2ED_GS->chara[T2ED_GS->pl[p].chara].fC4;
    d = !func_001B4EF0(&W.l138, rr, &a, 0, 1.0f);
    W.busy = d || W.busy;
    func_00316DE0(c, b, rr[0], rr[1], 0, &r[s].rec, m);
    /* `k <= n` (not `n >= k`): the branch compares into $at */
    if (k <= r[s].rec.n) {
        int j = k - 1;
        int x = rr[0] + 0x18 + j % 2 * 0x50;
        int y = rr[1] + 0x80 + j / 2 * 0x14;
        u64 *pk;
        if (func_001B4EF0(&W.l1D8, rr, &a, 0, 1.0f)) {
            a = func_0030C1B0(&W.cur[0]);
            t = func_0030C1B0(&W.cur[1]);
        }
        pk = func_001051D0();
        pk[2] = 0x48;
        pk[3] = 0x43;
        func_00105310(pk, 0);
        func_002F1DF0(buf, x + rr[0], y + rr[1], 0, rr[2], rr[3], a, 0, r[s].rec.v[k - 1],
                      r[s].rec.v[k + 7]);
        func_001B4EF0(&W.row[s], rr, &a, 0, 1.0f);
        func_0030EE30(rr[0], rr[1], 0, rr[2] + 0x10, rr[3], t, 0);
        pk = func_001051D0();
        pk[2] = 0x44 | ((u64)0x80 << 32);
        pk[3] = 0x43;
        func_00105310(pk, 0);
    }
}

/* the item list of the shop (n entries, cur the cursor) under its message box (the kind's
   message of the cursor's item, or D_0038920C for an empty list); entry ids 0x10 and up are
   not items */
//@ func_002F2240 0x2F2240
void func_002F2240(CpBuf *buf, void *b, void *c, T2EDEnt *e, u8 n, u8 cur) {
    u8 a;
    s16 r[4];
    T2EDI6 t = *(T2EDI6 *)D_0036D900;
    char msg[256];
    int i;
    int d;
    int sl;
    u8 id;
    W.busy = W.busy != 0;
    func_002EE250(buf, 8, 0x30, 0x60, 0x60, 0x80, 0);
    if (n > 0) {
        func_001475B0(D_00388EC0[t.v[D_0037A386[e[cur].id].f0]], msg, 0xA0, 0, 0);
        func_002EEBE0(buf, msg, 0x58, 0x7A, 0, 0x80, 0);
    } else {
        func_001475B0(D_0038920C, msg, 0xA0, 0, 0);
        func_002EEBE0(buf, msg, 0x58, 0x7A, 0, 0x80, 0);
    }
    if (n == 0) {
        i = 0;
        sl = i == cur;
        d = !func_001B4EF0(&W.row[0], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_002F0610(buf, r[0], r[1], r[2], r[3], sl, 0);
        d = !func_001B4EF0(&W.l138, r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_002F0700(buf, r[0], r[1], r[2], r[3], 0);
        return;
    }
    for (i = 0; i < n; i++) {
        int b1 = i == cur;
        d = !func_001B4EF0(&W.row[i], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        if (e[i].id == 0x10) {
            func_002F0610(buf, r[0], r[1], r[2], r[3], b1, 0);
        } else if (e[i].id < 0x10) {
            func_002F07D0(b, buf, c, r[0], r[1], r[2], r[3], &e[i], b1, 0);
        }
    }
    d = !func_001B4EF0(&W.l138, r, &a, 0, 1.0f);
    W.busy = d || W.busy;
    id = e[cur].id;
    if (id < 0x10) {
        func_00317F30(c, b, 0, r[0], r[1], 0, id, 0);
    } else {
        func_002F0700(buf, r[0], r[1], 0xD8, 0xBC, 0);
    }
}

/* the list of the a62C kind (StateShop.c's D.a62C: three ids, the count at l[3], the
   players' marks at l[4 + p]) under its message box */
//@ func_002F26A0 0x2F26A0
void func_002F26A0(CpBuf *buf, void *b, void *c, u8 s, u8 *l, int p) {
    u8 a;
    s16 r[4];
    char msg[256];
    int i;
    int d;
    int m;
    W.busy = 0;
    func_002EE250(buf, 8, 0x30, 0x60, 0x60, 0x80, 0);
    func_001475B0(D_00389174, msg, 0xA0, 0, 0);
    func_002EEBE0(buf, msg, 0x58, 0x7A, 0, 0x80, 0);
    for (i = 0; i < l[3]; i++) {
        int b1 = i == s;
        int b0 = i == l[p + 4];
        d = !func_001B4EF0(&W.row[i], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_00317C40(b, c, 0, r[0], r[1] + 1, 0, r[2], r[3], 0x80, 0, l[i], b0, b1);
    }
    m = s == l[p + 4];
    d = !func_001B4EF0(&W.l138, r, &a, 0, 1.0f);
    W.busy = d || W.busy;
    func_00317F30(b, c, 0, r[0], r[1], 0, l[s], m);
}

/* the same without the box (mode 7) */
//@ func_002F28E0 0x2F28E0
void func_002F28E0(CpBuf *buf, void *b, void *c, u8 s, u8 *l, int p) {
    u8 a;
    s16 r[4];
    int i;
    int d;
    int m;
    for (i = 0; i < l[3]; i++) {
        int b1 = i == s;
        int b0 = i == l[p + 4];
        d = !func_001B4EF0(&W.row[i], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_00317C40(b, c, 0, r[0], r[1], 0, r[2], r[3], 0x80, 0, l[i], b0, b1);
    }
    m = s == l[p + 4];
    d = !func_001B4EF0(&W.l138, r, &a, 0, 1.0f);
    W.busy = d || W.busy;
    func_00317F30(b, c, 0, r[0], r[1], 0, l[s], m);
}

/* the sale list (n entries; 8 rows from entry cur - s on, the cursor on row s; more than 8
   entries add the scroll bar func_001A8860) under its message box (the kind message of the
   cursor's entry, or D_00389208 for an empty list); entry ids 0x36 and up are not items.
   As func_002F2240; the row limit as `m = n > 8 ? 8 : n` (`n < 9 ? n : 8` swaps the arms) */
//@ func_002F2AC0 0x2F2AC0
void func_002F2AC0(CpBuf *buf, void *b, void *c, T2EDEnt *e, u8 n, u8 s, u8 cur) {
    u8 a;
    s16 r[4];
    T2EDI11 t = *(T2EDI11 *)D_0036D920;
    char msg[256];
    int i;
    int d;
    int sl;
    u8 id;
    u8 m;
        m = n > 8 ? 8 : n;
    W.busy = 0;
    func_002EE250(buf, 8, 0x30, 0x60, 0x60, 0x80, 0);
    if (n > 0) {
        func_001475B0(D_00388EC0[t.v[D_00379F10[e[cur].id].f0]], msg, 0xA0, 0, 0);
        func_002EEBE0(buf, msg, 0x58, 0x7A, 0, 0x80, 0);
    } else {
        func_001475B0(D_00389208, msg, 0xA0, 0, 0);
        func_002EEBE0(buf, msg, 0x58, 0x7A, 0, 0x80, 0);
    }
    if (n == 0) {
        i = 0;
        sl = i == s;
        d = !func_001B4EF0(&W.row[0], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_002F0610(buf, r[0], r[1], r[2], r[3], sl, 0);
        d = !func_001B4EF0(&W.l138, r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_002F0700(buf, r[0], r[1], r[2], r[3], 0);
        return;
    }
    if (n > 8) {
        func_001A8860(0x106, 0x7E, 0, 0x10, 0xBE, 0x80, n, 8, cur - s, 0);
    }
    for (i = 0; i < m; i++) {
        int b1 = i == s;
        d = !func_001B4EF0(&W.row[i], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
                if (e[cur - s + i].id == 0x36) {
                    func_002F0610(buf, r[0], r[1], r[2], r[3], b1, 0);
                } else if (e[cur - s + i].id < 0x36) {
                    func_002F0C10(c, buf, r[0], r[1], r[2], r[3], &e[cur - s + i], b1, 0);
                }
    }
    d = !func_001B4EF0(&W.l138, r, &a, 0, 1.0f);
    W.busy = d || W.busy;
    id = e[cur].id;
    if (id < 0x36) {
        func_002F0FC0(c, b, r[0], r[1], r[2], r[3], id, 0, 0);
    } else {
        func_002F0700(buf, r[0], r[1], r[2], r[3], 0);
    }
}

/* a row of the a620 kind: the window (tu_00315390's look), the item's level mark, its icon
   and its name */
//@ func_002F2FE0 0x2F2FE0
static void func_002F2FE0(void *b, int x, int y, int z, int w, int h, int a, int k, int id, int m,
                   int sel) {
    int lv;
    int col;
    func_0030E9A0(x, y, z, w, h, a, k);
    if (sel == 1) {
        func_0030EE30(x, y, z, w, h, a, k);
    } else if (T2ED_DEF->r[id].f1 >= 5) {
        func_0030F700(x, y, 0, w, h, D_0039C298, 0, 0x32, k);
        D_0047C0B8[0] = 3;
        D_0047C0B4[0] = 0x16;
    }
    lv = T2ED_DEF->r[id].f1;
    col = (lv >= 5) ? 0x17 : 6;
    if (m == 1) {
        func_003153E0(b, x + 8, y - 1, 0x18, 0x18, a, k);
    }
    func_001B0250(func_0019D340(id), func_0019D310(id), x + 0x38, y + 3, k, k, col, 0x80, 16.0f,
                  16.0f);
    func_00315170(b, x + 0xBC, y + 1, -1, -1, k, id);
    if (lv >= 5) {
        D_0047C0B8[0] = 1;
    }
}

//@ func_002F3210 0x2F3210
static void func_002F3210(void *b, CpBuf *c, int x, int y, int z, int w, int h, int a, int k, int id,
                   int m, int sel) {
    func_002F2FE0(b, x, y, z, w, h, a, k, id, m, sel);
    func_001B1890(c, id, x + 0x20, y - 1, z, 0x14, 0x16, a, k, 0);
}

/* id is player pl's own item (GameState f43D0[pl]): through an int parameter the compare keeps
   the original's `xor rd, id, word` operand order (ScenePreBattle.c's pb_mine) */
static inline int t2ed_mine(int id, int pl) {
    return id == T2ED_GS->f43D0[pl].f0;
}

/* the list of the a620 kind (StateShop.c's D.a620: eight ids, the count at l[8]) under its
   message box; m = the player's own item (GameState f43D0[p]) */
//@ func_002F32D0 0x2F32D0
void func_002F32D0(CpBuf *buf, void *b, void *c, u8 s, u8 *l, int p) {
    u8 a;
    s16 r[4];
    char msg[256];
    int i;
    int d;
    int m;
    func_002EE250(buf, 8, 0x30, 0x60, 0x60, 0x80, 0);
    func_001475B0(D_00389158, msg, 0xA0, 0, 0);
    func_002EEBE0(buf, msg, 0x58, 0x6A, 0, 0x80, 0);
    W.busy = 0;
    for (i = 0; i < l[8]; i++) {
        int b1 = i == s;
        int b0 = t2ed_mine(l[i], p);
        d = !func_001B4EF0(&W.row[i], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_002F3210(b, c, r[0], r[1] + 1, 0, r[2], r[3], 0x80, 0, l[i], b0, b1);
    }
    m = t2ed_mine(l[s], p);
    d = !func_001B4EF0(&W.l138, r, &a, 0, 1.0f);
    W.busy = d || W.busy;
    func_002F0FC0(b, c, r[0], r[1], r[2], r[3], l[s], 0, m);
}

/* the same without the box (mode 8) */
//@ func_002F3540 0x2F3540
void func_002F3540(CpBuf *buf, void *b, void *c, u8 s, u8 *l, int p) {
    u8 a;
    s16 r[4];
    int i;
    int d;
    int m;
    W.busy = 0;
    for (i = 0; i < l[8]; i++) {
        int b1 = i == s;
        int b0 = t2ed_mine(l[i], p);
        d = !func_001B4EF0(&W.row[i], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_002F3210(b, c, r[0], r[1], 0, r[2], r[3], 0x80, 0, l[i], b0, b1);
    }
    m = t2ed_mine(l[s], p);
    d = !func_001B4EF0(&W.l138, r, &a, 0, 1.0f);
    W.busy = d || W.busy;
    func_002F0FC0(b, c, r[0], r[1], r[2], r[3], l[s], 0, m);
}
