#include "common.h"
#include "macros.h"           /* MIN; macros.h .. font.h: func_002C04C0 needs them */
#include "types.h"            /* (batch 117; func_002C04C0 in C since batch 261) */
#include "vu0.h"
#include "font.h"             /* func_001475B0 / 0x146630, D_0047C0A4 .. D_0047C0CC */
#include "ScenePreBattle.h"   /* D_005C5420 (batch 75) */
#include "tu_002BBF00.h"      /* D_005C4D40, func_002BC070 (batch 141) */
#include "tu_0030BFF0.h"      /* func_0030C740 (batch 219) */
#include "cmnparts.h"         /* func_001B0250 / 0x1B03C0 / 0x1AEA40 (func_002BE460, batch 287) */
#include "tu_0019D020.h"      /* func_0019D220 .. func_0019D370 (func_002BE460) */
#include "tu_0030B0B0.h"      /* func_0030B750 (func_002BE460) */

/* ---- types (batch 121) ---- */

/* interpolator of Bullet.c's func_001B4EF0 (= SceneTitle.h StLerp, ScenePreBattle.c PbLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} TbLerp;

/* a character's status block (GameChara + 4; StatePostBattle.c SpoStat) */
typedef struct {
    int f00;        /* +0x00 */
    int f04[7];     /* +0x04 */
    int exp;        /* +0x20 */
    u8 lv;          /* +0x24 level */
} TbStat;
/* types.h GameChara (0xEC) as this unit reads the snapshot */
typedef struct {
    u8 pad0[4];
    TbStat st;          /* 0x04 */
    u8 pad2C[0xC5 - 0x2C];
    u8 fC5[0x27];       /* 0xC5 per item kind: count in bits 0..6 */
} TbChara;
/* the two players' characters before the battle (D_004E235C = D_004DEAB0 + 0x38AC;
   StatePostBattle.c SpoSnap) */
typedef struct {
    TbChara c[2];
} TbSnap;

/* stage table record at D_00378680 + 0x1E60 (34 bytes; ScenePreBattle.c PbSt) */
typedef struct {
    u8 f0[4];
    u8 f4;          /* 0x4 name index (D_00381E00) */
    u8 pad5[0x22 - 5];
} TbSt;
typedef struct {
    u8 pad0[0x1E60];
    TbSt st[1];     /* 0x1E60 */
} TbTblSt;

/* D_00378680's chara rows (0x20 at +0x1550) seen as a struct: the row offset stays in the load's
   displacement (StatePostBattle.c's batch 83 note) */
typedef struct {
    u8 f0;
    u8 f1;          /* +0x1551 kind of the rank page (func_002C0190) */
    u8 pad2[0x1E];
} TbChRow;
typedef struct {
    u8 pad0[0x1550];
    TbChRow r[1];   /* 0x1550 */
} TbChTbl;

/* the message object of func_002C1E50 */
typedef struct {
    u8 pad0[0x1B4];
    void *f1B4;     /* 0x1B4 message */
} TbMsg;

/* .data templates of func_002BD6C0: the texel row of each kind, the texel corners */
typedef struct {
    int v[10];
} TbI10;
typedef struct {
    int v[5];
} TbI5;     /* (func_002BE460's value templates) */
typedef struct {
    int u, v;
} TbUV;
typedef struct {
    TbUV e[7];
} TbUV7;

/* 12-byte position records of a list (.data D_0036CCF0 / D_0036CD20; ScenePreBattle.c PbPos):
   x, y, the kind (index into D_0038E3A0) */
typedef struct {
    int x;
    int y;
    int k;
} TbPos;

/* a texel rectangle of texture 0x3F60 (.rodata D_0038E3A0, 16 bytes) */
typedef struct {
    int u;
    int v;
    int w;
    int h;
} TbRect;

/* an icon of texture 0x3EE5 in texels (0x10 high): records 0..9 by item kind, 10 and 11 the
   window's fixed ones (func_002BEE40) */
typedef struct {
    int u;              /* 0x0 */
    int v;              /* 0x4 */
    int w;              /* 0x8 */
} TbIcon; /* 0xC */

/* ScenePreBattle.c's PbList (ScenePreBattle.h has only the tag) as this unit reads it */
typedef struct {
    u8 id[8];       /* 0x0 */
    u8 n;           /* 0x8 */
} TbList;

/* the game state as a cast view (StateShop.c GS): offsets stay in the displacement */
#define TB_GS ((GameState *)&D_004DEAB0)

/* GS screen coordinates (ScenePreBattle.c PB_SY / PB_X / PB_Y) */
#define TB_SY(y) ((y) * 640 / 480 * 448 / 512)
#define TB_X(v) ((v) * 16 + 0x7000)
#define TB_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
/* the UV words of an icon's corners (func_002BEE40) */
#define TB_IUV0(r) SCE_GS_SET_UV((r)->u * 16 | 8, (r)->v * 16 | 8)
#define TB_IUV1(r) SCE_GS_SET_UV(((r)->w + (r)->u) * 16 | 8, ((r)->v + 0x10) * 16 | 8)

/* a count byte (bit 7 = flag) is new: not 0 and the flag clear (func_002BFA60) */
static inline int tb_new(u8 c) { if (c == 0) return 0; return (c & 0x80) == 0; }
/* grey c with alpha a, both u8 (`andi 0xFF` on each) */
static inline u64 tb_rgba(u8 c, u8 a) { return SCE_GS_SET_RGBAQ(c, c, c, a, 0x3F800000); }
/* kind i is marked for player p (bit 6 of the game list for player 1, bit 7 otherwise;
   tu_0023C8C0.c t23_mark) */
static inline int tb_mark(int p, int i) {
    if (p == 1) {
        return (TB_GS->l2E12[i] & 0x40) != 0;
    }
    return (TB_GS->l2E12[i] & 0x80) != 0;
}

/* font.c state: colour words and cell size (ScenePreBattle.c PB_COL / PB_CELL) */
#define TB_COL(c)                                                                       \
    D_0047C0A4[0] = c;                                                                  \
    D_0047C0A8[0] = c;                                                                  \
    D_0047C0AC[0] = c;                                                                  \
    D_0047C0B0[0] = c;
/* the same as volatile stores: MWCC drops a TB_COL whose words a later TB_COL overwrites with
   nothing in between; the original keeps both (func_002BE460's item block, then the bars) */
#define TB_COLV(c)                                                                      \
    *(volatile int *)D_0047C0A4 = c;                                                    \
    *(volatile int *)D_0047C0A8 = c;                                                    \
    *(volatile int *)D_0047C0AC = c;                                                    \
    *(volatile int *)D_0047C0B0 = c;
#define TB_CELL(w, h)                                                                   \
    D_0047C0C0[0] = w;                                                                  \
    D_0047C0C4[0] = h;

/* ---- data ---- */

/* func_002DA990: ScenePreBattle.h (batch 87) */
/* D_005C5420: ScenePreBattle.h (batch 75) */
/* D_005C4D40: tu_002BBF00.h (batch 141) */
extern u32 D_005C4D30[];        /* .bss step counter of the window animation */
extern TbLerp D_005C4AE4;       /* .bss interpolators */
extern TbLerp D_005C4B0C;
extern TbLerp D_005C4B20;
extern TbLerp D_005C4B84;
extern TbSnap D_004E235C;       /* .bss snapshot (StatePostBattle.c SpoSnap) */
extern u8 D_004C92A5[];         /* .bss */
extern TbPos D_0036CCF0[];      /* .data lists of func_002BCC40 */
extern TbPos D_0036CD20[];
extern const TbRect D_0038E3A0[];     /* .rodata texel rectangles (func_002BCC40, func_002BD0F0) */
extern u8 D_005C4D14[];         /* .bss the cursor's blink object (func_0030C1B0) */
extern const TbRect D_0038E440[2];    /* .rodata the two rectangles of texture 0x3F6E (func_002C1570) */
extern const TbIcon D_0038E470[12];   /* .rodata the icons of texture 0x3EE5 (func_002BEE40) */
extern TbLerp D_005C4C9C;       /* .bss interpolator (func_002C1570) */
extern TbLerp D_005C4A80;       /* .bss interpolators (func_002BDA50) */
extern TbLerp D_005C4A94;
extern TbLerp D_005C4B70;
extern TbPos D_003983F0[];      /* .rodata icon table {u, v, texture - 0x3F53} (6 users; ScenePreBattle.c
                                   reads it as its PbPos) */
extern TbPos D_0036CC40[];      /* .data lists of func_002BDFE0 (mode 1 / other) */
extern TbPos D_0036CC90[];
extern TbLerp D_005C4ABC;       /* .bss interpolators (func_002BDFE0) */
extern TbLerp D_005C4AD0;
extern TbLerp D_005C4AF8;
extern TbLerp D_005C4CD8;       /* .bss interpolator (func_002BFA60) */
extern TbLerp D_005C4C88;       /* .bss interpolator (func_002BC070) */
extern f32 D_005C4D2C[];        /* .bss angle (func_002C04C0; func_002BC070 clears it) */
extern char *D_003814F0[];      /* .rodata stage name table (by Info64.f04) */
/* D_0047C0B8: font.h (batch 171) */
extern int D_0036CD40[];        /* .data template (func_002BD6C0) */
extern int D_0036CD70[];        /* .data template (func_002BD6C0) */
extern int D_0036CBC0[][4][2];  /* .data positions, 4 per kind (func_002C0190) */
extern u8 D_0038E380[];         /* .rodata u8[7] tables (func_002C0190) */
extern u8 D_0038E387[];
extern u8 D_0038E38E[];
extern char D_0038E460[];       /* .rodata format */
extern char *D_00381E00[];      /* .rodata name table */
extern int D_0036CDB0[];        /* .data templates of func_002BE460 (10, 5, 10, 5 words) */
extern int D_0036CDE0[];
extern int D_0036CE00[];
extern int D_0036CE30[];
extern char *D_0037F7F0[];      /* .rodata record names (ScenePreBattle.c) */
/* D_0036D180 / 190 / 1A0 (the gradient bars): ScenePreBattle.h (batch 121) */

/* ---- other units ---- */

int func_001B4EF0(TbLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
/* func_002D17C0, func_002D1A40, func_002CFE10: ScenePreBattle.h (batch 121) */
void func_002CA5A0(int a, u8 r0, u8 r1, int p);
void func_002CAA70(int a, u8 r0, u8 r1, int p);
void func_002CAFD0(int a, u8 r0, u8 r1, int p);
/* func_002D6F20, func_002D0970, func_002D0070: ScenePreBattle.h (batch 129) */
/* func_0030C1B0, func_0030C330, func_0030CD00: types.h (batch 171) */
/* func_0030C740: tu_0030BFF0.h (batch 219) */
void func_0031B040(int a, int y, int b, u8 c, int d);          /* (asm; ScenePreBattle.c) */
int func_00311B60(int ch, int i);       /* tu_0030BFF0 (ScenePreBattle.c's view) */
int func_00310510(u8 ch, u8 i);         /* tu_0030BFF0 (ScenePreBattle.c's view) */
/* func_00310390, func_00318B50, func_0031A050, func_0031A8D0: types.h (batch 121) */

/* ---- this unit (all C since batch 287; the ones used above their definition) ---- */

static void func_002BCC40(TbPos *t, u8 n, int sel, int k);
static void func_002BD0F0(TbPos *t, u8 n, u8 *sel, int k, int *off);
struct T2CSrc;  /* the message window's sources (layout: at func_002C04C0 below) */
void func_002C04C0(int x, int y, int c, int d, int f, int e, int sel, struct T2CSrc *t, u8 p1, u8 p,
                   u8 unused, int skip);
static void func_002BE460(int x, int y, int w, int h, int k, int p, int f);
static void func_002BEE40(int x, int y, int z, int w, u8 a, int n);

/* ======================================================================= functions ==== */

/* kind k of player p's character grew in the battle (the snapshot's count < the count now; bit 7
   of the count bytes is a flag). The snapshot through a record pointer, the game state as a cast
   view, the count now read from the status block's base (`[0xC1 + k]` from GameChara + 4) */
//@ func_002BBF00 0x2BBF00
static int func_002BBF00(int p, int k)
{
    TbChara *s = &D_004E235C.c[p];
    int ch = TB_GS->pl[p].chara;
    u8 c = ((u8 *)&TB_GS->chara[ch].f04)[0xC1 + k] & ~0x80;
    return (s->fC5[k] & 0x7F) < (c & 0x7F);
}

/* the same for kind 0x28 */
//@ func_002BBF90 0x2BBF90
static int func_002BBF90(int p)
{
    TbChara *s = &D_004E235C.c[p];
    int ch = TB_GS->pl[p].chara;
    u8 c = TB_GS->chara[ch].fC5[0x28] & ~0x80;
    return (s->fC5[0x28] & 0x7F) < (c & 0x7F);
}

/* the battle's pick-ups of player p */
//@ func_002BC010 0x2BC010
static int func_002BC010(int p)
{
    int n = 0;
    int k;
    for (k = 0; k < 8; k++) {
        GsGet g = D_004DEAB0.f4480[k];
        if (g.f5 == p && D_004DEAB0.f4480[k].f5 != 2) {
            n++;
        }
    }
    return n;
}

/* interpolator commands (ScenePreBattle.c pb_at / pb_to): at = the current rect and alpha,
   time 0; to = the target rect, alpha and length */
static inline void tb_at(TbLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void tb_to(TbLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* the window set-up of step a (tu_0023C8C0.c): the step counter cleared, the interpolators of the
   windows that slide in (the cases in ascending order: the compare chain tests them from 20
   down), the sounds (func_002CDBF0) and the cursor blink; matched at the first compile in
   ScenePreBattle.c func_002CDBF0's form (batch 287) */
//@ func_002BC070 0x2bc070
void func_002BC070(int a)
{
    D_005C4D30[0] = 0;
    switch (a) {
    case 0:
        if (D_004E2DC0[0] != 2) {
            tb_at(&D_005C4AD0, 0x258, 0x34, 0, 0, 0x80);
            tb_to(&D_005C4AD0, 0x100, 0x34, 0, 0, 0x80, 0xA);
            tb_at(&D_005C4AF8, 0x200, 0x46, 0, 0, 0x80);
            tb_to(&D_005C4AF8, 0xC4, 0x46, 0, 0, 0x80, 0xA);
        }
        tb_at(&D_005C4A80, 0x10, -0x28, 0xD8, 0x28, 0x80);
        tb_to(&D_005C4A80, 0x10, 8, 0xD8, 0x28, 0x80, 0xA);
        tb_at(&D_005C4ABC, 0x200, 0x4E, 0xA0, 0, 0x80);
        tb_to(&D_005C4ABC, 0x14A, 0x4E, 0xA0, 0, 0x80, 0xA);
        tb_at(&D_005C4AE4, 0x200, 0x144, 0, 0, 0x80);
        tb_to(&D_005C4AE4, 0xFC, 0x144, 0, 0, 0x80, 0xA);
        tb_at(&D_005C4B20, 0x200, 0x4E, 0x100, 0xC0, 0x80);
        tb_to(&D_005C4B20, 0xF8, 0x4E, 0x100, 0xC0, 0x80, 0xA);
        tb_at(&D_005C4B0C, 0x200, 0x110, 0x160, 0x34, 0x80);
        tb_to(&D_005C4B0C, 0x98, 0x110, 0x160, 0x34, 0x80, 0xA);
        func_0030C190((TbfBlink *)D_005C4D14, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 1:
        if (D_004E2DC0[0] != 2) {
            tb_at(&D_005C4AD0, 0x258, 0x34, 0, 0, 0x80);
            tb_to(&D_005C4AD0, 0x100, 0x34, 0, 0, 0x80, 0xA);
            tb_at(&D_005C4AF8, 0x200, 0x46, 0, 0, 0x80);
            tb_to(&D_005C4AF8, 0xC4, 0x46, 0, 0, 0x80, 0xA);
        }
        tb_at(&D_005C4AE4, 0x200, 0x144, 0, 0, 0x80);
        tb_to(&D_005C4AE4, 0xFC, 0x144, 0, 0, 0x80, 0xA);
        tb_at(&D_005C4ABC, 0x200, 0x4E, 0xA0, 0, 0x80);
        tb_to(&D_005C4ABC, 0x14A, 0x4E, 0xA0, 0, 0x80, 0xA);
        tb_at(&D_005C4B20, 0x200, 0x4E, 0x100, 0xC0, 0x80);
        tb_to(&D_005C4B20, 0xF8, 0x4E, 0x100, 0xC0, 0x80, 0xA);
        func_0030C190((TbfBlink *)D_005C4D14, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 3:
        tb_at(&D_005C4B84, 0x200, 0x4E, 0, 0, 0x80);
        tb_to(&D_005C4B84, 0xF4, 0x4E, 0x104, 0xFC, 0x80, 0xA);
        break;
    case 5:
        func_002CDBF0(8);
        tb_at(&D_005C4CD8, 0x200, 0x20, 0, 0, 0x80);
        tb_to(&D_005C4CD8, 0x184, 0x20, 0, 0, 0x80, 0xA);
        func_0030C190((TbfBlink *)D_005C4D14, 1.0f, 0x40, 0x40, 0, 0);
        func_0030C190((TbfBlink *)D_005C4D14, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 7:
        tb_at(&D_005C4C88, 0x100, 0x128, 0, 0, 0x80);
        tb_to(&D_005C4C88, 0x20, 0xF8, 0x1C0, 0x60, 0x80, 0xA);
        func_002CDBF0(0x12);
        break;
    case 9:
        func_002CDBF0(0x14);
        break;
    case 11:
        D_005C4D2C[0] = 0.0f;
        tb_at(&D_005C4C9C, 0x100, 0x11E, 0, 0, 0x80);
        tb_to(&D_005C4C9C, 0x1C, 0xE2, 0x1CA, 0x78, 0x80, 0xA);
        func_0030C190((TbfBlink *)D_005C4D14, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 13:
        func_002CDBF0(0x16);
        break;
    case 15:
        func_002CDBF0(0x18);
        break;
    case 17:
        func_002CDBF0(0x1A);
        break;
    case 19:
        func_0030C190((TbfBlink *)D_005C4D14, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 20:
        tb_at(&D_005C4A94, 0x70, -0x18, 0x88, 0x18, 0x80);
        tb_to(&D_005C4A94, 0x70, 0x1A, 0x88, 0x18, 0x80, 0xA);
        tb_at(&D_005C4B70, -0x88, 0x2B, 0x88, 0x18, 0x80);
        tb_to(&D_005C4B70, 0x10, 0x2B, 0x88, 0x18, 0x80, 0xA);
        break;
    }
}

//@ func_002BCAC0 0x2BCAC0
void func_002BCAC0(void)
{
    u64 *p;
    func_002D17C0(&D_0036D180);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
    p[3] = 0x43;                        /* ALPHA_2 */
    func_00105490(p);
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F63), 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F63);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(0x1708, 0xB08);
    p[7] = SCE_GS_SET_UV(0x1CF8, 0x10F8);
    p[6] = SCE_GS_SET_XYZ(TB_X(0xD), TB_Y(0x39), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(TB_X(0xA6), TB_Y(0xEC), 0xFFFE);
    func_00105AE0(p);
    func_002D1A40();
    func_002D17C0(&D_0036D190);
    func_002D17C0(&D_0036D1A0);
}

/* the cursor bar at entry sel, then the n entries of list t (texel rectangles of texture
   0x3F60), each sliding in from x = -160 two frames after the one before it, entry sel at full
   brightness (ScenePreBattle.c's PB_SLIDE with the texture of this unit). The ALPHA packet in
   its own variable g: with p reused, the loop's p took s2 and the i * 2 IV s3 (swapped) */
//@ func_002BCC40 0x2bcc40
static void func_002BCC40(TbPos *t, u8 n, int sel, int k)
{
    int i;
    u64 *g = func_001051D0();
    g[2] = 0x44 | ((u64)0x80 << 32);
    g[3] = 0x43;
    func_00105310(g, k);    func_0030CD00(-0x3C, t[(u8)sel].y - 2, 0x100, 0x1C, 0, func_0030C1B0(D_005C4D14));
    for (i = 0; i < n; i++) {
        f32 s;
        u8 a;
        f32 v;
        int x;
        TbPos *q = &t[i];
        u64 *p;        s = (i == (u8)sel) ? 1.0f : 0.45f;
        a = 128.0f * s;
        v = -160.0f + (160.0f + q->x) / 10.0f * (f32)(D_005C4D30[0] - i * 2);
        v = (q->x > v) ? v : q->x;
        x = v;
        p = func_00105980(func_00107040(D_004E3078[0], 0x3F60), 0);
        p[3] = func_00107040(D_004E3078[0], 0x3F60);
        p[4] = SCE_GS_SET_RGBAQ(a, a, a, 0x80, 0x3F800000);
        p[5] = SCE_GS_SET_UV(D_0038E3A0[q->k].u << 4 | 8, D_0038E3A0[q->k].v << 4 | 8);
        p[7] = SCE_GS_SET_UV((D_0038E3A0[q->k].w - 1 + D_0038E3A0[q->k].u) << 4 | 8, (D_0038E3A0[q->k].h - 1 + D_0038E3A0[q->k].v) << 4 | 8);
        p[6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(TB_SY(q->y)), 0xFFFE);
        p[8] = SCE_GS_SET_XYZ(TB_X(x + D_0038E3A0[q->k].w), TB_Y(TB_SY(q->y + D_0038E3A0[q->k].h)), 0xFFFE);
        func_00105A20(p, k);
    }
}

/* the two-selection sibling of func_002BCC40: the ALPHA packet, two cursor bars (func_0030C330 for
   sel[0] / sel[1], each dark while off[j] is set; ScenePreBattle.c's func_002D9870 draws the same
   pair), then the sliding entries; an entry of kind 6 is bright when it is sel[0], the others when
   they are sel[0] or sel[1]. `opt_dead_assignments off`: the original keeps the u8 move of `a` at
   the end of each arm (plain C sinks the two identical moves into the join; 7 bad) */
#pragma push
#pragma opt_dead_assignments off
//@ func_002BD0F0 0x2BD0F0
static void func_002BD0F0(TbPos *t, u8 n, u8 *sel, int k, int *off)
{
    int i;
    u8 b;
    u8 c;
    u64 *g = func_001051D0();
    g[2] = 0x44 | ((u64)0x80 << 32);
    g[3] = 0x43;
    func_00105310(g, k);
    b = func_0030C1B0(D_005C4D14);
    c = off[0] ? 0 : b;
    func_0030C330(-0x3C, t[sel[0]].y - 2, 0x100, 0x1C, 0, 0x9E, t[sel[0]].y, 0, c);
    c = off[1] ? 0 : b;
    func_0030C330(-0x3C, t[sel[1]].y - 2, 0x100, 0x1C, 1, 0xBE, t[sel[1]].y, 0, c);
    for (i = 0; i < n; i++) {
        f32 s;
        u8 a;
        f32 v;
        int x;
        TbPos *q = &t[i];
        u64 *p;
        if (q->k == 6) {
            s = (i == sel[0]) ? 1.0f : 0.45f;
            a = 128.0f * s;
        } else {
            s = (i == sel[0] || i == sel[1]) ? 1.0f : 0.45f;
            a = 128.0f * s;
        }
        v = -160.0f + (160.0f + q->x) / 10.0f * (f32)(D_005C4D30[0] - i * 2);
        v = (q->x > v) ? v : q->x;
        x = v;
        p = func_00105980(func_00107040(D_004E3078[0], 0x3F60), 0);
        p[3] = func_00107040(D_004E3078[0], 0x3F60);
        p[4] = SCE_GS_SET_RGBAQ(a, a, a, 0x80, 0x3F800000);
        p[5] = SCE_GS_SET_UV(D_0038E3A0[q->k].u << 4 | 8, D_0038E3A0[q->k].v << 4 | 8);
        p[7] = SCE_GS_SET_UV((D_0038E3A0[q->k].w - 1 + D_0038E3A0[q->k].u) << 4 | 8, (D_0038E3A0[q->k].h - 1 + D_0038E3A0[q->k].v) << 4 | 8);
        p[6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(TB_SY(q->y)), 0xFFFE);
        p[8] = SCE_GS_SET_XYZ(TB_X(x + D_0038E3A0[q->k].w), TB_Y(TB_SY(q->y + D_0038E3A0[q->k].h)), 0xFFFE);
        func_00105A20(p, k);
    }
}
#pragma pop

/* one icon of texture 0x3F53: the texel corner of kind sel[i] */
//@ func_002BD6C0 0x2bd6c0
static void func_002BD6C0(int x, int y, int z, int w, int h, int k, int i, int alpha)
{
    TbI10 sel = *(TbI10 *)D_0036CD40;
    TbUV7 uv = *(TbUV7 *)D_0036CD70;
    u64 *p = func_001051D0();
        int u;
        int v;
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F53), 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F53);
        v = uv.e[(u8)sel.v[i]].v;
        u = uv.e[(u8)sel.v[i]].u;
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha & 0xFF, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((u + 0x87) << 4 | 8, (v + 0x17) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(TB_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(TB_X(w + x), TB_Y(TB_SY(h + y)), 0xFFFE - z);
    func_00105A20(p, k);
}

/* the round banner: the 0x3F75 frame at its interpolator's place (func_0031B040 in game mode
   2), with 0 < k < 10 the round icon k (func_002BD6C0) and with flag 2 of D_004E2F70 the icon c
   of D_003983F0 (ScenePreBattle.c func_002D13E0's sprite). The corners read into locals before
   the first packet store, the icon's in the order y, v, x, u */
//@ func_002BDA50 0x2bda50
void func_002BDA50(int k, int c)
{
    u8 al;
    s16 r[4];
    u64 *p;
    D_005C4D40[0] = !func_001B4EF0(&D_005C4A80, r, &al, 0, 1.0f);
    if (D_004E2DC0[0] != 2) {
        p = func_00105980(func_00107040(D_004E3078[0], 0x3F75), 0);
        p[3] = func_00107040(D_004E3078[0], 0x3F75);
        {
            int h = r[3];
            int w = r[2];
            int y = r[1];
            int x = r[0];
            p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            p[5] = SCE_GS_SET_UV(8, 0x1D88);
            p[7] = SCE_GS_SET_UV(0xD78, 0x1FF8);
            p[6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(TB_SY(y)), 0xFFFE);
            p[8] = SCE_GS_SET_XYZ(TB_X(w + x), TB_Y(TB_SY(h + y)), 0xFFFE);
        }
        func_00105A20(p, 0);
    } else {
        func_0031B040(r[0], r[1], 0, 0x80, 0);
    }
    if (k > 0 && k < 10) {
        D_005C4D40[0] = !func_001B4EF0(&D_005C4A94, r, &al, 0, 1.0f) || D_005C4D40[0];
        func_002BD6C0(r[0], r[1], 0, r[2], r[3], 0, k, 0x80);
        if (D_004E2F70[0] & 2) {
            {
                int t = D_003983F0[c].k + 0x3F53;
                p = func_00105980(func_00107040(D_004E3078[0], t), 0);
                p[3] = func_00107040(D_004E3078[0], t);
            }
            D_005C4D40[0] = !func_001B4EF0(&D_005C4B70, r, &al, 0, 1.0f) || D_005C4D40[0];
            {
                int y = r[1];
                int v = D_003983F0[c].y;
                int x = r[0];
                int u = D_003983F0[c].x;
                p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
                p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
                p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
                p[6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(TB_SY(y)), 0xFFFE);
                p[8] = SCE_GS_SET_XYZ(TB_X(x + 0x20), TB_Y(TB_SY(y + 0x18)), 0xFFFE);
            }
            func_00105A20(p, 0);
        }
    }
}

/* the side page of the pre-battle screen: the list l (when it has entries), the sliding entry
   list (D_0036CC40 in restore mode, else D_0036CC90; func_002BD0F0 when D_004E2F70 bit 2 is set),
   the gauge, the team, the stage name centred over the team, the strength bar. D_005C4D40 =
   any interpolator still moving. The x of the name as a two-definition local (`x = r[0]; x = x
   - w;`: the result stays in r[0]'s register, a1), the stage record through a block-local
   pointer, the mode tests through D_004DEAB0.f4310 (stg_cur() reads D_004E2DC0) */
//@ func_002BDFE0 0x2bdfe0
void func_002BDFE0(u8 *sel, struct PbList *l, struct PbTeam *t, int *p)
{
    u8 a;
    s16 r[4];
    u8 buf[0x100];
    u32 c;
    u8 n;
    int w;
    int st;
    int x;
    if (((TbList *)l)->n > 0) {
        int d = !func_001B4EF0(&D_005C4ABC, r, &a, 0, 1.0f);
        D_005C4D40[0] = !d;
        func_002D6F20(r[0], r[1], 0, r[2], a, 0, l, 0, d);
    }
    if (D_004E2F7C[0] == 1) {
        c = D_005C4D30[0];
        n = MIN((c >> 1) + 1, 6);
        if (c < 0x18) {
            D_005C4D30[0]++;
        }
        if (D_004E2F70[0] & 2) {
            func_002BD0F0(D_0036CC40, n, sel, 0, p);
        } else {
            func_002BCC40(D_0036CC40, n, sel[0], 0);
        }
    } else {
        c = D_005C4D30[0];
        n = MIN((c >> 1) + 1, 7);
        if (c < 0x18) {
            D_005C4D30[0]++;
        }
        if (D_004E2F70[0] & 2) {
            func_002BD0F0(D_0036CC90, n, sel, 0, p);
        } else {
            func_002BCC40(D_0036CC90, n, sel[0], 0);
        }
    }
    D_005C4D40[0] = !func_001B4EF0(&D_005C4AE4, r, &a, 0, 1.0f) || D_005C4D40[0];
    func_002CFE10(r[0], r[1], 0, 0, a);
    D_005C4D40[0] = !func_001B4EF0(&D_005C4AD0, r, &a, 0, 1.0f) || D_005C4D40[0];
    func_002D0970(r[0], r[1], 0, 0, a, t);
    st = stg_cur();
    if (D_004DEAB0.f4310 == 2) {
        st = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        st = 0x55;
    }
    {
        Info64 *ri = &D_004C7844[0][st];
        func_00120C98(buf, D_003814F0[ri->f04]);
    }
    w = func_001471D0(buf, NULL, NULL) / 2;
    x = r[0];
    x = x - w;
    D_0047C0B8[0] = 3;
    TB_COL(6)
    TB_CELL(16.0f, 16.0f)
    func_00146630(buf, x, r[1] - 0x16, 0, NULL);
    TB_CELL(16.0f, 16.0f)
    TB_COL(5)
    D_0047C0B8[0] = 1;
    D_005C4D40[0] = !func_001B4EF0(&D_005C4AF8, r, &a, 0, 1.0f) || D_005C4D40[0];
    func_002D0070(r[0], r[1], 0);
}

/* player p's character page in the window (x, y, w, h) at alpha k (f != 0: only the window):
   the name, the character's emblem (a cmnparts object), ten labels, the level and the second
   value (colour 1 when func_00311B60 says so), the title, a rule, the selected item's name, the
   player's own item (f43D0), the first marked kind of the game list (bit 6 / 7 by player), five
   value bars with their numbers from the second on. ScenePreBattle.c func_002D6170 /
   func_002D6610's form; matched in 7 runs: the early return (with `if (f == 0) { ... }` a
   padding nop before the epilogue), `for (i = 0, sel = 0x10; ...)` (sel = 0x10 as a statement
   before the loop sets its constant one slot early), the TB_COL(5) before the bars as volatile
   stores (else MWCC drops the item block's last TB_COL(5)), lv read before e */
//@ func_002BE460 0x2be460
static void func_002BE460(int x, int y, int w, int h, int k, int p, int f)
{
    TbI10 lb = *(TbI10 *)D_0036CDB0;
    TbI5 vi = *(TbI5 *)D_0036CDE0;
    TbI10 ly = *(TbI10 *)D_0036CE00;
    TbI5 vy = *(TbI5 *)D_0036CE30;
    int ch = TB_GS->pl[p].chara;
    int sel;
    GcItem it;
    u8 buf[0x80];
    CpObj *o;
    int i;
    u8 lv;
    int e;
    int col;
    int c;
    int m;
    for (i = 0, sel = 0x10; i < 3; i++) {
        if (tb_mark(p, i) == 1) {
            sel = (u8)(D_004E18C2[i] & ~0xC0);
            break;
        }
    }
    func_0030DBC0(x, y, 0, w, h, 0x80, k);
    if (f != 0) {
        return;
    }
    func_001B0250(func_0019D220(ch), func_0019D1E0(ch), x + 0x10, y + 0xC, 0, k, 6, 0x80, 20.0f, 20.0f);
    o = func_001AEA40(x + 0xB0, y + 0x10, 0, 0x3C, 0x44, 0x80, 0, 1);
    func_001AF1F0(o, func_0030C2E0(ch), 1);
    func_001AF930(o, 0);
    for (i = 0; i < 10; i++) {
        func_0031DC50(lb.v[i], x + 0x10, y + ly.v[i], 0, k, 0x80);
    }
    lv = TB_GS->chara[ch].f28 + 1;
    e = TB_GS->chara[ch].f24;
    col = func_00311B60(ch, 9) ? 1 : 6;
    func_00120820(buf, D_0038E460, lv);
    func_0030B420(buf, x + 0x46, y + 0x28, k, 0, col, 16.0f);
    col = func_00311B60(ch, 8) ? 1 : 6;
    func_00120820(buf, D_0038E460, e);
    func_0030B420(buf, x + 0x46, y + 0x3A, k, 0, col, 16.0f);
    func_00120C98(buf, func_0019D370(ch));
    TB_COL(6)
    TB_CELL(16.0f, 16.0f)
    func_00146F10(buf, x + 0x46, y + 0x5C, 0xAE, 0x10, k, 0);
    TB_CELL(16.0f, 16.0f)
    TB_COL(5)
    func_00310390(x + 0x10, y + 0xBF, 0, w - 0x20, 8, 0x80, k);
    it = TB_GS->chara[ch].r[TB_GS->chara[ch].fC4];
    c = it.id;
    m = c % 4;
    if ((u8)m >= 3) {
        func_0030B750(D_0037F7F0[c], x + 0x5C, y + 0xC4, 0x98, k, 0, 16.0f);
    } else {
        TB_COL(6)
        TB_CELL(16.0f, 16.0f)
        func_00146F10(D_0037F7F0[c], x + 0x5C, y + 0xC4, 0x98, 0x10, k, 0);
        TB_CELL(16.0f, 16.0f)
        TB_COL(5)
    }
    {
        int id = TB_GS->f43D0[p].f0;
        if (id < 0x36) {
            u8 *t = D_00378680 + id * 12;
            if (t[0x1891] >= 5) {
                func_001B03C0(func_0019D340(id), func_0019D310(id), x + 0x5C, y + 0xD7, 0, k,
                              0x17, 0x16, 0x80, 16.0f, 16.0f);
            } else {
                func_001B0250(func_0019D340(id), func_0019D310(id), x + 0x5C, y + 0xD7, 0, k,
                              6, 0x80, 16.0f, 16.0f);
            }
        }
    }
    if (sel < 0x10 && D_004E2DC0[0] != 2) {
        u8 *t = D_00378680 + sel * 2;
        if (t[0x1D07] >= 4) {
            func_0030B750(D_0037FAE0[sel], x + 0x5C, y + 0xE8, 0x98, k, 0, 16.0f);
        } else {
            TB_COL(6)
            TB_CELL(16.0f, 16.0f)
            func_00146F10(D_0037FAE0[sel], x + 0x5C, y + 0xE8, 0x98, 0x10, k, 0);
            TB_CELL(16.0f, 16.0f)
            TB_COL(5)
        }
    }
    TB_COLV(5)
    for (i = 4; i < 9; i++) {
        f32 v = func_00310BC0(ch, vi.v[i - 4]);
        func_001ADFA0(x + 0x46, y + vy.v[i - 4], 0, i, 0, 0x60, k, v, 0.0f, 1.0f);
        if (i != 4) {
            col = func_00311B60(ch, vi.v[i - 4]) ? 1 : 6;
            func_00120820(buf, D_0038E460, func_00310510(ch, vi.v[i - 4]));
            func_0030B610(buf, x + 0xD4, y + vy.v[i - 4] - 3, k, 0, col, 14.0f);
        }
    }
}

//@ func_002BEDC0 0x2BEDC0
void func_002BEDC0(int k)
{
    s16 r[4];
    u8 a;
    int done = !func_001B4EF0(&D_005C4B84, r, &a, 0, 1.0f);
    func_002BE460(r[0], r[1], r[2], r[3], 0, k, done);
    D_005C4D40[0] = !done;
}

/* the item window's three icons of texture 0x3EE5 (records of D_0038E470: 11 at x, 10 at
   x + 0x4D, kind n's at x + 0x5E; 0x10 texels high, drawn 1.2 times as wide), then for n != 0
   the same three once more additively with alpha a. Batch 245 (3 runs): the right edge of each
   sprite in an int local assigned just before its XYZ word (as a plain expression, or assigned
   earlier, the `or` of the word takes its operands in the other order and two saved registers
   swap) */
//@ func_002BEE40 0x2BEE40
static void func_002BEE40(int x, int y, int z, int w, u8 a, int n)
{
    u64 *p[3];
    u64 *q;
    int i;
    int x0;
    int x1;
    int x2;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(func_00107040(D_004E3070[0], 0x3EE5), 0);
        p[i][3] = func_00107040(D_004E3070[0], 0x3EE5);
    }
    p[0][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[0][5] = TB_IUV0(&D_0038E470[11]);
    p[0][7] = TB_IUV1(&D_0038E470[11]);
    p[0][6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(y), 0xFFFE - z);
    x0 = (int)(1.2f * D_0038E470[11].w) + x;
    p[0][8] = SCE_GS_SET_XYZ(TB_X(x0), TB_Y(y + 0x13), 0xFFFE - z);
    p[1][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[1][5] = TB_IUV0(&D_0038E470[10]);
    p[1][7] = TB_IUV1(&D_0038E470[10]);
    p[1][6] = SCE_GS_SET_XYZ(TB_X(x + 0x4D), TB_Y(y), 0xFFFE - z);
    x1 = (int)(1.2f * D_0038E470[10].w) + (x + 0x4D);
    p[1][8] = SCE_GS_SET_XYZ(TB_X(x1), TB_Y(y + 0x13), 0xFFFE - z);
    p[2][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[2][5] = TB_IUV0(&D_0038E470[n]);
    p[2][7] = TB_IUV1(&D_0038E470[n]);
    p[2][6] = SCE_GS_SET_XYZ(TB_X(x + 0x5E), TB_Y(y + 2), 0xFFFE - z);
    x2 = x + 0x5E + (int)(1.2f * D_0038E470[n].w);
    p[2][8] = SCE_GS_SET_XYZ(TB_X(x2), TB_Y(y + 0x15), 0xFFFE - z);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], w);
    }
    if (n != 0) {
        q = func_001051D0();
        q[2] = 0x48;                    /* ALPHA (0, 2, 0, 1): additive */
        q[3] = 0x43;
        func_00105310(q, w);
        for (i = 0; i < 3; i++) {
            p[i] = func_00105980(func_00107040(D_004E3070[0], 0x3EE5), 0);
            p[i][3] = func_00107040(D_004E3070[0], 0x3EE5);
        }
        p[0][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[0][5] = TB_IUV0(&D_0038E470[11]);
        p[0][7] = TB_IUV1(&D_0038E470[11]);
        p[0][6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(y), 0xFFFE - z);
        p[0][8] = SCE_GS_SET_XYZ(TB_X(x0), TB_Y(y + 0x13), 0xFFFE - z);
        p[1][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[1][5] = TB_IUV0(&D_0038E470[10]);
        p[1][7] = TB_IUV1(&D_0038E470[10]);
        p[1][6] = SCE_GS_SET_XYZ(TB_X(x + 0x4D), TB_Y(y), 0xFFFE - z);
        p[1][8] = SCE_GS_SET_XYZ(TB_X(x1), TB_Y(y + 0x13), 0xFFFE - z);
        p[2][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[2][5] = TB_IUV0(&D_0038E470[n]);
        p[2][7] = TB_IUV1(&D_0038E470[n]);
        p[2][6] = SCE_GS_SET_XYZ(TB_X(x + 0x5E), TB_Y(y + 2), 0xFFFE - z);
        p[2][8] = SCE_GS_SET_XYZ(TB_X(x2), TB_Y(y + 0x15), 0xFFFE - z);
        for (i = 0; i < 3; i++) {
            func_00105A20(p[i], w);
        }
        q = func_001051D0();
        q[2] = 0x44 | ((u64)0x80 << 32);
        q[3] = 0x43;
        func_00105310(q, w);
    }
}

/* a glow sprite of texture 0x3F7C: drawn normally, then once more additively */
//@ func_002BF6C0 0x2BF6C0
static void func_002BF6C0(int x, int y, int z, int w, int alpha, int k)
{
    u64 *p = func_00105980(func_00107040(D_004E3078[0], 0x3F7C), 0);
    u64 *q;
    u64 c;
    p[3] = func_00107040(D_004E3078[0], 0x3F7C);
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha & 0xFF, 0x3F800000);
    p[4] = c;
    p[5] = SCE_GS_SET_UV(0xE08, 0x308);
    p[7] = SCE_GS_SET_UV(0xFF8, 0x3F8);
    p[6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(TB_SY(y)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(TB_X(x + 0x20), TB_Y(TB_SY(y + 0x10)), 0xFFFE);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    func_00105A20(p, k);
    q = func_001051D0();
    q[2] = 0x48;                        /* ALPHA (0, 2, 0, 1): additive */
    q[3] = 0x43;
    func_00105310(q, k);
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F7C), 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F7C);
    p[4] = c;
    p[5] = SCE_GS_SET_UV(0xE08, 0x308);
    p[7] = SCE_GS_SET_UV(0xFF8, 0x3F8);
    p[6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(TB_SY(y)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(TB_X(x + 0x20), TB_Y(TB_SY(y + 0x10)), 0xFFFE);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (u8)alpha, 0x3F800000);
    func_00105A20(p, k);
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);
    q[3] = 0x43;
    func_00105310(q, k);
}

#pragma push
#pragma opt_loop_invariants off
/* player p's page of new items: the window (func_002BEE40), then the kind-0x28 cell if it grew
   and a 4 x 10 grid of cells (one texture per column) for the kinds that grew; each cell is grey
   0x80 when its count byte is new (tb_new), else 0x4A, with a glow sprite (func_002BF6C0).
   `opt_loop_invariants off`: the original computes x * 16 / x - 0xD again in the inner loop;
   (int) of u32 x / y keeps y * 640 from being strength-reduced (guide section 6 "Loop pragmas
   as plain C" (B)); `(int)a` = the sign-extended alpha of the first RGBAQ */
//@ func_002BFA60 0x2BFA60
void func_002BFA60(int p, u8 side)
{
    s16 r[4];
    u8 a;
    int ch;
    int d;
    u64 *g;
    u64 *q;
    GameChara *t;
    int j;
    int i;
    int k;
    u32 x;
    u32 y;
    ch = TB_GS->pl[p].chara;
    func_002DA280(ch, side);
    D_005C4D40[0] = D_005C5420[0];
    d = !func_001B4EF0(&D_005C4CD8, r, &a, 0, 1.0f);
    a = func_0030C1B0(D_005C4D14);
    func_002BEE40(r[0], r[1], 0, 0, a, func_002BC010(p));
    D_005C4D40[0] = D_005C5420[0] || d;
    if (d) {
        return;
    }
    if (func_002BBF90(p)) {
        g = func_001051D0();
        g[2] = 0x48;
        g[3] = 0x43;
        func_00105310(g, 0);
        q = func_00105980(func_00107040(D_004E3078[0], 0x3F67), 0);
        q[3] = func_00107040(D_004E3078[0], 0x3F67);
        q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);
        q[5] = SCE_GS_SET_UV(0x1008, 0xC08);
        q[7] = SCE_GS_SET_UV(0x16F8, 0xD38);
        q[6] = SCE_GS_SET_XYZ(TB_X(0x14), TB_Y(TB_SY(0x63)), 0xFFFE);
        q[8] = SCE_GS_SET_XYZ(TB_X(0x14 + 0x70), TB_Y(TB_SY(0x63 + 0x14)), 0xFFFE);
        q[4] = tb_rgba(tb_new(TB_GS->chara[ch].fC5[0x28]) == 1 ? 0x80 : 0x4A, a);
        func_00105A20(q, 0);
        g = func_001051D0();
        g[2] = 0x44 | ((u64)0x80 << 32);
        g[3] = 0x43;
        func_00105310(g, 0);
        func_002BF6C0(0x14 - 0xD, 0x63 + 3, 0x20, 0x10, a, 0);
    }
    for (j = 0, t = &TB_GS->chara[ch], k = 0, x = 0x14; j < 4; j++, k += 10, x += 0x78) {
        for (i = 0, y = 0x90; i < 10; y += 0x14, i++) {
            if (func_002BBF00(p, i + k)) {
                g = func_001051D0();
                g[2] = 0x48;
                g[3] = 0x43;
                func_00105310(g, 0);
                switch (j) {
                case 0:
                    q = func_00105980(func_00107040(D_004E3078[0], 0x3F65), 0);
                    q[3] = func_00107040(D_004E3078[0], 0x3F65);
                    break;
                case 1:
                    q = func_00105980(func_00107040(D_004E3078[0], 0x3F69), 0);
                    q[3] = func_00107040(D_004E3078[0], 0x3F69);
                    break;
                case 2:
                    q = func_00105980(func_00107040(D_004E3078[0], 0x3F68), 0);
                    q[3] = func_00107040(D_004E3078[0], 0x3F68);
                    break;
                case 3:
                    q = func_00105980(func_00107040(D_004E3078[0], 0x3F66), 0);
                    q[3] = func_00107040(D_004E3078[0], 0x3F66);
                    break;
                }
                q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);
                q[5] = SCE_GS_SET_UV(0x1008, 0xC08);
                q[7] = SCE_GS_SET_UV(0x16F8, 0xD38);
                q[6] = SCE_GS_SET_XYZ(TB_X((int)x), TB_Y(TB_SY((int)y)), 0xFFFE);
                q[8] = SCE_GS_SET_XYZ(TB_X((int)x + 0x70), TB_Y(TB_SY((int)y + 0x14)), 0xFFFE);
                q[4] = tb_rgba(tb_new(t->fC5[k + i]) == 1 ? 0x80 : 0x4A, a);
                func_00105A20(q, 0);
                g = func_001051D0();
                g[2] = 0x44 | ((u64)0x80 << 32);
                g[3] = 0x43;
                func_00105310(g, 0);
                func_002BF6C0((int)x - 0xD, (int)y + 3, 0x20, 0x10, a, 1);
            }
        }
    }
}
#pragma pop

/* the rank page of player p: the rank before / now (level / 3, at most 6) by the character's
   kind (D_00378680 chara row byte 0x1551) */
//@ func_002C0190 0x2C0190
void func_002C0190(int p)
{
    TbStat *o = &D_004E235C.c[p].st;
    int t;
    u8 a;
    u8 b;
    int ch;
    u8 kind;
    int (*pos)[2];
    int i;
    u8 q;
    int c;
    ch = TB_GS->pl[p].chara;
    q = TB_GS->chara[ch].f28 / 3;
    a = q > 6 ? 6 : q;
    c = ((TbChTbl *)D_00378680)->r[ch].f1;
    q = o->lv / 3;
    b = q > 6 ? 6 : q;
    kind = c;
    D_005C5420[0] = 0;
    switch (kind) {
    case 1:
        if (D_0038E380[a] < 10) {
            func_0031A050(0, 0, D_0038E380[a], 0, 0, 0x80);
            t = 0;
        } else {
            func_0031A050(0, 0, D_0038E380[a], 0, 1, 0x80);
            t = 1;
        }
        func_002CA5A0(0, a, b, p);
        break;
    case 0:
        func_0031A050(0, 0, D_0038E387[a], 0, 2, 0x80);
        func_002CAA70(0, a, b, p);
        t = 2;
        break;
    case 2:
        func_0031A050(0, 0, D_0038E38E[a], 0, 3, 0x80);
        func_002CAFD0(0, a, b, p);
        t = 3;
        break;
    }
    pos = D_0036CBC0[t];
    for (i = 0; i < 4; i++, pos++) {
        func_0031DC50(i + 0x1D, (*pos)[0], (*pos)[1], 0, 0, 0x80);
    }
    func_0031A8D0(0, 0, 0x80, 0, ch, t);
    func_00318B50(0xE0, 0x38, 0, 0x80, 0, kind);
    D_005C4D40[0] = 0;
}

//@ func_002C0460 0x2C0460
void func_002C0460(struct PbSide *s, void *unused, int p2)
{
    func_002DA820(s, unused, p2);
    D_005C4D40[0] = D_005C5420[0];
}

//@ func_002C0490 0x2c0490
void func_002C0490(int p0, u8 p1, u8 p2, u8 p3, int p4, struct PbTeam *t) {
    func_002DA990(p0, p1, p2, p3, p4, t);
    D_005C4D40[0] = D_005C5420[0];
}

/* func_002C04C0 - MATCH: the form `direct` below inside `#pragma opt_optimizecontrolflow off`
 * (found by batch 277's pragma sweep, applied in batch 261; the pragma keeps loop 2's close as
 * the original has it). History of the parked attempt (batch 117, harness: 98.9%):
 * Draws the pre-battle message window: the frame, then for sel 1 the last two entries of the
 * entry list D_004C7970 (sc_ctrl.c ScEnts), for sel 0 the last two lines of the log ring t->f4,
 * a marker on the map at the entry's point (p1 == 1, unless the stage hides it) and a scroll bar.
 * Two forms, each one difference short (12 runs):
 * - `split` (best): case 0's two loops in the inline t2c_list0 - case 0 is exact, but case 1's
 *   loop then swaps i and r/sv (ours i s5, r s0; original i s0, r s5). Its counter is a single
 *   web once the other loops use the inline's variables; a second web (`i = 0; e[i]` in the
 *   n == 1 arm), a separate entry pointer, block locals, a loop-1 inline, the declaration order
 *   did not move it.
 * - `direct` (14 bad): every loop in place (goto loops, enum counter) - all registers right, but
 *   loop 2 (the middle arm of `if n == 1 / else if f1100 < 0x10 / else`) closes with
 *   `slti at; beqz join; nop; b body; lw a2` instead of `slti v0; bnez body; nop; b join; nop`
 *   (the body's first load moved into the back branch), and the 8-align pads shift. Miniatures
 *   with the same arm do not invert; a do-while(0), an explicit goto join, the if shape do not help.
 * Solved on the way: `ok = 1;` as a statement after the declarations puts the shape B matrix copy
 * in the original's order (as an initializer the copy's address registers interleave differently);
 * `str`, `buf`, `m`, `dm`, `pos` declared in that order give the frame; `f50[m - 1u]` keeps the -1
 * out of the load; the f30 / f28 select as an inline returning the pointer keeps the original's
 * `b; nop` join; `f32 *q = ...pt; q[0] > 0 || q[1] > 0` gives the delay-slot `addiu a1`.
 * Lead: a form that gives loop 1's counter a second web without code (or the inversion's trigger).
 */

typedef struct { f32 x, y, z, w; } T2CV4u;
typedef union { f32 v[4]; T2CV4u a; T2CV4u b; } T2CVec;
typedef union {
    f32 m[4][4];
    struct { T2CVec r0, r1, r2, r3; } r;
    struct { T2CV4u x, y, z, w; } e;
} T2CMB;
typedef struct { QVec v[4]; } T2CMat;
/* sc_ctrl.c's ScEnt / ScEnts (D_004C7970) */
typedef struct {
    u8 f0;
    u8 id;
    u8 f2;
    u8 f3;              /* 0x03 index into D_00381FA0 */
    int f4;             /* 0x04 */
    u32 f8;
    u8 n;               /* 0x0C points */
    u8 m;               /* 0x0D units */
    u8 fE;
    u8 pad0F;
    f32 pt[8][2];       /* 0x10 */
    int f50[8];         /* 0x50 unit indices */
    u8 f70[0x100];      /* 0x70 name */
} T2CEnt;
typedef struct {
    T2CEnt e[16];
    u32 f1700;
} T2CEnts;
/* a ring of 16 log lines (0x110) */
typedef struct {
    int f0;             /* 0x00 */
    u8 pad04[4];
    f32 pt[2];          /* 0x08 */
    u8 msg[0x100];      /* 0x10 */
} T2CLine;
typedef struct {
    T2CLine r[16];      /* 0x0000 */
    u32 f1100;          /* 0x1100 count */
    u32 f1104;          /* 0x1104 head */
} T2CLog;
typedef struct T2CSrc {     /* the tag: src declares func_002C04C0 with struct T2CSrc * (batch 129) */
    T2CEnts *f0;
    T2CLog *f4;
} T2CSrc;
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 rest : 5;
} T2CBits;
typedef struct {
    u8 pad000[0x283];
    T2CBits f283;
    u8 pad284[0x290 - 0x284];
} T2CStg;
typedef enum { T2C_I0 } T2CIdx;

extern T2CMB D_0036CE50;        /* .data matrix template */
extern T2CEnts D_004C7970;      /* .bss (sc_ctrl.c ScEnts) */
extern char *D_00381FA0[];      /* .rodata name table */
extern char D_0038E510[];       /* .rodata format */
/* D_005C4D2C: at the top (batch 287) */
extern int D_005C4D34[];        /* .bss stage record index */
int func_002CEE80(QVec *out, void *pos);        /* ScenePreBattle.c */
void func_00205BD0(int k, T2CMat *m);
void func_00314CC0(int x, int y, int z, int e, int k, f32 v);
void func_001A8860(int x, int y, int z, int w, int h, int alpha, int n, int vis, int pos, int k);

static inline int t2c_hide(T2CBits *f)
{
    if (!f->b2) {
        return 0;
    }
    return 1;
}
#define T2C_TRANS(d, m, v)                                                      \
    __asm__ __volatile__(VU0_NR                                                 \
        "lqc2 $vf1, 0x0(%2)\n"                                                  \
        "lqc2 $vf2, 0x30(%1)\n"                                                 \
        "lq $7, 0x0(%1)\n"                                                      \
        "lq $8, 0x10(%1)\n"                                                     \
        "lq $9, 0x20(%1)\n"                                                     \
        "vadd.xyz $vf2, $vf2, $vf1\n"                                           \
        "sq $7, 0x0(%0)\n"                                                      \
        "sq $8, 0x10(%0)\n"                                                     \
        "sq $9, 0x20(%0)\n"                                                     \
        "sqc2 $vf2, 0x30(%0)\n"                                                 \
        VU0_RE : : "r"(d), "r"(m), "r"(v) : "memory", "$7", "$8", "$9")
static inline void t2c_rot(T2CMat *d, T2CMB *m, f32 r)
{
    T2CMat rot;
    QVec neg = {0};
    neg.x = -m->e.w.x;
    neg.y = -m->e.w.y;
    neg.z = -m->e.w.z;
    neg.w = -m->e.w.w;
    T2C_TRANS(d, m, &neg);
    VU0_MICRO_ROT_ASM(&rot, d, r, "vcallms 0x70\n");
    T2C_TRANS(d, &rot, &m->e.w);
}
/* one text line: msg laid out into buf and drawn at (x, y) */
#define T2C_TEXT(msg, X, Y)                                                     \
    {                                                                           \
        u8 sv = D_0047C0CC[0];                                                  \
        D_0047C0CC[0] = 0x10;                                                   \
        func_001475B0(msg, buf, 0x196, NULL, NULL);                             \
        D_0047C0A4[0] = 6;                                                      \
        D_0047C0A8[0] = 6;                                                      \
        D_0047C0AC[0] = 6;                                                      \
        D_0047C0B0[0] = 6;                                                      \
        D_0047C0C0[0] = 16.0f;                                                  \
        D_0047C0C4[0] = 16.0f;                                                  \
        func_00146630(buf, X, Y, e, NULL);                                      \
        D_0047C0C0[0] = 16.0f;                                                  \
        D_0047C0C4[0] = 16.0f;                                                  \
        D_0047C0A4[0] = 5;                                                      \
        D_0047C0A8[0] = 5;                                                      \
        D_0047C0AC[0] = 5;                                                      \
        D_0047C0B0[0] = 5;                                                      \
        D_0047C0CC[0] = sv;                                                     \
    }
/* the unit point of entry r: its last unit's f30 / f28 pair (`- 1u` keeps the -1 out of the load) */
static inline f32 *t2c_upt(T2CEnt *r)
{
    Unit88 *u = &D_004E5BE0.unit[r->f50[r->m - 1u]];
    if (u->flags & 0x20000) {
        return u->f30;
    }
    return u->f28;
}
/* case 0's two lines: newest first while the log is not full, else around the ring head */
static inline void t2c_list0(int x, int y, int e, T2CSrc *t, u8 p, char *buf)
{
    T2CIdx i;
    int k;

    if (t->f4->f1100 < 0x10) {
        i = 0;
        goto t2;
        b2:
        {
            T2CLog *l = t->f4;
            k = l->f1100 - (p - 1 + i) - 1;
            if (k >= 0 && (u32)k < l->f1100) {
                func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
            }
        }
        i++;
        t2:
        if (i < 2) {
            goto b2;
        }
    } else {
        i = 0;
        goto t3;
                b3:
        {
            int j = p - 1 + i;
            if (j >= 0) {
                T2CLog *l = t->f4;
                if ((u32)j < l->f1100) {
                    k = (l->f1104 - j + 0xF) & 0xF;
                    func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                    T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
                }
            }
        }
        i++;
                t3:
        if (i < 2) {
            goto b3;
        }
    }
}

#pragma push
#pragma opt_optimizecontrolflow off
//@ func_002C04C0 0x2c04c0
void func_002C04C0(int x, int y, int c, int d, int f, int e, int sel, T2CSrc *t, u8 p1, u8 p,
                   u8 unused, int skip)
{
    int ok;
    T2CEnt *r;
    f32 *pt;
    u8 n;
    T2CIdx i;
    int k;
    u64 *pk;
    char str[0x80];
    char buf[0x80];
    T2CMB m = D_0036CE50;
    T2CMat dm;
    QVec pos;

    ok = 1;
    pk = func_001051D0();
    pk[2] = 0x44 | ((u64)0x80 << 32);
    pk[3] = 0x43;
    func_00105310(pk, e);
    func_0030DBC0(x, y, c, d, f, 0x80, e);
    if (skip) {
        return;
    }
    switch (sel) {
    case 1:
        n = MIN(t->f0->f1700, 2);
        if (p1 == 1) {
            r = &D_004C7970.e[t->f0->f1700 - p - 1];
            if (r->n > 0) {
                func_002CEE80(&pos, r->pt[r->n - 1]);
            } else if (r->m > 0) {
                pt = t2c_upt(r);
                func_002CEE80(&pos, pt);
            }
            if (!t2c_hide(&((T2CStg *)D_0058DBA0)[D_005C4D34[0]].f283)) {
                if (r->n > 0) {
                    pt = r->pt[r->n - 1];
                } else if (r->m > 0) {
                    pt = t2c_upt(r);
                } else {
                    ok = 0;
                }
                if (ok && (pt[0] > 0.0f || pt[1] > 0.0f)) {
                    func_001914B0(&pos, pt);
                    m.e.w.x = pos.x;
                    m.e.w.y = pos.y;
                    m.e.w.z = pos.z;
                    m.e.w.w = pos.w;
                    t2c_rot(&dm, &m, D_005C4D2C[0]);
                    func_00205BD0(7, &dm);
                    D_005C4D2C[0] += 0.05f;
                }
            }
            func_0030F810(x + 8, y + 4 + (n == 1 ? 0x1D : 0), 0, 0x1AA, 0x32, 0x80, e);
        }
        if (n == 1) {
            r = &D_004C7970.e[0];
            func_00314CC0(x + 0x16, y + 0x23, 0xC, e, 6, r->f4);
            func_00120820((u8 *)str, D_0038E510, r->f70, D_00381FA0[r->f3]);
            T2C_TEXT(str, x + 0x16, y + 0x31)
        } else {
            i = 0;
            goto t1;
        b1:
            k = p - 1 + i;
            if (k >= 0 && (u32)k < t->f0->f1700) {
                r = &D_004C7970.e[t->f0->f1700 - k - 1];
                func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, r->f4);
                func_00120820((u8 *)str, D_0038E510, r->f70, D_00381FA0[r->f3]);
                T2C_TEXT(str, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
            }
            i++;
        t1:
            if (i < 2) {
                goto b1;
            }
        }
        {
            u32 nn = t->f0->f1700;
            if (nn == 0) {
                nn = 1;
            }
            func_001A8860(x + 0x1BC, y + 8, 0, 0x10, 0x60, 0x80, nn, 1, nn - 1 - p, e);
        }
        break;
    case 0:
        n = MIN(t->f4->f1100, 2);
        if (p1 == 1) {
            u8 j = (t->f4->f1104 - p + 0xF) & 0xF;
            f32 *q = t->f4->r[j].pt;
            if (q[0] > 0.0f || q[1] > 0.0f) {
                func_002CEE80(&pos, q);
                if (!t2c_hide(&((T2CStg *)D_0058DBA0)[D_005C4D34[0]].f283)) {
                    func_001914B0(&pos, t->f4->r[j].pt);
                    m.e.w.x = pos.x;
                    m.e.w.y = pos.y;
                    m.e.w.z = pos.z;
                    m.e.w.w = pos.w;
                    t2c_rot(&dm, &m, D_005C4D2C[0]);
                    func_00205BD0(7, &dm);
                    D_005C4D2C[0] += 0.05f;
                }
            }
            func_0030F810(x + 8, y + 2 + (n == 1 ? 0x1D : 0), 0, 0x1AA, 0x32, 0x80, e);
        }
        if (n == 1) {
            func_00314CC0(x + 0x16, y + 0x23, 0xC, e, 6, t->f4->r[0].f0);
            T2C_TEXT(t->f4->r[0].msg, x + 0x16, y + 0x31)
        } else if (t->f4->f1100 < 0x10) {
            i = 0;
            goto t2;
                    b2:
            {
                T2CLog *l = t->f4;
                k = l->f1100 - (p - 1 + i) - 1;
                if (k >= 0 && (u32)k < l->f1100) {
                    func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                    T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
                }
            }
            i++;
                    t2:
            if (i < 2) {
                goto b2;
            }
        } else {
            i = 0;
            goto t3;
        b3:
            {
                int j = p - 1 + i;
                if (j >= 0) {
                    T2CLog *l = t->f4;
                    if ((u32)j < l->f1100) {
                        k = (l->f1104 - j + 0xF) & 0xF;
                        func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                        T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
                    }
                }
            }
            i++;
        t3:
            if (i < 2) {
                goto b3;
            }
        }
    j0:
        {
            u32 nn = t->f4->f1100;
            if (nn == 0) {
                nn = 1;
            }
            func_001A8860(x + 0x1BC, y + 8, 0, 0x10, 0x60, 0x80, nn, 1, nn - 1 - p, e);
        }
        break;
    }
}
#pragma pop

/* the message page: the step counter (at most 14), the cursor bar at entry sel, the two
   entries (texel rectangles of texture 0x3F6E) sliding in from the left as in func_002BCC40,
   then the message window at its interpolator's place. The .rodata rectangles are `const`: the
   original reads u / v / h before the RGBAQ store and does not re-read u / v for the second
   corner (a non-const table is re-read after each packet store) */
//@ func_002C1570 0x2c1570
void func_002C1570(int sel, struct T2CSrc *t, u8 p1, u8 p, u8 u)
{
    s16 r[4];
    u8 al;
    u64 *g;
    int i;
    int d;
    if (D_005C4D30[0] < 14) {
        D_005C4D30[0]++;
        D_005C4D40[0] = 1;
    } else {
        D_005C4D40[0] = 0;
    }
    func_0030C740(-0x16, sel * 0x1C + 0x5B, 0xA0, 0x1C, 0, 0x80);
    for (i = 0; i < 2; i++) {
        f32 s;
        u8 a;
        f32 v;
        int x;
        const TbRect *q = &D_0038E440[i];
        s = (i == sel) ? 1.0f : 0.45f;
        a = 128.0f * s;
        v = -q->w + (22.0f + q->w) / 10.0f * (f32)(D_005C4D30[0] - i * 2);
        v = (22.0f > v) ? v : 22.0f;
        x = v;
        g = func_00105980(func_00107040(D_004E3078[0], 0x3F6E), 0);
        g[3] = func_00107040(D_004E3078[0], 0x3F6E);
        g[4] = SCE_GS_SET_RGBAQ(a, a, a, 0x80, 0x3F800000);
        g[5] = SCE_GS_SET_UV(q->u << 4 | 8, q->v << 4 | 8);
        g[7] = SCE_GS_SET_UV((q->w - 1 + q->u) << 4 | 8, (q->h - 1 + q->v) << 4 | 8);
        g[6] = SCE_GS_SET_XYZ(TB_X(x), TB_Y(TB_SY(i * 0x1C + 0x5D)), 0xFFFE);
        g[8] = SCE_GS_SET_XYZ(TB_X(x + q->w), TB_Y(TB_SY(q->h + 0x5D + i * 0x1C)), 0xFFFE);
        func_00105A20(g, 0);
    }
    d = !func_001B4EF0(&D_005C4C9C, r, &al, 0, 1.0f);
    D_005C4D40[0] = d || D_005C4D40[0];
    func_002C04C0(r[0] - 0x14, r[1], 0, r[2] + 0x28, r[3], 0, sel, t, p1, p, u, d);
}

//@ func_002C1A70 0x2c1a70
void func_002C1A70(int a)
{
    u32 n = D_005C4D30[0];
    u8 m = MIN((n >> 1) + 1, 2);
    if (n < 14) {
        D_005C4D30[0]++;
    }
    func_002BCC40(D_0036CD20, m, a, 0);
}

/* the stage window: frame, stage name, the two prices, the stage's text */
//@ func_002C1AE0 0x2C1AE0
static void func_002C1AE0(int x, int y, int z, int w, int h, int k, u8 alpha, int hide)
{
    u8 buf[0x200];
    TbSt *r = &((TbTblSt *)D_00378680)->st[D_004E2FC4[0]];
    func_0030DBC0(x, y, z, w, h, alpha, k);
    if (hide == 0) {
        TB_COL(6)
        TB_CELL(16.0f, 16.0f)
        func_00146F10(D_00381E00[r->f4], x + 0x10, y + 8, w - 0x18, 0x10, k, 0);
        TB_CELL(16.0f, 16.0f)
        TB_COL(5)
        func_0031DC50(0x19, x + 0x10, y + 0x24, z, k, 0x80);
        func_00120820(buf, D_0038E460, func_00323850(D_004E2FA8[0] - D_004E2FA8[0] % 5, D_004E2FC4[0]));
        func_0030B610(buf, x + 0xE0, y + 0x24, k, 0, 6, 16.0f);
        func_0031DC50(0x1B, x + 0xE0, y + 0x24, z, k, 0x80);
        func_0031DC50(0x1A, x + 0x10, y + 0x3C, z, k, 0x80);
        func_00120820(buf, D_0038E460, func_003238C0(D_004E2FA8[0] - D_004E2FA8[0] % 5, D_004E2FC4[0]));
        func_0030B610(buf, x + 0xE0, y + 0x3C, k, 0, 6, 16.0f);
        func_0031DC50(0x1B, x + 0xE0, y + 0x3C, z, k, 0x80);
        func_001475B0(D_00397810[D_004E2FC4[0]], buf, w - 0x20, NULL, NULL);
        TB_COL(6)
        TB_CELL(16.0f, 16.0f)
        func_00146630(buf, x + 0x10, y + 0x58, k, NULL);
        TB_CELL(16.0f, 16.0f)
        TB_COL(5)
        func_00310390(x, y + 0x1D, z, 0x100, 8, alpha, k);
        func_00310390(x, y + 0x51, z, 0x100, 8, alpha, k);
    }
}

/* the message window: frame, the message o->f1B4 */
//@ func_002C1E50 0x2c1e50
static void func_002C1E50(TbMsg *o, int x, int y, int z, int w, int h, int k, u8 alpha)
{
    u8 buf[0x400];
    if (D_004C92A5[0] == 0x3F) {
        return;
    }
    func_0030DBC0(x, y, z, w, h, alpha, k);
    func_0031DC50(0x11, x + 0x10, y + 8, z, k, alpha);
    func_001475B0(o->f1B4, buf, 0xDC, NULL, NULL);
    TB_COL(6)
    TB_CELL(16.0f, 16.0f)
    func_00146630(buf, x + 0x6A, y + 8, k, NULL);
    TB_CELL(16.0f, 16.0f)
    TB_COL(5)
}

/* the pre-battle windows: the step counter (at most 4), then the window, the gauge, the stage
   window and the message window, each at its interpolator's place; D_005C4D40 = still moving */
//@ func_002C1FA0 0x2c1fa0
void func_002C1FA0(int a, TbMsg *o)
{
    s16 r[4];
    u8 al;
    int v;
    u32 n = D_005C4D30[0];
    u8 m = MIN((n >> 1) + 1, 4);
    if (n < 0x12) {
        D_005C4D30[0]++;
        D_005C4D40[0] = 1;
    }
    func_002BCC40(D_0036CCF0, m, a, 0);
    v = !func_001B4EF0(&D_005C4AE4, r, &al, 0, 1.0f);
    v = v != 0;
    if (!v) v = D_005C4D40[0] != 0;
    D_005C4D40[0] = v;
    func_002CFE10(r[0], r[1], 0, 0, al);
    v = !func_001B4EF0(&D_005C4B20, r, &al, 0, 1.0f);
    v = v != 0;
    if (!v) v = D_005C4D40[0] != 0;
    D_005C4D40[0] = v;
    func_002C1AE0(r[0], r[1], 0, r[2], r[3], 0, al, 0);
    v = !func_001B4EF0(&D_005C4B0C, r, &al, 0, 1.0f);
    v = v != 0;
    if (!v) v = D_005C4D40[0] != 0;
    D_005C4D40[0] = v;
    func_002C1E50(o, r[0], r[1], 0, r[2], r[3], 0, al);
}
