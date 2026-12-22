/* tu_0030BFF0: one source file 0x30BFF0-0x31DD00 (111 functions). Batch 219 joined the file map's
   rows tu_0030BFF0 .. tu_00310000 (0x30BFF0-0x310490, 31 functions; batch 218's staging file,
   docs/notes/batch218.md) to the unit tu_00310490 (0x310490-0x31D9C0), which was this file's
   name until then. Before that, batch 213 joined the file map's rows tu_00310490, tu_00312030,
   tu_003126C0 and tu_00312BE0 (27 functions; batch 212's staging file) to the unit tu_00313FD0
   (51 functions; batch 203 had joined the rows tu_00313FD0, tu_00314CC0, tu_00315070 and
   tu_00315390) - docs/notes/batch202.md and batch212.md, "Unit boundary". Batch 245 joined the
   file map's row tu_0031D9C0 (0x31D9C0-0x31DD00, 2 functions; batch 246's staging file) as the
   tail: func_0031DC50 draws icon 0x3F6D of the same pack the windows use, with the same sprite
   form (T315_PX / PY / SY).
   .data 0x36DFE0-0x36E280, .rodata 0x398410-0x398B80 (0x398940-0x398B80: the icon table
   D_00398940 of func_0031D9C0, still asm data), .sdata 0x39C290-0x39C2A0, .bss
   0x5EC590-0x5EC5DC (map). All 111 functions are C (func_00315430 last, batch 313).

   Data from C (batch 213): the .rodata 0x398410-0x3986B0 - the ten jump tables of func_00310510
   .. 0x311CD0, the glyph table D_003985F0 and the four short strings (defined above
   func_00313FD0, at their place in the source order), func_00315240's jump table - and the
   .sdata initialiser template 0x39C294 of func_003126C0. Batch 219: the .data 0x36E160-0x36E1A0
   (the button set-up's two tables D_0036E160 / D_0036E180) and the .sdata colour D_0039C290 in
   front of that template (.sdata 0x39C290-0x39C298), defined below. Everything else is extern.

   The first part (0x30BFF0-0x310490, batch 218): a player's pad set-up (the button of an action,
   its icon and its glyph string), three "blink" objects in .bss (an alpha that moves between two
   bounds; D_005EC590 / 0x5EC5A8 / 0x5EC5C0), and the windows / cursor frames of the menus as GS
   sprite packets of texture-pack images (0x3F5A .. 0x3F62, 0x3F77): one sprite, three slices
   (two ends and a stretched middle), nine slices, three gouraud quads, mostly drawn once at a
   fixed alpha and once more with the blink alpha in additive mode (ALPHA 0x48 / 0x44). The
   slices go through the inline helpers tbf_sl / tbf_slc / tbf_g4 (written out, the `or`s of some
   positions swap their operands). func_0030BFF0 must be static (its caller keeps t-registers
   across the call only then); the other static ones match global too.

   The part from 0x310490 (batch 212): a character's / an officer's ten values by index
   (0..7 the eight stats with their item bonuses, 8 the experience, 9 the level; as words, as
   floats scaled to the bars' maximum, as "reached the limit" tests against the .rodata rows at
   D_00378680 + 0x340 / + 0xD40), the player's item list (func_00311E40) and the two shop lists;
   then GS packet functions of the result pages (a frame of 0x1C-byte parts, the pack-image
   sprite with a colour, the quad's XYZ / UV / RGBAQ words - the twins of im_manager.c's
   func_00223760 / im_uv -, texture sprites like cmnparts.c's func_001B0E20, a thick line).

   The part from 0x315390 on (the old tu_00315390, batch 194, written from scratch; boundary:
   docs/notes/batch194.md, "Unit boundary"):

   The item / character panels of the pre-battle and post-battle screens (ScenePreBattle.c,
   tu_002BBF00.c, tu_002C2160.c, tu_002ED2E0.c, tu_002F9D10.c, SceneMugenSel.c call them):
   name plates, level digits, rank pages, the character list records. all 33 functions in C:
   all under 0x400 bytes plus func_00317F30 / func_00318DB0, then func_00319220 / 0x319710
   (batch 197) and func_00315AF0 / func_00317500 (batch 199),
   func_0031AA60 (batch 203), func_0031B3D0 (batch 320), func_00315430 (batch 313). */

#include "common.h"
#define func_0031DC50 t315_func_0031DC50_u8  /* types.h says u8 alpha; func_00316210 passes an
                                                  int alpha unmasked (docs/notes/batch194.md) */
#include "types.h"          /* D_004DEAB0, D_004E2FA8, D_00378680, D_00388EC0, D_0037FAE0,
                               D_004E3078, func_001051D0 / 0x105310 / 0x105980 / 0x105A20,
                               func_00107040, func_0031DC50, func_0019D310 / 0x19D340,
                               func_0030E9A0 / 0x30EE30 / 0x30F700 */
#include "macros.h"
#include "tu_0030B0B0.h"  /* batch 257 */
#include "vu0.h"            /* vu0FTOI4Vector (func_00312BE0 / 0x312F30) */
#include "cmnparts.h"       /* CpBuf, func_001B1890, func_001B15B0, func_001B0250 / 0x1B03C0 */
#include "font.h"           /* D_0047C0A4 .. D_0047C0C4, func_00146F10 */
#include "BriefingCmnParts.h" /* func_0031DD70 */
#include "sc_ubase.h"       /* D_004C7850 */
#include "SeManager.h"      /* func_00244890 */
#include "tu_0030BFF0.h"    /* T310Pl / T310Val / TbfBlink / T310Vtx, what other units call (checked
                               against its header) */
#include "tu_001AABA0.h"    /* the button icons' draw functions of D_0036E160 */
#undef func_0031DC50
void func_0031DC50(int i, int x, int y, int z, int k, int alpha);   /* defined at the end (batch 245) */

/* ---- types ---- */

/* a player's pad set-up (StateConfig.c PadRec, tu_001A1EB0.c T1APad): the button of each
   action */
typedef struct {
    u8 key[0x11];       /* 0x00 */
    u8 fl;              /* 0x11 */
} TbfPad; /* 0x12 */
typedef struct {
    u8 head[0x2E1C];
    TbfPad pad[2];      /* 0x2E1C */
} TbfGsPad;
#define TBF_PAD ((TbfGsPad *)&D_004DEAB0)

/* the counter of func_0030BFF0's search: an enum keeps the loop's constant-init guard and its
   recomputed access (guide §6 "Loop pragmas as plain C" (A)) */
typedef enum { TBF_I0 } TbfIdx;

/* a blink: the alpha a moves by (hi - lo) / 30 per step between lo and hi (func_0030C1B0; the
   typedef is in tu_0030BFF0.h) */
struct TbfBlink {
    f32 t;              /* 0x00 */
    u8 a;               /* 0x04 the alpha */
    u8 hi;              /* 0x05 */
    u8 lo;              /* 0x06 */
    u8 pad7;
    int dir;            /* 0x08 1 = up */
    int hold;           /* 0x0C nonzero = stopped */
    u8 pad10[8];
}; /* 0x18 */

/* the file's .bss 0x5EC590-0x5EC5D8 (the map's row tu_0030C0C0; D_005EC5D8 after it is a global
   of its own): the three blinks */
typedef struct {
    TbfBlink bl[3];     /* 0x00 D_005EC590 / 0x18 D_005EC5A8 / 0x30 D_005EC5C0 */
} TbfBss;

/* a record of the shared .rodata icon table D_003983F0 (ScenePreBattle.c PbPos, tu_002BBF00.c
   TbPos): the corner u, v and the texture - 0x3F53 */
typedef struct {
    int f0;
    int f4;
    int f8;
} TbfIcon; /* 0x0C */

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

/* the ten values of a character / an officer: level, experience, the eight stats (the typedef is
   in tu_0030BFF0.h) */
struct T310Val {
    int lv;         /* 0x00 level */
    int exp;        /* 0x04 */
    u32 st[8];      /* 0x08 */
}; /* 0x28 */

/* a player's item list (StatePreBattle.c SpbPl, StatePostBattle.c SpoPl, StateShop.c ShopPl;
   the typedef is in tu_0030BFF0.h) */
struct T310Pl {
    GcItem r[8];    /* 0x00 */
    u8 n;           /* 0x98 items in use */
    u8 sel;         /* 0x99 */
};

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

/* a line end for func_00313BB0: position and colour (tu_002F9D10.c's T2F9Vtx; the typedef is in
   tu_0030BFF0.h) */
struct T310Vtx {
    int x, y, z;
    u8 c[4];
};

/* GS 12.4 coordinates (im_manager.c's ImIVec) */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T310IVec;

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

/* ---- data (extern; the .rodata 0x398410-0x3986B0 and the .sdata template 0x39C294 come from
   this file: the jump tables, D_003985F0 and the four short strings are defined above
   func_00313FD0) ---- */

extern TbfIcon D_003983F0[];        /* .rodata the shared icon table (another unit's; 6 users) */

extern TbfBss D_005EC590;           /* .bss the blinks */
/* the buttons' glyph strings (8 apart in the map's tu_00300360 .rodata row, before the shared
   icon table D_003983F0: they stay asm data) */
extern char D_003983B0[], D_003983B8[], D_003983C0[], D_003983C8[], D_003983D0[], D_003983D8[],
    D_003983E0[], D_003983E8[];

/* ---- data defined here (batch 219; only func_0030C040 / 0x30C090 / 0x30DBC0 / 0x30E9A0 read
   them): the .data 0x36E160-0x36E1A0 and the .sdata colour 0x39C290, in front of
   func_003126C0's initialiser template at 0x39C294 ---- */

/* the button icons' draw functions (tu_001AABA0.c) */
void (*D_0036E160[8])(int x, int y, int z, int a, int pri, u32 w, u32 h) = {
    func_001AC430, func_001AC9D0, func_001AC160, func_001AC700,
    func_001AB350, func_001AADB0, func_001AB080, func_001AB620,
};
/* the buttons' glyph strings */
char *D_0036E180[8] = {
    D_003983B0, D_003983B8, D_003983C0, D_003983C8, D_003983D0, D_003983D8, D_003983E0, D_003983E8,
};
/* a colour */
u8 D_0039C290[4] = {0x80, 0x80, 0x80, 0x00};

extern int D_0039C3C8;     /* .sbss: 1 = the texture goes to VRAM 0x1320 instead of 0x1D00
                               (cmnparts.c) */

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
extern u8 D_0039C298[];             /* .sdata colour bytes; defined behind func_00315430 (tu_002C2160.c,
                                       tu_002ED2E0.c declare it []) */
extern char *D_0037F7F0[];          /* .rodata record names (another unit's; ScenePreBattle.c) */
extern u8 D_0037A198[];             /* .rodata a byte per record id (tu_002C2160.c) */
extern T315R2 D_0037A386[];         /* = D_00378680 + 0x1D06 under its own label (tu_002ED2E0.c) */
extern const T315Def D_00379F10[];  /* = D_00378680 + 0x1890 under its own label (tu_002ED2E0.c);
                                       const: func_00315170 / 0x3151F0 need it (guide §6 "A .rodata
                                       table declared const"; batch 202) */
extern char *D_00381F40[];          /* .rodata kind names (another unit's; tu_002ED2E0.c) */
extern int D_0036E230[];            /* .data 8 image ids of func_00317500's rows */
/* the four 1-4 byte strings D_00398650 .. D_00398668 are defined above func_00313FD0 */
extern int D_0036E1A0[];            /* .data 5 image ids (func_003150C0; between the file tables
                                       and func_00316210's templates) */
extern const T313Glyph D_003985F0[]; /* .rodata the six symbol glyphs; const: func_00313FD0 loads v
                                       before u only so (guide §6 "A .rodata table declared const") */
extern int D_00398318[];            /* .rodata texture ids (+ 0x3EE3) of the glyph sets; the first
                                       of the file-scope const run 0x398318-0x398390 (in the map's
                                       tu_00300360 .rodata row; docs/notes/batch202.md "Unit boundary") */
extern u64 D_004E3070[];            /* .bss texture pack handle (cmnparts.c CpTex.h[0]) */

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
void func_002D2660(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
void func_002D2AC0(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
void func_002D2890(int x, int y, int w, int h, int k, u8 alpha);   /* (ScenePreBattle.c) */
double func_00137068(double x, double y);  /* gcclib_00137068: pow */
void func_001A7AA0(int d, u64 *p);  /* tu_001A7980.c: the texel corners of digit d */
int func_001A7980(int v);           /* tu_001A7980.c: number of digits (tu_002C2160.c) */

/* ---- this unit, defined later ---- */

/* func_00312720's only caller is func_003126C0 above it: static matches too (batch 212);
   func_00312030 (only func_00312670) must stay global - static gives func_00312670 84.2% */
static void func_00312720(CpBuf *b, int i, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, u8 *col, int c);
static void func_003171F0(CpBuf *b, int x, int y, int z, int w, int h, int a, int f, int id, int b0,
                   int b1);
static void func_00317500(CpBuf *b, int x, int y, int k, int id, int mine, int f);
void func_0031AA60(int a, int x, int y, int z, u8 alpha, int k);
static void func_0031D430(int x, int y, int z, int a, int b, int k, u8 n, u8 lv, f32 s);
void func_0031B3D0(int x, int y, int z, int a, int b, int k, int id, u8 lv, int f, f32 s);
static void func_0031D750(int x, int y, int z, int w, int h, int c, int a, int k);
void func_00319D40(int x, int y, int z, int w, int h, u8 *c, int a, int b);
void func_0031D170(int x, int y, int z, int w, int h, int a, int b, int k, u8 n, u8 lv);
void func_00316E10(CpBuf *pk, CpBuf *b, int x, int y, int w, int h, int k, GcItem *it, int m,
                   int hide);

/* ---- functions ---- */

/* the button of action k in player pl's pad set-up (16 = none) */
//@ func_0030BFF0 0x30BFF0
static int func_0030BFF0(int pl, int k)
{
    TbfIdx i;
    for (i = 0; i < 16; i++) {
        if (k == TBF_PAD->pad[pl].key[i]) {
            break;
        }
    }
    return i;
}

/* the icon of that button (w / h are u32 as in tu_001AABA0.h; with `int` the stack argument is
   loaded first; the index in a local) */
//@ func_0030C040 0x30C040
void func_0030C040(int pl, int k, int x, int y, int z, int a, int pri, u32 w, u32 h)
{
    int i = func_0030BFF0(pl, k);
    D_0036E160[i](x, y, z, a, pri, w, h);
}

/* its glyph string */
//@ func_0030C090 0x30C090
char *func_0030C090(int pl, int k)
{
    return D_0036E180[func_0030BFF0(pl, k)];
}

/* the blinks' resets */
//@ func_0030C0C0 0x30C0C0
void func_0030C0C0(void)
{
    D_005EC590.bl[0].a = 0x40;
    D_005EC590.bl[0].hi = 0x40;
    D_005EC590.bl[0].lo = 0;
    D_005EC590.bl[0].dir = 0;
    D_005EC590.bl[0].hold = 0;
    D_005EC590.bl[0].t = 1.0f;
}

//@ func_0030C100 0x30C100
void func_0030C100(void)
{
    TbfBlink *const o = &D_005EC590.bl[1];
    o->a = 0x40;
    o->hi = 0x40;
    o->lo = 0;
    o->dir = 0;
    o->hold = 0;
    o->t = 1.0f;
}

//@ func_0030C130 0x30C130
void func_0030C130(void)
{
    TbfBlink *const o = &D_005EC590.bl[2];
    o->a = 0x40;
    o->hi = 0x40;
    o->lo = 0;
    o->dir = 0;
    o->hold = 0;
    o->t = 1.0f;
}

//@ func_0030C160 0x30C160
void func_0030C160(TbfBlink *o)
{
    o->a = 0x80;
    o->hi = 0x80;
    o->lo = 0x80;
    o->dir = 1;
    o->hold = 0;
    o->t = 1.0f;
}

//@ func_0030C190 0x30C190
void func_0030C190(TbfBlink *o, f32 t, u8 a, u8 hi, u8 lo, int dir)
{
    o->a = a;
    o->hi = hi;
    o->lo = lo;
    o->dir = dir;
    o->hold = 0;
    o->t = t;
}

/* one step of blink o: the new alpha (types.h declares `void *o`) */
//@ func_0030C1B0 0x30C1B0
int func_0030C1B0(void *p)
{
    TbfBlink *o = p;
    u8 lo = o->lo;
    u8 hi = o->hi;
    u8 d = (f32)(hi - lo) / 30.0f;
    if (o->hold) {
        return o->a;
    }
    if (o->dir == 1) {
        int v = o->a + d;
        o->a = (hi < v) ? hi : v;
        if (o->a >= o->hi) {
            o->dir = 0;
        }
    } else {
        int v = o->a - d;
        o->a = (lo < v) ? v : lo;
        if (o->a <= o->lo) {
            o->dir = 1;
        }
    }
    return o->a;
}

/* the glyph of a character's base record */
//@ func_0030C2E0 0x30C2E0
u8 func_0030C2E0(int id)
{
    UBaseRec *r = &D_004C7850[0][func_0019A520(id)];
    return r->f06 & ~0x8000;
}

/* func_0030CD00's bar, then the icon k of the shared table D_003983F0 (texture 0x3F53 + f8, its
   corner at f0, f4; 0x20 x 0x18 at ix, iy) once plain and once additive at alpha. Matched with
   opt_dead_assignments off (the pragma sweep): plain, u and v get other registers (99.2% with
   the UV halves written the other way round) */
//@ func_0030C330 0x30C330
#pragma push
#pragma opt_dead_assignments off
void func_0030C330(int x, int y, int w, int h, int k, int ix, int iy, int pri, u8 alpha)
{
    u64 *p;
    int t;
    int v;
    int u;
    func_0030CD00(x, y, w, h, pri, alpha);
    t = D_003983F0[k].f8 + 0x3F53;
    p = func_00105980(func_00107040(D_004E3078[0], t), 0);
    p[3] = func_00107040(D_004E3078[0], t);
    v = D_003983F0[k].f4;
    u = D_003983F0[k].f0;
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(T315_PX(ix), T315_PY(T315_SY(iy)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(T315_PX(ix + 0x20), T315_PY(T315_SY(iy + 0x18)), 0xFFFE);
    func_00105A20(p, pri + 1);
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, pri + 1);
    p = func_00105980(func_00107040(D_004E3078[0], t), 0);
    p[3] = func_00107040(D_004E3078[0], t);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(T315_PX(ix), T315_PY(T315_SY(iy)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(T315_PX(ix + 0x20), T315_PY(T315_SY(iy + 0x18)), 0xFFFE);
    func_00105A20(p, pri + 1);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, pri + 1);
}
#pragma pop

/* the cursor bar (texture 0x3F5A) at alpha 0x80, then again with blink 0 in additive mode */
#define TBF_BAR(p, alpha)                                                                   \
    p = func_00105980(func_00107040(D_004E3078[0], 0x3F5A), 0);                             \
    p[3] = func_00107040(D_004E3078[0], 0x3F5A);                                            \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);                           \
    p[5] = SCE_GS_SET_UV(0x8, 0x908);                                                       \
    p[7] = SCE_GS_SET_UV(0xFE8, 0xAE8);                                                     \
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE);                         \
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(T315_SY(h + y)), 0xFFFE);                 \
    func_00105A20(p, k);

//@ func_0030C740 0x30C740
void func_0030C740(int x, int y, int w, int h, int k, int a)
{
    u64 *p;
    u8 b;
    TBF_BAR(p, 0x80)
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, k);
    b = func_0030C1B0(&D_005EC590.bl[0]);
    TBF_BAR(p, (int)b)
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
}

/* the same bar at the given alpha */
//@ func_0030CAD0 0x30CAD0
static void func_0030CAD0(int x, int y, int w, int h, int k, u8 alpha)
{
    u64 *p;
    TBF_BAR(p, (int)alpha)
}

/* the bar at 0x80, then additive at alpha a */
//@ func_0030CD00 0x30CD00
void func_0030CD00(int x, int y, int w, int h, int k, u8 a)
{
    u64 *p;
    func_0030CAD0(x, y, w, h, k, 0x80);
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, k);
    func_0030CAD0(x, y, w, h, k, a);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
}

/* one slice of a frame: the sprite (x, y) - (x + w, y + h) in screen pixels (y, h already
   scaled), texel corners uv0 / uv1, depth 0xFFFE - z, into the packet p */
static inline void tbf_sl(u64 *p, u64 t, u64 c, u64 uv0, u64 uv1, int x, int y, int w, int h,
                          int z)
{
    p[3] = t;
    p[4] = c;
    p[5] = uv0;
    p[7] = uv1;
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(y), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(h + y), 0xFFFE - z);
}

/* the same with the colour read from col in the body (after the texture word is stored: the
   original reloads the three bytes for every slice) */
static inline void tbf_slc(u64 *p, u64 t, u8 *col, int a, u64 uv0, u64 uv1, int x, int y, int w,
                           int h, int z)
{
    p[3] = t;
    p[4] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[5] = uv0;
    p[7] = uv1;
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(y), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(h + y), 0xFFFE - z);
}

/* a frame of three slices side by side into the packets p, p + 10, p + 20: the ends 0x10 wide,
   the middle stretched (w at least 0x20, the screen height at least hmin) */
#define TBF_3H(name, tex, hmin, u0, u1, u2, u3, v0, v1)                                     \
    void name(u64 *p, int x, int y, int z, int w, int h, int a)                             \
    {                                                                                       \
        u64 t = func_00107040(D_004E3078[0], tex);                                          \
        u64 c;                                                                              \
        int mw;                                                                             \
        int sy;                                                                             \
        sy = T315_SY(y);                                                                    \
        h = T315_SY(h);                                                                     \
        if (w < 0x20) {                                                                     \
            w = 0x20;                                                                       \
        }                                                                                   \
        if (h < hmin) {                                                                     \
            h = hmin;                                                                       \
        }                                                                                   \
        mw = w - 0x20;                                                                      \
        c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);                              \
        tbf_sl(p, t, c, SCE_GS_SET_UV(u0, v0), SCE_GS_SET_UV(u1, v1), x, sy, 0x10, h, z);   \
        tbf_sl(p + 10, t, c, SCE_GS_SET_UV(u1, v0), SCE_GS_SET_UV(u2, v1), x + 0x10, sy, mw, \
               h, z);                                                                       \
        tbf_sl(p + 20, t, c, SCE_GS_SET_UV(u2, v0), SCE_GS_SET_UV(u3, v1), mw + (x + 0x10),  \
               sy, 0x10, h, z);                                                             \
    }

//@ func_0030CDE0 0x30CDE0
static TBF_3H(func_0030CDE0, 0x3F5B, 0x10, 0x8, 0x108, 0x188, 0x288, 0x788, 0x908)

/* the three-slice frame (texture 0x3F5B) at 0x80, then additive with blink 0 (no prototype:
   tu_00310490.c's callers pass seven or eight arguments - guide §6 "A call without its
   argument") */
//@ func_0030D170 0x30D170
void func_0030D170(x, y, z, w, h, a, k)
    int x, y, z, w, h, a, k;
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F5B);
    u8 b = func_0030C1B0(&D_005EC590.bl[0]);
    u64 *q;
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030CDE0(p[0], x, y, z, w, h, 0x80);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x48;
    q[3] = 0x43;
    func_00105310(q, k);
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030CDE0(p[0], x, y, z, w, h, b);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);
    q[3] = 0x43;
    func_00105310(q, k);
}

/* a window of nine slices in colour col at alpha a (texture 0x3F5D; as func_0030DCC0). The
   top-right corner is grey (0x80, 0x80, 0x80) instead of col in the original - kept */
//@ func_0030D340 0x30D340
static void func_0030D340(u64 *p, int x, int y, int z, int w, int h, u8 *col, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5D);
    int mw;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    mw = w - 0x20;
    tbf_slc(p, t, col, a, SCE_GS_SET_UV(0xA88, 0x488), SCE_GS_SET_UV(0xB88, 0x508), x, sy, 0x10, 8,
            z);
    tbf_slc(p + 10, t, col, a, SCE_GS_SET_UV(0xB88, 0x488), SCE_GS_SET_UV(0xC08, 0x508), x + 0x10,
            sy, mw, 8, z);
    tbf_sl(p + 20, t, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000),
           SCE_GS_SET_UV(0xC08, 0x488), SCE_GS_SET_UV(0xD08, 0x508), mw + (x + 0x10), sy, 0x10, 8,
           z);
    tbf_slc(p + 30, t, col, a, SCE_GS_SET_UV(0xA88, 0x508), SCE_GS_SET_UV(0xB88, 0x588), x, sy + 8,
            0x10, h - 0x10, z);
    tbf_slc(p + 40, t, col, a, SCE_GS_SET_UV(0xB88, 0x508), SCE_GS_SET_UV(0xC08, 0x588), x + 0x10,
            sy + 8, mw, h - 0x10, z);
    tbf_slc(p + 50, t, col, a, SCE_GS_SET_UV(0xC08, 0x508), SCE_GS_SET_UV(0xD08, 0x588),
            mw + (x + 0x10), sy + 8, 0x10, h - 0x10, z);
    tbf_slc(p + 60, t, col, a, SCE_GS_SET_UV(0xA88, 0x588), SCE_GS_SET_UV(0xB88, 0x608), x,
            sy + h - 8, 0x10, 8, z);
    tbf_slc(p + 70, t, col, a, SCE_GS_SET_UV(0xB88, 0x588), SCE_GS_SET_UV(0xC08, 0x608), x + 0x10,
            sy + h - 8, mw, 8, z);
    tbf_slc(p + 80, t, col, a, SCE_GS_SET_UV(0xC08, 0x588), SCE_GS_SET_UV(0xD08, 0x608),
            mw + (x + 0x10), sy + h - 8, 0x10, 8, z);
}

/* the window of nine slices (texture 0x3F5D, colour D_0039C290) */
//@ func_0030DBC0 0x30DBC0
void func_0030DBC0(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[9];
    u64 t = func_00107040(D_004E3078[0], 0x3F5D);
    int i;
    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030D340(p[0], x, y, z, w, h, D_0039C290, a);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], k);
    }
}

/* a window of nine slices (texture 0x3F5F): corners 0x10 x 8, the edges and the middle stretched
   (w at least 0x20, the screen height at least 0x10) */
//@ func_0030DCC0 0x30DCC0
static void func_0030DCC0(u64 *p, int x, int y, int z, int w, int h, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5F);
    u64 c;
    int mw;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    mw = w - 0x20;
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    tbf_sl(p, t, c, SCE_GS_SET_UV(0xD08, 0x488), SCE_GS_SET_UV(0xE08, 0x508), x, sy, 0x10, 8, z);
    tbf_sl(p + 10, t, c, SCE_GS_SET_UV(0xE08, 0x488), SCE_GS_SET_UV(0xE88, 0x508), x + 0x10, sy, mw,
           8, z);
    tbf_sl(p + 20, t, c, SCE_GS_SET_UV(0xE88, 0x488), SCE_GS_SET_UV(0xF88, 0x508), mw + (x + 0x10),
           sy, 0x10, 8, z);
    tbf_sl(p + 30, t, c, SCE_GS_SET_UV(0xD08, 0x508), SCE_GS_SET_UV(0xE08, 0x588), x, sy + 8, 0x10,
           h - 0x10, z);
    tbf_sl(p + 40, t, c, SCE_GS_SET_UV(0xE08, 0x508), SCE_GS_SET_UV(0xE88, 0x588), x + 0x10, sy + 8,
           mw, h - 0x10, z);
    tbf_sl(p + 50, t, c, SCE_GS_SET_UV(0xE88, 0x508), SCE_GS_SET_UV(0xF88, 0x588), mw + (x + 0x10),
           sy + 8, 0x10, h - 0x10, z);
    tbf_sl(p + 60, t, c, SCE_GS_SET_UV(0xD08, 0x588), SCE_GS_SET_UV(0xE08, 0x608), x, sy + h - 8,
           0x10, 8, z);
    tbf_sl(p + 70, t, c, SCE_GS_SET_UV(0xE08, 0x588), SCE_GS_SET_UV(0xE88, 0x608), x + 0x10,
           sy + h - 8, mw, 8, z);
    tbf_sl(p + 80, t, c, SCE_GS_SET_UV(0xE88, 0x588), SCE_GS_SET_UV(0xF88, 0x608), mw + (x + 0x10),
           sy + h - 8, 0x10, 8, z);
}

/* the nine-slice frame (texture 0x3F5F) at alpha a, then additive with blink 1 */
//@ func_0030E3D0 0x30E3D0
void func_0030E3D0(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[9];
    u64 t = func_00107040(D_004E3078[0], 0x3F5F);
    u8 b = func_0030C1B0(&D_005EC590.bl[1]);
    u64 *q;
    int i;
    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030DCC0(p[0], x, y, z, w, h, a);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x48;
    q[3] = 0x43;
    func_00105310(q, k);
    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030DCC0(p[0], x, y, z, w, h, b);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);
    q[3] = 0x43;
    func_00105310(q, k);
}

/* a window of three slices side by side in colour col at alpha a (texture 0x3F5C; the screen
   height at least 0x18) */
//@ func_0030E5A0 0x30E5A0
static void func_0030E5A0(u64 *p, int x, int y, int z, int w, int h, u8 *col, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5C);
    int mw;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x18) {
        h = 0x18;
    }
    mw = w - 0x20;
    tbf_slc(p, t, col, a, SCE_GS_SET_UV(0x808, 0x488), SCE_GS_SET_UV(0x908, 0x5F8), x, sy, 0x10,
            h, z);
    tbf_slc(p + 10, t, col, a, SCE_GS_SET_UV(0x908, 0x488), SCE_GS_SET_UV(0x988, 0x5F8), x + 0x10,
            sy, mw, h, z);
    tbf_slc(p + 20, t, col, a, SCE_GS_SET_UV(0x988, 0x488), SCE_GS_SET_UV(0xA88, 0x5F8),
            mw + (x + 0x10), sy, 0x10, h, z);
}

/* the three-slice window (texture 0x3F5C, colour D_0039C290) */
//@ func_0030E9A0 0x30E9A0
void func_0030E9A0(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F5C);
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030E5A0(p[0], x, y, z, w, h, D_0039C290, a);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
}

//@ func_0030EAA0 0x30EAA0
static TBF_3H(func_0030EAA0, 0x3F5E, 0x18, 0x808, 0x908, 0x988, 0xA88, 0x608, 0x778)

/* the three-slice frame (texture 0x3F5E) at alpha a, then additive with blink 1 (the original
   asks for the alpha packet twice and fills the second) */
//@ func_0030EE30 0x30EE30
void func_0030EE30(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F5E);
    u8 b = func_0030C1B0(&D_005EC590.bl[1]);
    u64 *q;
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030EAA0(p[0], x, y, z, w, h, a);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
    q = func_001051D0();
    q[2] = 0x48;
    q[3] = 0x43;
    func_00105310(q, k);
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030EAA0(p[0], x, y, z, w, h, b);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
    func_001051D0();
    q = func_001051D0();
    q[2] = 0x44 | ((u64)0x80 << 32);
    q[3] = 0x43;
    func_00105310(q, k);
}

/* one gouraud quad (four vertices: top-left, top-right, bottom-left, bottom-right; colour col,
   alpha a at the top, b at the bottom; the edges in screen pixels) into the packet p */
static inline void tbf_g4(u64 *p, u64 t, u8 *col, int a, int b, int u0, int u1, int v0, int v1,
                          int x0, int y0, int x1, int y1, int z)
{
    p[3] = t;
    p[4] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], b, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], b, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u0, v0);
    p[8] = SCE_GS_SET_UV(u1, v0);
    p[11] = SCE_GS_SET_UV(u0, v1);
    p[14] = SCE_GS_SET_UV(u1, v1);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x0), T315_PY(y0), 0xFFFE - z);
    p[9] = SCE_GS_SET_XYZ(T315_PX(x1), T315_PY(y0), 0xFFFE - z);
    p[12] = SCE_GS_SET_XYZ(T315_PX(x0), T315_PY(y1), 0xFFFE - z);
    p[15] = SCE_GS_SET_XYZ(T315_PX(x1), T315_PY(y1), 0xFFFE - z);
}

/* func_0030E5A0's window as three gouraud quads (alpha a at the top, b at the bottom) into the
   packets p, p + 16, p + 32 */
//@ func_0030F010 0x30F010
static void func_0030F010(u64 *p, int x, int y, int z, int w, int h, u8 *col, int a, int b)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5C);
    int mw;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x18) {
        h = 0x18;
    }
    mw = w - 0x20;
    tbf_g4(p, t, col, a, b, 0x808, 0x908, 0x488, 0x5F8, x, sy, x + 0x10, h + sy, z);
    tbf_g4(p + 16, t, col, a, b, 0x908, 0x988, 0x488, 0x5F8, x + 0x10, sy, mw + (x + 0x10), h + sy,
           z);
    tbf_g4(p + 32, t, col, a, b, 0x988, 0xA88, 0x488, 0x5F8, mw + (x + 0x10), sy, x + 0x20 + mw,
           h + sy, z);
}

/* the gradient window of func_0030F010 (texture 0x3F5C, colour col; packets of func_00105C70) */
//@ func_0030F700 0x30F700
void func_0030F700(int x, int y, int z, int w, int h, void *col, int a, int b, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F5C);
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105C70(t, 0);
    }
    func_0030F010(p[0], x, y, z, w, h, col, a, b);
    for (i = 0; i < 3; i++) {
        func_00105D10(p[i], k);
    }
}

/* a bar (texture 0x3F77) at alpha a, then additive with blink 2 (y and h scaled in place: with
   locals for them the parameters' registers rotate) */
//@ func_0030F810 0x30F810
void func_0030F810(int x, int y, int z, int w, int h, int a, int k)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F77);
    u8 b = func_0030C1B0(&D_005EC590.bl[2]);
    u64 *p;
    p = func_00105980(t, 0);
    y = T315_SY(y);
    h = T315_SY(h);
    tbf_sl(p, t, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000), SCE_GS_SET_UV(0x1088, 0x788),
           SCE_GS_SET_UV(0x1578, 0x878), x, y, w, h, z);
    func_00105A20(p, k);
    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, k);
    p = func_00105980(t, 0);
    tbf_sl(p, t, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, b, 0x3F800000), SCE_GS_SET_UV(0x1088, 0x788),
           SCE_GS_SET_UV(0x1578, 0x878), x, y, w, h, z);
    func_00105A20(p, k);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
}

/* a frame of three slices stacked vertically into p, p + 10, p + 20: the ends 0x10 high, the
   middle stretched (w at least 0, the screen height at least 0x1A). The first slice is given the
   whole height h instead of 0x10 in the original - kept */
//@ func_0030FB80 0x30FB80
static void func_0030FB80(u64 *p, int x, int y, int z, int w, int h, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F62);
    u64 c;
    int mh;
    int sy;
    sy = T315_SY(y);
    h = T315_SY(h);
    if (w < 0) {
        w = 0;
    }
    if (h < 0x1A) {
        h = 0x1A;
    }
    mh = h - 0x20;
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    tbf_sl(p, t, c, SCE_GS_SET_UV(0x1008, 0x908), SCE_GS_SET_UV(0x1088, 0xA08), x, sy, w, h, z);
    tbf_sl(p + 10, t, c, SCE_GS_SET_UV(0x1008, 0xA08), SCE_GS_SET_UV(0x1088, 0xA88), x,
           sy + 0x10, w, mh, z);
    tbf_sl(p + 20, t, c, SCE_GS_SET_UV(0x1008, 0xA88), SCE_GS_SET_UV(0x1088, 0xB88), x,
           mh + (sy + 0x10), w, 0x10, z);
}

/* the vertical frame (texture 0x3F62) */
//@ func_0030FF00 0x30FF00
static void func_0030FF00(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F62);
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_0030FB80(p[0], x, y, z, w, h, a);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
}

//@ func_00310000 0x310000
static TBF_3H(func_00310000, 0x3F62, 0x4, 0x1008, 0x1108, 0x1188, 0x1288, 0x1548, 0x15C8)

/* the horizontal frame (texture 0x3F62) */
//@ func_00310390 0x310390
void func_00310390(int x, int y, int z, int w, int h, int a, int k)
{
    u64 *p[3];
    u64 t = func_00107040(D_004E3078[0], 0x3F62);
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_00310000(p[0], x, y, z, w, h, a);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], k);
    }
}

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
static int func_003108B0(int id, int j)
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
static f32 func_00311390(int id, int j)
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
static void func_00312720(CpBuf *b, int i, int x, int y, int z, int w, int h, int u, int v, int uw,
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

/* ---- .rodata 0x3985F0-0x398670, defined here so that the C object emits the unit's .rodata as one
   range 0x398410-0x3986B0 (the jump tables of func_00310510 .. 0x311CD0 before it, func_00315240's
   after it; data sections keep source order). The glyph table is 16-aligned (0x60 bytes); the
   four strings are 8 apart in the original - a literal of 1-4 bytes would get a 4-aligned
   section, an 8-byte const array gets an 8-aligned one (batch 213) ---- */

/* the six symbol glyphs (texel corner u, v, size w, h): func_00313FD0 */
const T313Glyph D_003985F0[6] = {
    {0x1C8, 0xC0, 0x10, 0x10},
    {0x1D8, 0xC0, 0x10, 0x10},
    {0x1C8, 0xD0, 0x10, 0x10},
    {0x1D8, 0xD0, 0x10, 0x10},
    {0x1B8, 0xC0, 0x10, 0x10},
    {0x1B8, 0xD0, 0x10, 0x10},
};
const char D_00398650[8] = "'";     /* minutes mark (func_00314CC0) */
const char D_00398658[8] = "\"";    /* seconds mark (func_00314CC0) */
const char D_00398660[8] = "0";     /* leading zero (func_00314F00) */
const char D_00398668[8] = "%d";    /* func_00314F00, 0x316A80, 0x316E10, 0x317500 */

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
    func_0030B420((char *)D_00398650, x + w * 2, y, k, 0, c, w);
    func_00314F00(x + w * 3, y, k, sec, 2, w, c);
    func_0030B420((char *)D_00398658, x + w * 5, y, k, 0, c, w);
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
        func_0030B420((char *)D_00398660, x + i * w, y, k, 0, c, w);
    }
    func_00120820(buf, (char *)D_00398668, n);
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

/* the count of item kind i of character ch (bit 7 of the byte: dimmed) */
static inline int t315_cnt(int ch, int i)
{
    GameChara *g = &T315_GS->chara[ch];
    return (u8)(g->fC5[i] & ~0x80);
}

/* a character's special-item record (ScenePreBattle.c): side 0xFF = the character's own special
   plate and its message, side < 0x28 = the plate and name of that item kind; the window, the
   rare frame, the "own" sprite */
//@ func_00315430 0x315430
void func_00315430(int x, int y, int w, int h, u8 a, int f, int ch, u8 s, int d)
{
    int slot = D_005EC5D8[0];
    u8 *c;
    char buf[0x80];
    u64 *p;
    int on;
    int j;
    u8 n;
    u8 lv;
    int side = s;
    if ((side == 0xFF && t315_cnt(ch, 0x28) <= 0) || (side < 0x28 && t315_cnt(ch, side) <= 0)) {
        return;
    }
    if (side >= 0x28 && side < 0xFF) {
        return;
    }
    func_0030DBC0(x, y, 0, w, h, a, f);
    if (side < 0x28 && T315_T1B98->r[side].b[5] == 3) {
        func_00319D40(x, y, 0, w, h, D_0039C298, 0, 0x32);
    }
    if (d) {
        D_0047C0B8[0] = 1;
        return;
    }
    if (side == 0xFF && (n = t315_cnt(ch, 0x28)) > 0) {
        lv = T315_T1550->r[ch].b[3];
        func_0031D430(x + 0x10, y + 4, 0, 0x80, 0x80, f, lv, n, 1.25f);
        if (lv == 0) {
            j = lv + 0xFC;
            func_00120820((u8 *)buf, D_00388EC0[j], func_0030C090(slot, 0));
        } else if (lv == 4) {
            j = lv + 0xFC;
            func_00120820((u8 *)buf, D_00388EC0[j], func_0030C090(slot, 5));
        } else {
            j = lv + 0xFC;
            func_00120820((u8 *)buf, D_00388EC0[j]);
        }
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(buf, x + 0x10, y + 0x17, w - 0x20, 0x10, f, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        on = t315_on(T315_GS->chara[ch].fC5[0x28]);
    } else if (side < 0x28) {
        c = T315_GS->chara[ch].fC5;
        if ((n = *(c + (u32)side) & ~0x80) > 0) {
            func_0031B3D0(x + 0x10, y + 4, 0, 0x80, 0x80, f, side, n, 0, 1.25f);
            D_0047C0A4[0] = 6;
            D_0047C0A8[0] = 6;
            D_0047C0AC[0] = 6;
            D_0047C0B0[0] = 6;
            D_0047C0C0[0] = 16.0f;
            D_0047C0C4[0] = 16.0f;
            j = side + 0xD4;
            func_00146F10((void *)D_00388EC0[j], x + 0x10, y + 0x17, w - 0x20, 0x10, f, 0);
            D_0047C0C0[0] = 16.0f;
            D_0047C0C4[0] = 16.0f;
            D_0047C0A4[0] = 5;
            D_0047C0A8[0] = 5;
            D_0047C0AC[0] = 5;
            D_0047C0B0[0] = 5;
            on = t315_on(c[side]);
        }
    }
    if (on) {
        p = func_00105980(func_00107040(D_004E3078[0], 0x3F7E), 0);
        p[3] = func_00107040(D_004E3078[0], 0x3F7E);
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[5] = SCE_GS_SET_UV(0xE08, 0x15C8);
        p[7] = SCE_GS_SET_UV(0x1208, 0x1848);
        p[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x130), T315_PY(T315_SY(y - 0xC)), 0xFFFE);
        p[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x170), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        func_00105A20(p, f);
    }
}

/* the file's two colours, defined here: func_00315430 above reaches the first with lui / addiu, the functions below
   gp-relative; the second is read by SceneMugenSel.c and tu_002ED2E0.c */
u8 D_0039C298[4] = {0xAB, 0x8C, 0x12, 0x80};
u8 D_0039C29C[4] = {0x00, 0x00, 0x00, 0x80};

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
    func_00120820(buf, (char *)D_00398668, D_0037A198[it->id]);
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
        func_00120820(buf, (char *)D_00398668, D_0037A198[it->id]);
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
    func_00120820((u8 *)s, (char *)D_00398668, T315_GSI->r[i].f4 + 1);
    func_0030B420(s, x + 0x46, y + 0x42, k, 0, col, 16.0f);
    col = func_00311CD0(i, 8) ? 1 : 6;
    func_0031DC50(8, x + 0x10, y + 0x54, 0, k, 0x80);
    func_00120820((u8 *)s, (char *)D_00398668, T315_GSI->r[i].f0);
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
            func_00120820((u8 *)s, (char *)D_00398668, func_003108B0(id, j));
            func_0030B610(s, x + 0xCE, y + 0x76 + j * 0x12, k, 0, col, 14.0f);
        }
        for (; j < 8; j++) {
            func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, 9, 0, 0x60, k, func_00311390(i, j), 0.0f,
                          1.0f);
            func_00120820((u8 *)s, (char *)D_00398668, func_003108B0(id, j));
            func_0030B610(s, x + 0xCE, y + 0x76 + j * 0x12, k, 0, col, 14.0f);
        }
        break;
            case 1:
        for (j = 0; j < 4; j++) {
            func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, j + 5, 0, 0x60, k, func_00311710(i, j), 0.0f,
                          1.0f);
            func_00120820((u8 *)s, (char *)D_00398668, func_003109D0(id, j));
            func_0030B610(s, x + 0xCE, y + 0x76 + j * 0x12, k, 0, col, 14.0f);
        }
        for (; j < 8; j++) {
            func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, 9, 0, 0x60, k, func_00311710(i, j), 0.0f,
                          1.0f);
            func_00120820((u8 *)s, (char *)D_00398668, func_003109D0(id, j));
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

extern const int D_00398710[][2];   /* .rodata the texel corners (u, v) of the kinds' names; the
                                       kinds from 10 on read it through D_003986C0, the ten
                                       digits in front of it */
extern const int D_00398800[][2];   /* .rodata the texel corners (u, v) of the level numerals */
extern const int D_003988A0[];      /* .rodata the names' widths in texels; const: func_0031B3D0
                                       loads it before the numeral's index only so */

/* a sprite of ww x hh scaled by s at xx, yy, its texels u, v .. + uw, vh; grey a, alpha b */
#define T31B_SPR(p, xx, yy, ww, hh, u, v, uw, vh)                                           \
    p[5] = SCE_GS_SET_UV((u) << 4 | 8, (v) << 4 | 8);                                       \
    p[7] = SCE_GS_SET_UV(((u) + (uw)) << 4 | 8, ((v) + (vh)) << 4 | 8);                     \
    p[6] = SCE_GS_SET_XYZ(T315_PX(xx), T315_PY(T315_SY(yy)), 0xFFFE - z);                   \
    p[8] = SCE_GS_SET_XYZ(T315_PX((int)((ww) * s) + (xx)),                                  \
                          T315_PY(T315_SY((int)((hh) * s) + (yy))), 0xFFFE - z);            \
    p[4] = SCE_GS_SET_RGBAQ((u8)a, (u8)a, (u8)a, (u8)b, 0x3F800000);                        \
    func_00105A20(p, k);

/* the name with its corner at uu, vv, then the level's numeral (texture 0x3F7B at the kind's
   highest level) */
#define T31B_TXT(uu, vv)                                                                    \
    {                                                                                       \
        int off = f ? (int)(s * (0x48 - D_003988A0[id]) / 2.0f) : 0;                        \
        int n;                                                                              \
        int x2;                                                                             \
        p = func_00105980(func_00107040(D_004E3078[0], 0x3F64), 0);                         \
        p[3] = func_00107040(D_004E3078[0], 0x3F64);                                        \
        v = vv;                                                                             \
        u = uu;                                                                             \
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, b & 0xFF, 0x3F800000);                    \
        T31B_SPR(p, x + off, y, 72.0f, 16.0f, u, v, 0x47, 0xF)                              \
        n = lv - 1;                                                                         \
        if ((u8)n >= T315_T1B98->r[id].b[6] - 1) {                                          \
            p = func_00105980(func_00107040(D_004E3078[0], 0x3F7B), 0);                     \
            p[3] = func_00107040(D_004E3078[0], 0x3F7B);                                    \
        } else {                                                                            \
            p = func_00105980(func_00107040(D_004E3078[0], 0x3F64), 0);                     \
            p[3] = func_00107040(D_004E3078[0], 0x3F64);                                    \
        }                                                                                   \
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, b & 0xFF, 0x3F800000);                    \
        x2 = x + off + (int)(s * D_003988A0[id]);                                           \
        v = D_00398800[(u8)n][1];                                                           \
        u = D_00398800[(u8)n][0];                                                           \
        T31B_SPR(p, x2, y + 1, 16.0f, 14.0f, u, v, 0xF, 0xF)                                \
    }

/* The text of a level plate: item kind id's name sprite (72 x 16, texture 0x3F64) at x, y scaled
   by s, then the numeral of its level lv behind it (16 x 14); grey a, alpha b, f = centred */
//@ func_0031B3D0 0x31b3d0
void func_0031B3D0(int x, int y, int z, int a, int b, int k, int id, u8 lv, int f, f32 s)
{
    u64 *p;
    int u;
    int v;
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
    if (id < 9) {
        T31B_TXT(D_00398710[id][0], D_00398710[id][1])
    } else if (id == 9) {
        T31B_TXT(0x90, 0x10C)
    } else if (id < 0x13) {
        T31B_TXT(D_003986C0[id][0], D_003986C0[id][1])
    } else if (id == 0x13) {
        T31B_TXT(0, 0x11C)
    } else if (id < 0x28) {
        T31B_TXT(D_003986C0[id][0], D_003986C0[id][1])
    }
}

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

/* ---- the tail: the row tu_0031D9C0 (batch 246's staging file, joined in batch 245) ---- */

/* the sprite words of icon i of the table D_00398940 (36 records of 16 bytes: u, v, w, h in
   texels) at x, y, z with alpha a (asm; its only caller is func_0031DC50) */
static void func_0031D9C0(u64 *p, int i, int x, int y, int z, int a);
/* an icon of the image: texel rectangle (u, v) - (u + w, v + h) */
typedef struct {
    int u;              /* 0x0 */
    int v;              /* 0x4 */
    int w;              /* 0x8 */
    int h;              /* 0xC */
} T31DIcon; /* 0x10 */
extern const T31DIcon D_00398940[];  /* .rodata 0x398940-0x398B80, 36 icons */

/* the sprite words of icon i of the icon table (texel rectangle, screen corners at x, y, depth
   z, alpha a) */
//@ func_0031D9C0 0x31d9c0
static void func_0031D9C0(u64 *p, int i, int x, int y, int z, int a)
{
    int u;
    int v;
    int w;
    int h;
    p[3] = func_00107040(D_004E3078[0], 0x3F6D);
    v = D_00398940[i].v;
    u = D_00398940[i].u;
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a & 0xFF, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    h = D_00398940[i].h;
    w = D_00398940[i].w;
    p[7] = SCE_GS_SET_UV((w + u) << 4 | 8, (h + v) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(T315_SY(h) + T315_SY(y)), 0xFFFE - z);
}

/* icon i of the pack image 0x3F6D (pack handle D_004E3078, as the windows above) as a sprite at
   x, y, z, alpha a, packet list k (called by nine units) */
//@ func_0031DC50 0x31DC50
void func_0031DC50(int i, int x, int y, int z, int k, int a) {
    u64 *p = func_00105980(func_00107040(D_004E3078[0], 0x3F6D), 0);
    func_0031D9C0(p, i, x, y, z, a);
    func_00105A20(p, k);
}
