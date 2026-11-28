/* SceneTitle.c -- 0x29DAD0-0x2A93A0 (71 functions, 0xB8D0 bytes).
   Batch 54: first C functions, written in the real build; functions tagged "//@ name 0xADDR"
   for tools/mwcc_try.py. 7 functions use VU0 (all still asm). Status: 46/71 MATCH (--data
   clean; batch 56 added 20: the flag-list loops, the menu step pair, the phase set-ups
   func_002A44A0..func_002A5D50 built from the st_lerp_* inlines, docs/notes/batch56.md);
   parked: the LZ unpackers func_002A8F10 / 9000 / 90F0 / 91E0 (register colouring) and
   func_002A9360 (blocked by them) - nonmatching/SceneTitle/, docs/notes/batch54.md;
   func_0029DB30 is blocked by its jump table (the rodata between it and the unit's range
   holds strings of the asm func_0029FB00).
   Title screen scene: the title object D_005C1830 (state, the 0x24-byte animated texture
   object, two LINKDATA files: 1/4 and the parts pack 1/5, unpacked by func_002A9360), the menu
   work block D_005C1860 (phase byte, 18 interpolators drawn with the cmnparts API through the
   wrappers func_002A7550..func_002A7740), and the flag lists D_005C19F0 (used by sc_ctrl.c).

   Data of this unit (docs/notes/batch54.md):
     .rodata 0x38D7B0 "SceneTitle.c" (func_002A6CD0 / func_002A6DE0)
     .bss    0x5C1830 StObj, 0x5C1860 StWork, 0x5C19F0 StFlags */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "macros.h"
#include "cmnparts.h"
#include "SeManager.h"
#include "SceneTitle.h"
#include "ModelManager.h"
#include "MotionManager.h"
#include "FlagModel.h"

/* interpolator (0x14), the same layout as Bullet.c's BulletLerp / cmnparts.c's CpLerp */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} StLerp;

/* D_005C1830 (0x30): the title object */
typedef struct {
    int state;      /* 0x00 D_005C1830 */
    void *f4;       /* 0x04 0x24-byte animated texture object (func_00144060) */
    void *f8;       /* 0x08 D_005C1838 LINKDATA 1/4 */
    CpBuf *buf;     /* 0x0C D_005C183C parts pack (LINKDATA 1/5, unpacked) */
    StLerp lerp;    /* 0x10 D_005C1840 */
    u8 f24[4];      /* 0x24 */
    u8 pad28[8];
} StObj;
extern StObj D_005C1830;

/* D_005C1860 (0x190): the menu work block */
typedef struct {
    int f0;             /* 0x000 */
    u8 phase;           /* 0x004 D_005C1864 */
    u8 f5;              /* 0x005 D_005C1865 */
    u8 f6;
    u8 f7;              /* 0x007 D_005C1867 */
    StLerp lerp[18];    /* 0x008 D_005C1868 .. 0x5C19D0 */
    u8 f170;            /* 0x170 D_005C19D0 (saveload.c: extern u8 D_005C19D0[]) */
    u8 f171;            /* 0x171 D_005C19D1 */
    u8 f172[0x17];      /* 0x172 D_005C19D2: list filled by func_0029DB30 ([f18A]), cleared by func_002A6910 */
    u8 f189;
    u8 f18A;            /* 0x18A D_005C19EA count of f172 */
    u8 f18B;            /* 0x18B D_005C19EB */
    u8 f18C;
    u8 f18D;
    u8 pad18E[2];
} StWork;
extern StWork D_005C1860;

/* D_005C19F0 (0x107): four byte lists, 0xFF = free slot (func_002A8790 fills them) */
typedef struct {
    u8 a[0x40];     /* 0x000 */
    u8 b[0x3E];     /* 0x040 bit 7 = flag */
    u8 c[0x85];     /* 0x07E */
    u8 d[4];        /* 0x103 */
} StFlags;
extern StFlags D_005C19F0;

/* LZ-packed file: flag bits (u64 words from 0x10, MSB first), u16 codes, literal bytes */
typedef struct {
    int type;       /* 0x00 0..3: window of 10..13 bits */
    int size;       /* 0x04 unpacked size */
    u32 code;       /* 0x08 offset of the u16 codes */
    u32 lit;        /* 0x0C offset of the literal bytes */
    u64 flags[1];   /* 0x10 */
} StLz;

extern const s16 D_0038D518[4];
/* more s16 rects {x, y, w, h} of the .rodata table block 0x38D478-0x38D680 (splat labels) */
extern const s16 D_0038D478[4], D_0038D480[4], D_0038D488[4], D_0038D490[4], D_0038D498[4],
    D_0038D4A8[4], D_0038D4B0[4], D_0038D4B8[4], D_0038D4C8[4], D_0038D4D8[4], D_0038D4E8[4],
    D_0038D508[4], D_0038D510[4], D_0038D528[4], D_0038D530[4], D_0038D538[4], D_0038D540[4],
    D_0038D550[4], D_0038D558[4], D_0038D560[4], D_0038D568[4], D_0038D570[4], D_0038D580[4],
    D_0038D588[4], D_0038D590[4], D_0038D598[4], D_0038D5A8[4], D_0038D5B0[4], D_0038D5C0[4],
    D_0038D5C8[4], D_0038D5D8[4], D_0038D5E0[4], D_0038D5E8[4], D_0038D5F0[4], D_0038D5F8[4],
    D_0038D600[4], D_0038D608[4], D_0038D610[4], D_0038D618[4], D_0038D620[4], D_0038D628[4],
    D_0038D630[4], D_0038D638[4], D_0038D640[4], D_0038D648[4], D_0038D668[4], D_0038D670[4],
    D_0038D678[4];
extern s16 D_0039C198[4];       /* .sdata: three s16 arguments of func_0016C0A0 */
extern int D_005F4200[];        /* .bss (StateConfig.c: int[], saveload.c: u8[]) */

void func_001013D0(int a);
void func_001A5640(u8 *out, u8 *src);
u8 *func_003525B0(int k);
int func_001B4EF0(StLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
void func_00144020(void *p);                    /* (im_manager.c, local) */
void func_00144060(void *a, void *b, int n);    /* (im_manager.c, local) */
void func_00244AD0(int bank, int wait);         /* SeManager.c */
void func_00244920(void);                       /* SeManager.c */
void func_001C4F30(void);
void func_0017B090(void);
void func_001C54A0(void);
void func_002EC070(void);
void func_0016BFF0(int a, int w);
void func_0016C0A0(int a, int b, int w);

void func_0029DB30(void);
void func_002A3A10(void);
void func_002A6680(u8 k);
void func_0029DE40(void);
void func_0029E3C0(void);
void func_0029E680(void);
void func_0029ECB0(void);
void func_0029F470(void);
void func_0029FB00(int a, int b, int c);
void func_002A1970(void);
void func_002A6F90(void);
void func_002A8790(void);
void *func_002A9360(StLz *p);
/* LZ unpackers (asm; parked: nonmatching/SceneTitle/func_002A8F10.c) */
void func_002A8F10(StLz *h, u8 *dst);
void func_002A9000(StLz *h, u8 *dst);
void func_002A90F0(StLz *h, u8 *dst);
void func_002A91E0(StLz *h, u8 *dst);

/* the game's LCG on the scratchpad word 0x15C (as MotionManager.c rand_sp) */
inline u32 st_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* sets an interpolator's target rect, target alpha and length. The value arguments are
   loaded last to first (t[3] .. t[0]), from the table pointer kept in a register */
static inline void st_lerp_to(StLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}
/* the interpolators: menu block lerp k, the title object's one */
#define WL(k) (&D_005C1860.lerp[k])
#define OL (&D_005C1830.lerp)
/* lerp k through a StWork *const w of the function */
#define WP(k) (&w->lerp[k])
/* st_lerp_to on interpolator l from the rect table r (a register base in a block) */
#define ST_TO(l, r, a, n)                                                               \
    {                                                                                   \
        const s16 *const t = r;                                                         \
        st_lerp_to(l, t[0], t[1], t[2], t[3], a, n);                                    \
    }
/* st_lerp_put / st_lerp_from the same way (definitions below) */
#define ST_PUT(l, r, a)                                                                 \
    {                                                                                   \
        const s16 *const t = r;                                                         \
        st_lerp_put(l, t[0], t[1], t[2], t[3], a);                                      \
    }
#define ST_AT(l, r, a)                                                                  \
    {                                                                                   \
        const s16 *const t = r;                                                         \
        st_lerp_at(l, t[0], t[1], t[2], t[3], a);                                       \
    }
/* from rect r0 / alpha a0 to rect r1 / alpha a1 in n frames: two commands, each table in
   its own block (one inline with both rects did not match the phase set-ups) */
#define ST_FROM(l, r0, a0, r1, a1, n) ST_AT(l, r0, a0) ST_TO(l, r1, a1, n)

/* clears an interpolator (store order of func_002A6E60) */
static inline void st_lerp_clr(StLerp *l)
{
    l->cur[0] = 0;
    l->cur[1] = 0;
    l->cur[2] = 0;
    l->cur[3] = 0;
    l->tgt[0] = 0;
    l->tgt[1] = 0;
    l->tgt[2] = 0;
    l->tgt[3] = 0;
    l->len = 0;
    l->time = 0;
    l->a0 = 0;
    l->a1 = 0;
}

/* starts an interpolator from rect r0 / alpha a0 to rect r1 / alpha a1 in n frames */
static inline void st_lerp_from(StLerp *l, s16 x0, s16 y0, s16 w0, s16 h0, u8 a0,
                                s16 x1, s16 y1, s16 w1, s16 h1, u8 a1, u8 n)
{
    l->a1 = a1;
    l->len = n;
    l->cur[0] = x0;
    l->tgt[0] = x1;
    l->cur[2] = w0;
    l->tgt[2] = w1;
    l->cur[1] = y0;
    l->tgt[1] = y1;
    l->cur[3] = h0;
    l->tgt[3] = h1;
    l->time = 0;
    l->a0 = a0;
}

/* n <= -1: put the interpolator at rect r with alpha a at once; else move it there in n
   frames (n is a u8 field: the test is never true, MWCC keeps it; `n <= -1` gives the
   original's `slti at, n, 0; beqz at`, `n < 0` a `bgez`). r is read through the pointer:
   each load waits for the store before it, as in the original */
static inline void st_lerp_go(StLerp *l, const s16 *r, u8 a, int n)
{
    if (n <= -1) {
        l->len = 0;
        l->time = 0;
        l->tgt[3] = l->cur[3] = r[3];
        l->tgt[2] = l->cur[2] = r[2];
        l->tgt[1] = l->cur[1] = r[1];
        l->tgt[0] = l->cur[0] = r[0];
        l->a1 = l->a0 = a;
    } else {
        l->tgt[0] = r[0];
        l->tgt[1] = r[1];
        l->tgt[2] = r[2];
        l->tgt[3] = r[3];
        l->a1 = a;
        l->len = n;
    }
}

/* sets an interpolator's current rect and alpha, time 0 (the start half of ST_FROM; body
   order cur, time, a0 - three other orders did not match func_002A44A0 / func_002A5110) */
static inline void st_lerp_at(StLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

/* puts an interpolator at a rect with alpha a at once (value arguments: loaded last to
   first). The body order matters inside the big scheduled blocks of the phase set-ups
   (func_002A4A50: cur, tgt, len, time, a0, a1 matched; five other orders and a pointer
   argument did not), not in func_002A64F0 */
static inline void st_lerp_put(StLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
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

//@ func_0029DAD0 0x29dad0
void func_0029DAD0(void)
{
    StWork *w = &D_005C1860;
    int n = w->f18A;

    w->f18B = n ? st_rand() % n : 0;
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_0029DB30);

//@ func_0029DD30 0x29dd30
void func_0029DD30(void)
{
    u8 buf[16];

    D_005C1860.f18A = 0;
    func_001A5640(buf, func_003525B0(0));
    D_005C1860.f172[0] = buf[10];
    D_005C1860.f18B = 0;
}

//@ func_0029DD80 0x29dd80
void func_0029DD80(void)
{
    u8 a;
    s16 r[4];

    func_001B4EF0(&D_005C1860.lerp[3], r, &a, 1, 1.0f);
    func_002A7550(0x3D, r, a, 0, 1);
    func_001B4EF0(&D_005C1860.lerp[4], r, &a, 1, 1.0f);
    func_002A7550(0x3C, r, a, 0, 1);
    func_001B4EF0(&D_005C1860.lerp[5], r, &a, 0, 1.0f);
    func_002A7550(0x31, r, a, 0, 1);
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_0029DE40);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_0029E3C0);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_0029E680);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_0029ECB0);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_0029F470);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_0029FB00);

//@ func_002A0170 0x2a0170
void func_002A0170(void)
{
    D_005C1860.f5 = 0xF;
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A0180);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A07B0);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A0A40);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A0C60);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A11B0);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A1970);

//@ func_002A37A0 0x2a37a0
u8 func_002A37A0(void)
{
    return D_005C1860.f7;
}

/* menu cursor step (phases 6..12): f7 = (f7 + d) % n with n = 7 entries when f170 == 1, else
   6; s = direction byte f6 (1 = up, 2 = down). The two tests as one `||`: two separate
   `if (..) return;` merge the second return into `beqz at, epilogue`, the original keeps
   `bnez at, body; nop; b epilogue+4; ld ra` (13 other forms tried) */
#define ST_MENU_STEP(name, s, d)                                                        \
    void name(void)                                                                     \
    {                                                                                   \
        StWork *const w = &D_005C1860;                                                  \
        int n;                                                                          \
                                                                                        \
        if (D_005C1860.phase < 6 || w->phase > 0xC) {                                   \
            return;                                                                     \
        }                                                                               \
        if (D_005C1860.f170 == 1) {                                                     \
            n = 7;                                                                      \
        } else {                                                                        \
            n = 6;                                                                      \
        }                                                                               \
        w->f6 = s;                                                                      \
        w->f7 = (w->f7 + d) % n;                                                        \
        w->f5 = 0xF;                                                                    \
        if (w->f7 == 0) {                                                               \
            func_0029DB30();                                                            \
        } else if (w->f7 == 6) {                                                        \
            func_0029DD30();                                                            \
        }                                                                               \
        {                                                                               \
            const s16 *const t = D_0038D508;                                            \
            st_lerp_from(&w->lerp[6], t[0], t[1], t[2], t[3], 0, t[0], t[1], t[2], t[3], \
                         0x80, 0xF);                                                    \
        }                                                                               \
        func_002A6680(w->f7 + 6);                                                       \
    }

//@ func_002A37B0 0x2a37b0
ST_MENU_STEP(func_002A37B0, 1, n - 1)

//@ func_002A38E0 0x2a38e0
ST_MENU_STEP(func_002A38E0, 2, 1)

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A3A10);

/* phase set-ups (func_002A6680): one interpolator command per record, in the original's
   first-store order (the stores themselves are scheduled into one block) */
//@ func_002A44A0 0x2a44a0
void func_002A44A0(void)
{
    D_005C1830.f24[1] = 1;
    ST_FROM(OL, D_0038D488, 0x50, D_0038D490, 0x80, 0x1E)
    ST_FROM(WL(7), D_0038D510, 0x80, D_0038D518, 0x80, 0x1E)
    ST_TO(WL(0), D_0038D4A8, 0, 0x1E)
    ST_TO(WL(1), D_0038D4B0, 0, 6)
    ST_TO(WL(2), D_0038D4B8, 0, 6)
}

//@ func_002A46E0 0x2a46e0
void func_002A46E0(void)
{
    D_005C1830.f24[1] = 0;
    ST_TO(WL(3), D_0038D4C8, 0x80, 0xF)
    ST_TO(WL(4), D_0038D4D8, 0x80, 0xF)
    ST_TO(WL(12), D_0038D5C0, 0x80, 0xF)
    ST_TO(WL(9), D_0038D528, 0x80, 0x1E)
    ST_TO(WL(10), D_0038D550, 0x80, 0x1E)
    ST_TO(WL(11), D_0038D5E0, 0x80, 0xF)
    ST_TO(WL(5), D_0038D4E8, 0x80, 0xF)
    ST_TO(WL(6), D_0038D508, 0x80, 0xF)
    ST_PUT(WL(0), D_0038D4A8, 0)
    ST_TO(WL(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A4A50 0x2a4a50
void func_002A4A50(void)
{
    D_005C1830.f24[1] = 0;
    ST_TO(WL(3), D_0038D4C8, 0x80, 0xF)
    ST_TO(WL(4), D_0038D4D8, 0x80, 0xF)
    ST_TO(WL(5), D_0038D4E8, 0x80, 0xF)
    ST_TO(WL(6), D_0038D508, 0x80, 0xF)
    ST_PUT(WL(0), D_0038D4A8, 0)
    ST_TO(WL(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A4C70 0x2a4c70
void func_002A4C70(void)
{
    ST_TO(WL(9), D_0038D528, 0x80, 0x1E)
    ST_TO(WL(10), D_0038D550, 0x80, 0x1E)
    ST_TO(WL(11), D_0038D5E0, 0x80, 0xF)
    ST_TO(WL(5), D_0038D4E8, 0x80, 0xF)
    ST_TO(WL(6), D_0038D508, 0x80, 0xF)
    ST_TO(WL(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A4E50 0x2a4e50
void func_002A4E50(u8 p)
{
    StWork *const w = &D_005C1860;

    ST_TO(WL(8), D_0038D5B0, 0, 0xF)
    ST_TO(OL, D_0038D490, 0x80, 0xF)
    ST_TO(WL(9), D_0038D528, 0x80, 0xF)
    ST_TO(WL(10), D_0038D550, 0x80, 0x1E)
    ST_TO(WL(12), D_0038D5C0, 0x80, 0xF)
    if (p != 5) {
        ST_PUT(WP(11), D_0038D5D8, 0)
    }
    ST_TO(WP(11), D_0038D5E0, 0x80, 0xF)
    ST_TO(WP(13), D_0038D600, 0, 0xF)
    ST_TO(WP(17), D_0038D678, 0, 0xF)
    ST_TO(WP(7), D_0038D518, 0x80, 0x1E)
    D_005C1860.f171 = 0;
}

//@ func_002A5110 0x2a5110
void func_002A5110(void)
{
    ST_TO(OL, D_0038D498, 0x80, 0xF)
    ST_TO(WL(9), D_0038D528, 0x80, 0xF)
    ST_TO(WL(10), D_0038D550, 0x80, 0x1E)
    ST_TO(WL(12), D_0038D5C0, 0x80, 0xF)
    ST_FROM(WL(13), D_0038D5F0, 0, D_0038D5F8, 0x80, 0xF)
    ST_TO(WL(11), D_0038D5E8, 0, 0xF)
    ST_TO(WL(14), D_0038D618, 0, 0xF)
    ST_TO(WL(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A53F0 0x2a53f0
void func_002A53F0(u8 p)
{
    StWork *const w = &D_005C1860;

    if (p == 9) {
        ST_PUT(WP(10), D_0038D560, 0)
    }
    ST_TO(WP(10), D_0038D558, 0x80, 0x1E)
    ST_PUT(WP(8), D_0038D588, 0)
    ST_TO(WP(9), D_0038D530, 0x80, 0xF)
    ST_TO(WP(12), D_0038D5C8, 0x80, 0xF)
    ST_FROM(WP(14), D_0038D608, 0, D_0038D610, 0x80, 0xF)
    ST_TO(WP(13), D_0038D600, 0, 0xF)
    ST_TO(WP(15), D_0038D630, 0, 0xF)
    ST_TO(WP(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A5630 0x2a5630
void func_002A5630(u8 p)
{
    StWork *const w = &D_005C1860;

    ST_TO(WL(9), D_0038D540, 0, 0xF)
    if (p == 8) {
        ST_TO(WP(10), D_0038D560, 0, 0x1E)
    } else {
        ST_TO(WP(10), D_0038D568, 0, 0x1E)
    }
    ST_TO(WP(8), D_0038D590, 0x80, 0xF)
    ST_FROM(WP(15), D_0038D620, 0, D_0038D628, 0x80, 0xF)
    ST_TO(WP(14), D_0038D618, 0, 0xF)
    ST_TO(WP(16), D_0038D648, 0, 0xF)
    ST_TO(WP(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A5830 0x2a5830
void func_002A5830(u8 p)
{
    StWork *const w = &D_005C1860;

    ST_TO(WL(8), D_0038D598, 0x80, 0xF)
    if (p == 9) {
        ST_PUT(WP(10), D_0038D568, 0)
    }
    ST_TO(WP(10), D_0038D570, 0x80, 0x1E)
    ST_FROM(WP(16), D_0038D638, 0, D_0038D640, 0x80, 0xF)
    ST_TO(WP(15), D_0038D630, 0, 0xF)
    ST_TO(WP(17), D_0038D678, 0, 0xF)
    ST_TO(WP(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A5A10 0x2a5a10
void func_002A5A10(void)
{
    ST_TO(WL(8), D_0038D5A8, 0x80, 0xF)
    ST_TO(WL(10), D_0038D580, 0x80, 0x1E)
    ST_FROM(WL(17), D_0038D668, 0, D_0038D670, 0x80, 0xF)
    ST_TO(OL, D_0038D498, 0x80, 0xF)
    ST_TO(WL(9), D_0038D538, 0, 0xF)
    ST_TO(WL(12), D_0038D5C8, 0x80, 0xF)
    ST_TO(WL(16), D_0038D648, 0, 0xF)
    ST_TO(WL(11), D_0038D5E8, 0, 0xF)
    ST_TO(WL(7), D_0038D518, 0x80, 0x1E)
    D_005C1860.f171 = 0;
}

//@ func_002A5D50 0x2a5d50
void func_002A5D50(u8 p)
{
    StWork *const w = &D_005C1860;

    D_005C1860.f171 = 1;
    ST_TO(WL(8), D_0038D5B0, 0, 0xF)
    ST_TO(OL, D_0038D490, 0x80, 0xF)
    ST_TO(WL(9), D_0038D528, 0x80, 0xF)
    ST_TO(WL(10), D_0038D550, 0x80, 0x1E)
    ST_TO(WL(12), D_0038D5C0, 0x80, 0xF)
    if (p != 5) {
        ST_PUT(WP(11), D_0038D5D8, 0)
    }
    ST_TO(WP(11), D_0038D5E0, 0x80, 0xF)
    ST_TO(WP(13), D_0038D600, 0, 0xF)
    ST_TO(WP(17), D_0038D678, 0, 0xF)
    ST_TO(WP(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A6020 0x2a6020
void func_002A6020(void)
{
    D_005C1860.f171 = 0;
    D_005C1860.lerp[5].a1 = 0;
    D_005C1860.lerp[5].len = 0xF;
    {
        const s16 *const t = D_0038D518;

        st_lerp_to(&D_005C1860.lerp[7], t[0], t[1], t[2], t[3], 0x80, 0x1E);
    }
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A6090);

//@ func_002A64F0 0x2a64f0
void func_002A64F0(void)
{
    StWork *const w = &D_005C1860;
    StObj *const o = &D_005C1830;
    int n;

    st_lerp_go(&o->lerp, D_0038D480, 0x80, D_005C1860.f5);
    n = w->f5;
    if (n <= -1) {
        const s16 *const t = D_0038D478;

        st_lerp_put(&w->lerp[7], t[0], t[1], t[2], t[3], 0x80);
    } else {
        w->lerp[7].len = n;
        w->lerp[7].a1 = 0x80;
    }
    w->lerp[8].a1 = 0;
    w->lerp[8].len = 0xF;
    D_005C1860.f171 = 0;
    w->lerp[9].a1 = 0;
    w->lerp[9].len = 0xF;
    w->lerp[10].a1 = 0;
    w->lerp[10].len = 0xF;
    w->lerp[12].a1 = 0;
    w->lerp[12].len = 0xF;
    w->lerp[11].a1 = 0;
    w->lerp[11].len = 0xF;
    w->lerp[13].a1 = 0;
    w->lerp[13].len = 0xF;
    w->lerp[14].a1 = 0;
    w->lerp[14].len = 0xF;
    w->lerp[15].a1 = 0;
    w->lerp[15].len = 0xF;
    w->lerp[16].a1 = 0;
    w->lerp[16].len = 0xF;
    w->lerp[17].a1 = 0;
    w->lerp[17].len = 0xF;
    w->lerp[5].a1 = 0;
    w->lerp[5].len = 0xF;
    w->lerp[6].a1 = 0;
    w->lerp[6].len = 0xF;
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A6680);

//@ func_002A6900 0x2a6900
u8 func_002A6900(void)
{
    return D_005C1860.phase;
}

//@ func_002A6910 0x2a6910
void func_002A6910(void)
{
    StWork *const w = &D_005C1860;
    int i;

    if (D_005C1860.f0 != 0) {
        return;
    }
    func_001013D0(0);
    w->phase = 0;
    w->f170 = D_005F4200[0] != 0;
    w->f5 = 0;
    w->f171 = 0;
    w->f7 = 0;
    w->f6 = 3;
    for (i = 0; i < 0x17; i++) {
        w->f172[i] = 0;
    }
    w->f18A = 0;
    w->f18B = 0;
    w->f18C = 0;
    w->f18D = 0;
    func_0029DB30();
    st_lerp_clr(&w->lerp[0]);
    st_lerp_clr(&w->lerp[1]);
    st_lerp_clr(&w->lerp[2]);
    func_002A0170();
    func_002A3A10();
    func_002A6680(w->phase);
    w->f0 = 1;
}

//@ func_002A6A80 0x2a6a80
void func_002A6A80(void)
{
    D_005C1860.f0 = 0;
}

//@ func_002A6A90 0x2a6a90
void func_002A6A90(void)
{
    StWork *const w = &D_005C1860;

    if (D_005C1860.f5 > 0) {
        w->f5--;
        if (w->f5 == 0) {
            u8 p = w->phase;

            if (p == 1) {
                func_002A6680(2);
            } else if (p == 2) {
                func_002A6680(3);
            } else if (p == 3) {
                func_002A6680(5);
            } else if (p == 5) {
                if (w->f7 == 6) {
                    func_002A6680(0xC);
                } else {
                    func_002A6680(6);
                }
            } else if (p == 0xD) {
                func_002A6680(0xE);
            } else if (p == 0xE) {
                func_002A6680(0xF);
            } else if (p == 0xF) {
                func_002A6680(0x10);
            } else if (p == 0x10) {
                func_002A6680(0x11);
            } else if (p == 0x11) {
                func_002A6680(0x12);
            }
        }
    }
}

//@ func_002A6BF0 0x2a6bf0
void func_002A6BF0(void)
{
    StWork *w = &D_005C1860;

    func_002A6F90();
    func_0029E3C0();
    if (w->phase) {
        func_0029DD80();
    }
    func_0029DE40();
    if (w->phase >= 5 && w->phase < 0xE) {
        func_002A1970();
    }
    if (w->phase == 0xE) {
        func_0029E680();
    }
    if (w->phase == 0xF) {
        func_0029ECB0();
    }
    if (w->phase == 0x10) {
        func_0029F470();
    }
    if (D_005C1860.f171 == 1) {
        func_0029FB00(0x18, 0xC0, 0x80);
    }
}

//@ func_002A6CD0 0x2a6cd0
void func_002A6CD0(void)
{
    StObj *o = &D_005C1830;

    func_00244AD0(3, 1);
    if (o->f8 == NULL) {
        func_001013D0(0);
        o->f8 = func_001026A0(1, 4, NULL, 1, 0, 0, "SceneTitle.c", 0x647);
        o->state = 0;
    }
}

//@ func_002A6D50 0x2a6d50
void func_002A6D50(void)
{
    int i;
    StObj *o = &D_005C1830;

    for (i = 0x305; i <= 0x31E; i++) {
        func_00244840(i, 1);
    }
    func_00244840(0x302, 2);
    func_00244840(0x300, 0);
    func_00244920();
    if (o->f8 != NULL) {
        func_00102E90(o->f8);
        o->f8 = NULL;
        o->state = 0;
    }
}

//@ func_002A6DE0 0x2a6de0
void func_002A6DE0(void)
{
    StObj *o = &D_005C1830;

    if (o->buf == NULL) {
        func_00102FD0(0);
        o->buf = func_001026A0(1, 5, NULL, 0, 0, 0, "SceneTitle.c", 0x66C);
        func_00102FD0(1);
        func_00102930(0);
        o->state = 0;
    }
}

//@ func_002A6E60 0x2a6e60
void func_002A6E60(void)
{
    StObj *o = &D_005C1830;

    if (o->state == 0) {
        void *p;

        func_00102930(1);
        p = o->buf;
        o->buf = func_002A9360(p);
        func_00102FD0(0);
        func_00102E90(p);
        func_00102FD0(1);
        o->f4 = func_00102D80(0x40, 0x24);
        func_00144060(o->f4, o->f8, 0x1D00);
        o->state = 1;
        o->lerp.cur[0] = 0;
        o->lerp.cur[1] = 0;
        o->lerp.cur[2] = 0;
        o->lerp.cur[3] = 0;
        o->lerp.tgt[0] = 0;
        o->lerp.tgt[1] = 0;
        o->lerp.tgt[2] = 0;
        o->lerp.tgt[3] = 0;
        o->lerp.len = 0;
        o->lerp.time = 0;
        o->lerp.a0 = 0;
        o->lerp.a1 = 0;
        o->f24[0] = 0;
        o->f24[1] = 0;
        o->f24[2] = 0;
        o->f24[3] = 0;
    }
}

//@ func_002A6F30 0x2a6f30
void func_002A6F30(void)
{
    StObj *o = &D_005C1830;

    if (o->state != 0) {
        func_00144020(o->f4);
        func_00102E90(o->f4);
        o->f4 = NULL;
        func_00102E90(o->buf);
        o->buf = NULL;
        o->state = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A6F90);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A7270);

/* cmnparts wrappers on the title's parts pack; the last two int arguments come in the
   opposite order of the cmnparts parameters */
//@ func_002A7550 0x2a7550
void func_002A7550(int i, s16 *r, int a, int c, int b)
{
    func_001B1890(D_005C1830.buf, i, r[0], r[1], 0, r[2], r[3], a, b, c);
}

//@ func_002A75A0 0x2a75a0
void func_002A75A0(int i, s16 *r, s16 *uv, int a, int c, int b)
{
    func_001B18F0(D_005C1830.buf, i, r[0], r[1], 0, r[2], r[3], uv[0], uv[1], uv[2], uv[3], a, b, c);
}

//@ func_002A7610 0x2a7610
void func_002A7610(int i, s16 *pt, int a, int c, int b, f32 sx, f32 sy)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1460(D_005C1830.buf, i, pos, a, b, c, sx, sy);
}

//@ func_002A7670 0x2a7670
void func_002A7670(int i, int j, s16 *pt, int a, int c, int b, f32 sx, f32 sy)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1970(D_005C1830.buf, i, j, pos, a, b, c, sx, sy);
}

//@ func_002A76E0 0x2a76e0
void func_002A76E0(int i, s16 *pt, u8 *col, int c, int b, f32 sx, f32 sy)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B15B0(D_005C1830.buf, i, pos, col, b, c, sx, sy);
}

//@ func_002A7740 0x2a7740
void func_002A7740(int i, int a)
{
    CpBuf *b = D_005C1830.buf;

    func_00104F90(CP_IMG(b, i), 0x1D00, 0x3FFC, a);
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A7790);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A7F90);

//@ func_002A8790 0x2a8790
void func_002A8790(void)
{
    StFlags *t = &D_005C19F0;
    int i;

    func_00118BC0(t, sizeof(StFlags));
    for (i = 0; i < 0x40; i++) {
        t->a[i] = 0xFF;
    }
    for (i = 0; i < 0x3E; i++) {
        t->b[i] = 0xFF;
    }
    for (i = 0; i < 0x85; i++) {
        t->c[i] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        t->d[i] = 0xFF;
    }
    func_001C40D0();
}

/* flag lists: add a if it is not there yet; 1 = present or added, 0 = list full */
#define ST_FLAG_ADD(name, m, n)                                         \
    int name(int a)                                                     \
    {                                                                   \
        StFlags *t = &D_005C19F0;                                       \
        int i;                                                          \
                                                                        \
        for (i = 0; i < n; i++) {                                       \
            if (a == t->m[i]) {                                         \
                return 1;                                               \
            }                                                           \
        }                                                               \
        for (i = 0; i < n; i++) {                                       \
            if (t->m[i] == 0xFF) {                                      \
                t->m[i] = a;                                            \
                return 1;                                               \
            }                                                           \
        }                                                               \
        return 0;                                                       \
    }

//@ func_002A8900 0x2a8900
ST_FLAG_ADD(func_002A8900, a, 0x40)

/* the same on list b, bit 7 set if f */
//@ func_002A8980 0x2a8980
int func_002A8980(int a, int f)
{
    StFlags *t = &D_005C19F0;
    int i;

    for (i = 0; i < 0x3E; i++) {
        if (a == (t->b[i] & 0x7F)) {
            if (f) {
                t->b[i] |= 0x80;
            }
            return 1;
        }
    }
    for (i = 0; i < 0x3E; i++) {
        if (t->b[i] == 0xFF) {
            t->b[i] = a;
            if (f) {
                t->b[i] |= 0x80;
            }
            return 1;
        }
    }
    return 0;
}

//@ func_002A8A20 0x2a8a20
ST_FLAG_ADD(func_002A8A20, c, 0x85)

//@ func_002A8AA0 0x2a8aa0
ST_FLAG_ADD(func_002A8AA0, d, 4)

/* the four flag lists applied: models (a), motions (b, bit 7 = second argument), list c twice
   (once, then for each of the three D_0039C198 values), flags (d); then the lists are reset */
//@ func_002A8B20 0x2a8b20
void func_002A8B20(int m)
{
    StFlags *t = &D_005C19F0;
    int i;
    int k;

    for (i = 0; i < 0x40; i++) {
        if (t->a[i] != 0xFF) {
            func_001C4BD0(t->a[i], m, 1);
            func_001C4CF0(t->a[i]);
        }
    }
    for (i = 0; i < 0x3E; i++) {
        u8 v = t->b[i];

        if (v != 0xFF) {
            /* `? 1 : 0` here: with `!= 0` the CSE'd `v & 0x7F` (s2) is scheduled first */
            func_0017ADF0(v & 0x7F, (v & 0x80) ? 1 : 0, 1);
            func_0017AEF0(v & 0x7F);
        }
    }
    for (i = 0; i < 0x85; i++) {
        if (t->c[i] != 0xFF) {
            func_0016BFF0(t->c[i], 1);
        }
    }
    func_001C5490();
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 0x85; i++) {
            if (t->c[i] != 0xFF) {
                func_0016C0A0(t->c[i], D_0039C198[k], 1);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (t->d[i] != 0xFF) {
            func_002EBE80(t->d[i], 1);
        }
    }
    func_002EBF80();
    func_002A8790();
}

/* the same with wait 0 and without the second calls */
//@ func_002A8CB0 0x2a8cb0
void func_002A8CB0(int m)
{
    StFlags *t = &D_005C19F0;
    int i;

    for (i = 0; i < 0x40; i++) {
        if (t->a[i] != 0xFF) {
            func_001C4BD0(t->a[i], m, 0);
        }
    }
    for (i = 0; i < 0x3E; i++) {
        u8 v = t->b[i];

        if (v != 0xFF) {
            func_0017ADF0(v & 0x7F, (v & 0x80) != 0, 0);
        }
    }
    for (i = 0; i < 0x85; i++) {
        if (t->c[i] != 0xFF) {
            func_0016BFF0(t->c[i], 0);
        }
    }
    for (i = 0; i < 4; i++) {
        if (t->d[i] != 0xFF) {
            func_002EBE80(t->d[i], 0);
        }
    }
}

/* only the second calls (wait 0), then reset */
//@ func_002A8DC0 0x2a8dc0
void func_002A8DC0(void)
{
    StFlags *t = &D_005C19F0;
    int i;
    int k;

    for (i = 0; i < 0x40; i++) {
        if (t->a[i] != 0xFF) {
            func_001C4CF0(t->a[i]);
        }
    }
    for (i = 0; i < 0x3E; i++) {
        u8 v = t->b[i];

        if (v != 0xFF) {
            func_0017AEF0(v & 0x7F);
        }
    }
    func_001C5490();
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 0x85; i++) {
            if (t->c[i] != 0xFF) {
                func_0016C0A0(t->c[i], D_0039C198[k], 0);
            }
        }
    }
    func_002EBF80();
    func_002A8790();
}

//@ func_002A8ED0 0x2a8ed0
void func_002A8ED0(void)
{
    func_001C4F30();
    func_0017B090();
    func_001C54A0();
    func_002EC070();
    func_002A8790();
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A8F10);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A9000);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A90F0);

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A91E0);

//@ func_002A92D0 0x2a92d0
void func_002A92D0(StLz *h, u8 *dst)
{
    switch (h->type) {
    case 0:
        func_002A8F10(h, dst);
        break;
    case 1:
        func_002A9000(h, dst);
        break;
    case 2:
        func_002A90F0(h, dst);
        break;
    case 3:
        func_002A91E0(h, dst);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/SceneTitle", func_002A9360);
