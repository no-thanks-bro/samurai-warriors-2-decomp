/* tu_002C2160: written from scratch in staging (batch 188), a C unit since batch 189. The file
   map's row 0x2C2160-0x2CDB80 (59 functions; .data 0x36CE90-0x36D100, .rodata
   0x38E520-0x38E990, .bss 0x5C4D50-0x5C50F0; the C object holds .rodata 0x38E860-0x38E900,
   the three jump tables and "%d", since batch 193, 0x38E860-0x38E978 with the jump tables of
   func_002C5FC0 / func_002C69E0 since batch 215); boundary: docs/notes/batch188.md, "Unit boundary".

   The post-battle result pages of StatePostBattle.c (its draw func_0022F5D0 and update
   func_0022DAF0 call them): the page set-ups (interpolator store blasts, the counters of the
   number roll-ups), the page draws (pack images through cmnparts.c's func_001B1890, GS
   sprites), the experience / level bars. */

#include "common.h"
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "types.h"          /* D_004DEAB0, D_004E2DC0, D_004E2F70, D_00378680, D_005C5418,
                               func_00105980 / 0x105A20 / 0x107040, D_004E3078 */
#include "tu_0030B0B0.h"  /* batch 257 */
#include "cmnparts.h"       /* CpBuf, func_001B1890 / 0x1B15B0 */
#include "font.h"           /* D_0047C0A4 .. D_0047C0C4, func_00146F10 */
#include "BriefingCmnParts.h" /* func_0031DD70 */
#include "SeManager.h"      /* func_00244890 */
#include "tu_002C2160.h"    /* this unit's functions other units call (batch 189) */
#include "tu_0030BFF0.h"    /* tu_0030BFF0's functions (batch 219) */

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0 (ScenePreBattle.c PbLerp, tu_002BBF00.c TbLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} T2C2Lerp;

/* a blink object of tu_0030C0C0 (func_0030C160 reset, func_0030C190 set-up, func_0030C1B0 step;
   ScenePreBattle.c W.f30C) */
typedef struct {
    u8 pad0[4];
    u8 f4;          /* 0x04 */
    u8 f5;          /* 0x05 */
    u8 f6;          /* 0x06 */
    u8 pad7;
    int f8;         /* 0x08 */
    int fC;         /* 0x0C */
    u8 pad10[8];
} T2C2Blink;        /* 0x18 */

/* the number roll-up of func_003149C0 (tu_00310490): value f0 -> f4 in fC steps */
typedef struct {
    int f0;         /* 0x00 */
    int f4;         /* 0x04 */
    int f8;         /* 0x08 */
    int fC;         /* 0x0C */
    u8 pad10[0x60];
} T2C2Cnt;          /* 0x70 */

/* .bss 0x5C4D50-0x5C50F0: the unit's work block (one struct; every label of the range is a
   member, the original reaches the lerp array from D_005C4D80 and the blink objects by
   address) */
typedef struct {
    T2C2Blink b0;           /* 0x000 D_005C4D50 */
    T2C2Blink b1;           /* 0x018 D_005C4D68 */
    T2C2Lerp lerp[31];      /* 0x030 D_005C4D80 .. 0x5C4FEC */
    u8 pad29C[4];
    f32 f2A0[3];            /* 0x2A0 D_005C4FF0 */
    u8 pad2AC[4];
    f32 f2B0[3];            /* 0x2B0 D_005C5000 */
    u8 pad2BC[4];
    f32 f2C0;               /* 0x2C0 D_005C5010 */
    int f2C4;               /* 0x2C4 D_005C5014 */
    u8 f2C8;                /* 0x2C8 D_005C5018 */
    u8 f2C9;                /* 0x2C9 */
    u8 f2CA;                /* 0x2CA */
    u8 f2CB;                /* 0x2CB */
    u8 pad2CC[4];
    T2C2Cnt cnt;            /* 0x2D0 D_005C5020 */
    int f340;               /* 0x340 D_005C5090 */
    int f344;               /* 0x344 D_005C5094 */
    int f348;               /* 0x348 D_005C5098 */
    int f34C;               /* 0x34C D_005C509C */
    int f350;               /* 0x350 D_005C50A0 */
    int f354;               /* 0x354 D_005C50A4 */
    int f358;               /* 0x358 D_005C50A8 */
    int f35C;               /* 0x35C D_005C50AC */
    int f360;               /* 0x360 D_005C50B0 */
    int f364;               /* 0x364 D_005C50B4 */
    int f368;               /* 0x368 D_005C50B8 */
    int f36C;               /* 0x36C D_005C50BC (StatePostBattle.c: extern int D_005C50BC[]) */
    u8 pad370[0xC];
    u8 f37C;                /* 0x37C D_005C50CC */
    u8 f37D;                /* 0x37D D_005C50CD */
    u8 f37E;                /* 0x37E D_005C50CE */
    u8 f37F;                /* 0x37F D_005C50CF */
    u8 f380;                /* 0x380 */
    u8 f381;                /* 0x381 D_005C50D1 */
    u8 f382;                /* 0x382 D_005C50D2 */
    u8 f383;                /* 0x383 D_005C50D3 */
    u8 f384;                /* 0x384 */
    u8 f385;                /* 0x385 D_005C50D5 */
    u8 pad386[6];
    int f38C;               /* 0x38C D_005C50DC (StatePostBattle.c: extern int D_005C50DC[]) */
    int f390;               /* 0x390 D_005C50E0 (StatePostBattle.c: extern int D_005C50E0[]) */
    u8 pad394[0xC];
} T2C2Work;                 /* 0x3A0 */

/* the value record of the bar pages (func_002C44C0 / func_002C4840): f4 = the total, f8 = the
   eight values */
typedef struct {
    u32 f0;
    u32 f4;         /* 0x4 */
    u32 f8[8];      /* 0x8 */
} T2C2Lv;
/* StatePostBattle.c's work block records as this unit reads them (SpoC 0xA0, SpoD 0x6C, SpoE
   0x44) */
typedef struct {
    u8 pad0[0x24];
    T2C2Lv f24;     /* 0x24 the bar values (func_002C4DA0 / 0x2C44C0) */
    u32 f4C;        /* 0x4C func_00310490's record (a T2C2Lv) from here */
    u32 f50;        /* 0x50 its total */
    u8 pad54[0x74 - 0x54];
    u32 f74;        /* 0x74 money */
    u32 f78;        /* 0x78 money won */
    int f7C;        /* 0x7C */
    int f80;        /* 0x80 */
    int f84;        /* 0x84 */
    int f88;        /* 0x88 */
    int f8C;        /* 0x8C */
    int f90;        /* 0x90 */
    u8 f94;         /* 0x94 rank 0..4 */
    u8 f95;
    u8 f96;
    u8 pad97;
    int f98;        /* 0x98 */
    int f9C;        /* 0x9C */
} T2C2C;
typedef struct {
    u8 pad0[0x24];
    u32 f24;        /* 0x24 the start of a T2C2Lv (func_002C4DA0 / 0x2C4840; batch 193) */
    u32 f28;        /* 0x28 (= that record's f4, the total; u32: func_002C7350 compares it
                       unsigned) */
    u8 pad2C[0x50 - 0x2C];
    int f50;        /* 0x50 */
    int f54;        /* 0x54 */
    int f58;        /* 0x58 (func_002C69E0) */
    int f5C;        /* 0x5C */
    int f60;        /* 0x60 */
    u8 pad64[4];
    int f68;        /* 0x68 */
} T2C2D;
typedef struct {
    u8 pad0[0x28];
    int f28;        /* 0x28 */
} T2C2E;

/* a (kind, value) pick-up (StatePostBattle.c SpoGet, types.h GsGet) */
typedef struct {
    int id;         /* 0x0 */
    u8 v;           /* 0x4 */
    u8 f5;          /* 0x5 */
    u8 pad6[2];
} T2C2Get;

/* the game state as a cast view: the players' character byte and own item */
typedef struct {
    u8 chara;       /* 0x00 (GsPlayer.chara, read as a byte) */
    u8 pad1[0x47];
} T2C2Pl;
typedef struct {
    u8 id;          /* 0x0 (GsMine.f0, read as a byte) */
    u8 pad1[7];
} T2C2Mine;
typedef struct {
    u8 pad0[0x4340];
    T2C2Pl pl[2];           /* 0x4340 */
    T2C2Mine f43D0[2];      /* 0x43D0 */
} T2C2Gs;
#define T2C2_GS ((T2C2Gs *)&D_004DEAB0)

/* rows of 8 limits in D_00378680 (by character, 32 bytes) at +0x340 and +0xD40 */
typedef struct {
    u32 v[8];
} T2C2Row;
typedef struct {
    u8 pad0[0x340];
    T2C2Row r[1];   /* 0x340 */
} T2C2Tbl340;
typedef struct {
    u8 pad0[0xD40];
    T2C2Row r[1];   /* 0xD40 */
} T2C2TblD40;

/* the icon table D_003983F0 (.rodata, another unit's; ScenePreBattle.c PbPos): u, v,
   texture - 0x3F53 */
typedef struct {
    int f0;
    int f4;
    int f8;
} T2C2Pos;

/* a .data template of nine words (u32 limits), copied to the stack as a whole: as a struct of
   floats it gives the original's lwc1 / swc1 element copy (as u32 members: lw / sw; as an array:
   lq / sq) */
typedef struct {
    f32 a, b, c, d, e, f, g, h, k;
} T2C2T9;

/* rows of 8 bytes in D_00378680 at +0x1B98 (by item; byte 5 = the kind, 3 = rare) */
typedef struct {
    u8 pad0[0x1B98];
    struct { u8 b[8]; } r[1];   /* 0x1B98 */
} T2C2Tbl1B98;
/* the character rows of D_00378680 at +0x1550 (32 bytes; byte 1 = the rank page's kind) */
typedef struct {
    u8 pad0[0x1550];
    struct {
        u8 b[0x20];
    } r[1];         /* 0x1550 */
} T2C2Tbl1550;

/* an item record (0x13 bytes; StatePostBattle.c SpoItem, ScenePreBattle.c PbItem): eight
   (kind, value) slots, kind < 10 = used */
typedef struct {
    u8 id;          /* 0x00 */
    u8 f1;          /* 0x01 */
    u8 k[8];        /* 0x02 */
    u8 v[8];        /* 0x0A */
    u8 f12;         /* 0x12 the number of slots */
} T2C2Item;
/* the items a player got in the battle (StatePostBattle.c SpoA / SpoAEnt) */
typedef struct {
    T2C2Item it;    /* 0x00 */
    u8 pad13[5];
} T2C2AEnt;         /* 0x18 */
typedef struct {
    T2C2AEnt e[8];  /* 0x00 */
    u8 n;           /* 0xC0 */
    u8 padC1[3];
} T2C2A;            /* 0xC4 */
/* a player's record list (StatePostBattle.c SpoPl) */
typedef struct {
    T2C2Item it[8]; /* 0x00 */
    u8 n;           /* 0x98 */
    u8 f99;
} T2C2List;         /* 0x9A */
/* the counter rows of D_0036CF10 (.data, 16 bytes: position, the step of a counter) */
typedef struct {
    int x;
    int y;
    int dx;
    int dy;         /* (row 9: the step down) */
} T2C2Ctr;

/* a page's record as func_002C5FC0 reads it (T2C2Lv at 0, the counters f28..f38) */
typedef struct {
    T2C2Lv lv;      /* 0x00 the bar values (func_002C4DA0 / 0x2C44C0) */
    int f28;        /* 0x28 */
    int f2C;        /* 0x2C */
    int f30;        /* 0x30 */
    int f34;        /* 0x34 */
    int f38;        /* 0x38 */
} T2C2E5;
typedef struct {
    u8 f0;
    u8 pad1[11];
} T2C2Def;
/* ---- data ---- */

extern T2C2Work D_005C4D50;
#define W D_005C4D50
extern T2C2Pos D_003983F0[];    /* .rodata icon table (6 users) */
extern u8 D_0036E218[][4];      /* .data colours of the level digits (another unit's) */
extern T2C2T9 D_0036D070;       /* .data the eight limits of the two bar pages (+ one word) */
extern T2C2T9 D_0036D0A0;
extern const T2C2Pos D_0038E800[8];   /* .rodata the bar positions (x, y, -); const: study 216 rule 1 (func_002C44C0 and func_002C4840 need it) */
extern u8 D_0039C298[];         /* .sdata colour bytes (only the address is used; tu_002ED2E0.c) */
extern char *D_0037F7F0[];      /* .rodata record names (another unit's; ScenePreBattle.c) */
extern u8 D_0037A198[];         /* .rodata a byte per record id (tu_00315390, tu_0034D1E0 too) */
extern T2C2Pos D_0036D010[];    /* .data the two list buttons of the item page */
extern u8 D_0036D030[0x1C];     /* .data the background's two frame parts (func_00312670) */
extern u8 D_0036D04C[0x1C];
/* .rodata the limits of the result-line test func_002CD120 (another range: 0x38E538-0x38E5C0) */
extern int D_0038E570[];        /* 7 */
extern u8 D_0038E590[];         /* 3 */
extern int D_0038E5A0[][2];     /* 4 pairs */
extern u8 D_0038E538[];         /* 11 */
extern u8 D_0038E548[];         /* 7 */
extern u8 D_0038E550[];         /* 7 */
extern u8 D_0038E558[];         /* 3 */
extern u8 D_0038E560[];         /* 4 */
extern u8 D_0038E568[];         /* 2 */
extern char D_0038E978[];       /* .rodata "%s%s\n" (after the unit's C range 0x38E900) */
extern char D_0038E980[];       /* .rodata "%s%s" */
extern T2C2Ctr D_0036CF10[];    /* .data the counter rows (0-7 func_002CA5A0, 8-11 func_002CAA70) */
extern u64 D_004E3070[];        /* .bss texture pack handle (MiniMap.c) */
extern int D_0036CE90[][4][2];  /* .data positions, 4 per page kind (func_002CD5D0; tu_002BBF00.c D_0036CBC0) */
extern u8 D_0038E520[];         /* .rodata u8[7] tables by level / 3 (func_002CD5D0) */
extern u8 D_0038E527[];
extern u8 D_0038E52E[];
/* the two players' characters before the battle (StatePostBattle.c SpoSnap, tu_002BBF00.c TbSnap) */
extern GameChara D_004E235C[];

/* .rodata tables of the three pages func_002C5FC0 / 0x2C69E0 / 0x2C7350 (batch 216): the
   number positions const (study 216's rule 1), the icon rows and their image ids */
extern const int D_0038E5C0[][2];  /* func_002C5390's third icon loop: positions / image ids */
extern int D_0038E600[];
extern const int D_0038E5E0[][2];  /* func_002C5390's number positions */
extern char *const D_003896E4[];   /* .rodata the dash string of an empty number (another unit's row) */
extern const int D_0038E6B0[][2];
extern int D_0038E6D0[][2];
extern int D_0038E6F0[][2];
extern int D_0038E7D0[];
extern T2C2Def D_00379F10[];
extern char *D_00381F40[];
extern int D_0038E610[][2];
extern const int D_0038E630[][2];
extern int D_0038E690[];
extern int D_0038E6E0[][2];
extern int D_0038E650[][2];
extern const int D_0038E670[][2];
extern int D_0038E6A0[];

/* ---- other units ---- */

/* tu_0030BFF0.h (batch 219): func_0030C040 / 0x30C090 / 0x30C160 / 0x30C190 / 0x30E3D0, func_00310490 /
   0x310830 (T310Val *), func_003132F0 / 0x313350 / 0x313740 (TexInfo *), func_0031B090 */

/* func_001AE8F0 (the three-part bar): types.h (batch 215) */

void func_003150C0(void *a, int x, int y, int w, int h, int k, int v);    /* tu_0030BFF0.c */
void func_00316E10(void *pk, void *b, int x, int y, int w, int h, int z, void *e, int m,
                   int hide);                                              /* tu_0030BFF0.c */
int func_001B4EF0(T2C2Lerp *l, s16 *out, u8 *outb, int linear, f32 scale);  /* Bullet.c */
void func_003126C0(CpBuf *b, int a, int c, int d, int e, int f, int g, int h, int i, int j,
                   int k, u8 l, int m);     /* tu_003126C0 (asm; tu_002ED2E0.c) */
void func_00312670(void *p);                /* tu_0030BFF0.c: a 0x1C-byte frame part */
void func_00313010(u64 *p, u8 r, u8 g, u8 b, u8 a0, u8 a1);  /* tu_0030BFF0.c: colours */
void func_00312F30(u64 *p, f32 u0, f32 v0, f32 u1, f32 v1);  /* ... texture rectangle */
void func_00312BE0(u64 *p, int z, f32 x0, f32 y0, f32 x1, f32 y1);  /* ... screen rectangle */
void func_003142B0(int k, int j, int x, int y, int z, int w, int h, int a, int b);
void func_00314660(int v, int a, int x, int y, int z, int w, int h, int c, int b);
void func_003149C0(T2C2Cnt *c, int a, int b, int n);
int func_001A7980(int v);           /* tu_001A7980: number of digits */
int func_00310630(u8 ch, u8 i);      /* tu_00310490 (asm; tu_002F9D10.c) */
int func_003109D0(int id, int j);    /* tu_00310490 (asm; tu_002ED2E0.c) */
void func_00319D40(int x, int y, int z, int w, int h, u8 *c, int a, int b);  /* tu_0030BFF0.c */
void func_0031D170(int x, int y, int z, int w, int h, int a, int b, int k, u8 n, u8 lv);  /* u8 lv: as tu_00310490.c */
void func_002D2660(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
void func_002D2AC0(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
void func_002D2890(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
void func_00318C70(int x, int y, int z, int a, int b, int t);   /* the rank-page draws, asm */
/* callees of func_002C5FC0 / 0x2C69E0 / 0x2C7350 (study 216) and func_002C5390 */
void func_00314A80(int x, int y, int w, int b, int j, f32 t);   /* tu_00310490 */
void func_00314810(int v, int a, int x, int y, int z, int w, int h, int alpha, int b);
int func_003149E0(T2C2Cnt *c);
void func_00314A70(T2C2Cnt *c);
void func_00315170(void *b, int x, int y, int w, int h, int k, int id);

/* ---- this unit, defined later ---- */

static int func_002C8EA0(void *a, CpBuf *b, int c, int id, int f, int k, u8 v);  /* u8 v: the caller loads e->v last */
static void func_002C2AA0(CpBuf *b, T2C2Pos *t, u8 n, u8 sel, int k, int f);
static void func_002C4DA0(u32 *a, u32 *b, int mode, u8 c);
static void func_002C44C0(T2C2Lv *a, T2C2Lv *b);
static void func_002CBBD0(CpBuf *b, int v, int k);
static void func_002C4840(T2C2Lv *a, T2C2Lv *b);
static void func_002C9DE0(int slot, int kind, int x, int y, int k, u8 v);
static int func_002CC9B0(CpBuf *pk, int k);
void func_002CAFD0(int k, u8 r0, u8 r1, int p);
static void func_002C4460(void);
static void func_002C3CA0(void);
static void func_002C52D0(void);
static void func_002C5E60(void);
static void func_002C6920(void);
static void func_002C7290(void);
static void func_002C8410(void);
static void func_002CC810(void);

/* ---- helpers ---- */

/* interpolator commands (SceneStageSel.c ss_at / ss_to) */
static inline void t2c_at(T2C2Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void t2c_to(T2C2Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* start and target the same (ScenePreBattle.c pb_put; batch 193) */
static inline void t2c_put(T2C2Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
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

/* GS screen coordinates (ScenePreBattle.c PB_SY / PB_X / PB_Y) */
#define T2C2_SY(y) ((y) * 640 / 480 * 448 / 512)
#define T2C2_X(v) ((v) * 16 + 0x7000)
#define T2C2_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)

/* the number at row k of a page's .rodata position table (func_00314810, size 16) */
#define T2C2_NUM5(v, k) func_00314810(v, 0, D_0038E6B0[k][0], D_0038E6B0[k][1], 0, 0x10, 0x10, 0x80, 0)
#define T2C2_NUM4(v, k) func_00314810(v, 0, D_0038E630[k][0], D_0038E630[k][1], 0, 0x10, 0x10, 0x80, 0)
#define T2C2_NUM(v, k) func_00314810(v, 0, D_0038E670[k][0], D_0038E670[k][1], 0, 0x10, 0x10, 0x80, 0)
#define T2C2_NUMR(v, k) func_00314660(v, 0, D_0038E5E0[k][0], D_0038E5E0[k][1], 0, 0x10, 0x10, 0x80, 0)
/* a number clamped to seven digits (func_002C5FC0, func_002C5390) */
#define T2C2_MAX7(v) ((v) > 9999999 ? 9999999 : (v))

/* ======================================================================= functions ==== */

/* the page set-ups by k (batch 193; StatePostBattle.c calls it): W.f38C cleared, then per page
   the interpolator commands (lerp 20-28 for page 1, 29 / 30 for pages 2 and 5-8; pages 6 and 7
   are two equal cases, as in the original) or a set-up function. The unit's inlines in record
   order matched at the first run; the jump table jtbl_0038E860 comes from C (rodata range
   0x38E860-0x38E900, "%d" of func_002C3610 a C literal behind it) */
//@ func_002C2160 0x2c2160
void func_002C2160(int k)
{
    int i;
    int x, y;

    W.f38C = 0;
    switch (k) {
    case 0:
        func_002C52D0();
        break;
    case 1:
        func_002C5E60();
        W.f383 = 0;
        W.f364 = 0;
        t2c_at(&W.lerp[20], -0x200, 0x124, 0x200, 0x18, 0x20);
        t2c_to(&W.lerp[20], 0, 0x124, 0x200, 0x18, 0x20, 0xA);
        t2c_at(&W.lerp[21], -0xA, 0x10A, 0xC8, 0x48, 0);
        t2c_to(&W.lerp[21], 0x28, 0x11C, 0x64, 0x24, 0x80, 0xA);
        t2c_at(&W.lerp[22], -0x10, 0x10A, 0xC8, 0x48, 0);
        t2c_to(&W.lerp[22], 0x28, 0x11C, 0x64, 0x24, 0x80, 0xFE);
        for (i = 0; i < 3; i++) {
            t2c_put(&W.lerp[23 + i], i * 0x16, 0x108, 0x38, 0x48, 0);
            t2c_to(&W.lerp[23 + i], i * 0x16 + 0xE, 0x11C, 0x1C, 0x24, 0x80, 0xA);
            t2c_put(&W.lerp[26 + i], i * 0x16, 0x108, 0x38, 0x48, 0);
            t2c_to(&W.lerp[26 + i], i * 0x16 + 0xE, 0x11C, 0x1C, 0x24, 0x80, 0xFE);
        }
        break;
    case 2:
        t2c_at(&W.lerp[30], -0xEC, 0x4E, 0xEC, 0xD6, 0x80);
        t2c_to(&W.lerp[30], 0x10, 0x4E, 0xEC, 0xD6, 0x80, 0xA);
        t2c_at(&W.lerp[29], 0xF6, 0, 0xEC, 0x40, 0x80);
        t2c_to(&W.lerp[29], 0xF6, 0, 0xEC, 0x40, 0x80, 0xA);
        break;
    case 5:
        t2c_at(&W.lerp[30], -0xEC, 0x4E, 0xEC, 0xD6, 0x80);
        t2c_to(&W.lerp[30], 0x10, 0x4E, 0xEC, 0xD6, 0x80, 0xA);
        break;
    case 6:
        t2c_at(&W.lerp[30], 0x10, 0x4E, 0xEC, 0xD6, 0x80);
        t2c_to(&W.lerp[30], 0x86, 0xB9, 0, 0, 0x80, 0xA);
        t2c_at(&W.lerp[29], 0x200, 0, 0xEC, 0x40, 0x80);
        t2c_to(&W.lerp[29], 0xF6, 0, 0xEC, 0x40, 0x80, 0xA);
        break;
    case 7:
        t2c_at(&W.lerp[30], 0x10, 0x4E, 0xEC, 0xD6, 0x80);
        t2c_to(&W.lerp[30], 0x86, 0xB9, 0, 0, 0x80, 0xA);
        t2c_at(&W.lerp[29], 0x200, 0, 0xEC, 0x40, 0x80);
        t2c_to(&W.lerp[29], 0xF6, 0, 0xEC, 0x40, 0x80, 0xA);
        break;
    case 8:
        t2c_at(&W.lerp[30], 0x10, 0x4E, 0xEC, 0xD6, 0x80);
        t2c_to(&W.lerp[30], 0x86, 0xB9, 0, 0, 0x80, 0xA);
        break;
    case 10:
        func_002C8410();
        break;
    case 11:
        func_002C9D70();
        func_002CC810();
        W.f368 = 0;
        break;
    case 12:
        func_002C6920();
        break;
    case 13:
        func_002C7290();
        break;
    }
}

/* the page title (pack image page + 0x21), the mode's sub-title and with flag 2 the stage icon
   D_005C5418 of the shared table D_003983F0 (ScenePreBattle.c func_002D13E0's form) */
//@ func_002C2810 0x2c2810
void func_002C2810(CpBuf *pk, int page, int c, int k)
{
    u64 *p;
    u32 j;
    func_001B1890(pk, page + 0x21, 0x10, 0xC, 0, 0x108, 0x28, 0x80, k, 0);
    if (D_004E2DC0[0] == 2) {
        func_001B1890(pk, 0x59, 0x13, 0x32, 0, 0xA8, 0x18, 0x80, k, 0);
    } else if (D_004E2DC0[0] != 2) {
        func_001B1890(pk, c + 0x26, 0x13, 0x32, 0, 0xA8, 0x18, 0x80, k, 0);
    }
    if (!(D_004E2F70[0] & 2)) {
        return;
    }
    j = D_005C5418[0];
    {
        int t = D_003983F0[j].f8 + 0x3F53;
        p = func_00105980(func_00107040(D_004E3078[0], t), 0);
        p[3] = func_00107040(D_004E3078[0], t);
    }
    {
        int v = D_003983F0[j].f4;
        int u = D_003983F0[j].f0;
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
        p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
        p[6] = SCE_GS_SET_XYZ(T2C2_X(0x13), T2C2_Y(T2C2_SY(0x48)), 0xFFFE);
        p[8] = SCE_GS_SET_XYZ(T2C2_X(0x13 + 0x20), T2C2_Y(T2C2_SY(0x48 + 0x18)), 0xFFFE);
    }
    func_00105A20(p, k);
}

/* func_002C2AA0 (tu_002C2160, 0x3A0) - MATCH, batch 288 (study): the parked file's best version with the first packet call's result named (`u64 g;` in the loop block; `g = func_00104B00(img, 0x1D00, k); p = func_00105980(func_00107000(g, func_00104E20(img, 0x3FFC, k)), 0);`): a named local passed straight to a call ranks among the declared locals, so it is numbered before ti and img / ti swap s5 / s4 (tools/regwhatif.py: swap r74 / r76; every declaration place of g matches). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants staging/fixes/tu_002C2160__func_002C2AA0.c */
void func_0030C740(int x, int y, int w, int h, int z, int a);
#define T2C2_ENT(b) ((CpEnt *)((u8 *)(b) + 0x10))

//@ func_002C2AA0 0x2c2aa0
static void func_002C2AA0(CpBuf *b, T2C2Pos *t, u8 n, u8 sel, int k, int f)
{
    int i;
    if (f == 1) {
        func_0030C740(-0x3C, t[sel].f4 - 2, 0x100, 0x20, k, 0x80);
    }
    i = 0;
    if (n > 0) {
        for (; i < n; i++) {
            f32 s;
            u8 a;
            void *img;
            TexInfo *ti;
            u64 *p;
            u64 g;
            T2C2Pos *q = &t[i];
            s = (i == sel) ? 1.0f : 0.45f;
            img = (u8 *)b + b->size * T2C2_ENT(b)[q->f8].idx;
            ti = func_001072C0(img);
            g = func_00104B00(img, 0x1D00, k);
            p = func_00105980(func_00107000(g, func_00104E20(img, 0x3FFC, k)), 0);
            a = 128.0f * s;
            p[4] = SCE_GS_SET_RGBAQ(a, a, a, 0x80, 0x3F800000);
            p[5] = SCE_GS_SET_UV(8, 8);
            p[7] = SCE_GS_SET_UV((ti->w - 1) << 4 | 8, (ti->h - 1) << 4 | 8);
            p[6] = SCE_GS_SET_XYZ(T2C2_X(q->f0), T2C2_Y(T2C2_SY(q->f4)), 0xFFFE);
            p[8] = SCE_GS_SET_XYZ(T2C2_X(q->f0 + 0x88), T2C2_Y(T2C2_SY(q->f4 + 0x1C)), 0xFFFE);
            func_00105A20(p, k);
        }
    }
}

/* a number v at x with its two end caps (tu_00310490's digit draws; w = the digit width) */
//@ func_002C2E40 0x2c2e40
static void func_002C2E40(int v, int a, int x, int y, int z, int w, int h, int c, int b)
{
    int n = 0;
    func_003142B0(0, 0, x + w * n, y, z, w, h, c, b);
    n++;
    func_003142B0(2, 0, x + w * n, y, z, w, h, c, b);
    n++;
    func_00314660(v, a, x + w * n, y, z, w, h, c, b);
    n += func_001A7980(v);
    func_003142B0(1, 0, x + w * n, y, z, w, h, c, b);
}

/* pack image i + 0x8E at x, y (natural size) */
//@ func_002C2F70 0x2C2F70
static void func_002C2F70(CpBuf *pk, int i, int x, int y, int z, int b, u8 a)
{
    func_001B1890(pk, i + 0x8E, x, y, z, -1, -1, a, b, 0);
}

/* the result pages' background (batch 189): a full-screen frame (func_003126C0), a 512 x 240
   band that scrolls with the counter e (0.1 pixel a frame, wrapping at 512: two halves per row,
   three rows, alpha fading at the top and the bottom), the character's name plate ch + 0x69 and
   the two frame parts D_0036D030 / D_0036D04C. e is converted signed (StatePostBattle.c's
   prototype says u32 for its argument order); h declared after t / i gets the lower register */
//@ func_002C2FA0 0x2c2fa0
void func_002C2FA0(CpBuf *pk, void *tim, int ch, int d, int e)
{
    f32 x;
    f32 v;
    u64 *t[6];
    int i;
    u64 h;
    func_003126C0(pk, 0, 0, 0, 0, 0x200, 0x180, 0, 0, -1, -1, 0x80, 0);
    x = 0.1f * e;
    x = 512.0f - (x - 512.0f * (int)(x / 512.0f));
    v = 384.0f - 384.0f * x / 512.0f;
    h = func_00104FF0(tim, 0x1D00, 0x3FFC);
    for (i = 0; i < 6; i++) {
        t[i] = func_00105C70(h, 0);
    }
    func_00313010(t[0], 0x80, 0x80, 0x80, 0, 0x80);
    func_00312F30(t[0], v, 0.0f, 383.0f, 60.0f);
    func_00312BE0(t[0], 0, 0.0f, 50.0f, x, 130.0f);
    func_00313010(t[1], 0x80, 0x80, 0x80, 0x80, 0x80);
    func_00312F30(t[1], v, 60.0f, 383.0f, 120.0f);
    func_00312BE0(t[1], 0, 0.0f, 130.0f, x, 210.0f);
    func_00313010(t[2], 0x80, 0x80, 0x80, 0x80, 0);
    func_00312F30(t[2], v, 120.0f, 383.0f, 180.0f);
    func_00312BE0(t[2], 0, 0.0f, 210.0f, x, 290.0f);
    func_00313010(t[3], 0x80, 0x80, 0x80, 0, 0x80);
    func_00312F30(t[3], 1.0f, 0.0f, v, 60.0f);
    func_00312BE0(t[3], 0, x, 50.0f, 512.0f, 130.0f);
    func_00313010(t[4], 0x80, 0x80, 0x80, 0x80, 0x80);
    func_00312F30(t[4], 1.0f, 60.0f, v, 120.0f);
    func_00312BE0(t[4], 0, x, 130.0f, 512.0f, 210.0f);
    func_00313010(t[5], 0x80, 0x80, 0x80, 0x80, 0);
    func_00312F30(t[5], 1.0f, 120.0f, v, 180.0f);
    func_00312BE0(t[5], 0, x, 210.0f, 512.0f, 290.0f);
    for (i = 0; i < 6; i++) {
        func_00105DD0(t[i]);
    }
    func_003126C0(pk, ch + 0x69, 0, 0x18, 0, 0x100, 0x138, 0, 0, -1, -1, 0x80, 0);
    func_00312670(&D_0036D030);
    func_00312670(&D_0036D04C);
}

//@ func_002C33C0 0x2C33C0
static void func_002C33C0(u64 pk, void *tim, int x, int y, int b, int u)
{
    func_00313740(tim, pk, x, y, 0, 0x30, 0x10, 0, u * 16, 0x30, 0x10, 0x80, b, 0, 0);
}

/* a level number n (1..20) as one or two digit images, coloured by its range */
//@ func_002C3420 0x2c3420
static void func_002C3420(CpBuf *pk, int x, int y, int b, u8 n)
{
    int k;
    f32 pos[4];
    int d;
    if (n > 0 && n < 10) {
        k = 0;
    } else if (n < 16) {
        k = 1;
    } else if (n < 21) {
        k = 2;
    }
    d = (u8)(n / 10);
    if (d) {
        pos[0] = x + 0x1B;
        pos[1] = y + 3;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        func_001B15B0(pk, d + 0x10, pos, D_0036E218[k], b, 0, 1.0f, 1.0f);
    }
    pos[0] = x + 0x22;
    pos[1] = y + 3;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    func_001B15B0(pk, (u8)(n % 10) + 0x10, pos, D_0036E218[k], b, 0, 1.0f, 1.0f);
}

//@ func_002C35B0 0x2C35B0
static void *func_002C35B0(u64 *p, void *pk)
{
    return func_003132F0(p, pk, 7, 0);
}

//@ func_002C35D0 0x2C35D0
static void func_002C35D0(u64 pk, void *tim, int x, int y, int w, int h, int b)
{
    func_00313350(tim, pk, x, y, 0, w, h, 0x80, b, 0);
}

/* item record it at x, y (batch 189): the window (sel: highlighted), its name (every fourth id
   in the plain font), the number "%d" of D_0037A198, the icon, the kind plate, then the used
   (kind, value) slots in a 4 x 2 grid and empty ones up to it->f12. The name's id is an int
   local in the first arm only (the second reloads it->id after the font stores); the empty
   slots run on their own u8 j = n, the values' loop counts with j again */
//@ func_002C3610 0x2c3610
static void func_002C3610(void *a, CpBuf *b, CpBuf *c, int x, int y, int k, T2C2Item *it, int sel)
{
    u8 buf[0x80];
    u64 q;
    u64 p;
    void *tim;
    u8 i;
    u8 j;
    u8 n;
    int id;
    int m;
    if (!sel) {
        func_0030DBC0(x, y, 0, 0xEC, 0x40, 0x80, k);
    } else {
        func_0030E3D0(x, y, 0, 0xEC, 0x40, 0x80, k);
    }
    if (it->id >= 0x7F) {
        func_002C35D0(p, func_002C35B0(&p, c), x + 0x5D, y + 9, 0x30, 0x30, 0);
        return;
    }
    id = it->id;
    m = id % 4;
    if ((u8)m >= 3) {
        func_0030B750(D_0037F7F0[id], x + 0x34, y + 6, 0x8C, k, 0, 16.0f);
    } else {
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(D_0037F7F0[it->id], x + 0x34, y + 6, 0x8C, 0x10, k, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
    }
    func_00120820(buf, "%d", D_0037A198[it->id]);
    func_0030B610(buf, x + 0xD8, y + 6, k, 0, 6, 16.0f);
    func_001B1890(b, it->id, x + 0x10, y + 6, 0, 0x20, 0x18, 0x80, 0, 0);
    func_003150C0(a, x + 0x10, y + 0x20, 0x18, 0x14, k, it->f1);
    tim = func_003132F0(&q, c, 0xF, 0);
    for (i = 0, n = 0; i < 8; i++) {
        if (it->k[i] < 10) {
            func_002C33C0(q, tim, x + 0x26 + (n % 4) * 45, y + 0x20 + (n / 4) * 15, k, it->k[i]);
            n++;
        }
    }
    for (j = n; j < it->f12; j++) {
        func_002C33C0(q, tim, x + 0x26 + (j % 4) * 45, y + 0x20 + (j / 4) * 15, k, 10);
    }
    for (i = 0, j = 0; i < 8; i++) {
        if (it->k[i] < 10) {
            func_002C3420(c, x + 0x26 + (j % 4) * 45, y + 0x20 + (j / 4) * 15, k, it->v[i]);
            j++;
        }
    }
}

/* pack image i at the interpolated rectangle r (SceneTitle.c func_002A7550) */
//@ func_002C3A90 0x2C3A90
static void func_002C3A90(CpBuf *pk, int i, s16 *r, int a, int c, int z)
{
    func_001B1890(pk, i, r[0], r[1], z, r[2], r[3], a, z, c);
}

/* global, not static: its caller func_002C5390 matches only so (batch 215) */
//@ func_002C3AD0 0x2C3AD0
void func_002C3AD0(void)
{
    W.f381 = 0;
    W.f358 = 1;
    t2c_at(&W.lerp[0], 0x9F, 0xFE, 0x80, 0x80, 0x80);
    t2c_to(&W.lerp[0], 0x9F, 0xFE, 0x80, 0x80, 0, 0x20);
    t2c_at(&W.lerp[2], 0xAA, 0x118, 0x48, 0x48, 0);
    t2c_to(&W.lerp[2], 0xAA, 0x118, 0x48, 0x48, 0x80, 4);
    t2c_at(&W.lerp[1], 0x5E, 0xBC, 0x100, 0x100, 0x80);
    t2c_to(&W.lerp[1], 0x5E, 0xBC, 0x100, 0x100, 0, 0x20);
    t2c_at(&W.lerp[3], 0xA3, 0x111, 0x56, 0x56, 0x80);
    t2c_to(&W.lerp[3], 0xAA, 0x118, 0x48, 0x48, 0, 0x20);
}

//@ func_002C3CA0 0x2C3CA0
static void func_002C3CA0(void)
{
    W.f381 = 0xFF;
    W.f358 = 2;
    t2c_at(&W.lerp[0], 0x9F, 0xFE, 0x80, 0x80, 0x80);
    t2c_to(&W.lerp[0], 0x9F, 0xFE, 0x80, 0x80, 0, 0x20);
    t2c_at(&W.lerp[2], 0xAA, 0x118, 0x48, 0x48, 0);
    t2c_to(&W.lerp[2], 0xAA, 0x118, 0x48, 0x48, 0x80, 4);
    t2c_at(&W.lerp[1], 0x5E, 0xBC, 0x100, 0x100, 0x80);
    t2c_to(&W.lerp[1], 0x5E, 0xBC, 0x100, 0x100, 0, 0x20);
    t2c_at(&W.lerp[3], 0xA3, 0x111, 0x56, 0x56, 0x80);
    t2c_to(&W.lerp[3], 0xAA, 0x118, 0x48, 0x48, 0, 0x20);
}

/* the drawing of the W.f358 sequence (batch 189; only func_002C5390 calls it), f358 1:
   W.f381 counts the frames; a clear and image h + 0x5E (h = the count / 4, before the step)
   until 0xC, the interpolators 2 / 3 (image c + 2) and 0 / 1 (image 0x5A) from 8 on, at 0x2C
   W.f358 = 2 and image c + 2 at lerp[2]'s target (also every frame afterwards); the sounds
   0x237 (first frame) and 0x220 (frame 7) */
//@ func_002C3E80 0x2c3e80
static void func_002C3E80(CpBuf *pk, int k, u8 c)
{
    s16 r[4];
    u8 al;
    u64 *g;
    int h;
    int i;
    h = W.f381 / 4;
    if (W.f358 == 0) {
        return;
    }
    if (W.f358 == 1) {
        W.f381++;
        if (W.f381 < 8) {
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, h + 0x5E, 0x40, 0xC4, 0, 0x110, 0xA0, 0x80, k, 0);
        } else if (W.f381 < 0xC) {
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, h + 0x5E, 0x40, 0xC4, 0, 0x110, 0xA0, 0x80, k, 0);
            func_001B4EF0(&W.lerp[2], r, &al, 0, 1.0f);
            func_002C3A90(pk, c + 2, r, al, 0, k);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_002C3A90(pk, 0x5A, W.lerp[0].cur, W.lerp[0].a0, 0, k);
        } else if (W.f381 < 0x18) {
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, h + 0x5E, 0x40, 0xC4, 0, 0x110, 0xA0, 0x80, k, 0);
            i = c + 2;
            func_002C3A90(pk, i, W.lerp[2].cur, W.lerp[2].a1, 0, k);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B4EF0(&W.lerp[3], r, &al, 0, 1.0f);
            func_002C3A90(pk, i, r, al, 0, k);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B4EF0(&W.lerp[0], r, &al, 0, 1.0f);
            func_002C3A90(pk, 0x5A, r, al, 0, k);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B4EF0(&W.lerp[1], r, &al, 0, 1.0f);
            func_002C3A90(pk, 0x5A, r, al, 0, k);
        } else if (W.f381 < 0x2C) {
            i = c + 2;
            func_002C3A90(pk, i, W.lerp[2].cur, W.lerp[2].a0, 0, k);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B4EF0(&W.lerp[3], r, &al, 0, 1.0f);
            func_002C3A90(pk, i, r, al, 0, k);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B4EF0(&W.lerp[0], r, &al, 0, 1.0f);
            func_002C3A90(pk, 0x5A, r, al, 0, k);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B4EF0(&W.lerp[1], r, &al, 0, 1.0f);
            func_002C3A90(pk, 0x5A, r, al, 0, k);
        }
        if (W.f381 == 0x2C) {
            W.f358 = 2;
            func_002C3A90(pk, c + 2, W.lerp[2].tgt, W.lerp[2].a1, 0, k);
        }
    } else if (W.f358 >= 2) {
        func_002C3A90(pk, c + 2, W.lerp[2].tgt, W.lerp[2].a1, 0, k);
    }
    if (W.f381 < 2) {
        func_00244890(0x237, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    if (W.f381 == 7) {
        func_00244890(0x220, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    g = func_001051D0();
    g[2] = 0x44 | ((u64)0x80 << 32);
    g[3] = 0x43;
    func_00105310(g, k);
}

//@ func_002C4460 0x2C4460
static void func_002C4460(void)
{
    W.b0.f4 = 0x40;
    W.b0.f5 = 0x40;
    W.b0.f6 = 0;
    W.b0.f8 = 0;
}

//@ func_002C4490 0x2C4490
static void func_002C4490(void)
{
    W.b0.f4 = 0;
    W.b0.f5 = 0;
    W.b0.f6 = 0;
    W.b0.f8 = 0;
}

/* The first bar page of the result screen: the level's eight values, each before and after as a
   share of its limit, the total's bar above them */
//@ func_002C44C0 0x2c44c0
static void func_002C44C0(T2C2Lv *a, T2C2Lv *b)
{
    T2C2T9 t = *(T2C2T9 *)&D_0036D070;
    f32 r0[8];
    f32 r1[8];
    f32 r2[8];
    int i;
    T2C2Blink *const bl = &W.b0;
    for (i = 0; i < 8; i++) {
        r0[i] = (f32)a->f8[i] / (f32)((u32 *)&t)[i];
        r1[i] = (f32)b->f8[i] / (f32)((u32 *)&t)[i];
        r2[i] = (f32)(b->f8[i] - a->f8[i]) / (f32)((u32 *)&t)[i];
    }
    func_001ADFA0(0x124, 0x86, 0, 4, 4, 0x60, 0, (f32)b->f4 / 99999.0f, 0.0f, 1.0f);
    func_0030C1B0(bl);
    for (i = 0; i < 8; i++) {
        int c0 = i + 5 > 9 ? 9 : i + 5;
        int c1 = i + 11 > 15 ? 15 : i + 11;
        func_001AE8F0(D_0038E800[i].f0, D_0038E800[i].f4, 0, c0, c1, c1, 0x60, 0, 0x80, bl->f4,
                      r0[i], r2[i], r1[i], 1.0f);
    }
}

/* The second bar page of the result screen: the level's eight values, each before and after as a
   share of its limit, the total's bar above them */
//@ func_002C4840 0x2c4840
static void func_002C4840(T2C2Lv *a, T2C2Lv *b)
{
    T2C2T9 t = *(T2C2T9 *)&D_0036D0A0;
    f32 r0[8];
    f32 r1[8];
    f32 r2[8];
    int i;
    T2C2Blink *const bl = &W.b0;
    for (i = 0; i < 8; i++) {
        r0[i] = (f32)a->f8[i] / (f32)((u32 *)&t)[i];
        r1[i] = (f32)b->f8[i] / (f32)((u32 *)&t)[i];
        r2[i] = (f32)(b->f8[i] - a->f8[i]) / (f32)((u32 *)&t)[i];
    }
    func_001ADFA0(0x124, 0x9E, 0, 4, 4, 0x60, 0, (f32)b->f4 / 99999.0f, 0.0f, 1.0f);
    func_0030C1B0(bl);
    for (i = 0; i < 8; i++) {
        int c0 = i + 5 > 9 ? 9 : i + 5;
        int c1 = i + 11 > 15 ? 15 : i + 11;
        func_001AE8F0(D_0038E800[i].f0, D_0038E800[i].f4, 0, c0, c1, c1, 0x60, 0, 0x80, bl->f4,
                      r0[i], r2[i], r1[i], 1.0f);
    }
}

/* v reached limit k of character ch's row at D_00378680 + 0x340 (k 8 / 9: fixed limits) */
//@ func_002C4BC0 0x2C4BC0
static int func_002C4BC0(int ch, int k, u32 v)
{
    u32 *t = ((T2C2Tbl340 *)D_00378680)->r[ch].v;
    switch (k) {
    case 8:
        return v >= 99999;
    case 9:
        return v >= 50;
    case 0:
        return v >= t[0];
    case 1:
        return v >= t[1];
    case 2:
        return v >= t[2];
    case 3:
        return v >= t[3];
    case 4:
        return v >= t[4];
    case 5:
        return v >= t[5];
    case 6:
        return v >= t[6];
    case 7:
        return v >= t[7];
    }
    return 0;
}

//@ func_002C4CB0 0x2C4CB0
static int func_002C4CB0(int ch, int k, u32 v)
{
    u32 *t = ((T2C2TblD40 *)D_00378680)->r[ch].v;
    switch (k) {
    case 8:
        return v >= 99999;
    case 9:
        return v >= 20;
    case 0:
        return v >= t[0];
    case 1:
        return v >= t[1];
    case 2:
        return v >= t[2];
    case 3:
        return v >= t[3];
    case 4:
        return v >= t[4];
    case 5:
        return v >= t[5];
    case 6:
        return v >= t[6];
    case 7:
        return v >= t[7];
    }
    return 0;
}

typedef struct { int v[10]; } T2C2I10;
typedef struct { int x, y; } T2C2XY;
typedef enum { T2C2_OFF, T2C2_ON } T2C2Sw;
extern T2C2I10 D_0036D0D0;      /* .data the ten limits */
extern T2C2XY D_0038E730[2];    /* .rodata the places of the numbers */
extern T2C2XY D_0038E740[2];
extern T2C2XY D_0038E750[8];
extern T2C2XY D_0038E790[8];

/* draws the numbers of a result page: two totals, eight values and, when the total changed, the
   eight differences */
//@ func_002C4DA0 0x2c4da0
static void func_002C4DA0(u32 *a, u32 *b, int mode, u8 c)
{
    T2C2I10 t = *(T2C2I10 *)&D_0036D0D0;
    int i;
    int f;
    for (i = 0; i < 2; i++) {
        switch (mode) {
        case 0:
            f = func_002C4CB0(c, t.v[i], b[i]) ? T2C2_ON : T2C2_OFF;
            func_00314660(b[i], f, D_0038E740[i].x, D_0038E740[i].y, 0, 0xE, 0xE, 0x80, 0);
            break;
        case 1:
            f = func_002C4BC0(c, t.v[i], b[i]) ? T2C2_ON : T2C2_OFF;
            func_00314660(b[i], f, D_0038E730[i].x, D_0038E730[i].y, 0, 0xE, 0xE, 0x80, 0);
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        switch (mode) {
        case 0:
            f = func_002C4CB0(c, t.v[i + 2], b[i + 2]) ? T2C2_ON : T2C2_OFF;
            break;
        case 1:
            f = func_002C4BC0(c, t.v[i + 2], b[i + 2]) ? T2C2_ON : T2C2_OFF;
            break;
        }
        func_00314810(b[i + 2], f, D_0038E750[i].x, D_0038E750[i].y, 0, 0xE, 0xE, 0x80, 0);
    }
    if (b[0] - a[0] != 0) {
        for (i = 0; i < 8; i++) {
            func_002C2E40(b[i + 2] - a[i + 2], 0, D_0038E790[i].x, D_0038E790[i].y, 0, 0xE, 0xE, 0x80, 0);
        }
    }
}

//@ func_002C50D0 0x2C50D0
static void func_002C50D0(void)
{
    W.f383 = 0;
    W.f360 = 0;
    t2c_at(&W.lerp[17], -0x200, 0x56, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[17], 0, 0x56, 0x200, 0x18, 0x20, 10);
    t2c_at(&W.lerp[18], 0x90, 0x36, 0x130, 0x58, 0);
    t2c_to(&W.lerp[18], 0x132, 0x4C, 0x98, 0x2C, 0x80, 10);
    t2c_at(&W.lerp[19], 0x90, 0x36, 0x130, 0x58, 0);
    t2c_to(&W.lerp[19], 0x132, 0x4C, 0x98, 0x2C, 0x80, 0xFE);
}

//@ func_002C5250 0x2C5250
void func_002C5250(T2C2C *c, int p)
{
    if (c->f9C) {
        func_002CC990();
        func_002C4460();
    }
    c->f50 = func_00310630(T2C2_GS->pl[p].chara, 8);
    func_002C3CA0();
    W.f340 = 8;
}

//@ func_002C52D0 0x2C52D0
static void func_002C52D0(void)
{
    W.f340 = 0;
    W.f37F = 5;
    func_002C4490();
    func_002C50D0();
}

//@ func_002C5310 0x2c5310
void func_002C5310(T2C2C *c)
{
    int v;
    W.f340 = 1;
    v = c->f80 / 30 + 1;
    func_003149C0(&W.cnt, 0, c->f80, v <= 0 ? 1 : v);
    W.f38C = 1;
}

/* the result page of player p (StatePostBattle.c calls it with W.f1C, W.p, &W.c[W.p] when
   D_004E2DC0 is not 2; func_002C5FC0 is the other case): the character's name and title, the
   icon loops (two as func_002C5FC0's, a third on D_0038E5C0 / D_0038E600), the bar values (from
   c->f4C before step 7, else func_00310490's), the money and the money won clamped to 9999999,
   then (c->f98 == 0) a dash in the four number places or the W.f340 roll-up (positions
   D_0038E5E0, the second as a float), the rank sequence func_002C3E80 from step 5, the money
   counted into c->f50 at step 6, and the step switch (jump table jtbl_0038E900). Batch 215, 6
   runs: the money as T2C2_MAX7(c->f74 + m) with `m = c->f78;` before each call (f78 loaded first,
   f74 the first operand of the addu), the dash string through `char *const D_003896E4[]` (kept
   in s1 across the loop), a separate counter j for the third icon loop, the step tests as
   `> n` (slti $at), and func_002C3AD0 GLOBAL - with it static (MWCC then knows its registers)
   case 4's `W.f340++` lands in a0 instead of v1 (99.6%). */
//@ func_002C5390 0x2c5390
void func_002C5390(CpBuf *b, int p, T2C2C *c)
{
    T2C2Lv lv;
    char buf[0x80];
    int id;
    int i;
    int v;
    u32 m;
    int j;
    id = ((GameState *)&D_004DEAB0)->pl[p].chara;
    D_0047C0B8[0] = 3;
    D_0047C0B4[0] = 0x15;
    func_00310390(0xF, 0x139, 0, 0xC4, 8, 0x80, 0);
    func_001B03C0(func_0019D220(id), func_0019D1E0(id), 0xEC, 0x40, 0, 0, 6, 0x15, 0x80, 20.0f, 20.0f);
    func_002C2F70(b, 2, 0xEA, 0x90, 0, 0, 0x80);
    func_00120C98(buf, func_0019D370(id));
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(buf, 0x124, 0x93, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    for (i = 0; i < 2; i++) {
        func_002C2F70(b, *(volatile int *)&D_0038E7D0[i], D_0038E6D0[i][0] - 2, D_0038E6D0[i][1] - 2, 0, 0, 0x80);
    }
    for (i = 0; i < 8; i++) {
        func_002C2F70(b, ((volatile int *)D_0038E7D0)[i + 2], D_0038E6F0[i][0] - 2, D_0038E6F0[i][1] - 2, 0, 0, 0x80);
    }
    if (W.f340 < 7) {
        func_002C4DA0((u32 *)&c->f24, &c->f4C, 1, id);
        func_002C44C0(&c->f24, (T2C2Lv *)&c->f4C);
    } else {
        func_00310490(id, (T310Val *)&lv);
        func_002C4DA0((u32 *)&c->f24, (u32 *)&lv, 1, id);
        func_002C44C0(&c->f24, &lv);
    }
    func_002C2F70(b, 0xB, 0x14, 0xCA, 0, 0, 0x80);
    if (W.f340 < 5) {
        func_00314660(c->f74, 0, 0x5C, 0xCC, 0, 0x10, 0x10, 0x80, 0);
        func_002C2E40(c->f7C, 0, 0x6E, 0xDE, 0, 0x10, 0x10, 0x80, 0);
    } else {
                m = c->f78;
                func_00314660(T2C2_MAX7(c->f74 + m), 0, 0x5C, 0xCC, 0, 0x10, 0x10, 0x80, 0);
                m = c->f78;
                func_002C2E40(T2C2_MAX7(c->f7C + m), 0, 0x6E, 0xDE, 0, 0x10, 0x10, 0x80, 0);
    }
    for (j = 0; j < 4; j++) {
        func_002C2F70(b, *(volatile int *)&D_0038E600[j], D_0038E5C0[j][0] - 2, D_0038E5C0[j][1] - 2, 0, 0, 0x80);
    }
    if (c->f98 == 0) {
                for (i = 0; i < 4; i++) {
                    D_0047C0A4[0] = 6;
                    D_0047C0A8[0] = 6;
                    D_0047C0AC[0] = 6;
                    D_0047C0B0[0] = 6;
                    D_0047C0C0[0] = 16.0f;
                    D_0047C0C4[0] = 16.0f;
                    func_00146630(D_003896E4[0], D_0038E5E0[i][0], D_0038E5E0[i][1], 0, 0);
                    D_0047C0C0[0] = 16.0f;
                    D_0047C0C4[0] = 16.0f;
                    D_0047C0A4[0] = 5;
                    D_0047C0A8[0] = 5;
                    D_0047C0AC[0] = 5;
                    D_0047C0B0[0] = 5;
                }
        } else {
    if (W.f340 > 0) {
        if (W.f340 == 1) {
            T2C2_NUMR(W.cnt.f0, 0);
        } else if (W.f340 > 1) {
            T2C2_NUMR(c->f80, 0);
        }
        if (W.f340 == 2) {
            func_00314A80(D_0038E5E0[1][0], D_0038E5E0[1][1], 0x10, 0, 0, W.cnt.f0);
        } else if (W.f340 > 2) {
            func_00314A80(D_0038E5E0[1][0], D_0038E5E0[1][1], 0x10, 0, 0, c->f84);
        }
        if (W.f340 == 3) {
            T2C2_NUMR(W.cnt.f0, 2);
        } else if (W.f340 > 3) {
            T2C2_NUMR(c->f88, 2);
        }
        if (W.f340 == 4) {
            T2C2_NUMR(W.cnt.f0, 3);
        } else if (W.f340 > 4) {
            T2C2_NUMR(c->f8C, 3);
        }
        if (W.f340 == 5) {
            func_002C3E80(b, 0, c->f94);
            if (W.f358 >= 2) {
                if (--W.f37F <= 0) {
                    W.f340 = 6;
                }
            }
        } else if (W.f340 > 5) {
            func_002C3E80(b, 0, c->f94);
        }
        if (W.f340 == 6) {
                        i = c->f90;
                        if (i > 0x6F) {
                            i = 0x6F;
                        }
                        m = c->f50 + i;
                        if (m > 99999) {
                            m = 99999;
                        }
                        c->f50 = m;
                        c->f90 -= i;
                        if (c->f90 <= 0 || c->f50 >= 99999) {
                            if (c->f9C) {
                                func_002CC990();
                                func_002C4460();
                            }
                            W.f340 = 8;
                        }
            if (W.f385 % 2 == 0) {
                func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            W.f385++;
        } else if (W.f340 > 6) {
            W.f38C = func_002CC9B0(b, 0);
        }
    }
    if (!func_003149E0(&W.cnt)) {
        switch (W.f340) {
        case 0:
            break;
        case 1:
            if (--W.f37F > 0) {
                break;
            }
            W.f340++;
            v = c->f84 / 30 + 1;
            func_003149C0(&W.cnt, 0, c->f84, v <= 0 ? 1 : v);
            W.f37F = 5;
            break;
        case 2:
            if (--W.f37F > 0) {
                break;
            }
            W.f340++;
            v = c->f88 / 30 + 1;
            func_003149C0(&W.cnt, 0, c->f88, v <= 0 ? 1 : v);
            W.f37F = 5;
            break;
        case 3:
            if (--W.f37F > 0) {
                break;
            }
            W.f340++;
            v = c->f8C / 30 + 1;
            func_003149C0(&W.cnt, 0, c->f8C, v <= 0 ? 1 : v);
            W.f37F = 5;
            break;
        case 4:
            if (--W.f37F > 0) {
                break;
            }
            W.f340++;
            func_002C3AD0();
            W.f385 = 0;
            W.f37F = 0xF;
            break;
        case 8:
            break;
        }
    }
        }
    D_0047C0B8[0] = 1;
}

//@ func_002C5E50 0x2C5E50
void func_002C5E50(void)
{
    W.f348 = 5;
}

//@ func_002C5E60 0x2C5E60
static void func_002C5E60(void)
{
    W.f348 = 0;
    W.f37F = 5;
    func_002C50D0();
    func_002C4490();
    W.f364 = 0;
}

//@ func_002C5EA0 0x2C5EA0
void func_002C5EA0(T2C2E *e)
{
    int v;
    W.f364 = 1;
    W.f348 = 1;
    v = e->f28 / 30 + 1;
    func_003149C0(&W.cnt, 0, e->f28, v <= 0 ? 1 : v);
    W.f38C = 1;
}

//@ func_002C5F30 0x2C5F30
void func_002C5F30(T2C2E *e)
{
    int v;
    W.f364 = 0;
    W.f348 = 1;
    v = e->f28 / 30 + 1;
    func_003149C0(&W.cnt, 0, e->f28, v <= 0 ? 1 : v);
    W.f38C = 1;
}

/* the overview page of player p (StatePostBattle.c calls it with W.f1C, W.p, &W.e): the
   character's name and title, image 2, the icon loops on D_0038E6D0 / D_0038E6F0, the bar
   values (func_00310490, func_002C4DA0 mode 1, func_002C44C0), four labels,
   func_002CBBD0 with min(D_004E2FA8 + 1, 999), the four numbers of the W.f348 roll-up
   (D_0038E6B0; the third clamped to 9999999) and the step switch on W.f348 (jump table
   jtbl_0038E930; cases 4 / 5 share the tail). Written from scratch by study 216
   (docs/notes/batch216.md) with its two forms: the number position table D_0038E6B0
   `const` (its `lui` goes before the stack argument store) and the image id read volatile
   in the icon loops' argument lists (a pin: no plain spelling found). e is a local view
   T2C2E5. Applied in batch 215. */
//@ func_002C5FC0 0x2c5fc0
void func_002C5FC0(CpBuf *b, int p, T2C2E5 *e)
{
    T2C2Lv lv;
    char buf[0x80];
    int id;
    int i;
    int n;
    int v;
    id = ((GameState *)&D_004DEAB0)->pl[p].chara;
    D_0047C0B8[0] = 3;
    D_0047C0B4[0] = 0x15;
    func_00310390(0x18, 0xFD, 0, 0xC4, 8, 0x80, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = 20.0f;
    func_00146630(func_0019D120(buf, id), 0xEC, 0x40, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_002C2F70(b, 2, 0xEA, 0x90, 0, 0, 0x80);
    func_00120C98(buf, func_0019D370(id));
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(buf, 0x120, 0x92, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    for (i = 0; i < 2; i++) {
        func_002C2F70(b, *(volatile int *)&D_0038E7D0[i], D_0038E6D0[i][0] - 2, D_0038E6D0[i][1] - 2, 0, 0, 0x80);
    }
    for (i = 0; i < 8; i++) {
        func_002C2F70(b, ((volatile int *)D_0038E7D0)[i + 2], D_0038E6F0[i][0] - 2, D_0038E6F0[i][1] - 2, 0, 0, 0x80);
    }
    func_00310490(id, (T310Val *)&lv);
    func_002C4DA0((u32 *)e, (u32 *)&lv, 1, id);
    func_002C44C0(&e->lv, &lv);
    func_0031DD70(0x1B, 0x12, 0xCC, 0, -1, -1, 0, 0x80);
    func_0031DD70(0x1C, 0x12, 0xE6, 0, -1, -1, 0, 0x80);
    func_0031DD70(0x1D, 0x12, 0x106, 0, -1, -1, 0, 0x80);
    func_0031DD70(0x1A, 0x12, 0x140, 0, -1, -1, 0, 0x80);
    n = D_004E2FA8[0] + 1;
    func_002CBBD0(b, n < 999 ? n : 999, 0);
    if (W.f348 <= 0) {
        T2C2_NUM5(e->f34, 2);
    } else if (W.f348 > 0) {
        if (W.f348 == 1) {
            T2C2_NUM5(W.cnt.f0, 0);
        } else if (W.f348 > 1) {
            T2C2_NUM5(e->f28, 0);
        }
        if (W.f348 == 2) {
            T2C2_NUM5(W.cnt.f0, 1);
        } else if (W.f348 > 2) {
            T2C2_NUM5(e->f2C, 1);
        }
        if (W.f348 == 3) {
            v = e->f34 + W.cnt.f0;
            if (v > 9999999) {
                v = 9999999;
            }
            T2C2_NUM5(v, 2);
            if (v >= 9999999) {
                func_00314A70(&W.cnt);
            }
        } else if (W.f348 > 3) {
            T2C2_NUM5(T2C2_MAX7(e->f34 + e->f30), 2);
        } else if (W.f348 < 3) {
            T2C2_NUM5(T2C2_MAX7(e->f34), 2);
        }
        if (W.f348 == 4) {
            T2C2_NUM5(W.cnt.f0, 3);
        } else if (W.f348 > 4) {
            T2C2_NUM5(e->f38, 3);
        }
    }
    if (!func_003149E0(&W.cnt)) {
        switch (W.f348) {
        case 0:
            break;
        case 1:
            if (--W.f37F > 0) {
                break;
            }
            W.f348++;
            n = e->f2C / 30 + 1;
            func_003149C0(&W.cnt, 0, e->f2C, n <= 0 ? 1 : n);
            W.f37F = 5;
            break;
        case 2:
            if (--W.f37F > 0) {
                break;
            }
            W.f348++;
            n = e->f30 / 30 + 1;
            func_003149C0(&W.cnt, 0, e->f30, n <= 0 ? 1 : n);
            W.f37F = 5;
            break;
        case 3:
            if (--W.f37F > 0) {
                break;
            }
            W.f348++;
            n = e->f38 / 30 + 1;
            func_003149C0(&W.cnt, 0, e->f38, n <= 0 ? 1 : n);
            W.f37F = 5;
            break;
        case 4:
            if (--W.f37F > 0) {
                break;
            }
            W.f348++;
            W.f37F = 5;
        case 5:
            W.f38C = 0;
            break;
        }
    }
    D_0047C0B8[0] = 1;
}

//@ func_002C68A0 0x2C68A0
void func_002C68A0(T2C2D *d, int p)
{
    if (d->f68) {
        func_002CC990();
        func_002C4460();
    }
    d->f28 = func_003109D0(T2C2_GS->f43D0[p].id, 8);
    func_002C3CA0();
    W.f344 = 8;
}

//@ func_002C6920 0x2C6920
static void func_002C6920(void)
{
    W.f344 = 0;
    W.f37F = 5;
    func_002C50D0();
    func_002C4490();
}

//@ func_002C6960 0x2C6960
void func_002C6960(T2C2D *d)
{
    int v;
    W.f344 = 1;
    v = d->f50 / 30 + 1;
    func_003149C0(&W.cnt, 0, d->f50, v <= 0 ? 1 : v);
    W.f38C = 1;
}

/* the page of player p's own item (batch 201's parked draft, 98.7%; MATCH with study 216's
   two forms, docs/notes/batch216.md, applied in batch 215): the number position table
   D_0038E630 `const` (the `lui` of its rows before the stack argument store
   `sd zero, 0(sp)` in the four else arms) and the image id of each icon loop read volatile
   in the argument list (`*(volatile int *)&D_0038E7D0[i]`, the second loop
   `((volatile int *)D_0038E7D0)[i + 2]`: t2 = 0x80 before `addiu a2, x, -2`; a pin, no
   plain spelling found) */
//@ func_002C69E0 0x2c69e0
void func_002C69E0(void *a, CpBuf *b, CpBuf *c, int p, T2C2D *d)
{
    T2C2Lv lv;
    int id;
    int i;
    int j;
    int n;
    u32 t;

    id = ((GameState *)&D_004DEAB0)->f43D0[p].f0;
    D_0047C0B8[0] = 3;
    D_0047C0B4[0] = 0x15;
    func_00310390(0x18, 0x139, 0, 0xC4, 8, 0x80, 0);
    func_001B03C0(func_0019D340(id), func_0019D310(id), 0xEC, 0x40, 0, 0, 6, 0x15, 0x80, 20.0f, 20.0f);
    func_00315170(a, 0xEC, 0x5E, 0x14, 0x14, 0, id);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(D_00381F40[D_00379F10[id].f0], 0x104, 0x61, 0x98, 0x10, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_001B1890(c, id, 0x1A0, 0x64, 0, 0x48, 0x52, 0x80, 0, 0);
    for (i = 0; i < 2; i++) {
        func_002C2F70(b, *(volatile int *)&D_0038E7D0[i], D_0038E6E0[i][0] - 2, D_0038E6E0[i][1] - 2, 0, 0, 0x80);
    }
    for (i = 0; i < 8; i++) {
        func_002C2F70(b, ((volatile int *)D_0038E7D0)[i + 2], D_0038E6F0[i][0] - 2, D_0038E6F0[i][1] - 2, 0, 0, 0x80);
    }
    if (W.f344 < 6) {
        func_002C4DA0(&d->f24, &d->f24, 0, id);
        func_002C4840((T2C2Lv *)&d->f24, (T2C2Lv *)&d->f24);
    } else {
        func_00310830(id, (T310Val *)&lv);
        func_002C4DA0(&d->f24, (u32 *)&lv, 0, id);
        func_002C4840((T2C2Lv *)&d->f24, &lv);
    }
    for (j = 0; j < 4; j++) {
        func_002C2F70(b, *(volatile int *)&D_0038E690[j], D_0038E610[j][0] - 2, D_0038E610[j][1] - 2, 0, 0, 0x80);
    }
    if (W.f344 > 0) {
        if (W.f344 == 1) {
            T2C2_NUM4(W.cnt.f0, 0);
        } else {
            T2C2_NUM4(d->f50, 0);
        }
        if (W.f344 == 2) {
            T2C2_NUM4(W.cnt.f0, 1);
        } else if (W.f344 > 2) {
            T2C2_NUM4(d->f54, 1);
        }
        if (W.f344 == 3) {
            T2C2_NUM4(W.cnt.f0, 2);
        } else if (W.f344 > 3) {
            T2C2_NUM4(d->f58, 2);
        }
        if (W.f344 == 4) {
            T2C2_NUM4(W.cnt.f0, 3);
        } else if (W.f344 > 4) {
            T2C2_NUM4(d->f5C, 3);
        }
        if (W.f344 == 5) {
            n = d->f60;
            if (n > 0x6F) {
                n = 0x6F;
            }
            t = d->f28 + n;
            if (t > 99999) {
                t = 99999;
            }
            d->f28 = t;
            d->f60 -= n;
            if (d->f60 <= 0 || d->f28 >= 99999) {
                if (d->f68) {
                    func_002C50D0();
                    func_002CC990();
                    func_002C4460();
                }
                W.f344 = 7;
            }
            if (W.f385 % 2 == 0) {
                func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            W.f385++;
        } else if (W.f344 > 5) {
            W.f38C = func_002CC9B0(b, 0);
        }
    }
    if (!func_003149E0(&W.cnt)) {
        switch (W.f344) {
        case 0:
            break;
        case 1:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 5;
            W.f344++;
            n = d->f54 / 30 + 1;
            func_003149C0(&W.cnt, 0, d->f54, n <= 0 ? 1 : n);
            break;
        case 2:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 5;
            W.f344++;
            n = d->f58 / 30 + 1;
            func_003149C0(&W.cnt, 0, d->f58, n <= 0 ? 1 : n);
            break;
        case 3:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 0xF;
            W.f344++;
            n = d->f5C / 30 + 1;
            func_003149C0(&W.cnt, 0, d->f5C, n <= 0 ? 1 : n);
            break;
        case 4:
            if (--W.f37F > 0) {
                break;
            }
            W.f385 = 0;
            W.f344++;
            break;
        case 8:
            break;
        }
    }
    D_0047C0B8[0] = 1;
}

//@ func_002C7290 0x2C7290
static void func_002C7290(void)
{
    W.f344 = 0;
    W.f37F = 5;
    func_002C50D0();
    func_002C4490();
}

//@ func_002C72D0 0x2C72D0
void func_002C72D0(T2C2D *d)
{
    int v;
    W.f344 = 1;
    v = d->f50 / 30 + 1;
    func_003149C0(&W.cnt, 0, d->f50, v <= 0 ? 1 : v);
    W.f38C = 1;
}

/* the experience page of player p (batch 193's parked draft, 99.0%; MATCH with study 216's
   two forms, applied in batch 215): the number position table D_0038E670 `const` and the
   image id of the two icon loops read volatile in the argument list (a pin, as
   func_002C69E0); the third loop (D_0038E6A0, no -2) stays plain */
//@ func_002C7350 0x2c7350
void func_002C7350(void *a, CpBuf *b, CpBuf *c, int p, T2C2D *d)
{
    T2C2Lv lv;
    u8 buf[0x80];
    int id;
    int i;
    int j;
    int n;
    u32 t;
    int x;
    id = ((GameState *)&D_004DEAB0)->f43D0[p].f0;
    D_0047C0B8[0] = 3;
    D_0047C0B4[0] = 0x15;
    func_00310390(0x18, 0x139, 0, 0xC4, 8, 0x80, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = 20.0f;
    func_00146630(func_0019D260(buf, id), 0xEC, 0x40, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_00315170(a, 0xEC, 0x5E, 0x14, 0x14, 0, id);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(D_00381F40[D_00379F10[id].f0], 0x104, 0x61, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_001B1890(c, id, 0x19F, 0x65, 0, 0x48, 0x52, 0x80, 0, 0);
    for (i = 0; i < 2; i++) {
        func_002C2F70(b, *(volatile int *)&D_0038E7D0[i], D_0038E6E0[i][0] - 2, D_0038E6E0[i][1] - 2, 0, 0, 0x80);
    }
    for (i = 0; i < 8; i++) {
        func_002C2F70(b, ((volatile int *)D_0038E7D0)[i + 2], D_0038E6F0[i][0] - 2, D_0038E6F0[i][1] - 2, 0, 0, 0x80);
    }
    if (W.f344 < 6) {
        func_002C4DA0(&d->f24, &d->f24, 0, id);
        func_002C4840((T2C2Lv *)&d->f24, (T2C2Lv *)&d->f24);
    } else {
        func_00310830(id, (T310Val *)&lv);
        func_002C4DA0(&d->f24, (u32 *)&lv, 0, id);
        func_002C4840((T2C2Lv *)&d->f24, &lv);
    }
    for (j = 0; j < 3; j++) {
        func_002C2F70(b, D_0038E6A0[j], D_0038E650[j][0], D_0038E650[j][1], 0, 0, 0x80);
    }
    if (W.f344 > 0) {
        if (W.f344 == 1) {
            T2C2_NUM(W.cnt.f0, 0);
        } else if (W.f344 > 0) {
            T2C2_NUM(d->f50, 0);
        }
        if (W.f344 == 2) {
            T2C2_NUM(W.cnt.f0, 1);
        } else if (W.f344 > 2) {
            T2C2_NUM(d->f54, 1);
        }
        if (W.f344 == 4) {
            T2C2_NUM(W.cnt.f0, 2);
        } else if (W.f344 > 4) {
            T2C2_NUM(d->f5C, 2);
        }
        if (W.f344 == 5) {
            n = d->f60;
            if (n > 0x6F) {
                n = 0x6F;
            }
            t = d->f28 + n;
            if (t > 99999) {
                t = 99999;
            }
            d->f28 = t;
            d->f60 -= n;
            if (d->f60 <= 0 || d->f28 >= 99999) {
                if (d->f68) {
                    func_002C50D0();
                    func_002CC990();
                    func_002C4460();
                }
                W.f344 = 7;
            }
            if (W.f385 % 2 == 0) {
                func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            W.f385++;
        } else if (W.f344 > 5) {
            W.f38C = func_002CC9B0(b, 0);
        }
    }
    if (!func_003149E0(&W.cnt)) {
        switch (W.f344) {
        case 0:
            break;
        case 1:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 5;
            W.f344 = 2;
            n = d->f54 / 30 + 1;
            func_003149C0(&W.cnt, 0, d->f54, n <= 0 ? 1 : n);
            break;
        case 2:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 0xF;
            W.f344 = 4;
            n = d->f5C / 30 + 1;
            if (n <= 0) {
                n = 1;
            }
            func_003149C0(&W.cnt, 0, d->f5C, n);
            break;
        case 4:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 0xF;
            W.f344++;
            W.f385 = 0;
            break;
        case 8:
            break;
        }
    }
    D_0047C0B8[0] = 1;
}

/* draws the item page: the item the player got, four rows of the record list, the list buttons
   and the scroll bar */
//@ func_002C7B50 0x2c7b50
void func_002C7B50(void *a, CpBuf *b, CpBuf *c, u8 row, u8 pos, u8 f, int g, T2C2A *h, T2C2List *l,
                   u8 j)
{
    s16 r[4];
    u8 fl;
    u8 buf[0x80];
    int done;
    int hide;
    int top;
    int i;
    T2C2Sw sel;
    int idx;
    int y;
    done = func_001B4EF0(&W.lerp[30], r, &fl, 0, 1.0f) ? 0 : 1;
    W.f38C = done;
    if ((done || g != 4) && (done || r[2] >= W.lerp[30].cur[2]) && (!W.f390 || W.lerp[30].tgt[2] < r[2])) {
        hide = (r[2] < W.lerp[30].cur[2] || r[2] == 0) ? 1 : 0;
        func_00316E10(a, b, r[0], r[1], r[2], r[3], 0, &h->e[j], 0, hide);
        if (!hide) {
            func_00120820(buf, D_00388EC0[0x20E], j + 1, h->n);
            func_0030B610(buf, r[0] + 0xD8, r[1] + 6, 0, 0, 6, 16.0f);
        }
    }
    top = pos - row;
    for (i = 0, idx = top, y = 0x4E; i < 4; i++, idx++, y += 0x42) {
        sel = i == row && g == 3;
        if (i == row) {
            done = (func_001B4EF0(&W.lerp[29], r, &fl, 0, 1.0f) ? 0 : 1);
            W.f38C = done || W.f38C;
            func_002C3610(a, b, c, r[0], y, 0, &l->it[(u32)idx], sel);
        } else {
            func_002C3610(a, b, c, 0xF6, y, 0, &l->it[(u32)idx], sel);
        }
    }
    if (g == 2 || g == 3) {
        func_002C2AA0(c, D_0036D010, 2, f, 0, 1);
    } else if (g == 4) {
        func_002C2AA0(c, D_0036D010, 2, f, 0, 0);
    }
    func_001A8860(0x1E0, 0x4E, 0, 0x10, 0x106, 0x80, 8, 4, top, 0);
}

/* the description box of item id (< 0x28: an item with its name plate; 0x28..0x34: the
   specials, two of them print a number of W.f36C into the text); a and b are not used. The
   message index in a block-local int: in place, id + 0xD4 folds into the address. u8 lv (batch
   215): passed on as the u8 of func_0031B090 / 0x31D170, so no andi here, and its caller
   func_002C8EA0 passes its own u8 v without one. */
//@ func_002C7EC0 0x2C7EC0
static void func_002C7EC0(int a, int b, int x, int y, int k, int id, u8 lv)
{
    int o = W.f36C;
    u8 buf[0x100];
    func_0030DBC0(x, y, 0, 0x160, 0x3A, 0x80, k);
    if (id < 0x28 && ((T2C2Tbl1B98 *)D_00378680)->r[id].b[5] == 3) {
        func_00319D40(x, y, 0, 0x160, 0x3A, D_0039C298, 0, 0x32);
    }
    if (id < 0x28) {
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        {
            int j = id + 0xD4;
            func_00146F10((void *)D_00388EC0[j], x + 0x10, y + 0x22, 0x140, 0x10, k, 0);
        }
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        func_0031B090(x + 0x10, y + 8, 0, 0x92, 0x1A, 0x80, 0x80, k, id, lv);
    } else if (id < 0x35) {
        func_0031D170(x + 0x10, y + 8, 0, 0x92, 0x1A, 0x80, 0x80, k, id - 0x28, lv);
        if (id - 0x28 == 0) {
            int j = id + 0xD4;
            func_00120820(buf, (char *)D_00388EC0[j], func_0030C090(o, 0));
        } else if (id - 0x28 == 4) {
            int j = id + 0xD4;
            func_00120820(buf, (char *)D_00388EC0[j], func_0030C090(o, 5));
        } else {
            int j = id + 0xD4;
            func_00120820(buf, (char *)D_00388EC0[j]);
        }
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(buf, x + 0x10, y + 0x22, 0x140, 0x10, k, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
    }
}

//@ func_002C81F0 0x2c81f0
void func_002C81F0(void)
{
    W.f35C = 0;
    W.f382 = 0;
    W.f2C0 = -1.5707964f;
    W.f2C8 = 0x80;
    W.f2A0[0] = 1.5f;
    W.f2A0[1] = 1.5f;
    W.f2A0[2] = 1.5f;
    W.f2C4 = 0;
    W.f2C9 = 0x80;
    W.f2B0[0] = 1.0f;
    W.f2B0[1] = 1.0f;
    W.f2B0[2] = 1.0f;
    W.f2CB = 0;
    W.f2CA = 0xF;
    t2c_at(&W.lerp[16], 0x71, 0x104, 0x130, 0x60, 0x40);
    t2c_to(&W.lerp[16], 0x71, 0x104, 0x130, 0x60, 0x80, 5);
}

//@ func_002C8300 0x2C8300
static void func_002C8300(void)
{
    W.f35C = 1;
    W.f382 = 0;
    W.f2C0 = -1.5707964f;
    W.f2C8 = 0x80;
    W.f2A0[1] = 1.5f;
    W.f2A0[0] = 1.5f;
    W.f2C4 = 0;
    W.f2A0[2] = 1.5f;
    W.f2C9 = 0x80;
    W.f2B0[0] = 1.0f;
    W.f2B0[1] = 1.0f;
    W.f2B0[2] = 1.0f;
    W.f2CB = 0;
    W.f2CA = 0xF;
    t2c_at(&W.lerp[16], 0x71, 0x104, 0x130, 0x60, 0x40);
    t2c_to(&W.lerp[16], 0x71, 0x104, 0x130, 0x60, 0x80, 5);
}

/* the other result page's slide-in (batch 189; only the asm func_002C2160 calls it): as
   func_002C8960 with other positions, f34C / f350 / f354 cleared and W.f38C left alone */
//@ func_002C8410 0x2c8410
static void func_002C8410(void)
{
    W.f37C = 0;
    W.f37D = 0;
    W.f37E = 0;
    W.f34C = 0;
    W.f350 = 0;
    W.f354 = 0;
    t2c_at(&W.lerp[4], -0x160, 0x5C, 0x160, 0x3A, 0x80);
    t2c_to(&W.lerp[4], 0x50, 0x5C, 0x160, 0x3A, 0, 0xA);
    t2c_at(&W.lerp[5], -0x160, 0xDC, 0x160, 0x3A, 0);
    t2c_to(&W.lerp[5], 0x50, 0xDC, 0x160, 0x3A, 0x80, 0xA);
    t2c_at(&W.lerp[6], -0x160, 0x9C, 0x160, 0x3A, 0x80);
    t2c_to(&W.lerp[6], 0x50, 0x9C, 0x160, 0x3A, 0, 0xA);
    t2c_at(&W.lerp[7], -0x200, 0x85, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[7], 0, 0x85, 0x200, 0x18, 0x20, 2);
    t2c_at(&W.lerp[8], -0x200, 0xED, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[8], 0, 0xED, 0x200, 0x18, 0x20, 2);
    t2c_at(&W.lerp[9], -0x200, 0xB9, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[9], 0, 0xB9, 0x200, 0x18, 0x20, 2);
    t2c_at(&W.lerp[10], 0xCA, 0x72, 0x100, 0x40, 0);
    t2c_to(&W.lerp[10], 0xCA, 0x72, 0x100, 0x40, 0x80, 0xA);
    t2c_at(&W.lerp[11], 0xCA, 0xDA, 0x100, 0x40, 0);
    t2c_to(&W.lerp[11], 0xCA, 0xDA, 0x100, 0x40, 0x80, 0xA);
    t2c_at(&W.lerp[12], 0xCA, 0xA6, 0x100, 0x40, 0);
    t2c_to(&W.lerp[12], 0xCA, 0xA6, 0x100, 0x40, 0x80, 0xA);
    t2c_at(&W.lerp[13], 0xDF, 0x65, 0x130, 0x58, 0);
    t2c_to(&W.lerp[13], 0x12B, 0x7B, 0x98, 0x2C, 0x80, 5);
    t2c_at(&W.lerp[14], 0xDF, 0xCD, 0x130, 0x58, 0);
    t2c_to(&W.lerp[14], 0x12B, 0xE3, 0x98, 0x2C, 0x80, 5);
    t2c_at(&W.lerp[15], 0xDF, 0x99, 0x130, 0x58, 0);
    t2c_to(&W.lerp[15], 0x12B, 0xAF, 0x98, 0x2C, 0x80, 5);
}

/* a result page's slide-in (batch 189; StatePostBattle.c calls it): flags f37C-f37E cleared, f34C / f350 / f354 set,
   the interpolators 4-15 (4-6 slide in from x -0x160, 7-9 from -0x200, 10-12 fade in in place,
   13-15 move and fade in) */
//@ func_002C8960 0x2c8960
void func_002C8960(void)
{
    W.f37C = 0;
    W.f37D = 0;
    W.f37E = 0;
    W.f34C = 1;
    W.f350 = 1;
    W.f354 = 1;
    t2c_at(&W.lerp[4], -0x160, 0x5C, 0x160, 0x3A, 0x80);
    t2c_to(&W.lerp[4], 0x50, 0x5C, 0x160, 0x3A, 0, 0xA);
    t2c_at(&W.lerp[5], -0x160, 0xDC, 0x160, 0x3A, 0);
    t2c_to(&W.lerp[5], 0x50, 0xDC, 0x160, 0x3A, 0x80, 0xA);
    t2c_at(&W.lerp[6], -0x160, 0x9C, 0x160, 0x3A, 0x80);
    t2c_to(&W.lerp[6], 0x50, 0x9C, 0x160, 0x3A, 0, 0xA);
    t2c_at(&W.lerp[7], -0x200, 0x98, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[7], 0, 0x98, 0x200, 0x18, 0x20, 2);
    t2c_at(&W.lerp[8], -0x200, 0x118, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[8], 0, 0x118, 0x200, 0x18, 0x20, 2);
    t2c_at(&W.lerp[9], -0x200, 0xD8, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[9], 0, 0xD8, 0x200, 0x18, 0x20, 2);
    t2c_at(&W.lerp[10], 0xD7, 0x88, 0xE6, 0x39, 0);
    t2c_to(&W.lerp[10], 0xD7, 0x88, 0xE6, 0x39, 0x80, 0xA);
    t2c_at(&W.lerp[11], 0xD7, 0x108, 0xE6, 0x39, 0);
    t2c_to(&W.lerp[11], 0xD7, 0x108, 0xE6, 0x39, 0x80, 0xA);
    t2c_at(&W.lerp[12], 0xD7, 0xC8, 0xE6, 0x39, 0);
    t2c_to(&W.lerp[12], 0xD7, 0xC8, 0xE6, 0x39, 0x80, 0xA);
    t2c_at(&W.lerp[13], 0xEB, 0x75, 0x110, 0x4E, 0);
    t2c_to(&W.lerp[13], 0x12F, 0x88, 0x88, 0x27, 0x80, 5);
    t2c_at(&W.lerp[14], 0xEB, 0xF5, 0x110, 0x4E, 0);
    t2c_to(&W.lerp[14], 0x12F, 0x108, 0x88, 0x27, 0x80, 5);
    t2c_at(&W.lerp[15], 0xEB, 0xB5, 0x110, 0x4E, 0);
    t2c_to(&W.lerp[15], 0x12F, 0xC8, 0x88, 0x27, 0x80, 5);
    W.f38C = 1;
}

/* the pick-up slide of row k (func_002C9C80 calls it; func_002C8960 / 0x2C8410 set it up, func_002C9C30
   ends it): W.f34C[k] 1 steps the counter W.f37C[k] - the description box sliding in on
   interpolator 4+k (func_002C7EC0), from step 10 the flash bar 7+k (image 0x65) with additive
   alpha, re-aimed at steps 11 and 14, from 12 the image f+0x5C on 10+k, from 20 the image
   f+0x66 and f+0x1E on 13+k; step 24 plays the sound, sets W.f34C[k] to 2 and (f == 0, W.f35C
   == 0) starts func_002C8300. W.f34C[k] 2 draws the end positions. Returns 1 while sliding.
   Batch 215, 3 runs: the interpolators as (&W.lerp[g])[k] (W.lerp[g + k] computes (g + k) * 0x14
   and keeps &W in a register: 62.6%), the state pointer as (int *)&W.f34C + k (the cast keeps the
   folded symbol D_005C509C; &(&W.f34C)[k] gives &W + 0x34C: 95.0%), and v u8 with u8 all the way
   down (func_002C7EC0's lv and its callees' lv u8: with an int lv MWCC puts an andi at every use
   of v and changes the s-register order; int v instead matches here but moves the caller
   func_002C9C80's lbu of e->v). */
#define T2C2_L(g) (&W.lerp[g])[k]
/* the GS ALPHA_2 register through a packet of func_001051D0 */
#define T2C2_ALPHA(pk, v) \
    pk = func_001051D0(); \
    pk[2] = v; \
    pk[3] = 0x43; \
    func_00105310(pk, c)
#define T2C2_LDRAW(lp, img) \
    func_001B4EF0(lp, r, &al, 0, 1.0f); \
    func_001B1890(b, img, r[0], r[1], 0, r[2], r[3], al, c, 0)
#define T2C2_LDRAW80(lp, img) \
    func_001B4EF0(lp, r, &al, 0, 1.0f); \
    func_001B1890(b, img, r[0], r[1], 0, r[2], r[3], 0x80, c, 0)
#define T2C2_BOX() func_002C7EC0((int)a, (int)b, T2C2_L(4).tgt[0], T2C2_L(4).tgt[1], c, id, v)
//@ func_002C8EA0 0x2c8ea0
static int func_002C8EA0(void *a, CpBuf *b, int c, int id, int f, int k, u8 v)
{
    s16 r[4];
    u8 al;
    u64 *pk;
    int *st = (int *)&W.f34C + k;
    if (*st == 0) {
        return 0;
    }
    if (*st == 1) {
        (&W.f37C)[k]++;
        if ((&W.f37C)[k] < 10) {
            func_001B4EF0(&T2C2_L(4), r, &al, 0, 1.0f);
            func_002C7EC0((int)a, (int)b, r[0], r[1], c, id, v);
        } else if ((&W.f37C)[k] < 11) {
            T2C2_BOX();
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(7), 0x65);
        } else if ((&W.f37C)[k] == 11) {
            T2C2_BOX();
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(7), 0x65);
            t2c_put(&T2C2_L(7), r[0], r[1], r[2], r[3], al);
            t2c_to(&T2C2_L(7), r[0], r[1] - 2, r[2], 0x1C, al, 3);
        } else if ((&W.f37C)[k] < 14) {
            T2C2_BOX();
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(7), 0x65);
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(10), f + 0x5C);
        } else if ((&W.f37C)[k] == 14) {
            T2C2_BOX();
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(7), 0x65);
            t2c_put(&T2C2_L(7), r[0], r[1], r[2], r[3], al);
            t2c_to(&T2C2_L(7), r[0], r[1], 0x200, 0x1C, 0, 5);
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(10), f + 0x5C);
        } else if ((&W.f37C)[k] < 19) {
            T2C2_BOX();
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(7), 0x65);
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(10), f + 0x5C);
        } else if ((&W.f37C)[k] == 19) {
            T2C2_BOX();
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(7), 0x65);
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(10), f + 0x5C);
        } else if ((&W.f37C)[k] < 24) {
            T2C2_BOX();
            T2C2_LDRAW80(&T2C2_L(10), f + 0x66);
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(10), f + 0x5C);
            T2C2_LDRAW(&T2C2_L(13), f + 0x1E);
        } else if ((&W.f37C)[k] == 24) {
            func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
            T2C2_BOX();
            T2C2_LDRAW80(&T2C2_L(10), f + 0x66);
            T2C2_ALPHA(pk, 0x48);
            T2C2_LDRAW(&T2C2_L(10), 0x5C);
            T2C2_LDRAW(&T2C2_L(13), f + 0x1E);
            *st = 2;
            if (f == 0 && W.f35C == 0) {
                func_002C8300();
            }
        }
        T2C2_ALPHA(pk, 0x44 | ((u64)0x80 << 32));
        return 1;
    }
    if (*st == 2) {
        T2C2_BOX();
        func_001B1890(b, f + 0x66, T2C2_L(10).tgt[0], T2C2_L(10).tgt[1], 0, T2C2_L(10).tgt[2], T2C2_L(10).tgt[3], 0x80, c, 0);
        func_001B1890(b, f + 0x1E, T2C2_L(13).tgt[0], T2C2_L(13).tgt[1], 0, T2C2_L(13).tgt[2], T2C2_L(13).tgt[3], 0x80, c, 0);
    }
    T2C2_ALPHA(pk, 0x44 | ((u64)0x80 << 32));
    return 0;
}

//@ func_002C9C30 0x2C9C30
void func_002C9C30(void)
{
    W.f354 = 2;
    W.f34C = 2;
    W.f350 = 2;
    W.f37E = 0x19;
    W.f37C = 0x19;
    W.f37D = 0x19;
    W.f38C = 0;
}

/* the pick-ups of the page: one or two (the second once the first has rolled in) */
//@ func_002C9C80 0x2C9C80
void func_002C9C80(void *a, void *b, T2C2Get *e, u8 n)
{
    if (n == 1) {
        func_002C8EA0(a, b, 0, e[0].id, e[0].f5, 2, e[0].v);
        if (W.f37E >= 0x18) {
            W.f38C = 0;
        }
    } else if (n == 2) {
        func_002C8EA0(a, b, 0, e[0].id, e[0].f5, 0, e[0].v);
        if (W.f37C >= 0x18) {
            func_002C8EA0(a, b, 0, e[1].id, e[1].f5, 1, e[1].v);
            if (W.f37D >= 0x18) {
                W.f38C = 0;
            }
        }
    }
}

//@ func_002C9D70 0x2c9d70
void func_002C9D70(void)
{
    func_0030C160((TbfBlink *)&W.b1);
    func_0030C190((TbfBlink *)&W.b1, 1.0f, 0x40, 0x40, 0, 0);
    W.b1.f4 = W.b1.f6;
    W.b1.f8 = 1;
    W.b1.fC = 0;
}

/* the blinking new step of a counter row (batch 193; func_002CA5A0 / 0x2CAA70 call it): a frame
   sprite of texture 0x3F7D, the step of kind 4 / 7 / 3 (func_0030C040 kind 1 / 0 / 3) drawn
   normally and once more with alpha v, then tu_002BBF00.c func_002BF6C0's glow sprite (texture
   0x3F7C) at x - 8, y + 0xB written out in the function (as an inline: 94.1%) */
//@ func_002C9DE0 0x2c9de0
static void func_002C9DE0(int slot, int kind, int x, int y, int k, u8 v)
{
    u64 *p;
    u64 *q;
    u64 c;
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F7D), 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F7D);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(0xC88, 0x308);
    p[7] = SCE_GS_SET_UV(0xDF8, 0x478);
    p[6] = SCE_GS_SET_XYZ(T2C2_X(x - 2), T2C2_Y(T2C2_SY(y - 4)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(T2C2_X(x + 0x16), T2C2_Y(T2C2_SY(y + 0x14)), 0xFFFE);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    func_00105A20(p, k);
    switch (kind) {
    case 4:
        func_0030C040(slot, 1, x, y, 0, 0x80, k, 0x14, 0x14);
        q = func_001051D0();
        q[2] = 0x48;
        q[3] = 0x43;
        func_00105310(q, k);
        func_0030C040(slot, 1, x, y, 0, v, k, 0x14, 0x14);
        q = func_001051D0();
        q[2] = 0x44 | ((u64)0x80 << 32);
        q[3] = 0x43;
        func_00105310(q, k);
        break;
    case 7:
        func_0030C040(slot, 0, x, y, 0, 0x80, k, 0x14, 0x14);
        q = func_001051D0();
        q[2] = 0x48;
        q[3] = 0x43;
        func_00105310(q, k);
        func_0030C040(slot, 0, x, y, 0, v, k, 0x14, 0x14);
        q = func_001051D0();
        q[2] = 0x44 | ((u64)0x80 << 32);
        q[3] = 0x43;
        func_00105310(q, k);
        break;
    case 3:
        func_0030C040(slot, 3, x, y, 0, 0x80, k, 0x14, 0x14);
        q = func_001051D0();
        q[2] = 0x48;
        q[3] = 0x43;
        func_00105310(q, k);
        func_0030C040(slot, 3, x, y, 0, v, k, 0x14, 0x14);
        q = func_001051D0();
        q[2] = 0x44 | ((u64)0x80 << 32);
        q[3] = 0x43;
        func_00105310(q, k);
        break;
    }
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F7C), 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F7C);
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, v & 0xFF, 0x3F800000);
    p[4] = c;
    p[5] = SCE_GS_SET_UV(0xE08, 0x308);
    p[7] = SCE_GS_SET_UV(0xFF8, 0x3F8);
    p[6] = SCE_GS_SET_XYZ(T2C2_X(x - 8), T2C2_Y(T2C2_SY(y + 0xB)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(T2C2_X(x + 0x18), T2C2_Y(T2C2_SY(y + 0x1B)), 0xFFFE);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    func_00105A20(p, k + 1);
    q = func_001051D0();
    q[2] = 0x48;
    q[3] = 0x43;
    func_00105310(q, k + 1);
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F7C), 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F7C);
    p[4] = c;
    p[5] = SCE_GS_SET_UV(0xE08, 0x308);
    p[7] = SCE_GS_SET_UV(0xFF8, 0x3F8);
    p[6] = SCE_GS_SET_XYZ(T2C2_X(x - 8), T2C2_Y(T2C2_SY(y + 0xB)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(T2C2_X(x + 0x18), T2C2_Y(T2C2_SY(y + 0x1B)), 0xFFFE);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (u8)v, 0x3F800000);
    func_00105A20(p, k + 1);
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);
    q[3] = 0x43;
    func_00105310(q, k + 1);
}

/* the counters of a result page (batch 189; tu_002BBF00.c calls it with k = 0): r0 = the new
   value, r1 = the old one against the limit tables D_0038E538 (11) / D_0038E548 (7); the row
   set idx 0 or 4 of D_0036CF10 by r0 < 4. Filled marks (func_002D2660 / 0x2D2AC0) for each
   limit r0 reached, then two counter rows: a counter step (func_0030C040) for each limit r1
   reached, the blinking new step (func_002C9DE0 with W.b1's value) for each one only r0 reached,
   and the row ends. Declaration order (v first, yo1 before xo1, yo2 before xo2) gives the
   original's registers and the stack slots of the spilled v / xo2 / yo2 */
//@ func_002CA5A0 0x2ca5a0
void func_002CA5A0(int k, u8 r0, u8 r1, int p)
{
    u8 v;
    int idx;
    int yo1;
    int xo1;
    int yo2;
    int xo2;
    int i;
    int x;
    int y;
    func_00105980(func_00107040(D_004E3070[0], 0x3F06), 0);
    func_00105980(func_00107040(D_004E3070[0], 0x3F05), 0);
    func_00105980(func_00107040(D_004E3070[0], 0x3EF9), 0);
    if (r0 < 4) {
        xo2 = 8;
        idx = 0;
        xo1 = 0x10;
        yo2 = 6;
        yo1 = 2;
    } else {
        idx = 4;
        xo1 = 8;
        yo1 = 2;
        xo2 = 3;
        yo2 = 4;
    }
    for (i = 0; i < 11; i++) {
        if (r0 >= D_0038E538[i]) {
            func_002D2660(xo1 + (D_0036CF10[idx].x + i * D_0036CF10[idx].dx), yo1 + D_0036CF10[idx].y, 0x18, 0x10, k, 0x80);
        }
    }
    for (i = 0; i < 7; i++) {
        if (r0 >= D_0038E548[i]) {
            func_002D2AC0(xo2 + (D_0036CF10[idx].x + i * D_0036CF10[idx].dx), yo2 + D_0036CF10[idx].y, 0x20, 0x20, k, 0x80);
        }
    }
    v = func_0030C1B0(&W.b1);
    x = D_0036CF10[idx].x;
    y = D_0036CF10[idx].y;
    func_0030C040(p, 0, x, y, 0, 0x80, k, 0x14, 0x14);
    for (i = 0; i < 11; i++) {
        if (r1 >= D_0038E538[i]) {
            x += D_0036CF10[idx].dx;
            func_0030C040(p, 0, x, y, 0, 0x80, k, 0x14, 0x14);
        } else if (r0 >= D_0038E538[i]) {
            x += D_0036CF10[idx].dx;
            func_002C9DE0(p, 7, x, y, k, v);
        } else {
            break;
        }
    }
    x = D_0036CF10[idx + 1].x;
    y = D_0036CF10[idx + 1].y;
    func_0030C040(p, 1, x, y, 0, 0x80, k, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (r1 >= D_0038E548[i]) {
            x += D_0036CF10[idx + 1].dx;
            func_0030C040(p, 1, x, y, 0, 0x80, k, 0x14, 0x14);
        } else if (r0 >= D_0038E548[i]) {
            x += D_0036CF10[idx + 1].dx;
            func_002C9DE0(p, 4, x, y, k, v);
        } else {
            break;
        }
    }
    x = D_0036CF10[idx + 1].x;
    func_0030C040(p, 3, x, D_0036CF10[idx + 2].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 0, x + 0x16, D_0036CF10[idx + 2].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 3, x, D_0036CF10[idx + 3].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 1, x + 0x16, D_0036CF10[idx + 3].y, 0, 0x80, k, 0x14, 0x14);
}

/* func_002CA5A0's twin for the other page (batch 189; tu_002BBF00.c and the asm func_002CD5D0
   call it): the rows 8-11 of D_0036CF10, the limit tables D_0038E570 (7, int) / D_0038E590 (3)
   / D_0038E5A0 (4 x 2, with the rows' dy). The last loop's y = row.y + row.dy as a statement in
   front of it (written inside, MWCC makes it (j + 1) * dy and r1 is not spilled) */
//@ func_002CAA70 0x2caa70
void func_002CAA70(int k, u8 r0, u8 r1, int p)
{
    u8 v;
    int i;
    int j;
    int x;
    int y;
    v = func_0030C1B0(&W.b1);
    for (i = 0; i < 7; i++) {
        if (r0 >= D_0038E570[i]) {
            func_002D2660(D_0036CF10[8].x + i * D_0036CF10[8].dx + 0x10, D_0036CF10[8].y + 2, 0x18, 0x10, k, 0x80);
        }
    }
    for (i = 0; i < 3; i++) {
        if (r0 >= D_0038E590[i]) {
            func_002D2AC0(D_0036CF10[8].x + i * D_0036CF10[8].dx + 8, D_0036CF10[8].y + 6, 0x20, 0x20, k, 0x80);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (r0 >= D_0038E5A0[i][j]) {
                func_002D2890(D_0036CF10[9].x + i * D_0036CF10[9].dx + 2,
                              D_0036CF10[9].y + j * D_0036CF10[9].dy + 8, 0x10, 0x18, k, 0x80);
            }
        }
    }
    x = D_0036CF10[8].x;
    y = D_0036CF10[8].y;
    func_0030C040(p, 0, x, y, 0, 0x80, k, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (r1 >= D_0038E570[i]) {
            x += D_0036CF10[8].dx;
            func_0030C040(p, 0, x, y, 0, 0x80, k, 0x14, 0x14);
        } else if (r0 >= D_0038E570[i]) {
            x += D_0036CF10[8].dx;
            func_002C9DE0(p, 7, x, y, k, v);
        } else {
            break;
        }
    }
    x = D_0036CF10[9].x;
    y = D_0036CF10[9].y;
    func_0030C040(p, 1, x, y, 0, 0x80, k, 0x14, 0x14);
    for (i = 0; i < 3; i++) {
        if (r1 >= D_0038E590[i]) {
            x += D_0036CF10[9].dx;
            func_0030C040(p, 1, x, y, 0, 0x80, k, 0x14, 0x14);
        } else if (r0 >= D_0038E590[i]) {
            x += D_0036CF10[9].dx;
            func_002C9DE0(p, 4, x, y, k, v);
        } else {
            break;
        }
    }
    y = D_0036CF10[9].y + D_0036CF10[9].dy;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (r1 >= D_0038E5A0[i][j]) {
                func_0030C040(p, 1, D_0036CF10[9].x + i * D_0036CF10[9].dx,
                              y + j * D_0036CF10[9].dy, 0, 0x80, k, 0x14, 0x14);
            } else if (r0 >= D_0038E5A0[i][j]) {
                func_002C9DE0(p, 4, D_0036CF10[9].x + i * D_0036CF10[9].dx,
                              y + j * D_0036CF10[9].dy, k, v);
            } else {
                break;
            }
        }
    }
    x = D_0036CF10[10].x;
    func_0030C040(p, 3, x, D_0036CF10[10].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 0, x + 0x16, D_0036CF10[10].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 3, x, D_0036CF10[11].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 1, x + 0x16, D_0036CF10[11].y, 0, 0x80, k, 0x14, 0x14);
}

/* func_002CAFD0: the third of the counter pages (batch 193; one compile run after
   func_002CAA70's form): rows 12-15 of D_0036CF10, limit tables D_0038E550 (7) / D_0038E558 (3)
   / D_0038E560 (4) / D_0038E568 (2, u8). The last loop's "half" arm draws the frame sprite by
   hand: its y must be a variable t = row.y - 2 assigned after g[3] (SY(t) and SY(t + 0x18) - the
   original does not fold (y - 2) + 0x18); written as SY(y - 2) / SY(y + 0x16) it is 94.2%,
   with t assigned before the g call 85-90%, as an inline 60%. */
//@ func_002CAFD0 0x2cafd0
void func_002CAFD0(int k, u8 r0, u8 r1, int p)
{
    int i;
    int x;
    int y;
    u64 *g;
    u8 v;
    int t;
    for (i = 0; i < 7; i++) {
        if (r0 >= D_0038E550[i]) {
            func_002D2660(D_0036CF10[12].x + i * D_0036CF10[12].dx + 0x10, D_0036CF10[12].y + 2, 0x18, 0x10, k, 0x80);
        }
    }
    for (i = 0; i < 3; i++) {
        if (r0 >= D_0038E558[i]) {
            func_002D2AC0(D_0036CF10[12].x + i * D_0036CF10[12].dx + 8, D_0036CF10[12].y + 6, 0x20, 0x20, k, 0x80);
        }
    }
    for (i = 0; i < 4; i++) {
        if (r0 >= D_0038E560[i]) {
            func_002D2890(D_0036CF10[13].x + i * D_0036CF10[13].dx + 2, D_0036CF10[13].y + 8, 0x10, 0x18, k, 0x80);
        }
    }
    for (i = 0; i < 2; i++) {
        if (r0 >= D_0038E568[i]) {
            func_002D2660(D_0036CF10[14].x + 0x26 + i * D_0036CF10[14].dx, D_0036CF10[14].y + 2, 0x18, 0x10, k, 0x80);
            func_002D2660(D_0036CF10[15].x + 0x26 + i * D_0036CF10[15].dx, D_0036CF10[15].y + 2, 0x18, 0x10, k, 0x80);
        }
    }
    v = func_0030C1B0(&W.b1);
    x = D_0036CF10[12].x;
    y = D_0036CF10[12].y;
    func_0030C040(p, 0, x, y, 0, 0x80, k, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (r1 >= D_0038E550[i]) {
            x += D_0036CF10[12].dx;
            func_0030C040(p, 0, x, y, 0, 0x80, k, 0x14, 0x14);
        } else if (r0 >= D_0038E550[i]) {
            x += D_0036CF10[12].dx;
            func_002C9DE0(p, 7, x, y, k, v);
        } else {
            break;
        }
    }
    x = D_0036CF10[13].x;
    y = D_0036CF10[13].y;
    func_0030C040(p, 1, x, y, 0, 0x80, k, 0x14, 0x14);
    for (i = 0; i < 3; i++) {
        if (r1 >= D_0038E558[i]) {
            x += D_0036CF10[13].dx;
            func_0030C040(p, 1, x, y, 0, 0x80, k, 0x14, 0x14);
        } else if (r0 >= D_0038E558[i]) {
            x += D_0036CF10[13].dx;
            func_002C9DE0(p, 4, x, y, k, v);
        } else {
            break;
        }
    }
    y = D_0036CF10[13].y + D_0036CF10[13].dy;
    for (i = 0; i < 4; i++) {
        if (r1 >= D_0038E560[i]) {
            func_0030C040(p, 1, D_0036CF10[13].x + i * D_0036CF10[13].dx, y, 0, 0x80, k, 0x14, 0x14);
        } else if (r0 >= D_0038E560[i]) {
            func_002C9DE0(p, 4, D_0036CF10[13].x + i * D_0036CF10[13].dx, y, k, v);
        } else {
            break;
        }
    }
    x = D_0036CF10[13].x;
    func_0030C040(p, 3, x, D_0036CF10[14].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 0, x + 0x16, D_0036CF10[14].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 3, x, D_0036CF10[15].y, 0, 0x80, k, 0x14, 0x14);
    func_0030C040(p, 1, x + 0x16, D_0036CF10[15].y, 0, 0x80, k, 0x14, 0x14);
    for (i = 0; i < 2; i++) {
        if (r1 >= D_0038E568[i]) {
            x += D_0036CF10[14].dx;
            func_0030C040(p, 3, x, D_0036CF10[14].y, 0, 0x80, k, 0x14, 0x14);
            func_0030C040(p, 0, x + 0x16, D_0036CF10[14].y, 0, 0x80, k, 0x14, 0x14);
            func_0030C040(p, 3, x, D_0036CF10[15].y, 0, 0x80, k, 0x14, 0x14);
            func_0030C040(p, 1, x + 0x16, D_0036CF10[15].y, 0, 0x80, k, 0x14, 0x14);
        } else if (r0 >= D_0038E568[i]) {
            x += D_0036CF10[14].dx;
            g = func_00105980(func_00107040(D_004E3078[0], 0x3F7D), 0);
            g[3] = func_00107040(D_004E3078[0], 0x3F7D);
            t = D_0036CF10[14].y - 2;
            g[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            g[5] = SCE_GS_SET_UV(0xC88, 0x308);
            g[7] = SCE_GS_SET_UV(0xDF8, 0x478);
            g[6] = SCE_GS_SET_XYZ(T2C2_X(x - 2), T2C2_Y(T2C2_SY(t)), 0xFFFE);
            g[8] = SCE_GS_SET_XYZ(T2C2_X(x + 0x16), T2C2_Y(T2C2_SY(t + 0x18)), 0xFFFE);
            g[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            func_00105A20(g, k);
            func_0030C040(p, 3, x, D_0036CF10[14].y, 0, 0x80, k, 0x14, 0x14);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_0030C040(p, 3, x, D_0036CF10[14].y, 0, v, k, 0x14, 0x14);
            g = func_001051D0();
            g[2] = 0x44 | ((u64)0x80 << 32);
            g[3] = 0x43;
            func_00105310(g, k);
            func_002C9DE0(p, 7, x + 0x16, D_0036CF10[14].y, k, v);
            g = func_00105980(func_00107040(D_004E3078[0], 0x3F7D), 0);
            g[3] = func_00107040(D_004E3078[0], 0x3F7D);
            t = D_0036CF10[15].y - 1;
            g[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            g[5] = SCE_GS_SET_UV(0xC88, 0x308);
            g[7] = SCE_GS_SET_UV(0xDF8, 0x478);
            g[6] = SCE_GS_SET_XYZ(T2C2_X(x - 2), T2C2_Y(T2C2_SY(t)), 0xFFFE);
            g[8] = SCE_GS_SET_XYZ(T2C2_X(x + 0x16), T2C2_Y(T2C2_SY(t + 0x18)), 0xFFFE);
            g[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            func_00105A20(g, k);
            func_0030C040(p, 3, x, D_0036CF10[15].y, 0, 0x80, k, 0x14, 0x14);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_0030C040(p, 3, x, D_0036CF10[15].y, 0, v, k, 0x14, 0x14);
            g = func_001051D0();
            g[2] = 0x44 | ((u64)0x80 << 32);
            g[3] = 0x43;
            func_00105310(g, k);
            func_002C9DE0(p, 4, x + 0x16, D_0036CF10[15].y, k, v);
        }
    }
}

typedef struct { s16 v[4]; } T2C2Rect;   /* a lerp's x, y, w, h copied as one 8-byte block */
#define T2C2_LS(A1, N) do { t2c_put(&W.lerp[17], r[0], r[1], r[2], r[3], al); t2c_to(&W.lerp[17], r[0], r[1] - 2, r[2], 0x1C, A1, N); } while (0)
typedef struct {
    u8 pad0[0x1FC];
    T2C2Lerp d23[3];    /* 0x1FC = lerp[23] */
    T2C2Lerp d26[3];    /* 0x238 = lerp[26] */
} T2C2Dig;
#define T2C2_LP(b, i) (&((T2C2Dig *)&D_005C4D50)->d##b[i])

/* the number page of func_002C5FC0 (W.f364 1 = roll in, 2 = still): the value v as digits
   d[1..n] (lowest first), W.f383 counts the frames of the roll-in - the banner lerp[20]
   (image 0x65; at frames 9 and 14 lerp[17] is set up from it), then the label 0x83 at lerp[21]
   / [22] (x moved by the digit count) and the digits 0x84 + d at lerp[23 + i] / [26 + i];
   at frame 0x1A W.f364 = 2 and sound 7. W.f364 2: the label and the digits at their targets. */
//@ func_002CBBD0 0x2cbbd0
static void func_002CBBD0(CpBuf *b, int v, int k)
{
    s16 r[4];
    u8 d[3];
    u8 al;
    u8 n;
    int i;
    u64 *g;
    n = 1;
    while (v / 10 > 0) {
        d[n++ - 1] = v % 10;
        v /= 10;
    }
    d[n - 1] = v % 10;
    if (W.f364 == 0) {
        return;
    }
    if (W.f364 == 1) {
        W.f383++;
        if (W.f383 < 9) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 9) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            T2C2_LS(al, 5);
        } else if (W.f383 < 0xE) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 0xE) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            T2C2_LS(0, 7);
        } else if (W.f383 < 0x10) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 < 0x15) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 < 0x1A) {
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 == 0x1A) {
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            W.f364 = 2;
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else {
        *(T2C2Rect *)r = *(T2C2Rect *)W.lerp[21].tgt;
        func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], W.lerp[21].a1, k, 0);
        for (i = 0; i < n; i++) {
            *(T2C2Rect *)r = *(T2C2Rect *)T2C2_LP(23, i)->tgt;
            func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], T2C2_LP(23, i)->a1, k, 0);
        }
    }
    g = func_001051D0();
    g[2] = 0x44 | ((u64)0x80 << 32);
    g[3] = 0x43;
    func_00105310(g, k);
}

//@ func_002CC810 0x2CC810
static void func_002CC810(void)
{
    W.f383 = 0;
    W.f360 = 0;
    t2c_at(&W.lerp[17], -0x200, 0x39, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[17], 0, 0x39, 0x200, 0x18, 0x20, 10);
    t2c_at(&W.lerp[18], 0x81, 0x19, 0x130, 0x58, 0);
    t2c_to(&W.lerp[18], 0xCD, 0x2F, 0x98, 0x2C, 0x80, 10);
    t2c_at(&W.lerp[19], 0x81, 0x19, 0x130, 0x58, 0);
    t2c_to(&W.lerp[19], 0xCD, 0x2F, 0x98, 0x2C, 0x80, 0xFE);
}

//@ func_002CC990 0x2CC990
void func_002CC990(void)
{
    W.f383 = 0;
    W.f360 = 1;
    W.f38C = 1;
}

/* the drawing of the W.f360 sequence (batch 193; only func_002CD5D0 calls it), f360 1: W.f383
   counts the frames; image 0x65 at lerp[17] (a clear before it) until 0x15, at frames 9 and 0xE
   lerp[17] restarts from where it is (put + to: MWCC drops the six stores the to overwrites;
   at + to loads r[] in another order, 91.8%), image 0x1F at lerp[18] from 0xF and at lerp[19]
   from 0x10, at 0x1A W.f360 = 2 and sound 7; returns 1 while f360 is 1. f360 >= 2: image 0x1F
   at lerp[18]'s target */
//@ func_002CC9B0 0x2cc9b0
static int func_002CC9B0(CpBuf *pk, int k)
{
    s16 r[4];
    u8 al;
    u64 *g;
    if (W.f360 == 0) {
        return 0;
    }
    if (W.f360 == 1) {
        W.f383++;
        if (W.f383 < 9) {
            func_001B4EF0(&W.lerp[17], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 9) {
            func_001B4EF0(&W.lerp[17], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            t2c_put(&W.lerp[17], r[0], r[1], r[2], r[3], al);
            t2c_to(&W.lerp[17], r[0], r[1] - 2, r[2], 0x1C, al, 5);
        } else if (W.f383 < 0xE) {
            func_001B4EF0(&W.lerp[17], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 0xE) {
            func_001B4EF0(&W.lerp[17], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            t2c_put(&W.lerp[17], r[0], r[1], r[2], r[3], al);
            t2c_to(&W.lerp[17], r[0], r[1] - 2, r[2], 0x1C, 0, 7);
        } else if (W.f383 < 0x10) {
            func_001B4EF0(&W.lerp[17], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[18], r, &al, 0, 1.0f);
            func_001B1890(pk, 0x1F, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 < 0x15) {
            func_001B4EF0(&W.lerp[17], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(pk, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[19], r, &al, 0, 1.0f);
            func_001B1890(pk, 0x1F, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[18], r, &al, 0, 1.0f);
            func_001B1890(pk, 0x1F, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 < 0x1A) {
            func_001B4EF0(&W.lerp[19], r, &al, 0, 1.0f);
            func_001B1890(pk, 0x1F, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[18], r, &al, 0, 1.0f);
            func_001B1890(pk, 0x1F, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 0x1A) {
            func_001B4EF0(&W.lerp[19], r, &al, 0, 1.0f);
            func_001B1890(pk, 0x1F, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[18], r, &al, 0, 1.0f);
            func_001B1890(pk, 0x1F, r[0], r[1], 0, r[2], r[3], al, k, 0);
            W.f360 = 2;
            func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        g = func_001051D0();
        g[2] = 0x44 | ((u64)0x80 << 32);
        g[3] = 0x43;
        func_00105310(g, k);
        return 1;
    } else if (W.f360 >= 2) {
        func_002C3A90(pk, 0x1F, W.lerp[18].tgt, W.lerp[18].a1, 0, k);
    }
    g = func_001051D0();
    g[2] = 0x44 | ((u64)0x80 << 32);
    g[3] = 0x43;
    func_00105310(g, k);
    return 0;
}

/* the result line of func_002CD5D0 (batch 189): which of three conditions (f1 / f2 / f3) hold
   for the two values a (new) and b (old) against the limit tables of the mode, then out =
   message 0x20A followed by messages 0x20B / 0x20C / 0x20D of the held ones, one a line.
   Mode 2 tests a against D_0038E570, not D_0038E550 (as the original does). The message
   loaded into m before the format's ?: is what puts its lw ahead of the test */
//@ func_002CD120 0x2cd120
static u8 *func_002CD120(u8 a, u8 b, int mode, u8 *out)
{
    u8 buf[0x100];
    int f1;
    char *m;
    int f2;
    int f3;
    int i;
    int k;
    f1 = 0;
    f2 = 0;
    f3 = 0;
    switch (mode) {
    case 0:
        for (i = 0; i < 7; i++) {
            if (b < D_0038E570[i]) {
                if (a >= D_0038E570[i]) {
                    f1 = 1;
                }
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (b < D_0038E590[i]) {
                if (a >= D_0038E590[i]) {
                    f2 = 1;
                }
                break;
            }
        }
        if (!f2) {
            for (i = 0; i < 4; i++) {
                for (k = 0; k < 2; k++) {
                    if (b < D_0038E5A0[i][k]) {
                        if (a < D_0038E5A0[i][k]) {
                            break;
                        }
                        f2 = 1;
                    }
                }
                if (f2 == 1) {
                    break;
                }
            }
        }
    break;
    case 1:
        for (i = 0; i < 11; i++) {
            if (b < D_0038E538[i]) {
                if (a >= D_0038E538[i]) {
                    f1 = 1;
                }
                break;
            }
        }
        for (i = 0; i < 7; i++) {
            if (b < D_0038E548[i]) {
                if (a >= D_0038E548[i]) {
                    f2 = 1;
                }
                break;
            }
        }
    break;
    case 2:
        for (i = 0; i < 7; i++) {
            if (b < D_0038E550[i]) {
                if (a >= D_0038E570[i]) {
                    f1 = 1;
                }
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (b < D_0038E558[i]) {
                if (a >= D_0038E558[i]) {
                    f2 = 1;
                }
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            if (b < D_0038E560[i]) {
                if (a >= D_0038E560[i]) {
                    f2 = 1;
                }
                break;
            }
        }
        for (i = 0; i < 2; i++) {
            if (b < D_0038E568[i] && a >= D_0038E568[i]) {
                f3 = 1;
                break;
            }
        }
    break;
    }
    for (i = 0; i < 0x100; i++) {
        buf[i] = 0;
    }
    if (f1) {
        m = D_00388EC0[0x20B];
        func_00120820(out, (f2 || f3) ? D_0038E978 : D_0038E980, buf, m);
        func_00120C98(buf, out);
    }
    if (f2) {
        m = D_00388EC0[0x20C];
        func_00120820(out, f3 ? D_0038E978 : D_0038E980, buf, m);
        func_00120C98(buf, out);
    }
    if (f3) {
        func_00120820(out, D_0038E980, buf, D_00388EC0[0x20D]);
        func_00120C98(buf, out);
    }
    func_00120820(out, D_0038E980, D_00388EC0[0x20A], buf);
    return out;
}

/* the rank page of player p (batch 189; tu_002BBF00.c func_002C0190's twin): the level / 3
   (at most 6) before the battle (snapshot D_004E235C) and now, two sprites of texture 0x3F61
   built in a loop and filled outside it (the second through the local pk: the original re-reads
   g[0] after each store, not g[1]), the page of the character's kind (func_002CA5A0 / 0x2CAA70 /
   0x2CAFD0), the four labels, func_00318C70 / 0x31A8D0, then func_002CC9B0(b, 0) and, once
   (W.f368) while W.f360 == 2, the result line of func_002CD120 passed to func_001B5390 /
   0x1B6660 (0 or 4 by p). The snapshot level is read through a cast
   view (D_004E235C[p].f28 folds the 0x28 into the symbol's lo) */
//@ func_002CD5D0 0x2cd5d0
void func_002CD5D0(void *a, void *b, int c, int k, int p, void *e)
{
    u8 buf[0x100];
    u64 *g[2];
    int m;
    u8 na;
    int ch;
    u8 ob;
    u8 kind;
    int t;
    int i;
    int q;
    int (*pos)[2];
    u64 *pk;
    ch = ((GameState *)&D_004DEAB0)->pl[p].chara;
    q = ((GameChara *)&D_004E235C)[p].f28 / 3;
    ob = q > 6 ? 6 : q;
    q = ((GameState *)&D_004DEAB0)->chara[ch].f28 / 3;
    na = q > 6 ? 6 : q;
    for (i = 0; i < 2; i++) {
        g[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F61), 0);
        g[i][3] = func_00107040(D_004E3078[0], 0x3F61);
    }
    g[0][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    g[0][5] = SCE_GS_SET_UV(0 << 4 | 8, 0x1D4 << 4 | 8);
    g[0][7] = SCE_GS_SET_UV(0x5F << 4 | 8, 0x1D7 << 4 | 8);
    g[0][6] = SCE_GS_SET_XYZ(T2C2_X(0xE0), T2C2_Y(T2C2_SY(0x38)), 0xFFFE);
    g[0][8] = SCE_GS_SET_XYZ(T2C2_X(0xE0 + 0x60), T2C2_Y(T2C2_SY(0x38 + 0x1C)), 0xFFFE);
    pk = g[1];
    pk[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    pk[5] = SCE_GS_SET_UV(0x60 << 4 | 8, 0x1D4 << 4 | 8);
    pk[7] = SCE_GS_SET_UV(0x67 << 4 | 8, 0x1D7 << 4 | 8);
    pk[6] = SCE_GS_SET_XYZ(T2C2_X(0x140), T2C2_Y(T2C2_SY(0x38)), 0xFFFE);
    pk[8] = SCE_GS_SET_XYZ(T2C2_X(0x140 + 0xC0), T2C2_Y(T2C2_SY(0x38 + 0x1C)), 0xFFFE);
    for (i = 0; i < 2; i++) {
        func_00105A20(g[i], k);
    }
    kind = ((T2C2Tbl1550 *)D_00378680)->r[ch].b[1];
    switch (kind) {
    case 1:
        if (D_0038E520[na] < 10) {
            func_0031A050(0, 0, D_0038E520[na], 0, 0, 0x80);
            t = 0;
        } else {
            func_0031A050(0, 0, D_0038E520[na], 0, 1, 0x80);
            t = 1;
        }
        func_002CA5A0(0, na, ob, p);
        break;
    case 0:
        func_0031A050(0, 0, D_0038E527[na], 0, 2, 0x80);
        func_002CAA70(0, na, ob, p);
        t = 2;
        break;
    case 2:
        func_0031A050(0, 0, D_0038E52E[na], 0, 3, 0x80);
        func_002CAFD0(0, na, ob, p);
        t = 3;
        break;
    }
    pos = D_0036CE90[t];
    for (i = 0; i < 4; i++, pos++) {
        func_0031DD70(i + 6, (*pos)[0], (*pos)[1], 0, -1, -1, k, 0x80);
    }
    func_00318C70(0xE0, 0x38, 0, 0x80, 0, kind);
    func_0031A8D0(0, 0, 0x80, 0, ch, t);
    if (W.f360 == 2) {
        func_002CC9B0(b, 0);
        W.f38C = 0;
    } else {
        func_002CC9B0(b, 0);
    }
    if (W.f360 == 2 && !W.f368) {
        func_002CD120(na, ob, kind, buf);
        if (p == 0) {
            m = 0;
        } else if (p == 1) {
            m = 4;
        }
        func_001B5390(0, buf, 1);
        func_001B6660(0, m);
        W.f368 = 1;
    }
}
