/* PartsSugo6.c -- 0x28CD50-0x29D080 (87 functions, 66,352 bytes).
   Staging copy (harness only, not in the build; batches 45, 47): the board-game (sugoroku)
   mode's 2D parts (sprites drawn through cmnparts.c). Functions in address order; a
   function still in asm is a placeholder comment. Notes: docs/notes/batch45.md, batch47.md.

   Status: 48 of 87 functions MATCH (harness, --data clean), 18,416 bytes; 1 parked
   (func_0029A6F0, in `#if 0` at its place). `static`: func_0029BA10 (above its only caller
   func_0029C020, still asm). No pragmas. The six 0x810-byte frame functions are one macro
   (PS_FRAME). func_0028CE50's int `c` follows its float parameters (caller argument order).

   Data the C emits (.rodata): "PartsSugo6.c" 0x38D290 (0xD; func_00292BD0 / 292CB0 / 292F50 /
   293AB0 are its only users). No other rodata, no jump tables. Data used through externs:
     .bss 0x5C1290-0x5C1834  D_005C1290, the unit's work block (PsWork, 0x5A4); its img[]
                             (0x5C1294) is also read by tu_0028CC60, f75 (0x5C1305) and 0x5C1310
                             by tu_0027C110
     .bss 0x5C127A           D_005C127A turn state (SgTurn view; ModelSugo6.c: u8[] labels)
     .bss 0x5BE140           D_005BE140, the board-game state block (types from ModelSugo6.c)
     .bss 0x5C5C30           D_005C5C30, ModelSugo6.c's object block (b[] = D_005C5C38)
     .data 0x3690F0          D_003690F0[8] key offsets (StateConfig.c)
     .bss 0x47C0C0 / C4      D_0047C0C0 / C4 text cell size (MovieTelop.c) */

#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "types.h"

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
typedef struct {
    u8 cam[0x240];    /* 0x000 D_005C1310 */
    u8 pad240[0x264 - 0x240];
    PsPadW padw;      /* 0x264 D_005C1574 */
    u8 pad288[0x507 - 0x288];
    u8 f507;          /* 0x507 D_005C1817 */
} PsSub;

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
    u8 pad10[0x12];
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
    u8 pad06[0x10];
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
} PsObjB;           /* ModelSugo6.c SgObjB (0x2A0) */
typedef struct {
    void *a[2];
    PsObjB *b[4];   /* 0x008 D_005C5C38 */
    u8 pad18[0x1F0 - 0x18];
} PsSgBlk;          /* = ModelSugo6.c SgBlk (0x1F0) */
extern PsSgBlk D_005C5C30;
extern u8 D_005BE140[];
#define SG_GAME ((SgGame *)D_005BE140)
/* the same 0x30-byte player records seen from 0x2E48: pad key bytes at +5 (0x2E4D + 0x30 * j),
   indexed through D_003690F0[] [I: the record really starts at 0x2E48?] */
typedef struct {
    u8 pad0[5];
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
/* this unit, still asm */
void func_0028DA20(int a, int b, int c, int d, int e, int f, int g);
void func_0028E5F0(int a, int b, int c, int d, int e, int f, int g);

//@ func_0028CD50 0x28CD50
void func_0028CD50(int i, f32 *pos, int a, int b, int c, f32 sx, f32 sy) {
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
void func_0028CF00(int i, s16 *r, s16 *q, int a, int b, int c, f32 sx, f32 sy) {
    CpBuf *p = PS_PACK;
    void *t = CP_IMG(p, i);
    func_001B0E20(t, t, r[0], r[1], 0, (s16)(r[2] * sx), (s16)(r[3] * sy), q[0], q[1], q[2], q[3],
                  a, c, b);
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

//@ func_0028D210 0x28D210
PS_FRAME(func_0028D210, 0x70, 0x10, 0x10, 8, 0x10, 0x10, 8, 0x88, 0x108, 0x188, 0x88, 0x108, 0x188)

/* func_0028DA20: asm */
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
/* func_00291330: asm */
/* func_00291490: asm */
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
/* func_00292780: asm */
/* func_00292990: asm */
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

/* func_00293030: asm */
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
/* func_00294590: asm */
/* func_002948C0: asm */
/* func_00295100: asm */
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
/* func_00296C30: asm */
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
/* func_00296F50: asm */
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
/* func_002981D0: asm */
/* func_00298390: asm */
/* func_00298590: asm */
/* func_00298C20: asm */
/* func_00298E60: asm */
/* func_00299220: asm */
/* func_00299650: asm */
/* func_00299BF0: asm */
/* func_0029A060: asm */
/* func_0029A280: asm */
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
/* func_0029B0B0: asm */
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
/* func_0029BD70: asm */
//@ func_0029C000 0x29C000
void func_0029C000(void) {
    func_00292C90();
}

/* func_0029C020: asm */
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
