/* PartsSugo6.c -- 0x28CD50-0x29D080 (87 functions, 66,352 bytes).
   Staging copy (harness only, not in the build; batch 45): the board-game (sugoroku)
   mode's 2D parts (sprites drawn through cmnparts.c). Functions in address order; a
   function still in asm is a placeholder comment. Notes: docs/notes/batch45.md.

   Status: 30 of 87 functions MATCH (harness, --data clean), 2,912 bytes; nothing parked.
   No function needs `static` yet (all are plain globals in address order). No pragmas.

   Data the C emits (.rodata): "PartsSugo6.c" 0x38D290 (0xD; func_00292BD0 / 292CB0 / 292F50 /
   293AB0 are its only users). Data used through externs:
     .bss 0x5C1290-0x5C1834  D_005C1290, the unit's work block (PsWork, 0x5A4); its img[]
                             (0x5C1294) is also read by tu_0028CC60, f75 (0x5C1305) and 0x5C1310
                             by tu_0027C110
     .bss 0x5BE140           D_005BE140, the board-game state block (types from ModelSugo6.c) */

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
    u8 pad7B[0x5A4 - 0x7B];
} PsWork;
extern PsWork D_005C1290;
#define PS_PACK (D_005C1290.pack)

/* .bss 0x5BE140: the board-game state block (asm units; types from ModelSugo6.c): per-player
   records of 0x30 bytes at 0x2E50 (only the bytes read here) */
typedef struct {
    u8 pad00[0xD];
    u8 fD;          /* 0x2E5D + 0x30 * j */
    u8 pad0E[0x14];
    u8 f22;         /* 0x2E72 + 0x30 * j: object index */
    u8 f23;         /* 0x2E73 + 0x30 * j: piece colour */
    struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } f24;          /* 0x2E74 + 0x30 * j */
    u8 pad25[0xB];
} SgPl;
typedef struct {
    u8 pad[0x2E50];
    SgPl pl[4];     /* 0x2E50 */
} SgGame;
extern u8 D_005BE140[];
#define SG_GAME ((SgGame *)D_005BE140)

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
void func_0028CE50(int i, s16 *r, s16 *q, int a, int b, int c, f32 sx, f32 sy) {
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

/* func_0028D210: asm */
/* func_0028DA20: asm */
/* func_0028E5F0: asm */
/* func_0028EE00: asm */
/* func_0028F610: asm */
/* func_0028FE20: asm */
/* func_00290630: asm */
/* func_00290E40: asm */
/* func_00290F20: asm */
/* func_00291330: asm */
/* func_00291490: asm */
/* func_002916A0: asm */
/* func_00291B50: asm */
/* func_00291C20: asm */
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
/* func_00296E60: asm */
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

/* func_00297900: asm */
//@ func_00297A00 0x297A00
void func_00297A00(void) {
    D_005C1290.f7A = 0x3C;
}

/* func_00297A10: asm */
/* func_00297B40: asm */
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
/* func_0029A5C0: asm */
/* func_0029A6F0: asm */
/* func_0029A830: asm */
/* func_0029B0B0: asm */
/* func_0029B250: asm */
/* func_0029BA10: asm */
/* func_0029BC70: asm */
/* func_0029BCF0: asm */
/* func_0029BD70: asm */
//@ func_0029C000 0x29C000
void func_0029C000(void) {
    func_00292C90();
}

/* func_0029C020: asm */
/* func_0029C750: asm */
/* func_0029C7A0: asm */
