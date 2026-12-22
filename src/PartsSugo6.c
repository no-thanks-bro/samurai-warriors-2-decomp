/* PartsSugo6.c -- 0x28CD50-0x29D080 (87 functions, 66,352 bytes): the board-game (sugoroku)
   mode's 2D parts (sprites drawn through cmnparts.c). Written from scratch in
   staging/PartsSugo6.c (batches 45, 47, 51, 53 and the select study, harness only) and promoted
   into the build in batch 55. Notes: docs/notes/batch45.md, batch47.md, batch51.md, batch53.md,
   select_study.md, batch55.md.

   All 87 functions are C (the last two, func_00298590 and func_0029C020, in batch 313).
   `static`: func_0029BA10 (above its only caller func_0029C020). No pragmas.
   Families written as macros: PS_FRAME (the six 0x810-byte frames), PF_STRIP + PF_SPRITE
   (func_0028DA20), PS_SPR / PS_SPR_X (one sprite, two store orders), PS_LINIT (lerp init).
   func_0028CE50's, func_0028CD50's and (batch 83) func_0028CF00's int `c` follow their float
   parameters; func_0028CF00's int `b` too and func_0028D020's `c` (batch 239: its callers
   func_00291D20 / func_00295CA0 matched only then, func_0029B0B0 matches either way), and
   func_0028D090's b and c (batch 301: func_0029B250 matches only then); func_0028CF00's and
   func_0028D090's colour arguments are `u8 *` (as cmnparts.h); func_00105AE0 takes one argument.
   The unit before this one, tu_0028CC60 (0x28CC60-0x28CD50, 2 asm functions on the
   same work block), is probably the start of this file; not merged (batch 55).

   Data the C emits (config/units.csv): .rodata 0x38D290-0x38D390 (0x38D390 since batch 301):
   "PartsSugo6.c" 0x38D290 (0xD; func_00292BD0 / 292CB0 / 292F50 / 293AB0), "%5d" 0x38D2A0 (4,
   func_00294590), "%02d" 0x38D2A8 (5, func_002948C0), jump table 0x38D2B0 (0x18, func_00296C30),
   D_0038D2C8 "%4d" and D_0038D2D0 "%d" (const char [8] each; func_00297CC0 / func_002981D0 and
   func_00298590 by name), jump table 0x38D2E0 (0x20, func_00299220),
   the shared vector D_0038D300 (0x10, INCLUDE_RODATA), jump tables 0x38D310 and 0x38D350 (0x40 each,
   func_0029C7A0); .sdata
   0x39C138-0x39C190 (0x39C140 since batch 241, 0x39C138 since batch 257, 0x39C190 since batch 301): template 0x39C138
   (8 bytes, the inline ps_pages: func_00299220), template 0x39C140 (5 bytes {0, 2, 3, 4, 1},
   the inline ps_badge: func_002916A0 and func_002962F0; its D_0039C140 line left
   config/symbol_addrs.txt in batch 257 Part C), templates 0x39C148 / 150 / 158 / 160 / 168 (8 each,
   func_002948C0) and 0x39C170 (5 bytes {0, 2, 3, 4, 1}, func_00296F50), template 0x39C188 (8, func_0029B250's
   rectangle); .data 0x36CB10-0x36CB50: templates 0x36CB10 (0x10, s16[8], func_002948C0) and
   0x36CB20 (0x30, func_0029B250's option rows).
   Data used through externs:
     .bss 0x5C1290-0x5C1834  D_005C1290, the unit's work block (PsWork, 0x5A4); its img[]
                             (0x5C1294) is also read by tu_0028CC60, f75 (0x5C1305) and 0x5C1310
                             by tu_0027C110
     .bss 0x5C127A           D_005C127A turn state (SgTurn view; ModelSugo6.c: u8[] labels)
     .bss 0x5BE140           D_005BE140, the board-game state block (include/sugoroku.h)
     .bss 0x5C5C30           D_005C5C30, ModelSugo6.c's object block (b[] = D_005C5C38; e =
                             D_005C5DB8 through its own label)
     .data 0x3690F0          D_003690F0[8] key offsets (StateConfig.c)
     .bss 0x47C0A4..C4       font.c draw state D_0047C0A4..B8 and text cell size C0 / C4
     .rodata                 string-pointer words D_0039643C..84 (func_00299220), D_00389364 / 78,
                             D_00396490/94, D_003982A0/A4/A8/AC/B0, D_00398300..14, D_003893C4;
                             D_0038C9F0 (square tables, another unit)
     .sbss 0x39C4C0          D_0039C4C0, the current camera pointer (MotionManager.c etc.) */

#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "types.h"
#include "tu_0030B0B0.h"  /* batch 257 */
#include "vu0.h"
#include "effect.h"   /* func_001CF1F0 */
#include "SceneTitle.h" /* func_002A7550 */
#include "sugoroku.h" /* SgPl / SgGame, D_005BE140 */
#include "cmnparts.h" /* CpBuf / CpEnt / CP_IMG and the func_001B0E20 .. func_001B1970 draws */
#include "MotionManager.h" /* func_00179EC0 / func_0017A1F0 (MmCam), batch 67 */
#include "tu_001AABA0.h"  /* func_001AB080 (button icon), batch 241 */
#include "font.h"     /* func_001475B0 / 0x146630 / 0x146F10, D_0047C0A4 .. D_0047C0C4 */
#include "PartsSugo6.h" /* this unit's functions other units call (batch 67) */
#include "tu_00250FD0.h" /* func_00251250 (batch 167) */
#include "tu_002F9D10.h" /* func_002FB870 (batch 169), func_002FBB50 / func_002FCC00 (batch 301) */
#include "tu_00143B80.h" /* func_00143ED0 / 0x144020 / 0x144060 (batch 251) */

/* sprite rectangle: x, y, w, h */
typedef s16 PsRect[4];

/* PsWork + 0x80 (D_005C1310): a camera (func_0017A1F0 = MotionManager's MmCam, 0x240 bytes),
   then board-UI state. Reached through its own base pointer (`lbu 0x507(base)`). */
/* work copy of one player's pad set-up (as StateConfig's PadW) */
typedef struct {
    int key[8];       /* 0x00 = the record's key[D_003690F0[k]] */
    u8 f20;           /* 0x20 = !b2 */
    u8 f21;           /* 0x21 = !b3 */
    u8 pad22[2];
} PsPadW; /* 0x24 */
/* Bullet.c's BulletLerp (0x14): cur[] moves to tgt[], alpha f10 to f11 over len frames */
typedef struct {
    s16 cur[4];
    s16 tgt[4];
    u8 f10;
    u8 f11;
    u8 len;
    u8 time;
} PsLerp;
typedef struct {
    u8 cam[0x1C0];    /* 0x000 D_005C1310: MmCam (0x240) */
    f32 eye[4];       /* 0x1C0 D_005C14D0: MmCam.eye */
    f32 at[4];        /* 0x1D0 D_005C14E0: MmCam.at */
    u8 cam1E0[0x240 - 0x1E0];
    f32 f240[4];      /* 0x240 */
    f32 f250[4];      /* 0x250 */
    int f260;         /* 0x260 */
    PsPadW padw;      /* 0x264 D_005C1574 */
    PsLerp lerp[6];   /* 0x288 D_005C1598 .. 0x2EC D_005C15FC (lerp[5] also tu_00327170;
                         all six set by func_0029BD70) */
    u8 f300;          /* 0x300 */
    u8 pad301[0x500 - 0x301];
    s16 f500;         /* 0x500 */
    s16 f502;         /* 0x502 */
    u8 f504;          /* 0x504 */
    u8 f505[2];       /* 0x505: cleared by func_00118BC0 */
    u8 f507;          /* 0x507 D_005C1817 */
} PsSub;
/* PsSub seen past its 0x508 bytes: func_0029BD70 writes PsWork 0x589 .. 0x595 through its PsSub
   pointer (PsWork.f588 / f589 are PsSub + 0x508 / 0x509). [promotion: PsSub probably extends
   over PsWork 0x588 .. 0x596; then f588 / f589 become PsSub members] */
typedef struct {
    u8 pad[0x508];
    u8 f508;          /* 0x508 = PsWork.f588 */
    u8 f509;          /* 0x509 = PsWork.f589 */
    u8 pad50A[2];
    u8 f50C;
    u8 f50D;
    u8 f50E;
    u8 f50F;
    u8 f510;
    u8 pad511[3];
    u8 f514;
    u8 f515;
} PsSubT;
#define PS_SUBT(s) ((PsSubT *)(s))

/* .bss 0x5C1290-0x5C1834: the unit's work block (splat labels D_005C1290 / 1294 / 12FC / 1300 /
   1304 .. 130A / 1310 .. 1821 are its members). img[] (0x5C1294) is also read by the two
   functions of tu_0028CC60, just before this unit's text. */
typedef struct {
    CpBuf *pack;      /* 0x000 D_005C1290 */
    void *img[26];    /* 0x004 D_005C1294: LINKDATA (1, 0xDA + i) */
    void *f6C;        /* 0x06C D_005C12FC: 0x24-byte object (func_00144060) */
    void *f70;        /* 0x070 D_005C1300: LINKDATA (1, 0xD6) / (1, 0xD8) */
    u8 f74;           /* 0x074 D_005C1304: img[] loaded */
    u8 f75;           /* 0x075 D_005C1305 */
    u8 f76;           /* 0x076 D_005C1306 */
    u8 f77;           /* 0x077 D_005C1307 */
    u8 f78;           /* 0x078 D_005C1308 */
    u8 f79;           /* 0x079 D_005C1309 */
    u8 f7A;           /* 0x07A D_005C130A */
    u8 pad7B[0x80 - 0x7B];
    PsSub s;          /* 0x080 D_005C1310 */
    u8 f588;          /* 0x588 D_005C1818 */
    u8 f589;          /* 0x589 D_005C1819 */
    u8 pad58A[0x591 - 0x58A];
    u8 f591;          /* 0x591 D_005C1821: the pad set-up panel's state (func_0029A830) */
    u8 pad592[0x5A4 - 0x592];
} PsWork;
extern PsWork D_005C1290;
#define PS_PACK (D_005C1290.pack)

/* SgBits / SgPl / SgGame, D_005BE140 / SG_GAME: include/sugoroku.h */
/* .bss 0x5C127A: turn state (ModelSugo6.c declares the bytes as incomplete arrays D_005C127A /
   7E / 7F). One struct here: func_0029BA10 re-reads them after pointer stores, and small sized
   arrays would be gp-relative. [I: block end 0x5C1290 = PsWork start] */
typedef struct {
    u8 ord[4];      /* 0x00 D_005C127A: player order */
    u8 turn;        /* 0x04 D_005C127E: current turn index into ord[] */
    u8 size;        /* 0x05 D_005C127F: 1 = big board */
    u8 pad06[7];
    SgBits f0D;     /* 0x0D D_005C1287 (b1 / b2 / b3 pick an icon in func_002948C0) */
    u8 f0E;         /* 0x0E D_005C1288 */
    u8 f0F;         /* 0x0F D_005C1289: a player index (func_002948C0) */
    u8 pad10[6];
} SgTurn;
extern SgTurn D_005C127A;
#define SG_CUR (D_005C127A.ord[D_005C127A.turn])
/* ModelSugo6.c's object block (.bss 0x5C5C30, SgBlk there): only b[] (D_005C5C38) is used */
typedef struct {
    u8 pad00[0x40];
    f32 f40;        /* 0x40: scale (1.1 for the current player's piece) */
    f32 f44;
    f32 f48;
    f32 f4C;
    u8 pad50[0x270 - 0x50];
    f32 pos[4];     /* 0x270 */
} PsObjB;           /* ModelSugo6.c SgObjB (0x2A0) */
typedef struct {
    u8 m[0x5C0];    /* ModelInst m[4] */
    QVec f5C0;      /* 0x5C0 */
    int f5D0[4];    /* 0x5D0: 8 = not drawn */
} PsObjE;           /* ModelSugo6.c SgObjE (0x5E0) */
typedef struct {
    u8 m[0x170];    /* ModelInst */
    f32 pos[4];     /* 0x170 */
    f32 f180[4];
} PsObjD;           /* ModelSugo6.c SgObjD (0x190) */
typedef struct {
    void *a[2];
    PsObjB *b[4];   /* 0x008 D_005C5C38 */
    u8 pad18[0x158 - 0x18];
    PsObjD *d[4][3]; /* 0x158 D_005C5D88 */
    PsObjE *e;      /* 0x188 D_005C5DB8 */
    u8 pad18C[0x1F0 - 0x18C];
} PsSgBlk;          /* = ModelSugo6.c SgBlk (0x1F0) */
extern PsSgBlk D_005C5C30;
/* D_005C5C30.e through its own label (the member form keeps 0x188 in the load: `lw 0x188(a0)`);
   a struct over 8 bytes: lui + %lo (a scalar would be gp-relative) and reloaded after the
   pointer stores (an incomplete array would not be) */
typedef struct {
    PsObjE *e;      /* 0x188 D_005C5DB8 */
    PsObjD *f;      /* 0x18C D_005C5DBC */
    void *mdl0;     /* 0x190 D_005C5DC0 */
} PsSgE;
extern PsSgE D_005C5DB8;
/* the same 0x30-byte player records seen from 0x2E48: pad key bytes at +5 (0x2E4D + 0x30 * j),
   indexed through D_003690F0[] [I: the record really starts at 0x2E48?] */
typedef struct {
    int f0;         /* 0x2E48 + 0x30 * j: a signed amount (func_002948C0 prints it, < 0 in colour 1) */
    u8 pad4;
    u8 key[0x2B];
} SgKey;
typedef struct {
    u8 pad[0x2E48];
    SgKey k[4];     /* 0x2E48 */
} SgGameK;
#define SG_KEY(j) (((SgGameK *)D_005BE140)->k[j])
extern int D_003690F0[8];   /* .data {0, 2, 1, 3, 4, 5, 6, 7}: key byte offsets (StateConfig.c) */

/* func_00144020 / func_00144060: tu_00143B80.h (batch 251) */
/* func_0030C0C0: types.h (batch 60) */

/* scratchpad LCG (0x7000015C), as rand_sp / rand_raw elsewhere */
static inline u32 ps_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}
static inline u32 ps_rand_raw(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return SPR(u32, 0x15C) >> 16;
}

/* texture helpers (tu_00104560 / tu_00104F90, asm) */
/* func_00104FF0 / func_00107000 / func_00105730 / func_0030F810: types.h (batch 63) */
/* font.c: func_001475B0 / func_00146630 / func_00146F10 and the draw state D_0047C0A4 ..
   D_0047C0B4, D_0047C0C0 / C4: font.h (batch 63) */
/* func_0017A1F0 / func_00179EC0: MotionManager.h on MmCam * (batch 67; PsSub * is cast) */
/* func_001CF320: effect.h (batch 60) */
void func_002E8E70(void);           /* ModelSugo6.c */
/* D_0047C0B8: font.h (batch 171) */
/* func_0030B500 (tu_0030B0B0.c: text draw variants): types.h (batch 71) */
/* func_001A9110 (tu_001A8A00 frame): types.h (batch 73) */
int func_001B4EF0(PsLerp *l, s16 *out, u8 *outb, int linear, f32 scale);  /* Bullet.c */
/* .rodata pointer words (tu_00308A80's range in the file map; only users here) */
extern char *const D_00396490;
extern char *const D_00396494;
extern char *const D_003982A8;
extern char *const D_003982AC;
extern char *const D_003982B0;
extern char *const D_00398300;
extern char *const D_00398304;
extern char *const D_00398308;
extern char *const D_0039830C;
extern char *const D_00398310;
extern char *const D_00398314;
/* .rodata "%4d" 0x38D2C8 (func_00297CC0 / func_002981D0) and "%d" 0x38D2D0 (the asm
   func_00298590): defined below (batch 257) */
extern char *const D_003893C4;  /* .rodata string pointer (0x37C528 block) */
/* .rodata string pointer words of func_00299220's help pages (only that function) */
extern char *const D_0039643C;
extern char *const D_00396440;
extern char *const D_00396444;
extern char *const D_00396448;
extern char *const D_0039644C;
extern char *const D_00396450;
extern char *const D_00396454;
extern char *const D_00396458;
extern char *const D_0039645C;
extern char *const D_00396460;
extern char *const D_00396464;
extern char *const D_00396468;
extern char *const D_0039646C;
extern char *const D_00396470;
extern char *const D_00396474;
extern char *const D_00396478;
extern char *const D_0039647C;
extern char *const D_00396480;
extern char *const D_00396484;
extern char *const D_00389378;  /* .rodata string pointer (also StatePostBattle, asm) */
extern char *const D_00389364;  /* .rodata string pointer */
u64 func_00107080(void *tex, int a, int b, int c, int w, int h);   /* (im_manager.c) */
/* the 0x24-byte object at PsWork.f6C (func_00144060 / func_00143ED0, tu_00143B80) */
typedef struct {
    u8 pad0[8];
    u16 f8;         /* image width */
    u8 padA[2];
    u32 fC;         /* entry count */
} PsAnimHdr;
typedef struct {
    void *f0;
    void *f4;
    PsAnimHdr *f8;
} PsAnim;
/* func_00143ED0: tu_00143B80.h (batch 251) */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) PsIVec;
/* this unit (func_00298590 still asm) */
static void func_0028DA20(int a, int b, int c, int d, int e, int f, int g);
static void func_002922D0(int k, int x, int y, int alpha, int a);
static void func_00298590(int k, int x, int y, int a, int b);
void func_001A7D60(int n, int k, int x, int y, int z, int w, int h, int alpha, int a); /* number */
void func_0028E5F0(int a, int b, int c, int d, int e, int f, int g);
/* batch 53 */
/* D_0038C9F0 (square tables): types.h (batch 77) */
extern char *const D_003982A0;  /* .rodata string pointer words (tu_00308A80's map range) */
extern char *const D_003982A4;
/* tu_0028CC60 (C since batch 263; probably this unit's first function): func_001B1460(img[i], j, pos, a, c, b, sx, sy) */
void func_0028CC60(int i, int j, f32 *pos, int a, f32 sx, f32 sy, int b, int c);
extern const u8 D_0038D300[];   /* .rodata vector (f32[4]; also tu_0027C110 func_00287030): INCLUDE_RODATA above func_0029C020 */
void func_00299BF0(u8 a);       /* this unit (C below): the board panels slide in / out (0 .. 0xE) */
void func_002E8D30(f32 t);      /* ModelSugo6.c */

//@ func_0028CD50 0x28CD50
static void func_0028CD50(int i, f32 *pos, int a, int b, f32 sx, f32 sy, int c) {
    func_001B1460(PS_PACK, i, pos, a, c, b, sx, sy);
}

//@ func_0028CD90 0x28CD90
static void func_0028CD90(int i, s16 *r, int a, int b, int c) {
    func_001B1890(PS_PACK, i, r[0], r[1], 0, r[2], r[3], a, c, b);
}

//@ func_0028CDE0 0x28CDE0
static void func_0028CDE0(int i, s16 *r, s16 *q, int a, int b, int c) {
    func_001B18F0(PS_PACK, i, r[0], r[1], 0, r[2], r[3], q[0], q[1], q[2], q[3], a, c, b);
}

//@ func_0028CE50 0x28CE50
static void func_0028CE50(int i, s16 *r, s16 *q, int a, int b, f32 sx, f32 sy, int c) {
    func_001B18F0(PS_PACK, i, r[0], r[1], 0, (s16)(r[2] * sx), (s16)(r[3] * sy), q[0], q[1],
                  q[2], q[3], a, c, b);
}

//@ func_0028CF00 0x28CF00
static void func_0028CF00(int i, s16 *r, s16 *q, u8 *a, f32 sx, f32 sy, int b, int c) {
    CpBuf *p = PS_PACK;
    void *t = CP_IMG(p, i);
    func_001B0E20(t, t, r[0], r[1], 0, (s16)(r[2] * sx), (s16)(r[3] * sy), q[0], q[1], q[2], q[3],
                  a, c, b);
}

//@ func_0028CFC0 0x28CFC0
static void func_0028CFC0(int i, s16 *r, int a, int b, int c, f32 sx, f32 sy) {
    f32 v[4];
    v[0] = r[0];
    v[1] = r[1];
    v[2] = 0;
    v[3] = 0;
    func_001B1460(PS_PACK, i, v, a, c, b, sx, sy);
}

//@ func_0028D020 0x28D020
static void func_0028D020(int i, int j, s16 *r, int a, int b, f32 sx, f32 sy, int c) {
    f32 v[4];
    v[0] = r[0];
    v[1] = r[1];
    v[2] = 0;
    v[3] = 0;
    func_001B1970(PS_PACK, i, j, v, a, c, b, sx, sy);
}

//@ func_0028D090 0x28D090
static void func_0028D090(int i, s16 *r, u8 *a, f32 sx, f32 sy, int b, int c) {
    f32 v[4];
    v[0] = r[0];
    v[1] = r[1];
    v[2] = 0;
    v[3] = 0;
    func_001B15B0(PS_PACK, i, v, a, c, b, sx, sy);
}

//@ func_0028D0F0 0x28D0F0
static u64 func_0028D0F0(int i) {
    CpBuf *p = PS_PACK;
    return func_00104FF0(CP_IMG(p, i), 0x1320, 0x3FFC);
}

//@ func_0028D130 0x28D130
static u64 func_0028D130(int i, int j) {
    CpBuf *p = PS_PACK;
    CpEnt *e = p->e;
    u64 a = func_00104B70((u8 *)p + p->size * e[i].idx, 0x1320);
    return func_00107000(a, func_00104D50((u8 *)p + p->size * e[j].idx, 0x3FFC));
}

//@ func_0028D1C0 0x28D1C0
static u64 func_0028D1C0(int i, int a) {
    CpBuf *p = PS_PACK;
    return func_00104F90(CP_IMG(p, i), 0x1320, 0x3FFC, a);
}

/* The 0x810-byte frame family (0x28D210, 0x28E5F0, 0x28EE00, 0x28F610, 0x28FE20, 0x290630): a
   window frame of 3 x 3 sprites (corners, edges, centre) from one image of the pack, as one GS
   packet per sprite (func_00105980 / func_00105A20); x / w in screen pixels, y / h scaled
   640/480 * 448/512 and divided by the SPR 0x154 word (as SceneChapterTitle 0x355230). The six
   differ only in the image, the border sizes and the UV rows / columns, so one macro writes them
   (x2 / x3 must be locals: written inline, the x | y OR of their vertices swaps operands). */
#define PF_X(v) ((v) * 16 + 0x7000)
#define PF_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define PF_SPRITE(u0, v0, u1, v1, xa, ya, xb, yb)                         \
    p = func_00105980(tex, 0);                                            \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);         \
    p[5] = SCE_GS_SET_UV(u0, v0);                                         \
    p[7] = SCE_GS_SET_UV(u1, v1);                                         \
    p[6] = SCE_GS_SET_XYZ(PF_X(xa), PF_Y(ya), 0xFFFE - z);                \
    p[8] = SCE_GS_SET_XYZ(PF_X(xb), PF_Y(yb), 0xFFFE - z);                \
    func_00105A20(p, a);
/* id: pack image; wmin / hmin: smallest w / h; wsub / hsub: border total (w - wsub = centre
   width); xl / yt: left / top border; u1..u3 / v1..v3: UV columns / rows (u0 = v0 = 8) */
#define PS_FRAME(name, id, wmin, wsub, xl, hmin, hsub, yt, u1, u2, u3, v1, v2, v3)          \
    void name(int x, int y, int z, int w, int h, int alpha, int a) {                       \
        u64 tex = func_0028D1C0(id, a);                                                    \
        int sy = y * 640 / 480 * 448 / 512;                                                \
        int cw;                                                                            \
        int ch;                                                                            \
        int x2;                                                                            \
        int x3;                                                                            \
        u64 *p;                                                                            \
        h = h * 640 / 480 * 448 / 512;                                                     \
        if (w < wmin) {                                                                    \
            w = wmin;                                                                      \
        }                                                                                  \
        if (h < hmin) {                                                                    \
            h = hmin;                                                                      \
        }                                                                                  \
        cw = w - wsub;                                                                     \
        ch = h - hsub;                                                                     \
        x2 = cw + (x + xl);                                                                \
        x3 = x + wsub + cw;                                                                \
        PF_SPRITE(8, 8, u1, v1, x, sy, x + xl, sy + yt)                                    \
        PF_SPRITE(u1, 8, u2, v1, x + xl, sy, x2, sy + yt)                                  \
        PF_SPRITE(u2, 8, u3, v1, x2, sy, x3, sy + yt)                                      \
        PF_SPRITE(8, v1, u1, v2, x, sy + yt, x + xl, ch + (sy + yt))                       \
        PF_SPRITE(u1, v1, u2, v2, x + xl, sy + yt, x2, ch + (sy + yt))                     \
        PF_SPRITE(u2, v1, u3, v2, x2, sy + yt, x3, ch + (sy + yt))                         \
        PF_SPRITE(8, v2, u1, v3, x, ch + (sy + yt), x + xl, sy + hsub + ch)                \
        PF_SPRITE(u1, v2, u2, v3, x + xl, ch + (sy + yt), x2, sy + hsub + ch)              \
        PF_SPRITE(u2, v2, u3, v3, x2, ch + (sy + yt), x3, sy + hsub + ch)                  \
    }

/* one textured sprite (colour 0x80, fixed y scale: the frame's PF_Y with SPR 0x154 = 2) at
   screen x / y (pixels; y and h scaled 640/480 * 448 / 512), size w x h, texels u, v, uw x vh,
   depth z. Macros: their arguments are read where they are used (after func_00105980). Texel
   coordinates are `t << 4 | 8` (an OR: `* 16 + 8` folds into the loop IV). Two store orders:
   PS_SPR (colour, UVs, then XYZ) and PS_SPR_X (XYZ first). */
#define PS_UV(t) ((((t)) << 4) | 8)
#define PS_SY(y) ((y) * 640 / 480 * 448 / 512)
#define PS_SPR(tex, x, y, w, h, u, v, uw, vh, z)                                          \
    {                                                                                     \
        u64 *_p = func_00105980(tex, 0);                                                  \
        int _sy;                                                                          \
        _p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);                     \
        _p[5] = SCE_GS_SET_UV(PS_UV(u), PS_UV(v));                                        \
        _p[7] = SCE_GS_SET_UV(PS_UV((u) + (uw)), PS_UV((v) + (vh)));                      \
        _sy = PS_SY(y);                                                                   \
        _p[6] = SCE_GS_SET_XYZ((x) * 16 + 0x7000, _sy * 8 + 0x7900, z);                   \
        _p[8] = SCE_GS_SET_XYZ(((x) + (w)) * 16 + 0x7000, (_sy + PS_SY(h)) * 8 + 0x7900, z); \
        func_00105A20(_p, 0);                                                             \
    }
#define PS_SPR_X(tex, x, y, w, h, u, v, uw, vh, z)                                        \
    {                                                                                     \
        u64 *_p = func_00105980(tex, 0);                                                  \
        int _sy = PS_SY(y);                                                               \
        _p[6] = SCE_GS_SET_XYZ((x) * 16 + 0x7000, _sy * 8 + 0x7900, z);                   \
        _p[8] = SCE_GS_SET_XYZ(((x) + (w)) * 16 + 0x7000, (_sy + PS_SY(h)) * 8 + 0x7900, z); \
        _p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);                     \
        _p[5] = SCE_GS_SET_UV(PS_UV(u), PS_UV(v));                                        \
        _p[7] = SCE_GS_SET_UV(PS_UV((u) + (uw)), PS_UV((v) + (vh)));                      \
        func_00105A20(_p, 0);                                                             \
    }
/* PS_SPR with PS_SY(y) written out in both vertices (no _sy local): the scaled y is then
   computed once into the register that held y + h (func_00290F20, batch 237) */
#define PS_SPR_I(tex, x, y, w, h, u, v, uw, vh, z)                                        \
    {                                                                                     \
        u64 *_p = func_00105980(tex, 0);                                                  \
        _p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);                     \
        _p[5] = SCE_GS_SET_UV(PS_UV(u), PS_UV(v));                                        \
        _p[7] = SCE_GS_SET_UV(PS_UV((u) + (uw)), PS_UV((v) + (vh)));                      \
        _p[6] = SCE_GS_SET_XYZ((x) * 16 + 0x7000, PS_SY(y) * 8 + 0x7900, z);              \
        _p[8] = SCE_GS_SET_XYZ(((x) + (w)) * 16 + 0x7000, (PS_SY(y) + PS_SY(h)) * 8 + 0x7900, z); \
        func_00105A20(_p, 0);                                                             \
    }

//@ func_0028D210 0x28D210
PS_FRAME(func_0028D210, 0x70, 0x10, 0x10, 8, 0x10, 0x10, 8, 0x88, 0x108, 0x188, 0x88, 0x108, 0x188)

/* func_0028DA20: the frame family's 0xBD0 relative (PS_FRAME's 3 x 3 layout and order; image 0x98,
   every column the whole texture width): the middle column is PF_SPRITE, the side pieces are
   4-vertex strips (func_00105C70 / func_00105D10, 0x18 bytes per vertex: RGBAQ, UV, XYZ) whose
   alpha fades from 0 at the outer edge (c0 = left vertices, c1 = right vertices). */
#define PF_C0 SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000)
#define PF_C1 SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000)
#define PF_STRIP(c0, c1, u0, v0, u1, v1, xa, ya, xb, yb)                  \
    p = func_00105C70(tex, 0);                                            \
    p[4] = c0;                                                            \
    p[7] = c1;                                                            \
    p[10] = c0;                                                           \
    p[13] = c1;                                                           \
    p[5] = SCE_GS_SET_UV(u0, v0);                                         \
    p[8] = SCE_GS_SET_UV(u1, v0);                                         \
    p[11] = SCE_GS_SET_UV(u0, v1);                                        \
    p[14] = SCE_GS_SET_UV(u1, v1);                                        \
    p[6] = SCE_GS_SET_XYZ(PF_X(xa), PF_Y(ya), 0xFFFE - z);                \
    p[9] = SCE_GS_SET_XYZ(PF_X(xb), PF_Y(ya), 0xFFFE - z);                \
    p[12] = SCE_GS_SET_XYZ(PF_X(xa), PF_Y(yb), 0xFFFE - z);               \
    p[15] = SCE_GS_SET_XYZ(PF_X(xb), PF_Y(yb), 0xFFFE - z);               \
    func_00105D10(p, a);
//@ func_0028DA20 0x28DA20
static void func_0028DA20(int x, int y, int z, int w, int h, int alpha, int a) {
    u64 tex = func_0028D1C0(0x98, a);
    int sy = y * 640 / 480 * 448 / 512;
    int cw;
    int ch;
    int x2;
    int x3;
    u64 *p;
    h = h * 640 / 480 * 448 / 512;
    if (w < 0xC) {
        w = 0xC;
    }
    if (h < 0xC) {
        h = 0xC;
    }
    cw = w - 0x80;
    ch = h - 0xC;
    x2 = cw + (x + 0x40);
    x3 = x + 0x80 + cw;
    PF_STRIP(PF_C0, PF_C1, 8, 8, 0x178, 0x68, x, sy, x + 0x40, sy + 6)
    PF_SPRITE(8, 8, 0x178, 0x68, x + 0x40, sy, x2, sy + 6)
    PF_STRIP(PF_C1, PF_C0, 8, 8, 0x178, 0x68, x2, sy, x3, sy + 6)
    PF_STRIP(PF_C0, PF_C1, 8, 0x68, 0x178, 0xE8, x, sy + 6, x + 0x40, ch + (sy + 6))
    PF_SPRITE(8, 0x68, 0x178, 0xE8, x + 0x40, sy + 6, x2, ch + (sy + 6))
    PF_STRIP(PF_C1, PF_C0, 8, 0x68, 0x178, 0xE8, x2, sy + 6, x3, ch + (sy + 6))
    PF_STRIP(PF_C0, PF_C1, 8, 0xE8, 0x178, 0x148, x, ch + (sy + 6), x + 0x40, sy + 0xC + ch)
    PF_SPRITE(8, 0xE8, 0x178, 0x148, x + 0x40, ch + (sy + 6), x2, sy + 0xC + ch)
    PF_STRIP(PF_C1, PF_C0, 8, 0xE8, 0x178, 0x148, x2, ch + (sy + 6), x3, sy + 0xC + ch)
}

//@ func_0028E5F0 0x28E5F0
PS_FRAME(func_0028E5F0, 0x75, 0x10, 0x10, 8, 0x20, 0x20, 0x10, 0x88, 0x108, 0x188, 0x108, 0x188, 0x288)

//@ func_0028EE00 0x28EE00
PS_FRAME(func_0028EE00, 0x71, 0x20, 0x22, 0x1A, 0x18, 0x18, 0x10, 0x1A8, 0x208, 0x288, 0x108, 0x1C8, 0x248)

//@ func_0028F610 0x28F610
PS_FRAME(func_0028F610, 0x72, 0x20, 0x22, 8, 0x18, 0x18, 0x10, 0x88, 0xE8, 0x288, 0x108, 0x1C8, 0x248)

//@ func_0028FE20 0x28FE20
PS_FRAME(func_0028FE20, 0x73, 0x20, 0x22, 0x1A, 0x18, 0x18, 8, 0x1A8, 0x208, 0x288, 0x88, 0x148, 0x248)

//@ func_00290630 0x290630
PS_FRAME(func_00290630, 0x74, 0x20, 0x22, 8, 0x18, 0x18, 8, 0x88, 0xE8, 0x288, 0x88, 0x148, 0x248)

//@ func_00290E40 0x290E40
static void func_00290E40(void *msg, int a) {
    int w;
    int h;
    u8 buf[0x208];
    int x;
    int y;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_001475B0(msg, buf, 0xF0, &w, &h);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    w += 0x20;
    h += 0x24;
    x = (0x200 - w) / 2;
    y = 0x170 - h;
    func_0028E5F0(x, y, 0, w, h, a, 0);
    func_00146630(buf, x + 0x10, y + 0x12, 0, 0);
}

//@ func_00290F20 0x290F20
static void func_00290F20(int x, int y, void *msg, int a, int f) {
    int w;
    int h;
    u8 buf[0x208];
    f32 v[4];
    u64 tex;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_001475B0(msg, buf, 0x140, &w, &h);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    w = MAX(w + 0x10, 0x98);
    h += 0x28;
    func_0028D210(x + 0x4A, y + 0x1E, 0, w, h, a, 0);
    func_00146630(buf, x + 0x52, y + 0x26, 0, 0);
    v[0] = x;
    v[1] = y;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0x6F, v, 0x80, 0, 1.0f, 1.0f, 0);
    tex = func_0028D1C0(0x27, 0);
    PS_SPR_I(tex, x - 0x46 + w, y + h, 0x40, 0x18, 0, f ? 0 : 0x18, 0x40, 0x18, 0xFFFE);
    PS_SPR_I(tex, x + 2 + w, y + h, 0x40, 0x18, 0, !f ? 0x30 : 0x48, 0x40, 0x18, 0xFFFE);
}
//@ func_00291330 0x291330
static void func_00291330(int x, int y, void *msg, int a) {
    int w;
    int h;
    u8 buf[0x208];
    f32 v[4];
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_001475B0(msg, buf, 0x140, &w, &h);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    if (h < 0x14) {
        h += 0x10;
        w += 0x10;
        func_0028D210(x + 0x4A, y + 0x2A, 0, w, h, a, 0);
        func_00146630(buf, x + 0x52, y + 0x32, 0, 0);
    } else {
        h += 0x10;
        w += 0x10;
        func_0028D210(x + 0x4A, y + 0x22, 0, w, h, a, 0);
        func_00146630(buf, x + 0x52, y + 0x2A, 0, 0);
    }
    v[0] = x;
    v[1] = y;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0x6F, v, 0x80, 0, 1.0f, 1.0f, 0);
}

//@ func_00291490 0x291490
static void func_00291490(int sel, void *msg, int a) {
    int w;
    int h;
    u8 buf[0x208];
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_001475B0(msg, buf, 0x120, &w, &h);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    w += 0x10;
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    h += 0x18;
    switch (sel) {
    case 0:
        func_0028EE00(0x10, 0x54, 0, w, h, a, 0);
        func_00146630(buf, 0x18, 0x64, 0, 0);
        break;
    case 1:
        func_0028F610(0x1E8 - w, 0x54, 0, w, h, a, 0);
        func_00146630(buf, 0x1F0 - w, 0x64, 0, 0);
        break;
    case 2:
        func_0028FE20(0x10, 0x12C - h, 0, w, h, a, 0);
        func_00146630(buf, 0x18, 0x134 - h, 0, 0);
        break;
    case 3:
        func_00290630(0x1E8 - w, 0x12C - h, 0, w, h, a, 0);
        func_00146630(buf, 0x1F0 - w, 0x134 - h, 0, 0);
        break;
    }
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
}
/* the number of pages of help topic k (func_00299220). An inline defined here, before ps_badge:
   its .sdata template is the first of the unit (0x39C138, batch 257; MWCC emits an inline's
   template where the inline is defined - docs/guide/data.md) */
static inline int ps_pages(int k) {
    u8 n[8] = {1, 2, 1, 5, 2, 2, 4, 2};
    return n[k];
}
/* the pad badge of a human player: row t[i] of image 0x94 (i = the pad index, 5 = none). An
   inline: func_002916A0's and func_002962F0's calls copy from one .sdata template (0x39C140)
   into their own stack slot; written out twice, MWCC emits the template twice. Defined here,
   before func_002948C0, so its template comes before that function's five (batch 241); the
   alpha `a` and the last argument `b` are parameters since func_002916A0 (batch 257) */
static inline void ps_badge(s16 *r, s16 *q, int i, int x, int y, int a, int b) {
    u8 t[5] = {0, 2, 3, 4, 1};
    q[0] = 0;
    q[1] = t[i] * 20;
    q[2] = 0x20;
    q[3] = 0x14;
    r[0] = x;
    r[1] = y;
    r[2] = 0x20;
    r[3] = 0x14;
    func_0028CDE0(0x94, r, q, a, 0, b);
}
/* the players' 0x30-byte records seen from 0x2E48 (as tu_00327170.c's T327Pl) */
typedef struct {
    int f00;
    u8 f04;           /* 0x2E4C + 0x30 * j: the player's pad */
    u8 pad05[0x2C - 5];
    SgBits f2C;       /* 0x2E74 = SgPl.f24: b1 = a human player */
    u8 pad2D[3];
} PsPl48;
typedef struct {
    u8 pad[0x2E48];
    PsPl48 pl[4];
} PsGame48;
#define PS_G48 ((PsGame48 *)D_005BE140)
static void func_00291B50(int sel, int x, int y, int a, int b);
int func_003271D0(void);    /* tu_00327170 */
extern char *const D_003893C8;  /* .rodata string pointer (only func_002916A0) */
extern char *const D_003893D0;  /* .rodata string pointer (only func_002916A0) */
/* player i is a human player, as an int 0 / 1: the original's `bnez; b; daddu 0 / li 1` (the
   0 arm falls through) is `== 0 ? 0 : 1`; `? 1 : 0` gives `beqz`, `!!` / `!= 0` a `sltu`.
   The record's address is computed again at every call (batch 257) */
static inline int ps_human(int i) {
    return SG_GAME->pl[i].f24.b1 == 0 ? 0 : 1;
}

/* the player list of the character-select screen (caller SceneCharaSel func_002AF680): per
   player a frame, the pad icon (row i when human, else row 4), a blinking copy of it between
   two GS ALPHA packets for the player func_003271D0 names, the pad badge (ps_badge) and the
   character's name image; then the help line of the last player with a character (k is unset
   when none has one, as in the original). Batch 257: MATCH in 3 runs - `r` declared before `q`
   (q at 0xA0, r at 0xA8) and ps_human's `== 0 ? 0 : 1` */
//@ func_002916A0 0x2916a0
void func_002916A0(int x, int y, int a) {
    s16 r[4];
    s16 q[4];
    int i;
    int k;
    int c;
        int n;
        int pad;
    for (i = 0; i < 4; i++) {
        n = SG_GAME->pl[i].fD;
                pad = PS_G48->pl[i].f04;
        if (n < 0x1A) {
            c = 0x80;
            k = i;
        } else {
            c = 0x40;
        }
        func_0028DA20(x, y, 0, 0xF0, 0x16, c, a);
        if (ps_human(i)) {
            q[0] = 0;
            q[1] = i * 16;
            q[2] = 0x20;
            q[3] = 0x10;
        } else {
            q[0] = 0;
            q[1] = 0x40;
            q[2] = 0x20;
            q[3] = 0x10;
        }
        r[0] = x + 0x1C;
        r[1] = y + 3;
        r[2] = 0x20;
        r[3] = 0x10;
        func_0028CDE0(0x95, r, q, c, 0, a);
        if (func_003271D0() == i) {
            u64 *p = func_001051D0();
            p[2] = 0x48;
            p[3] = 0x43;
            func_00105310(p, a);
            {
                f32 m = (u32)func_00102090() % 60;
                f32 s = vu0Micro00(3.1415927f * m / 60.0f);
                func_0028CDE0(0x95, r, q, (int)(96.0f * s) + 0x20, 0, a);
            }
            p = func_001051D0();
            p[2] = 0x44 | ((u64)0x80 << 32);
            p[3] = 0x43;
            func_00105310(p, a);
        }
        if (ps_human(i) && pad < 5) {
            ps_badge(r, q, pad, x + 0x58, y, c, a);
        }
        r[0] = x + 0x94;
        r[1] = y + 3;
        r[2] = -1;
        r[3] = -1;
        if (n < 0x1A) {
            func_0028CD90(n + 0xD, r, 0x80, 0, a);
        } else {
            func_0028CD90(0x96, r, 0x80, 0, a);
        }
        y += 0x18;
    }
    func_00291B50(ps_human(k), 4, 0x114, 0x80, a);
    if (ps_human(k)) {
        func_001AD6D0(D_003893C8, 0x80, 2);
    } else {
        func_001AD6D0(D_003893D0, 0x80, 2);
    }
}
//@ func_00291B50 0x291B50
static void func_00291B50(int sel, int x, int y, int a, int b) {
    s16 r[4];
    r[0] = x;
    r[1] = y;
    r[2] = 0x138;
    r[3] = 0x1C;
    func_002A7550(0x3B, r, a, 0, b);
    r[0] = x + 4;
    r[1] = y;
    r[2] = -1;
    r[3] = -1;
    if (sel) {
        func_0028CD90(0x99, r, a, 0, b);
    } else {
        func_0028CD90(0x9A, r, a, 0, b);
    }
}

//@ func_00291C20 0x291C20
static void func_00291C20(int x, int y, int w, int h, int c, int a) {
    u64 tex = func_0028D1C0(0xA6, a);
    u64 *p[3];
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_00105980(tex, 0);
    }
    func_002FB870(p[0], 0xA6, x, y, 0, w, h, c);
    for (i = 0; i < 3; i++) {
        func_00105A20(p[i], a);
    }
}
/* func_00291D20 (batch 237 / 239): a three-tab panel - lerp[4] gives the rectangle / alpha a
   (none: return); when that lerp is not running (ps_busy, as tu_00327170's t327_busy),
   func_0030C740's cursor bar at y 0x5B / 0x7B / 0x139 by sel; then per tab a func_00291C20 bar,
   a tab sprite (image 0xA5, col 0x80 grey for the selected tab, else 0x40) and the on / off
   buttons (0xA3 / 0xA4) for b (2) and c (4). Matched in batch 239 once func_0028CF00 took its
   floats before both trailing ints (the `mov.s f13, f12` before `daddu t0`). */
void func_0030C740(int x, int y, int w, int h, int k, int a);
static inline int ps_busy(PsLerp *l) {
    if (l->len == 0) {
        return 0;
    }
    if (l->time == l->len) {
        return 0;
    }
    return 1;
}
#define PS_RQ(R, Q, rx, ry, rw, rh, qx, qy, qw, qh) \
    Q[0] = qx; Q[1] = qy; Q[2] = qw; Q[3] = qh; \
    R[0] = rx; R[1] = ry; R[2] = rw; R[3] = rh;

//@ func_00291D20 0x291D20
static void func_00291D20(int sel, int b, int c) {
    s16 r[4];
    s16 q[4];
    u8 col[4];
    u8 a;
    int v;
    func_001B4EF0(&D_005C1290.s.lerp[4], r, &a, 0, 1.0f);
    if (a == 0) {
        return;
    }
    if (!ps_busy(&D_005C1290.s.lerp[4])) {
        switch (sel) {
        case 0:
            func_0030C740(-0x3C, 0x5B, 0xC8, 0x20, 0, a);
            break;
        case 1:
            func_0030C740(-0x3C, 0x7B, 0xC8, 0x20, 0, a);
            break;
        case 2:
            func_0030C740(-0x3C, 0x139, 0xC8, 0x20, 0, a);
            break;
        }
    }
    v = sel == 0 ? 0x80 : 0x40;
    col[0] = v;
    col[1] = v;
    col[2] = v;
    col[3] = a;
    func_00291C20(8, 0x79, 0x1F0, 8, a, 0);
    PS_RQ(r, q, 0x12, 0x60, 0x60, 0x20, 0, 0, 0x60, 0x20)
    func_0028CF00(0xA5, r, q, col, 1.0f, 1.0f, 0, 0);
    PS_RQ(r, q, 0xF8, 0x56, 0x60, 0x28, 0, 0, 0x60, 0x28)
    if (b == 0) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0x168, 0x56, 0x60, 0x28, 0, 0x28, 0x60, 0x28)
    if (b == 1) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    func_00291C20(8, 0x99, 0x1F0, 8, a, 0);
    PS_RQ(r, q, 0x12, 0x80, 0x60, 0x20, 0, 0x20, 0x60, 0x20)
    v = sel == 1 ? 0x80 : 0x40;
    col[0] = v;
    col[1] = v;
    col[2] = v;
    col[3] = a;
    func_0028CF00(0xA5, r, q, col, 1.0f, 1.0f, 0, 0);
    PS_RQ(r, q, 0x7C, 0x7A, 0x60, 0x28, 0, 0x50, 0x60, 0x28)
    if (c == 0) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0xD8, 0x7A, 0x60, 0x28, 0, 0x78, 0x60, 0x28)
    if (c == 1) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0x134, 0x7A, 0x60, 0x28, 0, 0xA0, 0x60, 0x28)
    if (c == 2) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0x190, 0x7A, 0x60, 0x27, 0, 0xC8, 0x60, 0x27)
    if (c == 3) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0x12, 0x13D, 0x60, 0x20, 0, 0x40, 0x60, 0x1F)
    v = sel == 2 ? 0x80 : 0x40;
    col[0] = v;
    col[1] = v;
    col[2] = v;
    col[3] = a;
    func_0028CF00(0xA5, r, q, col, 1.0f, 1.0f, 0, 0);
}
/* the picture offsets per character (.rodata, 8 bytes each): u = the texel column, dy = rows
   cut at the top (< 0: the picture starts lower) */
typedef struct {
    s16 u;
    s16 dy;
    s16 pad[2];
} PsOfs;
extern const PsOfs D_0038D1C0[];

/* One player's picture in a row (batch 235): image 4 of the pack img[k] (img[character] when
   f74 == 1) as a 0x60-pixel sprite with an 8-pixel strip under it that fades to alpha 0. The
   work block through a pointer set first (its address before the f74 branch; the img[] offset
   in the load), the offset table read in each MIN / MAX (a `dy` local: 91.7%), the y sum as
   `PS_SY(h + 1) + PS_SY(y)` (operand order of the addu). */
//@ func_002922D0 0x2922d0
static void func_002922D0(int k, int x, int y, int alpha, int a) {
    PsWork *w0 = &D_005C1290;
    int c = SG_GAME->pl[k].fD;
    u64 tex;
    int w;
    int h;
    int u;
    int v;
    int sy;
    u64 *p;
    if (D_005C1290.f74 == 1) {
        k = c;
    }
    func_001B1AF0(w0->img[k], 4, &w, &h);
    tex = func_00104F90(CP_IMG((CpBuf *)w0->img[k], 4), 0x1320, 0x3FFC, a);
    u = D_0038D1C0[c].u;
    v = MAX(0, D_0038D1C0[c].dy);
    y -= MIN(0, D_0038D1C0[c].dy);
    h = MIN(0, D_0038D1C0[c].dy) + 0x54;
    p = func_00105980(tex, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(u), PS_UV(v));
    p[7] = SCE_GS_SET_UV(PS_UV(u + MIN(0x60, w - u)), PS_UV(h + 1 + v));
    sy = PS_SY(y);
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, (PS_SY(h + 1) + PS_SY(y)) * 8 + 0x7900, 0xFFFE);
    func_00105A20(p, a);
    p = func_00105C70(tex, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(u), PS_UV(v + h - 1));
    p[8] = SCE_GS_SET_UV(PS_UV(u + MIN(0x60, w - u)), PS_UV(v + h - 1));
    p[11] = SCE_GS_SET_UV(PS_UV(u), PS_UV(v + h + 7));
    p[14] = SCE_GS_SET_UV(PS_UV(u + MIN(0x60, w - u)), PS_UV(v + h + 7));
    sy = PS_SY(y + h - 1);
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[9] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, (sy + 8) * 8 + 0x7900, 0xFFFE);
    p[15] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, (sy + 8) * 8 + 0x7900, 0xFFFE);
    func_00105D10(p, a);
}
//@ func_00292780 0x292780
static void func_00292780(int x, int y) {
    s16 r[4];
    s16 q[4];
    u8 vis;
    int i;
    func_001B4EF0(&D_005C1290.s.lerp[5], r, &vis, 0, 1.0f);
    if (vis == 0) {
        return;
    }
    func_0028DA20(x, y, 0, 0x200, 0x84, vis, 0);
    x += 0x1C;
    for (i = 0; i < 4; i++) {
        int k = SG_GAME->ord[(u32)i];
        int c = SG_GAME->pl[k].fD;
        func_002922D0(k, x, y + 0xC, vis, 0);
        if (SG_GAME->pl[k].f24.b1) {
            q[0] = 0;
            q[1] = k * 16;
            q[2] = 0x20;
            q[3] = 0x10;
        } else {
            q[0] = 0;
            q[1] = 0x40;
            q[2] = 0x20;
            q[3] = 0x10;
        }
        r[0] = x - 4;
        r[1] = y + 0x68;
        r[2] = 0x20;
        r[3] = 0x10;
        func_0028CDE0(0x95, r, q, vis, 0, 0);
        r[0] = x + 0x1C;
        r[1] = y + 0x68;
        r[2] = -1;
        r[3] = -1;
        func_0028CD90(c + 0xD, r, vis, 0, 0);
        q[0] = 0;
        q[1] = i * 0x34;
        q[2] = 0x28;
        q[3] = 0x34;
        r[0] = x;
        r[1] = y + 0xC;
        r[2] = 0x28;
        r[3] = 0x34;
        func_0028CDE0(0x9C, r, q, vis, 0, 0);
        x += 0x78;
    }
}
//@ func_00292990 0x292990
static void func_00292990(int k, int c, void *pos) {
    QVec v;
    PsIVec a;
    PsIVec b;
    if (func_00251250(&v, pos)) {
        int i = k * 6 + 0x76;
        u64 tex = func_0028D130(i, i + c + 1);
        f32 r = (u32)func_00102090() % 60;
        f32 s = vu0Micro00(6.2831855f * r / 60.0f - 3.1415927f);
        u64 *p;
        v.y = 0.0f + v.y + 2.0f * s;
        v.z -= c;
        p = func_00105980(tex, 0);
        v.x -= 16.0f;
        v.y -= 18.0f;
        vu0FTOI4Vector(&a, &v);
        a.z >>= 4;
        p[6] = SCE_GS_SET_XYZ(a.x, a.y, a.z);
        v.x += 32.0f;
        v.y += 18.0f;
        vu0FTOI4Vector(&b, &v);
        b.z >>= 4;
        p[8] = SCE_GS_SET_XYZ(b.x, b.y, b.z);
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        p[5] = SCE_GS_SET_UV(8, 8);
        p[7] = SCE_GS_SET_UV(0x1F8, 0x238);
        func_00105AE0(p);
    }
}
//@ func_00292BD0 0x292BD0
static void func_00292BD0(void) {
    D_005C1290.pack = func_001026A0(1, 0xD7, 0, 0, 0, 0, "PartsSugo6.c", 1231);
}

//@ func_00292C20 0x292C20
static void func_00292C20(void) {
    func_00292BD0();
    func_00102930(1);
    D_005C1290.f75 = 0;
    D_005C1290.f76 = 6;
    D_005C1290.f77 = 0xFF;
    D_005C1290.f78 = 10;
    D_005C1290.f79 = 10;
    D_005C1290.f7A = 0;
    func_0030C0C0();
}

//@ func_00292C90 0x292C90
static void func_00292C90(void) {
    func_00102E90(D_005C1290.pack);
}

//@ func_00292CB0 0x292CB0
void func_00292CB0(void) {
    PsWork *const w = &D_005C1290;
    int i;
    func_00102FD0(0);
    for (i = 0; i < 26; i++) {
        w->img[i] = func_001026A0(1, i + 0xDA, 0, 0, 0, 0, "PartsSugo6.c", 1269);
    }
    func_00102FD0(1);
    func_00102930(0);
    w->f74 = 1;
}

//@ func_00292D50 0x292D50
void func_00292D50(void) {
    func_00102930(1);
    D_005C1290.f74 = 1;
}

//@ func_00292D80 0x292D80
void func_00292D80(void) {
    PsWork *const w = &D_005C1290;
    void *tmp[4];
    int i;
    for (i = 0; i < 4; i++) {
        u32 k = SG_GAME->pl[i].fD;
        tmp[i] = func_00102D80(0x40, ((func_00102650(1, k + 0xDA) + 0x7FF) >> 11) << 11);
        func_00118E30(tmp[i], w->img[k], func_00102650(1, k + 0xDA));
    }
    for (i = 0; i < 26; i++) {
        func_00102FD0(0);
        func_00102E90(w->img[i]);
        func_00102FD0(1);
        w->img[i] = 0;
    }
    w->img[0] = tmp[0];
    w->img[1] = tmp[1];
    w->img[2] = tmp[2];
    w->img[3] = tmp[3];
    w->f74 = 0;
}

//@ func_00292EA0 0x292EA0
void func_00292EA0(void) {
    PsWork *w = &D_005C1290;
    int i;
    func_00102960();
    func_00102930(1);
    if (w->f74 == 1) {
        func_00102FD0(0);
    }
    for (i = 0; i < 26; i++) {
        if (w->img[i]) {
            func_00102E90(w->img[i]);
            w->img[i] = 0;
        }
    }
    if (w->f74 == 1) {
        func_00102FD0(1);
    }
    w->f74 = 0;
}

//@ func_00292F50 0x292F50
void func_00292F50(void) {
    func_00102FD0(0);
    D_005C1290.f70 = func_001026A0(1, 0xD6, 0, 1, 0, 0, "PartsSugo6.c", 1342);
    D_005C1290.f6C = func_00102D80(0x40, 0x24);
    func_00144060(D_005C1290.f6C, D_005C1290.f70, 0x1320);
    func_00102FD0(1);
}

//@ func_00292FD0 0x292FD0
void func_00292FD0(void) {
    func_00102FD0(0);
    func_00144020(D_005C1290.f6C);
    func_00102E90(D_005C1290.f6C);
    D_005C1290.f6C = 0;
    func_00102E90(D_005C1290.f70);
    D_005C1290.f70 = 0;
    func_00102FD0(1);
}

//@ func_00293030 0x293030
static void func_00293030(void) {
    PsAnimHdr *t = ((PsAnim *)D_005C1290.f6C)->f8;
    u64 *p;
    func_00143ED0(D_005C1290.f6C, ((u32)func_00102090() >> 1) % t->fC, 0);
    PS_SPR_X(func_00107080((void *)0x1320, 0, 0, 0, t->f8, 0xA0), 0, 0, 0x200, 0x180, 0, 0, t->f8,
           0x98, 0);
    p = func_00105730();
    p[3] = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0x40, 0x3F800000);
    p[5] = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0x40, 0x3F800000);
    p[9] = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0, 0x3F800000);
    p[4] = SCE_GS_SET_XYZ(0x7000, -0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE);
    p[6] = SCE_GS_SET_XYZ(0x7640, -0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(0x7000, 0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE);
    p[10] = SCE_GS_SET_XYZ(0x7640, 0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE);
    func_001057D0(p, 0);
    p = func_00105730();
    p[3] = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0, 0x3F800000);
    p[5] = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0x40, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0, 0x3F800000);
    p[9] = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0x40, 0x3F800000);
    p[4] = SCE_GS_SET_XYZ(0x89C0, -0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE);
    p[6] = SCE_GS_SET_XYZ(0x9000, -0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(0x89C0, 0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE);
    p[10] = SCE_GS_SET_XYZ(0x9000, 0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE);
    func_001057D0(p, 0);
}
/* draws a five-row menu panel of the board game, row sel highlighted */
//@ func_002933F0 0x2933f0
static void func_002933F0(u8 sel, int lock) {
    u8 a;
    s16 r[4];
    s16 q[4];
    f32 v[4];
    u64 tex;
    int i;
    func_001B4EF0(&D_005C1290.s.lerp[2], r, &a, 0, 1.0f);
    if (a == 0) {
        return;
    }
    v[0] = 52.0f;
    v[1] = 62.0f;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0x9F, v, a, 0, 1.0f, 1.0f, 0);
    v[0] = 192.0f;
    v[1] = 150.0f;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0xA0, v, a, 0, 1.0f, 1.0f, 0);
    v[0] = 148.0f;
    v[1] = sel * 24 + 0xD2;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0xEB, v, a, 0, 1.0f, 1.0f, 0);
    v[0] = 332.0f;
    v[1] = sel * 24 + 0xD2;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0xEB, v, a, 0, 1.0f, 1.0f, 0);
    if (!ps_busy(&D_005C1290.s.lerp[2])) {
        u64 *p = func_001051D0();
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105310(p, 0);
        {
            f32 m = (u32)func_00102090() % 60;
            f32 s = vu0Micro00(3.1415927f * m / 60.0f);
            int c = (int)(96.0f * s) + 0x20;
            v[0] = 168.0f;
            v[1] = sel * 24 + 0xD2;
            v[2] = 0;
            v[3] = 0;
            func_0028CD50(0xA2, v, c, 0, 1.0f, 1.0f, 0);
        }
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);
        p[3] = 0x43;
        func_00105310(p, 0);
    }
    for (i = 0; i < 5; i++) {
        if (sel == i) {
            tex = func_0028D1C0(0xA1, 0);
        } else {
            tex = func_0028D1C0(0x9E, 0);
        }
        {
            u64 *p = func_00105980(tex, 0);
            int x = 0xC8;       /* locals: the original adds x + w at run time */
            int w = 0x70;
            if (lock) {
                if (i == 0 || i == 4) {
                    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
                } else {
                    p[4] = SCE_GS_SET_RGBAQ(0x20, 0x20, 0x20, a, 0x3F800000);
                }
            } else {
                p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            }
            p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(i * 24));
            p[7] = SCE_GS_SET_UV(PS_UV(0x70), PS_UV(i * 24 + 0x17));
            p[6] = SCE_GS_SET_XYZ((int)((u32)x * 16) + 0x7000, PS_SY(i * 24 + 0xD4) * 8 + 0x7900, 0xFFFE);
            p[8] = SCE_GS_SET_XYZ((x + w) * 16 + 0x7000, (PS_SY(i * 24 + 0xD4) + PS_SY(24)) * 8 + 0x7900, 0xFFFE);
            func_00105A20(p, 0);
        }
        if (a == 0x80) {
            if ((u32)func_00102090() / 15 % 8 == 0 && sel == i) {
                r[0] = 0xC8;
                r[1] = i * 24 + 0xD4;
                r[2] = 0x70;
                r[3] = 0x18;
                q[0] = 0;
                q[1] = i * 24;
                q[2] = 0x70;
                q[3] = 0x17;
                func_001B1B30(r, q, 0, 0, tex, (u32)func_00102090() % 15, 15);
            }
            if ((u32)func_00102090() / 10 % 10 == 0 && sel == i) {
                r[0] = 0xC8;
                r[1] = i * 24 + 0xD4;
                r[2] = 0x70;
                r[3] = 0x18;
                q[0] = 0;
                q[1] = i * 24;
                q[2] = 0x70;
                q[3] = 0x17;
                func_001B1B30(r, q, 0, 0, tex, (u32)func_00102090() % 10, 10);
            }
        }
    }
}
//@ func_00293AB0 0x293AB0
void func_00293AB0(void) {
    D_005C1290.f70 = func_001026A0(1, 0xD8, 0, 1, 0, 0, "PartsSugo6.c", 1492);
    D_005C1290.f6C = func_00102D80(0x40, 0x24);
    func_00144060(D_005C1290.f6C, D_005C1290.f70, 0x1320);
}

//@ func_00293B20 0x293B20
void func_00293B20(void) {
    PsWork *w = &D_005C1290;
    if (w->f6C) {
        func_00144020(w->f6C);
        func_00102E90(w->f6C);
        w->f6C = 0;
        func_00102E90(w->f70);
        w->f70 = 0;
    }
}

/* screen position -> GS XYZ (MiniMap.c's mn_scr) */
static inline u64 ps_scr(QVec *s) {
    PsIVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += 1936.0f;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
/* the part of the vsync counter below n, as a fraction of n */
#define PS_CNT_F(n) ((f32)((u32)func_00102090() % n) / n##.0f)

/* draws the board game's animated background: the current frame of the animated picture, image 1
   of the pack at x, y, three images that drift with the vsync counter, and a strip along the top */
//@ func_00293B70 0x293b70
static void func_00293B70(int x, int y) {
    PsAnimHdr *t = ((PsAnim *)D_005C1290.f6C)->f8;
    QVec v;
    u64 *p;
    func_00143F80(D_005C1290.f6C, ((u32)func_00102090() >> 1) % t->fC);
    p = func_00105980(func_00107080((void *)0x1320, 0, 0, 0, t->f8, 0xA0), 0);
    p[6] = SCE_GS_SET_XYZ(0x7000, 0x7900, 0);
    p[8] = SCE_GS_SET_XYZ(0x9000, 0x8700, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(t->f8), PS_UV(0x98));
    func_00105AE0(p);
    /* image 1: 800 x 480 at x, y */
    p = func_00105980(func_0028D0F0(1), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0x18F), PS_UV(0xEF));
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, PS_SY(y) * 8 + 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ((x + 0x320) * 16 + 0x7000, (PS_SY(y) + PS_SY(0x1E0)) * 8 + 0x7900, 0xFFFE);
    func_00105AE0(p);
    v.z = 0.0f;
    /* images 2, 3, 4 drift with the counter: v is the lower right corner, then the upper left */
    p = func_00105980(func_0028D0F0(2), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0x87), PS_UV(0x77));
    v.x = func_00102090() / 16 % 648;
    v.x += PS_CNT_F(16);
    v.y = func_00102090() / 18 % 344;
    v.y += PS_CNT_F(18);
    p[8] = ps_scr(&v);
    v.x -= 136.0f;
    v.y -= 120.0f;
    p[6] = ps_scr(&v);
    func_00105AE0(p);
    p = func_00105980(func_0028D0F0(3), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0x77), PS_UV(0x6F));
    v.x = (func_00102090() / 32 + 200) % 632;
    v.x += PS_CNT_F(32);
    v.y = (func_00102090() / 20 + 200) % 336;
    v.y += PS_CNT_F(20);
    p[8] = ps_scr(&v);
    v.x -= 120.0f;
    v.y -= 112.0f;
    p[6] = ps_scr(&v);
    func_00105AE0(p);
    p = func_00105980(func_0028D0F0(4), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0xBF), PS_UV(0x77));
    v.x = func_00102090() / 30 % 704;
    v.x += PS_CNT_F(30);
    v.y = (func_00102090() / 48 + 200) % 344;
    v.y += PS_CNT_F(48);
    p[8] = ps_scr(&v);
    v.x -= 192.0f;
    v.y -= 120.0f;
    p[6] = ps_scr(&v);
    func_00105AE0(p);
    /* image 0: a 512 x 128 strip along the top */
    p = func_00105980(func_0028D0F0(0), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0x200), PS_UV(0x80));
    p[6] = SCE_GS_SET_XYZ(0x7000, 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(0x9000, 0x7DA0, 0xFFFE);
    func_00105AE0(p);
    p = func_00106170();
    func_00106210(p, 0);
    func_001062E0(p);
}
/* func_00294590 (select study, docs/notes/select_study.md): the loop's board-table select is
   written into an enum-typed local `n`. An enum target keeps MWCC from rebuilding the if/else
   into a conditional expression, so it stays as branches with its labels 8-aligned (the
   original's nop at the end of the else arm), while the square-owner select below is rebuilt
   as usual (default setting, no pragma). Owns "%5d" (0x38D2A0). Certain: the prototype
   (k, x, y), the stack layout (r 0xE8, q 0xE0, buf[0x80] 0x60, v 0x50), the 6-byte square
   records at 0x2F08 (+0 s16 value, +2 owner, 4 = none). */
typedef enum { PS_SQ_0 } PsSq; /* square index read from D_0038C9F0 (values unknown) */
//@ func_00294590 0x294590
static void func_00294590(int k, int x, int y) {
    s16 r[4];
    s16 q[4];
    u8 buf[0x80];
    f32 v[4];
    const u8 *e;
    u8 *sq;
    int f;
    int i;
    int o;
    int c;
    PsSq n;
    func_00105510();
    v[0] = x;
    v[1] = y;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(0x69, v, 0x80, 0, 1.0f, 1.0f, 0);
    v[0] = x + 9;
    v[1] = y + 9;
    v[2] = 0;
    v[3] = 0;
    if (D_005C127A.size == 1) {
        e = D_0038C9F0 + k * 14;
    } else {
        e = D_0038C9F0 + k * 14 + 0x460;
    }
    func_0028CD50(e[0xB] + 0x2E, v, 0x80, 0, 1.0f, 1.0f, 0);
    f = D_005C127A.size;
    for (i = 0; i < 4; i++) {
        if (f == 1) {
            n = D_0038C9F0[SG_GAME->pl[i].fD * 3 + 0x77E];
        } else {
            n = D_0038C9F0[SG_GAME->pl[i].fD * 3 + 0x77F];
        }
        if (k == n) {
            v[0] = x + 0x51;
            v[1] = y + 0xB;
            v[2] = 0;
            v[3] = 0;
            func_0028CD50(6, v, 0x80, 0, 1.0f, 1.0f, 0);
            break;
        }
    }
    sq = D_005BE140 + k * 6;
    o = sq[0x2F0A];
    if (o != 4) {
        q[0] = 0;
        if (o >= 4) {
            c = 4;
        } else {
            c = SG_GAME->pl[o].f23;
        }
        q[1] = c << 4;
        q[2] = 0x10;
        q[3] = 0x10;
        r[0] = x + 0x41;
        r[1] = y + 0x27;
        r[2] = 0x10;
        r[3] = 0x10;
        func_0028CDE0(0xB, r, q, 0x80, 0, 0);
        func_0019D0B0((char *)buf, SG_GAME->pl[o].fD);
        func_00146F10(buf, x + 0x51, y + 0x27, 0x50, 0x10, 0, 0);
    } else {
        func_00146F10(D_003982A0, x + 0x5B, y + 0x27, 0x50, 0x10, 0, 0);
    }
    func_00120820(buf, "%5d", *(s16 *)(sq + 0x2F08));
    func_0030B500(buf, x + 0x91, y + 0x39, 0, 0);
}

/* a bit as 0 / 1 (the original materialises it with branches before the test) */
#define PS_TF(x) ((x) == 0 ? 0 : 1)
//@ func_002948C0 0x2948C0
static void func_002948C0(int i, int x, int y) {
    s16 r[4];
    s16 q[4];
    u8 buf[0x80];
    f32 v[4];
    u32 j;
    int k;
    u32 n;
    func_00105510();
    k = D_005C127A.ord[i];
    v[0] = x;
    v[1] = y;
    v[2] = 0;
    v[3] = 0;
    func_0028CD50(i + 0x6A, v, 0x80, 0, 1.0f, 1.0f, 0);
    {
        u8 t[8] = {0x36, 0x1B, 0x0A, 0x1B, 0x36, 0x25, 0x0A, 0x25};
        if (PS_TF(SG_GAME->pl[k].f24.b1)) {
            q[0] = 0;
            q[1] = k * 16;
            q[2] = 0x18;
            q[3] = 0x10;
        } else {
            q[0] = 0;
            q[1] = 0x40;
            q[2] = 0x18;
            q[3] = 0x10;
        }
        r[0] = x + t[i * 2];
        r[1] = y + t[i * 2 + 1] - 2;
        r[2] = 0x18;
        r[3] = 0x14;
        func_0028CDE0(0x28, r, q, 0x80, 0, 0);
        v[0] = x + t[i * 2] + 0x1C;
        v[1] = y + t[i * 2 + 1];
        v[2] = 0;
        v[3] = 0;
        func_0028CD50(SG_GAME->pl[k].fD + 0xD, v, 0x80, 0, 1.0f, 1.0f, 0);
    }
    {
        u8 t[8] = {0x3E, 0x34, 0x0F, 0x34, 0x3E, 0x10, 0x0F, 0x10};
        func_00120820(buf, D_003982A4, SG_KEY(k).f0);
        if (SG_KEY(k).f0 < 0) {
            D_0047C0A4[0] = 1;
            D_0047C0A8[0] = 1;
            D_0047C0AC[0] = 1;
            D_0047C0B0[0] = 1;
        } else {
            D_0047C0A4[0] = 6;
            D_0047C0A8[0] = 6;
            D_0047C0AC[0] = 6;
            D_0047C0B0[0] = 6;
        }
        D_0047C0C0[0] = 12.0f;
        D_0047C0C4[0] = 12.0f;
        func_0030B2C0(buf, x + t[i * 2], y + t[i * 2 + 1], 0, 0);
    }
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    {
        u8 t[8] = {0x30, 0x08, 0x20, 0x08, 0x30, 0x38, 0x20, 0x38};
        n = SG_GAME->pl[k].f15;
        for (j = 0; n > j; j++) {
            v[0] = x + t[i * 2] + j * 16;
            v[1] = y + t[i * 2 + 1];
            v[2] = 0;
            v[3] = 0;
            func_0028CD50(5, v, 0x80, 0, 1.0f, 1.0f, 0);
        }
    }
    {
        u8 t[8] = {0x11, 0x09, 0x79, 0x09, 0x11, 0x3B, 0x79, 0x3B};
        func_00120820(buf, "%02d", ((GameChara *)&D_004DEAB0)[SG_GAME->pl[k].fD].f28 + 1);
        D_0047C0C0[0] = 12.0f;
        D_0047C0C4[0] = 12.0f;
        func_0030B2C0(buf, x + t[i * 2], y + t[i * 2 + 1], 0, 0);
    }
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    {
        u8 t[8] = {0x08, 0x19, 0x70, 0x19, 0x08, 0x0B, 0x70, 0x0B};
        v[2] = 0;
        v[3] = 0;
        v[0] = x + t[i * 2];
        v[1] = y + t[i * 2 + 1];
        if (k == D_005C127A.f0F) {
            if (PS_TF(D_005C127A.f0D.b1)) {
                func_0028CD50(0xAC, v, 0x80, 0, 1.0f, 1.0f, 0);
            } else if (PS_TF(D_005C127A.f0D.b2)) {
                func_0028CD50(0xAB, v, 0x80, 0, 1.0f, 1.0f, 0);
            } else if (PS_TF(D_005C127A.f0D.b3)) {
                func_0028CD50(0xAD, v, 0x80, 0, 1.0f, 1.0f, 0);
            }
        } else {
            func_0028CC60(k, 0, v, 0x80, 1.0f, 1.0f, 0, 0);
        }
    }
    {
        s16 t[8] = {0x13, 0x49, 0x91, 0x49, 0x13, 0x07, 0x91, 0x07};
        if (i == D_005C127A.turn) {
            v[2] = 0;
            v[3] = 0;
            v[0] = x + t[i * 2];
            v[1] = y + t[i * 2 + 1];
            {
                f32 m = (u32)func_00102090() % 60;
                f32 s = vu0Micro00(3.1415927f * m / 60.0f);
                f32 sc = 1.0f + s;
                func_0028CD50(7, v, (int)(64.0f - 64.0f * s), 1, sc, sc, 0);
            }
            func_0028CD50(7, v, 0x80, 1, 1.0f, 1.0f, 0);
        }
    }
}
//@ func_00295100 0x295100
void func_00295100(int a, int b, int x, int y) {
    u8 buf[0x80];
    func_0028E5F0(x, y, 0, 0xC0, 0x7C, 0x80, 0);
    func_00146630(D_00398300, x + 0x28, y + 0x12, 0, 0);
    func_00120820(buf, D_00398304);
    func_00146630(buf, x + 0x10, y + 0x24, 0, 0);
    func_00120820(buf, D_00398314, a);
    func_0030B500(buf, x + 0xB0, y + 0x24, 0, 0);
    func_00120820(buf, D_00398308);
    func_00146630(buf, x + 0x10, y + 0x36, 0, 0);
    func_00120820(buf, D_00398314, b);
    func_0030B500(buf, x + 0xB0, y + 0x36, 0, 0);
    func_00120820(buf, D_0039830C);
    func_0030B2C0(buf, x + 0xE, y + 0x48, 0, 0);
    func_00120820(buf, D_00398310);
    func_00146630(buf, x + 0x10, y + 0x5A, 0, 0);
    func_00120820(buf, D_00398314, a + b);
    func_0030B500(buf, x + 0xB0, y + 0x5A, 0, 0);
}
/* a square of the board tables (14 bytes; the small board's from 0x460), as tu_0027C110.c's T27Cell */
typedef struct {
    s16 x;
    s16 z;
    u8 pad4[10];
} PsCell;
static inline PsCell *ps_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (PsCell *)(D_0038C9F0 + sq * 14);
    }
    return (PsCell *)(D_0038C9F0 + sq * 14 + 0x460);
}
/* the home squares: 3 bytes per player kind at D_0038C9F0 + 0x77E (tu_0027C110.c's T27HomeTbl) */
typedef struct {
    u8 big;
    u8 small;
    u8 f2;
} PsHome;
typedef struct {
    u8 pad[0x77E];
    PsHome h[1];
} PsHomeTbl;
#define PS_HT ((PsHomeTbl *)D_0038C9F0)
typedef enum { PS_CNT_SMALL = 0x39, PS_CNT_BIG = 0x50 } PsCnt;
/* the number of squares (ModelSugo6.c's sg_sq_count) */
static inline int ps_mapcount(void) {
    PsCnt n;
    if (D_005C127A.size == 1) {
        n = PS_CNT_BIG;
    } else {
        n = PS_CNT_SMALL;
    }
    return n;
}
/* the colour of player k's marks, 4 = nobody */
static inline int ps_col(int k) {
    if (k >= 4) {
        return 4;
    }
    return SG_GAME->pl[k].f23;
}
static inline int ps_home(int j) {
    PsSq n;
    if (D_005C127A.size == 1) {
        n = PS_HT->h[SG_GAME->pl[j].fD].big;
    } else {
        n = PS_HT->h[SG_GAME->pl[j].fD].small;
    }
    return n;
}
/* 1 = side piece i of player j is hidden */
static inline int ps_hid(int j, int i) {
    if (i == 0) {
        return SG_GAME->pl[j].f24.b4 != 0;
    }
    if (i == 1) {
        return SG_GAME->pl[j].f24.b5 != 0;
    }
    return SG_GAME->pl[j].f24.b6 != 0;
}
#define PS_BM_COL(p) p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000)
#define PS_BM_XYZ(p, X, Y, W, H)                                                        \
    p[6] = SCE_GS_SET_XYZ((X) * 16 + 0x7000, PS_SY(Y) * 8 + 0x7900, 0xFFFE);              \
    p[8] = SCE_GS_SET_XYZ(((X) + (W)) * 16 + 0x7000, (PS_SY(Y) + PS_SY(H)) * 8 + 0x7900, 0xFFFE);

/* draws the board game's small map at x, y: the frame for the board size, a mark in the owner's
   colour on every owned square, the four players' pieces and the side pieces of player k */
//@ func_002952B0 0x2952b0
static void func_002952B0(int x, int y, int k) {
    f32 v[4];
    u64 tex;
    u64 *p;
    int i;
    int j;          /* the second loop's own counter (one i for all three: 97.8%) */
    int cx;
    int cy;
    v[0] = x;
    v[1] = y;
    v[2] = 0;
    v[3] = 0;
    if (D_005C127A.size == 0) {
        func_0028CD50(0x68, v, 0x80, 0, 1.0f, 1.0f, 0);
    } else {
        func_0028CD50(0x67, v, 0x80, 0, 1.0f, 1.0f, 0);
    }
    /* the owned squares: 14 x 14 for a home square, else 8 x 8 */
    tex = func_0028D1C0(9, 0);
    for (i = 0; ps_mapcount() > i; i++) {
        if (D_005BE140[0x2F0A + i * 6] < 4) {
            cx = ps_cell(i)->x * 7 + 8;
            cy = 0x5B - ps_cell(i)->z * 7;
            p = func_00105980(tex, 0);
            p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(ps_col(D_005BE140[0x2F0A + i * 6]) * 8));
            p[7] = SCE_GS_SET_UV(PS_UV(8), PS_UV(ps_col(D_005BE140[0x2F0A + i * 6]) * 8 + 8));
            PS_BM_COL(p);
            if (i == ps_home(D_005BE140[0x2F0A + i * 6])) {
                int bx = cx - 3;    /* locals: the original has x + (cx - 3) */
                int by = cy - 3;
                PS_BM_XYZ(p, x + bx, y + by, 0xE, 0xE)
            } else {
                PS_BM_XYZ(p, x + cx, y + cy, 8, 8)
            }
            func_00105A20(p, 0);
        }
    }
    /* the four players' pieces, player k's larger */
    tex = func_0028D1C0(0xA, 0);
    for (j = 0; j < 4; j++) {
        cx = ps_cell(SG_GAME->pl[j].fF)->x * 7 + 8;
        cy = 0x5B - ps_cell(SG_GAME->pl[j].fF)->z * 7;
        if (k == j) {
            cx -= 2;
            cy -= 2;
        }
        p = func_00105980(tex, 0);
        PS_BM_COL(p);
        p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(ps_col(j) * 8));
        p[7] = SCE_GS_SET_UV(PS_UV(8), PS_UV(ps_col(j) * 8 + 8));
        if (k == j) {
            PS_BM_XYZ(p, x + cx, y + cy, 0xC, 0xC)
        } else {
            PS_BM_XYZ(p, x + cx, y + cy, 8, 8)
        }
        func_00105A20(p, 0);
    }
    /* player k's side pieces that are not hidden */
    tex = func_0028D1C0(8, 0);
    for (i = 0; i < 3; i++) {
        if (!ps_hid(k, i)) {
            cx = ps_cell(SG_GAME->pl[k].f11[i])->x * 7 + 8;
            cy = 0x5B - ps_cell(SG_GAME->pl[k].f11[i])->z * 7;
            p = func_00105980(tex, 0);
            PS_BM_COL(p);
            p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(8));
            p[7] = SCE_GS_SET_UV(PS_UV(8), PS_UV(16));
            PS_BM_XYZ(p, x + cx, y + cy, 8, 8)
            func_00105A20(p, 0);
        }
    }
}
/* A board-game panel (func_0029C7A0): four rows of a rolling strip clipped by a scissor
   (y + 0x10 .. y + 0x68), shifted up by f76 * 8 while it rolls; f75 is the strip's phase (mod
   6). Then the piece colour of player k (4 = none), its two markers, and the roll timer. The
   rect's x is updated (`r[0] +=`) before the other stores of each row (its `lh` is issued first);
   the first scissor goes through its own pointer `a = p + 2` (the original's `addiu a2, v0,
   0x10`), the second through p; func_0028D020's int `c` follows its floats (batch 73 rule). */
//@ func_00295CA0 0x295CA0
static void func_00295CA0(int x, int y, int k) {
    PsWork *w = &D_005C1290;
    u64 *p;
    u64 *a;
    s16 r[4];
    s16 q[4];
    int d;
    int n;
    p = func_001051D0();
    a = p + 2;
    a[0] = SCE_GS_SET_SCISSOR(x, x + 0x108, PS_SY((y + 0x10) / 2), PS_SY((y + 0x68) / 2));
    a[1] = 0x41;
    func_00105310(p, 0);
    d = D_005C1290.f76 * 0x30 / 6;
    r[0] = x + 0x1A;
    r[1] = y - 0xC - d;
    r[2] = 0xDC;
    r[3] = 0x30;
    func_0028CD90(0x2D, r, 0x80, 0, 0);
    r[0] += 0x28;
    r[2] = 0x88;
    r[3] = 0x30;
    q[0] = 0;
    q[1] = (D_005C1290.f75 + 5) % 6 * 0x30;
    q[2] = 0x88;
    q[3] = 0x30;
    func_0028CDE0(0xC, r, q, 0x80, 0, 0);
    r[0] = x + 0x1A;
    r[1] = y + 0x24 - d;
    r[2] = 0xDC;
    r[3] = 0x30;
    func_0028CD90(0x2D, r, 0x80, 0, 0);
    r[0] += 0x28;
    r[2] = 0x88;
    r[3] = 0x30;
    q[0] = 0;
    q[1] = D_005C1290.f75 * 0x30;
    q[2] = 0x88;
    q[3] = 0x30;
    func_0028CDE0(0xC, r, q, 0x80, 0, 0);
    r[0] = x + 0x1A;
    r[1] = y + 0x54 - d;
    r[2] = 0xDC;
    r[3] = 0x30;
    func_0028CD90(0x2D, r, 0x80, 0, 0);
    r[0] += 0x28;
    r[2] = 0x88;
    r[3] = 0x30;
    q[0] = 0;
    q[1] = (D_005C1290.f75 + 1) % 6 * 0x30;
    q[2] = 0x88;
    q[3] = 0x30;
    func_0028CDE0(0xC, r, q, 0x80, 0, 0);
    r[0] = x + 0x1A;
    r[1] = y + 0x84 - d;
    r[2] = 0xDC;
    r[3] = 0x30;
    func_0028CD90(0x2D, r, 0x80, 0, 0);
    r[0] += 0x3C;
    r[2] = 0x60;
    r[3] = 0x30;
    q[0] = 0;
    q[1] = (D_005C1290.f75 + 2) % 6 * 0x30;
    q[2] = 0x60;
    q[3] = 0x30;
    func_0028CDE0(0xC, r, q, 0x80, 0, 0);
    p = func_001051D0();
    p[2] = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
    p[3] = 0x41;
    func_00105310(p, 0);
    if (k >= 4) {
        n = 4;
    } else {
        n = SG_GAME->pl[k].f23;
    }
    r[0] = x;
    r[1] = y;
    r[2] = -1;
    r[3] = -1;
    func_0028D020(0x29, n + 0x29, r, 0x80, 0, 1.0f, 1.0f, 0);
    q[0] = 0;
    q[1] = k * 16;
    q[2] = 0x18;
    q[3] = 0x10;
    r[0] = x + 0x1C;
    r[1] = y + 0x32;
    r[2] = 0x18;
    r[3] = 0x14;
    func_0028CDE0(0x28, r, q, 0x80, 0, 0);
    r[0] = x + 0xD4;
    r[1] = y + 0x32;
    r[2] = 0x18;
    r[3] = 0x14;
    func_0028CDE0(0x28, r, q, 0x80, 0, 0);
    if (w->f76 > 0) {
        w->f76--;
        if (w->f76 == 0) {
            if (w->f77 == 0xFF) {
                w->f76 = 6;
            } else if (w->f77 > 0) {
                w->f77--;
                w->f76 = 6;
            }
            w->f75 = (w->f75 + 5) % 6;
        }
    }
}
//@ func_00296290 0x296290
void func_00296290(void) {
    PsWork *w = &D_005C1290;
    w->f77 = 0xFF;
    if (w->f76 == 0) {
        w->f76 = 6;
    }
}

//@ func_002962C0 0x2962C0
void func_002962C0(void) {
    D_005C1290.f77 = ps_rand_raw() % 2;
}

typedef enum { PS_FALSE, PS_TRUE } PsBool;
/* vertex colours of the fading strips: alpha 0 / 0x80 (func_002962F0, func_00297CC0) */
#define PS_C0 SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000)
#define PS_C1 SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000)
/* func_002962F0's pad indices (batch 241) */
extern u8 D_004E2E32[];             /* pad index of player record 0 (tu_0027C110.c) */
extern u8 D_004E2E7A[];             /* the same, record 1 */
u64 func_0028CCA0(int k, int a, int b, int c);  /* tu_0028CC60 */
/* a 4-vertex strip (func_00105C70) of the colour bar: vertex colours c0..c3, texels u0 / v0 ..
   u1 / v1, screen x0 / y0 .. x1 / y1 (y scaled like PS_SPR) */
#define PS_STRIP4(c0, c1, c2, c3, u0, v0, u1, v1, x0, y0, x1, y1)                         \
    p = func_00105C70(tex, 0);                                                            \
    p[4] = c0;                                                                            \
    p[7] = c1;                                                                            \
    p[10] = c2;                                                                           \
    p[13] = c3;                                                                           \
    p[5] = SCE_GS_SET_UV(PS_UV(u0), PS_UV(v0));                                           \
    p[8] = SCE_GS_SET_UV(PS_UV(u1), PS_UV(v0));                                           \
    p[11] = SCE_GS_SET_UV(PS_UV(u0), PS_UV(v1));                                          \
    p[14] = SCE_GS_SET_UV(PS_UV(u1), PS_UV(v1));                                          \
    p[6] = SCE_GS_SET_XYZ((x0) * 16 + 0x7000, PS_SY(y0) * 8 + 0x7900, 0xFFFE);            \
    p[9] = SCE_GS_SET_XYZ((x1) * 16 + 0x7000, PS_SY(y0) * 8 + 0x7900, 0xFFFE);            \
    p[12] = SCE_GS_SET_XYZ((x0) * 16 + 0x7000, PS_SY(y1) * 8 + 0x7900, 0xFFFE);           \
    p[15] = SCE_GS_SET_XYZ((x1) * 16 + 0x7000, PS_SY(y1) * 8 + 0x7900, 0xFFFE);           \
    func_00105D10(p, 0);

/* the versus screen of the board game (caller func_0029C7A0): the background animation, the
   two players' pictures (func_0028CCA0; one full-screen picture when k1 >= 4, else two
   0x200 x 0xB4 pictures with a fading strip), each player's colour bar with a 144-pixel
   strip, number, name and pad badge. Batch 241: MATCH in 5 runs - the work block through a
   pointer (it lives in s1), PS_SPR_X for the background, the badge as an inline */
//@ func_002962F0 0x2962f0
static void func_002962F0(int k0, int a0, int k1, int a1) {
    PsWork *w = &D_005C1290;
    PsBool on;
    u64 tex;
    u64 *p;
    s16 r[4];
        s16 q[4];
    
    on = PS_TRUE;
    if (k1 >= 4) {
        on = PS_FALSE;
    }
    {
        PsAnimHdr *t = ((PsAnim *)w->f6C)->f8;
        func_00143ED0(w->f6C, ((u32)func_00102090() >> 1) % t->fC, 0);
        PS_SPR_X(func_00107080((void *)0x1320, 0, 0, 0, t->f8, 0xA0), 0, 0, 0x200, 0x180, 0, 0,
                 t->f8, 0x98, 0xFFFE);
    }
    tex = func_0028CCA0(k0, 1, a0, 0);
    if (!on) {
        PS_SPR(tex, 0, 0, 0x200, 0x180, 0, 0, 0x200, 0x180, 0xFFFE)
    } else {
        PS_SPR(tex, -168, 0, 0x200, 0xB4, 0, 0, 0x200, 0xB4, 0xFFFE)
        PS_STRIP4(PS_C1, PS_C1, PS_C0, PS_C0, 0, 0xB4, 0x200, 0xD8, -168, 0xB4, 344, 0xD8)
        PS_SPR(func_0028CCA0(k1, 1, a1, 0), 168, 168, 0x200, 0xB4, 0, 0, 0x200, 0xB4, 0xFFFE)
    }
    tex = func_0028D1C0((k0 >= 4 ? 4 : SG_GAME->pl[k0].f23) + 0xE5, 0);
    PS_SPR(tex, 0, 12, 256, 28, 0, 0, 8, 28, 0xFFFE)
    PS_STRIP4(PS_C1, PS_C0, PS_C1, PS_C0, 0, 0, 8, 28, 256, 12, 400, 40)
    q[0] = 0;
    q[1] = k0 * 16;
    q[2] = 0x20;
    q[3] = 0x10;
    r[0] = 0x10;
    r[1] = 0xF;
    r[2] = 0x28;
    r[3] = 0x14;
    func_0028CDE0(0x95, r, q, 0x80, 0, 0);
    r[0] = 0x40;
    r[1] = 0xF;
    r[2] = 0x58;
    r[3] = 0x14;
    func_0028CD90(SG_GAME->pl[k0].fD + 0xB4, r, 0x80, 0, 0);
    if (SG_GAME->pl[k0].f24.b1 && D_004E2E32[0] != 5) {
        ps_badge(r, q, D_004E2E32[0], 0xAC, 0xF, 0x80, 0);
    }
    if (on) {
        tex = func_0028D1C0((k1 >= 4 ? 4 : SG_GAME->pl[k1].f23) + 0xE5, 0);
        PS_SPR(tex, 256, 346, 256, 28, 0, 0, 8, 28, 0xFFFE)
        PS_STRIP4(PS_C0, PS_C1, PS_C0, PS_C1, 0, 0, 8, 28, 112, 346, 256, 374)
        if (SG_GAME->pl[k1].f24.b1 && D_004E2E7A[0] != 5) {
            ps_badge(r, q, D_004E2E7A[0], 0x134, 0x15D, 0x80, 0);
        }
        q[0] = 0;
        q[1] = k1 * 16;
        q[2] = 0x20;
        q[3] = 0x10;
        r[0] = 0x15C;
        r[1] = 0x15D;
        r[2] = 0x28;
        r[3] = 0x14;
        func_0028CDE0(0x95, r, q, 0x80, 0, 0);
        r[0] = 0x18C;
        r[1] = 0x15D;
        r[2] = 0x58;
        r[3] = 0x14;
        func_0028CD90(SG_GAME->pl[k1].fD + 0xB4, r, 0x80, 0, 0);
    }
}
//@ func_00296C30 0x296C30
static void func_00296C30(int i) {
    s16 r[4];
    s16 q[4];
    int n;
    func_0028DA20(0, 0xB0, 0, 0x200, 0x40, 0x80, 0);
    q[0] = 0;
    q[1] = i * 32;
    q[2] = 0x98;
    q[3] = 0x1F;
    r[0] = 0xB4;
    r[1] = 0x9C;
    r[2] = 0x98;
    r[3] = 0x20;
    func_0028CDE0(0xB1, r, q, 0x80, 0, 0);
    q[0] = 0;
    q[1] = i * 24;
    q[2] = 0x1D0;
    q[3] = 0x18;
    r[0] = 0x18;
    r[1] = 0xBE;
    r[2] = 0x1D0;
    r[3] = 0x18;
    func_0028CDE0(0xB3, r, q, 0x80, 0, 0);
    r[0] = 0x40;
    r[1] = 0xD5;
    r[2] = 0xA8;
    r[3] = 0x14;
    func_0028CD90(0xB2, r, 0x80, 0, 0);
    switch (i) {
    case 0:
        n = 0x1E;
        break;
    case 1:
        n = 0x1F4;
        break;
    case 2:
        n = 0x64;
        break;
    case 3:
        n = 0xA;
        break;
    case 4:
        n = 0x64;
        break;
    case 5:
        n = 7;
        break;
    }
    func_001A7D60(n, 3, 0xE8, 0xD9, 0, 0x10, 0x10, 0x80, 0);
    if (i == 3) {
        q[0] = 0;
        q[1] = 0;
        q[2] = 0xB8;
        q[3] = 0x14;
    } else {
        q[0] = 0;
        q[1] = i * 20;
        q[2] = 0xB8;
        q[3] = 0x14;
    }
    r[0] = 0x118;
    r[1] = 0xD6;
    r[2] = 0xB8;
    r[3] = 0x14;
    func_0028CDE0(0xD8, r, q, 0x80, 0, 0);
}
//@ func_00296E60 0x296E60
static void func_00296E60(int i) {
    s16 r[4];
    s16 q[4];
    func_0028DA20(0, 0xA8, 0, 0x200, 0x30, 0x80, 0);
    q[0] = 0;
    q[1] = i * 32;
    q[2] = 0x98;
    q[3] = 0x1F;
    r[0] = 0xB4;
    r[1] = 0x92;
    r[2] = 0x98;
    r[3] = 0x20;
    func_0028CDE0(0xB1, r, q, 0x80, 0, 0);
    q[0] = 0;
    q[1] = i * 24;
    q[2] = 0x1D0;
    q[3] = 0x18;
    r[0] = 0x18;
    r[1] = 0xB5;
    r[2] = 0x1D0;
    r[3] = 0x18;
    func_0028CDE0(0xB3, r, q, 0x80, 0, 0);
}
//@ func_00296F50 0x296F50
static void func_00296F50(int i, int j) {
    s16 r[4];
    s16 q[4];
    u8 t[5] = {0, 2, 3, 4, 1};
    r[0] = 0xB4;
    r[1] = 0xF0;
    r[2] = 0x98;
    r[3] = 0x68;
    func_0028CD90(0xF7, r, 0x80, 0, 0);
    r[0] = 0x90;
    r[1] = 0x102;
    r[2] = 0xE0;
    r[3] = 0x40;
    func_0028CD90(0xAF, r, 0x80, 0, 0);
    q[0] = 0;
    q[1] = i * 16;
    q[2] = 0x10;
    q[3] = 0x10;
    r[0] = 0xCC;
    r[1] = 0x111;
    r[2] = 0x10;
    r[3] = 0x10;
    func_0028CDE0(0xB0, r, q, 0x80, 0, 0);
    q[0] = 0;
    q[1] = t[j] * 16;
    q[2] = 0x10;
    q[3] = 0x10;
    r[0] = 0x144;
    r[1] = 0x125;
    r[2] = 0x10;
    r[3] = 0x10;
    func_0028CDE0(0xB0, r, q, 0x80, 0, 0);
}
/* func_002970C0 (PartsSugo6, 0x750) - MATCH, batch 288 Part C (study): the parked best with the two XYZ words of the wobble sprite (PS_WOB) built from an s64 y word already shifted, _y0 = (u64)(_sy * 8 + 0x7900) << 16; and the x word in an int local, _a = (int)_x * 16 + 0x7000; _p[6] = (u64)_a | _y0 | ((u64)0xFFFE << 32); (the same for _p[8] with _a reused) - the or then takes the x word as rs (orig or v0, x, y). tools/regwhatif.py: operand order only. The form of RelayCamera func_00343710 (batch 288 Part C). With the x word as (int)_x in the local and * 16 + 0x7000 at the store the first or stays swapped; a second int local for the other store matches too. Check: tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants staging/fixes/PartsSugo6__func_002970C0.c */
/* the swaying copy of a die picture: alpha 128 * (1 - f), shifted by 64 * f */
#define PS_WOB(YF)                                                                        \
    {                                                                                     \
        u64 *_p = func_00105980(tex, 0);                                                  \
        int _sy;                                                                          \
        f32 _x;                                                                           \
        s64 _y0, _y1; int _a;                                                                    \
        _p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - f)), 0x3F800000); \
        _p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));                                        \
        _p[7] = SCE_GS_SET_UV(PS_UV(96), PS_UV(124));                                     \
        _sy = PS_SY((int)(YF));                                                           \
        _y0 = (u64)(_sy * 8 + 0x7900) << 16;                                                           \
        _y1 = (u64)((_sy + PS_SY(124)) * 8 + 0x7900) << 16;                                            \
        _x = 212.0f + 64.0f * f;                                                          \
        _a = (int)_x * 16 + 0x7000; _p[6] = (u64)_a | _y0 | ((u64)0xFFFE << 32);                       \
        _a = (int)(96.0f + _x) * 16 + 0x7000; _p[8] = (u64)_a | _y1 | ((u64)0xFFFE << 32);             \
        func_00105A20(_p, 0);                                                             \
    }

//@ func_002970C0 0x2970c0
static void func_002970C0(int a, int b) {
    PsWork *w = &D_005C1290;
    u64 tex = func_0028D1C0(0xE9, 0);
    s16 r[4];
    f32 f;
    if (D_005C1290.f78 == 10) {
        PS_SPR(tex, 212, 18, 96, 124, 0, 0, 96, 124, 0xFFFE)
        f = 1.0f - (f32)((u32)func_00102090() % 10) / 10.0f;
        PS_WOB(18.0f + 64.0f * f)
    } else {
        PS_SPR(tex, 212, 18, 96, 124, 0, 124, 96, 124, 0xFFFE)
    }
    if (w->f79 == 10) {
        PS_SPR(tex, 212, 246, 96, 124, 0, 0, 96, 124, 0xFFFE)
        f = 1.0f - (f32)(((u32)func_00102090() + 5) % 10) / 10.0f;
        PS_WOB(246.0f - 64.0f * f)
    } else {
        PS_SPR(tex, 212, 246, 96, 124, 0, 124, 96, 124, 0xFFFE)
    }
    if (w->f78 == 10) {
        r[0] = 0xE8;
        r[1] = 0x34;
        r[2] = 0x30;
        r[3] = 0x30;
        func_0028CD90(a + 0xDD, r, 0x80, 0, 0);
        func_001AB080(0xF7, 0x43, 0, 0x80, 0, 0x14, 0x14);
    } else {
        r[0] = 0xD8;
        r[1] = 0x16;
        r[2] = 0x50;
        r[3] = 0x70;
        func_0028CD90(w->f78 + 0xCE, r, 0x80, 0, 0);
    }
    if (w->f79 == 10) {
        r[0] = 0xE8;
        r[1] = 0x118;
        r[2] = 0x30;
        r[3] = 0x30;
        func_0028CD90(b + 0xDD, r, 0x80, 0, 0);
        func_001AB080(0xF7, 0x127, 0, 0x80, 0, 0x14, 0x14);
    } else {
        r[0] = 0xD8;
        r[1] = 0xFA;
        r[2] = 0x50;
        r[3] = 0x70;
        func_0028CD90(w->f79 + 0xCE, r, 0x80, 0, 0);
    }
}
//@ func_00297810 0x297810
void func_00297810(void) {
    D_005C1290.f78 = 10;
    D_005C1290.f79 = 10;
}

//@ func_00297830 0x297830
int func_00297830(void) {
    if (D_005C1290.f78 == 10) {
        D_005C1290.f78 = ps_rand() % 10;
        return 1;
    }
    return 0;
}

//@ func_00297890 0x297890
int func_00297890(void) {
    if (D_005C1290.f79 == 10) {
        D_005C1290.f79 = ps_rand() % 10;
        return 1;
    }
    return 0;
}

//@ func_002978F0 0x2978F0
void func_002978F0(void) {
    D_005C1290.f7A = 0x3C;
}

//@ func_00297900 0x297900
static void func_00297900(void) {
    PsWork *w = &D_005C1290;
    s16 r[4];
    f32 t = (f32)(u32)w->f7A / 60.0f;
    r[0] = 0x100;
    r[1] = 0xC0;
    r[2] = -1;
    r[3] = -1;
    func_0028CFC0(0xAE, r, (int)(128.0f * (1.0f - t)), 1, 0, 1.0f + 3.0f * t, 1.0f + 3.0f * t);
    if (w->f7A > 0) {
        w->f7A--;
    }
}
//@ func_00297A00 0x297A00
void func_00297A00(void) {
    D_005C1290.f7A = 0x3C;
}

//@ func_00297A10 0x297A10
static void func_00297A10(int sel) {
    PsWork *w = &D_005C1290;
    s16 r[4];
    f32 t = (f32)(u32)w->f7A / 60.0f;
    f32 a = 128.0f * (1.0f - t);
    r[0] = 0x100;
    r[1] = 0xC0;
    r[2] = -1;
    r[3] = -1;
    if (sel) {
        func_0028CFC0(0xDC, r, a, 1, 0, 1.0f + 3.0f * t, 1.0f + 3.0f * t);
    } else {
        func_0028CFC0(0xDB, r, a, 1, 0, 1.0f + 3.0f * t, 1.0f + 3.0f * t);
    }
    if (w->f7A > 0) {
        w->f7A--;
    }
}

//@ func_00297B40 0x297B40
static void func_00297B40(int i) {
    PsWork *w = &D_005C1290;
    s16 r[4];
    s16 q[4];
    f32 t = (f32)(u32)w->f7A / 60.0f;
    r[0] = 0x13C;
    r[1] = 0xC0;
    r[2] = -1;
    r[3] = -1;
    func_0028CFC0(0xD9, r, (int)(128.0f * (1.0f - t)), 1, 0, 1.0f + 3.0f * t, 1.0f + 3.0f * t);
    q[0] = 0;
    q[1] = i * 0x4C;
    q[2] = 0x78;
    q[3] = 0x4C;
    r[0] = 0x64;
    r[1] = 0xC0;
    r[2] = 0x78;
    r[3] = 0x4C;
    func_0028CE50(0xDA, r, q, (int)(128.0f * (1.0f - t)), 1, 1.0f + 3.0f * t, 1.0f + 3.0f * t, 0);
    if (w->f7A > 0) {
        w->f7A--;
    }
}
/* the two battle counts (tu_00289F90.c compares them; asm owner) */
extern u32 D_004E2DF4[];
extern u32 D_004E2E3C[];
/* func_00297CC0 (batch 235): the two players' count bars - a 168 x 16 sprite of the player's
   colour (image 0xE5 + SgPl.f23, 4 = none) with an 80-pixel strip fading out towards the
   middle, a caption and the count ("%4d"); the second bar only for a player k1 < 4. The flag
   is an enum local set to TRUE and cleared in an if (the original's slti / bnez over the clear;
   an if / else or an int gives slti $at / beqz / b), the index ternary written `k >= 4 ? 4 :`. */
/* "%4d" (func_00297CC0 / func_002981D0): an 8-byte const array at its place, so it lands
   8-aligned at 0x38D2C8 between func_00296C30's jump table and "%d" (batch 257, guide data.md
   "Short strings spaced 8 apart") */
const char D_0038D2C8[8] = "%4d";
#define PS_HSTRIP(c0, c1, x, y)                                               \
    p = func_00105C70(tex, 0);                                                \
    p[4] = c0;                                                                \
    p[7] = c1;                                                                \
    p[10] = c0;                                                               \
    p[13] = c1;                                                               \
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));                                 \
    p[8] = SCE_GS_SET_UV(PS_UV(8), PS_UV(0));                                 \
    p[11] = SCE_GS_SET_UV(PS_UV(0), PS_UV(28));                               \
    p[14] = SCE_GS_SET_UV(PS_UV(8), PS_UV(28));                               \
    p[6] = SCE_GS_SET_XYZ((x) * 16 + 0x7000, PS_SY(y) * 8 + 0x7900, 0xFFFE);  \
    p[9] = SCE_GS_SET_XYZ(((x) + 80) * 16 + 0x7000, PS_SY(y) * 8 + 0x7900, 0xFFFE); \
    p[12] = SCE_GS_SET_XYZ((x) * 16 + 0x7000, (PS_SY(y) + PS_SY(16)) * 8 + 0x7900, 0xFFFE); \
    p[15] = SCE_GS_SET_XYZ(((x) + 80) * 16 + 0x7000, (PS_SY(y) + PS_SY(16)) * 8 + 0x7900, 0xFFFE); \
    func_00105D10(p, 0);

//@ func_00297CC0 0x297cc0
static void func_00297CC0(int k0, int k1) {
    PsBool on;
    u64 tex;
    u64 *p;
    u8 buf[0x40];
    on = PS_TRUE;
    if (k1 >= 4) {
        on = PS_FALSE;
    }
    tex = func_0028D1C0((k0 >= 4 ? 4 : SG_GAME->pl[k0].f23) + 0xE5, 0);
    PS_SPR(tex, 0, 44, 168, 16, 0, 0, 8, 28, 0xFFFE)
    PS_HSTRIP(PS_C1, PS_C0, 168, 44)
    D_0047C0B8[0] = 3;
    D_0047C0A4[0] = 0x15;
    D_0047C0A8[0] = 0x15;
    D_0047C0AC[0] = 0x15;
    D_0047C0B0[0] = 0x15;
    D_0047C0B4[0] = 6;
    func_00146630(D_003982A8, 0x10, 0x29, 0, 0);
    D_0047C0A4[0] = 0xE;
    D_0047C0A8[0] = 0xE;
    D_0047C0AC[0] = 0xE;
    D_0047C0B0[0] = 0xE;
    D_0047C0B4[0] = 6;
    func_00120820(buf, (char *)D_0038D2C8, D_004E2DF4[0]);
    func_0030B500(buf, 0xA0, 0x29, 0, 0);
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0B4[0] = 5;
    D_0047C0B8[0] = 1;
    if (on) {
        tex = func_0028D1C0((k1 >= 4 ? 4 : SG_GAME->pl[k1].f23) + 0xE5, 0);
        PS_SPR(tex, 344, 326, 168, 16, 0, 0, 8, 28, 0xFFFE)
        PS_HSTRIP(PS_C0, PS_C1, 264, 326)
        D_0047C0B8[0] = 3;
        D_0047C0A4[0] = 0x15;
        D_0047C0A8[0] = 0x15;
        D_0047C0AC[0] = 0x15;
        D_0047C0B0[0] = 0x15;
        D_0047C0B4[0] = 6;
        func_00146630(D_003982A8, 0x154, 0x143, 0, 0);
        D_0047C0A4[0] = 0xE;
        D_0047C0A8[0] = 0xE;
        D_0047C0AC[0] = 0xE;
        D_0047C0B0[0] = 0xE;
        D_0047C0B4[0] = 6;
        func_00120820(buf, (char *)D_0038D2C8, D_004E2E3C[0]);
        func_0030B500(buf, 0x1E4, 0x143, 0, 0);
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        D_0047C0B4[0] = 5;
        D_0047C0B8[0] = 1;
    }
}
//@ func_002981D0 0x2981D0
static void func_002981D0(int x, int y, int c, int k) {
    s16 r[4];
    s16 q[4];
    u8 buf[0x40];
    q[0] = 0;
    q[1] = k * 0x68;
    q[2] = 0xA0;
    q[3] = 0x68;
    r[0] = x;
    r[1] = y;
    r[2] = 0xA0;
    r[3] = 0x68;
    func_0028CDE0(0xEA, r, q, 0x80, 0, 0);
    if (k == 2) {
        D_0047C0B8[0] = 3;
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0B4[0] = 0x15;
        func_00120820(buf, D_003982AC);
        func_00146630(buf, x + 0x3E, y + 0xC, 0, 0);
        func_00120820(buf, D_003982B0);
        func_0030B2C0(buf, x + 0x6A, y + 0x24, 0, 0);
        D_0047C0A4[0] = 1;
        D_0047C0A8[0] = 1;
        D_0047C0AC[0] = 1;
        D_0047C0B0[0] = 1;
        func_00120820(buf, (char *)D_0038D2C8, c);
        func_0030B500(buf, x + 0x6A, y + 0x24, 0, 0);
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        D_0047C0B4[0] = 5;
        D_0047C0B8[0] = 1;
    }
}

//@ func_00298390 0x298390
static void func_00298390(u8 sel) {
    u8 buf[0x100];
    int i;
    u64 *p = func_00105730();
    u64 c = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0x60, 0x3F800000);
    p[3] = c;
    p[5] = c;
    p[7] = c;
    p[9] = c;
    p[4] = SCE_GS_SET_XYZ(0x7000, 0x7900, 0xFFFE);
    p[6] = SCE_GS_SET_XYZ(0x9000, 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(0x7000, 0x8700, 0xFFFE);
    p[10] = SCE_GS_SET_XYZ(0x9000, 0x8700, 0xFFFE);
    func_001057D0(p, 1);
    for (i = 0; i < 2; i++) {
        if (sel == i) {
            D_0047C0B8[0] = 3;
            D_0047C0B4[0] = 4;
            D_0047C0A4[0] = 5;
            D_0047C0A8[0] = 5;
            D_0047C0AC[0] = 5;
            D_0047C0B0[0] = 5;
        } else {
            D_0047C0B8[0] = 1;
            D_0047C0A4[0] = 0;
            D_0047C0A8[0] = 0;
            D_0047C0AC[0] = 0;
            D_0047C0B0[0] = 0;
        }
        switch (i) {
        case 0:
            func_00120C98(buf, D_00396490);
            break;
        case 1:
            func_00120C98(buf, D_00396494);
            break;
        }
        func_00146630(buf, 0xC8, 0xAC + i * 0x1E, 1, 0);
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        D_0047C0B8[0] = 1;
        D_0047C0B4[0] = 5;
    }
}
/* "%d" of the asm func_00298590 (it links to this global by name): defined here so that
   func_00299220's jump table (0x38D2E0) can come from C (batch 257) */
const char D_0038D2D0[8] = "%d";
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
} PsFontB;
extern PsFontB D_0047C0CF[];
int func_00289630(int j);
#define PS_CA SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000)
#define PS_PLI(k) (((int *)&SG_GAME->pl[k])[-2])

#define PS_PANEL_RQ(ry, qv) \
    q[0] = 0;           \
    q[1] = (qv);        \
    q[2] = 0x38;        \
    q[3] = 0x14;        \
    r[0] = x + 0x1E;    \
    r[1] = y + (ry);    \
    r[2] = 0x38;        \
    r[3] = 0x14;

/* one player's panel: a 0x50-wide sprite of image 0xAA with an alpha strip on each side, then
   three numbers (the player's int at 0x2E48 + 0x30 k, func_00289630(k), SgPl.fE), each with a
   func_0028CDE0 bar */
//@ func_00298590 0x298590
static void func_00298590(int k, int x, int y, int alpha, int a) {
    PsWork *w = &D_005C1290;
    int save = D_0047C0CF[0].b1 ? 1 : 0;
    u64 tex;
    u64 *p;
    int tw;
    int th;
    s16 r[4];
    s16 q[4];
    u8 buf[0x18];
    int sy;
    int v;

    func_001B1AF0(w->pack, 0xAA, &tw, &th);
    tex = func_0028D1C0(0xAA, a);
    p = func_00105980(tex, 0);
    p[4] = PS_CA;
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(th));
    sy = PS_SY(y);
    p[6] = SCE_GS_SET_XYZ((x + 0x10) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    func_00105A20(p, a);
    p = func_00105C70(tex, 0);
    p[4] = PS_C0;
    p[7] = PS_CA;
    p[10] = PS_C0;
    p[13] = PS_CA;
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[8] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(0));
    p[11] = SCE_GS_SET_UV(PS_UV(0), PS_UV(th));
    p[14] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(th));
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[9] = SCE_GS_SET_XYZ((x + 0x10) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    p[15] = SCE_GS_SET_XYZ((x + 0x10) * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    func_00105D10(p, a);
    p = func_00105C70(tex, 0);
    p[4] = PS_CA;
    p[7] = PS_C0;
    p[10] = PS_CA;
    p[13] = PS_C0;
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[8] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(0));
    p[11] = SCE_GS_SET_UV(PS_UV(0), PS_UV(th));
    p[14] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(th));
    p[6] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[9] = SCE_GS_SET_XYZ((x + 0x70) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[12] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    p[15] = SCE_GS_SET_XYZ((x + 0x70) * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    func_00105D10(p, a);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0CF[0].b1 = 1;
    PS_PANEL_RQ(8, 0)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
    v = PS_PLI(k);
    if (v <= 0) {
        D_0047C0A4[0] = 1;
        D_0047C0A8[0] = 1;
        D_0047C0AC[0] = 1;
        D_0047C0B0[0] = 1;
    }
    func_00120820(buf, (char *)D_0038D2D0, v);
    func_001471D0(buf, &tw, &th);
    func_0030B2C0(buf, x + ((0x70 - tw) >> 1), y + 0x1C, a, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    PS_PANEL_RQ(0x30, 0x14)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
    func_00120820(buf, (char *)D_0038D2D0, func_00289630(k));
    func_001471D0(buf, &tw, &th);
    func_0030B2C0(buf, x + ((0x70 - tw) >> 1), y + 0x44, a, 0);
    PS_PANEL_RQ(0x58, 0x28)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
    func_00120820(buf, (char *)D_0038D2D0, SG_GAME->pl[k].fE);
    func_001471D0(buf, &tw, &th);
    func_0030B2C0(buf, x + ((0x70 - tw) >> 1), y + 0x6C, a, 0);
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0CF[0].b1 = save ? 1 : 0;
}
//@ func_00298C20 0x298C20
static void func_00298C20(void) {
    s16 r[4];
    s16 q[4];
    int rank[4];
    int i;
    int j;
    int x;
    r[0] = 0xA2;
    r[1] = 0xB;
    r[2] = -1;
    r[3] = -1;
    func_0028CD90(0xA8, r, 0x80, 0, 0);
    x = 0x1C;
    func_00289970(4, rank);
    for (i = 0; i < 4; i++) {
        int k = SG_GAME->ord[(u32)i];
        int c = SG_GAME->pl[k].fD;
        for (j = 0; j < 4; j++) {
            if (k == rank[j]) {
                break;
            }
        }
        func_002922D0(k, x, 0x54, 0x80, 0);
        if (SG_GAME->pl[k].f24.b1) {
            q[0] = 0;
            q[1] = k * 16;
            q[2] = 0x20;
            q[3] = 0x10;
        } else {
            q[0] = 0;
            q[1] = 0x40;
            q[2] = 0x20;
            q[3] = 0x10;
        }
        r[0] = x - 4;
        r[1] = 0x44;
        r[2] = 0x20;
        r[3] = 0x10;
        func_0028CDE0(0x95, r, q, 0x80, 0, 0);
        r[0] = x + 0x1C;
        r[1] = 0x44;
        r[2] = -1;
        r[3] = -1;
        func_0028CD90(c + 0xD, r, 0x80, 0, 0);
        q[0] = 0;
        q[1] = j * 0x38;
        q[2] = 0x68;
        q[3] = 0x38;
        r[0] = x - 4;
        r[1] = 0xB0;
        r[2] = 0x68;
        r[3] = 0x38;
        func_0028CDE0(0xA7, r, q, 0x80, 0, 0);
        func_00298590(k, x - 8, 0xE8, 0x80, 0);
        x += 0x78;
    }
}
//@ func_00298E60 0x298E60
static void func_00298E60(int sel) {
    s16 r[4];
    u64 tex;
    int i;
    int x;
    int y;
    func_0028DA20(0, 0x5A, 0, 0x200, 0xE0, 0x80, 0);
    tex = func_0028D1C0(0xEE, 0);
    for (i = 0; i < 8; i++) {
        if (i != sel) {
            x = (i / 4) * 0xB9 + 0x68;
            y = (i % 4) * 32 + 0x8D;
            PS_SPR(tex, x, y, 0x90, 0x20, 0, i * 32, 0x90, 0x20, 0xFFFE);
        }
    }
    x = (sel / 4) * 0xB9 + 0x68;
    y = (sel % 4) * 32 + 0x8D;
    PS_SPR(func_0028D1C0(0xED, 0), x, y, 0x90, 0x20, 0, sel * 32, 0x90, 0x20, 0xFFFE);
    r[0] = x - 0x20;
    r[1] = y - 4;
    r[2] = -1;
    r[3] = -1;
    func_0028CD90(0xEB, r, 0x80, 0, 0);
    func_001AD6D0(D_003893C4, 0x80, 3);
}
/* func_00299220 (batch 257): help topic k, page sel - the frame, the topic's title (row k of image
   0xF0), the page text, and a bobbing "next page" button while pages follow */
//@ func_00299220 0x299220
static void func_00299220(int k, int sel) {
    s16 r[4];
    s16 q[4];
    u8 buf[0x208];
    char *msg;
    func_0028DA20(0, 0x5A, 0, 0x200, 0xE0, 0x80, 0);
    q[0] = 0;
    q[1] = k * 32;
    q[2] = 0xA8;
    q[3] = 0x20;
    r[0] = 0xA9;
    r[1] = 0x4B;
    r[2] = 0xA8;
    r[3] = 0x20;
    func_0028CDE0(0xF0, r, q, 0x80, 0, 0);
    switch (k) {
    case 0:
        msg = D_0039643C;
        break;
    case 1:
        switch (sel) {
        case 0:
            msg = D_00396440;
            break;
        case 1:
            msg = D_00396444;
            break;
        }
        break;
    case 2:
        msg = D_00396448;
        break;
    case 3:
        switch (sel) {
        case 0:
            msg = D_0039644C;
            break;
        case 1:
            msg = D_00396450;
            break;
        case 2:
            msg = D_00396454;
            break;
        case 3:
            msg = D_00396458;
            break;
        case 4:
            msg = D_0039645C;
            break;
        }
        break;
    case 4:
        switch (sel) {
        case 0:
            msg = D_00396460;
            break;
        case 1:
            msg = D_00396464;
            break;
        }
        break;
    case 5:
        switch (sel) {
        case 0:
            msg = D_00396468;
            break;
        case 1:
            msg = D_0039646C;
            break;
        }
        break;
    case 6:
        switch (sel) {
        case 0:
            msg = D_00396470;
            break;
        case 1:
            msg = D_00396474;
            break;
        case 2:
            msg = D_00396478;
            break;
        case 3:
            msg = D_0039647C;
            break;
        }
        break;
    case 7:
        switch (sel) {
        case 0:
            msg = D_00396480;
            break;
        case 1:
            msg = D_00396484;
            break;
        }
        break;
    }
    if (sel < ps_pages(k) - 1) {
        f32 m = (u32)func_00102090() % 60;
        f32 s = vu0Micro00(3.1415927f * m / 60.0f);
        func_001AB080(0x1C0, 0x11C, 0, (int)(64.0f * s) + 0x40, 0, 0x14, 0x14);
        func_001AD6D0(D_00389378, 0x80, 3);
    } else {
        func_001AD6D0(D_00389364, 0x80, 3);
    }
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    func_001475B0(msg, buf, 0x160, 0, 0);
    func_00146630(buf, 0x50, 0x72, 0, 0);
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
}

/* the pads, read through a pointer: each test loads the address again */
#define PSP_PAD ((Pad68 *)(u8 *)D_0043FA00)
typedef struct { u8 b[0x68]; } PspRd;           /* a pad record seen from its rd (+4) */
static inline int psp_on(int n) { if (!(PSP_PAD[n].f64 & 1)) { return 0; } return 1; }
static inline int psp_ok(int n) {
    if (!psp_on(n)) {
        return 0;
    }
    if ((PSP_PAD[n].f65 & 1) == 1) {
        return 1;
    }
    return 0;
}
/* the right stick (rd[4] / rd[5]); 0x80 = centre, also when the pad is not read */
static inline u8 psp_rx(int n) {
    if (!psp_ok(n)) {
        return 0x80;
    }
    return ((PspRd *)D_0043FA00[0].rd)[n].b[4];
}
static inline u8 psp_ry(int n) {
    if (!psp_ok(n)) {
        return 0x80;
    }
    return ((PspRd *)D_0043FA00[0].rd)[n].b[5];
}
/* v kept inside lo .. hi with the EE's max.s / min.s (noreorder, as vu0.h's blocks) */
static inline f32 psp_clamp(f32 v, f32 lo, f32 hi) {
    f32 r;
    __asm__ __volatile__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(v), "f"(lo), "f"(hi));
    return r;
}
/* moves the camera's target to p, the eye with it */
static inline void psp_look(QVec *p) {
    PsSub *c = &D_005C1290.s;
    vu0CopyVector(c->f240, p);
    vu0CopyVector(c->at, c->f240);
    vu0AddVector(c->eye, c->at, (f32 *)D_0038D300);
}
/* the pad of the player whose turn it is */
#define PSP_CUR (PS_G48->pl[SG_CUR].f04)
int func_0011BAB0(int x);       /* abs */

/* moves the board camera with the current player's right stick */
//@ func_00299650 0x299650
int func_00299650(void) {
    QVec d;
    QVec mat[4];
    PsSub *s = &D_005C1290.s;
    QVec pos = {0};
    int x;
    int y;
    int moved = 0;
    f32 ang;
    if (!psp_ok(PSP_CUR)) {
        return 0;
    }
    x = -(psp_rx(PSP_CUR) - 0x80);
    y = -(psp_ry(PSP_CUR) - 0x80);
    if (func_0011BAB0(x) > 0x40) {
        pos.x = x / 128.0f;
        moved = 1;
    }
    if (func_0011BAB0(y) > 0x40) {
        pos.z = y / 128.0f;
        pos.z *= -1.0f;
        moved = 1;
    }
    if (!moved) {
        return 0;
    }
    vu0SubVector(&d, s->at, s->eye);
    vu0ScaleVector(&d, &d, -1.0f);
    vu0UnitMatrix(mat);
    ang = vu0Micro30(d.x, d.z);
    vu0Micro70(mat, mat, ang);
    vu0ApplyMatrix(&pos, mat, &pos);
    vu0ScaleVector(&pos, &pos, 10.0f);
    vu0AddVector(&pos, &pos, s->at);
    if (D_005C127A.size == 0) {
        pos.x = psp_clamp(pos.x, 1320.0f, 6600.0f);
        pos.z = psp_clamp(pos.z, 0.0f, 2640.0f);
    } else {
        pos.x = psp_clamp(pos.x, 0.0f, 6930.0f);
        pos.z = psp_clamp(pos.z, 0.0f, 3960.0f);
    }
    psp_look(&pos);
    return 1;
}
/* func_00299BF0 (batch 239): the board panels slide in / out - k = 0 / 0xE also move
   SceneCharaSel's bars (its work block D_005C1B00, CsWork: lerp[2..7]); 1 / 2 / 3 / 4: the two
   PsSub boxes lerp[1] out, lerp[0] in, or both (0xE only when PsWork.f588 != 0xF, read through
   p as `lbu 0x508(v1)`). The commands in each case's last-store order (case_stores.py). */
/* SceneCharaSel.c's work block D_005C1B00 (CsWork) seen as its 23 interpolators */
typedef struct {
    int f0;
    void *buf;
    PsLerp lerp[23];
} PsCsW;
extern PsCsW D_005C1B00;
static inline void ps_at(PsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a) {
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->f10 = a;
}
static inline void ps_to(PsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n) {
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->f11 = a;
    l->len = n;
}
//@ func_00299BF0 0x299BF0
void func_00299BF0(u8 k) {
    PsCsW *c = &D_005C1B00;
    PsSub *p = &D_005C1290.s;
    switch (k) {
    case 0:
        ps_to(&c->lerp[2], 0x0, 0x0, 0x200, 0x18, 0x80, 0xf);
        ps_to(&c->lerp[3], 0x0, 0x170, 0x200, 0x10, 0x80, 0xf);
        ps_to(&c->lerp[4], 0x0, -0x10, 0x168, 0x28, 0x0, 0xf);
        ps_to(&c->lerp[6], 0x0, -0x28, 0x130, 0x38, 0x0, 0xf);
        ps_to(&c->lerp[5], 0x98, 0x168, 0x168, 0x28, 0x0, 0xf);
        ps_to(&c->lerp[7], 0xd0, 0x170, 0x130, 0x38, 0x0, 0xf);
        ps_at(&p->lerp[0], 0xc, -0x27, -0x1, -0x1, 0x0);
        ps_to(&p->lerp[0], 0xc, 0xc, -0x1, -0x1, 0x80, 0xf);
        ps_at(&p->lerp[1], 0xc, 0xc, -0x1, -0x1, 0x80);
        ps_to(&p->lerp[1], 0xc, -0x24, -0x1, -0x1, 0x0, 0xf);
        break;
    case 1:
        ps_at(&p->lerp[1], 0xc, 0xc, -0x1, -0x1, 0x80);
        ps_to(&p->lerp[1], 0xc, -0x24, -0x1, -0x1, 0x0, 0xf);
        break;
    case 2:
        ps_at(&p->lerp[0], 0xc, -0x27, -0x1, -0x1, 0x0);
        ps_to(&p->lerp[0], 0xc, 0xc, -0x1, -0x1, 0x80, 0xf);
        break;
    case 3:
        ps_at(&p->lerp[0], 0xc, -0x27, -0x1, -0x1, 0x0);
        ps_to(&p->lerp[0], 0xc, 0xc, -0x1, -0x1, 0x80, 0xf);
        ps_at(&p->lerp[1], 0xc, 0xc, -0x1, -0x1, 0x80);
        ps_to(&p->lerp[1], 0xc, -0x24, -0x1, -0x1, 0x0, 0xf);
        break;
    case 4:
        ps_at(&p->lerp[0], 0xc, -0x27, -0x1, -0x1, 0x0);
        ps_to(&p->lerp[0], 0xc, 0xc, -0x1, -0x1, 0x80, 0xf);
        ps_at(&p->lerp[1], 0xc, 0xc, -0x1, -0x1, 0x80);
        ps_to(&p->lerp[1], 0xc, -0x24, -0x1, -0x1, 0x0, 0xf);
        break;
    case 0xE:
        ps_to(&c->lerp[2], 0x0, -0x18, 0x200, 0x18, 0x80, 0xf);
        ps_to(&c->lerp[3], 0x0, 0x180, 0x200, 0x10, 0x80, 0xf);
        ps_to(&c->lerp[4], 0x0, 0x0, 0x168, 0x28, 0x80, 0xf);
        ps_to(&c->lerp[6], 0x0, 0x0, 0x130, 0x38, 0x80, 0xf);
        ps_to(&c->lerp[5], 0x98, 0x158, 0x168, 0x28, 0x80, 0xf);
        ps_to(&c->lerp[7], 0xd0, 0x148, 0x130, 0x38, 0x80, 0xf);
        if (PS_SUBT(p)->f508 != 0xF) {
            ps_at(&p->lerp[0], 0xc, -0x27, -0x1, -0x1, 0x0);
            ps_to(&p->lerp[0], 0xc, 0xc, -0x1, -0x1, 0x80, 0xf);
            ps_at(&p->lerp[1], 0xc, 0xc, -0x1, -0x1, 0x80);
            ps_to(&p->lerp[1], 0xc, -0x24, -0x1, -0x1, 0x0, 0xf);
        }
        break;
    }
}
//@ func_0029A060 0x29A060
static void func_0029A060(void) {
    PsSub *s = &D_005C1290.s;
    s16 r[4];
    u8 a;
    func_001B4EF0(&D_005C1290.s.lerp[1], r, &a, 0, 1.0f);
    switch (D_005C1290.f588) {
    case 0:
    case 1:
        break;
    case 2:
        func_002A7550(0x5F, r, a, 0, 3);
        break;
    case 3:
        func_002A7550(0x60, r, a, 0, 3);
        break;
    case 4:
        func_0028CD90(0x9D, r, a, 0, 3);
        break;
    case 0xE:
        func_0028CD90(0xEF, r, a, 0, 3);
        break;
    case 0xF:
        break;
    }
    func_001B4EF0(&s->lerp[0], r, &a, 0, 1.0f);
    switch (s->f507) {
    case 0:
    case 1:
        break;
    case 2:
        func_002A7550(0x5F, r, a, 0, 3);
        break;
    case 3:
        func_002A7550(0x60, r, a, 0, 3);
        break;
    case 4:
        func_0028CD90(0x9D, r, a, 0, 3);
        break;
    case 0xE:
        func_0028CD90(0xEF, r, a, 0, 3);
        break;
    case 0xF:
        func_0028CD90(0xEF, r, a, 0, 3);
        break;
    }
}
//@ func_0029A280 0x29A280
void func_0029A280(QVec *pos, int *d) {
    int n;
    int i;
    vu0CopyVector(&D_005C5DB8.e->f5C0, pos);
    n = 0;
    if (d[1] != 0x50) {
        D_005C5DB8.e->f5D0[n++] = 1;
    }
    if (d[3] != 0x50) {
        D_005C5DB8.e->f5D0[n++] = 3;
    }
    if (d[5] != 0x50) {
        D_005C5DB8.e->f5D0[n++] = 5;
    }
    if (d[7] != 0x50) {
        D_005C5DB8.e->f5D0[n++] = 7;
    }
    if (d[0] != 0x50 && d[1] == 0x50 && d[7] == 0x50) {
        D_005C5DB8.e->f5D0[n++] = 0;
    }
    if (d[4] != 0x50 && d[3] == 0x50 && d[5] == 0x50) {
        D_005C5DB8.e->f5D0[n++] = 4;
    }
    if (d[2] != 0x50 && d[1] == 0x50 && d[3] == 0x50) {
        D_005C5DB8.e->f5D0[n++] = 2;
    }
    if (d[6] != 0x50 && d[7] == 0x50 && d[5] == 0x50) {
        D_005C5DB8.e->f5D0[n++] = 6;
    }
    for (i = n; i < 4; i++) {
        D_005C5DB8.e->f5D0[i] = 8;
    }
}
//@ func_0029A5C0 0x29A5C0
static int func_0029A5C0(int j) { /* no return: func_0029B250 tests v0 as it is left */
    PsPadW *w = &D_005C1290.s.padw;
    SgBits *f = &SG_GAME->pl[j].f24;
    u8 *k;
    if (f->b2) {
        w->f20 = 0;
    } else {
        w->f20 = 1;
    }
    if (f->b3) {
        w->f21 = 0;
    } else {
        w->f21 = 1;
    }
    k = (u8 *)&SG_KEY(j);
    w->key[0] = *(u8 *)(D_003690F0[0] + 5 + (u32)k);
    w->key[1] = *(u8 *)(D_003690F0[1] + 5 + (u32)k);
    w->key[2] = *(u8 *)(D_003690F0[2] + 5 + (u32)k);
    w->key[3] = *(u8 *)(D_003690F0[3] + 5 + (u32)k);
    w->key[4] = *(u8 *)(D_003690F0[4] + 5 + (u32)k);
    w->key[5] = *(u8 *)(D_003690F0[5] + 5 + (u32)k);
    w->key[6] = *(u8 *)(D_003690F0[6] + 5 + (u32)k);
    w->key[7] = *(u8 *)(D_003690F0[7] + 5 + (u32)k);
}

/* Writes the pad set-up work copy back into player j's record: the two flags and the eight
   buttons */
//@ func_0029A6F0 0x29a6f0
static void func_0029A6F0(int j) {
    PsPadW *w = &D_005C1290.s.padw;
    PsBool a = w->f20 == 0;
    PsBool b = w->f21 == 0;
    u8 *k;
    int v;
    int o;

    SG_GAME->pl[j].f24.b2 = a ? 1 : 0;
    SG_GAME->pl[j].f24.b3 = b ? 1 : 0;
    k = (u8 *)&SG_KEY(j);
    v = w->key[0];
    o = D_003690F0[0] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[1];
    o = D_003690F0[1] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[2];
    o = D_003690F0[2] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[3];
    o = D_003690F0[3] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[4];
    o = D_003690F0[4] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[5];
    o = D_003690F0[5] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[6];
    o = D_003690F0[6] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[7];
    o = D_003690F0[7] + 5;
    *(u8 *)(o + (u32)k) = v;
}
/* func_0029A830 (batch 239): the pad set-up panel of player j (tu_00327170's func_00327DB0
   calls it), state D_005C1290.f591: 0 = load the player's pad set-up (func_0029A5C0), 1 = the
   option rows f509 (vibration / the key list / OK / back), 2 = the key rows f512, 3 = the key
   f513 for that row (swapped with the row that had it). Returns 1 when the panel closes.
   What made it: the player's pad index read through a record view from 0x2E48 (PsPl48: one
   record address for the b1 test and the pad byte, an int-returning inline taking the record
   pointer, `b1 == 0`), int trig / rep, s / w assigned after them (s first), the busy test of
   lerp[3] written out with its first read on the global and the others through s, the board-UI
   block as a typed view (PsSubX, members f509 / f512 / f513: the PS_SUBT cast made MWCC keep
   their addresses in registers and swapped s0 / s1), `f512 > 1` (gives `slti at`), and no
   default in the state switch. */
void func_00244890(int id, int a1, int a2, int a3, int a4); /* SeManager.h */
void func_0028AF20(int j);  /* tu_00289F90.c */
/* PsPl48 / PsGame48 / PS_G48 (the players' records seen from 0x2E48): above func_002916A0 */
/* the pad buttons of player j (0 for a computer player), as tu_0027C110.c's t27_trig */
static inline int ps_ptrig(PsPl48 *p) {
    if (p->f2C.b1 == 0) {
        return 0;
    }
    return padn_trig(p->f04);
}
static inline int ps_prep(PsPl48 *p) {
    if (p->f2C.b1 == 0) {
        return 0;
    }
    return padn_rep(p->f04);
}
/* PsSub with the board-UI bytes past its end (PsSubT's view as members) */
typedef struct {
    u8 pad0[0x264];
    PsPadW padw;      /* 0x264 */
    PsLerp lerp[6];   /* 0x288 */
    u8 pad300[0x509 - 0x300];
    u8 f509;          /* 0x509 */
    u8 pad50A[0x512 - 0x50A];
    u8 f512;          /* 0x512 */
    u8 f513;          /* 0x513 */
} PsSubX;

//@ func_0029A830 0x29A830
int func_0029A830(int j) {
    PsSubX *s;
    PsPadW *w;
    int trig;
    int rep;
    int busy;
    int i;
    trig = ps_ptrig(&PS_G48->pl[j]);
    rep = ps_prep(&PS_G48->pl[j]);
    s = (PsSubX *)&D_005C1290.s;
    w = &D_005C1290.s.padw;
    if (D_005C1290.s.lerp[3].len == 0) {
        busy = 0;
    } else if (s->lerp[3].time == s->lerp[3].len) {
        busy = 0;
    } else {
        busy = 1;
    }
    switch (D_005C1290.f591) {
    case 0:
        func_0029A5C0(j);
        D_005C1290.f591 = 1;
    case 1:
        if (busy) {
            return 0;
        }
        if (trig & 0x40) {
            switch (s->f509) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005C1290.f591 = 2;
                func_002F9D10(0x17);
                func_002F9D10(0x19);
                s->f513 = 0;
                s->f512 = 0;
                break;
            case 3:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0029A6F0(j);
                return 1;
            }
        } else if (trig & 0x30) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0029A5C0(j);
            return 1;
        } else if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            s->f509 = (s->f509 + 3) % 4;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            s->f509 = (s->f509 + 1) % 4;
        } else if (rep & 0x8000) {
            if (s->f509 == 0) {
                if (w->f20 == 1) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    w->f20 = 0;
                }
            } else if (s->f509 == 1) {
                if (w->f21 == 1) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    w->f21 = 0;
                }
            }
        } else if (rep & 0x2000) {
            if (s->f509 == 0) {
                if (w->f20 == 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    w->f20 = 1;
                }
            } else if (s->f509 == 1) {
                if (w->f21 == 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    w->f21 = 1;
                }
            }
        }
        break;
    case 2:
        if (busy) {
            return 0;
        }
        if (trig & 0x40) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1290.f591 = 3;
            func_0030C130();
            func_002F9D10(0x18);
            s->f513 = w->key[s->f512];
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1290.f591 = 1;
        } else if (trig & 0x800) {
            func_0028AF20(j);
            func_0029A5C0(j);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (rep & 0x1000) {
            if (s->f512 < 2) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                s->f512 = (s->f512 + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                s->f512 = (s->f512 + 3) % 6 + 2;
            }
        } else if (rep & 0x4000) {
            if (s->f512 < 2) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                s->f512 = (s->f512 + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                s->f512 = (s->f512 - 1) % 6 + 2;
            }
        } else if (rep & 0x8000) {
            if (s->f512 > 1) {
                if (s->f512 < 4) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    s->f512 = 0;
                } else {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    s->f512 = 1;
                }
            }
        } else if (rep & 0x2000) {
            if (s->f512 < 2) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                s->f512 += 3;
            }
        }
        break;
    case 3:
        if (busy) {
            return 0;
        }
        if (trig & 0x40) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1290.f591 = 2;
            func_002F9D10(0x19);
            for (i = 0; i < 8; i++) {
                if (s->f513 == w->key[i]) {
                    break;
                }
            }
            w->key[i] = w->key[s->f512];
            w->key[s->f512] = s->f513;
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1290.f591 = 2;
            func_002F9D10(0x19);
        } else if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            s->f513 = (s->f513 + 7) % 8;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            s->f513 = (s->f513 + 1) % 8;
        }
        break;
    
    }
    return 0;
}
/* func_0029B0B0 (batch 83): the 8-row list frame. r / q are copied from MWCC's own .sdata
   templates (0x39C178 / 0x39C180, in this unit's sdata range), the unused rect e is the
   NULL-tested byte clear of `= {0}` (batch 80), and func_0028CF00 takes its floats before the
   trailing ints (the jal delay slot then holds `a`, the batch 73 rule) */
typedef struct { s16 x, y, w, h; } PsBox;

//@ func_0029B0B0 0x29b0b0
static void func_0029B0B0(int x, int y, int z, int w, int h, int alpha, int a, u8 sel) {
    PsBox r = {x + 0xE, y + 6, 0x88, 0x18};
    PsBox q = {0, 0, 0x88, 0x18};
    PsBox e = {0};
    int i;
    e.x = x;
    e.y = r.y - 2;
    e.w = r.w;
    e.h = r.h + 4;
    func_001A9110(x, y, z, w, h, alpha, a);
    func_0030F810(x + 6, y + 6 + sel * 24, z, 0x98, 0x18, alpha, a);
    for (i = 0; i < 8; i++) {
        u8 col[4];
        col[0] = 0x80;
        col[1] = 0x80;
        col[2] = 0x80;
        col[3] = 0x80;
        func_0028CF00(0xF5, &r.x, &q.x, col, 1.0f, 1.0f, 0, a);
        r.y += 0x18;
        q.y += 0x18;
    }
}
extern char *const D_003893A0;  /* .rodata string pointer words: the panel's help lines */
extern char *const D_00389334;
extern char *const D_003893A8;
extern char *const D_003893AC;
/* an option row of the panel: the screen position and the image */
typedef struct {
    int x;
    int y;
    int img;
} PsRow;

/* draws the pad set-up panel of player j (the panel whose input func_0029A830 handles) */
//@ func_0029B250 0x29b250
static void func_0029B250(int j) {
    u8 a;
    u8 col[4];
    s16 out[4];
    PsSubX *s = (PsSubX *)&D_005C1290.s;
    PsWork *p = &D_005C1290;
    PsPadW *w = &D_005C1290.s.padw;
    int i;
    int done;
    done = func_001B4EF0(&D_005C1290.s.lerp[3], out, &a, 0, 1.0f);
    if (a == 0) {
        return;
    }
    switch (D_005C1290.f591) {
    case 0:
        done = func_0029A5C0(j);    /* no return value there: v0 as it is left */
        D_005C1290.f591 = 1;
    case 1: {
        PsRow t[4] = {{0x12, 0x4C, 0xF3}, {0x12, 0x6C, 0xF2}, {0x12, 0x8C, 0xF4}, {0x12, 0x13D, 0xF1}};
        if (done) {
            func_0030C740(-0x3C, t[s->f509].y - 2, 0x100, 0x1C, 0, a);
        }
        {
            PsBox r = {0x12, 0x5C, -1, -1};
            for (i = 0; i < 4; i++) {
                col[0] = col[1] = col[2] = 128.0 * (i == s->f509 ? 1.0 : 0.5);
                col[3] = a;
                r.y = t[i].y;
                func_0028D090(t[i].img, &r.x, col, 1.0f, 1.0f, 0, 0);
            }
        }
        func_001B1890(p->pack, 0xF7, 0xA8, 0xAB, 0, 0xB0, 0x80, a, 0, 0);
        func_001B1890(p->pack, 0xF6, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
        func_001B18F0(p->pack, (1 - w->f20) * 2 + 0xF8, 0x11E, 0x4B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
        func_001B18F0(p->pack, w->f20 * 2 + 0xF9, 0x16A, 0x4B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
        func_001B18F0(p->pack, (1 - w->f21) * 2 + 0xF8, 0x11E, 0x6B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
        func_001B18F0(p->pack, w->f21 * 2 + 0xF9, 0x16A, 0x6B, 0, 0x60, 0x24, 0, 0, 0x60, 0x24, a, 0, 0);
        func_002FBB50(p->pack, 0xA6, 8, 0x89, 0, 0x1F0, 8, a, 0);
        func_001B1890(p->pack, 0xF6, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
        for (i = 0; i < 2; i++) {
            func_002FCC00(p->pack, 0xFF, 0xD, 0xC2 + i * 0x1A, 0x96, 0x1C, i, w->key[i], 0, 0, a);
        }
        for (i = 0; i < 6; i++) {
            func_002FCC00(p->pack, 0xFF, 0x15A, 0xA4 + i * 0x1A, 0x96, 0x1C, i + 2, w->key[i + 2], 0,
                          0, a);
        }
        switch (s->f509) {
        case 0:
        case 1:
            func_001AD6D0(D_003893A0, 0x80, 3);
            break;
        case 2:
        case 3:
            func_001AD6D0(D_00389334, 0x80, 3);
            break;
        }
        break;
    }
    case 2: {
        int i;
        func_001B1890(p->pack, 0xF7, 0xA8, 0xAB, 0, 0xB0, 0x80, a, 0, 0);
        func_001B1890(p->pack, 0xF6, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
        for (i = 0; i < 2; i++) {
            func_002FCC00(p->pack, 0xFF, 0xD, 0xC2 + i * 0x1A, 0x96, 0x1C, i, w->key[i], 0, i == s->f512, a);
        }
        for (i = 0; i < 6; i++) {
            func_002FCC00(p->pack, 0xFF, 0x15A, 0xA4 + i * 0x1A, 0x96, 0x1C, i + 2, w->key[i + 2], 0,
                          i + 2 == s->f512, a);
        }
        func_001AD6D0(D_003893A8, 0x80, 3);
        break;
    }
    case 3:
        func_001B1890(p->pack, 0xF7, 0xA8, 0xAB, 0, 0xB0, 0x80, a, 0, 0);
        func_001B1890(p->pack, 0xF6, 0x9F, 0x94, 0, 0xC0, 0xA0, a, 0, 0);
        for (i = 0; i < 2; i++) {
            func_002FCC00(p->pack, 0xFF, 0xD, 0xC2 + i * 0x1A, 0x96, 0x1C, i, w->key[i], 0, i == s->f512, a);
        }
        for (i = 0; i < 6; i++) {
            func_002FCC00(p->pack, 0xFF, 0x15A, 0xA4 + i * 0x1A, 0x96, 0x1C, i + 2, w->key[i + 2], 0,
                          i + 2 == s->f512, a);
        }
        func_0029B0B0(0xB0, 0x5B, 0, 0xA0, 0xC8, a, 1, s->f513);
        func_001AD6D0(D_003893AC, 0x80, 3);
        break;
    }
}
/* static: its only caller func_0029C020 keeps t7 live across the call */
//@ func_0029BA10 0x29BA10
static void func_0029BA10(int j, f32 *pos) {
    int n[3];
    int i;
    int cnt;
    int t;
    if (j == SG_CUR) {
        PsObjB *o = D_005C5C30.b[SG_GAME->pl[j].f22];
        o->f40 = 1.1f;
        o->f44 = 1.1f;
        o->f48 = 1.1f;
        o->f4C = 0.0f;
        pos[2] += -60.0f;
        return;
    }
    {
        PsObjB *o = D_005C5C30.b[SG_GAME->pl[j].f22];
        o->f40 = 1.0f;
        o->f44 = 1.0f;
        o->f48 = 1.0f;
        o->f4C = 0.0f;
    }
    cnt = 0;
    t = D_005C127A.turn;
    for (i = 1; i < 4; i++) {
        int k = SG_GAME->ord[(i + t) & 3];
        if (SG_GAME->pl[k].fF == SG_GAME->pl[j].fF) {
            n[cnt++] = k;
        }
    }
    if (cnt == 1) {
        if (SG_GAME->pl[SG_CUR].fF == SG_GAME->pl[j].fF) {
            pos[0] += -75.0f;
        } else {
            pos[2] += -60.0f;
        }
    } else if (cnt == 2) {
        if (j == n[0]) {
            pos[0] += -75.0f;
        } else {
            pos[0] += 75.0f;
        }
    } else if (cnt == 3) {
        if (j == n[0]) {
            pos[0] += -75.0f;
        } else if (j == n[2]) {
            pos[0] += 75.0f;
        }
    }
}
//@ func_0029BC70 0x29BC70
void func_0029BC70(void) {
    PsSub *s = &D_005C1290.s;
    if (D_005C1290.s.f507 == 0) {
        D_005C1290.f589 = (D_005C1290.f589 + 4) % 5;
    } else if (s->f507 == 5) {
        D_005C1290.f589 = (D_005C1290.f589 + 1) % 2;
    }
}

//@ func_0029BCF0 0x29BCF0
void func_0029BCF0(void) {
    PsSub *s = &D_005C1290.s;
    if (D_005C1290.s.f507 == 0) {
        D_005C1290.f589 = (D_005C1290.f589 + 1) % 5;
    } else if (s->f507 == 5) {
        D_005C1290.f589 = (D_005C1290.f589 + 1) % 2;
    }
}
/* one PsLerp at rest on x, y, w, h (cur = tgt) */
#define PS_LINIT(L, x, y, w, h)                                                           \
    (L).cur[0] = x;                                                                       \
    (L).cur[1] = y;                                                                       \
    (L).cur[2] = w;                                                                       \
    (L).cur[3] = h;                                                                       \
    (L).tgt[0] = x;                                                                       \
    (L).tgt[1] = y;                                                                       \
    (L).tgt[2] = w;                                                                       \
    (L).tgt[3] = h;                                                                       \
    (L).len = 0;                                                                          \
    (L).time = 0;                                                                         \
    (L).f10 = 0;                                                                          \
    (L).f11 = 0;
//@ func_0029BD70 0x29BD70
void func_0029BD70(void) {
    PsSub *s = &D_005C1290.s;
    PsLerp *l;
    func_00101440(1);
    D_005C1290.f588 = 0;
    D_005C1290.s.f507 = 0;
    func_00179EC0((MmCam *)s);
    D_005C1290.s.at[0] = 0.0f;
    D_005C1290.s.at[1] = 0.0f;
    D_005C1290.s.at[2] = 0.0f;
    D_005C1290.s.at[3] = 1.0f;
    D_0039C4C0 = &D_005C1290.s;   /* not `= s`: the stored address is a copy of s (a1) */
    {
        f32 *a = D_005C1290.s.at;   /* a0 for the operand (register order) */
        vu0AddVector(D_005C1290.s.eye, a, (f32 *)D_0038D300);
    }
    vu0CopyVector((u8 *)D_0039C4C0 + 0x240, (u8 *)D_0039C4C0 + 0x1D0);
    s->f240[0] = 0.0f;
    s->f240[1] = 0.0f;
    s->f240[2] = 0.0f;
    s->f240[3] = 1.0f;
    s->f250[0] = 0.0f;
    s->f250[1] = 0.0f;
    s->f250[2] = 0.0f;
    s->f250[3] = 1.0f;
    s->f260 = 0;
    s->f300 = 0;
    s->f500 = 0;
    s->f502 = 0;
    s->f504 = 0;
    func_00118BC0(s->f505, 2);
    PS_SUBT(s)->f509 = 0;
    PS_SUBT(s)->f50C = 4;
    PS_SUBT(s)->f50D = 4;
    PS_SUBT(s)->f50E = 0;
    PS_SUBT(s)->f50F = 0;
    PS_SUBT(s)->f510 = 1;
    PS_SUBT(s)->f514 = 0;
    PS_SUBT(s)->f515 = 0;
    func_00292C20();
    D_005C1290.f588 = D_005C1290.s.f507;
    D_005C1290.s.f507 = 0;
    PS_LINIT(s->lerp[0], 0xC, -0x24, -1, -1)
    PS_LINIT(s->lerp[1], 0xC, -0x24, -1, -1)
    PS_LINIT(s->lerp[2], 0, 0, -1, -1)
    PS_LINIT(s->lerp[3], 0, 0, -1, -1)
    PS_LINIT(s->lerp[4], 0, 0, -1, -1)
    PS_LINIT(s->lerp[5], 0, 0, -1, -1)
    l = &D_005C1290.s.lerp[2];
    l->tgt[0] = 0;
    l->tgt[1] = 0;
    l->tgt[2] = -1;
    l->tgt[3] = -1;
    l->f11 = 0x80;
    l->len = 0x3C;
    func_00299BF0(0);
}
//@ func_0029C000 0x29C000
void func_0029C000(void) {
    func_00292C90();
}

INCLUDE_RODATA("asm/nonmatchings/PartsSugo6", D_0038D300);
/* a square of the board size s, int and u32 square (tu_0027C110.c's t27_cells / t27_cellsu) */
static inline PsCell *ps_cells(int s, int sq) {
    if (s == 1) {
        return (PsCell *)(D_0038C9F0 + sq * 14);
    }
    return (PsCell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline PsCell *ps_cellsu(int s, u32 sq) {
    if (s == 1) {
        return (PsCell *)(D_0038C9F0 + sq * 14);
    }
    return (PsCell *)(D_0038C9F0 + sq * 14 + 0x460);
}
/* the position of board square n; the first form computes the square's address twice, the second once */
static inline void ps_sqpos(QVec *p, int n) {
    p->x = 330.0f * ps_cells(D_005C127A.size, n)->x;
    p->y = 0.0f;
    p->z = 330.0f * ps_cellsu(D_005C127A.size, n)->z;
    p->w = 1.0f;
}
static inline void ps_sqposi(QVec *p, int n) {
    p->x = 330.0f * ps_cells(D_005C127A.size, n)->x;
    p->y = 0.0f;
    p->z = 330.0f * ps_cells(D_005C127A.size, n)->z;
    p->w = 1.0f;
}
/* side piece k of player j: 1 = hidden (ps_hid with u32 indices), its square, its object */
static inline int ps_hidu(u32 j, u32 k) {
    if (k == 0) {
        return SG_GAME->pl[j].f24.b4 != 0;
    }
    if (k == 1) {
        return SG_GAME->pl[j].f24.b5 != 0;
    }
    return SG_GAME->pl[j].f24.b6 != 0;
}
static inline int ps_sideu(u32 j, u32 k) {
    return SG_GAME->pl[j].f11[k];
}
static inline PsObjD *ps_objdu(u32 j, u32 k) {
    return D_005C5C30.d[j][k];
}
/* one frame of the board camera: the view point and the look-at mark move 60 units a frame
   towards their targets, then every player's piece and side pieces are put on their squares */
//@ func_0029C020 0x29c020
void func_0029C020(void) {
    PsSub *s = &D_005C1290.s;
    int j;
    switch (D_005C1290.s.f507) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0xE:
    case 0xF:
        break;
    case 5: {
        QVec q;
        QVec u;
        QVec p;
        QVec t;
        {
            f32 *b = D_005C1290.s.at;    /* operand registers: b, a declared in this order */
            f32 *a = D_005C1290.s.f240;
            vu0SubVector(&t, a, b);
        }
        if (!(3600.0f < vu0Distance2(&t, (void *)0x700000C0))) {
            f32 *a = s->f240;
            vu0CopyVector(s->at, a);
            vu0AddVector(s->eye, s->at, (f32 *)D_0038D300);
        } else {
            f32 *b = s->at;
            f32 *a = s->f240;
            vu0SubVector(&u, a, b);
            vu0Normalize(&u, &u);
            vu0ScaleVector(&u, &u, 60.0f);
            vu0AddVector(s->at, s->at, &u);
            vu0AddVector(s->eye, s->at, (f32 *)D_0038D300);
        }
        {
            PsSub *w = &D_005C1290.s;
            f32 *c;
            ps_sqpos(&p, D_005C1290.s.f260);
            c = w->f250;
            vu0SubVector(&p, &p, c);
            if (!(3600.0f < vu0Distance2(&p, (void *)0x700000C0))) {
                ps_sqpos(&p, w->f260);
                vu0CopyVector(w->f250, &p);
            } else {
                vu0Normalize(&p, &p);
                vu0ScaleVector(&p, &p, 60.0f);
                vu0AddVector(w->f250, w->f250, &p);
            }
            D_0039C4C0 = s;
        }
        for (j = 0; j < 4; j++) {
            int k;
            ps_sqposi(&q, SG_GAME->pl[j].fF);
            func_0029BA10(j, &q.x);
            vu0CopyVector(D_005C5C30.b[SG_GAME->pl[j].f22]->pos, &q);
            for (k = 0; k < 3; k++) {
                if (!ps_hidu(j, k)) {
                    ps_sqposi(&q, ps_sideu(j, k));
                    vu0CopyVector(ps_objdu(j, k)->pos, &q);
                }
            }
        }
        vu0CopyVector(D_005C5DB8.f->pos, s->f250);
        func_002E8D30(1.0f);
        func_001CF1F0();
        break;
    }
    case 9:
        if (D_005C1290.f7A == 0) {
            s->f507 = 10;
        }
        break;
    case 0xB:
        if (D_005C1290.f7A == 0) {
            s->f507 = 12;
        }
        break;
    }
}
//@ func_0029C750 0x29C750
void func_0029C750(void) {
    PsSub *s = &D_005C1290.s;
    if (D_005C1290.s.f507 == 5) {
        func_002E8E70();
        func_0017A1F0((MmCam *)s);
        func_001CF320();
    }
}
#include "model.h"              /* func_001501D0, func_001504B0 */
extern u8 D_004E2FD9[];         /* the battle's result: 0, 1, 2 (tu_00289F90.c) */
extern char *const D_003893CC;  /* .rodata string pointer words: two help lines */
extern char *const D_003892EC;
int func_003271E0(void);        /* tu_00327170.c */
void func_00150080(void *cam);  /* tu_0014FF00 (asm) */
void func_002E8EB0(void);       /* ModelSugo6.c */
/* PsSub with the board-UI bytes past its end as members (the PS_SUBT cast on each access keeps
   their addresses in registers) */
typedef struct {
    u8 pad0[0x250];
    f32 f250[4];      /* 0x250 */
    int f260;         /* 0x260 */
    u8 pad264[0x300 - 0x264];
    u8 f300;          /* 0x300 */
    u8 pad301[0x500 - 0x301];
    s16 f500;         /* 0x500 */
    s16 f502;         /* 0x502 */
    u8 f504;          /* 0x504 */
    u8 pad505[4];
    u8 f509;          /* 0x509 */
    u8 pad50A[2];
    u8 f50C;          /* 0x50C */
    u8 f50D;          /* 0x50D */
    u8 pad50E[2];
    u8 f510;          /* 0x510 */
    u8 pad511[3];
    u8 f514;          /* 0x514 */
    u8 f515;          /* 0x515 */
} PsSubV;
/* the flag bytes at PsSub + 0x505: which message boxes are up */
#define PS_FLAGS ((SgBits *)D_005C1290.s.f505)

/* draws the board game's 2D parts for the current mode (D_005C1290.s.f507, 0 .. 15) */
//@ func_0029C7A0 0x29c7a0
void func_0029C7A0(void) {
    PsSubV *s = (PsSubV *)&D_005C1290.s;
    int i;
    int on;
    switch (D_005C1290.s.f507) {
    case 0:
        func_00293030();
        func_002933F0(D_005C1290.f589, PS_FLAGS[1].b0 != 0);
        break;
    case 1:
        func_00293030();
        func_002933F0(D_005C1290.f589, PS_FLAGS[1].b0 != 0);
        func_0029B250(s->f510);
        func_00291D20(s->f509, D_005C127A.size, D_005C127A.pad06[0]);
        break;
    case 2:
        func_00293030();
        func_0029B250(s->f510);
        if (func_003271E0() > func_003271D0()) {
            s16 r[4];
            r[0] = 0x10;
            r[1] = 0x30;
            r[2] = -1;
            r[3] = -1;
            func_002A7550(func_003271D0() + 0x53, r, 0x80, 0, 0);
        }
        break;
    case 3:
        func_00293030();
        func_00291D20(s->f509, D_005C127A.size, D_005C127A.pad06[0]);
        func_0029B250(s->f510);
        func_001AD6D0(D_003893CC, 0x80, 3);
        break;
    case 4:
        func_00293030();
        func_00292780(0, 0x7C);
        func_001AD6D0(D_003892EC, 0x80, 3);
        func_00291D20(s->f509, D_005C127A.size, D_005C127A.pad06[0]);
        break;
    case 6:
        func_002962F0(s->f50C, 2, s->f50D, 2);
        if (s->f50D >= 4) {
            func_00296C30(D_004E2DC8[0]);
        } else {
            func_00296E60(D_004E2DC8[0]);
        }
        break;
    case 7:
        func_002962F0(s->f50C, 2, s->f50D, 2);
        func_00296E60(D_004E2DC8[0]);
        func_00296F50(s->f50D, D_004E2E7A[0]);
        break;
    case 8:
        func_002962F0(s->f50C, 2, s->f50D, 2);
        func_00296E60(D_004E2DC8[0]);
        func_002970C0(s->f50C, s->f50D);
        break;
    case 9:
    case 10:
        func_002962F0(s->f50C, 1, s->f50D, 1);
        if (s->f50D >= 4) {
            func_00296C30(D_004E2DC8[0]);
        } else {
            func_00296E60(D_004E2DC8[0]);
        }
        func_00297900();
        break;
    case 11:
        func_002962F0(s->f50C, 1, s->f50D, 1);
        func_00297CC0(s->f50C, s->f50D);
        if (s->f50D >= 4) {
            func_00297A10(D_004E2FD9[0] == 0);
        } else {
            u8 k = s->f50D;
                        if (D_004E2FD9[0] == 0) {
                            k = s->f50C;
                        }
                        func_00297B40(k);
        }
        break;
    case 12:
        func_002962F0(s->f50C, 1, s->f50D, 1);
        func_00297CC0(s->f50C, s->f50D);
        if (s->f50D >= 4) {
            func_00297A10(D_004E2FD9[0] == 0);
            if (D_004E2FD9[0] == 0) {
                func_002981D0(0x150, 0x108, func_0028A7F0(), 2);
            }
        } else {
            u8 k = s->f50D;
                        if (D_004E2FD9[0] == 0) {
                            k = s->f50C;
                        }
                        func_00297B40(k);
        }
        break;
    case 13:
        func_00293B70(0, 0);
        func_00298C20();
        break;
    case 14:
        func_00293030();
        func_00298E60(s->f514);
        break;
    case 15:
        func_00293030();
        func_00299220(s->f514, s->f515);
        break;
    case 5: {
        /* f250's x / z as a share of 330 * square 0's x / square 1's z: they place the map */
        f32 u = s->f250[0] / (330.0f * ps_cell(0)->x);
                f32 v = s->f250[2] / (330.0f * ps_cell(1)->z);
                int x = -466.0f * u + 158.0f * (1.0f - u);
                int y = 110.0f * v + -206.0f * (1.0f - v);
                func_00293B70(x, y);
        D_0039C4C0 = s;
        func_00150080(s);
        func_001501D0();
        func_001504B0(100);
        func_002E8EB0();
        for (i = 0; i < 4; i++) {
                    QVec pos;
                    /* the record pointer steps from the block's base: members at 0x2E50 + .. in the loads */
            SgGame *q = (SgGame *)(D_005BE140 + i * sizeof(SgPl));
                    PsObjB *o = D_005C5C30.b[q->pl[0].f22];
                    vu0CopyVector(&pos, o->pos);
                    if (i != SG_GAME->ord[D_005C127A.turn]) {
                        pos.y -= 230.0f;
                        if (q->pl[0].f14 != 1) {
                            func_00292990(i, i >= 4 ? 4 : q->pl[0].f23, &pos);
                        }
                    }
                }
        func_001CFAC0(0);
        if (SG_GAME->pl[D_005C127A.ord[0]].f14 != 1) {
            func_002948C0(0, 7, 7);
        }
        if (SG_GAME->pl[D_005C127A.ord[1]].f14 != 1) {
            func_002948C0(1, 0x159, 7);
        }
        if (SG_GAME->pl[D_005C127A.ord[2]].f14 != 1) {
            func_002948C0(2, 7, 0x129);
        }
        if (SG_GAME->pl[D_005C127A.ord[3]].f14 != 1) {
            func_002948C0(3, 0x159, 0x129);
        }
        func_00294590(s->f260, 0xAB, 8);
        break;
    }
    }
    if (PS_FLAGS[0].b0) {
        func_002952B0(0xAC, 0x110, SG_CUR);
    }
    if (PS_FLAGS[0].b1) {
        func_00295100(s->f500, s->f502, 0xA0, 0xF4);
    }
    if (PS_FLAGS[0].b2) {
        func_00291490(s->f504, &s->f300, 0x80);
    }
    if (PS_FLAGS[1].b1) {
        func_00291330(2, 0xCC, &s->f300, 0x80);
    }
    if (PS_FLAGS[0].b3) {
        func_00290F20(2, 0xCC, &s->f300, 0x80, PS_FLAGS[0].b4 != 0);
    }
    if (PS_FLAGS[0].b5) {
        func_00290E40(&s->f300, 0x80);
    }
    if (PS_FLAGS[0].b6) {
        func_00295CA0(0x7C, 0x84, SG_CUR);
    }
    if (PS_FLAGS[0].b7) {
        func_00298390(D_005C1290.f589);
    }
    on = 0;
        switch (D_005C1290.s.f507) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 14:
        case 15:
            on = 1;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            break;
        }
        if (on) {
            func_0029A060();
        }
}
