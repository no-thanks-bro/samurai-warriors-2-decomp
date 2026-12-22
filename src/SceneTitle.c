/* SceneTitle.c -- 0x29DAD0-0x2A93A0 (71 functions, 0xB8D0 bytes).
   Batch 54: first C functions, written in the real build; functions tagged "//@ name 0xADDR"
   for tools/mwcc_try.py. Status: 71/71 MATCH (batch 63:
   func_002A0180, the menu scroll position, docs/notes/batch63.md) (--data
   clean; batch 56 added 20: the flag-list loops, the menu step pair, the phase set-ups
   func_002A44A0..func_002A5D50 built from the st_lerp_* inlines, docs/notes/batch56.md;
   batch 58 added 12: the reset block func_002A3A10, the fades func_002A6090, the phase switch
   func_002A6680 with func_0029DB30 / func_0029FB00 (rodata range widened), the GS sprite /
   frame drawers, docs/notes/batch58.md); the LZ unpackers func_002A8F10 / 9000 /
   90F0 / 91E0 (one macro, ST_UNLZ; static, as func_002A9360 needs them) in batch 313. Static functions: func_002A6680 needs its callees func_0029DB30 (and
   func_0029DAD0), func_002A3A10, the set-ups and func_002A6090 static (none writes v0).
   Title screen scene: the title object D_005C1830 (state, the 0x24-byte animated texture
   object, two LINKDATA files: 1/4 and the parts pack 1/5, unpacked by func_002A9360), the menu
   work block D_005C1860 (phase byte, 18 interpolators drawn with the cmnparts API through the
   wrappers func_002A7550..func_002A7740), and the flag lists D_005C19F0 (used by sc_ctrl.c).

   Data of this unit (docs/notes/batch54.md, batch58.md): .rodata range 0x38D680-0x38D7C0:
     the jump tables of func_0029DB30 / func_0029FB00 / func_002A6680, the literals "%3d" and
     "%02d'%02d\"%02d" (func_0029FB00) and "SceneTitle.c" (func_002A6CD0 / func_002A6DE0)
     .sdata range 0x39C190-0x39C198: the 7-byte table of func_002A1970 (a local array's initialiser)
     .bss    0x5C1830 StObj, 0x5C1860 StWork, 0x5C19F0 StFlags */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "macros.h"
#include "tu_0030B0B0.h"  /* batch 257 */
#include "vu0.h"
#include "cmnparts.h"
#include "SeManager.h"
#include "SceneTitle.h"
#include "ModelManager.h"
#include "MotionManager.h"
#include "FlagModel.h"
#include "font.h"
#include "Weapon.h"      /* func_0016BFF0 / func_0016C0A0 (batch 83) */
#include "tu_003524F0.h"    /* func_003525B0 (batch 229) */
#include "tu_00143B80.h"    /* func_00143F80 / 0x144020 / 0x144060 (batch 251) */

/* the interpolator StLerp (0x14, the same layout as Bullet.c's BulletLerp / cmnparts.c's
   CpLerp) and the title object StObj D_005C1830 (0x30): SceneTitle.h (batch 71) */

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
    u32 size;       /* 0x04 unpacked size */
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
/* the rest rects of func_002A3A10 (batch 58) */
extern const s16 D_0038D4A0[4], D_0038D4C0[4], D_0038D4D0[4], D_0038D4E0[4], D_0038D500[4],
    D_0038D520[4], D_0038D548[4], D_0038D5B8[4], D_0038D5D0[4];
extern s16 D_0039C198[4];       /* .sdata: three s16 arguments of func_0016C0A0 */
extern int D_005F4200[];        /* .bss (StateConfig.c: int[], saveload.c: u8[]) */

void func_001A5640(u8 *out, u8 *src);
int func_001B4EF0(StLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
/* func_00144020 / func_00144060: tu_00143B80.h (batch 251) */
void func_00244AD0(int bank, int wait);         /* SeManager.c */
void func_00244920(void);                       /* SeManager.c */
void func_001C4F30(void);
void func_0017B090(void);
void func_001C54A0(void);
void func_002EC070(void);

void func_002A6680(u8 k);
static u64 func_002A7740(int i, int a);    /* the texture handle of pack image i (func_00104F90) */
void func_0029DE40(void);
static void func_0029E3C0(void);
static void func_0029E680(void);
static void func_0029ECB0(void);
static void func_0029F470(void);
static void func_002A7610(int i, s16 *pt, int a, f32 sx, f32 sy, int c, int b);
static void func_0029FB00(int x, int y, u8 alpha);
static void func_002A1970(void);
static void func_002A7270(int y, int alpha, int a);    /* VU0 (C since batch 225); 0x10, 1 from func_0029E3C0 */
void *func_002A9360(StLz *p);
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
static void func_0029DAD0(void)
{
    StWork *w = &D_005C1860;
    int n = w->f18A;

    w->f18B = n ? st_rand() % n : 0;
}

/* collects the list f172 of the menu: for each of the 24 entries whose GameState byte
   (0x254B + 4i) is set, its item number (k = i with 6 and 12 skipped). `static` with
   func_0029DAD0: neither writes v0, which func_002A6680 relies on */
//@ func_0029DB30 0x29db30
static void func_0029DB30(void)
{
    StWork *const w = &D_005C1860;
    int i;
    int k;
    u8 *p;

    if (D_005C1860.f18A != 0) {
        func_0029DAD0();
        return;
    }
    w->f18A = 0;
    for (i = 0, p = (u8 *)&D_004DEAB0; i < 0x18; i++, p += 4) {
        if (p[0x254B] > 0) {
            k = 0;
            switch (i) {
            case 0:
                k = 0;
                break;
            case 1:
                k = 1;
                break;
            case 2:
                k = 2;
                break;
            case 3:
                k = 3;
                break;
            case 4:
                k = 4;
                break;
            case 5:
                k = 5;
                break;
            case 6:
                k = 7;
                break;
            case 7:
                k = 8;
                break;
            case 8:
                k = 9;
                break;
            case 9:
                k = 0xA;
                break;
            case 10:
                k = 0xB;
                break;
            case 11:
                k = 0xD;
                break;
            case 12:
                k = 0xE;
                break;
            case 13:
                k = 0xF;
                break;
            case 14:
                k = 0x10;
                break;
            case 15:
                k = 0x11;
                break;
            case 16:
                k = 0x12;
                break;
            case 17:
                k = 0x13;
                break;
            case 18:
                k = 0x14;
                break;
            case 19:
                k = 0x15;
                break;
            case 20:
                k = 0x16;
                break;
            case 21:
                k = 0x17;
                break;
            case 22:
                k = 0x18;
                break;
            case 23:
                k = 0x19;
                break;
            }
            w->f172[w->f18A] = k;
            w->f18A++;
        }
    }
    func_0029DAD0();
}

//@ func_0029DD30 0x29dd30
static void func_0029DD30(void)
{
    u8 buf[16];

    D_005C1860.f18A = 0;
    func_001A5640(buf, func_003525B0(0));
    D_005C1860.f172[0] = buf[10];
    D_005C1860.f18B = 0;
}

//@ func_0029DD80 0x29dd80
static void func_0029DD80(void)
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

/* GS screen coordinates (as PartsSugo6.c PS_SY / PF_X / PF_Y): y scaled 640/480 * 448/512,
   then divided by the SPR 0x154 word */
#define ST_SY(y) ((y) * 640 / 480 * 448 / 512)
#define ST_X(v) ((v) * 16 + 0x7000)
#define ST_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)

/* 1 in n (st_rand): the if / return form keeps the original's materialised 0 / 1 */
static inline int st_one_in(u32 n) { if (st_rand() % n == 0) { return 1; } return 0; }

/* the title logo (lerp 0, image 1), its flash (image 1 again, centred on the logo, while f18C
   is 1: f18D counts 20 frames down, then a 180-frame pause, then a 1-in-100 chance per frame)
   and the "press start" line (lerp 1, image 0, alpha 0x60 + 32 sin(t), t = 6 s period), the
   line's own flash, and image 2 (lerp 2). The centre offset as two plain statements in order
   (r[0] first): a temporary or an inline reorders the loads (batch 251) */
//@ func_0029DE40 0x29de40
void func_0029DE40(void)
{
    u8 a;
    int x;
    int y;
    s16 r[4];
    s16 r2[4];
    s16 uv[4];
    u64 tex;
    f32 s;
    u64 *p;
    StWork *const w = &D_005C1860;
    StObj *const o = &D_005C1830;

    func_001B4EF0(&w->lerp[0], r, &a, 1, 1.0f);
    func_002A7550(1, r, a, 1, 1);
    if (w->phase != 0) {
        return;
    }
    if (w->f18C == 1) {
        tex = func_002A7740(1, 1);
        r[0] -= (s16)(r[2] >> 1);
        r[1] -= (s16)(r[3] >> 1);
        func_001B1AF0(o->buf, 1, &x, &y);
        uv[2] = x;
        uv[3] = y;
        uv[0] = 0;
        uv[1] = 0;
        func_001B1B30(r, uv, 0, 1, tex, 0x14 - w->f18D, 0x14);
    }
    tex = func_002A7740(0, 1);
    func_001B4EF0(&w->lerp[1], r2, &a, 0, 1.0f);
    func_001B1AF0(o->buf, 0, &x, &y);
    uv[0] = 0;
    uv[2] = x;
    uv[3] = y;
    uv[1] = 0;
    s = vu0Micro00(6.2831855f * (f32)((u32)func_00102090() % 60) / 60.0f - 3.1415927f);
    p = func_00105980(tex, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(32.0f * s) + 0x60, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(uv[2] << 4 | 8, uv[3] << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(ST_X(r2[0]), ST_Y(ST_SY(r2[1])), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(ST_X(r2[2] + r2[0]), ST_Y(ST_SY(r2[3]) + ST_SY(r2[1])), 0xFFFE);
    func_00105A20(p, 1);
    if (w->f18C == 1 && w->f18D < 0x1F) {
        func_001B1B30(r2, uv, 0, 1, tex, 0x1E - w->f18D, 0x1D);
    }
    if (w->f18D > 0) {
        w->f18D--;
        if (w->f18D == 0 && w->f18C == 1) {
            w->f18C = 0;
            w->f18D = 0xB4;
        }
    }
    if (w->f18C == 0 && w->f18D == 0 && st_one_in(100)) {
        w->f18D = 0x3C;
        w->f18C = 1;
    }
    func_001B4EF0(&w->lerp[2], r2, &a, 0, 1.0f);
    func_002A7550(2, r2, a, 1, 1);
}

/* draws the menu parts: each interpolator's current rect / alpha (func_001B4EF0, not
   linear) as pack image i; lerp 7..10 through the global, the rest through w */
#define ST_DRAW(l, i)                                                                   \
    func_001B4EF0(l, r, &a, 0, 1.0f);                                                   \
    func_002A7550(i, r, a, 0, 1);

//@ func_0029E3C0 0x29e3c0
static void func_0029E3C0(void)
{
    StWork *const w = &D_005C1860;
    u8 a;
    s16 r[4];

    ST_DRAW(&D_005C1860.lerp[7], 0xC)
    ST_DRAW(&D_005C1860.lerp[10], 0x15)
    ST_DRAW(&D_005C1860.lerp[9], 0x16)
    ST_DRAW(&D_005C1860.lerp[8], 0xF)
    func_001B4EF0(&D_005C1860.lerp[10], r, &a, 0, 1.0f);
    if (D_005C1860.phase >= 3) {
        func_002A7270(r[1], 0x10, 1);
    }
    ST_DRAW(&w->lerp[12], 0xD)
    ST_DRAW(&w->lerp[11], w->f172[w->f18B] + 0x17)
    ST_DRAW(&w->lerp[13], 0x10)
    ST_DRAW(&w->lerp[14], 0x11)
    ST_DRAW(&w->lerp[15], 0x14)
    ST_DRAW(&w->lerp[16], 0xE)
    ST_DRAW(&w->lerp[17], 0x13)
}

/* the two 8-entry {x, y, z} tables of the menu entries' positions (f170 == 1: 7 entries,
   else 6); also read by the VU0 functions */
typedef struct {
    f32 x, y, z;
} StV3;
extern const StV3 D_0038D3D0[], D_0038D430[];
#define ST_V3(i) (D_005C1860.f170 == 1 ? &D_0038D3D0[i] : &D_0038D430[i])

static inline f32 st_fmax(f32 a, f32 b)
{
    f32 r;

    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* the curve the menu entries run on: four cubic Bezier segments of points {x, y}, the end point
   of a segment is the first of the next */
typedef struct {
    s16 x, y;
} StPt;
typedef struct {
    QVec r[4];
} StMat;
extern const StPt D_0038D390[];

/* the menu has 7 entries (else 6); u8: as an int the test folds to a bne */
static inline u8 st_is1(void) { return D_005C1860.f170 == 1; }
/* the four control points from point k on into the matrix m */
#define ST_SEG(k)                                                                       \
    m.r[0].x = D_0038D390[k].x;                                                         \
    m.r[0].y = D_0038D390[k].y;                                                         \
    m.r[0].z = 0.0f;                                                                    \
    m.r[0].w = 0.0f;                                                                    \
    m.r[1].x = D_0038D390[k + 1].x;                                                     \
    m.r[1].y = D_0038D390[k + 1].y;                                                     \
    m.r[1].z = 0.0f;                                                                    \
    m.r[1].w = 0.0f;                                                                    \
    m.r[2].x = D_0038D390[k + 2].x;                                                     \
    m.r[2].y = D_0038D390[k + 2].y;                                                     \
    m.r[2].z = 0.0f;                                                                    \
    m.r[2].w = 0.0f;                                                                    \
    m.r[3].x = D_0038D390[k + 3].x;                                                     \
    m.r[3].y = D_0038D390[k + 3].y;                                                     \
    m.r[3].z = 0.0f;                                                                    \
    m.r[3].w = 0.0f;

/* the point as ints; the NULL tests stay in the code for the caller's locals */
static inline void st_out(int *x, int *y, QVec *o)
{
    if (x != NULL) {
        *x = (int)o->x;
    }
    if (y != NULL) {
        *y = (int)o->y;
    }
}

/* draws the chosen menu entry's image while it slides from its place on the menu's curve to x
   256 (phase 0xE, f5 counts 15 frames down) */
//@ func_0029E680 0x29e680
static void func_0029E680(void)
{
    int x;
    int y;
    s16 r[4];
    QVec q;
    QVec out;
    StMat m;
    StMat m2;
    StWork *const w = &D_005C1860;
    int k = D_005C1860.f7 >= 5 ? w->f7 + 1 : w->f7;
    f32 s = (f32)w->f5 / 15.0f;
    int n = st_is1() ? 3 : 2;
    f32 t = (st_is1() ? &D_0038D3D0[n] : &D_0038D430[n])->x;
    f32 u;

    if (0.0f > t) {
        t += 4.0f;
    }
    if (4.0f <= t) {
        t -= 4.0f;
    }
    if (1.0f >= t) {
        ST_SEG(0)
    } else if (2.0f >= t) {
        t -= 1.0f;
        ST_SEG(3)
    } else if (3.0f >= t) {
        t -= 2.0f;
        ST_SEG(6)
    } else if (4.0f >= t) {
        t -= 3.0f;
        ST_SEG(9)
    }
    u = 1.0f - t;
    q.x = u * u * u;
    q.y = 3.0f * t * u * u;
    q.z = 3.0f * t * t * u;
    q.w = t * t * t;
    vu0CopyMatrix(&m2, &m);
    vu0ApplyMatrix(&out, &m2, &q);
    st_out(&x, &y, &out);
    r[0] = x;
    r[1] = y;
    /* read back from r[0]: with x in the expression two registers and the li order differ */
    r[0] = r[0] * s + 256.0f * (1.0f - s);
    r[2] = -1;
    r[3] = -1;
    func_002A7550(k + 3, r, 0x80, 1, 2);
}

/* draws the chosen menu entry at x 256 and three glow copies of it that grow from nothing to 10,
   5 and 3 times its size while they fade out (phase 0xF, f5 counts 60 frames down) */
//@ func_0029ECB0 0x29ecb0
static void func_0029ECB0(void)
{
    u8 c[4];
    int x;
    int y;
    s16 r[4];
    QVec q;
    QVec out;
    StMat m;
    StMat m2;
    StWork *const w = &D_005C1860;
    int k = D_005C1860.f7 >= 5 ? w->f7 + 1 : w->f7;
    f32 s = 1.0f - (f32)w->f5 / 60.0f;
    int n = st_is1() ? 3 : 2;
    f32 t = (st_is1() ? &D_0038D3D0[n] : &D_0038D430[n])->x;
    f32 u;
    f32 v;

    if (0.0f > t) {
        t += 4.0f;
    }
    if (4.0f <= t) {
        t -= 4.0f;
    }
    if (1.0f >= t) {
        ST_SEG(0)
    } else if (2.0f >= t) {
        t -= 1.0f;
        ST_SEG(3)
    } else if (3.0f >= t) {
        t -= 2.0f;
        ST_SEG(6)
    } else if (4.0f >= t) {
        t -= 3.0f;
        ST_SEG(9)
    }
    u = 1.0f - t;
    q.x = u * u * u;
    q.y = 3.0f * t * u * u;
    q.z = 3.0f * t * t * u;
    q.w = t * t * t;
    vu0CopyMatrix(&m2, &m);
    vu0ApplyMatrix(&out, &m2, &q);
    st_out(&x, &y, &out);
    r[0] = 0x100;
    r[1] = y;
    r[2] = -1;
    r[3] = -1;
    v = 64.0f - 64.0f * s * s;
    c[0] = v;
    c[1] = v;
    c[2] = v;
    c[3] = v;
    v = 10.0f * s * s;
    func_002A76E0(k + 3, r, c, v, v, 1, 2);
    v = 5.0f * s * s;
    func_002A76E0(k + 3, r, c, v, v, 1, 2);
    v = st_fmax(0.0f, -2.0f + v);
    func_002A76E0(k + 3, r, c, v, v, 1, 2);
    func_002A7610(k + 3, r, 0x80, 1.0f, 1.0f, 1, 2);
}

/* draws the chosen menu entry's image at x 256 while it fades out, three times as wide and
   squashed to no height at the end (phase 0x10, f5 counts 30 frames down) */
//@ func_0029F470 0x29f470
static void func_0029F470(void)
{
    int x;
    int y;
    s16 r[4];
    QVec q;
    QVec out;
    StMat m;
    StMat m2;
    StWork *const w = &D_005C1860;
    int k = D_005C1860.f7 >= 5 ? w->f7 + 1 : w->f7;
    f32 v;
    f32 s;
    int n;
    f32 t;
    f32 u;

    s = (f32)w->f5 / 30.0f;
    v = 3.0f - (f32)w->f5 / 10.0f;
    n = st_is1() ? 3 : 2;
    t = (st_is1() ? &D_0038D3D0[n] : &D_0038D430[n])->x;
    if (0.0f > t) {
        t += 4.0f;
    }
    if (4.0f <= t) {
        t -= 4.0f;
    }
    if (1.0f >= t) {
        ST_SEG(0)
    } else if (2.0f >= t) {
        t -= 1.0f;
        ST_SEG(3)
    } else if (3.0f >= t) {
        t -= 2.0f;
        ST_SEG(6)
    } else if (4.0f >= t) {
        t -= 3.0f;
        ST_SEG(9)
    }
    u = 1.0f - t;
    q.x = u * u * u;
    q.y = 3.0f * t * u * u;
    q.z = 3.0f * t * t * u;
    q.w = t * t * t;
    vu0CopyMatrix(&m2, &m);
    vu0ApplyMatrix(&out, &m2, &q);
    st_out(&x, &y, &out);
    r[1] = y;    /* before r[0]: the other orders shift the scheduling of the tail */
    r[0] = 0x100;
    r[2] = -1;
    r[3] = -1;
    func_002A7610(k + 3, r, (int)(128.0f * s), 1.0f + 2.0f * (1.0f - s * s),
                  st_fmax(0.0f, 2.0f + -1.0f * (v - 1.0f) * (v - 1.0f)), 1, 2);
}

/* the save-slot summary panel (x, y, alpha): play mode, name, place, play time and the two
   level / rank numbers, drawn with the font.c state D_0047C0A4.. saved and restored. The save
   summary as func_001A5640 fills it (12 bytes; func_0029DD30 reads byte 0xA). The callees are
   asm; declared here as PartsSugo6.c / MovieTelop.c do (PartsSugo6.c has func_0019D0B0 void) */
typedef struct {
    int time;       /* 0x0 play time in frames */
    s16 f4;         /* 0x4 */
    u8 mode;        /* 0x6 */
    u8 f7;          /* 0x7 */
    u8 f8;          /* 0x8 */
    u8 f9;
    u8 fA;          /* 0xA */
    u8 fB;          /* 0xB */
} StSave;
extern char *D_00382890[];
extern char *D_00398228[];
/* func_001A9110 (tu_001A8A00 frame): types.h (batch 73) */
/* func_0030B380: types.h (batch 73) */
int func_0019CEC0(int a, int b, f32 sc);

/* frames (60 per second) to minutes, seconds, milliseconds: `p != NULL` keeps the original's
   tests of the callers' stack addresses (a bare `if (p)` is folded away) */
static inline void st_time(int t, int *ms, int *sec, int *min)
{
    if (ms != NULL) {
        *ms = t % 60 * 1000 / 60;
    }
    if (sec != NULL) {
        *sec = t / 60 % 60;
    }
    if (min != NULL) {
        *min = t / 60 / 60;
    }
}

//@ func_0029FB00 0x29fb00
static void func_0029FB00(int x, int y, u8 alpha)
{
    int min;
    int sec;
    int ms;
    StSave s;
    s16 r[4];
    u8 buf[0x100];
    int k;
    int w;
    int keep;
    CpObj *o;
    int n;

    func_001A5640((u8 *)&s, func_003525B0(0));
    k = s.fB < 0x1A;
    if (k) {
        w = 0x1C0;
    } else {
        w = 0x174;
    }
    func_001A9110(x, y, 0, w, 0x88, alpha, 3);
    keep = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A4[1] = 6;
    D_0047C0A4[2] = 6;
    D_0047C0A4[3] = 6;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C0[1] = 20.0f;
    func_00146630(D_00382890[s.mode], x + 0x10, y + 8, 3, NULL);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C0[1] = 16.0f;
    r[0] = x + 0x20;
    r[1] = y + 0x60;
    r[2] = -1;
    r[3] = -1;
    if (s.mode == 2) {
        r[1] = y + 0x38;
        func_002A7550(0x5E, r, alpha, 0, 3);
        func_00120820(buf, "%3d", s.f4);
        func_0030B380(buf, x + 0x88, y + 0x38, 3, 0, 16.0f);
    } else {
        if (s.mode == 0) {
            n = 0;
            switch (s.f7) {
            case 0:
                n = 0;
                break;
            case 1:
                n = 1;
                break;
            case 2:
                n = 2;
                break;
            case 3:
                n = 3;
                break;
            case 4:
                n = 4;
                break;
            case 5:
                n = 5;
                break;
            case 6:
                n = 7;
                break;
            case 7:
                n = 8;
                break;
            case 8:
                n = 9;
                break;
            case 9:
                n = 0xA;
                break;
            case 10:
                n = 0xB;
                break;
            case 11:
                n = 0xD;
                break;
            case 12:
                n = 0xE;
                break;
            case 13:
                n = 0xF;
                break;
            case 14:
                n = 0x10;
                break;
            case 15:
                n = 0x11;
                break;
            case 16:
                n = 0x12;
                break;
            case 17:
                n = 0x13;
                break;
            case 18:
                n = 0x14;
                break;
            case 19:
                n = 0x15;
                break;
            case 20:
                n = 0x16;
                break;
            case 21:
                n = 0x17;
                break;
            case 22:
                n = 0x18;
                break;
            case 23:
                n = 0x19;
                break;
            }
            func_00120820(buf, D_00398228[0], func_0019D0B0((char *)buf, n));
            func_00146630(buf, x + 0x20, y + 0x24, 3, NULL);
        }
        func_00146F10(func_0019D410((char *)buf, s.f8), x + 0x28, y + 0x38, 0xE0, 0x10, 3, 0);
        func_0030B220(func_0019D4B0((char *)buf, s.f8), x + 0x108, y + 0x4C, 3, 0, 16.0f);
        func_002A7550(0x5A, r, alpha, 0, 3);
        st_time(s.time, &ms, &sec, &min);
        func_00120820(buf, "%02d'%02d\"%02d", min, sec, ms / 10);
        func_0030B380(buf, x + 0x64, y + 0x60, 3, 0, 16.0f);
    }
    o = func_001AEA40(x + 0x110, y + 0x20, 0, 0x40, 0x48, alpha, 0, 0);
    func_001AF1F0(o, s.fA, 0);
    func_001AF930(o, 3);
    if (k) {
        func_001B0250(func_0019D220(s.fA), func_0019D1E0(s.fA), x + 0x100, y + 0x10, 0, 3, 6, 0x80, 16.0f,
                      16.0f);
        n = func_0019CEC0(func_0019D220(s.fB), func_0019D1E0(s.fB), 16.0f);
        func_001B0250(func_0019D220(s.fB), func_0019D1E0(s.fB), x + w - 0x14 - n, y + 0x70, 0, 3, 6, 0x80,
                      16.0f, 16.0f);
        o = func_001AEA40(x + 0x15C, y + 0x28, 0, 0x40, 0x48, alpha, 0, 0);
        func_001AF1F0(o, s.fB, 0);
        func_001AF930(o, 3);
    } else {
        n = func_0019CEC0(func_0019D220(s.fA), func_0019D1E0(s.fA), 16.0f);
        func_001B0250(func_0019D220(s.fA), func_0019D1E0(s.fA), x + w - 0x14 - n, y + 0x10, 0, 3, 6, 0x80,
                      16.0f, 16.0f);
    }
    D_0047C0A4[0] = keep;
    D_0047C0A4[1] = keep;
    D_0047C0A4[2] = keep;
    D_0047C0A4[3] = keep;
}

//@ func_002A0170 0x2a0170
static void func_002A0170(void)
{
    D_005C1860.f5 = 0xF;
}

/* menu entry i's position while the menu scrolls by one entry (f6 = 1 / 2: the direction; f5
   counts 15 frames down): from entry k (the neighbour) to i, x the short way round the 4.0
   circle; the entry that wraps (m) dips through y */
//@ func_002A0180 0x2a0180
static void func_002A0180(f32 *out, int i)
{
    StWork *const w = &D_005C1860;
    int n;
    int k;
    int m;
    f32 t;
    f32 s;
    f32 v;

    t = (f32)D_005C1860.f5 / 15.0f;
    s = 1.0f - t;
    if (D_005C1860.f170 == 1) {
        n = 7;
    } else {
        n = 6;
    }
    k = i;
    if (w->f6 == 1) {
        k = (i + n - 1) % n;
    } else if (w->f6 == 2) {
        k = (i + 1) % n;
    }
    if (3.0f < ST_V3(i)->x - ST_V3(k)->x) {
        out[0] = ST_V3(k)->x + s * (ST_V3(i)->x - ST_V3(k)->x - 4.0f);
    } else if (-3.0f > ST_V3(i)->x - ST_V3(k)->x) {
        out[0] = ST_V3(k)->x + s * (4.0f + (ST_V3(i)->x - ST_V3(k)->x));
    } else {
        out[0] = ST_V3(k)->x + s * (ST_V3(i)->x - ST_V3(k)->x);
    }
    if (0.0f > out[0]) {
        out[0] += 4.0f;
    } else if (4.0f <= out[0]) {
        out[0] -= 4.0f;
    }
    out[2] = ST_V3(k)->z + s * (ST_V3(i)->z - ST_V3(k)->z);
    if (w->f6 == 1) {
        m = n - 1;
    } else if (w->f6 == 2) {
        m = 0;
    }
    if (m == k) {
        v = 2.0f + -4.0f * s;
        if (0.0f > v) {
            v *= -1.0f;
        }
        v = st_fmax(0.0f, v - 1.0f);    /* its own statement: before ST_V3(i)'s f170 load */
        out[1] = v * ST_V3(i)->y;
    } else {
        out[1] = ST_V3(k)->y + s * (ST_V3(i)->y - ST_V3(k)->y);
    }
}

/* menu entry i's position while the menu turns (f5 counts 15 frames down). `n >= i` gives the
   original's `slt v1` (`i <= n` gives `slt at`) */
//@ func_002A07B0 0x2a07b0
static void func_002A07B0(f32 *out, int i)
{
    StWork *const w = &D_005C1860;
    int n;
    f32 t;
    f32 s;
    f32 v;

    if (D_005C1860.f170 == 1) {
        n = 3;
    } else {
        n = 2;
    }
    t = (f32)w->f5 / 15.0f;
    s = 1.0f - t;
    v = 1.0f - 2.0f * s;
    if (0.0f > v) {
        v += 4.0f;
    } else if (4.0f <= v) {
        v -= 4.0f;
    }
    if (n >= i) {
        if (v < 2.0f) {
            out[0] = st_fmax(v, ST_V3(i)->x);
        } else {
            out[0] = ST_V3(i)->x;
        }
    } else {
        if (v < 2.0f) {
            out[0] = v;
        } else {
            out[0] = st_fmax(v, ST_V3(i)->x);
        }
    }
    out[1] = s * ST_V3(i)->y;
    out[2] = ST_V3(i)->z;
}

/* the same for the other menu mode: entries slide from the centre entry n */
//@ func_002A0A40 0x2a0a40
static void func_002A0A40(f32 *out, int i)
{
    StWork *const w = &D_005C1860;
    int n;
    f32 t;
    f32 x0;

    if (D_005C1860.f170 == 1) {
        n = 3;
    } else {
        n = 2;
    }
    t = (f32)w->f5 / 15.0f;
    x0 = ST_V3(n)->x;
    if (i < n) {
        out[0] = x0 * (1.0f - t) + t * ST_V3(i)->x;
    } else if (n < i) {
        out[0] = x0 * (1.0f - t) + t * (ST_V3(i)->x - 4.0f);
    }
    out[1] = t * ST_V3(i)->y;
    out[2] = ST_V3(i)->z;
}


/* draws pack image 0x32 twice (at rect r centred on r[0] / r[1], and 12 lines above the bottom
   edge) with alpha; the two ALPHA register packets around it. The first sprite's bottom edge is
   ST_SY(h) + ST_SY(y) (the other order swaps the addu operands), the second's y + h */
//@ func_002A0C60 0x2a0c60
static void func_002A0C60(s16 *r, int alpha)
{
    u64 *p;
    u64 tex;
    int w;
    int h;
    u64 c;

    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, 1);
    tex = func_002A7740(0x32, 1);
    func_001B1AF0(D_005C1830.buf, 0x32, &w, &h);
    w--;
    h--;
    r[0] -= r[2] >> 1;
    r[1] -= r[3] >> 1;
    p = func_00105980(tex, 0);
    p[4] = c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(w << 4 | 8, h << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(ST_X(r[0]), ST_Y(ST_SY(r[1])), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(ST_X(r[2] + r[0]), ST_Y(ST_SY(h) + ST_SY(r[1])), 0xFFFE);
    func_00105A20(p, 1);
    p = func_00105980(tex, 0);
    p[4] = c;
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(w << 4 | 8, h << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(ST_X(r[0]), ST_Y(ST_SY(r[1] + r[3] - 0xC)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(ST_X(r[2] + r[0]), ST_Y(ST_SY(r[1] + r[3] - 0xC) + ST_SY(h)), 0xFFFE);
    func_00105A20(p, 1);
    p = func_001051D0();
    p[2] = (u64)0x80 << 32 | 0x44;
    p[3] = 0x43;
    func_00105310(p, 1);
}

extern int D_0039C3C8;      /* .sbss: the screen mode (tu_00100DE0.c); 1 = half height */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) StIVec;

/* a screen point as the GS XYZ word (tu_001B5390.c's t1b5_scr) */
static inline u64 st_scr(QVec *s, f32 yo)
{
    StIVec i;
    QVec b;

    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += yo;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
/* d = the XYZ word of the point v, y scaled by 7 / 6 (tu_001B5390.c's T1B5_PT) */
#define ST_PT(d)                                        \
    {                                                   \
        QVec q;                                         \
        u64 r;                                          \
        vu0CopyVector(&q, &v);                          \
        if (D_0039C3C8 == 1) {                          \
            q.y = 0.5f * (f32)(1.1666666f * q.y);       \
            r = st_scr(&q, 1936.0f);                    \
        } else {                                        \
            q.y = (f32)(1.1666666f * q.y);              \
            r = st_scr(&q, 1824.0f);                    \
        }                                               \
        d = r;                                          \
    }

/* draws pack image 0x3F centred on x, y at twice its size; over t 0..1 it fades in, then grows
   to double that size while it fades out */
//@ func_002A11B0 0x2a11b0
static void func_002A11B0(int x, int y, f32 t)
{
    u64 *p;
    u64 tex;
    int w;
    int h;
    QVec v;
    u64 c;
    int al;
    f32 s;
    f32 a;

    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, 2);
    tex = func_002A7740(0x3F, 2);
    func_001B1AF0(D_005C1830.buf, 0x3F, &w, &h);
    w--;
    h--;
    p = func_00105C70(tex, 0);
    s = 2.0f * t;
    a = s;
    if (1.0f < s) {
        a = 2.0f - s;
    }
    /* al before the UV words, c after them: any other place moves the registers or the order */
    al = (int)(128.0f * a);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[8] = SCE_GS_SET_UV(w << 4 | 8, 8);
    p[11] = SCE_GS_SET_UV(8, h << 4 | 8);
    p[14] = SCE_GS_SET_UV(w << 4 | 8, h << 4 | 8);
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    p[4] = c;
    p[7] = c;
    p[10] = c;
    p[13] = c;
    if (1.0f > s) {
        s = 1.0f;
    }
    w *= 2.0f;
    h *= 2.0f;
    v.x = (f32)x - 0.5f * ((f32)w * s);
    v.y = (f32)y - 0.5f * ((f32)h * s);
    v.z = 0.0f;
    v.w = 0.0f;
    ST_PT(p[6])
    v.x += (f32)w * s;
    ST_PT(p[9])
    v.x -= (f32)w * s;
    v.y += (f32)h * s;
    ST_PT(p[12])
    v.x += (f32)w * s;
    ST_PT(p[15])
    func_00105D10(p, 2);
    p = func_001051D0();
    p[2] = (u64)0x80 << 32 | 0x44;
    p[3] = 0x43;
    func_00105310(p, 2);
}

/* a curve point as a vector; the four control points from point k on into the matrix M (ST_SEG
   with the matrix named) */
#define ST_CPT(V, k)                                                                    \
    V.x = D_0038D390[k].x;                                                              \
    V.y = D_0038D390[k].y;                                                              \
    V.z = 0.0f;                                                                         \
    V.w = 0.0f;
#define ST_CSEG(M, k)                                                                   \
    ST_CPT(M.r[0], k)                                                                   \
    ST_CPT(M.r[1], k + 1)                                                               \
    ST_CPT(M.r[2], k + 2)                                                               \
    ST_CPT(M.r[3], k + 3)
/* the point of the menu's curve at T (0..4, wrapped round) into r[0], r[1]. N = the number of the
   function's locals q, out, m, mc: the stack has the five copies mc below all the others, so they
   are not locals of the block; as an inline, vu0CopyMatrix / vu0ApplyMatrix stay calls */
#define ST_CURVE(N, T)                                                                  \
    {                                                                                   \
        int x;                                                                          \
        int y;                                                                          \
        f32 t = T;                                                                      \
        f32 u;                                                                          \
                                                                                        \
        if (0.0f > t) {                                                                 \
            t += 4.0f;                                                                  \
        }                                                                               \
        if (4.0f <= t) {                                                                \
            t -= 4.0f;                                                                  \
        }                                                                               \
        if (1.0f >= t) {                                                                \
            ST_CSEG(m##N, 0)                                                            \
        } else if (2.0f >= t) {                                                         \
            t -= 1.0f;                                                                  \
            ST_CSEG(m##N, 3)                                                            \
        } else if (3.0f >= t) {                                                         \
            t -= 2.0f;                                                                  \
            ST_CSEG(m##N, 6)                                                            \
        } else if (4.0f >= t) {                                                         \
            t -= 3.0f;                                                                  \
            ST_CSEG(m##N, 9)                                                            \
        }                                                                               \
        u = 1.0f - t;                                                                   \
        q##N.x = u * u * u;                                                             \
        q##N.y = 3.0f * t * u * u;                                                      \
        q##N.z = 3.0f * t * t * u;                                                      \
        q##N.w = t * t * t;                                                             \
        vu0CopyMatrix(&mc##N, &m##N);                                                   \
        vu0ApplyMatrix(&out##N, &mc##N, &q##N);                                         \
        st_out(&x, &y, &out##N);                                                        \
        r[0] = x;                                                                       \
        r[1] = y;                                                                       \
    }
/* the wrapper of the pack image pair (i, j), defined below */
static void func_002A7670(int i, int j, s16 *pt, int a, int c, int b, f32 sx, f32 sy);

/* Draws the title menu: the 6 or 7 entries on their curve (f6 1 / 2: the menu scrolls by one
   entry, 3 / 4: the entries spread out from the centre or gather there; f5 counts 15 frames
   down), the chosen entry's glow and the name plate below it */
//@ func_002A1970 0x2a1970
static void func_002A1970(void)
{
    u8 a;        /* the name plate's alpha */
    u8 c[4];
    s16 r[4];    /* the image's rect: x, y, w, h (-1: its own size) */
    f32 p[3];    /* the entry's place on the curve, its alpha, its scale */
    QVec q1, out1;
    StMat m1;
    QVec q2, out2;
    StMat m2;
    QVec q3, out3;
    StMat m3;
    QVec q4, out4;
    StMat m4;
    QVec q5, out5;
    StMat m5;
    StMat mc1, mc2, mc3, mc4, mc5;
    StWork *const w = &D_005C1860;
    int n;
    int cnt;
    int i;
    int j;
    int k;
    f32 s;
    f32 v;

    n = st_is1() ? 3 : 2;
    r[0] = 0;
    r[1] = 0;
    r[2] = -1;
    r[3] = -1;
    cnt = st_is1() ? 7 : 6;
    j = (w->f7 + cnt - n) % cnt;
    for (i = 0; cnt > i; i++) {
        k = j >= 5 ? j + 1 : j;
        if (w->f6 == 3) {
            func_002A07B0(p, i);
        } else if (w->f6 == 4) {
            func_002A0A40(p, i);
        } else {
            func_002A0180(p, i);
        }
        ST_CURVE(1, p[0])
        func_002A7670(k + 3, 0xB, r, (int)p[1], 1, 1, p[2], p[2]);
        if (j == w->f7) {
            if (w->f6 == 3) {
                ST_CURVE(2, p[0])
                func_002A7610(k + 3, r, (int)(128.0f - p[1]), 1.0f - p[2], 1.0f - p[2], 1, 2);
            } else if (w->f6 == 4) {
                s = 1.0f - (f32)w->f5 / 15.0f;
                ST_CURVE(3, ST_V3(i)->x)
                v = 128.0f + 128.0f * s;
                c[0] = v;
                c[1] = v;
                c[2] = v;
                c[3] = 0x80;
                func_002A76E0(k + 3, r, c, 1.0f, 1.0f, 1, 2);
            } else {
                ST_CURVE(4, ST_V3(i)->x)
                func_002A7610(k + 3, r, (int)(128.0f - p[1]), 1.0f - p[2], 1.0f - p[2], 1, 2);
            }
        }
        j = (j + 1) % cnt;
    }
    if (w->f6 == 3) {
        s = 1.0f - (f32)w->f5 / 15.0f;
        s = s * s;
    } else {
        s = 1.0f - (f32)w->f5 / 15.0f;
    }
    ST_CURVE(5, (st_is1() ? &D_0038D3D0[n] : &D_0038D430[n])->x)
    func_002A11B0(r[0], r[1], s);
    r[2] = 384.0f * s;
    r[3] = 58.0f * s * s;
    func_002A0C60(r, (int)(128.0f * s));
    a = 0x80;
    {
        /* the pack images of the entries' name plates */
        u8 tab[7] = {0x37, 0x35, 0x36, 0x3A, 0x33, 0x39, 0x34};

        func_001B4EF0(&w->lerp[6], r, &a, 0, 1.0f);
        func_002A7550(0x3B, r, 0x80, 1, 1);
        if (w->f6 == 1) {
            func_002A7550(tab[(w->f7 + 1) % cnt], r, 0x80 - a, 1, 1);
        } else if (w->f6 == 2) {
            func_002A7550(tab[(w->f7 + cnt - 1) % cnt], r, 0x80 - a, 1, 1);
        }
        func_002A7550(tab[w->f7], r, a, 1, 1);
    }
}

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

/* resets every interpolator to its rest rect at once (func_002A6680 phase 0, func_002A6910).
   `static`: func_002A6680 keeps v0 live across it. Natural record order with 5 and 6 last
   (the last-store order and the first-store order both gave MATCH* = two records swapped) */
//@ func_002A3A10 0x2a3a10
static void func_002A3A10(void)
{
    st_lerp_put(OL, D_0038D480[0], D_0038D480[1], D_0038D480[2], D_0038D480[3], 0x50);
    ST_PUT(WL(0), D_0038D4A0, 0x80)
    ST_PUT(WL(1), D_0038D4B0, 0x80)
    ST_PUT(WL(2), D_0038D4B8, 0x80)
    ST_PUT(WL(3), D_0038D4C0, 0x80)
    ST_PUT(WL(4), D_0038D4D0, 0x80)
    ST_PUT(WL(7), D_0038D510, 0x80)
    ST_PUT(WL(8), D_0038D588, 0)
    ST_PUT(WL(9), D_0038D520, 0)
    ST_PUT(WL(10), D_0038D548, 0)
    ST_PUT(WL(11), D_0038D5D0, 0)
    ST_PUT(WL(12), D_0038D5B8, 0)
    ST_PUT(WL(13), D_0038D5F0, 0)
    ST_PUT(WL(14), D_0038D608, 0)
    ST_PUT(WL(15), D_0038D620, 0)
    ST_PUT(WL(16), D_0038D638, 0)
    ST_PUT(WL(17), D_0038D668, 0)
    ST_PUT(WL(5), D_0038D4E0, 0)
    ST_PUT(WL(6), D_0038D500, 0)
}

/* phase set-ups (func_002A6680): one interpolator command per record, in the original's
   first-store order (the stores themselves are scheduled into one block) */
//@ func_002A44A0 0x2a44a0
static void func_002A44A0(void)
{
    D_005C1830.f24[1] = 1;
    ST_FROM(OL, D_0038D488, 0x50, D_0038D490, 0x80, 0x1E)
    ST_FROM(WL(7), D_0038D510, 0x80, D_0038D518, 0x80, 0x1E)
    ST_TO(WL(0), D_0038D4A8, 0, 0x1E)
    ST_TO(WL(1), D_0038D4B0, 0, 6)
    ST_TO(WL(2), D_0038D4B8, 0, 6)
}

//@ func_002A46E0 0x2a46e0
static void func_002A46E0(void)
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
static void func_002A4A50(void)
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
static void func_002A4C70(void)
{
    ST_TO(WL(9), D_0038D528, 0x80, 0x1E)
    ST_TO(WL(10), D_0038D550, 0x80, 0x1E)
    ST_TO(WL(11), D_0038D5E0, 0x80, 0xF)
    ST_TO(WL(5), D_0038D4E8, 0x80, 0xF)
    ST_TO(WL(6), D_0038D508, 0x80, 0xF)
    ST_TO(WL(7), D_0038D518, 0x80, 0x1E)
}

//@ func_002A4E50 0x2a4e50
static void func_002A4E50(u8 p)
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
static void func_002A5110(void)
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
static void func_002A53F0(u8 p)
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
static void func_002A5630(u8 p)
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
static void func_002A5830(u8 p)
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
static void func_002A5A10(void)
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
static void func_002A5D50(u8 p)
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
static void func_002A6020(void)
{
    D_005C1860.f171 = 0;
    D_005C1860.lerp[5].a1 = 0;
    D_005C1860.lerp[5].len = 0xF;
    {
        const s16 *const t = D_0038D518;

        st_lerp_to(&D_005C1860.lerp[7], t[0], t[1], t[2], t[3], 0x80, 0x1E);
    }
}

/* n <= -1 (f5 is a u8: never): put interpolator k at D_0038D478 with alpha 0 at once, else
   fade it to alpha 0 in n frames; f5 is re-read after the stores of each record */
#define ST_GO0(k)                                                                       \
    if (n <= -1) {                                                                      \
        const s16 *const t = D_0038D478;                                                \
                                                                                        \
        st_lerp_put(&w->lerp[k], t[0], t[1], t[2], t[3], 0);                            \
    } else {                                                                            \
        w->lerp[k].len = n;                                                             \
        w->lerp[k].a1 = 0;                                                              \
    }

//@ func_002A6090 0x2a6090
static void func_002A6090(void)
{
    StWork *const w = &D_005C1860;
    int n;

    n = D_005C1860.f5;
    ST_GO0(8)
    n = w->f5;
    ST_GO0(9)
    n = w->f5;
    ST_GO0(10)
    n = w->f5;
    ST_GO0(12)
    n = w->f5;
    ST_GO0(11)
    n = w->f5;
    ST_GO0(13)
    n = w->f5;
    ST_GO0(14)
    n = w->f5;
    ST_GO0(15)
    n = w->f5;
    ST_GO0(16)
    n = w->f5;
    ST_GO0(17)
    n = w->f5;
    ST_GO0(6)
}

//@ func_002A64F0 0x2a64f0
static void func_002A64F0(void)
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

/* the phase switch: sets the phase byte and starts that phase's set-up (jump table 0x38D760;
   0x12 = nothing). The switch re-reads the byte just stored (a volatile read; plain C forwards
   the stored value). Phase 0's D_005F4200 test takes v1 because every callee on its paths that
   reach the exit (func_0029DB30, func_002A3A10) is a static function above that never writes
   v0; the set-ups are static for the same reason */
//@ func_002A6680 0x2a6680
void func_002A6680(u8 k)
{
    StWork *const w = &D_005C1860;
    u8 p = D_005C1860.phase;

    D_005C1860.phase = k;
    switch (*(volatile u8 *)&D_005C1860.phase) {
    case 0:
        if (D_005F4200[0] != 0) {
            w->f7 = 6;
            func_0029DD30();
        } else {
            w->f7 = 0;
            func_0029DB30();
        }
        func_002A3A10();
        return;
    case 1:
        w->f5 = 0xF;
        func_002A44A0();
        break;
    case 2:
        w->f5 = 0xF;
        ST_TO(WP(3), D_0038D4C8, 0x80, 0xF)
        ST_TO(WP(4), D_0038D4D8, 0x80, 0xF)
        break;
    case 3:
        w->f5 = 0xF;
        func_002A46E0();
        break;
    case 4:
        func_002A4A50();
        func_002A6680(w->f7 + 6);
        w->f6 = 3;
        w->f5 = 0xF;
        break;
    case 5:
        w->f6 = 3;
        w->f5 = 0xF;
        func_002A4C70();
        break;
    case 6:
        func_002A4E50(p);
        break;
    case 7:
        func_002A5110();
        break;
    case 8:
        func_002A53F0(p);
        break;
    case 9:
        func_002A5630(p);
        break;
    case 10:
        func_002A5830(p);
        break;
    case 11:
        func_002A5A10();
        break;
    case 12:
        func_002A5D50(p);
        break;
    case 13:
        w->f5 = 0xF;
        w->f6 = 4;
        func_002A6020();
        break;
    case 14:
        w->f5 = 0xF;
        func_002A6090();
        break;
    case 15:
        w->f5 = 0x3C;
        break;
    case 16:
        w->f5 = 0x1E;
        if (w->f7 < 3U) {
            func_001BF590(2, 6, 4);
        } else {
            func_001BF590(0, 6, 8);
        }
        break;
    case 17:
        w->f5 = 0xF;
        func_002A64F0();
        break;
    case 18:
        break;
    }
}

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

/* the title object's animated texture (D_005C1830.f4; the same layout as im_manager.c ImAnim /
   PartsSugo6.c PsAnim - still three local copies) and its callees (tu_00104F90 / the 0x143F80
   unit, asm; declared as im_manager.c and PartsSugo6.c do) */
typedef struct {
    u8 pad00[8];
    u16 f08;            /* 0x08 width */
    u16 f0A;            /* 0x0A height */
    u32 f0C;            /* 0x0C number of frames */
} StAnimHdr;
typedef struct {
    u8 pad00[8];
    StAnimHdr *f08;     /* 0x08 */
} StAnim;
/* func_00143F80: tu_00143B80.h (batch 251) */
u64 func_00107080(void *tex, int a, int b, int c, int w, int h);

/* draws the title: a random step of the animated texture (f24[2] == 0 stops it), then the
   frame at the title interpolator's rect / alpha (XYZ stored first, as PartsSugo6 PS_SPR_X) */
//@ func_002A6F90 0x2a6f90
void func_002A6F90(void)
{
    StObj *const o = &D_005C1830;
    StAnimHdr *t = ((StAnim *)D_005C1830.f4)->f08;
    u8 a;
    s16 r[4];
    u64 *p;

    if (D_005C1830.f24[2] == 0 && !(func_00102090() & 1)) {
        o->f24[3] = (o->f24[3] + 1) % t->f0C;
    }
    func_00143F80(o->f4, o->f24[3]);
    func_001B4EF0(&o->lerp, r, &a, 1, 1.0f);
    p = func_00105980(func_00107080((void *)0x1D00, 0, 0, 0, t->f08, 0xA0), 0);
    p[6] = SCE_GS_SET_XYZ(ST_X(r[0]), ST_Y(ST_SY(r[1])), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(ST_X(r[2] + r[0]), ST_Y(ST_SY(r[3]) + ST_SY(r[1])), 0xFFFE);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(t->f08 << 4 | 8, 0x988);
    func_00105AE0(p);
}

/* draws pack image 0x41 as a full-width strip at line y (0x66 lines high) with alpha, its
   u range starting at a random point (whole texel + fifteenths). The pack and its entry table
   in a local struct (stored, never read back: SceneStageSel's SsPk), the UV words through a
   NULL-testing inline (the original's `addiu v0, s3, 0x28; beqz v0`) */
typedef struct { CpBuf *b; CpEnt *e; } StPk;
static inline void st_uvp(u64 *d, int *v) { if (d != NULL) { *d = SCE_GS_SET_UV(v[0], v[1]); } }

//@ func_002A7270 0x2a7270
static void func_002A7270(int y, int alpha, int a)
{
    StPk pk;
    void *img;
    TexInfo *t;
    u64 *p;
    int w;
    int h;
    f32 x;
    f32 pos[4] __attribute__((aligned(16)));
    int iv[4] __attribute__((aligned(16)));
    int sy;

    pk.b = D_005C1830.buf;
    pk.e = pk.b->e;
    img = (u8 *)pk.b + pk.b->size * pk.e[0x41].idx;
    t = func_001072C0(img);
    p = func_00105980(func_00104F90(img, 0x1D00, 0x3FFC, a), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    w = t->w - 1;
    h = t->h - 1;
    x = func_00102090() / 15 % w;
    x += (f32)((u32)func_00102090() % 15) / 15.0f;
    pos[0] = x;
    pos[1] = 0.0f;
    pos[2] = x + w;
    pos[3] = h;
    vu0FTOI4Vector(iv, pos);
    st_uvp(&p[5], &iv[0]);
    st_uvp(&p[7], &iv[2]);
    sy = ST_SY(y);
    p[6] = SCE_GS_SET_XYZ(ST_X(0), ST_Y(sy), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(ST_X(0x200), ST_Y(sy + 0x66), 0xFFFE);
    func_00105A20(p, a);
}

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
static void func_002A7610(int i, s16 *pt, int a, f32 sx, f32 sy, int c, int b)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1460(D_005C1830.buf, i, pos, a, b, c, sx, sy);
}

//@ func_002A7670 0x2a7670
static void func_002A7670(int i, int j, s16 *pt, int a, int c, int b, f32 sx, f32 sy)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B1970(D_005C1830.buf, i, j, pos, a, b, c, sx, sy);
}

//@ func_002A76E0 0x2a76e0
void func_002A76E0(int i, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b)
{
    f32 pos[4];

    pos[0] = pt[0];
    pos[1] = pt[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_001B15B0(D_005C1830.buf, i, pos, col, b, c, sx, sy);
}

//@ func_002A7740 0x2a7740
static u64 func_002A7740(int i, int a)
{
    CpBuf *b = D_005C1830.buf;

    return func_00104F90(CP_IMG(b, i), 0x1D00, 0x3FFC, a);
}

/* a window frame of 3 x 3 sprites (corners 0x10 x 8, edges, centre) from pack image id, as
   PartsSugo6.c's PS_FRAME: one GS packet per sprite (func_00105980 / func_00105A20); x / w in
   screen pixels, y / h scaled by ST_SY. The pair differs only in the image (0x4B / 0x4C) */
#define ST_SPRITE(u0, v0, u1, v1, xa, ya, xb, yb)                         \
    p = func_00105980(tex, 0);                                            \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);         \
    p[5] = SCE_GS_SET_UV(u0, v0);                                         \
    p[7] = SCE_GS_SET_UV(u1, v1);                                         \
    p[6] = SCE_GS_SET_XYZ(ST_X(xa), ST_Y(ya), 0xFFFE - z);                \
    p[8] = SCE_GS_SET_XYZ(ST_X(xb), ST_Y(yb), 0xFFFE - z);                \
    func_00105A20(p, a);
#define ST_FRAME(name, id)                                                                  \
    void name(int x, int y, int z, int w, int h, u8 alpha, int a)                          \
    {                                                                                      \
        u64 tex = func_002A7740(id, a);                                                    \
        int sy = ST_SY(y);                                                                 \
        int cw;                                                                            \
        int x2;                                                                            \
        int x3;                                                                            \
        u64 *p;                                                                            \
        h = ST_SY(h);                                                                      \
        cw = w - 0x20;                                                                     \
        x2 = cw + (x + 0x10);                                                              \
        x3 = x + 0x20 + cw;                                                                \
        ST_SPRITE(8, 8, 0x108, 0x88, x, sy, x + 0x10, sy + 8)                              \
        ST_SPRITE(0x108, 8, 0x188, 0x88, x + 0x10, sy, x2, sy + 8)                         \
        ST_SPRITE(0x188, 8, 0x288, 0x88, x2, sy, x3, sy + 8)                               \
        ST_SPRITE(8, 0x88, 0x108, 0x108, x, sy + 8, x + 0x10, h - 0x10 + (sy + 8))         \
        ST_SPRITE(0x108, 0x88, 0x188, 0x108, x + 0x10, sy + 8, x2, h - 0x10 + (sy + 8))    \
        ST_SPRITE(0x188, 0x88, 0x288, 0x108, x2, sy + 8, x3, h - 0x10 + (sy + 8))          \
        ST_SPRITE(8, 0x108, 0x108, 0x188, x, sy + h - 8, x + 0x10, sy + h)                 \
        ST_SPRITE(0x108, 0x108, 0x188, 0x188, x + 0x10, sy + h - 8, x2, sy + h)            \
        ST_SPRITE(0x188, 0x108, 0x288, 0x188, x2, sy + h - 8, x3, sy + h)                  \
    }

//@ func_002A7790 0x2a7790
ST_FRAME(func_002A7790, 0x4B)

//@ func_002A7F90 0x2a7f90
ST_FRAME(func_002A7F90, 0x4C)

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

/* Unpacks an LZ stream with a window of 1024 bytes */
//@ func_002A8F10 0x2a8f10
#define ST_UNLZ(name, B) \
static void name(StLz *h, u8 *dst) \
{ \
    u64 m; \
    u64 *f; \
    int n; \
    u16 *code; \
    int w; \
    int pos; \
    int len; \
    u8 *p; \
    u8 *start; \
    u8 *lit; \
\
    code = (u16 *)((u8 *)h + (h->code & ~3)); \
    lit = (u8 *)h + (h->lit & ~3); \
    f = (u64 *)h + 1; \
    m = 0; \
    n = 0; \
    start = dst; \
    for (;;) { \
        m >>= 1; \
        if (m == 0) { \
            m = 0x8000000000000000; \
            f++; \
        } \
        if (*f & m) { \
            *dst++ = *lit++; \
            n++; \
        } else { \
            w = *code; \
            pos = w & ((1 << (B)) - 1); \
            if (pos == 0) { \
                return; \
            } \
            p = start + ((n & -(1 << (B))) + pos - 1); \
            if ((n & ((1 << (B)) - 1)) < pos) { \
                p -= 1 << (B); \
            } \
            len = (w >> (B)) + 3; \
            code++; \
            n += len; \
            for (; len != 0; len--) { \
                *dst++ = *p++; \
            } \
        } \
    } \
}

ST_UNLZ(func_002A8F10, 10)

/* Unpacks an LZ stream with a window of 2048 bytes */
//@ func_002A9000 0x2a9000
ST_UNLZ(func_002A9000, 11)

/* Unpacks an LZ stream with a window of 4096 bytes */
//@ func_002A90F0 0x2a90f0
ST_UNLZ(func_002A90F0, 12)

/* Unpacks an LZ stream with a window of 8192 bytes */
//@ func_002A91E0 0x2a91e0
ST_UNLZ(func_002A91E0, 13)

//@ func_002A92D0 0x2a92d0
static void func_002A92D0(StLz *h, u8 *dst)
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

/* Unpacks an LZ file into a new buffer and returns the buffer */
//@ func_002A9360 0x2a9360
void *func_002A9360(StLz *h)
{
    u8 *d = func_00102D80(0x10, h->size);

    func_002A92D0(h, d);
    return d;
}
