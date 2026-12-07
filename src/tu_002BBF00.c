#include "common.h"
#include "macros.h"           /* MIN; macros.h .. font.h: the parked func_002C04C0 needs them */
#include "types.h"            /* (nonmatching/tu_002BBF00/func_002C04C0.c, batch 117) */
#include "vu0.h"
#include "font.h"             /* func_001475B0 / 0x146630, D_0047C0A4 .. D_0047C0CC */
#include "ScenePreBattle.h"   /* D_005C5420 (batch 75) */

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
    int u, v;
} TbUV;
typedef struct {
    TbUV e[7];
} TbUV7;

/* the game state as a cast view (StateShop.c GS): offsets stay in the displacement */
#define TB_GS ((GameState *)&D_004DEAB0)

/* GS screen coordinates (ScenePreBattle.c PB_SY / PB_X / PB_Y) */
#define TB_SY(y) ((y) * 640 / 480 * 448 / 512)
#define TB_X(v) ((v) * 16 + 0x7000)
#define TB_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)

/* font.c state: colour words and cell size (ScenePreBattle.c PB_COL / PB_CELL) */
#define TB_COL(c)                                                                       \
    D_0047C0A4[0] = c;                                                                  \
    D_0047C0A8[0] = c;                                                                  \
    D_0047C0AC[0] = c;                                                                  \
    D_0047C0B0[0] = c;
#define TB_CELL(w, h)                                                                   \
    D_0047C0C0[0] = w;                                                                  \
    D_0047C0C4[0] = h;

/* ---- data ---- */

/* func_002DA990: ScenePreBattle.h (batch 87) */
/* D_005C5420: ScenePreBattle.h (batch 75) */
extern int D_005C4D40[4];
extern u32 D_005C4D30[];        /* .bss step counter of the window animation */
extern TbLerp D_005C4AE4;       /* .bss interpolators */
extern TbLerp D_005C4B0C;
extern TbLerp D_005C4B20;
extern TbLerp D_005C4B84;
extern TbSnap D_004E235C;       /* .bss snapshot (StatePostBattle.c SpoSnap) */
extern u8 D_004C92A5[];         /* .bss */
extern u8 D_0036CCF0[];         /* .data tables of func_002BCC40 */
extern u8 D_0036CD20[];
extern int D_0036CD40[];        /* .data template (func_002BD6C0) */
extern int D_0036CD70[];        /* .data template (func_002BD6C0) */
extern int D_0036CBC0[][4][2];  /* .data positions, 4 per kind (func_002C0190) */
extern u8 D_0038E380[];         /* .rodata u8[7] tables (func_002C0190) */
extern u8 D_0038E387[];
extern u8 D_0038E38E[];
extern char D_0038E460[];       /* .rodata format */
extern char *D_00381E00[];      /* .rodata name table */
/* D_0036D180 / 190 / 1A0 (the gradient bars): ScenePreBattle.h (batch 121) */

/* ---- other units ---- */

int func_001B4EF0(TbLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
/* func_002D17C0, func_002D1A40, func_002CFE10: ScenePreBattle.h (batch 121) */
void func_002CA5A0(int a, u8 r0, u8 r1, int p);
void func_002CAA70(int a, u8 r0, u8 r1, int p);
void func_002CAFD0(int a, u8 r0, u8 r1, int p);
/* func_00310390, func_00318B50, func_0031A050, func_0031A8D0: types.h (batch 121) */

/* ---- this unit, still asm ---- */

void func_002BCC40(u8 *tbl, u8 n, int a, int b);
void func_002BE460(int x, int y, int w, int h, int z, int k, int f);

/* ======================================================================= functions ==== */

/* kind k of player p's character grew in the battle (the snapshot's count < the count now; bit 7
   of the count bytes is a flag). The snapshot through a record pointer, the game state as a cast
   view, the count now read from the status block's base (`[0xC1 + k]` from GameChara + 4) */
//@ func_002BBF00 0x2BBF00
int func_002BBF00(int p, int k)
{
    TbChara *s = &D_004E235C.c[p];
    int ch = TB_GS->pl[p].chara;
    u8 c = ((u8 *)&TB_GS->chara[ch].f04)[0xC1 + k] & ~0x80;
    return (s->fC5[k] & 0x7F) < (c & 0x7F);
}

/* the same for kind 0x28 */
//@ func_002BBF90 0x2BBF90
int func_002BBF90(int p)
{
    TbChara *s = &D_004E235C.c[p];
    int ch = TB_GS->pl[p].chara;
    u8 c = TB_GS->chara[ch].fC5[0x28] & ~0x80;
    return (s->fC5[0x28] & 0x7F) < (c & 0x7F);
}

/* the battle's pick-ups of player p */
//@ func_002BC010 0x2BC010
int func_002BC010(int p)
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

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BC070);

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

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BCC40);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BD0F0);

/* one icon of texture 0x3F53: the texel corner of kind sel[i] */
//@ func_002BD6C0 0x2bd6c0
void func_002BD6C0(int x, int y, int z, int w, int h, int k, int i, int alpha)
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

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BDA50);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BDFE0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BE460);

//@ func_002BEDC0 0x2BEDC0
void func_002BEDC0(int k)
{
    s16 r[4];
    u8 a;
    int done = !func_001B4EF0(&D_005C4B84, r, &a, 0, 1.0f);
    func_002BE460(r[0], r[1], r[2], r[3], 0, k, done);
    D_005C4D40[0] = !done;
}

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BEE40);

/* a glow sprite of texture 0x3F7C: drawn normally, then once more additively */
//@ func_002BF6C0 0x2BF6C0
void func_002BF6C0(int x, int y, int z, int w, int alpha, int k)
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

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BFA60);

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

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C04C0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C1570);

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
void func_002C1AE0(int x, int y, int z, int w, int h, int k, u8 alpha, int hide)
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
void func_002C1E50(TbMsg *o, int x, int y, int z, int w, int h, int k, u8 alpha)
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
