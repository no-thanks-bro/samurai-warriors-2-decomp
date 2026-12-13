/* tu_00310490: one source file 0x310490-0x31D9C0 (78 functions). Batch 213 joined the file map's
   rows tu_00310490, tu_00312030, tu_003126C0 and tu_00312BE0 (27 functions, the front; batch
   212's staging file) to the unit tu_00313FD0 (51 functions; batch 203 had joined the rows
   tu_00313FD0, tu_00314CC0, tu_00315070 and tu_00315390) - docs/notes/batch202.md and
   batch212.md, "Unit boundary". The file reaches back to 0x30BFF0 (the rows tu_0030BFF0 ..
   tu_00310000, all asm, join when they are written; batch 212).
   .data 0x36DFE0-0x36E280, .rodata 0x398410-0x398940, .sdata 0x39C294-0x39C2A0 (map).

   The part from 0x315390 on (the old tu_00315390, batch 194, written from scratch; boundary:
   docs/notes/batch194.md, "Unit boundary"):

   The item / character panels of the pre-battle and post-battle screens (ScenePreBattle.c,
   tu_002BBF00.c, tu_002C2160.c, tu_002ED2E0.c, tu_002F9D10.c, SceneMugenSel.c call them):
   name plates, level digits, rank pages, the character list records. 28 of 33 functions in C:
   all under 0x400 bytes plus func_00317F30 / func_00318DB0, then func_00319220 / 0x319710
   (batch 197) and func_00315AF0 / func_00317500 (batch 199); the other large ones stay asm
   (func_00315430 parked; func_0031AA60 matched in batch 203). All data is extern (the .data / .rodata rows stay asm; docs/notes/batch194.md). */

#include "common.h"
#define func_0031DC50 t315_func_0031DC50_u8  /* types.h says u8 alpha; func_00316210 passes an
                                                  int alpha unmasked (docs/notes/batch194.md) */
#include "types.h"          /* D_004DEAB0, D_004E2FA8, D_00378680, D_00388EC0, D_0037FAE0,
                               D_004E3078, func_001051D0 / 0x105310 / 0x105980 / 0x105A20,
                               func_00107040, func_0031DC50, func_0019D310 / 0x19D340,
                               func_0030E9A0 / 0x30EE30 / 0x30F700 */
#include "macros.h"
#include "cmnparts.h"       /* CpBuf, func_001B1890, func_001B15B0, func_001B0250 / 0x1B03C0 */
#include "font.h"           /* D_0047C0A4 .. D_0047C0C4, func_00146F10 */
#include "BriefingCmnParts.h" /* func_0031DD70 */
#include "sc_ubase.h"       /* D_004C7850 */
#include "SeManager.h"      /* func_00244890 */
#undef func_0031DC50
void func_0031DC50(int i, int x, int y, int z, int k, int alpha);   /* tu_0031D9C0 (asm) */

/* ---- types ---- */

/* a list of character ids (StateTreasures.c's TrList; func_00318330 fills it) */
typedef struct {
    int id[0x1A];   /* 0x00 */
    u8 n;           /* 0x68 */
    u8 pad69[3];
} T315List;

/* the rank pages' rows at .data 0x36DFE0: (y, h) of 8 bytes, four rows per page t, indexed
   t * 4 + i (func_0031A050's `sll 2` then `sll 3`: batch 202 / 203; it was one 0x20-byte record
   per page before) */
typedef struct {
    int y;      /* 0x0 */
    int h;      /* 0x4 */
} T315Rank;

/* GS sprite coordinates (tu_002ED2E0.c's T2ED_PX / PY / SY) */
#define T315_PX(v) ((v) * 16 + 0x7000)
#define T315_PY(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T315_SY(y) ((y) * 640 / 480 * 448 / 512)

/* the item records at D_00378680 + 0x1890 (12 bytes; StateShop.c's ShopDef, tu_001F6F20.c's
   T1F6Def) through a cast view: the record offset stays in the load's displacement */
typedef struct {
    u8 f0;              /* 0x0 */
    u8 f1;              /* 0x1 level */
    u8 pad2[10];
} T315Def;
typedef struct {
    u8 pad[0x1890];
    T315Def def[0x36];  /* 0x1890 */
} T315Tbl;
#define T315_TBL ((T315Tbl *)D_00378680)
/* the 2-byte records at D_00378680 + 0x1D06 (byte 1 = level; tu_002ED2E0.c's T2EDR2) */
typedef struct {
    u8 f0;
    u8 f1;
} T315R2;
typedef struct {
    u8 pad[0x1D06];
    T315R2 r[1];
} T315TblR2;
#define T315_R2 ((T315TblR2 *)D_00378680)
/* the 0x2C-byte records at D_004DEAB0 + 0x181C, one per item id (func_00317500 prints f4 + 1
   and f0) through a cast view: the record offset stays in the loads' displacement */
typedef struct {
    int f0;             /* 0x0 */
    u8 f4;              /* 0x4 */
    u8 pad5[0x2C - 5];
} T315IRec;
typedef struct {
    u8 pad[0x181C];
    T315IRec r[0x36];   /* 0x181C */
} T315GsI;
#define T315_GSI ((T315GsI *)&D_004DEAB0)
/* the game state through a cast view: the record offset stays in the loads (guide §6) */
#define T315_GS ((GameState *)&D_004DEAB0)
/* rows of 8 bytes in D_00378680 at +0x1B98, one per item kind (byte 5 = 3: rare; tu_002C2160.c's
   T2C2Tbl1B98) and the character rows of 0x20 at +0x1550 (byte 3: the kind) */
typedef struct {
    u8 pad0[0x1B98];
    struct { u8 b[8]; } r[0x28];    /* 0x1B98 */
} T315Tbl1B98;
#define T315_T1B98 ((T315Tbl1B98 *)D_00378680)
typedef struct {
    u8 pad0[0x1550];
    struct { u8 b[0x20]; } r[0x24]; /* 0x1550 */
} T315Tbl1550;
#define T315_T1550 ((T315Tbl1550 *)D_00378680)

/* a record of the sc_ubase table D_004C7850 (sc_ubase.h UBaseRec, 0x2C; ScenePreBattle.c
   PbUInfo): the three values func_00317F30 shows as bars */
typedef struct {
    u8 pad00[0xC];
    s16 fC;             /* 0x0C */
    u8 pad0E[2];
    s16 f10;            /* 0x10 */
    u8 pad12[4];
    s16 f16;            /* 0x16 */
    u8 pad18[0x2C - 0x18];
} T315UInfo;

/* the gauge layout (16 bytes; rows 0-7 func_00318DB0 (two groups of four, picked by the level),
   rows 8-11 func_00319220, 12-15 func_00319710 - tu_002C2160.c's D_0036CF10 rows) */
typedef struct {
    int x;      /* 0x0 */
    int y;      /* 0x4 */
    int dx;     /* 0x8 step */
    int dy;     /* 0xC second step */
} T315Gauge;

/* the number roll-up (tu_002C2160.c's T2C2Cnt, 0x70; only the four words are used here):
   value f0 -> f4 in steps of fC, f8 counts the steps */
typedef struct {
    int f0;         /* 0x00 */
    int f4;         /* 0x04 */
    int f8;         /* 0x08 */
    int fC;         /* 0x0C */
} T313Cnt;

/* the symbol glyphs at .rodata 0x3985F0 (six of 16 bytes: texel corner u, v and size w, h) */
typedef struct {
    int u;          /* 0x0 */
    int v;          /* 0x4 */
    int w;          /* 0x8 */
    int h;          /* 0xC */
} T313Glyph;

/* the five image ids of func_003150C0, copied word by word (lwc1 / swc1) */
typedef struct {
    int v[5];
} T315I5;

/* a colour record of the table D_003986B0 (.rodata, three kinds; tu_002F9D10.c's T2F9Rgb) */
typedef struct {
    u8 r, g, b, a;
} T315Rgb;

/* ---- data (all extern) ---- */

extern T315Rank D_0036DFE0[16];     /* .data */
extern u8 D_0036E218[];             /* .data three colours (u8 r, g, b, a) */
/* the window parts' layout of func_00316210, copied word by word (lwc1 / swc1) */
typedef struct {
    int v[4];
} T315I4;
typedef struct {
    int v[8];
} T315I8;
typedef struct {
    int v[9];
} T315I9;
typedef struct {
    int v[6];
} T315I6;
extern int D_0036E1C0[];            /* .data 4 image ids */
extern int D_0036E1D0[];            /* .data 4 (x, y) */
extern int D_0036E1F0[];            /* .data 3 (x, y, h) */
extern int D_0036E250[];            /* .data 3 (x, y) of func_00317F30's headings */
extern T315Gauge D_0036E060[16];    /* .data the gauge layout (func_00318DB0, 0x319220, 0x319710) */
extern u8 D_00398320[];             /* .rodata 11 level thresholds (func_00318DB0) */
extern u8 D_00398330[];             /* .rodata 7 level thresholds (func_00318DB0) */
extern int D_00398360[];            /* .rodata 7 level thresholds (func_00319220) */
extern u8 D_00398380[];             /* .rodata 3 level thresholds (func_00319220) */
extern int D_00398390[][2];         /* .rodata 4 x 2 level thresholds (func_00319220) */
extern u8 D_00398338[];             /* .rodata 7 level thresholds (func_00319710) */
extern u8 D_00398340[];             /* .rodata 3 level thresholds (func_00319710) */
extern u8 D_00398348[];             /* .rodata 4 level thresholds (func_00319710) */
extern u8 D_00398350[];             /* .rodata 2 level thresholds (func_00319710) */
extern T315Rgb D_003986B0[];        /* .rodata colours of the three kinds (tu_002F9D10.c too) */
extern int D_00398890[];            /* .rodata texture ids by id / 10 (func_0031B090) */
extern int D_003986C0[][2];         /* .rodata the digits' texel corners (u, v) (func_0031AA60) */
extern int D_00398820[13][2];       /* .rodata the texel corners (u, v) of the special plates'
                                       texts (func_0031D430) */
extern u8 D_0039C298[4];            /* .sdata colour bytes; sized: gp-relative here (tu_002C2160.c,
                                       tu_002ED2E0.c declare it []) */
extern char *D_0037F7F0[];          /* .rodata record names (another unit's; ScenePreBattle.c) */
extern u8 D_0037A198[];             /* .rodata a byte per record id (tu_002C2160.c) */
extern T315R2 D_0037A386[];         /* = D_00378680 + 0x1D06 under its own label (tu_002ED2E0.c) */
extern const T315Def D_00379F10[];  /* = D_00378680 + 0x1890 under its own label (tu_002ED2E0.c);
                                       const: func_00315170 / 0x3151F0 need it (guide §6 "A .rodata
                                       table declared const"; batch 202) */
extern char *D_00381F40[];          /* .rodata kind names (another unit's; tu_002ED2E0.c) */
extern int D_0036E230[];            /* .data 8 image ids of func_00317500's rows */
/* the 1-4 byte strings stay externs: the original keeps each 8 bytes apart, MWCC gives such
   literals 4-aligned sections (batch 202) */
extern char D_00398650[];           /* .rodata "'" (minutes mark) */
extern char D_00398658[];           /* .rodata "\"" (seconds mark) */
extern char D_00398660[];           /* .rodata "0" (leading zero) */
extern char D_00398668[];           /* .rodata "%d" (func_00314F00, 0x316A80, 0x316E10, 0x317500) */
extern int D_0036E1A0[];            /* .data 5 image ids (func_003150C0; between the file tables
                                       and func_00316210's templates) */
extern const T313Glyph D_003985F0[]; /* .rodata the six symbol glyphs; const: func_00313FD0 loads v
                                       before u only so (guide §6 "A .rodata table declared const") */
extern int D_00398318[];            /* .rodata texture ids (+ 0x3EE3) of the glyph sets; the first
                                       of the file-scope const run 0x398318-0x398390 (in the map's
                                       tu_00300360 .rodata row; docs/notes/batch202.md "Unit boundary") */
extern u64 D_004E3070[];            /* .bss texture pack handle (cmnparts.c CpTex.h[0]) */

/* ---- functions of other units ---- */

void func_00313070(void *tim, int x, int y, int z, int w, int h, int k, u8 a);  /* tu_00312BE0 (asm) */
void func_001056F0(u64 *p);                 /* (ScenePreBattle.c) */
void func_001057D0(void *h, int k);         /* (PartsSugo6.c, im_manager.c) */
void func_0030B750(char *s, int x, int y, int w, int k, int a, f32 sc);  /* (ScenePreBattle.c) */
void func_0030FF00(int x, int y, int z, int w, int h, int a, int k);    /* tu_0030FB80 (asm) */
/* tu_0030CDE0 (asm): the cursor frame (x, y, z, w, h, a, k, n). No prototype: func_00315AF0
   calls it with seven arguments (t3 not set), func_00316210 with eight (guide §6 "A call
   without its argument") */
void func_0030D170();
void func_0030C040(int slot, int kind, int x, int y, int a, int b, int c, int d, int e);  /* (tu_002C2160.c) */
void func_002D2660(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
void func_002D2AC0(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
void func_002D2890(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
double func_00137068(double x, double y);  /* gcclib_00137068: pow */
void func_001A7AA0(int d, u64 *p);  /* tu_001A7980 (asm): the texel corners of digit d */
int func_001A7980(int v);           /* tu_001A7980 (asm): number of digits (tu_002C2160.c) */
/* tu_00310490 (asm; tu_002ED2E0.c) */
int func_00311CD0(int id, int j);
f32 func_00311390(int id, int j);
f32 func_00311710(int id, int j);
int func_003108B0(int id, int j);
int func_003109D0(int id, int j);
int func_0030C090(int o, int n);    /* tu_0030C0C0 (asm): a number of object o (tu_002C2160.c) */

/* ---- this unit, defined later or still asm ---- */

static void func_003171F0(CpBuf *b, int x, int y, int z, int w, int h, int a, int f, int id, int b0,
                   int b1);
static void func_00317500(CpBuf *b, int x, int y, int k, int id, int mine, int f);
void func_0031AA60(int a, int x, int y, int z, u8 alpha, int k);
static void func_0031D430(int x, int y, int z, int a, int b, int k, u8 n, u8 lv, f32 s);
void func_0031B3D0(int x, int y, int z, int a, int b, int k, int id, u8 lv, int f, f32 s);
void func_0031B090(int x, int y, int z, int w, int h, int a, int b, int k, int id, u8 lv);
static void func_0031D750(int x, int y, int z, int w, int h, int c, int a, int k);
void func_00319D40(int x, int y, int z, int w, int h, u8 *c, int a, int b);
void func_0031D170(int x, int y, int z, int w, int h, int a, int b, int k, u8 n, u8 lv);
void func_00316E10(CpBuf *pk, CpBuf *b, int x, int y, int w, int h, int k, GcItem *it, int m,
                   int hide);

/* ---- functions ---- */

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00310490);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00310510);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00310630);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00310830);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_003108B0);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_003109D0);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00310BC0);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00310F40);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00311390);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00311710);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00311B60);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00311CD0);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00311E40);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00311EE0);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00311F70);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00312030);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00312670);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_003126C0);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00312720);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00312BE0);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00312F30);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00313010);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00313070);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_003132F0);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00313350);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00313740);

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00313BB0);

/* the texel corners of symbol glyph k into GS packet p (p[5] / p[7]; the four values as
   locals, v read first, `w + u` / `h + v`: func_0031D430 reads v first too) */
//@ func_00313FD0 0x313FD0
static void func_00313FD0(int k, u64 *p)
{
    int u;
    int v;
    int w;
    int h;
    v = D_003985F0[k].v;
    u = D_003985F0[k].u;
    w = D_003985F0[k].w;
    h = D_003985F0[k].h;
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((w + u) << 4 | 8, (h + v) << 4 | 8);
}

/* digit d of glyph set j at x, y, size w x h, depth z, alpha a; `h = T315_SY(h)` then
   `h + sy` gives the far corner's `addu` its operand order (func_00315AF0 converts h so too) */
//@ func_00314080 0x314080
static void func_00314080(int d, int j, int x, int y, int z, int w, int h, int a, int b)
{
    u64 *p;
    int sy;
    p = func_00105980(func_00107040(D_004E3070[0], D_00398318[j] + 0x3EE3), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    func_001A7AA0(d, p);
    sy = T315_SY(y);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(sy), 0xFFFE - z);
    h = T315_SY(h);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(h + sy), 0xFFFE - z);
    func_00105A20(p, b);
}

/* symbol glyph k of glyph set j at x, y, size w x h, depth z, alpha a (tu_002C2160.c) */
//@ func_003142B0 0x3142B0
void func_003142B0(int k, int j, int x, int y, int z, int w, int h, int a, int b)
{
    u64 *p;
    int t;
    int sy;
    t = D_00398318[j] + 0x3EE3;
    p = func_00105980(func_00107040(D_004E3070[0], t), 0);
    p[3] = func_00107040(D_004E3070[0], t);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    func_00313FD0(k, p);
    sy = T315_SY(y);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(sy), 0xFFFE - z);
    h = T315_SY(h);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(h + sy), 0xFFFE - z);
    func_00105A20(p, b);
}

void func_00314660(int v, int j, int x, int y, int z, int w, int h, int a, int b);

/* the number n with leading zeros to len digits (sprite twin of func_00314F00) */
//@ func_00314500 0x314500
static void func_00314500(int x, int y, int j, int b, int n, int len, int w)
{
    int d;
    int v;
    int i;
    int z;
    d = 1;
    for (v = n / 10; (f32)v >= 1.0f; v /= 10) {
        d++;
    }
    z = len - d;
    for (i = 0; i < z; i++) {
        func_00314080(0, j, x + i * w, y, 0, w, w, 0x80, b);
    }
    func_00314660(n, j, x + w * i, y, 0, w, w, 0x80, b);
}

/* 10 to the e */
static inline int t313_pow10(int e)
{
    int r = 1;
    for (; e > 0; e--) {
        r *= 10;
    }
    return r;
}

/* the number v from x to the right, digit by digit (tu_002C2160.c) */
//@ func_00314660 0x314660
void func_00314660(int v, int j, int x, int y, int z, int w, int h, int a, int b)
{
    int n;
    int i;
    n = func_001A7980(v);
    for (i = n; i > 0; i--) {
        func_00314080(v / func_00137068(10.0, i - 1), j, x + w * (n - i), y, z, w, h, a, b);
        v %= t313_pow10(i - 1);
    }
}

/* the number v ending at x, digit by digit (tu_002C2160.c) */
//@ func_00314810 0x314810
void func_00314810(int v, int j, int x, int y, int z, int w, int h, int a, int b)
{
    int n;
    n = func_001A7980(v);
    for (; n > 0; n--) {
        func_00314080(v / func_00137068(10.0, n - 1), j, x - w * n, y, z, w, h, a, b);
        v %= t313_pow10(n - 1);
    }
}

/* start a roll-up from a to b in steps of n (tu_002C2160.c) */
//@ func_003149C0 0x3149C0
void func_003149C0(T313Cnt *c, int a, int b, int n)
{
    c->f0 = a;
    c->f4 = b;
    c->f8 = 0;
    c->fC = n;
}

/* one step of the roll-up: 0 when it has reached f4 (and sets it), else 1, with a tick every
   second step */
//@ func_003149E0 0x3149E0
int func_003149E0(T313Cnt *c)
{
    if (c->f0 >= c->f4) {
        c->f0 = c->f4;
        return 0;
    }
    c->f0 += c->fC;
    c->f8++;
    if (c->f8 % 2 == 0) {
        func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    return 1;
}

/* end the roll-up at once */
//@ func_00314A70 0x314A70
void func_00314A70(T313Cnt *c)
{
    c->f0 = c->f4;
}

/* frames (60 a second) to 1/1000 s, s, min; `p != NULL` keeps the tests of the callers' stack
   addresses (SceneTitle.c st_time, SceneStageSel.c ss_hms - with a float time here) */
static inline void t315_time(f32 t, int *ms, int *sec, int *min)
{
    if (ms != NULL) {
        *ms = (int)t % 60 * 1000 / 60;
    }
    if (sec != NULL) {
        *sec = (int)t / 60 % 60;
    }
    if (min != NULL) {
        *min = (int)t / 60 / 60;
    }
}

/* the time t (frames) as mm'ss"cc in sprite digits of glyph set j, digit size w
   (ScenePreBattle.c, tu_002C2160.c) */
//@ func_00314A80 0x314A80
void func_00314A80(int x, int y, int w, int b, int j, f32 t)
{
    int min;
    int sec;
    int ms;
    t315_time(t, &ms, &sec, &min);
    func_00314500(x, y, j, b, min, 2, w);
    func_003142B0(4, 0, x + w * 2, y, 0, w, w, 0x80, b);
    func_00314500(x + w * 3, y, j, b, sec, 2, w);
    func_003142B0(5, 0, x + w * 5, y, 0, w, w, 0x80, b);
    func_00314500(x + w * 6, y, j, b, ms / 10, 2, w);
}

static void func_00314F00(int x, int y, int k, int n, int len, int w, int c);

/* the time t (frames) as mm'ss"cc in the font: w = the character width, k / c go to
   func_0030B420 (tu_002BBF00's func_002C04C0) */
//@ func_00314CC0 0x314CC0
void func_00314CC0(int x, int y, int w, int k, int c, f32 t)
{
    int min;
    int sec;
    int ms;
    t315_time(t, &ms, &sec, &min);
    func_00314F00(x, y, k, min, 2, w, c);
    func_0030B420(D_00398650, x + w * 2, y, k, 0, c, w);
    func_00314F00(x + w * 3, y, k, sec, 2, w, c);
    func_0030B420(D_00398658, x + w * 5, y, k, 0, c, w);
    func_00314F00(x + w * 6, y, k, ms / 10, 2, w, c);
}

/* the number n with leading zeros to len digits ("0" per missing digit, then "%d") */
//@ func_00314F00 0x314F00
static void func_00314F00(int x, int y, int k, int n, int len, int w, int c)
{
    u8 buf[0x80];
    int d;
    int v;
    int i;
    int z;
    d = 1;
    for (v = n / 10; (f32)v >= 1.0f; v /= 10) {
        d++;
    }
    z = len - d;
    for (i = 0; i < z; i++) {
        func_0030B420(D_00398660, x + i * w, y, k, 0, c, w);
    }
    func_00120820(buf, D_00398668, n);
    func_0030B420(buf, x + w * i, y, k, 0, c, w);
}

/* pack image id at x, y (alpha 0x80) */
//@ func_00315070 0x315070
void func_00315070(CpBuf *b, int x, int y, int w, int h, int k, u8 id)
{
    func_001B1890(b, id, x, y, 0, w, h, 0x80, k, 0);
}

/* the item-kind picture v (1-5: image D_0036E1A0[v - 1] + 0x3C, texels 0x18 x 0x14) */
//@ func_003150C0 0x3150C0
void func_003150C0(void *a, int x, int y, int w, int h, int k, int v)
{
    T315I5 t = *(T315I5 *)D_0036E1A0;
    if (v > 0) {
        func_001B18F0(a, t.v[v - 1] + 0x3C, x, y, 0, w, h, 0, 0, 0x18, 0x14, 0x80, k, 0);
    }
}

/* the picture of record id (image D_00379F10[id].f0 + 0x31, texels 0x18 x 0x14) */
//@ func_00315170 0x315170
void func_00315170(void *b, int x, int y, int w, int h, int k, int id)
{
    func_001B18F0(b, D_00379F10[id].f0 + 0x31, x, y, 0, w, h, 0, 0, 0x18, 0x14, 0x80, k, 0);
}

/* the same picture at a float position with colour bytes and scale (tu_002ED2E0.c) */
//@ func_003151F0 0x3151F0
void func_003151F0(CpBuf *b, f32 *pos, u8 *col, int k, int id, f32 sx, f32 sy)
{
    func_001B15B0(b, D_00379F10[id].f0 + 0x31, pos, col, k, 0, sx, sy);
}

/* the image of item kind id (0-15; 14 and 15 swapped, 15 otherwise) */
//@ func_00315240 0x315240
int func_00315240(int id)
{
    switch (id) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    case 11:
        return 11;
    case 12:
        return 12;
    case 13:
        return 13;
    case 14:
        return 15;
    case 15:
        return 14;
    }
    return 15;
}

/* the image of item kind id at x, y (alpha 0x80) */
//@ func_00315300 0x315300
void func_00315300(void *b, int x, int y, int w, int h, int k, u8 id)
{
    func_001B1890(b, func_00315240(id), x, y, 0, w, h, 0x80, k, 0);
}

/* pack image k + 0x2B (the level / rank plates) at x, y */
//@ func_00315390 0x315390
static void func_00315390(CpBuf *b, int x, int y, int w, int h, int c, u8 k)
{
    func_001B1890(b, k + 0x2B, x, y, 0, w, h, 0x80, c, 0);
}

/* pack image 0x26 at x, y with alpha a */
//@ func_003153E0 0x3153E0
void func_003153E0(CpBuf *b, int x, int y, int w, int h, u8 a, int k)
{
    func_001B1890(b, 0x26, x, y, 0, w, h, a, k, 0);
}

/* an item-count byte of GameChara.fC5[]: set and bit 7 clear, as a value (StatePreBattle.c
   spb_on, ItemModel.c im_on) */
static inline int t315_on(u8 v)
{
    if (v == 0) {
        return 0;
    }
    return (v & 0x80) == 0;
}

/* func_00315430: NON-MATCHING (80.9%: registers; D_0039C298 by lui / addiu), best attempt in nonmatching/tu_00313FD0/func_00315430.c */
INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_00315430);

/* the x corner as func_001A9210's T1A9_PX (a shift: T315_PX's `* 16` swaps the operands of the
   `or` of x and y in four of the twelve corner words) */
#define T315_PXS(v) (((v) << 4) + 0x7000)
/* one of the six frame pieces of func_00315AF0 (texture 0x3F5D): grey 0x80 with alpha a, texel
   corners u0 / v0 - u1 / v1, screen corners xa / ya - xb / yb at depth 0xFFFE - z (func_001A9210's
   T1A9_SPR) */
#define T315_FR(q, u0, v0, u1, v1, xa, ya, xb, yb) \
    p[q][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (u8)a, 0x3F800000); \
    p[q][5] = SCE_GS_SET_UV(u0, v0); \
    p[q][7] = SCE_GS_SET_UV(u1, v1); \
    p[q][6] = SCE_GS_SET_XYZ(T315_PXS(xa), T315_PY(ya), 0xFFFE - z); \
    p[q][8] = SCE_GS_SET_XYZ(T315_PXS(xb), T315_PY(yb), 0xFFFE - z);

/* a character's special-item record frame (ScenePreBattle.c; matched in batch 199): six frame
   pieces over w x h (at least 0x20 x 0x10 after the height's conversion), then (d == 0) the
   heading 0x17, the special plate of the count byte fC5[0x28] (dimmed when bit 7 is set) or an
   empty one, and the cursor frame for side 0xFF. `int a` (ScenePreBattle.c's prototype says u8):
   the calls take it unmasked, the colour word masks it */
//@ func_00315AF0 0x315af0
void func_00315AF0(int x, int y, int z, int w, int h, int a, int f, u8 side, int ch, int d)
{
    u64 *p[6];
    int i;
    int y0;
    int m;
    u8 v;
    u8 n;
    int col;
    for (i = 0; i < 6; i++) {
        p[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F5D), 0);
        p[i][3] = func_00107040(D_004E3078[0], 0x3F5D);
    }
    y0 = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    m = w - 0x20;
    T315_FR(0, 0xA88, 0x488, 0xB88, 0x508, x, y0, x + 0x10, y0 + 8)
    T315_FR(1, 0xB88, 0x488, 0xC08, 0x508, x + 0x10, y0, m + (x + 0x10), y0 + 8)
    T315_FR(2, 0xC08, 0x488, 0xD08, 0x508, m + (x + 0x10), y0, x + 0x20 + m, y0 + 8)
    T315_FR(3, 0xA88, 0x508, 0xB88, 0x588, x, y0 + 8, x + 0x10, y0 + h)
    T315_FR(4, 0xB88, 0x508, 0xC08, 0x588, x + 0x10, y0 + 8, m + (x + 0x10), y0 + h)
    T315_FR(5, 0xC08, 0x508, 0xD08, 0x588, m + (x + 0x10), y0 + 8, x + 0x20 + m, y0 + h)
    for (i = 0; i < 6; i++) {
        func_00105A20(p[i], f);
    }
    if (d == 0) {
        func_0031DC50(0x17, x + 0x10, y + 5, 0, f, a);
        v = T315_GS->chara[ch].fC5[0x28];
        n = v & ~0x80;
        if (n > 0) {
            col = (t315_on(v) == 1) ? 0x80 : 0x4A;
            func_0031D170(x + 0x10, y + 0x15, 0, 0x70, 0x14, (u8)col, a, f, T315_T1550->r[ch].b[3], n);
        } else {
            func_0031D750(x + 0x10, y + 0x15, 0, 0x70, 0x14, 0x80, a, f);
        }
        if (side == 0xFF) {
            func_0030D170(x + 0xC, y + 0x13, 0, 0x78, 0x18, 0x80, f);
        }
    }
}

/* a character's item-kind page (ScenePreBattle.c): the window, three bars, four headings, then
   4 columns x 10 rows of level plates for the kind bytes of chara ch (count in bits 0..6, dimmed
   with bit 7), an empty plate where the count is 0, and the cursor frame on entry side (< 40);
   d != 0 draws only the window */
//@ func_00316210 0x316210
void func_00316210(int x, int y, int z, int w, int h, int a, int f, u8 side, int ch, int d)
{
    T315I4 ids = *(T315I4 *)D_0036E1C0;
    T315I8 pos = *(T315I8 *)D_0036E1D0;
    T315I9 bar = *(T315I9 *)D_0036E1F0;
    int i;
    int j;
    u8 v;
    u8 n;
    int col;
    func_0030DBC0(x, y, z, w, h, (u8)a, f);
    if (d == 0) {
        for (i = 0; i < 3; i++) {
            func_0030FF00(x + bar.v[i * 3], y + bar.v[i * 3 + 1], 0, 8, bar.v[i * 3 + 2], (u8)a, f);
        }
        for (i = 0; i < 4; i++) {
            func_0031DC50(ids.v[i], x + pos.v[i * 2], y + pos.v[i * 2 + 1], 0, f, a);
        }
        /* the record read in place each time (a GameChara * local moved the base's registers) */
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 10; j++) {
                v = D_004DEAB0.chara[ch].fC5[i * 10 + j];
                n = v & ~0x80;
                if (n > 0) {
                    col = (t315_on(v) == 1) ? 0x80 : 0x4A;
                    func_0031B090(x + 0x10 + i * 0x78, y + 0x14 + j * 0x14, 0, 0x70, 0x14,
                                  (u8)col, a, f, i * 10 + j, n);
                } else {
                    func_0031D750(x + 0x10 + i * 0x78, y + 0x14 + j * 0x14, 0, 0x70, 0x14, 0x80, a,
                                  f);
                }
            }
        }
        if (side <= 0x27) {
            func_0030D170(x + 0xC + side / 10 * 0x78, y + 0x12 + side % 10 * 0x14, 0, 0x78, 0x18,
                          0x80, f, 10);
        }
    }
}

/* an item record of the character's list (ScenePreBattle.c's func_002D9EA0): the window
   (b1: the cursor's, b0: highlighted), the name (every fourth id in the plain font), the item
   image tb[id % 4] and the kind plate */
//@ func_003165C0 0x3165C0
void func_003165C0(CpBuf *pk, void **tb, int x, int y, int w, int h, int k, GcItem *it, int b0,
                   int b1)
{
    int id;
    func_0030E9A0(x, y, 0, w, h, 0x80, k);
    if (b1 == 1) {
        func_0030EE30(x, y, 0, w, h, 0x80, k);
    } else if ((u8)(it->id % 4) >= 3) {
        func_0030F700(x, y, 0, w, h, D_0039C298, 0, 0x32, k);
    }
    if (b0 == 1) {
        func_003153E0(pk, x + 8, y - 1, 0x18, 0x18, 0x80, 0);
    }
    id = it->id;
    if ((u8)(id % 4) >= 3) {
        func_0030B750(D_0037F7F0[id], x + 0x44, y + 3, 0x80, 0, 0, 16.0f);
    } else {
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(D_0037F7F0[it->id], x + 0x44, y + 3, 0x80, 0x10, 0, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
    }
    func_00313070(tb[(u8)(it->id % 4)], x + 0x20, y, 0, 0x20, 0x16, k, 0x80);
    func_003150C0(pk, x + 0xCC, y + 1, 0x14, 0x14, 0, it->f1);
}

/* pack image k + 0x11 at x, y; for k < 10 also the level lv as two digits (images 0x1C..),
   coloured by its range */
//@ func_00316880 0x316880
static void func_00316880(CpBuf *b, int x, int y, int z, int w, int h, u8 a, int c, int k, u8 lv)
{
    f32 pos[4];
    int i;
    int d;
    func_001B1890(b, k + 0x11, x, y, z, w, h, a, c, 0);
    if (k < 10) {
        if (lv > 0 && lv < 10) {
            i = 0;
        } else if (lv < 0x10) {
            i = 1;
        } else if (lv < 0x15) {
            i = 2;
        }
        d = (u8)(lv / 10);
        if (d) {
            pos[0] = x + 0x2D;
            pos[1] = y + 1;
            pos[2] = z;
            pos[3] = 1.0f;
            func_001B15B0(b, d + 0x1C, pos, &D_0036E218[i * 4], c, 0, 1.0f, 1.0f);
        }
        pos[0] = x + 0x39;
        pos[1] = y + 1;
        pos[2] = z;
        pos[3] = 1.0f;
        func_001B15B0(b, (u8)(lv % 10) + 0x1C, pos, &D_0036E218[i * 4], c, 0, 1.0f, 1.0f);
    }
}

/* the item card with the picture from the image table tb (ScenePreBattle.c; func_00316E10's
   twin without the hide flag): window 0xEC x 0xD6, the cursor mark (m == 1), the name, the
   picture tb[id % 4], the headings, the kind plate, the number and the (kind, value) pairs */
//@ func_00316A80 0x316A80
void func_00316A80(CpBuf *pk, void **tb, int x, int y, int k, GcItem *it, int m)
{
    u8 buf[0x40];
    int id;
    int i;
    func_0030DBC0(x, y, 0, 0xEC, 0xD6, 0x80, k);
    if (m == 1) {
        func_001B1890(pk, 0x28, x + 0xAA, y - 0xF, 0, -1, -1, 0x80, k, 0);
    }
    id = it->id;
    if ((u8)(id % 4) >= 3) {
        func_0030B750(D_0037F7F0[id], x + 0x10, y + 0x16, 0xCC, k, 0, 20.0f);
    } else {
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 20.0f;
        D_0047C0C4[0] = 20.0f;
        func_00146630(D_0037F7F0[it->id], x + 0x10, y + 0x16, k, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
    }
    func_00313070(tb[(u8)(it->id % 4)], x + 0x18, y + 0x2E, 0, 0x68, 0x4E, k, 0x80);
    func_0031DD70(0, x + 0x84, y + 0x2E, 0, -1, -1, k, 0x80);
    func_003150C0(pk, x + 0xC4, y + 0x2A, 0x18, 0x14, k, it->f1);
    func_0031DD70(1, x + 0x84, y + 0x40, 0, -1, -1, k, 0x80);
    func_00120820(buf, D_00398668, D_0037A198[it->id]);
    func_0030B610(buf, x + 0xD4, y + 0x52, k, 0, 6, 16.0f);
    for (i = 0; i < it->n; i++) {
        func_00316880(pk, x + 0x18 + (i % 2) * 0x50, y + 0x80 + (i / 2) * 0x14, 0, -1, -1, 0x80,
                      0, it->v[i], it->v[i + 8]);
    }
}

//@ func_00316DE0 0x316DE0
void func_00316DE0(CpBuf *c, CpBuf *b, int x, int y, int z, GcItem *it, int m)
{
    func_00316E10(c, b, x, y, 0xEC, 0xD6, z, it, m, 0);
}

/* the item card (tu_002C2160.c's func_002C7B50, func_00316DE0): the window, the cursor mark
   (m == 1), the name (every fourth id in the plain font, 20.0 high), the picture (func_00315070
   of pack b), the two headings, the kind plate, the number D_0037A198[id] and the item's
   (kind, value) pairs in two columns; hide != 0 draws only the window */
//@ func_00316E10 0x316E10
void func_00316E10(CpBuf *pk, CpBuf *b, int x, int y, int w, int h, int k, GcItem *it, int m,
                   int hide)
{
    u8 buf[0x40];
    int id;
    int i;
    func_0030DBC0(x, y, 0, w, h, 0x80, k);
    if (hide == 0) {
        if (m == 1) {
            func_001B1890(pk, 0x28, x + 0xAA, y - 0xF, 0, -1, -1, 0x80, k, 0);
        }
        id = it->id;
        if ((u8)(id % 4) >= 3) {
            func_0030B750(D_0037F7F0[id], x + 0x10, y + 0x16, 0xCC, k, 0, 20.0f);
        } else {
            D_0047C0A4[0] = 6;
            D_0047C0A8[0] = 6;
            D_0047C0AC[0] = 6;
            D_0047C0B0[0] = 6;
            D_0047C0C0[0] = 20.0f;
            D_0047C0C4[0] = 20.0f;
            func_00146F10(D_0037F7F0[it->id], x + 0x10, y + 0x16, 0xCC, 0x14, k, 0);
            D_0047C0C0[0] = 16.0f;
            D_0047C0C4[0] = 16.0f;
            D_0047C0A4[0] = 5;
            D_0047C0A8[0] = 5;
            D_0047C0AC[0] = 5;
            D_0047C0B0[0] = 5;
        }
        func_00315070(b, x + 0x18, y + 0x2E, 0x68, 0x4E, 0, it->id);
        func_0031DD70(0, x + 0x84, y + 0x2E, 0, -1, -1, k, 0x80);
        func_003150C0(pk, x + 0xC4, y + 0x2A, 0x18, 0x14, k, it->f1);
        func_0031DD70(1, x + 0x84, y + 0x40, 0, -1, -1, k, 0x80);
        func_00120820(buf, D_00398668, D_0037A198[it->id]);
        func_0030B610(buf, x + 0xD4, y + 0x52, k, 0, 6, 16.0f);
        for (i = 0; i < it->n; i++) {
            func_00316880(pk, x + 0x18 + (i % 2) * 0x50, y + 0x80 + (i / 2) * 0x14, 0, -1, -1, 0x80,
                          0, it->v[i], it->v[i + 8]);
        }
    }
}

/* a record of the character list: the record (func_003171F0), then the image tim */
//@ func_00317150 0x317150
void func_00317150(CpBuf *b, void *tim, int x, int y, int k, int w, int h, int a, int f,
                   int id, int b0, int b1)
{
    func_003171F0(b, x, y, k, w, h, a, f, id, b0, b1);
    func_00313070(tim, x + 0x20, y - 1, k, 0x14, 0x16, f, 0x80);
}

/* a record of the character list: the window (b1: the cursor's; a level 5+ record gets the
   coloured inlay), the mark of the player's own record (b0), the name in two glyph rows and the
   kind plate */
//@ func_003171F0 0x3171F0
static void func_003171F0(CpBuf *b, int x, int y, int z, int w, int h, int a, int k, int id, int b0,
                   int b1)
{
    u8 lv;
    int c;
    func_0030E9A0(x, y, z, w, h, a, k);
    if (b1 == 1) {
        func_0030EE30(x, y, z, w, h, a, k);
    } else if (T315_TBL->def[id].f1 >= 5) {
        func_0030F700(x, y, 0, w, h, D_0039C298, 0, 0x32, k);
    }
    lv = T315_TBL->def[id].f1;
    if (lv >= 5) {
        c = 0x17;
    } else {
        c = 6;
    }
    if (b0 == 1) {
        func_003153E0(b, x + 8, y - 1, 0x18, 0x18, a, k);
    }
    if (lv >= 5) {
        func_001B03C0(func_0019D340(id), func_0019D310(id), x + 0x38, y + 3, z, k, c, 0x16, 0x80,
                      16.0f, 16.0f);
    } else {
        func_001B0250(func_0019D340(id), func_0019D310(id), x + 0x38, y + 3, z, k, c, 0x80, 16.0f,
                      16.0f);
    }
    func_00315170(b, x + 0xB8, y + 1, -1, -1, k, id);
}

/* the cursor's record of the character list */
//@ func_00317440 0x317440
void func_00317440(CpBuf *b, void *tim, int x, int y, int k, int id, int mine)
{
    u64 *p;
    func_00317500(b, x, y, k, id, mine, 1);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
    func_00313070(tim, x + 0x96, y + 0x20, 0, 0x3C, 0x44, k, 0x80);
}

/* an item's card (func_00317440's body, matched in batch 199 at the first compile; tu_002ED2E0.c's
   func_002F0FC0 is its shop twin): the window, the picture (rank >= 5 with an outline), two
   values with their headings, the level bar, eight rows of bars and numbers (f = 0:
   func_00311390 / func_003108B0, f = 1: func_00311710 / func_003109D0), the kind
   plate and its name, and the "own" mark */
//@ func_00317500 0x317500
static void func_00317500(CpBuf *b, int x, int y, int k, int id, int mine, int f)
{
    T315I8 t = *(T315I8 *)D_0036E230;
    char s[0x80];
    u8 i;
    int j;
    int col;
    func_0030DBC0(x, y, 0, 0xE2, 0x10C, 0x80, k);
    i = id;
    if (T315_TBL->def[i].f1 >= 5) {
        func_001B03C0(func_0019D340(i), func_0019D310(i), x + 0x10, y + 0x10, 0, k, 0x17, 0x16, 0x80,
                      20.0f, 20.0f);
    } else {
        func_001B0250(func_0019D340(i), func_0019D310(i), x + 0x10, y + 0x10, 0, k, 6, 0x80, 20.0f,
                      20.0f);
    }
    col = func_00311CD0(i, 9) ? 1 : 6;
    func_0031DC50(9, x + 0x10, y + 0x42, 0, k, 0x80);
    func_00120820((u8 *)s, D_00398668, T315_GSI->r[i].f4 + 1);
    func_0030B420(s, x + 0x46, y + 0x42, k, 0, col, 16.0f);
    col = func_00311CD0(i, 8) ? 1 : 6;
    func_0031DC50(8, x + 0x10, y + 0x54, 0, k, 0x80);
    func_00120820((u8 *)s, D_00398668, T315_GSI->r[i].f0);
    func_0030B420(s, x + 0x46, y + 0x54, k, 0, col, 16.0f);
    func_001ADFA0(x + 0x46, y + 0x66, 0, 4, 0, 0x60, k, func_00311390(i, 8), 0.0f, 1.0f);
    for (j = 0; j < 8; j++) {
        func_0031DC50(t.v[j], x + 0x10, y + 0x76 + j * 0x12, 0, k, 0x80);
    }
    switch (f) {
        case 0:
        for (j = 0; j < 4; j++) {
            func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, j + 5, 0, 0x60, k, func_00311390(i, j), 0.0f,
                          1.0f);
            func_00120820((u8 *)s, D_00398668, func_003108B0(id, j));
            func_0030B610(s, x + 0xCE, y + 0x76 + j * 0x12, k, 0, col, 14.0f);
        }
        for (; j < 8; j++) {
            func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, 9, 0, 0x60, k, func_00311390(i, j), 0.0f,
                          1.0f);
            func_00120820((u8 *)s, D_00398668, func_003108B0(id, j));
            func_0030B610(s, x + 0xCE, y + 0x76 + j * 0x12, k, 0, col, 14.0f);
        }
        break;
            case 1:
        for (j = 0; j < 4; j++) {
            func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, j + 5, 0, 0x60, k, func_00311710(i, j), 0.0f,
                          1.0f);
            func_00120820((u8 *)s, D_00398668, func_003109D0(id, j));
            func_0030B610(s, x + 0xCE, y + 0x76 + j * 0x12, k, 0, col, 14.0f);
        }
        for (; j < 8; j++) {
            func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, 9, 0, 0x60, k, func_00311710(i, j), 0.0f,
                          1.0f);
            func_00120820((u8 *)s, D_00398668, func_003109D0(id, j));
            func_0030B610(s, x + 0xCE, y + 0x76 + j * 0x12, k, 0, col, 14.0f);
        }
        break;
            }
    func_00315170(b, x + 0x10, y + 0x2C, -1, -1, 0, i);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(D_00381F40[D_00379F10[(u8)id].f0], x + 0x26, y + 0x30, 0x6C, 0x10, k, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    if (mine) {
        func_001B1890(b, 0x29, x + 0xA0, y - 0x10, 0, -1, -1, 0x80, k, 0);
    }
}

/* a record of the item list (ScenePreBattle.c's func_002DA3F0, tu_002ED2E0.c): the window
   (b1: the cursor's; a level 4+ record gets the coloured inlay and the text mode 3 / 0x16),
   the player's mark (b0), the picture (mode 0: func_00315300 of pack t, mode 1: image t + id),
   the name and the level plate */
//@ func_00317C40 0x317C40
void func_00317C40(CpBuf *b, u8 *t, int mode, int x, int y, int z, int w, int h, u8 a, int k,
                   int id, int b0, int b1)
{
    u8 lv;
    int c;
    func_0030E9A0(x, y, z, w, h, a, k);
    if (b1 == 1) {
        func_0030EE30(x, y, z, w, h, a, k);
    } else if (T315_R2->r[id].f1 >= 4) {
        func_0030F700(x, y, 0, w, h, D_0039C298, 0, 0x32, k);
        D_0047C0B8[0] = 3;
        D_0047C0B4[0] = 0x16;
    }
    lv = T315_R2->r[id].f1;
    if (lv >= 4) {
        c = 0x17;
    } else {
        c = 6;
    }
    if (b0 == 1) {
        func_003153E0(b, x + 8, y + 1, 0x18, 0x18, a, 0);
    }
    if (mode == 0) {
        func_00315300(t, x + 0x20, y, 0x20, 0x16, 0, id);
    } else if (mode == 1) {
        func_00313070(t + id, x + 0x20, y + 1, 0, 0x20, 0x16, k, 0x80);
    }
    D_0047C0A4[0] = c;
    D_0047C0A8[0] = c;
    D_0047C0AC[0] = c;
    D_0047C0B0[0] = c;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(D_0037FAE0[id], x + 0x44, y + 3, 0x54, 0x10, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_00315390(b, x + 0xA0, y + 1, -1, -1, 0, D_0037A386[id].f0);
    if (lv >= 4) {
        D_0047C0B8[0] = 1;
    }
}

/* the record card of the list (ScenePreBattle.c func_002DA3F0, tu_002ED2E0.c): the window, the
   picture (mode 0: func_00315300 of pack t, mode 1: image t + id), the level plate, the name
   (in the plain font from level 4), three bars from the record's sc_ubase entry 0x23C + id
   with their headings, and the cursor mark (b) */
//@ func_00317F30 0x317F30
void func_00317F30(CpBuf *pk, u8 *t, int mode, int x, int y, int k, u8 id, int b)
{
    f32 sc[3];
    T315I6 pos = *(T315I6 *)D_0036E250;
    int n = id;     /* the int copy: the original masks id once at entry for these uses, the
                       u8 parameter itself goes to func_00315300, t + id, D_0037A386[id] */
    T315UInfo *u = (T315UInfo *)D_004C7850[0] + (n + 0x23C);
    u8 i;
    func_0030DBC0(x, y, 0, 0xD8, 0xBC, 0x80, k);
    if (mode == 0) {
        func_00315300(t, x + 0x20, y + 0x2E, 0x68, 0x50, k, id);
    } else if (mode == 1) {
        func_00313070(t + id, x + 0x20, y + 0x2E, 0, 0x68, 0x50, k, 0x80);
    }
    func_00315390(pk, x + 0x80, y + 0x14, -1, -1, 0, D_0037A386[id].f0);
    if (T315_R2->r[n].f1 >= 4) {
        func_0030B750(D_0037FAE0[n], x + 0x10, y + 0x16, 0x6C, k, 0, 20.0f);
    } else {
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 20.0f;
        D_0047C0C4[0] = 20.0f;
        func_00146F10(D_0037FAE0[n], x + 0x10, y + 0x16, 0x6C, 0x14, k, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
    }
    sc[0] = u->fC / 100.0f;
    sc[1] = (u->f10 + 1) / 6.0f;
    sc[2] = (u->f16 - 0x78) / 120.0f;
    for (i = 0; i < 3; i++) {
        func_001ADFA0(x + 0x54, y + 0x84 + i * 0x12, 0, 9, 9, 0x60, k, sc[i], 0.0f, 1.0f);
    }
    for (i = 0; i < 3; i++) {
        func_0031DD70(i + 2, x + pos.v[i * 2], y + pos.v[i * 2 + 1], 0, -1, -1, k, 0x80);
    }
    if (b) {
        func_001B1890(pk, 0x2A, x + 0x90, y - 8, 0, -1, -1, 0x80, k, 0);
    }
}

/* the characters whose flag bit is set (StateTreasures.c's func_001F0060 without the
   exclusions) */
//@ func_00318330 0x318330
void func_00318330(T315List *l)
{
    int i;

    l->n = 0;
    for (i = 0; i < 0x1A; i++) {
        if (D_004DEAB0.flags[i >> 3] & (u8)(1 << (i % 8))) {
            l->id[l->n] = i;
            l->n++;
        }
    }
}

/* the rank page t (0 / 1 / 2) and its title image */
static inline u8 t315_rank(int t)
{
    u8 k;
    switch (t) {
    case 0:
        k = 1;
        break;
    case 1:
        k = 0;
        break;
    case 2:
        k = 2;
        break;
    }
    return k;
}

//@ func_003183B0 0x3183B0
/* the rank page t's title bar: two plates of texture 0x3F61 and a colour band of the page's
   kind (t315_rank) from the plates' right part to the right */
static void func_003183B0(int x, int y, int z, int a, int k, int t)
{
    u64 *p[2];
    u64 *q;
    int i;
    u8 c;
    c = t315_rank(t);
    for (i = 0; i < 2; i++) {
        p[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F61), 0);
        p[i][3] = func_00107040(D_004E3078[0], 0x3F61);
    }
    p[0][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[0][5] = SCE_GS_SET_UV(0x8, 0x1D48);
    p[0][7] = SCE_GS_SET_UV(0x5F8, 0x1D78);
    p[0][6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE - z);
    p[0][8] = SCE_GS_SET_XYZ(T315_PX(x + 0x60), T315_PY(T315_SY(y + 0x1C)), 0xFFFE - z);
    q = p[1];
    q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q[5] = SCE_GS_SET_UV(0x608, 0x1D48);
    q[7] = SCE_GS_SET_UV(0x678, 0x1D78);
    q[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x60), T315_PY(T315_SY(y)), 0xFFFE - z);
    q[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x120), T315_PY(T315_SY(y + 0x1C)), 0xFFFE - z);
    for (i = 0; i < 2; i++) {
        func_00105A20(p[i], k);
    }
    q = func_00105730();
    func_001056F0(q);
    q[3] = SCE_GS_SET_RGBAQ(D_003986B0[c].r, D_003986B0[c].g, D_003986B0[c].b, 0, 0x3F800000);
    q[5] = SCE_GS_SET_RGBAQ(D_003986B0[c].r, D_003986B0[c].g, D_003986B0[c].b, 0x33, 0x3F800000);
    q[7] = SCE_GS_SET_RGBAQ(D_003986B0[c].r, D_003986B0[c].g, D_003986B0[c].b, 0, 0x3F800000);
    q[9] = SCE_GS_SET_RGBAQ(D_003986B0[c].r, D_003986B0[c].g, D_003986B0[c].b, 0x33, 0x3F800000);
    switch (c) {
    case 0:
        q[4] = SCE_GS_SET_XYZ(T315_PX(x + 0x66), T315_PY(T315_SY(y)), 0xFFFE);
        q[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x126), T315_PY(T315_SY(y)), 0xFFFE);
        q[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x66), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        q[10] = SCE_GS_SET_XYZ(T315_PX(x + 0x126), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        func_001057D0(q, k);
        break;
    case 1:
        q[4] = SCE_GS_SET_XYZ(T315_PX(x + 0x60), T315_PY(T315_SY(y)), 0xFFFE);
        q[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x128), T315_PY(T315_SY(y)), 0xFFFE);
        q[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x60), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        q[10] = SCE_GS_SET_XYZ(T315_PX(x + 0x128), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        func_001057D0(q, k);
        break;
    case 2:
        q[4] = SCE_GS_SET_XYZ(T315_PX(x + 0x76), T315_PY(T315_SY(y)), 0xFFFE);
        q[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x146), T315_PY(T315_SY(y)), 0xFFFE);
        q[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x76), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        q[10] = SCE_GS_SET_XYZ(T315_PX(x + 0x146), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        func_001057D0(q, k);
        break;
    }
}

//@ func_00318B50 0x318B50
void func_00318B50(int x, int y, int z, int a, int k, int t)
{
    u8 r;
    func_003183B0(x, y, z, a, k, t);
    r = t315_rank(t);
    switch (r) {
    case 0:
        func_0031DC50(0x21, x + 0x98, y + 5, 0, k, 0x80);
        break;
    case 1:
        func_0031DC50(0x22, x + 0x78, y + 5, 0, k, 0x80);
        break;
    case 2:
        func_0031DC50(0x23, x + 0xA8, y + 5, 0, k, 0x80);
        break;
    }
}

//@ func_00318C70 0x318C70
void func_00318C70(int x, int y, int z, int a, int k, int t)
{
    u8 r;
    func_003183B0(x, y, z, a, k, t);
    r = t315_rank(t);
    switch (r) {
    case 0:
        func_0031DD70(0x21, x + 0x96, y + 3, 0, -1, -1, k, 0x80);
        break;
    case 1:
        func_0031DD70(0x22, x + 0x76, y + 3, 0, -1, -1, k, 0x80);
        break;
    case 2:
        func_0031DD70(0x23, x + 0xA6, y + 3, 0, -1, -1, k, 0x80);
        break;
    }
}

/* the level gauge (ScenePreBattle.c): the cells of the two rows lit up to level lv (thresholds
   D_00398320 / D_00398330), then the frame pieces through func_0030C040 */
//@ func_00318DB0 0x318DB0
void func_00318DB0(int x, int y, int k, u8 a, u8 lv)
{
    int slot = D_005EC5D8[0];
    int dy1;        /* the declaration order sets the spill slots (dy1 highest) */
    int dx1;
    int dy2;
    int dx2;
    int t;
    int i;
    int cx;
    int cy2;
    int cy;
    int cx2;
    if (lv < 4) {
        t = 0;
        dx1 = 0x10;
        dy1 = 2;
        dx2 = 8;
        dy2 = 6;
    } else {
        t = 4;
        dx1 = 8;
        dy2 = 4;
        dy1 = 2;
        dx2 = 3;
    }
    for (i = 0; i < 11; i++) {
        if (lv >= D_00398320[i]) {
            func_002D2660(dx1 + (x + D_0036E060[t].x + i * D_0036E060[t].dx),
                          dy1 + (y + D_0036E060[t].y), 0x18, 0x10, k, a);
        }
    }
    for (i = 0; i < 7; i++) {
        if (lv >= D_00398330[i]) {
            func_002D2AC0(dx2 + (x + D_0036E060[t].x + i * D_0036E060[t].dx),
                          dy2 + (y + D_0036E060[t].y), 0x20, 0x20, k, a);
        }
    }
    cx = D_0036E060[t].x;
    cy = y + D_0036E060[t].y;
    func_0030C040(slot, 0, x + cx, cy, 0, a, k, 0x14, 0x14);
    for (i = 0; i < 11; i++) {
        if (lv < D_00398320[i]) {
            break;
        }
        cx += D_0036E060[t].dx;
        func_0030C040(slot, 0, x + cx, cy, 0, a, k, 0x14, 0x14);
    }
    cx = D_0036E060[t + 1].x;
    cy2 = y + D_0036E060[t + 1].y;
    func_0030C040(slot, 1, x + cx, cy2, 0, a, k, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (lv < D_00398330[i]) {
            break;
        }
        cx += D_0036E060[t + 1].dx;
        func_0030C040(slot, 1, x + cx, cy2, 0, a, k, 0x14, 0x14);
    }
    cx = x + D_0036E060[t + 1].x;
    func_0030C040(slot, 3, cx, y + D_0036E060[t + 2].y, 0, a, k, 0x14, 0x14);
    cx2 = cx + 0x16;
    func_0030C040(slot, 0, cx2, y + D_0036E060[t + 2].y, 0, a, k, 0x14, 0x14);
    func_0030C040(slot, 3, cx, y + D_0036E060[t + 3].y, 0, a, k, 0x14, 0x14);
    func_0030C040(slot, 1, cx2, y + D_0036E060[t + 3].y, 0, a, k, 0x14, 0x14);
}

/* the y of gauge row r plus its second step (an inline: written in place, MWCC puts the dy load
   first in the last addu) */
static inline int t315_gy(int y, int r) { return y + D_0036E060[r].y + D_0036E060[r].dy; }

/* the level gauge of the second page (ScenePreBattle.c, tu_002F9D10.c; tu_002C2160.c's
   func_002CAA70 with one level): rows 8-11 of D_0036E060, thresholds D_00398360 (7) /
   D_00398380 (3) / D_00398390 (4 x 2). The last frame x + 0x16 reuses cy (a later web: a
   dedicated cx2 got the higher register) */
//@ func_00319220 0x319220
void func_00319220(int x, int y, int k, u8 a, u8 lv)
{
    int slot = D_005EC5D8[0];
    int i;
    int j;
    int cx;
    int cy;
    int cy3;
    for (i = 0; i < 7; i++) {
        if (lv >= D_00398360[i]) {
            func_002D2660(x + D_0036E060[8].x + i * D_0036E060[8].dx + 0x10, y + D_0036E060[8].y + 2,
                          0x18, 0x10, k, a);
        }
    }
    for (i = 0; i < 3; i++) {
        if (lv >= D_00398380[i]) {
            func_002D2AC0(x + D_0036E060[8].x + i * D_0036E060[8].dx + 8, y + D_0036E060[8].y + 6,
                          0x20, 0x20, k, a);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (lv >= D_00398390[i][j]) {
                func_002D2890(x + D_0036E060[9].x + i * D_0036E060[9].dx + 2,
                              y + D_0036E060[9].y + j * D_0036E060[9].dy + 8, 0x10, 0x18, k, a);
            }
        }
    }
    cx = D_0036E060[8].x;
    cy = y + D_0036E060[8].y;
    func_0030C040(slot, 0, x + cx, cy, 0, a, k, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (lv < D_00398360[i]) {
            break;
        }
        cx += D_0036E060[8].dx;
        func_0030C040(slot, 0, x + cx, cy, 0, a, k, 0x14, 0x14);
    }
    cx = D_0036E060[9].x;
    cy = y + D_0036E060[9].y;
    func_0030C040(slot, 1, x + cx, cy, 0, a, k, 0x14, 0x14);
    for (i = 0; i < 3; i++) {
        if (lv < D_00398380[i]) {
            break;
        }
        cx += D_0036E060[9].dx;
        func_0030C040(slot, 1, x + cx, cy, 0, a, k, 0x14, 0x14);
    }
    cy3 = y + (D_0036E060[9].y + D_0036E060[9].dy);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (lv < D_00398390[i][j]) {
                break;
            }
            func_0030C040(slot, 1, x + D_0036E060[9].x + i * D_0036E060[9].dx,
                          cy3 + j * D_0036E060[9].dy, 0, a, k, 0x14, 0x14);
        }
    }
    cx = x + D_0036E060[9].x;
    func_0030C040(slot, 3, cx, y + D_0036E060[10].y, 0, a, k, 0x14, 0x14);
    cy = cx + 0x16;
    func_0030C040(slot, 0, cy, y + D_0036E060[10].y, 0, a, k, 0x14, 0x14);
    func_0030C040(slot, 3, cx, t315_gy(y, 11), 0, a, k, 0x14, 0x14);
    func_0030C040(slot, 1, cy, t315_gy(y, 11), 0, a, k, 0x14, 0x14);
}

/* the level gauge of the third page (ScenePreBattle.c, tu_002F9D10.c; tu_002C2160.c's
   func_002CAFD0 with one level): rows 12-15 of D_0036E060, thresholds D_00398338 (7) /
   D_00398340 (3) / D_00398348 (4) / D_00398350 (2). cy2 declared first: the two spilled row
   y's take the original's stack slots that way */
//@ func_00319710 0x319710
void func_00319710(int x, int y, int k, u8 a, u8 lv)
{
    int slot = D_005EC5D8[0];
    int cy2;
    int i;
    int cx;
    int cy;
    int cy3;
    for (i = 0; i < 7; i++) {
        if (lv >= D_00398338[i]) {
            func_002D2660(x + D_0036E060[12].x + i * D_0036E060[12].dx + 0x10, y + D_0036E060[12].y + 2,
                          0x18, 0x10, k, a);
        }
    }
    for (i = 0; i < 3; i++) {
        if (lv >= D_00398340[i]) {
            func_002D2AC0(x + D_0036E060[12].x + i * D_0036E060[12].dx + 8, y + D_0036E060[12].y + 6,
                          0x20, 0x20, k, a);
        }
    }
    for (i = 0; i < 4; i++) {
        if (lv >= D_00398348[i]) {
            func_002D2890(x + D_0036E060[13].x + i * D_0036E060[13].dx + 2, y + D_0036E060[13].y + 8,
                          0x10, 0x18, k, a);
        }
    }
    for (i = 0; i < 2; i++) {
        if (lv >= D_00398350[i]) {
            func_002D2660(x + D_0036E060[14].x + 0x26 + i * D_0036E060[14].dx, y + D_0036E060[14].y + 2,
                          0x18, 0x10, k, a);
            func_002D2660(x + D_0036E060[15].x + 0x26 + i * D_0036E060[14].dx, y + D_0036E060[15].y + 2,
                          0x18, 0x10, k, a);
        }
    }
    cx = D_0036E060[12].x;
    cy = y + D_0036E060[12].y;
    func_0030C040(slot, 0, x + cx, cy, 0, a, k, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (lv < D_00398338[i]) {
            break;
        }
        cx += D_0036E060[12].dx;
        func_0030C040(slot, 0, x + cx, cy, 0, a, k, 0x14, 0x14);
    }
    cx = D_0036E060[13].x;
    cy2 = y + D_0036E060[13].y;
    func_0030C040(slot, 1, x + cx, cy2, 0, a, k, 0x14, 0x14);
    for (i = 0; i < 3; i++) {
        if (lv < D_00398340[i]) {
            break;
        }
        cx += D_0036E060[13].dx;
        func_0030C040(slot, 1, x + cx, cy2, 0, a, k, 0x14, 0x14);
    }
    cy3 = y + (D_0036E060[13].y + D_0036E060[13].dy);
    for (i = 0; i < 4; i++) {
        if (lv < D_00398348[i]) {
            break;
        }
        func_0030C040(slot, 1, x + D_0036E060[13].x + i * D_0036E060[13].dx, cy3, 0, a, k, 0x14, 0x14);
    }
    cx = D_0036E060[13].x;
    func_0030C040(slot, 3, x + cx, y + D_0036E060[14].y, 0, a, k, 0x14, 0x14);
    func_0030C040(slot, 0, x + cx + 0x16, y + D_0036E060[14].y, 0, a, k, 0x14, 0x14);
    func_0030C040(slot, 3, x + cx, y + D_0036E060[15].y, 0, a, k, 0x14, 0x14);
    func_0030C040(slot, 1, x + cx + 0x16, y + D_0036E060[15].y, 0, a, k, 0x14, 0x14);
    for (i = 0; i < 2; i++) {
        if (lv >= D_00398350[i]) {
            cx += D_0036E060[14].dx;
            func_0030C040(slot, 3, x + cx, y + D_0036E060[14].y, 0, a, k, 0x14, 0x14);
            func_0030C040(slot, 0, x + cx + 0x16, y + D_0036E060[14].y, 0, a, k, 0x14, 0x14);
            func_0030C040(slot, 3, x + cx, y + D_0036E060[15].y, 0, a, k, 0x14, 0x14);
            func_0030C040(slot, 1, x + cx + 0x16, y + D_0036E060[15].y, 0, a, k, 0x14, 0x14);
        }
    }
}

/* a four-vertex quad x, y, w x h at depth z: colour c, alpha a on the top row, b on the
   bottom row. The two x words as locals: written in place (CSE'd by MWCC) the `or` of x and
   y came out with its operands swapped in p[6] / p[10] */
//@ func_00319D40 0x319D40
void func_00319D40(int x, int y, int z, int w, int h, u8 *c, int a, int b)
{
    u64 *p = func_00105730();
    int sy;
    long x0;
    long x1;
    func_001056F0(p);
    sy = T315_SY(y);
    x0 = T315_PX(x);
    x1 = T315_PX(x + w);
    p[4] = SCE_GS_SET_XYZ(x0, T315_PY(sy), 0xFFFE - z);
    p[6] = SCE_GS_SET_XYZ(x1, T315_PY(sy), 0xFFFE - z);
    sy = T315_SY(y + h);
    p[8] = SCE_GS_SET_XYZ(x0, T315_PY(sy), 0xFFFE - z);
    p[10] = SCE_GS_SET_XYZ(x1, T315_PY(sy), 0xFFFE - z);
    p[3] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], (u8)a, 0x3F800000);
    p[5] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], (u8)a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], (u8)b, 0x3F800000);
    p[9] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], (u8)b, 0x3F800000);
    func_001057D0(p, 0);
}

/* row i of rank page t (n = t * 4 in func_0031A050) */
#define T315_RK(i) (D_0036DFE0[n + (i)])
/* one sprite of texture 0x3F61: grey 0x80, texel corners uv0 / uv1, screen corners xa / ya -
   xb / h + ya at depth 0xFFFE */
static inline void t315_spr(u64 *q, u64 uv0, u64 uv1, int xa, int ya, int xb, int h)
{
    q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q[5] = uv0;
    q[7] = uv1;
    q[6] = SCE_GS_SET_XYZ(T315_PX(xa), T315_PY(T315_SY(ya)), 0xFFFE);
    q[8] = SCE_GS_SET_XYZ(T315_PX(xb), T315_PY(T315_SY(h + ya)), 0xFFFE);
}

/* the rank page t's frame (batch 202's attempt, matched in batch 203 once the table was declared
   as (y, h) rows): eight sprites of texture 0x3F61 - row 0 and rows 1-3 of the page over x ..
   x + 0x200, two short plates for rows 2 / 3 - with key k, then func_00319D40's colour band(s)
   at the bottom of the rows (t 0 / 1 row 0, t 2 row 1, t 3 rows 2 and 3) */
//@ func_0031A050 0x31a050
void func_0031A050(int x, int y, int c, int k, int t, int a)
{
    u64 *p[8];
    int i;
    int n = t * 4;

    p[0] = func_00105980(func_00107040(D_004E3078[0], 0x3F61), 0);
    p[0][3] = func_00107040(D_004E3078[0], 0x3F61);
    for (i = 1; i < 8; i++) {
        p[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F61), 0);
        p[i][3] = func_00107040(D_004E3078[0], 0x3F61);
    }
    t315_spr(p[0], SCE_GS_SET_UV(0x1988, 0x8), SCE_GS_SET_UV(0x19F8, 0x5F8), x + 0x200, y + T315_RK(0).y, x, T315_RK(0).h);
    for (i = 1; i < 4; i++) {
        t315_spr(p[i], SCE_GS_SET_UV(0x608, 0x1D48), SCE_GS_SET_UV(0x678, 0x1D78), x + 0x200, y + T315_RK(i).y, x, T315_RK(i).h);
    }
    for (i = 0; i < 2; i++) {
        t315_spr(p[i * 2 + 4], SCE_GS_SET_UV(0x8, 0x1D48), SCE_GS_SET_UV(0x5F8, 0x1D78), x + 0x210, y + T315_RK(i + 2).y + 0x1C, x + 0x1B0, 0x14);
        t315_spr(p[i * 2 + 5], SCE_GS_SET_UV(0x608, 0x1D48), SCE_GS_SET_UV(0x678, 0x1D78), x + 0x1B0, y + T315_RK(i + 2).y + 0x1C, x, 0x14);
    }
    for (i = 0; i < 8; i++) {
        func_00105A20(p[i], k);
    }
    if (t == 0 || t == 1) {
        func_00319D40(x, y + T315_RK(0).y + T315_RK(0).h - 0x28, 0, 0x200, 0x28, &D_003986B0[0].r, 0, 0x33);
    } else if (t == 2) {
        func_00319D40(x, y + T315_RK(1).y + T315_RK(1).h - 0x28, 0, 0x200, 0x28, &D_003986B0[1].r, 0, 0x33);
    } else if (t == 3) {
        func_00319D40(x, y + T315_RK(2).y + T315_RK(2).h - 0x28, 0, 0x200, 0x28, &D_003986B0[2].r, 0, 0x33);
        func_00319D40(x, y + T315_RK(3).y + T315_RK(3).h - 0x28, 0, 0x200, 0x28, &D_003986B0[2].r, 0, 0x33);
    }
}

/* message j of the game's message table; the u32 index keeps the original's `sll` per use
   (an int index is scaled once and m + 1 folds into the %lo) */
static inline void *t315_msg(u32 j)
{
    return (void *)D_00388EC0[j];
}

/* the two message lines of rank page t, entry i. The C0 / C4 pairs are written C0 first: the
   harness also says MATCH for C4 first (both get 16.0f, so a consistent swap of the two
   symbols is invisible to it), but only C0 first puts the original's relocations in place */
//@ func_0031A8D0 0x31A8D0
void func_0031A8D0(int x, int y, int a, int k, int i, int t)
{
    int m = i * 2 + 0x1A8;
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(t315_msg(m), x + 0x22, y + D_0036DFE0[t * 4 + 2].y + 0x1E, 0x1B8, 0x10, k, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(t315_msg(m + 1), x + 0x22, y + D_0036DFE0[t * 4 + 3].y + 0x1E, 0x1B8, 0x10, k, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
}

/* the number a (clamped to 999) as digit sprites (texture 0x3F78, texel corners D_003986C0[digit],
   0x16 apart) and a suffix sprite, the digits by double arithmetic (litodp / pow / dpdiv / dptoul /
   dptoli as the original). Parked at 97.6% in batch 197 (registers only: the digit count in a1,
   the original a2); it matches as it was written once the unit begins at 0x313FD0 (batch 203: the
   18 functions of the front rows above it - see docs/notes/batch203.md) */
//@ func_0031AA60 0x31aa60
void func_0031AA60(int a, int x, int y, int z, u8 alpha, int k)
{
    u8 n;
    int t;
    int i;
    u8 d;
    u64 *g;
    int xx;
    n = 1;
    a = (a < 999) ? a : 999;
    for (t = a / 10; t > 0; t /= 10) {
        n++;
    }
    for (i = n; i > 0; i--) {
        d = a / func_00137068(10.0, i - 1);
        a = a % (int)func_00137068(10.0, i - 1);
        g = func_00105980(func_00107040(D_004E3078[0], 0x3F78), 0);
        g[3] = func_00107040(D_004E3078[0], 0x3F78);
        g[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)alpha, 0x3F800000);
        g[5] = SCE_GS_SET_UV(D_003986C0[d][0] << 4 | 8, D_003986C0[d][1] << 4 | 8);
        g[7] = SCE_GS_SET_UV((D_003986C0[d][0] + 0x17) << 4 | 8, (D_003986C0[d][1] + 0x1F) << 4 | 8);
        g[6] = SCE_GS_SET_XYZ(T315_PX(x + (n - i) * 0x16), T315_PY(T315_SY(y)), 0xFFFE - z);
        g[8] = SCE_GS_SET_XYZ(T315_PX(x + (n - i) * 0x16 + 0x18), T315_PY(T315_SY(y + 0x20)), 0xFFFE - z);
        func_00105A20(g, k);
    }
    g = func_00105980(func_00107040(D_004E3078[0], 0x3F78), 0);
    g[3] = func_00107040(D_004E3078[0], 0x3F78);
    g[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)alpha, 0x3F800000);
    g[5] = SCE_GS_SET_UV(0xC08, 0x16C8);
    g[7] = SCE_GS_SET_UV(0xDF8, 0x18B8);
    xx = x + 0x40 - (3 - n) * 0x16;
    g[6] = SCE_GS_SET_XYZ(T315_PX(xx), T315_PY(T315_SY(y + 7)), 0xFFFE - z);
    g[8] = SCE_GS_SET_XYZ(T315_PX(xx + 0x20), T315_PY(T315_SY(y + 0x27)), 0xFFFE - z);
    func_00105A20(g, k);
}

/* the round title panel: func_0031AA60 with the round number */
//@ func_0031B040 0x31B040
void func_0031B040(int x, int y, int z, u8 a, int k)
{
    func_0031AA60(D_004E2FA8[0] + 1, x, y, z, a, k);
}

/* a level plate (ScenePreBattle.c, tu_002C2160.c, tu_002ED2E0.c): the plate texture
   D_00398890[id / 10] + 0x3F53 stretched over w x h, then its text (func_0031B3D0) scaled to
   w / 112 */
//@ func_0031B090 0x31B090
void func_0031B090(int x, int y, int z, int w, int h, int a, int b, int k, int id, u8 lv)
{
    u64 *p;
    int t;
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
    t = D_00398890[id / 10] + 0x3F53;
    p = func_00105980(func_00107040(D_004E3078[0], t), 0);
    p[3] = func_00107040(D_004E3078[0], t);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, b & 0xFF, 0x3F800000);
    p[5] = SCE_GS_SET_UV(0x1008, 0xC08);
    p[7] = SCE_GS_SET_UV(0x16F8, 0xD38);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(T315_SY(h + y)), 0xFFFE - z);
    p[4] = SCE_GS_SET_RGBAQ((u8)a, (u8)a, (u8)a, (u8)b, 0x3F800000);
    func_00105A20(p, k);
    func_0031B3D0(x + 0xC, y + 1, z, a, b, k + 1, id, lv, 1, w / 112.0f);
}

INCLUDE_ASM("asm/nonmatchings/tu_00310490", func_0031B3D0);

/* the special item plate: sprite 0x14 of the pack texture 0x3F67 (u 0x100..0x170, v 0xC0..0xD4)
   at x, y, size w x h, grey a, alpha b; then its text (func_0031D430) scaled to w / 112 */
//@ func_0031D170 0x31D170
void func_0031D170(int x, int y, int z, int w, int h, int a, int b, int k, u8 n, u8 lv)
{
    u64 *p;
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
    p = func_00105980(0x14, 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F67);
    p[4] = SCE_GS_SET_RGBAQ((u8)a, (u8)a, (u8)a, (u8)b, 0x3F800000);
    p[5] = SCE_GS_SET_UV(0x1008, 0xC08);
    p[7] = SCE_GS_SET_UV(0x1708, 0xD48);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(x + w), T315_PY(T315_SY(y + h)), 0xFFFE - z);
    func_00105A20(p, k);
    func_0031D430(x + 0x14, y + 1, z, a, b, k + 1, n, lv, w / 112.0f);
}

/* the text of special plate n: sprite of the pack texture 0x3F64, texel corner D_00398820[n],
   0x47 x 0xF texels, drawn 72 x 16 scaled by s; grey a, alpha b */
//@ func_0031D430 0x31D430
static void func_0031D430(int x, int y, int z, int a, int b, int k, u8 n, u8 lv, f32 s)
{
    u64 *p;
    int u;
    int v;
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F64), 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F64);
    v = D_00398820[n][1];
    u = D_00398820[n][0];
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, b & 0xFF, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((u + 0x47) << 4 | 8, (v + 0xF) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX((int)(72.0f * s) + x), T315_PY(T315_SY((int)(16.0f * s) + y)),
                          0xFFFE - z);
    p[4] = SCE_GS_SET_RGBAQ((u8)a, (u8)a, (u8)a, (u8)b, 0x3F800000);
    func_00105A20(p, k);
}

/* sprite 0x17 of the pack texture 0x3F6A (u 0x70..0xE0, v 0xD8..0xEC) at x, y, size w x h,
   grey c, alpha a */
//@ func_0031D750 0x31D750
static void func_0031D750(int x, int y, int z, int w, int h, int c, int a, int k)
{
    u64 *p;
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
    p = func_00105980(0x17, 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F6A);
    p[4] = SCE_GS_SET_RGBAQ((u8)c, (u8)c, (u8)c, (u8)a, 0x3F800000);
    p[5] = SCE_GS_SET_UV(0x708, 0xD88);
    p[7] = SCE_GS_SET_UV(0xE08, 0xEC8);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(x + w), T315_PY(T315_SY(y + h)), 0xFFFE - z);
    func_00105A20(p, k);
}
