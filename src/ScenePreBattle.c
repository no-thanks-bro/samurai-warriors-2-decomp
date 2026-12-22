/* ScenePreBattle.c -- 0x2CDB80-0x2DB8E0 (51 functions, 0xDD60 bytes).
   Written harness-only in staging (batches 61, 62), promoted into the build in batch 63: the
   pre-battle briefing scene's drawing (interpolated panels through Bullet.c's func_001B4EF0, the
   font.c text state D_0047C0A4.., GS sprites) and its file loading (func_002CF960). Notes:
   docs/notes/batch61.md, docs/notes/batch62.md, docs/notes/batch63.md, docs/notes/batch67.md.

   Status: all 51 functions MATCH.
   In batch 81 every C function was global except func_002D2CF0
   (static, batch 81: its callers are all in this unit, and 0x2D7320 / 0x2D78C0 keep an argument
   register across the call); outside callers: StatePreBattle (asm) for most
   (func_002CF960, func_002D13E0 among them), tu_002BBF00 (func_002CEE80 / 0x2CFE10 / 0x2D17C0 /
   0x2D6F20 / 0x2DA280 / 0x2DA820, and the C func_002C0490 -> func_002DA990), tu_0023C8C0 (0x2CF860,
   0x2DB870), tu_002C2160 / tu_00315390 (0x2D2660 / 2890 / 2AC0), StateShop / tu_002F9D10
   (0x2DA280). No pragmas.

   Data from C (batch 81): .rodata 0x38EB40-0x38EBA0 = jtbl_0038EB40 (func_002D2CF0's switch).
   Data used through externs (everything else):
     .bss  0x5C50F0-0x5C5430  D_005C50F0, the unit's work block (PbWork, 0x340)
     .rodata 0x38E990..0x38EC20 (this unit's): D_0038E990 / 997 / 99E (u8 tables),
             "ScenePreBattle.c" D_0038E9B0, "%d" D_0038EC10, "%s" D_0038EC18 - kept extern
             (the strings are shared with asm functions of the unit); the int tables
             D_0038E9D0 / D_0038EB00 of func_002D2CF0, D_0038EBA0 / D_0038EBC0 of 0x2D7320
     .rodata of other units: D_003983F0 (icon table), D_0037F7F0 / D_003819D0 / D_00397810
             (string tables), D_00381AA0.. (string pointers), D_00378680
     .sdata D_0039C1A8 (int[2] template), D_0039C1B0 (u8[3] template)
     .data  D_0036D100.. (tables / templates of this unit's .data row) */

#include "common.h"
#include "macros.h"
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "types.h"
#include "tu_0030B0B0.h"  /* batch 257 */
#include "vu0.h"
#include "linkdata.h"     /* func_00102E90 */
#include "cmnparts.h"     /* CpBuf / CpObj, func_001AEA40 / 0x1AF930 / 0x1B0250 / 0x1B1890 / 0x1B2AA0 */
#include "sc_ubase.h"     /* UBaseRec, D_004C7850 */
#include "font.h"         /* func_001475B0 / 0x146630 / 0x146F10, D_0047C0A4 .. D_0047C0C4 */
#include "BriefingCmnParts.h" /* func_0031DD70 */
#include "ScenePreBattle.h"
#include "tu_00204B00.h"   /* func_00205BD0 / 0x205D80 / 0x205DC0 (batch 167) */
#include "tu_0030BFF0.h"   /* func_0030C160 / 0x30C190, func_0031B090 (batch 219) */
#include "tu_001A1EB0.h"   /* func_001A5660 .. 0x1A5900 (batch 241) */

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0 (= SceneTitle.c StLerp, cmnparts.c CpLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} PbLerp;

/* .bss 0x5C50F0 (0x340): the unit's work block */
typedef struct {
    PbLerp lerp[14];        /* 0x000 D_005C50F0 */
    PbLerp list[11];        /* 0x118 one per list entry (func_002DA3F0 / func_002DA5F0 walk it:
                               the IV is the block base, +0x118 at each use) */
    PbLerp lerp2[14];       /* 0x1F4 .. 0x5C53FC */
    u8 f30C[0x18];          /* 0x30C D_005C53FC blink object (func_0030C1B0) */
    volatile u32 cnt;       /* 0x324 D_005C5414 frame counter (the original re-reads it for
                               the increment: volatile) */
    int f328;               /* 0x328 D_005C5418 */
    u8 pad32C;
    u8 f32D;                /* 0x32D D_005C541D */
    u8 pad32E[2];
    int done;               /* 0x330 D_005C5420 all interpolators finished (tu_002BBF00.c:
                               extern int D_005C5420[4]) */
    int f334;               /* 0x334 D_005C5424 */
    u8 pad338[8];
} PbWork;
extern PbWork D_005C50F0;
#define W D_005C50F0
/* interpolator k of the block (0..38, a constant) */
#define PL(k) ((k) < 14 ? &W.lerp[k] : (k) < 25 ? &W.list[(k) - 14] : &W.lerp2[(k) - 25])

/* one of the 8 records of a character's list at GameChara + 0x2C (0x13 bytes, copied by value:
   MWCC's byte loop; id > 0x7E ends the list) */
typedef struct {
    u8 id;          /* 0x00 */
    u8 f1[0x12];
} PbItem;

/* types.h GameChara (0xEC) seen by this unit */
typedef struct {
    u8 pad0[0x24];
    int f24;            /* 0x24 a second value (func_002D6170 prints it) */
    u8 f28;             /* 0x28 level */
    u8 pad29[3];
    PbItem f2C[8];      /* 0x2C (types.h: u8 f2C) */
    u8 fC4;             /* 0xC4 the selected record */
    u8 fC5[0xEC - 0xC5];    /* 0xC5 a byte per id (bit 7 a flag; func_002D9010) */
} PbChara;

/* the game state block seen by this unit (types.h GameState stops at 0x43D0) */
/* each player's own item: f0 (< 0x36 = set; an index into StateShop's D_00378680 + 0x1885 rows of
   12 bytes), f4 */
typedef struct {
    int f0;
    int f4;
} PbMine;

typedef struct {
    PbChara chara[0x24];        /* 0x0000 */
    u8 pad2130[0x2E0A - 0x2130];
    u8 l2E0A[8];                /* 0x2E0A item list (StateShop.c ShopGs.l2E0A) */
    u8 pad2E12[0x4340 - 0x2E12];
    GsPlayer pl[2];             /* 0x4340 */
    PbMine f43D0[2];            /* 0x43D0 */
    u8 pad43E0[0x44D8 - 0x43E0];
    int f44D8[3];               /* 0x44D8 a value per unit kind, D_004E2F84 of them set (func_002D0070;
                                   sc_ctrl.c func_00182B70 sums them) */
    u8 pad44E4[0x4508 - 0x44E4];
    u8 f4508[3];                /* 0x4508 per unit kind (PbUnit.f79): set = left out (func_002CEF70) */
} PbGs;
#define PGS ((PbGs *)&D_004DEAB0)

/* a byte list with its count (func_002CF860 fills it) */
typedef struct PbList {
    u8 id[8];       /* 0x0 */
    u8 n;           /* 0x8 */
} PbList;

/* three ids, their count and one selection per player (func_002DA3F0) */
typedef struct PbSel {
    u8 id[3];       /* 0x0 */
    u8 n;           /* 0x3 */
    u8 sel[2];      /* 0x4 */
} PbSel;

/* stage info record (types.h Info64) seen by func_002CF860 / func_002CF960 */
typedef struct {
    u8 pad0[4];
    u8 f4;          /* 0x04 image of the stage in LINKDATA file 0x31 */
    u8 pad5[0x3A - 5];
    u8 f3A[8];      /* 0x3A */
    u8 pad42[0x64 - 0x42];
} PbInfo;

/* the loaded files of the scene (func_002CFD40 frees them) */
typedef struct PbFiles {
    void *f0[2];        /* 0x00 */
    void *f8[2];        /* 0x08 */
    void *f10[2];       /* 0x10 */
    void *f18[2][4];    /* 0x18 */
    void *f38[8];       /* 0x38 */
    void *f58;          /* 0x58 */
} PbFiles;

/* unit (types.h Unit88) seen by this file: info, byte 0x79, flags */
typedef struct {
    u16 f0;         /* 0x0 */
    u16 f2;         /* 0x2 */
    u8 pad4[2];
    u8 f06;         /* 0x6 */
    u8 pad07[0x10 - 7];
    s16 f10;        /* 0x10 (func_002D9010) */
    u8 pad12[0x1D - 0x12];
    u8 f1D;         /* 0x1D */
    u8 pad1E[0x22 - 0x1E];
    u8 f22[3];      /* 0x22 three ids (< 0x28 = set) */
    u8 f25[3];      /* 0x25 their levels */
    u8 pad28[0x2C - 0x28];
} PbUInfo;          /* = sc_ubase.h UBaseRec (0x2C; info - D_004C7850[0] = the record index) */
typedef struct {
    u8 pad0[4];
    u8 *f4;         /* 0x04 a 32-byte record from D_004C7950[0] on (func_002CEF70 sorts by it) */
    PbUInfo *info;  /* 0x08 */
    u8 padC[4];
    u32 f10;        /* 0x10 index into D_004E5BE0.grp (func_002D3850) */
    int f14;        /* 0x14 index into D_004E5BE0.e (func_002D3850, units f450 / f454) */
    u8 pad18[0x20 - 0x18];
    f32 f20;        /* 0x20 direction (func_002D3850: the marker's rotation) */
    u8 pad24[0x46 - 0x24];
    u8 f46;         /* 0x46 grid cell x (func_002D2CF0, batch 81) */
    u8 f47;         /* 0x47 grid cell y */
    u8 pad48[0x79 - 0x48];
    u8 f79;         /* 0x79 */
    u8 pad7A[6];
    u32 flags;      /* 0x80 */
    u32 f84;        /* 0x84 a second flag word (0x8000: no marker; func_002D78C0, batch 81) */
} PbUnit;

/* a team record (func_002DA990's sixth argument; func_002D0970 reads 0x460 / 0x461) */
typedef struct PbTeam {
    int f0[3];              /* 0x000 units of each kind in f180 / f18 (func_002CEF70 fills it) */
    int fC[3];              /* 0x00C units of each kind in f2E8 */
    int f18[3][30];         /* 0x018 a value per f180 entry */
    PbUnit *f180[3][30];    /* 0x180 units of flag 0x800, sorted by their f4 record */
    PbUnit *f2E8[3][30];    /* 0x2E8 units of flag 0x400000 */
    PbUnit *f450;           /* 0x450 the unit of flag 0x10 */
    PbUnit *f454;           /* 0x454 the unit of flag 0x20 */
    u8 pad458[8];
    u8 f460;                /* 0x460 kinds in f461 */
    u8 f461[3];             /* 0x461 the kinds with units (and f4508 clear) */
} PbTeam;

/* the two sides' unit lists (func_002CF4C0 fills them; func_002DA820 passes the record on,
   func_002D7320 / 0x2D78C0 draw the lists, func_002D6CB0 the two messages). The 0x180 bytes in
   front are not used by the C functions (PbTeam's f18 rows may be the same record) */
typedef struct PbSide {
    u8 pad0[0x180];
    PbUnit *f180[6];    /* 0x180 units of kind 0 (f79 == 0), n1B8 of them */
    PbUnit *f198[6];    /* 0x198 units of kind 1 and 2, n1B9 of them */
    void *f1B0;         /* 0x1B0 message of group 0 (D_004C91F0[0].msg) */
    void *f1B4;         /* 0x1B4 message of group 1 */
    u8 n1B8;            /* 0x1B8 */
    u8 n1B9;            /* 0x1B9 */
} PbSide;

/* an entry of D_004E5BE0.grp (types.h Rec6C, 0x6C) as func_002CEF70 reads it */
typedef struct {
    PbUnit *u;      /* 0x00 */
    u8 pad4[0x4C - 4];
    int f4C;        /* 0x4C */
    u8 pad50[0x68 - 0x50];
    u32 f68;        /* 0x68 bit 3: no marker (func_002D3850) */
} PbGrpU;

/* .bss 0x4C91F0 (owner asm, tu_0018BC80 reads it): two unit groups of 0x9C */
typedef struct {
    u8 pad0[0x18];
    u8 n;           /* 0x18 entries (func_0018BC80 checks i < n) */
    u8 pad19[3];
    u8 msg[0x80];   /* 0x1C */
} PbGrp;
extern PbGrp D_004C91F0[2];

/* 12-byte position records (.data D_0036D1B0 / D_0036D1F0, stack copies of D_0036D5B0 / 5F0) */
typedef struct {
    int f0;
    int f4;
    int f8;
} PbPos;
typedef struct { PbPos p[3]; } PbPos3;
typedef struct { int v[4]; } PbI4;
typedef struct { int v[2]; } PbI2;
typedef struct { PbI2 p[3]; } PbI2x3;    /* .data D_0036D590 (func_002D9010) */
/* a background tile (.data D_0036D230[12], func_002D1A40) */
typedef struct {
    int x, y, w, h;     /* 0x00 */
    int u, v, uw, vh;   /* 0x10 texels (v + 0x48) */
    int flip;           /* 0x20 */
    int f24;
} PbTile;
typedef struct { int v[5]; } PbI5;
typedef struct { int v[7]; } PbI7;
/* a 4 x 4 matrix of the unit markers (func_002D48F0: .data template D_0036D450, row 3 = the
   position) */
typedef struct { QVec v[4]; } PbMat;
/* the template's own type (batch 108): array m -> lq/sq; row r0 at offset 0 -> sq; rows r1-r3
   (4-aligned arrays at 16 / 32 / 48) -> word copies with fresh loads; scalar view v -> element
   copies */
typedef struct { f32 v[4]; } PbRow;                 /* a matrix row as a 4-aligned array */
typedef struct { f32 x, y, z, w; } PbV4u;           /* a matrix row as scalars */
typedef union {
    f32 m[4][4];
    struct { PbRow r0, r1, r2, r3; } r;
    struct { PbV4u x, y, z, w; } v;
} PbMU;                                             /* no aligned attribute needed */
/* batch 108's shape B (func_002D3850): a 4-aligned vector union and the matrix of its rows (r0:
   sq + 2 element copies; r1-r3: word copy + 2; e: the third element copy) */
typedef union { f32 v[4]; PbV4u a; PbV4u b; } PbVec;
typedef union {
    f32 m[4][4];
    struct { PbVec r0, r1, r2, r3; } r;
    struct { PbV4u x, y, z, w; } e;
} PbMB;
/* the flag objects of the two sides (D_004FC4AC / B0 = D_004E5BE0 + 0x168CC / 0x168D0; owner
   tu_001D5740, asm): f14 = the flag's model */
typedef struct {
    u8 pad0[0x40];
    PbV4u pos;      /* 0x40 position */
    u8 pad50[4];
    f32 f54;        /* 0x54 direction */
} PbFlMdl;
typedef struct {
    u8 pad0[0x14];
    PbFlMdl *f14;   /* 0x14 */
} PbFlag;

/* a gradient bar (.data D_0036D180 / 190 / 1A0; the tag is in ScenePreBattle.h) */
typedef struct PbBar {
    int x;          /* 0x0 */
    int w;          /* 0x4 */
    u8 c[5];        /* 0x8 r, g, b, top alpha, bottom alpha */
} PbBar;

/* stage table record at D_00378680 + 0x1E60 (34 bytes; StateShop.c ShopTblSt / ShopSt) */
typedef struct {
    u8 f0[4];
    u8 f4;          /* 0x4 */
    u8 pad5[0x22 - 5];
} PbSt;
typedef struct {
    u8 pad0[0x1E60];
    PbSt st[1];     /* 0x1E60 */
} PbTblSt;

/* ---- data ---- */

/* types.h (batch 63): D_004E2FAC (int []), D_004E2FB0, D_004E2FC4, D_004E2FC3[16] (sized: the store
   in func_002CF860's loop must kill it - an incomplete array is hoisted out of the loop), D_00378680,
   and the GS / texture helpers func_00105730 (u64 *), func_00105890 (void *), func_00105AE0,
   func_00104FF0, func_00104B00, func_00104E20, func_00107000, func_001914B0 (void *, void *),
   func_0030F810. font.h: the font.c draw state and text functions. cmnparts.h: func_001AF1F0. */

extern char *const D_00381AA0;  /* .rodata string pointers (another unit's) */
extern char *const D_00381AA4;
extern char *const D_00381AA8;
extern char *const D_00381AAC;
extern char *D_003819D0[];      /* .rodata string pointer table */
/* D_00397810: types.h (batch 71) */
extern char D_0038E9B0[];       /* "ScenePreBattle.c" (this unit's .rodata; func_002CF960 and asm
                                   users) */
extern char D_0038EC10[];       /* "%d" (this unit's .rodata, also used by asm functions) */
extern char D_0038EC18[];       /* "%s" */
extern u8 D_0038E990[];         /* .rodata u8[7] tables (only func_002DAAA0) */
extern u8 D_0038E997[];
extern u8 D_0038E99E[];
extern u8 D_0039C1B0[3];        /* .sdata colour template (func_002D7150) */
extern int D_0039C1A8[2];       /* .sdata template (func_002D6CB0) */
extern int D_0036D100[][4][2];  /* .data positions, 4 per kind */
/* D_0036D180 / 190 / 1A0 (PbBar): ScenePreBattle.h (batch 121) */
extern PbPos D_0036D1B0[];      /* .data */
extern PbPos D_0036D1F0[];
extern PbPos D_003983F0[];      /* .rodata icon table {u, v, texture} (another unit's; 6 users) */
extern int D_0036D540[];        /* .data template (func_002D6CB0) */
extern PbMB D_0036D410;         /* .data matrix template (func_002D3850) */
extern PbMU D_0036D450;         /* .data matrix template (func_002D48F0) */
extern PbFlag *D_004FC4AC[];    /* .bss: the flag objects (func_002D3850) */
extern PbFlag *D_004FC4B0[];
extern int D_0036D5B0[];        /* .data template (func_002DAD00) */
extern int D_0036D5F0[];        /* .data template (func_002DB390) */
extern int D_0036D5D8[];        /* .data template (func_002DAF80) */
extern PbTile D_0036D230[12];   /* .data background tiles (func_002D1A40) */
extern int D_0036D490[];        /* .data templates of func_002D6170 (7, 5, 5, 7, 5 words) */
extern int D_0036D4B0[];
extern int D_0036D4D0[];
extern int D_0036D4F0[];
extern int D_0036D510[];
extern char *D_0037F7F0[];      /* .rodata record names (another unit's) */
/* D_0037FAE0: types.h (batch 71) */
extern int D_0036D528[];        /* .data template (func_002D6610) */
extern int D_0036D580[];        /* .data templates of func_002D9010 (3 words, 3 pairs) */
extern int D_0036D590[];
extern u8 *D_004C7950[4];       /* .bss, tu_001BF8E0 (asm): base of the 32-byte records of
                                   PbUnit.f4; sized: reloaded in func_002CEF70's loop */

/* ---- functions of other units ---- */

int func_001B4EF0(PbLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
void func_0018BC80(PbGrp *g, u32 i, int *idx, void *pos);  /* tu_0018BC80.c (its T18Grp view): unit i of group g */
/* func_001ADFA0: types.h (batch 77) */
/* func_00310390, func_00318B50, func_0031A050, func_0031A8D0: types.h (batch 121) */
/* func_0031DC50: types.h (batch 71; u8 alpha since batch 77) */
/* func_0030C160 / func_0030C190 (TbfBlink *), func_0031B090: tu_0030BFF0.h (batch 219) */
/* func_0030B610: types.h (batch 71) */
/* func_00310BC0: types.h (batch 83) */
int func_00311B60(int ch, int i);
int func_00310510(u8 ch, u8 i);
void func_00314A80(int x, int y, int a, int k, int b, f32 v);
void func_00315AF0(int x, int y, int z, int w, int h, u8 a, int f, u8 side, int ch, int d);
void func_00316210(int x, int y, int z, int w, int h, u8 a, int f, u8 side, int ch, int d);
void func_00315430(int x, int y, int w, int h, u8 a, int f, int ch, u8 side, int d);
void func_00317150(int x, int y, int r0, int r1, int z, int w, int h, int a, int f, int id,
                   int b0, int b1);
void func_00317440(int x, int y, int r0, int r1, int z, int id, int b);
void func_00317C40(int x, int y, int z, int r0, int r1, int f, int w, int h, u8 a, int g,
                   int id, int b0, int b1);
void func_00317F30(int x, int y, int z, int r0, int r1, int f, u8 id, int b);
void func_00318DB0(int x, int y, int z, u8 a, u8 lv);
void func_00319220(int x, int y, int z, u8 a, u8 lv);
void func_00319710(int x, int y, int z, u8 a, u8 lv);
void func_003165C0(CpBuf *pk, void **tb, int x, int y, int w, int h, int k, PbItem *it,
                   int b0, int b1);
void func_00316A80(CpBuf *pk, void **tb, int x, int y, int k, PbItem *it, int b);
void func_00313070(void *tim, int x, int y, int z, int w, int h, int k, u8 a);
void func_0031B040(int a, int y, int b, u8 c, int d);
/* a point of the stage map (x, z; copied with ld / sd) */
typedef struct {
    f32 x, y;
} __attribute__((aligned(8))) PbPt;
static int func_002D2CF0(PbUnit *u, PbPt *t);   /* static: all callers are in this unit (batch 81) */
/* func_0019D260: types.h (batch 71) */
/* func_0030B420, func_0030C1B0, func_0030C330, func_0030CD00: types.h (batch 171) */
/* func_001A5660 / 0x1A5740 / 0x1A5820 / 0x1A5900: tu_001A1EB0.h (batch 241) */
/* func_003238C0: types.h (batch 71) */
/* func_0019D340 / 0x19D310: types.h (batch 171) */
void func_00315300(int b, int x, int y, int w, int h, int k, u8 id);  /* tu_0030BFF0.c */
/* func_001ADF40: types.h (batch 215) */

/* ---- this unit, defined later or still asm ---- */

/* func_002D0070, func_002D0970: ScenePreBattle.h (batch 129) */
/* func_002D1A40: ScenePreBattle.h (batch 121) */
void func_002D4CE0(CpBuf *b, PbPos *t, u8 n, u8 *sel, int k);
void func_002D5160(CpBuf *b, PbPos *t, u8 n, u8 sel, int k);
static void func_002D5580(int x, int y, int w, QVec *v, int k, int a, int b, int c);
static void func_002D6170(CpBuf *pk, void *a, void *b, void *c, int r0, int r1, int z, int ch);
static void func_002D6610(CpBuf *pk, void **a, void **b, int p2, int r0, int r1, int z, int p, int p5);
static void func_002D7320(int x, int y, int z, int w, u8 a, int f, PbSide *s, int p2, int d);
static void func_002D78C0(int x, int y, int z, int w, u8 a, int f, PbSide *s, int p2, int d);
static void func_002D7E80(int a, int b, int c, int d, int e, int k, PbTeam *t, u8 p1, u8 p2, u8 p3,
                   int g);
static void func_002D9010(int p, int b, PbUnit *u, int v, int x, int y, int z);
static void func_002D9660(int p, PbUnit *u, int unused, int x, int y, int k);
static void func_002DAF80(CpBuf *pk, void **a, void **b, int x, int y, int k, int p);
static void func_002DB610(int x, int y, int z, int w, int h, int k, u8 alpha, int skip);

/* ---- helpers ---- */

/* abs.s into another register (StgTexture.c / ModelSugo6.c fabsf_ee) */
static inline f32 fabsf_ee(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* the entry table of a cmnparts pack as a cast: b->e (CP_IMG) is folded into each load, the
   original computes b + 0x10 once and keeps it (hoisted out of loops, shared by several images) */
#define PB_ENT(b) ((CpEnt *)((u8 *)(b) + 0x10))

/* image i of pack b through its entry table e; the u32 index keeps `i + C` as an add before
   the scaling (an int index, inline or local, folds C * 8 into the load offset) */
static inline void *pb_img(CpBuf *b, CpEnt *e, u32 i)
{
    return (u8 *)b + b->size * e[i].idx;
}

/* GS screen coordinates (SceneTitle.c ST_SY / ST_X / ST_Y) */
/* the lower clamp of func_002D9010's bar (MIN(PB_MAX1(k), 8) evaluates it twice, as the original) */
#define PB_MAX1(a) ((a) < 1 ? 1 : (a))

#define PB_SY(y) ((y) * 640 / 480 * 448 / 512)
#define PB_X(v) ((v) * 16 + 0x7000)
#define PB_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)

/* font.c state: colour words and cell size */
#define PB_COL(c)                                                                       \
    D_0047C0A4[0] = c;                                                                  \
    D_0047C0A8[0] = c;                                                                  \
    D_0047C0AC[0] = c;                                                                  \
    D_0047C0B0[0] = c;
#define PB_CELL(w, h)                                                                   \
    D_0047C0C0[0] = w;                                                                  \
    D_0047C0C4[0] = h;

/* ======================================================================= functions ==== */

//@ func_002CDB80 0x2cdb80
static u8 func_002CDB80(int p)
{
    u8 i;
    int c = PGS->f43D0[p].f0;
    for (i = 0; i < 8; i++) {
        u8 v = PGS->l2E0A[i];
        if (v == c) {
            return i;
        }
        if (v >= 0x36) {
            break;
        }
    }
    return 8;
}

/* the interpolator commands of func_002CDBF0 (SceneStageSel.c ss_put / ss_at / ss_to):
   put = start and target the same, at = start, to = target and length */
static inline void pb_put(PbLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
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

static inline void pb_at(PbLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void pb_to(PbLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* the panels of phase k slide in: start and target of its interpolators, the blink object.
   The tgt / len values equal to a case label are the compare chain's registers (lerp[7]
   tgt x 0x10, lerp[0] tgt y 0xE / 8, lerp2[5] tgt x 0x16); the list rows' y is written
   i * 0x18 + 0x50 (a y += 0x18 counter colours the loop's registers the other way) */
//@ func_002CDBF0 0x2cdbf0
void func_002CDBF0(int k)
{
    int i;

    W.f32D = 0x80;
    W.f334 = 0;
    switch (k) {
    case 1:
        pb_at(&W.lerp[1], 0x118, -0x18, 0x88, 0x18, 0x80);
        pb_to(&W.lerp[1], 0x118, 0x1A, 0x88, 0x18, 0x80, 0xA);
        break;
    case 3:
        pb_at(&W.lerp[7], -0x88, 0x2B, 0x88, 0x18, 0x80);
        pb_to(&W.lerp[7], 0x10, 0x2B, 0x88, 0x18, 0x80, 0xA);
        break;
    case 0:
        if (D_004E2DC0[0] == 2) {
            pb_at(&W.lerp[0], 0, -0x20, 0, 0, 0x80);
            pb_to(&W.lerp[0], 0, 0xE, 0, 0, 0x80, 0xA);
        } else {
            pb_at(&W.lerp[0], 0x10, -0x28, 0xD8, 0x28, 0x80);
            pb_to(&W.lerp[0], 0x10, 8, 0xD8, 0x28, 0x80, 0xA);
            pb_at(&W.lerp[4], 0x258, 0x34, 0, 0, 0x80);
            pb_to(&W.lerp[4], 0x100, 0x34, 0, 0, 0x80, 0xA);
            pb_at(&W.lerp[6], 0x200, 0x46, 0, 0, 0x80);
            pb_to(&W.lerp[6], 0xBC, 0x46, 0, 0, 0x80, 0xA);
        }
        pb_at(&W.lerp[5], 0x200, 0x144, 0, 0, 0x80);
        pb_to(&W.lerp[5], 0xFC, 0x144, 0, 0, 0x80, 0xA);
        pb_at(&W.lerp[3], 0x200, 0x4E, 0xA0, 0, 0x80);
        pb_to(&W.lerp[3], 0x14A, 0x4E, 0xA0, 0, 0x80, 0xA);
        pb_at(&W.lerp2[3], 0x200, 0x8C, 0x100, 0xA4, 0x80);
        pb_to(&W.lerp2[3], 0xF8, 0x8C, 0x100, 0xA4, 0x80, 0xA);
        pb_at(&W.lerp2[2], 0x200, 0x53, 0x100, 0xA4, 0x80);
        pb_to(&W.lerp2[2], 0xF8, 0x53, 0x100, 0xA4, 0x80, 0xA);
        func_001B2660();
        func_0030C190((TbfBlink *)W.f30C, 1.0f, 0x40, 0x40, 0, 1);
        W.cnt = 0;
        break;
    case 4:
        if (D_004E2DC0[0] != 2) {
            pb_at(&W.lerp[4], 0x258, 0x34, 0, 0, 0x80);
            pb_to(&W.lerp[4], 0x100, 0x34, 0, 0, 0x80, 0xA);
            pb_at(&W.lerp[6], 0x200, 0x46, 0, 0, 0x80);
            pb_to(&W.lerp[6], 0xBC, 0x46, 0, 0, 0x80, 0xA);
        }
        pb_at(&W.lerp[5], 0x200, 0x144, 0, 0, 0x80);
        pb_to(&W.lerp[5], 0xFC, 0x144, 0, 0, 0x80, 0xA);
        pb_at(&W.lerp[3], 0x200, 0x4E, 0xA0, 0, 0x80);
        pb_to(&W.lerp[3], 0x14A, 0x4E, 0xA0, 0, 0x80, 0xA);
        pb_at(&W.lerp2[3], 0x200, 0x8C, 0x100, 0xA4, 0x80);
        pb_to(&W.lerp2[3], 0xF8, 0x8C, 0x100, 0xA4, 0x80, 0xA);
        pb_at(&W.lerp2[2], 0x200, 0x53, 0x100, 0xA4, 0x80);
        pb_to(&W.lerp2[2], 0xF8, 0x53, 0x100, 0xA4, 0x80, 0xA);
        func_0030C190((TbfBlink *)W.f30C, 1.0f, 0x40, 0x40, 0, 1);
        W.cnt = 0;
        break;
    case 6:
        pb_at(&W.lerp[11], 0x200, 0x32, 0x158, 0x9A, 0x80);
        pb_to(&W.lerp[11], 0xA0, 0x32, 0x158, 0x9A, 0x80, 0xA);
        pb_at(&W.lerp[12], 0x302, 0xCE, 0x116, 0x8A, 0x80);
        pb_to(&W.lerp[12], 0xE2, 0xCE, 0x116, 0x8A, 0x80, 0xA);
        pb_at(&W.lerp2[3], 0x200, 0x53, -1, -1, 0x80);
        pb_to(&W.lerp2[3], 0x110, 0x53, -1, -1, 0x80, 0xA);
        func_0030C190((TbfBlink *)W.f30C, 1.0f, 0x40, 0x40, 0, 1);
        W.cnt = 0;
        break;
    case 0xA:
        pb_at(&W.lerp2[10], 0x144, 0x64, 0, 0, 0x80);
        pb_to(&W.lerp2[10], 0x8C, 0x4E, 0x170, 0x2C, 0x80, 0xA);
        break;
    case 8:
        pb_at(&W.lerp2[10], 0x144, 0x64, 0, 0, 0x80);
        pb_to(&W.lerp2[10], 0x8C, 0x4E, 0x170, 0x2C, 0x80, 0xA);
        pb_at(&W.lerp2[8], 0x100, 0xEB, 0, 0, 0x80);
        pb_to(&W.lerp2[8], 4, 0x7C, 0x1F8, 0xDE, 0x80, 0xA);
        pb_at(&W.lerp2[9], 0x7E, 0x65, 0, 0, 0x80);
        pb_to(&W.lerp2[9], 4, 0x4E, 0x90, 0x2E, 0x80, 0xA);
        pb_at(&W.lerp2[7], -0x1FC, 0x4E, 0x1F8, 0x10C, 0x80);
        pb_to(&W.lerp2[7], 4, 0x4E, 0x1F8, 0x10C, 0x80, 0xA);
        func_0030C190((TbfBlink *)W.f30C, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 0xC:
        for (i = 0; i < 8; i++) {
            pb_put(&W.list[i], -0xF0, i * 0x18 + 0x50, 0xF0, 0x18, 0x80);
            pb_to(&W.list[i], 8, i * 0x18 + 0x50, 0xF0, 0x18, 0x80, 0xA);
        }
        pb_at(&W.list[10], 0x2F4, 0x4E, 0xEC, 0xD6, 0x80);
        pb_to(&W.list[10], 0x10C, 0x4E, 0xEC, 0xD6, 0x80, 0xA);
        func_0030C190((TbfBlink *)W.f30C, 1.0f, 0x40, 0x40, 0, 1);
        W.cnt = 0;
        break;
    case 2:
        pb_at(&W.lerp[13], 0x100, 0xC0, 0, 0, 0x80);
        pb_to(&W.lerp[13], 0xB8, 0x3E, 0x90, 0x104, 0x80, 0xA);
        break;
    case 0xE:
        for (i = 0; i < 8; i++) {
            pb_put(&W.list[i], -0xE0, i * 0x18 + 0x50, 0xE0, 0x18, 0x80);
            pb_to(&W.list[i], 8, i * 0x18 + 0x50, 0xE0, 0x18, 0x80, 0xA);
        }
        pb_at(&W.lerp2[0], 0x2FC, 0x4E, 0xE2, 0x10C, 0x80);
        pb_to(&W.lerp2[0], 0x116, 0x4E, 0xE2, 0x10C, 0x80, 0xA);
        func_0030C190((TbfBlink *)W.f30C, 1.0f, 0x40, 0x40, 0, 1);
        W.cnt = 0;
        break;
    case 0x10:
        for (i = 0; i < 3; i++) {
            pb_put(&W.list[i], -0xF0, i * 0x18 + 0x50, 0xF8, 0x18, 0x80);
            pb_to(&W.list[i], 8, i * 0x18 + 0x50, 0xF8, 0x18, 0x80, 0xA);
        }
        pb_at(&W.lerp2[1], 0x2E0, 0x4E, 0xD8, 0xBC, 0x80);
        pb_to(&W.lerp2[1], 0x10C, 0x4E, 0xD8, 0xBC, 0x80, 0xA);
        func_0030C190((TbfBlink *)W.f30C, 1.0f, 0x40, 0x40, 0, 1);
        W.cnt = 0;
        break;
    case 0x12:
        pb_at(&W.lerp2[4], 0x100, 0x128, 0, 0, 0x80);
        pb_to(&W.lerp2[4], 0x20, 0xF8, 0x1C0, 0x60, 0x80, 0xA);
        pb_at(&W.lerp2[5], -0xA0, 0x3F, 0xA0, 0, 0x80);
        pb_to(&W.lerp2[5], 0x16, 0x3F, 0xA0, 0, 0x80, 0xA);
        pb_at(&W.lerp2[6], 0x200, 0x3F, 0xA0, 0, 0x80);
        pb_to(&W.lerp2[6], 0x14A, 0x3F, 0xA0, 0, 0x80, 0xA);
        break;
    case 0x14:
        func_0030C160((TbfBlink *)W.f30C);
        func_0030C190((TbfBlink *)W.f30C, 1.0f, 0, 0x20, 0, 1);
        break;
    case 0x16:
        break;
    case 0x18:
        break;
    case 0x1A:
        pb_at(&W.lerp2[12], 0x100, 0x9A, 0, 0, 0x80);
        pb_to(&W.lerp2[12], 0x1C, 0x4E, 0x1C8, 0x98, 0x80, 0xA);
        pb_at(&W.lerp2[13], 0x100, 0x121, 0, 0, 0x80);
        pb_to(&W.lerp2[13], 0x1C, 0xE8, 0x1C8, 0x72, 0x80, 0xA);
        break;
    }
}

/* screen position of the world point pos (out = the projected vector); 1 = on screen */
//@ func_002CEE80 0x2cee80
int func_002CEE80(QVec *out, void *pos)
{
    QVec t;
    func_001914B0(&t, pos);
    vu0CopyVector(out, &t);
    vu0ApplyMatrix(out, (u8 *)D_0039C4C0 + 0x100, out);
    vu0ScaleVector(out, out, 1.0f / out->w);
    if (256.0f < fabsf_ee(out->x - 2048.0f)) {
        return 0;
    }
    return !(112.0f < fabsf_ee(out->y - 2048.0f));
}

/* fills team record t from the 0x70 groups of D_004E5BE0: per unit kind (f79, skipped when
   PGS->f4508[kind] is set) the active units (flag 1, none of 2 / 4 / 0x40000 / 0x100000 / 0x800000 /
   0x80 / 0x100): flag 0x400000 -> f2E8, flag 0x800 -> f180 sorted by the index of their f4 record
   (30 at most: then stop), f18 = 0x15E / 0x28A by kind when D_004E2F70 & 0xC, else the group's f4C;
   f450 / f454 = the units of flags 0x10 / 0x20; f461 = the kinds that have f180 units.
   (u32)i stops the group-address IV (the original recomputes i * 0x6C); the flag word is read
   volatile (the original reloads it in the loop, types.h's incomplete array is hoisted); the shift
   loop needs its init `n = t->f0[kind]` for MWCC's 8x unrolling with the overflow checks */
//@ func_002CEF70 0x2cef70
void func_002CEF70(PbTeam *t)
{
    int i;
    for (i = 0; i < 3; i++) {
        t->f0[i] = 0;
        t->fC[i] = 0;
    }
    for (i = 0; i < 0x70; i++) {
        PbGrpU *g = (PbGrpU *)&D_004E5BE0.grp[(u32)i];
        PbUnit *u = g->u;
        int kind;
        if (u == NULL) {
            continue;
        }
        kind = u->f79;
        if (PGS->f4508[kind] != 0) {
            continue;
        }
        if (!(u->flags & 1) || (u->flags & 2) || (u->flags & 4) || (u->flags & 0x40000) ||
            (u->flags & 0x100000) || (u->flags & 0x800000) || (u->flags & 0x80) || (u->flags & 0x100)) {
            continue;
        }
        if (u->flags & 0x10) {
            t->f450 = u;
        }
        if (u->flags & 0x20) {
            t->f454 = u;
        }
        if (u->flags & 0x400000) {
            t->f2E8[kind][t->fC[kind]] = u;
            t->fC[kind]++;
        } else if (u->flags & 0x800) {
            int j;
            int n = t->f0[kind];
            u32 key;
            int v;
            if (n >= 30) {
                break;
            }
            key = (u->f4 - D_004C7950[0]) / 32;
            for (j = 0; j < t->f0[kind]; j++) {
                u32 kk = (t->f180[kind][j]->f4 - D_004C7950[0]) / 32;
                if (kk != key && kk > key) {
                    break;
                }
            }
            for (n = t->f0[kind]; n > j; n--) {
                t->f180[kind][n] = t->f180[kind][n - 1];
                t->f18[kind][n] = t->f18[kind][n - 1];
            }
            if (*(volatile u32 *)D_004E2F70 & 0xC) {
                v = g->u->f79 == 0 ? 0x15E : 0x28A;
            } else {
                v = g->f4C;
            }
            t->f18[kind][j] = v;
            t->f180[kind][j] = u;
            t->f0[kind]++;
        }
    }
    t->f460 = 0;
    for (i = 0; i < 3; i++) {
        if (PGS->f4508[(u32)i] == 0 && t->f0[i] > 0) {
            t->f461[t->f460] = i;
            t->f460++;
        }
    }
}

/* unit i of group g */
#define PB_UNIT(g, i) (func_0018BC80(g, i, &idx, &v), (PbUnit *)&D_004E5BE0.unit[idx])
/* u at the end of the list (cnt entries) unless it is in it; j = the function's search counter */
#define PB_ADD(list, cnt, u)                                                            \
    {                                                                                   \
        u8 n = cnt;                                                                     \
        for (j = 0; j < n; j++) {                                                       \
            if (list[j] == u) {                                                         \
                break;                                                                  \
            }                                                                           \
        }                                                                               \
        if (j == n) {                                                                   \
            list[n] = u;                                                                \
            cnt++;                                                                      \
        }                                                                               \
    }

/* fills the two unit lists of a PbSide from the two unit groups: kind 0 into f180, kinds 1 and 2
   into f198, no unit twice */
//@ func_002CF4C0 0x2cf4c0
void func_002CF4C0(PbSide *s)
{
    u32 i;
    u32 j;
    u32 k;
    u8 n0;
    u8 n1;
    int idx;
    QVec v;
    PbGrp *const g0 = D_004C91F0;
    PbGrp *const g1 = g0 + 1;
    s->f1B0 = g0->msg;
    s->f1B4 = g1->msg;
    n0 = g0->n;
    n1 = g1->n;
    for (i = 0; i < 6; i++) {
        s->f180[i] = 0;
        s->f198[i] = 0;
    }
    s->n1B8 = 0;
    for (i = 0; i < n0; i++) {
        PbUnit *u = PB_UNIT(g0, i);
        if (u != NULL && u->f79 == 0) {
            PB_ADD(s->f180, s->n1B8, u)
        }
    }
    for (i = 0; i < n1; i++) {
        PbUnit *u = PB_UNIT(g1, i);
        if (u != NULL && u->f79 == 0) {
            PB_ADD(s->f180, s->n1B8, u)
        }
    }
    s->n1B9 = 0;
    for (k = 1; k < 3; k++) {
        for (i = 0; i < n0; i++) {
            PbUnit *u = PB_UNIT(g0, i);
            if (u != NULL && k == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
        for (i = 0; i < n1; i++) {
            PbUnit *u = PB_UNIT(g1, i);
            if (u != NULL && k == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
    }
}

/* the stage's list of up to 8 ids (< 0x38; id 4 only while D_004E2FC3 is clear) */
//@ func_002CF860 0x2cf860
void func_002CF860(PbList *l)
{
    int k = stg_cur();
    PbInfo *r;
    u32 i;
    if (D_004DEAB0.f4310 == 2) {
        k = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        k = 0x55;
    }
    r = (PbInfo *)&D_004C7844[0][k];
    l->n = 0;
    for (i = 0; i < 8; i++) {
        u8 c = r->f3A[i];
        if (c < 0x38) {
            if (c != 4 || !D_004E2FC3[0]) {
                l->id[l->n] = c;
                l->n++;
            }
        }
    }
}

/* loads the scene's files: allocates the buffers of PbFiles, copies the players' images (np = 2
   with flag 2) out of LINKDATA file 0x31, the stage image and the item images (file 0x3C) */
//@ func_002CF960 0x2cf960
void func_002CF960(PbFiles *f)
{
    u8 np = (D_004E2F70[0] & 2) ? 2 : 1;
    int i;
    int j;
    CpBuf *a;
    CpBuf *b;
    int k;
    CpEnt *e;
    for (i = 0; i < 2; i++) {
        f->f0[i] = func_00102D80(0x10, 0x38C0);
        f->f8[i] = func_00102D80(0x10, 0x2540);
        f->f10[i] = func_00102D80(0x10, 0x1080);
        for (j = 0; j < 4; j++) {
            f->f18[i][j] = func_00102D80(0x10, 0x24C0);
        }
    }
    for (i = 0; i < 8; i++) {
        f->f38[i] = func_00102D80(0x10, 0x1640);
    }
    f->f58 = func_00102D80(0x10, 0x2240);
    a = func_001026A0(1, 0x31, 0, 1, 0, 0, D_0038E9B0, 0x46E);
    b = func_001026A0(1, 0x3C, 0, 1, 0, 0, D_0038E9B0, 0x46F);
    e = PB_ENT(a);
    for (i = 0; i < np; i++) {
        func_00118E30(f->f0[i], pb_img(a, e, PGS->pl[i].chara + 0x67), 0x38C0);
        func_00118E30(f->f8[i], pb_img(a, e, PGS->pl[i].chara + 0x33), 0x2540);
        func_00118E30(f->f10[i], pb_img(a, e, PGS->pl[i].chara + 0x4D), 0x1080);
        for (j = 0; j < 4; j++) {
            func_00118E30(f->f18[i][j],
                          pb_img(a, e, PGS->pl[i].chara * 4 + 0x81 + j), 0x24C0);
        }
    }
    k = stg_cur();
    if (D_004DEAB0.f4310 == 2) {
        k = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        k = 0x55;
    }
    func_00118E30(f->f58, pb_img(a, e, ((PbInfo *)&D_004C7844[0][k])->f4), 0x2240);
    e = PB_ENT(b);
    for (i = 0; i < 8; i++) {
        u8 id = PGS->l2E0A[i];
        if (id > 0x35) {
            break;
        }
        func_00118E30(f->f38[i], pb_img(b, e, id), 0x1640);
    }
    func_00102E90(b);
    func_00102E90(a);
}

//@ func_002CFD40 0x2cfd40
void func_002CFD40(PbFiles *f)
{
    int i;
    int j;
    for (i = 7; i >= 0; i--) {
        func_00102E90(f->f38[i]);
    }
    func_00102E90(f->f58);
    for (i = 1; i >= 0; i--) {
        for (j = 3; j >= 0; j--) {
            func_00102E90(f->f18[i][j]);
        }
        func_00102E90(f->f10[i]);
        func_00102E90(f->f8[i]);
        func_00102E90(f->f0[i]);
    }
}

//@ func_002CFE10 0x2cfe10
void func_002CFE10(int x, int y, int z, int k, u8 alpha)
{
    int v = D_004E2FB0[0] - D_004E2FAC[0];
    u64 *p = func_00105980(4, 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F57);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(0x288, 0x788);
    p[7] = SCE_GS_SET_UV(0x918, 0x8F8);
    p[6] = SCE_GS_SET_XYZ(PB_X(x), PB_Y(PB_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(PB_X(x + 0x6A), PB_Y(PB_SY(y + 0x18)), 0xFFFE - z);
    func_00105A20(p, k);
    func_00314A80(x + 0x6C, y + 5, 0x10, k, 0, v);
}

/* func_002D0070 (0x900; batch 101): the unit-strength bar - a three-piece frame (texture 0x3F22)
   and three coloured pieces 108 pixels wide in all, the widths by the units' values
   PGS->f44D8[i] (0 past the count D_004E2F84) over their sum, a left-out unit (f4508) gets
   none: blue from the left, red after it, orange from the right. Matching forms: `int w[3]`
   (the original reads the uninitialised w[1] / w[2] from their frame slots at entry: no
   width is set when both units 1 and 2 are left out), the flag test indexed `[(u32)i]` (no
   pointer IV, rule B), `long` locals for the x words computed before a division's zero check
   (xm, xr, xl), and a separate counter j for the draw loop (with i the counter and the
   pointer IV swap s0 / s1). */
extern u64 D_004E3070[];    /* cmnparts.c's work block (CpTex.h[0]): a texture handle */
extern u32 D_004E2F84[];    /* the number of set PGS->f44D8 values (sc_ctrl.c) */
static inline int pb_unit(u32 i)
{
    return i >= D_004E2F84[0] ? 0 : PGS->f44D8[i];
}
#define PB_BARQ(q, rgba, u0, u1, x0, y0, x1, y1)                                        \
    q = func_00105980(0x3F, 0);                                                         \
    func_00105910(q, func_00107040(D_004E3070[0], 0x3F22), 0);                          \
    q[4] = rgba;                                                                        \
    q[5] = u0;                                                                          \
    q[7] = u1;                                                                          \
    q[6] = SCE_GS_SET_XYZ(PB_X(x0), PB_Y(y0), 0xFFFE);                                  \
    q[8] = SCE_GS_SET_XYZ(PB_X(x1), PB_Y(y1), 0xFFFE);
//@ func_002D0070 0x2d0070
void func_002D0070(int x, int y, int k)
{
    u64 *p[6];
    int w[3];
    f32 sum;
    int i;
    int sy = PB_SY(y);
    long xm;
    long xr;
    long xl;
    int j;

    PB_BARQ(p[0], SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), 0x0B081308, 0x0C0813E8,
            x, sy, x + 0xE, sy + 0x12);
    PB_BARQ(p[1], SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), 0x0B0813E8, 0x0C0814A8,
            x + 0xE, sy, x + 0x7A, sy + 0x12);
    PB_BARQ(p[2], SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), 0x0B0814A8, 0x0C081588,
            x + 0x7A, sy, x + 0x88, sy + 0x12);
    sum = 0.0f;
    for (i = 0; i < 3; i++) {
        if (!PGS->f4508[(u32)i]) {
            sum += pb_unit(i);
        }
    }
    w[0] = 108.0f * pb_unit(0) / sum;
    if (!PGS->f4508[1] && !PGS->f4508[2]) {
        w[1] = 108.0f * pb_unit(1) / sum;
        w[2] = 108 - w[1] - w[0];
    } else if (!PGS->f4508[1] && PGS->f4508[2]) {
        w[1] = 108 - w[0];
        w[2] = 0;
    } else if (PGS->f4508[1] && !PGS->f4508[2]) {
        w[1] = 0;
        w[2] = 108 - w[0];
    }
    sy = PB_SY(y + 3);
    p[3] = func_00105980(0x3F, 0);
    func_00105910(p[3], func_00107040(D_004E3070[0], 0x3F22), 0);
    p[3][4] = SCE_GS_SET_RGBAQ(0x30, 0x4C, 0xE0, 0x80, 0x3F800000);
    p[3][5] = 0x0B081008;
    p[3][7] = 0x0C081078;
    p[3][6] = SCE_GS_SET_XYZ(PB_X(x + 0xE), PB_Y(sy), 0xFFFE);
    xm = PB_X(w[0] + (x + 0xE));
    p[3][8] = SCE_GS_SET_XYZ(xm, PB_Y(sy + 7), 0xFFFE);
    p[5] = func_00105980(0x3F, 0);
    func_00105910(p[5], func_00107040(D_004E3070[0], 0x3F22), 0);
    xr = PB_X(x + 0x7A - w[2]);
    p[5][4] = SCE_GS_SET_RGBAQ(0xD6, 0x8C, 0x04, 0x80, 0x3F800000);
    p[5][5] = 0x0B081008;
    p[5][7] = 0x0C081078;
    p[5][6] = SCE_GS_SET_XYZ(xr, PB_Y(sy), 0xFFFE);
    p[5][8] = SCE_GS_SET_XYZ(PB_X(x + 0x7A), PB_Y(sy + 7), 0xFFFE);
    p[4] = func_00105980(0x3F, 0);
    func_00105910(p[4], func_00107040(D_004E3070[0], 0x3F22), 0);
    p[4][4] = SCE_GS_SET_RGBAQ(0x84, 0x08, 0x00, 0x80, 0x3F800000);
    p[4][5] = 0x0B081008;
    p[4][7] = 0x0C081078;
    p[4][6] = SCE_GS_SET_XYZ(xm, PB_Y(sy), 0xFFFE);
    xl = PB_X(w[1] + (w[0] + (x + 0xE)));
    p[4][8] = SCE_GS_SET_XYZ(xl, PB_Y(sy + 7), 0xFFFE);
    for (j = 0; j < 6; j++) {
        func_00105A20(p[j], k);
    }
}

typedef struct { int v[3]; } PbI3;
extern int D_0036D220[];        /* .data template: the name colours of the three kinds */
typedef struct { u8 pad0[0x18]; u8 *width; } PbFont;
extern PbFont D_00361E70;       /* cmnparts.c CpFont (its 0x18 = D_00361E88, the glyph widths) */
extern u8 D_004E2FBE[];         /* .bss: the name id of each kind */
static inline int pb_namew(PbFont *f, int id)
{
    int w;
    if (id + 0x297 >= 0x2C8) {
        w = 0;
    } else {
        w = 16.0f * f->width[id + 0x297] / 20.0f;
    }
    return w;
}
#define PB_NW(i) pb_namew(f, D_004E2FBE[t->f461[i]])
#define PB_NAME(i, nx) func_001B0C70(D_004E2FBE[t->f461[i]], nx, y, z, k, col.v[t->f461[i]], 5, 0x80, 16.0f, 16.0f)
#define PB_SPR(x0)                                                                      \
    p = func_00105980(4, 0);                                                            \
    p[3] = func_00107040(D_004E3078[0], 0x3F57);                                        \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);                      \
    p[5] = SCE_GS_SET_UV(0x908, 0x788);                                                 \
    p[7] = SCE_GS_SET_UV(0xA78, 0x8F8);                                                 \
    p[6] = SCE_GS_SET_XYZ(PB_X(x0), PB_Y(PB_SY(y - 5)), 0xFFFE - z);                    \
    p[8] = SCE_GS_SET_XYZ(PB_X((x0) + 0x18), PB_Y(PB_SY(y + 0x13)), 0xFFFE - z);        \
    func_00105A20(p, k);

#pragma push
#pragma opt_dead_assignments off
#pragma opt_pulloutconstants off
/* a team's name row: one name centred at x, two names with a sprite between them, or three names
   with two sprites */
//@ func_002D0970 0x2d0970
void func_002D0970(int x, int y, int z, int k, u8 a, PbTeam *t)
{
    PbI3 col = *(PbI3 *)D_0036D220;
    u64 *p;
    int x1;
    int x0;
    PbFont *f = &D_00361E70;
    int xa;
    int xb;

    if (t->f460 == 1) {
        int n = t->f461[0];
        func_001B0C70(D_004E2FBE[n], x - pb_namew(f, D_004E2FBE[n]) / 2, y, z, k, col.v[n], 5, 0x80, 16.0f, 16.0f);
    } else if (t->f460 == 2) {
        PB_SPR(x - 0xC);
        func_001B0D90(D_004E2FBE[t->f461[0]], x - 0x14, y, z, k, col.v[t->f461[0]], 5, 0x80, 16.0f, 16.0f);
        PB_NAME(1, x + 0x14);
    } else if (t->f460 == 3) {
        x0 = x - (PB_NW(0) + 0x50 + PB_NW(1) + PB_NW(2)) / 2;
        xa = x0 + PB_NW(0) + 8;
        x1 = xa + 0x20;
        xb = x1 + PB_NW(1) + 8;
        PB_SPR(xa);
        PB_SPR(xb);
        PB_NAME(0, x0);
        PB_NAME(1, x1);
        PB_NAME(2, xb + 0x20);
    }
}
#pragma pop

/* the header panel: the window (or, in game mode 2, func_0031B040), with n > 0 the round title
   (pack image 0x50 / n + 0x4B / n + 0x4A), and with flag 2 the icon j of the shared table
   D_003983F0 (texture 0x3F53 + f8 at f0, f4) */
//@ func_002D13E0 0x2d13e0
void func_002D13E0(CpBuf *pk, void *tim, int k, int n, int j)
{
    u8 a;
    s16 r[4];
    int id;
    u64 *p;
    func_001B4EF0(PL(0), r, &a, 0, 1.0f);
    if (D_004E2DC0[0] != 2) {
        func_00313070(tim, r[0], r[1], 0, 0xD8, 0x28, k, 0x80);
    } else {
        func_0031B040(0x10, r[1], 0, 0x80, 1);
    }
    if (n <= 0) {
        return;
    }
    func_001B4EF0(PL(1), r, &a, 0, 1.0f);
    if (n == 6) {
        id = 0x50;
    } else if (n < 7) {
        id = n + 0x4B;
    } else if (n < 11) {
        id = n + 0x4A;
    }
    func_001B1890(pk, id, r[0], r[1], 0, 0x88, 0x18, 0x80, k, 0);
    if (!(D_004E2F70[0] & 2)) {
        return;
    }
    func_001B4EF0(PL(7), r, &a, 0, 1.0f);
    {
        /* a texture id of its own (reusing id moves k from s0 to s3) */
        int t = D_003983F0[j].f8 + 0x3F53;
        p = func_00105980(func_00107040(D_004E3078[0], t), 0);
        p[3] = func_00107040(D_004E3078[0], t);
    }
    {
        /* all four read before the first packet store, in the original's load order */
        int y = r[1];
        int v = D_003983F0[j].f4;
        int u = D_003983F0[j].f0;
        int x = r[0];
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
        p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
        p[6] = SCE_GS_SET_XYZ(PB_X(x), PB_Y(PB_SY(y)), 0xFFFE);
        p[8] = SCE_GS_SET_XYZ(PB_X(x + 0x20), PB_Y(PB_SY(y + 0x18)), 0xFFFE);
    }
    func_00105A20(p, k);
}

/* a four-vertex gradient bar (top colour c[3], bottom c[4]) */
//@ func_002D17C0 0x2d17c0
void func_002D17C0(PbBar *b)
{
    u64 *p = func_00105730();
    func_001056F0(p);
    {
        long x = PB_X(b->x);
        p[4] = SCE_GS_SET_XYZ(x, PB_Y(0), 0xFFFE);
    }
    {
        long x = PB_X(b->x + b->w);
        p[6] = (((u64)(PB_Y(0)) << 16) | (u64)(x) | ((u64)0xFFFE << 32));
    }
    {
        long x = PB_X(b->x);
        p[8] = SCE_GS_SET_XYZ(x, PB_Y(0x1C0), 0xFFFE);
    }
    {
        long x = PB_X(b->x + b->w);
        p[10] = (((u64)(PB_Y(0x1C0)) << 16) | (u64)(x) | ((u64)0xFFFE << 32));
    }
    p[3] = SCE_GS_SET_RGBAQ(b->c[0], b->c[1], b->c[2], b->c[3], 0x3F800000);
    p[5] = SCE_GS_SET_RGBAQ(b->c[0], b->c[1], b->c[2], b->c[4], 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(b->c[0], b->c[1], b->c[2], b->c[3], 0x3F800000);
    p[9] = SCE_GS_SET_RGBAQ(b->c[0], b->c[1], b->c[2], b->c[4], 0x3F800000);
    func_00105890(p);
}

/* a tile's sprite words: texels (u, v), uw x vh, to the screen at (x, y), w x h. The parameter order (texels first)
   sets the order of the loads */
static inline void pb_tile(u64 *p, int u, int v, int uw, int vh, int x, int y, int w, int h)
{
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((uw - 1 + u) << 4 | 8, (vh - 1 + v) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(PB_X(x), PB_Y(PB_SY(y)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(PB_X(w + x), PB_Y(PB_SY(h + y)), 0xFFFE);
}

/* draws the twelve background tiles: their packets, the corners of each (a flipped one
   mirrored), the hand-over */
//@ func_002D1A40 0x2d1a40
void func_002D1A40(void)
{
    u64 *pk[12];
    int i;
    for (i = 0; i < 12; i++) {
        u64 *p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
        p[3] = 0x43;                        /* ALPHA_2 */
        func_00105490(p);
        pk[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F55), 0);
        pk[i][3] = func_00107040(D_004E3078[0], 0x3F55);
    }
    for (i = 0; i < 12; i++) {
        PbTile *t = &D_0036D230[i];
        if (t->flip == 0) {
            pb_tile(pk[i], t->u, t->v + 0x48, t->uw, t->vh, t->x, t->y, t->w, t->h);
        } else {
            pb_tile(pk[i], t->u, t->v + 0x48, t->uw, t->vh, t->x + t->w, t->y, -t->w, t->h);
        }
    }
    for (i = 0; i < 12; i++) {
        func_00105AE0(pk[i]);
    }
}

//@ func_002D1EF0 0x2d1ef0
void func_002D1EF0(CpBuf *b, int c)
{
    void *img;
    TexInfo *ti;
    u64 h;
    u64 *p;
    int tw;
    int th;
    func_002D17C0(&D_0036D180);
    img = CP_IMG(b, 11);
    ti = func_001072C0(img);
    h = func_00104FF0(img, 0x1320, 0x3FFC);
    p = func_00105980(h, 0);
    p[3] = h;
    th = ti->h - 1;
    tw = ti->w - 1;
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(tw << 4 | 8, th << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(PB_X(0x128), PB_Y(0), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(PB_X(0x200), PB_Y(0x1C0), 0xFFFE);
    func_00105AE0(p);
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F63), 0);
    p[3] = func_00107040(D_004E3078[0], 0x3F63);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(0x1708, 0xB08);
    p[7] = SCE_GS_SET_UV(0x1CF8, 0x10F8);
    p[6] = SCE_GS_SET_XYZ(PB_X(0xD), PB_Y(0x39), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(PB_X(0xA6), PB_Y(0xEC), 0xFFFE);
    func_00105AE0(p);
    func_002D1A40();
    func_002D17C0(&D_0036D190);
    func_002D17C0(&D_0036D1A0);
    func_001B2AA0(b, 0x55, 0x57, 0x56, 0x58, 0, c, 0);
}

/* a row of 8 cells of width w: the first n with texture 0x3F58, the rest with 0x3F59. The first
   loop's packet in a block-local pointer, the second loop's in the function's p (with the same
   variable in both loops the second loop's three s-registers rotate) */
#define PB_CELLSPR(q, tex, i)                                                           \
    q = func_00105980(func_00107040(D_004E3078[0], tex), 0);                            \
    q[3] = func_00107040(D_004E3078[0], tex);                                           \
    q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);                        \
    q[5] = SCE_GS_SET_UV(0x1C08, 0x1508);                                               \
    q[7] = SCE_GS_SET_UV(0x1CF8, 0x15F8);                                               \
    q[6] = SCE_GS_SET_XYZ(PB_X(x + w * (i)), PB_Y(PB_SY(y)), 0xFFFE);                   \
    q[8] = SCE_GS_SET_XYZ(PB_X((i) * w + w + x), PB_Y(PB_SY(h + y)), 0xFFFE);           \
    func_00105A20(q, k);

//@ func_002D21C0 0x2d21c0
static void func_002D21C0(int x, int y, int w, int h, u8 n, int k)
{
    u64 *p = func_001051D0();
    int i;
    p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
    p[3] = 0x43;                        /* ALPHA_2 */
    func_00105310(p, k);
    for (i = 0; i < n; i++) {
        u64 *q;
        PB_CELLSPR(q, 0x3F58, i)
    }
    for (i = n; i < 8; i++) {
        PB_CELLSPR(p, 0x3F59, i)
    }
}

/* the three sprites of texture 0x3F56 (one macro, texel rectangles u0, v0 - u1, v1) */
#define PB_SPRITE(name, u0, v0, u1, v1)                                                 \
    void name(int x, int y, int w, int h, int k, u8 alpha)                              \
    {                                                                                   \
        u64 *p = func_00105980(func_00107040(D_004E3078[0], 0x3F56), 0);                \
        p[3] = func_00107040(D_004E3078[0], 0x3F56);                                    \
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)alpha, 0x3F800000);                   \
        p[5] = SCE_GS_SET_UV(u0, v0);                                                   \
        p[7] = SCE_GS_SET_UV(u1, v1);                                                   \
        p[6] = SCE_GS_SET_XYZ(PB_X(x), PB_Y(PB_SY(y)), 0xFFFE);                         \
        p[8] = SCE_GS_SET_XYZ(PB_X(w + x), PB_Y(PB_SY(h + y)), 0xFFFE);                 \
        func_00105A20(p, k);                                                            \
    }

//@ func_002D2660 0x2d2660
PB_SPRITE(func_002D2660, 0x1588, 0xB08, 0x16F8, 0xBF8)

//@ func_002D2890 0x2d2890
PB_SPRITE(func_002D2890, 0xF88, 0x488, 0x1078, 0x5F8)

//@ func_002D2AC0 0x2d2ac0
PB_SPRITE(func_002D2AC0, 0x1E08, 0x1508, 0x1FF8, 0x16F8)

/* func_002D2CF0 (0xB60, batch 81): the target point of unit u on the stage map. p = the centre of
   u's grid cell (1000 * cell + 500); on the stages with rectangles (pb_dd() 1, 2, 3, 5, 6) a point
   inside one rectangle of a group gives that group's target point in t (return 1), else t = p
   (return 0). The rectangles D_0038E9D0 and the targets D_0038EB00 are ints in .rodata (kept
   extern); the jump table jtbl_0038EB40 (0..21) comes from C. Static: every caller is in this unit
   and 0x2D7320 / 0x2D78C0 keep &q in a1 across the call (docs/notes/batch80.md idiom 4).
   What matched (3 runs): `if ((A || B || C) != 0)` - the original materialises each `||` as a
   value (`sltu v0, zero, v0` per operand and join; a plain `if (A || B)` branches directly, 47
   bad); the test inline in if-return form (`return a && b ...` gives other code); the stage word
   read into a local before p (pb_dd: the != 2 arm first). */
/* the stage map's rectangles (x0, y0, x1, y1) and the target points: ints in .rodata */
typedef struct {
    int x0, y0, x1, y1;
} PbRect;
typedef struct {
    int x, y;
} PbIPt;
extern const PbRect D_0038E9D0[19];
extern const PbIPt D_0038EB00[7];
/* stage word D_004E2DDC, the != 2 arm first (StatePreBattle.c spb_dd, Field.c stg_dd) */
static inline int pb_dd(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}
/* p strictly inside r */
static inline int pb_in(PbPt *p, const PbRect *r)
{
    if (p->x > r->x0 && p->x < r->x1 && p->y > r->y0 && p->y < r->y1) {
        return 1;
    }
    return 0;
}
#define PB_IN(k) pb_in(&p, &D_0038E9D0[k])
#define PB_TO(k) { t->x = D_0038EB00[k].x; t->y = D_0038EB00[k].y; return 1; }
//@ func_002D2CF0 0x2d2cf0
static int func_002D2CF0(PbUnit *u, PbPt *t)
{
    int k = pb_dd();
    PbPt p;

    p.x = 1000.0f * (int)u->f46 + 500.0f;
    p.y = 1000.0f * (int)u->f47 + 500.0f;
    switch (k) {
    case 1:
        if (PB_IN(0) != 0) PB_TO(0)
        if ((PB_IN(1) || PB_IN(2) || PB_IN(3)) != 0) PB_TO(1)
        break;
    case 2:
        if ((PB_IN(4) || PB_IN(5) || PB_IN(6)) != 0) PB_TO(2)
        if ((PB_IN(7) || PB_IN(8)) != 0) PB_TO(3)
        break;
    case 3:
        if ((PB_IN(9) || PB_IN(10) || PB_IN(11) || PB_IN(12)) != 0) PB_TO(4)
        break;
    case 5:
        if ((PB_IN(13) || PB_IN(14) || PB_IN(15)) != 0) PB_TO(5)
        break;
    case 6:
        if ((PB_IN(16) || PB_IN(17) || PB_IN(18)) != 0) PB_TO(6)
        break;
    case 0:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        break;
    }
    *t = p;
    return 0;
}

/* func_002D3850 (0x10A0, batch 109): the map markers - each unit of f2E8 (unless hidden: f84
   0x8000, its group's f68 bit 3, flags 0x2000000 / 0x4000000) as the template matrix moved to
   its cell and turned by its direction f20 (marker 8 + kind); unless one of the two hide flags
   is set, each unit of f180 with a cell (func_002D2CF0) the same way (marker 11, kind or 3 +
   kind), and in mode 15 the two flag objects (marker 6; the call gets the unturned matrix m2).
   What it needed (docs/notes/batch109.md): batch 108's shape B for the four copies; m2 passed to
   func_00205BD0 by the flag blocks - that real call makes m2 an escaped local, so the stores
   into it keep every later pointer load behind them (without it the loads are hoisted into the
   copies and the copies' FPRs change); the rotation as a static inline (its asm as macros:
   depth 1); the e-record test as a u8 inline `x != 0` (keeps its sltu); the two hide flags as
   `if (a || b) return;` (the second flag's return block stays a `b` with `ld ra` in its slot). */
static inline int pb_hide(Flags16 *f)
{
    if (!f->b2) {
        return 0;
    }
    return 1;
}
static inline u8 pb_ebusy(Obj4F5940 *e)
{
    return *(u32 *)&e->data[0xC] != 0;
}
static inline u32 pb_gflag(PbGrpU *g)
{
    return g->f68;
}
/* vu0TransMatrix as a statement macro (an inline helper inside pb_rot would be called) */
#define PB_TRANS(d, m, v)                                                       \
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
/* d = m turned by r about its own position (row 3) */
static inline void pb_rot(PbMat *d, PbMB *m, f32 r)
{
    PbMat rot;
    QVec neg = {0};
    neg.x = -m->e.w.x;
    neg.y = -m->e.w.y;
    neg.z = -m->e.w.z;
    neg.w = -m->e.w.w;
    PB_TRANS(d, m, &neg);
    VU0_MICRO_ROT_ASM(&rot, d, r, "vcallms 0x70\n");
    PB_TRANS(d, &rot, &m->e.w);
}
//@ func_002D3850 0x2d3850
void func_002D3850(PbTeam *t)
{
    PbPt p;
    PbMB m2;
    PbMat d;
    PbMB m = D_0036D410;
    QVec pos;
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < t->fC[i]; j++) {
            if (!(t->f2E8[i][j]->f84 & 0x8000) &&
                !(pb_gflag((PbGrpU *)&D_004E5BE0.grp[t->f2E8[i][j]->f10]) & 8) &&
                !(t->f2E8[i][j]->flags & 0x2000000) && !(t->f2E8[i][j]->flags & 0x4000000)) {
                p.x = 1000.0f * (int)t->f2E8[i][j]->f46 + 500.0f;
                p.y = 1000.0f * (int)t->f2E8[i][j]->f47 + 500.0f;
                func_001914B0(&pos, &p);
                m2 = m;
                m2.e.w.x = pos.x;
                m2.e.w.y = pos.y;
                m2.e.w.z = pos.z;
                m2.e.w.w = pos.w;
                pb_rot(&d, &m2, t->f2E8[i][j]->f20);
                func_00205BD0(i + 8, &d);
            }
        }
    }
    if (pb_hide(&D_0058DE23) || pb_hide(&D_0058E0B3)) {
        return;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < t->f0[i]; j++) {
            if (!(t->f180[i][j]->f84 & 0x8000) && !(t->f180[i][j]->flags & 0x2000000) &&
                func_002D2CF0(t->f180[i][j], &p) == 0) {
                p.x = 1000.0f * (int)t->f180[i][j]->f46 + 500.0f;
                p.y = 1000.0f * (int)t->f180[i][j]->f47 + 500.0f;
                func_001914B0(&pos, &p);
                m2 = m;
                m2.e.w.x = pos.x;
                m2.e.w.y = pos.y;
                m2.e.w.z = pos.z;
                m2.e.w.w = pos.w;
                pb_rot(&d, &m2, t->f180[i][j]->f20);
                if (t->f180[i][j]->flags & 0x30) {
                    func_00205BD0(11, &d);
                } else if (t->f180[i][j]->flags & 0x200) {
                    func_00205BD0(i, &d);
                } else {
                    func_00205BD0(i + 3, &d);
                }
            }
        }
    }
    if (D_0039C894.cur == 15) {
        if (!pb_ebusy(&D_004E5BE0.e[t->f450->f14]) && D_004FC4AC[0] != NULL) {
            PbFlMdl *o = D_004FC4AC[0]->f14;
            m2 = m;
            m2.e.w.x = o->pos.x;
            m2.e.w.y = o->pos.y;
            m2.e.w.z = o->pos.z;
            m2.e.w.w = o->pos.w;
            pb_rot(&d, &m2, D_004FC4AC[0]->f14->f54);
            func_00205BD0(6, (PbMat *)&m2);
        }
        if ((D_004E2F70[0] & 2) && !pb_ebusy(&D_004E5BE0.e[t->f454->f14]) && D_004FC4B0[0] != NULL) {
            PbFlMdl *o = D_004FC4B0[0]->f14;
            m2 = m;
            m2.e.w.x = o->pos.x;
            m2.e.w.y = o->pos.y;
            m2.e.w.z = o->pos.z;
            m2.e.w.w = o->pos.w;
            pb_rot(&d, &m2, D_004FC4B0[0]->f14->f54);
            func_00205BD0(6, (PbMat *)&m2);
        }
    }
}

/* func_002D48F0 (batch 108 study, applied in batch 109): the template copy is MWCC's
   member-by-member copy of the union PbMU (guide section 6 "Matrix template copy"); row 3 of
   each copy as four scalar assignments. */
//@ func_002D48F0 0x2d48f0
void func_002D48F0(int unused, PbSide *s)
{
    PbPt t;
    PbMat a[6];
    PbMat b[6];
    PbMU m = D_0036D450;
    int i;
    func_00205D80();
    for (i = 0; i < s->n1B8; i++) {
        a[i] = *(PbMat *)&m;
        a[i].v[3].x = ((PbMat *)s)->v[i].x;
        a[i].v[3].y = ((PbMat *)s)->v[i].y;
        a[i].v[3].z = ((PbMat *)s)->v[i].z;
        a[i].v[3].w = ((PbMat *)s)->v[i].w;
    }
    for (i = 0; i < s->n1B9; i++) {
        b[i] = *(PbMat *)&m;
        b[i].v[3].x = ((PbMat *)s)->v[12 + i].x;
        b[i].v[3].y = ((PbMat *)s)->v[12 + i].y;
        b[i].v[3].z = ((PbMat *)s)->v[12 + i].z;
        b[i].v[3].w = ((PbMat *)s)->v[12 + i].w;
    }
    for (i = 0; i < s->n1B8; i++) {
        if (func_002D2CF0(s->f180[i], &t) == 0) {
            if (s->f180[i]->flags & 0x400000) {
                func_00205BD0(8, &a[i]);
            } else if (s->f180[i]->flags & 0x200) {
                func_00205BD0(0, &a[i]);
            } else {
                func_00205BD0(3, &a[i]);
            }
        }
    }
    for (i = 0; i < s->n1B9; i++) {
        if (func_002D2CF0(s->f198[i], &t) == 0) {
            PbUnit *u = s->f198[i];
            if (u->flags & 0x400000) {
                func_00205BD0(u->f79 + 8, &b[i]);
            } else if (u->flags & 0x200) {
                func_00205BD0(u->f79, &b[i]);
            } else {
                func_00205BD0(u->f79 + 3, &b[i]);
            }
        }
    }
    func_00205DC0();
}

/* the n entries of a list (images of pack b, one PbPos each), each sliding in from x = -160
   two frames after the one before it; the selected ones (SEL sets s) at full brightness, the
   rest at 0.45. The pack's entry table as a cast (b->e is folded into the load; the original
   hoists b + 0x10 out of the loop), the loop inside `if (n > 0)` with `int i = 0` (the original
   tests n twice), a row pointer q (with t[i] the two IVs swap registers) */
#define PB_SLIDE(name, T3, SEL)                                                         \
    void name(CpBuf *b, PbPos *t, u8 n, T3, int k)                                      \
    {                                                                                   \
        int i = 0;                                                                      \
        if (n > 0) {                                                                    \
            for (; i < n; i++) {                                                        \
                f32 s;                                                                  \
                u8 a;                                                                   \
                f32 v;                                                                  \
                int x;                                                                  \
                void *img;                                                              \
                TexInfo *ti;                                                            \
                u64 *p;                                                                 \
                PbPos *q = &t[i];                                                       \
                SEL                                                                     \
                a = 128.0f * s;                                                         \
                v = -160.0f + (160.0f + q->f0) / 10.0f * (f32)(W.cnt - i * 2);          \
                v = (q->f0 > v) ? v : q->f0;                                            \
                x = v;                                                                  \
                img = (u8 *)b + b->size * PB_ENT(b)[q->f8].idx;                         \
                ti = func_001072C0(img);                                                \
                p = func_00105980(func_00107000(func_00104B00(img, 0x1320, k),          \
                                                func_00104E20(img, 0x3FFC, k)), 0);     \
                p[4] = SCE_GS_SET_RGBAQ(a, a, a, 0x80, 0x3F800000);                     \
                p[5] = SCE_GS_SET_UV(8, 8);                                             \
                p[7] = SCE_GS_SET_UV((ti->w - 1) << 4 | 8, (ti->h - 1) << 4 | 8);       \
                p[6] = SCE_GS_SET_XYZ(PB_X(x), PB_Y(PB_SY(q->f4)), 0xFFFE);             \
                p[8] = SCE_GS_SET_XYZ(PB_X(ti->w + x), PB_Y(PB_SY(ti->h + q->f4)),      \
                                      0xFFFE);                                          \
                func_00105A20(p, k);                                                    \
            }                                                                           \
        }                                                                               \
    }

/* sel[0] (and with flag 2 of D_004E2F70 also sel[1]) highlighted */
//@ func_002D4CE0 0x2d4ce0
PB_SLIDE(func_002D4CE0, u8 *sel,
         if (D_004E2F70[0] & 2) {
             s = (i == sel[0] || i == sel[1]) ? 1.0f : 0.45f;
         } else {
             s = (i == sel[0]) ? 1.0f : 0.45f;
         })

/* entry sel highlighted */
//@ func_002D5160 0x2d5160
PB_SLIDE(func_002D5160, u8 sel, s = (i == sel) ? 1.0f : 0.45f;)

/* the pointer line of a panel: the underline of the panel (packet 0, from x to x + w at y) and,
   with c set, the slanted line from its right (b == 1) or left (b == 0) end to the screen point v
   (packet 1), textures of row a of D_0038EBD0; x and y in 640 x 480 units. The second line's two
   edges are 2.14 pixels apart; which edge comes first depends on the sign of the slope. v is
   changed (z cleared, moved by the edge step) */
extern const PbPos D_0038EBD0[4];   /* .rodata: {u, v, texture - 0x3F53} per kind */
extern const PbPos D_0038EBD4[4];   /* the same table from its v on */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) PbIVec;
/* the XYZ2 word of a screen vector through the VU0 (cmnparts.c cp_xyz) */
static inline u64 pb_xyz(QVec *q)
{
    PbIVec i;
    vu0FTOI4Vector(&i, q);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
/* the panel's x / y as GS primitive coordinates */
#define PB_LX(v) (1792.0f + (f32)(v))
#define PB_LY(v) (1936.0f + 1.1666666f * (0.5f * (f32)(v)))
#define PB_LPT(px, py) p.x = px; p.y = py; p.z = 0.0f; p.w = 1.0f;
#define PB_LC SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000)
/* a store each: one value for all four keeps it in a register for both quads */
#define PB_LCOL(q)                                                                      \
    q[4] = PB_LC;                                                                       \
    q[7] = PB_LC;                                                                       \
    q[10] = PB_LC;                                                                      \
    q[13] = PB_LC;
/* the table read again in each word (locals for u and v give other registers) */
#define PB_LU(d) ((D_0038EBD0[a].f0 + (d)) << 4 | 8)
#define PB_LV(d) ((D_0038EBD4[a].f0 + (d)) << 4 | 8)
#define PB_LUV(q)                                                                       \
    q[5] = SCE_GS_SET_UV(PB_LU(1), PB_LV(1));                                           \
    q[8] = SCE_GS_SET_UV(PB_LU(3), PB_LV(1));                                           \
    q[11] = SCE_GS_SET_UV(PB_LU(1), PB_LV(3));                                          \
    q[14] = SCE_GS_SET_UV(PB_LU(3), PB_LV(3));
#define PB_LSTEP 2.1428573f
//@ func_002D5580 0x2d5580
static void func_002D5580(int x, int y, int w, QVec *v, int k, int a, int b, int c)
{
    u64 *q[2];
    QVec d;
    QVec n;
    QVec p;
    u64 *pk;
    int i;

    pk = func_001051D0();
    pk[2] = 0x3000D;
    pk[3] = 0x48;
    func_00105310(pk, k);
    for (i = 0; i < 2; i++) {
        q[i] = func_00105C70(func_00107040(D_004E3078[0], D_0038EBD0[a].f8 + 0x3F53), 0);
        q[i][3] = func_00107040(D_004E3078[0], D_0038EBD0[a].f8 + 0x3F53);
    }
    PB_LPT(PB_LX(x), 1.0f + PB_LY(y))
    q[0][6] = pb_xyz(&p);
    PB_LPT(PB_LX(x + w), 1.0f + PB_LY(y))
    q[0][9] = pb_xyz(&p);
    PB_LPT(PB_LX(x), PB_LY(y))
    q[0][12] = pb_xyz(&p);
    PB_LPT(PB_LX(x + w), PB_LY(y))
    q[0][15] = pb_xyz(&p);
    PB_LUV(q[0])
    PB_LCOL(q[0])
    func_00105D10(q[0], k);
    if (c) {
        v->z = 0.0f;
        if (b == 1) {
            PB_LPT(PB_LX(x + w), 1.0f + PB_LY(y))
            n.y = d.y = v->x - p.x;
            n.x = d.x = v->y - p.y;
        } else if (b == 0) {
            PB_LPT(PB_LX(x), 1.0f + PB_LY(y))
            n.y = d.y = v->x - p.x;
            n.x = d.x = v->y - p.y;
        }
        d.x = 2.0f * (d.x / vu0Sqrt(n.x * n.x + n.y * n.y));
        d.y = 2.0f * (d.y / vu0Sqrt(n.x * n.x + n.y * n.y));
        if (b == 1) {
            if (d.x * d.y < 0.0f) {
                q[1][6] = pb_xyz(&p);
                q[1][9] = pb_xyz(v);
                p.x -= PB_LSTEP;
                p.y -= 1.0f;
                q[1][12] = pb_xyz(&p);
                v->x -= PB_LSTEP;
                v->y -= 1.0f;
                q[1][15] = pb_xyz(v);
            } else {
                p.x -= PB_LSTEP;
                q[1][6] = pb_xyz(&p);
                v->x -= PB_LSTEP;
                q[1][9] = pb_xyz(v);
                p.x += PB_LSTEP;
                p.y -= 1.0f;
                q[1][12] = pb_xyz(&p);
                v->x += PB_LSTEP;
                v->y -= 1.0f;
                q[1][15] = pb_xyz(v);
            }
        } else if (b == 0) {
            if (d.x * d.y > 0.0f) {
                q[1][6] = pb_xyz(&p);
                q[1][9] = pb_xyz(v);
                p.x += PB_LSTEP;
                p.y -= 1.0f;
                q[1][12] = pb_xyz(&p);
                v->x += PB_LSTEP;
                v->y -= 1.0f;
                q[1][15] = pb_xyz(v);
            } else {
                p.x += PB_LSTEP;
                q[1][6] = pb_xyz(&p);
                v->x += PB_LSTEP;
                q[1][9] = pb_xyz(v);
                p.x -= PB_LSTEP;
                p.y -= 1.0f;
                q[1][12] = pb_xyz(&p);
                v->x -= PB_LSTEP;
                v->y -= 1.0f;
                q[1][15] = pb_xyz(v);
            }
        }
        PB_LCOL(q[1])
        PB_LUV(q[1])
        func_00105D10(q[1], k);
        pk = func_001051D0();
        pk[2] = 0x44 | ((u64)0x80 << 32);
        pk[3] = 0x43;
        func_00105310(pk, k);
    }
}

/* the character page: window, the three images a / c / b, seven labels, the level and the
   second value (colour 1 when func_00311B60 says so), the name, five value bars */
//@ func_002D6170 0x2d6170
static void func_002D6170(CpBuf *pk, void *a, void *b, void *c, int x, int y, int k, int ch)
{
    PbI7 lb = *(PbI7 *)D_0036D490;
    PbI5 vi = *(PbI5 *)D_0036D4B0;
    PbI5 vc = *(PbI5 *)D_0036D4D0;
    PbI7 ly = *(PbI7 *)D_0036D4F0;
    PbI5 vy = *(PbI5 *)D_0036D510;
    u8 buf[0x80];
    int i;
    u8 lv;
    int e;
    int col;
    func_0030DBC0(x, y, 0, 0x158, 0x9A, 0x80, k);
    func_00313070(a, x + 0x1C, y + 2, 0, -1, -1, k, 0x80);
    func_00313070(c, x - 0xA, y + 0x4E, 0, -1, -1, k, 0x80);
    func_00313070(b, x - 7, y + 0x5E, 0, -1, -1, k, 0x80);
    for (i = 0; i < 7; i++) {
        func_0031DC50(lb.v[i], x + 0xA4, y + ly.v[i], 0, k, 0x80);
    }
    func_001A5660(ch);
    func_001A5740(ch);
    func_001A5820(ch);
    func_001A5900(ch);
    lv = PGS->chara[ch].f28 + 1;
    e = PGS->chara[ch].f24;
    col = func_00311B60(ch, 9) ? 1 : 6;
    func_00120820(buf, D_0038EC10, lv);
    func_0030B420(buf, x + 0xD8, y + 8, k, 0, col, 16.0f);
    col = func_00311B60(ch, 8) ? 1 : 6;
    func_00120820(buf, D_0038EC10, e);
    func_0030B420(buf, x + 0xD8, y + 0x1A, k, 0, col, 16.0f);
    func_00120C98(buf, func_0019D370(ch));
    PB_COL(6)
    PB_CELL(16.0f, 16.0f)
    func_00146F10(buf, x + 0xD8, y + 0x36, 0x70, 0x10, k, 0);
    PB_CELL(16.0f, 16.0f)
    PB_COL(5)
    for (i = 0; i < 5; i++) {
        f32 v = func_00310BC0(ch, vi.v[i]);
        func_001ADFA0(x + 0xD8, y + vy.v[i], 0, vc.v[i], 0, 0x60, k, v, 0.0f, 1.0f);
    }
}

/* player p's item panel (func_002D9B60): window, two rules, the selected record's icon and name
   (as func_002DAF80), the chosen entry s->id[s->sel[p]] of the selection p5 (a PbSel) with its
   name, the player's own item through func_0019D340 / 0x19D310, three labels; the locals'
   declaration order picks the registers of the template copy (24 of 120 orders tried) */
//@ func_002D6610 0x2d6610
static void func_002D6610(CpBuf *pk, void **a, void **b, int p2, int x, int y, int k, int p, int p5)
{
    PbSel *s = (PbSel *)p5;
    PbItem it;
    PbPos t = *(PbPos *)D_0036D528;
    int ch = PGS->pl[p].chara;
    int c;
    int m;
    int i;
    func_0030DBC0(x, y, 0, 0x116, 0x8A, 0x80, k);
    func_00310390(x, y + 0x2F, 0, 0x116, 8, 0x80, k);
    func_00310390(x, y + 0x5B, 0, 0x116, 8, 0x80, k);
    it = PGS->chara[ch].f2C[PGS->chara[ch].fC4];
    c = it.id;
    m = c % 4;
    func_00313070(a[(u8)m], x + 0xD4, y + 4, 0, 0x34, 0x28, k, 0x80);
    if ((u8)m >= 3) {
        func_0030B750(D_0037F7F0[c], x + 0x56, y + 8, 0x7C, k, 0, 16.0f);
    } else {
        PB_COL(6)
        PB_CELL(16.0f, 16.0f)
        func_00146F10(D_0037F7F0[c], x + 0x56, y + 8, 0x7C, 0x10, k, 0);
        PB_CELL(16.0f, 16.0f)
        PB_COL(5)
    }
    if (s->sel[p] < 3) {
        func_00315300(p2, x + 0xD4, y + 0x5E, 0x34, 0x28, k, s->id[s->sel[p]]);
        {
            int id = s->id[s->sel[p]];
            u8 *e = D_00378680 + id * 2;
            if (e[0x1D07] >= 4) {
                func_0030B750(D_0037FAE0[id], x + 0x54, y + 0x60, 0x7C, k, 0, 16.0f);
            } else {
                PB_COL(6)
                PB_CELL(16.0f, 16.0f)
                func_00146F10(D_0037FAE0[id], x + 0x54, y + 0x60, 0x7C, 0x10, k, 0);
                PB_CELL(16.0f, 16.0f)
                PB_COL(5)
            }
        }
    }
    {
        PbMine *q = &PGS->f43D0[p];
        if (q->f0 < 0x36) {
            func_00313070(b[func_002CDB80(p)], x + 0xDD, y + 0x32, 0, 0x23, 0x28, k, 0x80);
            {
                u8 *e = D_00378680 + q->f0 * 12;
                if (e[0x1891] >= 5) {
                    func_001B03C0(func_0019D340(q->f0), func_0019D310(q->f0), x + 0x56, y + 0x34, 0, k,
                                  0x17, 0x16, 0x80, 16.0f, 16.0f);
                } else {
                    func_001B0250(func_0019D340(q->f0), func_0019D310(q->f0), x + 0x56, y + 0x34, 0, k,
                                  6, 0x80, 16.0f, 16.0f);
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        func_0031DC50((&t.f0)[i], x + 0x10, y + 8 + i * 0x2C, 0, k, 0x80);
    }
}

/* lays out message msg in a 0x100-byte buffer; 3 lines or more (and split): again with 14-pixel
   cells; *h = the extra height (18 per line after the first), out = the text */
//@ func_002D6B70 0x2d6b70
static void func_002D6B70(void *msg, u8 *out, int w, int *h, int split)
{
    u8 buf[0x100];
    int j;
    int n;
    func_001475B0(msg, buf, w, 0, 0);
    n = 0;
    for (j = 0; buf[j] != 0; j++) {
        if (buf[j] == '\n') {
            n++;
        }
    }
    if (n > 2 && split) {
        f32 cw = D_0047C0C0[0];
        f32 ch = D_0047C0C4[0];
        D_0047C0C0[0] = 14.0f;
        D_0047C0C4[0] = ch;
        func_002D6B70(msg, out, w, h, 0);
        D_0047C0C0[0] = cw;
        D_0047C0C4[0] = ch;
        return;
    }
    *h = n > 1 ? (n - 1) * 18 : 0;
    func_00120C98(out, buf);
}

//@ func_002D6CB0 0x2d6cb0
static void func_002D6CB0(PbSide *s, int x, int y, int z, int w, int h, int k, u8 alpha, int skip)
{
    int hA = 0;
    int hB = 0;
    PbI2 b = *(PbI2 *)D_0039C1A8;
    PbI4 a = *(PbI4 *)D_0036D540;
    u8 bufA[0x100];
    u8 bufB[0x100];
    func_002D6B70(s->f1B0, bufA, 0x14C, &hA, 1);
    func_002D6B70(s->f1B4, bufB, 0x14C, &hB, 1);
    func_0030DBC0(x - 0x10, y - hA - hB, z, w + 0x20, h + hA + hB, alpha, k);
    if (skip != 0) {
        return;
    }
    func_0031DC50(b.v[0], a.v[0] - 0x10, a.v[1] - hA - hB, 0, k, 0x80);
    {
        int ax = a.v[2];
        int bx = *(volatile int *)&b.v[1];

        ax = ax - 0x10;
        func_0031DC50(bx, ax, a.v[3] - hB, 0, k, 0x80);
    }
    PB_COL(6)
    PB_CELL(16.0f, 16.0f)
    func_00146630(bufA, x + 0x5C, y + 8 - hA - hB, k, 0);
    PB_COL(6)
    PB_CELL(16.0f, 16.0f)
    func_00146630(bufB, x + 0x5C, y + 0x34 - hB, k, 0);
    PB_CELL(16.0f, 16.0f)
    PB_COL(5)
}

//@ func_002D6F20 0x2d6f20
void func_002D6F20(int x, int y, int z, int w, u8 alpha, int k, PbList *l, u8 sel, int skip)
{
    f32 pos[2];
    QVec v;
    int i;
    for (i = 0; i < l->n; i++) {
        func_0030E9A0(x, y + i * 0x18, z, w, 0x18, 0x80, k);
        PB_COL(0xB)
        PB_CELL(16.0f, 16.0f)
        func_00146F10(D_003819D0[l->id[i]], x + 0x10, y + 3 + i * 0x18, w - 0x20, 0x10, k, 0);
        PB_CELL(16.0f, 16.0f)
        PB_COL(5)
    }
    if (skip == 0) {
        for (i = 0; i < l->n; i++) {
            u8 *t = D_00378680 + l->id[i] * 2;
            int px = t[0x1DF0];
            int py = t[0x1DF1];
            pos[0] = 1000.0f * px + 500.0f;
            pos[1] = 1000.0f * py + 500.0f;
            func_002CEE80(&v, pos);
            func_002D5580(x - 0x18, y + 0x13 + i * 0x18, w + 0x10, &v, k, 4, 0, 1);
        }
    }
}

/* the colour (*col) and name (out) of unit u; 1 = the name was replaced */
//@ func_002D7150 0x2d7150
static int func_002D7150(char *out, PbUnit *u, u8 *col)
{
    u8 c[3];
    int is6;
    int is15;
    u8 k;
    char tmp[0x40];
    c[0] = D_0039C1B0[0];
    c[1] = D_0039C1B0[1];
    c[2] = D_0039C1B0[2];
    switch (stg_cur()) {
    case 6:
        is6 = 1;
        is15 = 0;
        break;
    case 0xF:
        is6 = 0;
        is15 = 1;
        break;
    default:
        is15 = 0;
        is6 = 0;
        break;
    }
    if (u->flags & 0x400000) {
        *col = 2;
        func_00120C98(out, D_00381AAC);
    } else {
        k = u->f79;
        if ((UBaseRec *)u->info - D_004C7850[0] == 0x215) {
            if (is6) {
                *col = 2;
                func_00120C98(out, D_00381AA0);
            } else if (is15) {
                *col = 2;
                func_00120C98(out, D_00381AA4);
            } else {
                *col = c[k];
                func_00120C98(tmp, D_00381AA8);
                func_00120820((u8 *)out, D_0038EC18, tmp);
            }
        } else {
            *col = c[k];
            return 0;
        }
    }
    return 1;
}

/* func_002D7320 / func_002D78C0 (0x5A0 / 0x5C0, VU0; batch 80's parked files, put in by batch 81 once
   func_002D2CF0 was static C): the two unit lists of a side (f180 / n1B8, f198 / n1B9) - a name line
   per unit, then a map marker at the projected target point of each unit (func_002D2CF0, or the
   fixed point D_0038EBC0 / C4 when the cell lies in a stage 3 / 4 rectangle and D_004E2FC3 is set).
   What they needed (docs/notes/batch80.md): func_002D2CF0 STATIC and defined above (&q stays in a1
   across the call), `pp = q;` in both arms, the projection at depth 1 (PB_PROJ; as an inline the
   vu0ApplyMatrix / vu0ScaleVector blocks are called), `if (d || rec.b2) return;`. */
/* D_0058DBA0 as 0x290-byte records (W.f328 = the index), bit 2 of byte 0x283 */
typedef struct {
    u8 pad0[0x283];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 rest : 5;
    u8 pad284[0x290 - 0x284];
} PbRec290;
extern int D_0038EBA0[2][4];    /* .rodata: two screen rectangles x0, y0, x1, y1 */
extern f32 D_0038EBC0[];        /* .rodata */
extern f32 D_0038EBC4[];
/* the stage word (types.h stg_cur with the f4318 member kept in the load) */
static inline int pb_stage(void)
{
    if (D_004E2DC0[0] == 2) {
        return ((GameState *)&D_004DEAB0)->f4318[D_004E2FA8[0] % 5];
    }
    return D_004E2DC8[0];
}
/* cell point p inside one of the two rectangles (stages 3 / 4 only) */
static inline int pb_inrect(f32 *p)
{
    int k;
    if (pb_stage() == 3 || pb_stage() == 4) {
        for (k = 0; k < 2; k++) {
            if (p[0] > D_0038EBA0[k][0] && p[0] < D_0038EBA0[k][2] &&
                p[1] > D_0038EBA0[k][1] && p[1] < D_0038EBA0[k][3]) {
                return 1;
            }
        }
    }
    return 0;
}
static inline int pb_live(u32 fl)
{
    return (fl & 1) && !(fl & 0xC40002);
}
/* func_002CEE80's body at depth 1 (its result unused: the second fabs stays, its compare goes) */
#define PB_PROJ(out, t, pos)                                                            \
    func_001914B0(&t, pos);                                                             \
    vu0CopyVector(&out, &t);                                                            \
    vu0ApplyMatrix(&out, (u8 *)D_0039C4C0 + 0x100, &out);                               \
    vu0ScaleVector(&out, &out, 1.0f / out.w);                                           \
    if (256.0f < fabsf_ee(out.x - 2048.0f) || 112.0f < fabsf_ee(out.y - 2048.0f)) {     \
    }

//@ func_002D7320 0x2d7320
static void func_002D7320(int x, int y, int z, int w, u8 a, int f, PbSide *s, int p2, int d)
{
    char buf[0x80];
    QVec t;
    QVec o;
    f32 q[2];
    f32 p[2];
    u8 col;
    int i;
    if (s->n1B8 <= 0) {
        return;
    }
    for (i = 0; i < s->n1B8; i++) {
        if (s->f180[i] == NULL) {
            break;
        }
        func_0030E9A0(x, y + i * 0x18, z, 0xA0, 0x18, 0x80, f);
        if (func_002D7150(buf, s->f180[i], &col)) {
            PB_COL(col)
            PB_CELL(16.0f, 16.0f)
            func_00146630(buf, x + 0x10, y + 3 + i * 0x18, f, NULL);
            PB_CELL(16.0f, 16.0f)
            PB_COL(5)
        } else {
            func_001B0250(s->f180[i]->info->f0, s->f180[i]->info->f2, x + 0x10, y + 3 + i * 0x18, 0, f,
                          col, 0x80, 16.0f, 16.0f);
        }
    }
    if (d || ((PbRec290 *)D_0058DBA0)[W.f328].b2) {
        return;
    }
    for (i = 0; i < s->n1B8; i++) {
        PbUnit *u = s->f180[i];
        f32 *pp;
        p[0] = 1000.0f * (int)u->f46 + 500.0f;
        p[1] = 1000.0f * (int)u->f47 + 500.0f;
        if (pb_inrect(p) && D_004E2FC3[0]) {
            q[0] = D_0038EBC0[0];
            q[1] = D_0038EBC4[0];
            pp = q;
        } else {
            pp = q;
            func_002D2CF0(u, (PbPt *)pp);
        }
        PB_PROJ(o, t, pp);
        u = s->f180[i];
        if (!(u->flags & 0x400000) && (UBaseRec *)u->info - D_004C7850[0] != 0x215 && (u->flags & 0x40000)) {
            continue;
        }
        if ((u->flags & 0x400000) || pb_live(u->flags)) {
            func_002D5580(x + 8, y + 0x13 + i * 0x18, 0xB0, &o, f, u->f79, 1, 1);
        }
    }
}

//@ func_002D78C0 0x2d78c0
static void func_002D78C0(int x, int y, int z, int w, u8 a, int f, PbSide *s, int p2, int d)
{
    char buf[0x80];
    QVec t;
    QVec o;
    f32 q[2];
    f32 p[2];
    u8 col;
    int i;
    if (s->n1B9 <= 0) {
        return;
    }
    for (i = 0; i < s->n1B9; i++) {
        if (s->f198[i] == NULL) {
            break;
        }
        func_0030E9A0(x, y + i * 0x18, z, 0xA0, 0x18, 0x80, f);
        if (func_002D7150(buf, s->f198[i], &col)) {
            PB_COL(col)
            PB_CELL(16.0f, 16.0f)
            func_00146F10(buf, x + 0x10, y + 3 + i * 0x18, 0x80, 0x10, f, 0);
            PB_CELL(16.0f, 16.0f)
            PB_COL(5)
        } else {
            func_001B0250(s->f198[i]->info->f0, s->f198[i]->info->f2, x + 0x10, y + 3 + i * 0x18, 0, f,
                          col, 0x80, 16.0f, 16.0f);
        }
    }
    if (d || ((PbRec290 *)D_0058DBA0)[W.f328].b2) {
        return;
    }
    for (i = 0; i < s->n1B9; i++) {
        PbUnit *u = s->f198[i];
        f32 *pp;
        p[0] = 1000.0f * (int)u->f46 + 500.0f;
        p[1] = 1000.0f * (int)u->f47 + 500.0f;
        if (pb_inrect(p) && D_004E2FC3[0]) {
            q[0] = D_0038EBC0[0];
            q[1] = D_0038EBC4[0];
            pp = q;
        } else {
            pp = q;
            func_002D2CF0(u, (PbPt *)pp);
        }
        PB_PROJ(o, t, pp);
        u = s->f198[i];
        if (!(u->flags & 0x400000) && (UBaseRec *)u->info - D_004C7850[0] != 0x215 && (u->flags & 0x40000)) {
            continue;
        }
        if (((u->flags & 0x400000) || pb_live(u->flags)) && !(u->f84 & 0x8000)) {
            func_002D5580(x - 0x18, y + 0x13 + i * 0x18, 0xB0, &o, f, u->f79, 0, 1);
        }
    }
}

/* func_002D7E80 (0x1190, batch 87): the unit list of kind k of team t (func_002DA990): the kind's
   window and name (centred by its glyph width; with more than 11 units a wider window and the
   scroll bar func_001A8860), up to 11 name rows from entry p2 - p1 on, the map marker of the
   selected unit p2 (or the "no marker" form), then four icons of the .data table D_0036D550
   ({u, v, texture - 0x3F53}; which icons from the .sdata rows D_0039C1B8 / D_0039C1C0 [p3]) with
   two GS alpha set-ups between them. What it needed (docs/notes/batch87.md): the icon table
   declared (and copied) first, the stage test through types.h stg_cur(), `in = ..; fl = ..;
   if (in && fl)` (the flag's load hoisted above the branch, the result in v1), the arm order
   `func_002D2CF0(u, q); pp = q;`, block locals u / v in the original's load order per icon, and
   the last icon's texture written out twice (no tex local: the address of its row byte is then
   computed once and the record offset kept across the calls). */
/* func_001A8860 (the scroll bar, tu_001A7EA0, asm): types.h (batch 173) */
extern char *D_0037E520[];      /* .rodata string table (another unit's) */
extern char D_0038EBC8[];       /* .rodata format (this unit's, outside the C range) */
extern u8 D_004E2FBE[];         /* .bss: the name id of each kind */
extern u8 D_0039C1B8[6];        /* .sdata templates: icon numbers [3][2] */
extern u8 D_0039C1C0[6];
extern int D_0036D550[];        /* .data template: 4 icons {u, v, texture} */
typedef struct { PbPos p[4]; } PbPos4;
typedef struct { u8 v[3][2]; } PbB6;
/* pb_inrect with the stage word of types.h stg_cur() (D_004E2DC8 rows, not the f4318 member) */
static inline int pb_inrect_s(f32 *p)
{
    int k;
    if (stg_cur() == 3 || stg_cur() == 4) {
        for (k = 0; k < 2; k++) {
            if (p[0] > D_0038EBA0[k][0] && p[0] < D_0038EBA0[k][2] &&
                p[1] > D_0038EBA0[k][1] && p[1] < D_0038EBA0[k][3]) {
                return 1;
            }
        }
    }
    return 0;
}
/* icon j of tb: the texture packet, then RGBAQ / UV / XYZ2 / UV / XYZ2 (rows b + 3 .. b + 0x13) */
#define PB_ICON_TOP(pk, j)                                                              \
    {                                                                                   \
        int tex = tb.p[j].f8 + 0x3F53;                                                  \
        pk = func_00105980(func_00107040(D_004E3078[0], tex), 0);                       \
        pk[3] = func_00107040(D_004E3078[0], tex);                                      \
    }
#define PB_ICON_SET(pk, rgba, u, v, x0, x1)                                             \
    pk[4] = rgba;                                                                       \
    pk[5] = SCE_GS_SET_UV((u) << 4 | 8, (v) << 4 | 8);                                  \
    pk[7] = SCE_GS_SET_UV(((u) + 15) << 4 | 8, ((v) + 15) << 4 | 8);                    \
    pk[6] = SCE_GS_SET_XYZ(PB_X(x0), PB_Y(PB_SY(b + 3)), 0xFFFE);                       \
    pk[8] = SCE_GS_SET_XYZ(PB_X(x1), PB_Y(PB_SY(b + 0x13)), 0xFFFE);
/* u / v read into block locals: the order of the two loads is the original's per icon */
#define PB_ICON_VU(pk, j, rgba, x0, x1)                                                 \
    {                                                                                   \
        int v = tb.p[j].f4;                                                             \
        int u = tb.p[j].f0;                                                             \
        PB_ICON_SET(pk, rgba, u, v, x0, x1)                                             \
    }
#define PB_ICON_UV(pk, j, rgba, x0, x1)                                                 \
    {                                                                                   \
        int u = tb.p[j].f0;                                                             \
        int v = tb.p[j].f4;                                                             \
        PB_ICON_SET(pk, rgba, u, v, x0, x1)                                             \
    }
#define PB_ALPHA(pk, v)                                                                 \
    pk = func_001051D0();                                                               \
    pk[2] = v;                                                                          \
    pk[3] = 0x43;                                                                       \
    func_00105310(pk, e);
#define PB_RGBA(al) SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(al), 0x3F800000)

//@ func_002D7E80 0x2d7e80
static void func_002D7E80(int a, int b, int c, int d, int e, int k, PbTeam *t, u8 p1, u8 p2, u8 p3,
                   int g)
{
    int cnt;
    int n;
    int w;
    int ox;
    int col;
    int i;
    u8 big;
    u8 r;
    u8 al;
    u64 *pk;
    PbUnit *u;
    PbPos4 tb = *(PbPos4 *)D_0036D550;
    PbB6 sa = *(PbB6 *)D_0039C1B8;
    PbB6 sb = *(PbB6 *)D_0039C1C0;
    f32 q[2];
    QVec o;
    char buf[0x80];
    f32 p[2];
    cnt = t->f0[k];
    if (cnt < 0xB) {
        n = cnt;
    } else {
        n = 0xB;
    }
    big = cnt >= 0xC;
    if (big) {
        func_001A8860(a + 0xA8, b + 0x1B, c, 0x10, 0x100, (u8)g, cnt, 0xB, p2 - p1, e);
    }
    if (D_004E2FBE[k] + 0x297 >= 0x2C8) {
        w = 0;
    } else {
        w = 16.0f * D_00361E88[0][D_004E2FBE[k] + 0x297] / 20.0f;
    }
    if (big) {
        ox = 0x60 - w / 2;
    } else {
        ox = 0x58 - w / 2;
    }
    if (big) {
        func_0030E9A0(a, b, c, 0xC0, 0x18, 0x80, e);
    } else {
        func_0030E9A0(a, b, c, 0xB0, 0x18, 0x80, e);
    }
    switch (k) {
    case 0:
        col = 3;
        break;
    case 1:
        col = 1;
        break;
    case 2:
        col = 4;
        break;
    }
    func_001B0B10(D_004E2FBE[k], a + ox, b + 4, c, e, col, 0x80, 16.0f, 16.0f);
    for (i = 0; i < n; i++) {
        int y = b + (i + 1) * 0x18;
        func_0030E9A0(a + 8, y, c, 0xA0, 0x18, 0x80, e);
        u = t->f180[k][p2 - p1 + i];
        func_001B0250(u->info->f0, u->info->f2, a + 0x18, y + 3, c, e, 6, 0x80, 16.0f, 16.0f);
    }
    u = t->f180[k][p2];
    if ((u->f84 & 0x8000) || ((PbRec290 *)D_0058DBA0)[W.f328].b2 ||
        ((u->flags & 0x2000000) && k != 0)) {
        func_002D5580(a + 0x10, b + 0x13 + (p1 + 1) * 0x18, 0x90, NULL, e, k, 1, 0);
    } else {
        f32 *pp;
        int in;
        int fl;
        p[0] = 1000.0f * (int)u->f46 + 500.0f;
        p[1] = 1000.0f * (int)u->f47 + 500.0f;
        in = pb_inrect_s(p);
        fl = D_004E2FC3[0];
        if (in && fl) {
            q[0] = D_0038EBC0[0];
            q[1] = D_0038EBC4[0];
            pp = q;
        } else {
            func_002D2CF0(u, (PbPt *)q);
            pp = q;
        }
        func_00120820((u8 *)buf, D_0038EBC8, D_0037E520[t->f180[k][p2]->info->f0],
                      D_0037E520[t->f180[k][p2]->info->f2]);
        func_002CEE80(&o, pp);
        func_002D5580(a + 0x10, b + 0x13 + (p1 + 1) * 0x18, 0xB0, &o, e, k, 1, 1);
    }
    r = func_0030C1B0(W.f30C);
    PB_ICON_TOP(pk, sa.v[(u8)p3][0])
    PB_ICON_VU(pk, sa.v[(u8)p3][0], PB_RGBA((u8)g), a + 8, a + 0x18)
    func_00105A20(pk, e);
    al = (u8)p3 == 1 ? 0x80 : r;
    PB_ALPHA(pk, 0x48)
    PB_ICON_TOP(pk, sb.v[(u8)p3][0])
    PB_ICON_UV(pk, sb.v[(u8)p3][0], PB_RGBA(al), a + 8, a + 0x18)
    func_00105A20(pk, e);
    PB_ALPHA(pk, 0x44 | ((u64)0x80 << 32))
    PB_ICON_TOP(pk, sa.v[(u8)p3][1])
    if (big) {
        PB_ICON_VU(pk, sa.v[(u8)p3][1], PB_RGBA((u8)g), a + 0xA8, a + 0xB8)
    } else {
        PB_ICON_VU(pk, sa.v[(u8)p3][1], PB_RGBA((u8)g), a + 0x98, a + 0xA8)
    }
    func_00105A20(pk, e);
    al = (u8)p3 == 2 ? 0x80 : r;
    PB_ALPHA(pk, 0x48)
    pk = func_00105980(func_00107040(D_004E3078[0], tb.p[sb.v[(u8)p3][1]].f8 + 0x3F53), 0);
    pk[3] = func_00107040(D_004E3078[0], tb.p[sb.v[(u8)p3][1]].f8 + 0x3F53);
    if (big) {
        PB_ICON_VU(pk, sb.v[(u8)p3][1], PB_RGBA(al), a + 0xA8, a + 0xB8)
    } else {
        PB_ICON_VU(pk, sb.v[(u8)p3][1], PB_RGBA(al), a + 0x98, a + 0xA8)
    }
    func_00105A20(pk, e);
    PB_ALPHA(pk, 0x44 | ((u64)0x80 << 32))
}

/* unit u's info panel (func_002DA990): window, the unit's portrait (parts object, icon 0x23 for
   records 0x239..0x23B), name, three labels; up to three entries info->f22[i] (< 0x28) with their
   level f25[i] - left out when the table says 3, the level is 3 or more, b is set and
   D_004E18C5 <= 1 - each with a mark (texture 0x3F7F) when the chara's fC5[id] (bit 7 masked)
   reaches the level; the bar of func_002D21C0 (f1D less 0 / 1 / 2 by f10 for records below
   0x26, minus 7, clamped to 1..8) and the value v as 88 * v / 1000 */
//@ func_002D9010 0x2d9010
static void func_002D9010(int p, int b, PbUnit *u, int v, int x, int y, int z)
{
    PbPos t = *(PbPos *)D_0036D580;
    PbI2x3 o = *(PbI2x3 *)D_0036D590;
    int ch = PGS->pl[p].chara;
    int i;
    int n;
    u32 idx;
    u8 c;
    CpObj *ob;
    if (u == NULL) {
        return;
    }
    func_0030DBC0(x, y, 0, 0xE8, 0x94, 0x80, z);
    idx = u->info - (PbUInfo *)D_004C7850[0];
    c = u->info->f06;
    if (idx >= 0x239 && idx < 0x23C) {
        c = 0x23;
    }
    ob = func_001AEA40(x - 8, y - 0x1A, 0, 0x3C, 0x44, 0x80, 0, 1);
    func_001AF1F0(ob, c, 1);
    func_001AF930(ob, 0);
    func_001B0250(u->info->f0, u->info->f2, x + 0x38, y + 0x12, 0, z, 6, 0x80, 20.0f, 20.0f);
    for (i = 0; i < 3; i++) {
        func_0031DC50((&t.f0)[i], x + o.p[i].v[0], y + o.p[i].v[1], 0, z, 0x80);
    }
    for (i = 0, n = 0; i < 3; i++) {
        int id = u->info->f22[i];
        u8 lv = u->info->f25[i];
        if (id >= 0x28) {
            continue;
        }
        {
            u8 *s = D_00378680 + id * 8;
            if (s[0x1B9D] == 3 && lv >= 3 && b != 0 && D_004E18C5[0] <= 1) {
                continue;
            }
        }
        func_0031B090(x + 0x54, y + 0x52 + n * 0x14, 0, 0x70, 0x12, 0x80, 0x80, z, id, lv);
        if ((u8)(PGS->chara[ch].fC5[id] & ~0x80) >= lv) {
            u64 *q = func_00105980(func_00107040(D_004E3078[0], 0x3F7F), 0);
            q[3] = func_00107040(D_004E3078[0], 0x3F7F);
            q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            q[5] = SCE_GS_SET_UV(0x1908, 0x1508);
            q[7] = SCE_GS_SET_UV(0x1A08, 0x1608);
            q[6] = SCE_GS_SET_XYZ(PB_X(x + 0xC6), PB_Y(PB_SY(y + 0x53 + n * 0x14)), 0xFFFE);
            q[8] = SCE_GS_SET_XYZ(PB_X(x + 0xD6), PB_Y(PB_SY(y + 0x63 + n * 0x14)), 0xFFFE);
            func_00105A20(q, z);
        }
        n++;
    }
    {
        PbUInfo *f = u->info;
        int m;
        int k;
        if ((u32)(f - (PbUInfo *)D_004C7850[0]) < 0x26) {
            if (f->f10 >= 0x35) {
                m = 0;
            } else if (f->f10 >= 0x32) {
                m = 1;
            } else {
                m = 2;
            }
        } else {
            m = 0;
        }
        k = f->f1D - m - 7;
        func_002D21C0(x + 0x54, y + 0x2E, 0x10, 0x10, MIN(PB_MAX1(k), 8), z);
    }
    func_001ADF40(x + 0x54, y + 0x44, 0, 9, 0x60, (int)(88.0f * (f32)v / 1000.0f), z, 1.0f);
}

/* unit u's panel: window, portrait, name, four values with their numbers */
//@ func_002D9660 0x2d9660
static void func_002D9660(int p, PbUnit *u, int unused, int x, int y, int k)
{
    int ch = PGS->pl[p].chara;
    CpObj *o;
    int i;
    u8 f;
    int c;
    u8 buf[0x80];
    if (u == NULL) {
        return;
    }
    func_0030DBC0(x, y, 0, 0xE0, 0x7C, 0x80, k);
    f = u->info->f06;
    o = func_001AEA40(x - 0xC, y - 0x1E, 0, 0x3C, 0x44, 0x80, 0, 1);
    func_001AF1F0(o, f, 1);
    func_001AF930(o, 0);
    func_001B0250(u->info->f0, u->info->f2, x + 0x34, y + 0x12, 0, k, 6, 0x80, 20.0f, 20.0f);
    for (i = 0; i < 4; i++) {
        func_0031DC50(i, x + 0x10, y + 0x2E + i * 0x12, 0, k, 0x80);
    }
    for (i = 0; i < 4; i++) {
        f32 v = func_00310BC0(ch, i);
        func_001ADFA0(x + 0x44, y + 0x32 + i * 0x12, 0, i + 5, 0, 0x60, 0, v, 0.0f, 1.0f);
        c = func_00311B60(ch, i) ? 1 : 6;
        func_00120820(buf, D_0038EC10, func_00310510(ch, i));
        func_0030B610(buf, x + 0xCE, y + 0x2F + i * 0x12, k, 0, c, 14.0f);
    }
}

//@ func_002D9870 0x2d9870
void func_002D9870(CpBuf *pk, u8 *sel, PbList *l, PbTeam *t, int *off)
{
    u8 a;
    s16 r[4];
    u32 c;
    u8 n;
    u8 b;
    if (l->n > 0) {
        int d = !func_001B4EF0(PL(3), r, &a, 0, 1.0f);
        func_002D6F20(r[0], r[1], 0, r[2], a, 0, l, sel[0], d);
    }
    c = W.cnt;
    n = MIN(c / 2 + 1, 5);
    if (c < 0x14) {
        W.cnt++;
    }
    b = func_0030C1B0(W.f30C);
    if (D_004E2F70[0] & 2) {
        a = off[0] ? 0 : b;
        func_0030C330(-0x3C, D_0036D1B0[sel[0]].f4 - 2, 0x100, 0x1C, 0, 0x9E,
                      D_0036D1B0[sel[0]].f4, 0, a);
        a = off[1] ? 0 : b;
        func_0030C330(-0x3C, D_0036D1B0[sel[1]].f4 - 2, 0x100, 0x1C, 1, 0xBE,
                      D_0036D1B0[sel[1]].f4, 0, a);
    } else {
        func_0030CD00(-0x3C, D_0036D1B0[sel[0]].f4 - 2, 0x100, 0x1C, 0, b);
    }
    func_002D4CE0(pk, D_0036D1B0, n, sel, 0);
    func_001B4EF0(PL(5), r, &a, 0, 1.0f);
    func_002CFE10(r[0], r[1], 0, 0, a);
    func_001B4EF0(PL(4), r, &a, 0, 1.0f);
    func_002D0970(r[0], r[1], 0, 0, a, t);
    func_001B4EF0(PL(6), r, &a, 0, 1.0f);
    func_002D0070(r[0], r[1], 0);
}

//@ func_002D9B60 0x2d9b60
void func_002D9B60(CpBuf *pk, PbFiles *f, void *p2, u8 k, int p, u8 *p5)
{
    u8 n;
    int ch = PGS->pl[p].chara;
    u8 a;
    s16 r[4];
    u32 c;
    int d;
    c = W.cnt;
    n = MIN(c / 2 + 1, 4);
    if (c < 0x12) {
        W.cnt++;
        W.done = 1;
    } else {
        W.done = 0;
    }
    a = func_0030C1B0(W.f30C);
    func_0030CD00(-0x3C, D_0036D1F0[k].f4 - 2, 0x100, 0x1C, 0, a);
    func_002D5160(pk, D_0036D1F0, n, k, 0);
    d = !func_001B4EF0(PL(11), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_002D6170(pk, f->f0[p], f->f8[p], f->f10[p], r[0], r[1], 0, ch);
    d = !func_001B4EF0(PL(12), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_002D6610(pk, f->f18[p], f->f38, (int)p2, r[0], r[1], 0, p, (int)p5);
}

//@ func_002D9DA0 0x2d9da0
static void func_002D9DA0(int x, int y, int z, int w, int h, int k, u8 a, u8 sel, int skip)
{
    int i;
    func_0030DBC0(x, y, z, w, h, a, k);
    if (skip != 0) {
        return;
    }
    func_0030F810(x + 0x18, y + 0x20 + sel * 20, z, 0x60, 0x10, 0x80, k);
    func_0031DD70(0x30, x + 0x20, y + 0xC, 0, -1, -1, k, 0x80);
    for (i = 0; i < 11; i++) {
        func_0031DD70(i + 0x25, x + 0x20, y + 0x20 + i * 0x14, 0, -1, -1, k, 0x80);
    }
}

/* player p's character list: the records slide in one per two frames (W.list), the selected
   one (fC4) and the cursor cur marked, then the cursor's record, then (b != 0xFF) the menu */
//@ func_002D9EA0 0x2d9ea0
void func_002D9EA0(CpBuf *pk, void **tb, u8 cur, u8 b, int p)
{
    GsPlayer *pl = &PGS->pl[p];
    u8 a;
    s16 r[4];
    PbItem it;
    int ch;
    u8 sel;
    u8 n;
    u32 cnt;
    u8 m;
    int i;
    int d;
    int c;
    W.done = 0;
    ch = pl->chara;
    sel = PGS->chara[ch].fC4;
    for (n = 0; n < 8; n++) {
        it = *(PbItem *)(n * 0x13 + (u32)&PGS->chara[ch] + 0x2C);
        if (it.id > 0x7E) {
            break;
        }
    }
    cnt = W.cnt;
    m = cnt >> 1;
    if (m < n) {
        W.cnt = cnt + 1;
    }
    for (i = 0; i < m; i++) {
        it = PGS->chara[pl->chara].f2C[i];
        if (it.id > 0x7E) {
            break;
        }
        {
            int b1 = i == cur;
            int b0 = i == sel;
            d = !func_001B4EF0(&W.list[i], r, &a, 0, 1.0f);
            W.done = d || W.done;
            func_003165C0(pk, tb, r[0], r[1], 0xF0, 0x18, 0, &it, b0, b1);
        }
    }
    d = !func_001B4EF0(PL(24), r, &a, 0, 1.0f);
    W.done = d || W.done;
    ch = pl->chara;
    c = cur;
    it = PGS->chara[ch].f2C[c];
    func_00316A80(pk, tb, r[0], r[1], 0, &it, c == sel);
    if (b != 0xFF) {
        d = !func_001B4EF0(PL(13), r, &a, 0, 1.0f);
        W.done = d || W.done;
        func_002D9DA0(r[0], r[1], 0, r[2], r[3], 0, a, b, d);
    }
}

//@ func_002DA280 0x2da280
void func_002DA280(int ch, u8 side)
{
    u8 a;
    s16 r[4];
    int d;
    d = !func_001B4EF0(PL(34), r, &a, 0, 1.0f);
    W.done = d;
    func_00315AF0(r[0], r[1], 0, r[2], r[3], a, 0, side, ch, d);
    d = !func_001B4EF0(PL(33), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_00316210(r[0], r[1], 0, r[2], r[3], a, 0, side, ch, d);
    d = !func_001B4EF0(PL(35), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_00315430(r[0], r[1], r[2], r[3], a, 0, ch, side, d);
}

//@ func_002DA3F0 0x2da3f0
void func_002DA3F0(int x, int y, u8 cur, int pl, PbSel *s)
{
    u8 a;
    s16 r[4];
    u32 c;
    u8 n;
    int i;
    int d;
    W.done = 0;
    c = W.cnt;
    n = c >> 1;
    if (n < s->n) {
        W.cnt = c + 1;
    }
    for (i = 0; i < n; i++) {
        int b1 = i == cur;
        int b0 = i == s->sel[pl];
        d = !func_001B4EF0(&W.list[i], r, &a, 0, 1.0f);
        W.done = d || W.done;
        func_00317C40(x, y, 0, r[0], r[1], 0, 0xF8, 0x18, 0x80, 0, s->id[i], b0, b1);
    }
    d = !func_001B4EF0(PL(26), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_00317F30(x, y, 0, r[0], r[1], 0, s->id[cur], cur == s->sel[pl]);
}

/* id is player pl's own (the 0x43D0 word): through an int parameter the compare keeps the
   original's `xor rd, id, word` operand order (written in place it is `xor rd, word, id`) */
static inline int pb_mine(int id, int pl)
{
    return id == PGS->f43D0[pl].f0;
}

//@ func_002DA5F0 0x2da5f0
void func_002DA5F0(int x, int *y, u8 cur, int pl, PbList *l)
{
    u8 a;
    s16 r[4];
    u32 c;
    u8 n;
    int i;
    int d;
    W.done = 0;
    c = W.cnt;
    n = c >> 1;
    if (n < l->n) {
        W.cnt = c + 1;
    }
    for (i = 0; i < n; i++) {
        int b1 = i == cur;
        int b0 = pb_mine(l->id[i], pl);
        d = !func_001B4EF0(&W.list[i], r, &a, 0, 1.0f);
        W.done = d || W.done;
        func_00317150(x, y[i], r[0], r[1], 0, 0xE0, 0x18, 0x80, 0, l->id[i], b0, b1);
    }
    d = !func_001B4EF0(PL(25), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_00317440(x, y[cur], r[0], r[1], 0, l->id[cur], pb_mine(l->id[cur], pl));
}

//@ func_002DA820 0x2da820
void func_002DA820(PbSide *s, void *unused, int p2)
{
    u8 a;
    s16 r[4];
    int d;
    d = !func_001B4EF0(PL(30), r, &a, 0, 1.0f);
    W.done = d;
    func_002D7320(r[0], r[1], 0, r[2], a, 0, s, p2, d);
    d = !func_001B4EF0(PL(31), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_002D78C0(r[0], r[1], 0, r[2], a, 0, s, p2, d);
    d = !func_001B4EF0(PL(29), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_002D6CB0(s, r[0], r[1], 0, r[2], r[3], 0, a, d);
}

//@ func_002DA990 0x2da990
void func_002DA990(int p0, u8 p1, u8 p2, u8 p3, int p4, PbTeam *t)
{
    int k;
    PbUnit *u;
    W.done = 0;
    func_002D7E80(0, 0x3C, 0, 0x98, 0, t->f461[p4], t, p1, p2, p3, 0x80);
    k = t->f461[p4];
    u = t->f180[k][p2];
    if (u->flags & 0x30) {
        func_002D9660(p0, u, t->f18[k][p2], 0x114, 0xDE, 0);
    } else {
        func_002D9010(p0, (u8)k, u, t->f18[(u8)k][p2], 0x110, 0xBA, 0);
    }
}

/* func_002DAAA0 (batch 97, from batch 96's fix file): the u8 t is reused - first the level, then
   the row byte, which is t's later web (batch 96's register numbering rule). */
//@ func_002DAAA0 0x2daaa0
void func_002DAAA0(int i)
{
    int kind;
    u8 lv;
    u8 *row;
    u8 t;
    t = PGS->chara[i].f28 / 3;
    lv = t > 6 ? 6 : t;
    W.done = 0;
    row = D_00378680 + i * 32;
    t = row[0x1551];
    switch (t) {
    case 1: {
        int c = D_0038E990[lv];
        if (c < 10) {
            func_0031A050(0, 0, c, 0, 0, 0x80);
            kind = 0;
        } else {
            func_0031A050(0, 0, c, 0, 1, 0x80);
            kind = 1;
        }
        func_00318DB0(0, 0, 0, 0x80, lv);
        break;
    }
    case 0:
        func_0031A050(0, 0, D_0038E997[lv], 0, 2, 0x80);
        func_00319220(0, 0, 0, 0x80, lv);
        kind = 2;
        break;
    case 2:
        func_0031A050(0, 0, D_0038E99E[lv], 0, 3, 0x80);
        func_00319710(0, 0, 0, 0x80, lv);
        kind = 3;
        break;
    }
    {
        int j;
        for (j = 0; j < 4; j++) {
            func_0031DC50(j + 0x1D, D_0036D100[kind][j][0], D_0036D100[kind][j][1], 0, 0, 0x80);
        }
    }
    func_0031A8D0(0, 0, 0x80, 0, i, kind);
    func_00318B50(0xE0, 0x38, 0, 0x80, 0, t);
}

//@ func_002DAD00 0x2dad00
void func_002DAD00(CpBuf *pk, CpBuf *b, u8 k)
{
    u8 a;
    s16 r[4];
    PbPos3 tb = *(PbPos3 *)D_0036D5B0;
    PbSt *st = &((PbTblSt *)D_00378680)->st[D_004E2FC4[0]];
    u32 c;
    u8 n;
    int d;
    int id;
    c = W.cnt;
    n = MIN(c / 2 + 1, 3);
    if (c < 0x10) {
        W.cnt++;
        W.done = 1;
    } else {
        W.done = 0;
    }
    a = func_0030C1B0(W.f30C);
    func_0030CD00(-0x3C, tb.p[k].f4 - 2, 0x100, 0x1C, 0, a);
    func_002D5160(pk, tb.p, n, k, 0);
    func_001B4EF0(PL(5), r, &a, 0, 1.0f);
    func_002CFE10(r[0], r[1], 0, 0, a);
    d = !func_001B4EF0(PL(27), r, &a, 0, 1.0f);
    id = st->f4;
    W.done = d;
    func_001B1890(b, id, r[0] - 0x18, r[1], 0, -1, -1, 0x80, 0, 0);
    d = !func_001B4EF0(PL(28), r, &a, 0, 1.0f);
    W.done = d;
    func_002DB610(r[0], r[1], 0, r[2], r[3], 0, a, d);
}

/* player p's info panel: window, the selected record's icon (a[id % 4]) and name, the player's
   own item (b[...], name through func_0019D260), two labels */
//@ func_002DAF80 0x2daf80
static void func_002DAF80(CpBuf *pk, void **a, void **b, int x, int y, int k, int p)
{
    PbPos t = *(PbPos *)D_0036D5D8;
    u8 buf[0x80];
    PbItem it;
    int ch = PGS->pl[p].chara;
    int c;
    int m;
    int i;
    func_0030DBC0(x, y, 0, 0x116, 0x60, 0x80, k);
    func_00310390(x, y + 0x2F, 0, 0x116, 8, 0x80, k);
    it = PGS->chara[ch].f2C[PGS->chara[ch].fC4];
    c = it.id;
    m = c % 4;
    func_00313070(a[(u8)m], x + 0xD4, y + 4, 0, 0x34, 0x28, k, 0x80);
    if ((u8)m >= 3) {
        func_0030B750(D_0037F7F0[c], x + 0x56, y + 8, 0x64, k, 0, 16.0f);
    } else {
        PB_COL(6)
        PB_CELL(16.0f, 16.0f)
        func_00146630(D_0037F7F0[c], x + 0x56, y + 8, k, 0);
        PB_CELL(16.0f, 16.0f)
        PB_COL(5)
    }
    {
        PbMine *q = &PGS->f43D0[p];
        if (q->f0 < 0x36) {
            func_00313070(b[func_002CDB80(p)], x + 0xDD, y + 0x32, 0, 0x23, 0x28, k, 0x80);
            {
                u8 *s = D_00378680 + q->f0 * 12;
                if (s[0x1891] >= 5) {
                    func_0030B750(func_0019D260(buf, q->f0), x + 0x56, y + 0x34, 0x64, k, 0, 16.0f);
                } else {
                    PB_COL(6)
                    PB_CELL(16.0f, 16.0f)
                    func_00146630(func_0019D260(buf, q->f0), x + 0x56, y + 0x34, k, 0);
                    PB_CELL(16.0f, 16.0f)
                    PB_COL(5)
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        func_0031DC50((&t.f0)[i], x + 0x10, y + 8 + i * 0x2C, 0, k, 0x80);
    }
}

//@ func_002DB390 0x2db390
void func_002DB390(CpBuf *pk, PbFiles *f, u8 k, int p)
{
    u8 n;
    u8 a;
    s16 r[4];
    PbPos3 tb = *(PbPos3 *)D_0036D5F0;
    int ch = PGS->pl[p].chara;
    u32 c;
    int d;
    c = W.cnt;
    n = MIN(c / 2 + 1, 3);
    if (c < 0x10) {
        W.cnt++;
        W.done = 1;
    } else {
        W.done = 0;
    }
    a = func_0030C1B0(W.f30C);
    func_0030CD00(-0x3C, D_0036D1F0[k].f4 - 2, 0x100, 0x1C, 0, a);
    func_002D5160(pk, tb.p, n, k, 0);
    d = !func_001B4EF0(PL(11), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_002D6170(pk, f->f0[p], f->f8[p], f->f10[p], r[0], r[1], 0, ch);
    d = !func_001B4EF0(PL(12), r, &a, 0, 1.0f);
    W.done = d || W.done;
    func_002DAF80(pk, f->f18[p], f->f38, r[0], r[1], 0, p);
}

//@ func_002DB610 0x2db610
static void func_002DB610(int x, int y, int z, int w, int h, int k, u8 alpha, int skip)
{
    u8 buf[0x200];
    func_0030DBC0(x, y, z, w, h, alpha, k);
    if (skip) {
        return;
    }
    func_0031DC50(0x19, x + 0x10, y + 8, z, k, 0x80);
    func_00120820(buf, D_0038EC10, func_00323850(D_004E2FA8[0], D_004E2FC4[0]));
    func_0030B610(buf, x + 0xE0, y + 8, k, 0, 6, 16.0f);
    func_0031DC50(0x1B, x + 0xE0, y + 8, z, k, 0x80);
    func_0031DC50(0x1A, x + 0x10, y + 0x20, z, k, 0x80);
    func_00120820(buf, D_0038EC10, func_003238C0(D_004E2FA8[0], D_004E2FC4[0]));
    func_0030B610(buf, x + 0xE0, y + 0x1C, k, 0, 6, 16.0f);
    func_0031DC50(0x1B, x + 0xE0, y + 0x1C, z, k, 0x80);
    func_00310390(x, y + 0x35, z, 0x100, 8, alpha, k);
    func_001475B0(D_00397810[D_004E2FC4[0]], buf, w - 0x20, 0, 0);
    PB_COL(6)
    PB_CELL(16.0f, 16.0f)
    func_00146630(buf, x + 0x10, y + 0x3C, k, 0);
    PB_CELL(16.0f, 16.0f)
    PB_COL(5)
}

//@ func_002DB870 0x2db870
void func_002DB870(void)
{
    u8 a;
    s16 r[4];
    int d;
    d = !func_001B4EF0(PL(28), r, &a, 0, 1.0f);
    W.done = d;
    func_002DB610(r[0], r[1], 0, r[2], r[3], 0, a, d);
}
