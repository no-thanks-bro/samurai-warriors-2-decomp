/* PartsSugo6.c -- 0x28CD50-0x29D080 (87 functions, 66,352 bytes).
   Staging copy (harness only, not in the build; batches 45, 47, 51, 53): the board-game (sugoroku)
   mode's 2D parts (sprites drawn through cmnparts.c). Functions in address order; a
   function still in asm is a placeholder comment. Notes: docs/notes/batch45.md, batch47.md,
   batch51.md, batch53.md.

   Status: 64 of 87 functions MATCH (harness, --data clean), 31,872 bytes; 5 parked in `#if 0`
   at their places (func_00294590, func_00298390, func_0029A6F0, func_0029B0B0, func_0029C020).
   `static`: func_0029BA10 (above its only caller func_0029C020, still asm). No pragmas.
   Families written as macros: PS_FRAME (the six 0x810-byte frames), PF_STRIP + PF_SPRITE
   (func_0028DA20), PS_SPR / PS_SPR_X (one sprite, two store orders), PS_LINIT (lerp init).
   func_0028CE50's and func_0028CD50's int `c` follow their float parameters; func_0028CF00's
   colour argument is a `u8 *`; func_00105AE0 takes one argument.

   Data the C emits: .rodata "PartsSugo6.c" 0x38D290 (0xD; func_00292BD0 / 292CB0 / 292F50 /
   293AB0 are its only users), "%02d" 0x38D2A8 (5, func_002948C0), jump table 0x38D2B0 (0x18,
   func_00296C30); .sdata templates 0x39C148 / 150 / 158 / 160 / 168 (8 each, func_002948C0) and
   0x39C170 (5 bytes {0, 2, 3, 4, 1}, func_00296F50); .data template 0x36CB10 (0x10, s16[8],
   func_002948C0). "%5d" 0x38D2A0 (func_00294590, parked) is still asm data.
   Data used through externs:
     .bss 0x5C1290-0x5C1834  D_005C1290, the unit's work block (PsWork, 0x5A4); its img[]
                             (0x5C1294) is also read by tu_0028CC60, f75 (0x5C1305) and 0x5C1310
                             by tu_0027C110
     .bss 0x5C127A           D_005C127A turn state (SgTurn view; ModelSugo6.c: u8[] labels)
     .bss 0x5BE140           D_005BE140, the board-game state block (types from ModelSugo6.c)
     .bss 0x5C5C30           D_005C5C30, ModelSugo6.c's object block (b[] = D_005C5C38; e =
                             D_005C5DB8 through its own label)
     .data 0x3690F0          D_003690F0[8] key offsets (StateConfig.c)
     .bss 0x47C0A4..C4       font.c draw state D_0047C0A4..B8 and text cell size C0 / C4
     .rodata                 "%4d" 0x38D2C8 (also func_00297CC0, asm) and string-pointer words
                             D_00396490/94, D_003982A0/A4/AC/B0, D_00398300..14, D_003893C4;
                             D_0038C9F0 (square tables, another unit), D_0038D300 (vector)
     .sbss 0x39C4C0          D_0039C4C0, the current camera pointer (MotionManager.c etc.) */

#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "types.h"
#include "vu0.h"
#include "effect.h"   /* func_001CF1F0 */

/* cmnparts image pack (loaded file): entry i's image is at buf + size * e[i].idx */
typedef struct {
    int idx;
    int f4;
} CpEnt;
typedef struct {
    int f0;
    int f4;
    int size;     /* 0x08 */
    int fC;
    CpEnt e[1];   /* 0x10 */
} CpBuf;
#define CP_IMG(b, i) ((void *)((u8 *)(b) + (b)->size * (b)->e[i].idx))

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
    u8 pad[0x509];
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
    u8 pad58A[0x5A4 - 0x58A];
} PsWork;
extern PsWork D_005C1290;
#define PS_PACK (D_005C1290.pack)

/* .bss 0x5BE140: the board-game state block (asm units; types from ModelSugo6.c): per-player
   records of 0x30 bytes at 0x2E50 (only the bytes read here) */
typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} SgBits;
typedef struct {
    u8 pad00[0xD];
    u8 fD;          /* 0x2E5D + 0x30 * j */
    u8 fE;
    u8 fF;          /* 0x2E5F + 0x30 * j: board square (players on one square are spread out) */
    u8 pad10;
    u8 f11[3];      /* 0x2E61 + 0x30 * j: squares of the three side pieces (func_0029C020) */
    u8 f14;         /* 0x2E64 + 0x30 * j (ModelSugo6.c: second piece model) */
    u8 f15;         /* 0x2E65 + 0x30 * j: count of icons drawn by func_002948C0 */
    u8 pad16[0xC];
    u8 f22;         /* 0x2E72 + 0x30 * j: object index */
    u8 f23;         /* 0x2E73 + 0x30 * j: piece colour */
    SgBits f24;     /* 0x2E74 + 0x30 * j */
    u8 pad25[0xB];
} SgPl;
typedef struct {
    u8 pad[0x2E50];
    SgPl pl[4];     /* 0x2E50 */
    u8 pad2F10[0x313A - 0x2F10];
    u8 ord[4];      /* 0x313A: player of turn slot k (func_0029BA10) */
} SgGame;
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
extern u8 D_005BE140[];
#define SG_GAME ((SgGame *)D_005BE140)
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

void func_00144020(void *p);
void func_00144060(void *p, void *file, int vram);
void func_0030C0C0(void);

/* scratchpad LCG (0x7000015C), as rand_sp / rand_raw elsewhere */
static inline u32 ps_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}
static inline u32 ps_rand_raw(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return SPR(u32, 0x15C) >> 16;
}

/* cmnparts.c (asm) */
void func_001B0E20(void *tim, void *clut, int x, int y, int z, int w, int h, int u, int v,
                   int uw, int vh, int a, int b, int c);
void func_001B1460(CpBuf *p, int i, f32 *pos, int a, int b, int c, f32 sx, f32 sy);
void func_001B15B0(CpBuf *p, int i, f32 *pos, int a, int b, int c, f32 sx, f32 sy);
void func_001B1890(CpBuf *p, int i, int x, int y, int z, int w, int h, u8 a, int b, int c);
void func_001B18F0(CpBuf *p, int i, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, int a, int b, int c);
void func_001B1970(CpBuf *p, int i, int j, f32 *pos, int a, int b, int c, f32 sx, f32 sy);
/* texture helpers (tu_00104560 / tu_00104F90, asm) */
int func_00104B70(void *tim, int vram);
int func_00104D50(void *tim, int cbp);
u64 func_00104FF0(void *tim, int vram, int cbp);
u64 func_00107000(int a, int b);    /* (SceneChapterTitle.c) */
void func_002FB870(u64 *p, int i, int a, int b, int c, int d, int e, int f); /* tu_002F9D10 (asm) */
/* font.c (asm): text layout (w / h out) and draw; MovieTelop.c declares them with ints for
   the pointers */
void func_001475B0(void *msg, void *buf, int w, int *pw, int *ph);
void func_00146630(void *buf, int x, int y, int a, int *b);
extern f32 D_0047C0C0[];            /* .bss: text cell width / height (MovieTelop.c) */
extern f32 D_0047C0C4[];
void func_0017A1F0(void *cam);      /* MotionManager.c (MmCam *) */
void func_001CF320(void);           /* effect.c */
void func_002E8E70(void);           /* ModelSugo6.c */
void func_002A7550(int i, s16 *r, u8 a, int b, int c);  /* SceneTitle (asm): its 0x28CD90 */
/* font.c (asm) .bss draw state: colour / mode words set around text draws (MovieTelop.c
   declares D_0047C0B4 the same way) */
extern int D_0047C0A4[];
extern int D_0047C0A8[];
extern int D_0047C0AC[];
extern int D_0047C0B0[];
extern int D_0047C0B4[];
extern int D_0047C0B8[];
void func_0030B500(void *buf, int x, int y, int a, int *b);   /* font (asm): text draw variants */
void func_0030B2C0(void *buf, int x, int y, int a, int *b);
void *func_00105730(void);                  /* (im_manager.c) full-screen GS packet */
void func_001057D0(void *h, int k);
void func_001A9110(int x, int y, int z, int w, int h, int alpha, int a);  /* tu_001A8A00 frame */
void func_0030F810(int x, int y, int z, int w, int h, int alpha, int a);  /* (saveload) bar */
int func_001B4EF0(PsLerp *l, s16 *out, u8 *outb, int linear, f32 scale);  /* Bullet.c */
/* .rodata pointer words (tu_00308A80's range in the file map; only users here) */
extern char *const D_00396490;
extern char *const D_00396494;
extern char *const D_003982AC;
extern char *const D_003982B0;
extern char *const D_00398300;
extern char *const D_00398304;
extern char *const D_00398308;
extern char *const D_0039830C;
extern char *const D_00398310;
extern char *const D_00398314;
extern char D_0038D2C8[];   /* .rodata "%4d" (this unit; also func_00297CC0, asm) */
extern char *const D_003893C4;  /* .rodata string pointer (0x37C528 block) */
void func_001AD6D0(char *s, int a, int b);  /* (StateConfig.c) */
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
void func_00143ED0(void *o, int k, int c);
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) PsIVec;
int func_00251250(QVec *out, void *pos);    /* tu_0024xxxx (asm): world -> screen, 0 = off */
void func_00105AE0(u64 *p);                 /* (tu_00104F90, asm): packet submit (one argument: a1 is not set) */
/* this unit, still asm */
void func_0028DA20(int a, int b, int c, int d, int e, int f, int g);
void func_002922D0(int k, int x, int y, int a, int b);
void func_00298590(int k, int x, int y, int a, int b);
void func_00289970(int n, int *out);        /* tu_00289490 (asm): players in rank order */
void func_001A7D60(int n, int k, int x, int y, int z, int w, int h, int alpha, int a); /* number */
void func_0028E5F0(int a, int b, int c, int d, int e, int f, int g);
/* batch 53 */
extern u8 D_0038C9F0[];         /* another unit's .rodata: square tables, strides 3 and 14 (as ModelSugo6.c) */
extern char *const D_003982A0;  /* .rodata string pointer words (tu_00308A80's map range) */
extern char *const D_003982A4;
void func_0019D0B0(void *buf, int n);                                   /* (asm) name of n */
void func_00146F10(void *s, int x, int y, int w, int h, int a, int b);  /* font.c (asm): boxed text */
/* tu_0028CC60 (asm, probably this unit's first function): func_001B1460(img[i], j, pos, a, c, b, sx, sy) */
void func_0028CC60(int i, int j, f32 *pos, int a, f32 sx, f32 sy, int b, int c);
extern f32 D_0038D300[];        /* .rodata vector (also tu_0027C110 func_00287030): stays extern */
void func_00179EC0(void *cam);  /* MotionManager.c (MmCam *): camera defaults */
void func_00299BF0(u8 a);       /* this unit (asm): board-UI mode switch (0 .. 0xE) */
void func_002E8D30(f32 t);      /* ModelSugo6.c */

//@ func_0028CD50 0x28CD50
void func_0028CD50(int i, f32 *pos, int a, int b, f32 sx, f32 sy, int c) {
    func_001B1460(PS_PACK, i, pos, a, c, b, sx, sy);
}

//@ func_0028CD90 0x28CD90
void func_0028CD90(int i, s16 *r, u8 a, int b, int c) {
    func_001B1890(PS_PACK, i, r[0], r[1], 0, r[2], r[3], a, c, b);
}

//@ func_0028CDE0 0x28CDE0
void func_0028CDE0(int i, s16 *r, s16 *q, int a, int b, int c) {
    func_001B18F0(PS_PACK, i, r[0], r[1], 0, r[2], r[3], q[0], q[1], q[2], q[3], a, c, b);
}

//@ func_0028CE50 0x28CE50
void func_0028CE50(int i, s16 *r, s16 *q, int a, int b, f32 sx, f32 sy, int c) {
    func_001B18F0(PS_PACK, i, r[0], r[1], 0, (s16)(r[2] * sx), (s16)(r[3] * sy), q[0], q[1],
                  q[2], q[3], a, c, b);
}

//@ func_0028CF00 0x28CF00
void func_0028CF00(int i, s16 *r, s16 *q, u8 *a, int b, int c, f32 sx, f32 sy) {
    CpBuf *p = PS_PACK;
    void *t = CP_IMG(p, i);
    func_001B0E20(t, t, r[0], r[1], 0, (s16)(r[2] * sx), (s16)(r[3] * sy), q[0], q[1], q[2], q[3],
                  (int)a, c, b);
}

//@ func_0028CFC0 0x28CFC0
void func_0028CFC0(int i, s16 *r, int a, int b, int c, f32 sx, f32 sy) {
    f32 v[4];
    v[0] = r[0];
    v[1] = r[1];
    v[2] = 0;
    v[3] = 0;
    func_001B1460(PS_PACK, i, v, a, c, b, sx, sy);
}

//@ func_0028D020 0x28D020
void func_0028D020(int i, int j, s16 *r, int a, int b, int c, f32 sx, f32 sy) {
    f32 v[4];
    v[0] = r[0];
    v[1] = r[1];
    v[2] = 0;
    v[3] = 0;
    func_001B1970(PS_PACK, i, j, v, a, c, b, sx, sy);
}

//@ func_0028D090 0x28D090
void func_0028D090(int i, s16 *r, int a, int b, int c, f32 sx, f32 sy) {
    f32 v[4];
    v[0] = r[0];
    v[1] = r[1];
    v[2] = 0;
    v[3] = 0;
    func_001B15B0(PS_PACK, i, v, a, c, b, sx, sy);
}

//@ func_0028D0F0 0x28D0F0
u64 func_0028D0F0(int i) {
    CpBuf *p = PS_PACK;
    return func_00104FF0(CP_IMG(p, i), 0x1320, 0x3FFC);
}

//@ func_0028D130 0x28D130
u64 func_0028D130(int i, int j) {
    CpBuf *p = PS_PACK;
    CpEnt *e = p->e;
    int a = func_00104B70((u8 *)p + p->size * e[i].idx, 0x1320);
    return func_00107000(a, func_00104D50((u8 *)p + p->size * e[j].idx, 0x3FFC));
}

//@ func_0028D1C0 0x28D1C0
u64 func_0028D1C0(int i, int a) {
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
void func_0028DA20(int x, int y, int z, int w, int h, int alpha, int a) {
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
void func_00290E40(void *msg, int a) {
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

/* func_00290F20: asm */
//@ func_00291330 0x291330
void func_00291330(int x, int y, void *msg, int a) {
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
void func_00291490(int sel, void *msg, int a) {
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
/* func_002916A0: asm */
//@ func_00291B50 0x291B50
void func_00291B50(int sel, int x, int y, u8 a, int b) {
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
void func_00291C20(int x, int y, int w, int h, int c, int a) {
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
/* func_00291D20: asm */
/* func_002922D0: asm */
//@ func_00292780 0x292780
void func_00292780(int x, int y) {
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
void func_00292990(int k, int c, void *pos) {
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
void func_00292BD0(void) {
    D_005C1290.pack = func_001026A0(1, 0xD7, 0, 0, 0, 0, "PartsSugo6.c", 1231);
}

//@ func_00292C20 0x292C20
void func_00292C20(void) {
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
void func_00292C90(void) {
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
void func_00293030(void) {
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
/* func_002933F0: asm */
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

/* func_00293B70: asm */
/* func_00294590: asm. PARKED (batch 53, 8 runs): best 99.0% (202/202 insns, 2 bad) with the form
   below (no pragma). Pattern: two selects needing opposite opt_rebuildconditionals settings.
   The square-owner select (`if (o >= 4) c = 4; else c = pl[o].f23;`, 4 kept in the beq's
   register) is exact only with the default setting; the loop's board-table ternary is exact
   only with `#pragma opt_rebuildconditionals off` (as ModelSugo6.c func_002E72F0, the same
   loop): with it the loop matches and the select swaps a0 / v1 (base / constant 4; 94.6%, 13
   bad, 25 forms tried: struct view of the 6-byte squares, u8 / s16 / u32 c and o, branch order,
   statement order). Without it the ternary join gets `andi 0xFF` (u8 arms) or no hazard nop
   plus a nop after the loop (int arms). Owns "%5d" (0x38D2A0, 4 bytes; stays asm data while
   parked). Certain: the prototype (k, x, y), the stack layout (r 0xE8, q 0xE0, buf[0x80] 0x60,
   v 0x50), the 6-byte square records at 0x2F08 (+0 s16 value, +2 owner, 4 = none). */
#if 0
void func_00294590(int k, int x, int y) {
    s16 r[4];
    s16 q[4];
    u8 buf[0x80];
    f32 v[4];
    u8 *e;
    u8 *sq;
    int f;
    int i;
    int o;
    int c;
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
        if (k == (f == 1 ? D_0038C9F0[SG_GAME->pl[i].fD * 3 + 0x77E]
                         : D_0038C9F0[SG_GAME->pl[i].fD * 3 + 0x77F])) {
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
        func_0019D0B0(buf, SG_GAME->pl[o].fD);
        func_00146F10(buf, x + 0x51, y + 0x27, 0x50, 0x10, 0, 0);
    } else {
        func_00146F10(D_003982A0, x + 0x5B, y + 0x27, 0x50, 0x10, 0, 0);
    }
    func_00120820(buf, "%5d", *(s16 *)(sq + 0x2F08));
    func_0030B500(buf, x + 0x91, y + 0x39, 0, 0);
}
#endif

/* a bit as 0 / 1 (the original materialises it with branches before the test) */
#define PS_TF(x) ((x) == 0 ? 0 : 1)
//@ func_002948C0 0x2948C0
void func_002948C0(int i, int x, int y) {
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
/* func_002952B0: asm */
/* func_00295CA0: asm */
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

/* func_002962F0: asm */
//@ func_00296C30 0x296C30
void func_00296C30(int i) {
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
void func_00296E60(int i) {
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
void func_00296F50(int i, int j) {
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
/* func_002970C0: asm */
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
void func_00297900(void) {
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
void func_00297A10(int sel) {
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
void func_00297B40(int i) {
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
/* func_00297CC0: asm */
//@ func_002981D0 0x2981D0
void func_002981D0(int x, int y, int c, int k) {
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
        func_00120820(buf, D_0038D2C8, c);
        func_0030B500(buf, x + 0x6A, y + 0x24, 0, 0);
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        D_0047C0B4[0] = 5;
        D_0047C0B8[0] = 1;
    }
}

/* func_00298390: asm. PARKED (batch 51, 6 runs): best 95.2% (126/126 insns, 10 bad) with the
   form below. Certain: `u8 sel`, the GS packet (as im_manager 0x228310), const .rodata string
   pointers hoisted out of the loop, the switch on i (case 0 / 1), the store ORDER A4, A8, B8,
   AC, B0, B4 at the loop end. Residual: lui / constant scheduling of those six stores (ours
   loads 1 and pairs the B0 / B4 luis; the original puts `i++` right after the first store and
   B0 / B4 as plain lui+sw pairs); volatile externs, a struct view, an inline, chained stores,
   other store orders and an explicit `i++` before the stores do not change it. */
#if 0
void func_00298390(u8 sel) {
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
        D_0047C0B8[0] = 1;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        D_0047C0B4[0] = 5;
    }
}
#endif
/* func_00298590: asm */
//@ func_00298C20 0x298C20
void func_00298C20(void) {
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
void func_00298E60(int sel) {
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
/* func_00299220: asm */
/* func_00299650: asm */
/* func_00299BF0: asm */
//@ func_0029A060 0x29A060
void func_0029A060(void) {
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
void func_0029A5C0(int j) {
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

/* func_0029A6F0: asm. PARKED (batch 47, 3 runs): best 34.6% (78/78 insns, 81 bad) with the u8
   locals below; `int a, b` (any declaration / assignment order, f first, k early,
   opt_rebuildconditionals off) 7.7%, `!w->f20` / ternary 23.1%, if/else 12.0%. Residual: load /
   store scheduling and colouring of the flag computation interleaved with the key stores - the
   twin of StateConfig 0x1EA8C0 (parked there at 82.1% after 25 forms). The original loads f20
   before f21 and stores b2 before reading the key words. */
#if 0
void func_0029A6F0(int j) {
    PsPadW *w = &D_005C1290.s.padw;
    SgBits *f;
    u8 *k;
    u8 a = w->f20 == 0;
    u8 b = w->f21 == 0;
    f = &SG_GAME->pl[j].f24;
    f->b2 = a != 0;
    f->b3 = b != 0;
    k = (u8 *)&SG_KEY(j);
    *(u8 *)(D_003690F0[0] + 5 + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + 5 + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + 5 + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + 5 + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + 5 + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + 5 + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + 5 + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + 5 + (u32)k) = w->key[7];
}
#endif
/* func_0029A830: asm */
/* func_0029B0B0: asm. PARKED (batch 51, 6 runs): best 66.7% (102/102 insns, 51 bad) with the
   form below; the same with an unrolled clear (while / for loops, volatile pointer) 77.5% (33
   bad). Certain: `u8 sel` (8th parameter, t3), w / h passed through to func_001A9110 (a3 / t0
   never set), r / q as 8-byte structs initialised from .sdata templates (0x39C178 r = {0, 0,
   0x88, 0x18}: the struct form loads only w / h, an s16[4] array loads all four; 0x39C180 q),
   func_0028CF00's colour argument a pointer (an `int` made MWCC hoist &col into an s-register).
   The 8-byte clear of the unused rectangle e is a rolled loop with a NULL test (`beqz v1; sb
   zero; addiu -1; addiu +1; nop; nop; bnez`; the same idiom at 0x29967C and 0x33603C): only
   do-while / `--n` forms (or opt_unroll_loops off) stay rolled. Residual: scheduling of the
   preamble - ours sets the clear pointer / count at the top and stores r.x first, the original
   sets them right before the beqz and stores r.y first. */
#if 0
typedef struct { s16 x, y, w, h; } PsBox;
static inline void ps_clr(void *p, u32 n) {
    u8 *b = p;
    if (b) {
        do {
            *b++ = 0;
        } while (--n);
    }
}
void func_0029B0B0(int x, int y, int z, int w, int h, int alpha, int a, u8 sel) {
    PsBox r = {x + 0xE, y + 6, 0x88, 0x18};
    PsBox q = {0, 0, 0x88, 0x18};
    PsBox e;
    int i;
    ps_clr(&e, 8);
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
        func_0028CF00(0xF5, &r.x, &q.x, col, 0, a, 1.0f, 1.0f);
        r.y += 0x18;
        q.y += 0x18;
    }
}
#endif
/* func_0029B250: asm */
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
    func_00179EC0(s);
    D_005C1290.s.at[0] = 0.0f;
    D_005C1290.s.at[1] = 0.0f;
    D_005C1290.s.at[2] = 0.0f;
    D_005C1290.s.at[3] = 1.0f;
    D_0039C4C0 = &D_005C1290.s;   /* not `= s`: the stored address is a copy of s (a1) */
    {
        f32 *a = D_005C1290.s.at;   /* a0 for the operand (register order) */
        vu0AddVector(D_005C1290.s.eye, a, D_0038D300);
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

/* func_0029C020: asm. PARKED (batch 53, 4 runs): best 72.2% (440/460 insns, 154 bad) with the
   form below. Certain: the switch (source order 0..4, 0xE, 0xF empty; 5; 9; 0xB gives the
   original beq chain 0xB, 9, 5, 0xF .. 0), the stack slots (q 0x40, u 0x30, p 0x20, t 0x10 =
   declaration order q, u, p, t), `!(3600.0f < d)` for the c.lt.s / bc1t tests, the first
   vu0SubVector through block-local pointers declared b then a (registers a0 / v0 / v1), the
   first f260 read through the global member (lw %lo(D_005C1570)) and the second through a
   block-local `PsSub *w`, func_002E8D30(1.0f) (f12 = the 1.0f of the w stores), the player
   loop (as ModelSugo6 func_002E8280's b4 / b5 / b6 chain). Residuals: (1) in the f260 block
   the original recomputes the whole square address (lui / sll / subu / addu, + 0x460) for the
   z select (no CSE, ~20 insns more), while in the player loop it reuses T + n * 14 like ours
   (forms tried: inline with int n, direct macro, a local n, an `s16 *e` per component, the
   pragma); (2) the player loop's register allocation: the original recomputes d[j]'s row
   (j * 12) inside the inner loop and keeps D_005C5C30 / &q / pl[j] / the table in a1 / a0 /
   a3 / v0 (ours hoists j * 12 and spills into t4 / t5); (3) operand evaluation order of the
   else-arm vu0SubVector. Not tried: opt_loop_invariants off, a 2-D table type for D_0038C9F0
   (80 records of 14 bytes per board). */
#if 0
/* board square n's record (D_0038C9F0, 14 bytes: s16 x, z, ...; the small board's table is 0x460
   further on), re-evaluated at every use */
#define SG_SQ(n)                                                                          \
    (D_005C127A.size == 1 ? (s16 *)(D_0038C9F0 + (n) * 14)                                \
                          : (s16 *)(D_0038C9F0 + (n) * 14 + 0x460))
/* the board position of square n: (330 x, 0, 330 z, 1) */
static inline void ps_sqpos(QVec *p, int n) {
    p->x = 330.0f * SG_SQ(n)[0];
    p->y = 0.0f;
    p->z = 330.0f * SG_SQ(n)[1];
    p->w = 1.0f;
}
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
            vu0CopyVector(s->at, s->f240);
            vu0AddVector(s->eye, s->at, D_0038D300);
        } else {
            vu0SubVector(&u, s->f240, s->at);
            vu0Normalize(&u, &u);
            vu0ScaleVector(&u, &u, 60.0f);
            vu0AddVector(s->at, s->at, &u);
            vu0AddVector(s->eye, s->at, D_0038D300);
        }
        {
            PsSub *w = &D_005C1290.s;
            ps_sqpos(&p, D_005C1290.s.f260);
            vu0SubVector(&p, &p, w->f250);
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
            ps_sqpos(&q, SG_GAME->pl[j].fF);
            func_0029BA10(j, &q.x);
            vu0CopyVector(D_005C5C30.b[SG_GAME->pl[j].f22]->pos, &q);
            for (k = 0; k < 3; k++) {
                int f;
                if (k == 0) {
                    f = SG_GAME->pl[j].f24.b4 != 0;
                } else if (k == 1) {
                    f = SG_GAME->pl[j].f24.b5 != 0;
                } else {
                    f = SG_GAME->pl[j].f24.b6 != 0;
                }
                if (!f) {
                    ps_sqpos(&q, SG_GAME->pl[j].f11[k]);
                    vu0CopyVector(D_005C5C30.d[j][k]->pos, &q);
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
#endif
//@ func_0029C750 0x29C750
void func_0029C750(void) {
    PsSub *s = &D_005C1290.s;
    if (D_005C1290.s.f507 == 5) {
        func_002E8E70();
        func_0017A1F0(s);
        func_001CF320();
    }
}
/* func_0029C7A0: asm */
