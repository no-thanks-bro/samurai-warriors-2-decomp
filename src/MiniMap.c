/* MiniMap.c -- 0x218550-0x21DBE0 (25 functions, 0x5690 bytes). Written as a staging file in batch 86, promoted in batch 87.
   The file map's row 0x218C10-0x21DAA0 (21 functions) is too narrow: func_00218550 before it and
   func_0021DAA0 / func_0021DB60 / func_0021DBB0 after it work on the same map objects
   (docs/notes/batch86.md "Unit boundary").
   The battle mini-map: two map objects (one per player, D_0058DBA0[2], 0x290 each; the second
   one is drawn when D_004E2F70 & 2) with two GS packet buffers each (double-buffered by the
   scratchpad word SPR 0x150; func_0021DB60 sends the current one). A packet holds the map
   picture (a textured sprite), up to 48 icons of the map's 12-byte object list (f274 / n27E),
   five circle fans, the unit markers (three quads per entry of pt[12] / ent[8]), a list of
   dynamic quads and the scissor set-up.
   All 25 functions are C (func_002191D0 batch 257 from study 296; func_0021A820 / func_0021ABF0
   batch 257 Part B: the distance test as the inline mn_far; func_0021CC70 from study 302;
   func_00218550 batch 311 Part H from study 322).
   `static` (batch 97): func_00219CD0 / 0x219F60 / 0x21A460 / 0x21B000 / 0x21B120 - their only
   caller is func_0021CC70 (func_00219AA0 calls 0x21A460 too); none writes v0, so func_0021CC70
   keeps v0 free after its first func_00191070 call (guide §6 "Static callee keeps registers").
   func_0021A820 / func_0021ABF0 static too (batch 257; func_0021CC70's last loops, 95.7% -> 96.8%).
   Notes: docs/notes/batch86.md. */

#include "common.h"
/* types.h declares D_004C7844 / D_004E2FA8 SIZED (batch 87): this unit needs both sized
   (func_0021C720, func_00219CD0; an incomplete array is hoisted / not ordered against stores) */
#include "types.h"
#include "macros.h"
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "linkdata.h"       /* func_001026A0, func_00102D80, func_00102E90 */
#include "vu0.h"
#include "MiniMap.h"

/* ---- GS packet pieces of the map buffer ---- */

/* textured sprite: texture header (func_00105910) + RGBAQ / UV / XYZ2 / UV / XYZ2 */
typedef struct {
    u64 hdr[4];         /* 0x00 func_00105910 / func_00105B60 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} MnQuad;               /* 0x50 */

/* textured 4-vertex strip: texture header (func_00105B60) + RGBAQ + four ST / XYZ2 pairs
   (func_0021B470) */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 v[4][2];        /* 0x28 ST, XYZ2 */
    u64 pad68;
} MnStrip;              /* 0x70 */

/* the EOP bit of a GIF tag (byte 1, bit 7) as a 1-bit field: `= 0` gives the original's
   unfolded `andi rX, zero, 1; sll rX, 7` (func_0021B470) */
typedef struct {
    u8 b0;
    u8 nloop : 7;
    u8 eop : 1;
} MnTagB;
#define MN_EOP(t) (((MnTagB *)(t))->eop)

/* GIF tag (func_00105190) + one A+D pair + a sprite */
typedef struct {
    u64 tag[2];         /* 0x00 */
    u64 f10;            /* 0x10 */
    u64 f18;            /* 0x18 register (9) */
    MnQuad q;           /* 0x20 */
} MnSpr;                /* 0x70 */

/* triangle fan (func_00105E50): a centre and a rim of nine points (func_00218F10) */
typedef struct {
    u64 tag[3];         /* 0x00 */
    u64 c0;             /* 0x18 RGBAQ */
    u64 xyz0;           /* 0x20 centre */
    u64 c1;             /* 0x28 RGBAQ */
    u64 v[9];           /* 0x30 rim */
    u64 pad78;
} MnFan;                /* 0x80 */

/* one packet buffer (0xB550, allocated by func_0021C720) */
typedef struct {
    u64 tag0[2];        /* 0x0000 func_00105190 */
    u64 f10;            /* 0x0010 0x32001 */
    u64 f18;            /* 0x0018 0x48 */
    u64 f20[3];         /* 0x0020 func_001054E0 */
    u64 f38;            /* 0x0038 */
    u64 f40;            /* 0x0040 XYZ */
    u64 f48;            /* 0x0048 XYZ */
    MnFan fan[5];       /* 0x0050 */
    u64 tag1[2];        /* 0x02D0 */
    u64 f2E0;           /* 0x02E0 scissor */
    u64 f2E8;           /* 0x02E8 0x41 */
    u64 tag2[2];        /* 0x02F0 */
    u64 f300;           /* 0x0300 */
    u64 f308;           /* 0x0308 */
    MnSpr spr[48];      /* 0x0310 icons */
    MnSpr map;          /* 0x1810 the map picture */
    u64 tag3[2];        /* 0x1880 */
    u64 f1890;          /* 0x1890 */
    u64 f1898;          /* 0x1898 */
    u64 tag5[2];        /* 0x18A0 func_001051B0 (func_0021B470) */
    u64 ad5[3][2];      /* 0x18B0 A+D pairs */
    u64 f18E0;          /* 0x18E0 scissor */
    u64 f18E8;          /* 0x18E8 0x41 */
    MnQuad f18F0[32];   /* 0x18F0 */
    MnQuad dyn[0x184];  /* 0x22F0 quads in use from f268 to f26C[b] (func_0021DAA0 clears the rest) */
    MnQuad f9C30[6];    /* 0x9C30 */
    MnQuad f9E10;       /* 0x9E10 */
    MnQuad f9E60;       /* 0x9E60 */
    MnQuad ent[8][3];   /* 0x9EB0 markers of ent[8] (sc_ctrl.c ScMapBuf.r at 0x9EE0 = .xyz0) */
    MnQuad fA630[8];    /* 0xA630 */
    MnQuad pt[12][3];   /* 0xA8B0 markers of pt[12] */
    MnStrip fB3F0;      /* 0xB3F0 func_00105B60 primitive (func_0021B470) */
    u64 tag4[2];        /* 0xB460 func_001051B0 */
    u64 fB470[4][2];    /* 0xB470 A+D pairs */
    MnQuad q[2];        /* 0xB4B0 */
} MnBuf;                /* 0xB550 */
typedef char MnBufSize[sizeof(MnBuf) == 0xB550 ? 1 : -1];

/* a marker slot (pt[12] / ent[8]; sc_ctrl.c ScMapEnt) */
typedef struct {
    int n;              /* 0x00 life */
    int t[3];           /* 0x04 timers of the three quads */
    f32 x;              /* 0x10 */
    f32 y;              /* 0x14 */
    int kind;           /* 0x18 */
} MnEnt;                /* 0x1C */

/* entry of the map's object list (f274) = types.h StageHdrEnt (its pad0[8]: the icon's map
   rectangle and its texture rectangle; Field.c reads the same tables D_0036FF30 / D_00370030) */
typedef struct {
    u8 x0;              /* 0x0 */
    u8 y1;              /* 0x1 */
    u8 x1;              /* 0x2 */
    u8 y0;              /* 0x3 */
    u8 u0;              /* 0x4 texture */
    u8 v1;              /* 0x5 */
    u8 u1;              /* 0x6 */
    u8 v0;              /* 0x7 */
    u8 pad8[4];         /* 0x8 StageHdrEnt f8 / f9 / fA / fB */
} MnObj;                /* 0x0C */

/* the flag byte 0x283 (reached through its own pointer: the functions keep m + 0x283 in a
   register; ScenePreBattle.c / StatePreBattle.c test b2) */
typedef struct {
    u8 b0 : 1;          /* on (func_00219AA0) */
    u8 b1 : 1;          /* locked */
    u8 b2 : 1;          /* no camera focus (StatePreBattle.c) */
    u8 b3 : 1;          /* scrolling map (func_0021A460) */
    u8 b4 : 1;
    u8 b5 : 1;          /* packets set up */
    u8 b6 : 1;          /* game mode 2 */
    u8 b7 : 1;          /* game mode 3 */
} MnFlags;

/* the map object (D_0058DBA0[2]; types.h declares the block as u8 [], so it is reached
   through the cast view MN) */
typedef struct {
    u64 tex;            /* 0x000 texture handle of the map picture */
    MnBuf *buf[2];      /* 0x008 */
    MnEnt pt[12];       /* 0x010 */
    MnEnt ent[8];       /* 0x160 */
    f32 f240;           /* 0x240 zoom */
    f32 f244;           /* 0x244 = f240 / 500 */
    f32 f248;           /* 0x248 map width */
    f32 f24C;           /* 0x24C map height */
    f32 f250;           /* 0x250 screen x */
    f32 f254;           /* 0x254 screen y */
    f32 f258;           /* 0x258 view centre */
    f32 f25C;           /* 0x25C */
    f32 f260;           /* 0x260 player position */
    f32 f264;           /* 0x264 */
    int f268;           /* 0x268 first free dyn quad */
    int f26C[2];        /* 0x26C dyn quads used, per buffer */
    MnObj *list;        /* 0x274 */
    u8 bits[6];         /* 0x278 one bit per list entry */
    u8 n27E;            /* 0x27E entries in list */
    u8 f27F;            /* 0x27F */
    u8 f280;            /* 0x280 */
    u8 f281;            /* 0x281 */
    u8 f282;            /* 0x282 */
    MnFlags fl;         /* 0x283 */
    u8 pad284[0x290 - 0x284];
} MnMap;                /* 0x290 */
typedef char MnMapSize[sizeof(MnMap) == 0x290 ? 1 : -1];
#define MN ((MnMap *)D_0058DBA0)

typedef struct { int x, y, z, w; } __attribute__((aligned(16))) MnIVec;

/* ---- other units ---- */
/* D_004E3070: types.h (batch 245) */
extern const u8 D_0037BD6C[];               /* .rodata colour r, g, b (func_0021B470; splat labels
                                               each byte, lui-addressed: arrays) */
extern const u8 D_0037BD6D[];
extern const u8 D_0037BD6E[];

/* ---- this unit ---- */
static void func_00218C10(int k, int b);   /* static (batch 89): only this unit calls it; its callers then keep v0 free */
static void func_00218F10(int k, QVec *c, f32 r);
void func_002191D0(int k, int on, int b);
static void func_0021A460(int k, int on);
static void func_0021B180(int k);
static void func_0021B220(int k);
static void func_0021B470(int k);
static void func_0021BF60(int k);
static void func_0021C3B0(int st);
static void func_0021C720(int k, int st);
static void func_0021CC70(int k, f32 dt);
static void func_0021DAA0(int k);

/* ---- helpers ---- */

/* the stage word index D_004E2FA8 (= GameState word 0x44F8) is SIZED in types.h (batch 87):
   func_00219CD0's loop reads it again after each store through the quad pointer (an incomplete
   array is hoisted out of the loop) */

/* stage word of D_004E2DDC, the != 2 arm first (Field.c stg_dd) */
static inline int mn_dd(void) {
    if (D_004E2DC0[0] != 2) {
        return D_004DEAB0.f432C[0];
    }
    return D_004DEAB0.f432C[D_004E2FA8[0] % 5];
}

/* the same stage word with the mode read as a GameState member (func_00219CD0's loop: reloaded
   in each iteration like the index) */
static inline int mn_ddm(void) {
    if (D_004DEAB0.f4310 != 2) {
        return D_004DEAB0.f432C[0];
    }
    return D_004DEAB0.f432C[D_004E2FA8[0] % 5];
}

/* screen position -> GS XYZ (12.4, y scaled by 7/6 and halved, depth 65534 - z) */
static inline u64 mn_scr(QVec *s) {
    MnIVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += 1936.0f;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
static inline u64 mn_xyz(QVec *p) {
    QVec v;
    vu0CopyVector(&v, p);
    v.y = 0.5f * (f32)(1.1666666f * v.y);
    return mn_scr(&v);
}

/* GS ST word from two float locals' bits (im_manager.c GS_ST; with `f32 s = 0.0f, t = 0.0f;`
   the two zeros stay in s-registers like the original's; moved up in batch 89) */
#define MN_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))

/* ---- functions ---- */

int func_00191070(u8 *c);                   /* tu_00190780.c: the f9 of the cell's record */
extern MnBuf *D_0058DBA8[];     /* = D_0058DBA0[0].buf */
extern f32 D_0058DDE4[];        /* = D_0058DBA0[0].f244 */
extern f32 D_0058DE00[];        /* = D_0058DBA0[0].f260 */
extern f32 D_0058DE04[];        /* = D_0058DBA0[0].f264 */
extern u8 D_0058DE30[];         /* = the second map, MN[1] (bytes, like D_0058DBA0) */
#define MN_GS ((GameState *)&D_004DEAB0)
#define MN_FL(d) ((MnFlags *)&(d))

/* the character has item kind 0x27 and its bit 7 is clear (the index is unsigned: func_00218550 then
   computes the character's address again for its own read) */
static inline int mn_has(u32 ch) {
    GameChara *g = &D_004DEAB0.chara[ch];
    u8 x = g->fC5[0x27];

    if (x == 0) {
        return 0;
    }
    return (x & 0x80) == 0;
}

/* a 4 x 4 marker quad at the world point (x, z) */
static inline void mn_quad(MnMap *m, MnQuad *q, f32 x, f32 z) {
    f32 sx = m->f250 + x * m->f244;
    f32 sy = m->f254 - z * m->f244;

    q->xyz0 = SCE_GS_SET_XYZ(((int)(sx - 2.0f) << 4) + 0x7000,
                             ((int)(1.1666666f * ((f32)sy - 2.0f)) << 3) + 0x7900, 0xFFFB);
    q->xyz1 = SCE_GS_SET_XYZ(((int)(2.0f + sx) << 4) + 0x7000,
                             ((int)(1.1666666f * (2.0f + (f32)sy)) << 3) + 0x7900, 0xFFFB);
}

/* puts the marker into map k's ring of 32 quads, unless the point is outside the map's circle */
static inline void mn_mark(int k, f32 *p) {
    MnMap *m;
    MnBuf *b;
    MnQuad *q;
    f32 x = p[0];
    f32 z = p[1];
    f32 dx, dz, r;

    if (k == 0) {
        m = MN;
        b = D_0058DBA8[SPR(int, 0x150)];
        if (MN_FL(D_0058DE23)->b0) {
            dx = x - D_0058DE00[0];
            dz = z - D_0058DE04[0];
            r = 50.0f / D_0058DDE4[0];
            if (r * r <= dx * dx + dz * dz) {
                return;
            }
        }
        q = &b->f18F0[m->f27F];
        mn_quad(m, q, x, z);
        m->f27F++;
        m->f27F &= 0x1F;
    } else {
        m = (MnMap *)D_0058DE30;
        b = m->buf[SPR(int, 0x150)];
        if (!(D_004E2F70[0] & 2)) {
            return;
        }
        if (MN_FL(D_0058E0B3)->b0) {
            dx = x - m->f260;
            dz = z - m->f264;
            r = 50.0f / m->f244;
            if (r * r <= dx * dx + dz * dz) {
                return;
            }
        }
        q = &b->f18F0[m->f27F];
        mn_quad(m, q, x, z);
        m->f27F++;
        m->f27F &= 0x1F;
    }
}

/* Adds a small marker for a point to the map of each player whose officer has item kind 0x27,
   when the point is near enough */
//@ func_00218550 0x218550
void func_00218550(void *a)
{
    u8 c[2];
    f32 pos[2];
    QVec v;
    int n;
    f32 r;
    MnMap *m;

    if (mn_has(D_004E2DF0[0])) {
        n = (u8)(MN_GS->chara[D_004E2DF0[0]].fC5[0x27] & ~0x80);
        m = MN;
        func_00191510(pos, a);
        c[0] = (int)pos[0] / 5000;
        c[1] = (int)pos[1] / 5000;
        if (MN[0].f282 == func_00191070(c)) {
            r = 1000.0f * (5.0f * (f32)n);
            r = r * r;
            v.x = m->f260 - pos[0];
            v.y = 0.0f;
            v.z = m->f264 - pos[1];
            v.w = 0.0f;
            if (!(r < vu0Distance2XZ(&v, (void *)0x700000C0))) {
                mn_mark(0, pos);
            }
        }
    }
    if (D_004E2F70[0] & 2) {
        if (mn_has(D_004E2E38[0])) {
            n = (u8)(MN_GS->chara[D_004E2E38[0]].fC5[0x27] & ~0x80);
            m = (MnMap *)D_0058DE30;
            func_00191510(pos, a);
            c[0] = (int)pos[0] / 5000;
            c[1] = (int)pos[1] / 5000;
            if (m->f282 == func_00191070(c)) {
                r = 1000.0f * (5.0f * (f32)n);
                r = r * r;
                v.x = m->f260 - pos[0];
                v.y = 0.0f;
                v.z = m->f264 - pos[1];
                v.w = 0.0f;
                if (!(r < vu0Distance2XZ(&v, (void *)0x700000C0))) {
                    mn_mark(1, pos);
                }
            }
        }
    }
}

//@ func_00218C10 0x218C10
static void func_00218C10(int k, int b) {
    MnMap *m = &MN[k];
    MnBuf *p = m->buf[b];
    QVec v;
    int i;
    v.z = 7.0f;
    v.w = 1.0f;
    for (i = 0; MN[k].n27E > i; i++) {   /* the count through the global: read again */
        int j = m->n27E - i - 1;
        int x0 = m->list[j].x0;
        int x1 = m->list[j].x1;
        if (x0 >= 0xBA) {
            x0 += 0x40;
            x1 += 0x40;
        }
        v.x = m->f250 + (f32)x0 * m->f240;
        v.y = 1.0f + (m->f254 - m->f240 * (f32)(m->list[j].y0 + 1));
        p->spr[i].q.xyz0 = mn_xyz(&v);
        v.x = m->f250 + (f32)(x1 + 1) * m->f240;
        v.y = 2.0f + (m->f254 - m->f240 * (f32)m->list[j].y1);
        p->spr[i].q.xyz1 = mn_xyz(&v);
    }
}

//@ func_00218F10 0x218F10
static void func_00218F10(int k, QVec *c, f32 r) {
    MnBuf *p = MN[k].buf[SPR(int, 0x150)];
    int i, j;
    for (i = 0; i < 5; i++) {
        MnFan *f = &p->fan[i];
        if (!(0.0f < r)) {
            f->xyz0 = 0;
                        f->v[0] = 0;
                        f->v[1] = 0;
                        f->v[2] = 0;
                        f->v[3] = 0;
                        f->v[4] = 0;
                        f->v[5] = 0;
                        f->v[6] = 0;
                        f->v[7] = 0;
                        f->v[8] = 0;
        } else {
            QVec v;
            vu0CopyVector(&v, c);
            f->xyz0 = mn_xyz(&v);
            for (j = 0; j < 9; j++) {
                f32 s, t;
                vu0Micro20(3.1415927f - 6.2831855f * (f32)(j + i * 8) / 40.0f, &s, &t);
                vu0CopyVector(&v, c);
                v.x = v.x + s * r;
                v.y = v.y + t * r;
                f->v[j] = mn_xyz(&v);
            }
        }
    }
}

//@ func_002191D0 0x2191d0
void func_002191D0(int k, int on, int b)
{
    MnMap *m = &MN[k];
    MnBuf *p;
    QVec v;
    f32 s;
    f32 t;
    if (on) {
        p = m->buf[b];
        v.x = 396.0f;
        v.y = 32.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (k == 1) {
            v.y += 192.0f;
        }
        p->f40 = mn_xyz(&v);
        v.x = 496.0f;
        v.y = 132.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (k == 1) {
            v.y += 192.0f;
        }
        p->f48 = mn_xyz(&v);
        v.x = 396.0f;
        v.y = 496.0f;
        v.z = 32.0f;
        v.w = 132.0f;
        if (k == 1) {
            v.z += 192.0f;
            v.w += 192.0f;
        }
        p->f2E0 = SCE_GS_SET_SCISSOR((int)v.x, (int)v.y - 1, (int)(1.1666666f * (1.0f + 0.5f * *(volatile f32 *)&v.z)),
                                     (int)(1.1666666f * (0.5f * v.w)));
        p->f2E8 = 0x41;
        return;
    }
    p = m->buf[b];
    v.x = m->f250;
    v.y = m->f254 - m->f24C * m->f240;
    v.z = 8.0f;
    v.w = 0.0f;
    p->f40 = mn_xyz(&v);
    v.x = m->f250 + m->f248 * m->f240;
    v.y = m->f254;
    v.z = 8.0f;
    v.w = 0.0f;
    p->f48 = mn_xyz(&v);
    if (m->fl.b3) {
        f32 dy = 0.0f;
        int y1a;
        int x0a;
        int y0;
        int y1b;
        u64 fa;
        u64 fb;
        u64 ga;
        u64 gb;
        int x0b;
        if (k == 1) {
            dy = 192.0f;
        }
        y1a = (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f));
        ga = (u64)y1a << 48;
        x0a = (int)(496.0f - 120.0f * m->f240);
        y0 = (int)(1.1666666f * (0.5f * (32.0f + dy)));
        fa = (u64)x0a | ((u64)495 << 16) | ((u64)y0 << 32);
        p->f2E0 = fa | ga;
        p->f2E8 = 0x41;
        y1b = (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f));
        gb = (u64)y1b << 48;
        x0b = (int)(496.0f - 120.0f * m->f240);
        fb = (u64)x0b | ((u64)495 << 16) | ((u64)y0 << 32);
        p->f18E0 = fb | gb;
        p->f18E8 = 0x41;
    } else {
        p->f2E0 = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        p->f2E8 = 0x41;
        p->f18E0 = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        p->f18E8 = 0x41;
    }
    s = 0.0f;
    t = (256.0f - m->f24C) / 256.0f;
    p->map.q.uv0 = MN_ST(s, t);
    t = 1.0f;
    s = m->f248 / 256.0f;
    p->map.q.uv1 = MN_ST(s, t);
    v.x = m->f250;
    v.y = m->f254 - m->f24C * m->f240;
    v.z = 7.0f;
    v.w = 0.0f;
    p->map.q.xyz0 = mn_xyz(&v);
    v.x = m->f250 + m->f248 * m->f240;
    v.y = m->f254;
    v.z = 7.0f;
    v.w = 0.0f;
    p->map.q.xyz1 = mn_xyz(&v);
    func_00218F10(k, &v, 0.0f);
    func_00218C10(k, b);
}

static inline int mn_on(MnFlags *f, int on) { if (f->b1) { return 0; } f->b0 = (on != 0); return 1; }
static inline int mn_on2(MnFlags *f, int on) { int r = 0; if (!f->b1) { f->b0 = (on != 0); r = 1; } return r; }
static inline int mn_on3(MnFlags *f, int on) { if (!f->b1) { f->b0 = (on != 0); return 1; } return 0; }

//@ func_00219AA0 0x219AA0
void func_00219AA0(int k, int on) {
    MnMap *m = &MN[k];
    MnFlags *f = &m->fl;
    int r;
    if (f->b1) {
        r = 0;
    } else {
        f->b0 = on ? 1 : 0;
        r = 1;
    }
    if (r) {
        if (on) {
            if (f->b7) {
                m->f240 = 10.0f;
            } else {
                m->f240 = 3.8f;
            }
        } else if (f->b6) {
            m->f240 = 2.4f;
        } else if (f->b7) {
            m->f240 = 10.0f;
        } else if (D_004E2F70[0] & 2) {
            m->f240 = 0.8f;
        } else {
            m->f240 = 1.0f;
        }
        m->f244 = m->f240 / 500.0f;
        if (f->b3) {
            func_0021A460(k, 0);
        } else {
            m->f250 = 496.0f - 0.5f * (m->f248 * m->f240) - 0.5f * (m->f248 * m->f240);
            m->f254 = 32.0f + 0.5f * (m->f24C * m->f240) + 0.5f * (m->f24C * m->f240);
            if (k == 1) {
                m->f254 += 192.0f;
            }
        }
        func_002191D0(k, on, SPR(int, 0x150));
        func_002191D0(k, on, SPR(int, 0x150) ^ 1);
        f->b5 = 1;
    }
}

//@ func_00219CD0 0x219CD0
static void func_00219CD0(int k, int b) {
    MnMap *m = &MN[k];
    MnBuf *p;
    int i;
    if (mn_dd() == 3) {
        if (m->f281 == 1) {
            MN[0].bits[2] |= 0x80;
            MN[1].bits[2] |= 0x80;
        } else {
            MN[0].bits[2] &= 0x7F;
            MN[1].bits[2] &= 0x7F;
        }
        if (m->f281 == 2) {
            MN[0].bits[3] |= 1;
            MN[1].bits[3] |= 1;
        } else {
            MN[0].bits[3] &= 0xFE;
            MN[1].bits[3] &= 0xFE;
        }
    }
    p = m->buf[b];
    for (i = 0; i < m->n27E; i++) {
        MnQuad *q = &p->spr[*(volatile u8 *)&m->n27E - i - 1].q;
        if (D_0058DBA0[0x278 + (i >> 3)] & (u8)(1 << (i % 8))) {
            if (mn_ddm() == 3 && (u32)(i - 0x17) < 2) {
                q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 2, 0x3F800000);
            } else {
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            }
        } else {
            q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
        }
    }
}

/* the map picture's UV / XYZ and the scissor of the current buffer, then the circle fans and the
   object icons (batch 89). fl.b4 arm: the original reads both s words before computing t - the
   first s read and the first m->f264 read are volatile (they pin the order), x is defined twice
   (its colouring); needs func_00218C10 / func_00218F10 static (this function never uses v0) */
//@ func_00219F60 0x219f60
static void func_00219F60(int k)
{
    MnMap *m = &MN[k];
    f32 h = 0.5f * (100.0f / m->f240);
    MnBuf *p = m->buf[SPR(int, 0x150)];
    MnQuad *q = &p->map.q;
    f32 s;
    f32 t;
    QVec c;
    QVec w;
    if (m->fl.b4) {
        f32 x = m->f260 - 32000.0f;
        u64 s0;
        u64 s1;
        x = x / 500.0f;
        s = (x - h) / 256.0f;
        s0 = *(volatile u32 *)&s;
        s = (x + h) / 256.0f;
        s1 = *(u32 *)&s;
        t = ((256.0f - *(volatile f32 *)&m->f264 / 500.0f) - h) / 256.0f;
        q->uv0 = s0 | ((u64)*(u32 *)&t << 32);
        t = ((256.0f - m->f264 / 500.0f) + h) / 256.0f;
        q->uv1 = s1 | ((u64)*(u32 *)&t << 32);
    } else {
        s = (m->f260 / 500.0f - h) / 256.0f;
        t = ((256.0f - m->f264 / 500.0f) - h) / 256.0f;
        q->uv0 = MN_ST(s, t);
        s = (m->f260 / 500.0f + h) / 256.0f;
        t = ((256.0f - m->f264 / 500.0f) + h) / 256.0f;
        q->uv1 = MN_ST(s, t);
    }
    c.x = 396.0f;
    c.y = 32.0f;
    c.z = 7.0f;
    c.w = 0.0f;
    if (k == 1) {
        c.y += 192.0f;
    }
    q->xyz0 = mn_xyz(&c);
    w.x = 496.0f;
    w.y = 132.0f;
    w.z = 7.0f;
    w.w = 0.0f;
    if (k == 1) {
        w.y += 192.0f;
    }
    q->xyz1 = mn_xyz(&w);
    p->f18E0 = SCE_GS_SET_SCISSOR((int)c.x, (int)w.x - 1, (int)(1.1666666f * (0.5f * c.y)),
                                  (int)(1.1666666f * (0.5f * w.y - 1.0f)));
    p->f18E8 = 0x41;
    c.x = 446.0f;
    c.y = 82.0f;
    c.z = 8.0f;
    c.w = 0.0f;
    if (k == 1) {
        c.y += 192.0f;
    }
    func_00218F10(k, &c, 50.0f);
    m->f250 = 446.0f - m->f260 * m->f244;
    m->f254 = 82.0f + m->f264 * m->f244;
    if (k == 1) {
        m->f254 += 192.0f;
    }
    func_00218C10(k, SPR(int, 0x150));
}

//@ func_0021A460 0x21A460
static void func_0021A460(int k, int on) {
    MnMap *m = &MN[k];
    QVec v, p;
    p.x = m->f260;
        p.y = m->f264;
        v.x = m->f258 - 500.0f * (40.0f * m->f240);
        v.y = m->f258 + 500.0f * (40.0f * m->f240);
    if (v.x > p.x) {
        m->f258 = p.x + 20000.0f * m->f240;
    } else if (v.y < p.x) {
        m->f258 = p.x - 20000.0f * m->f240;
    }
    m->f250 = 496.0f - 0.5f * (120.0f * m->f240) - m->f258 * m->f244;
    v.z = m->f25C - 500.0f * (20.0f * m->f240);
        v.w = m->f25C + 500.0f * (20.0f * m->f240);
    if (v.z > p.y) {
        m->f25C = m->f264 + 10000.0f * m->f240;
    } else if (v.w < p.y) {
        m->f25C = m->f264 - 10000.0f * m->f240;
    }
    m->f254 = 32.0f + 0.5f * (120.0f * m->f240) + m->f25C * m->f244;
    if (k == 1) {
        m->f254 += 192.0f;
    }
    if (on) {
        MnBuf *b = m->buf[SPR(int, 0x150)];
        v.x = m->f250;
        v.y = m->f254 - m->f24C * m->f240;
        v.z = 7.0f;
        v.w = 0.0f;
        b->map.q.xyz0 = mn_xyz(&v);
        v.x = m->f250 + m->f248 * m->f240;
        v.y = m->f254;
        v.z = 7.0f;
        v.w = 0.0f;
        b->map.q.xyz1 = mn_xyz(&v);
    }
}

/* is the point (x, y) 50 / f244 or farther from the player? The differences come before the
   radius: the inline's float parameters and both loads are live across the division, which gives
   the original's FPRs (batch 257; this was the open block of func_0021A820's parked file) */
static inline int mn_far(MnMap *m, f32 x, f32 y) {
    f32 dx = x - m->f260;
    f32 dy = y - m->f264;
    f32 r = 50.0f / m->f244;
    return r * r <= dx * dx + dy * dy;
}

//@ func_0021A820 0x21A820
static void func_0021A820(int k, MnEnt *e, MnQuad *q) {
    MnMap *m = &MN[k];
    QVec v;
    f32 cx, cy;
    int i, far;
    {
        int d = 0xF0 - e->n;
        int r = d % 24;
        int j = d / 24 % 3;
        if (e->n > 0x3C && r == 0) {
            e->t[j] = 60;
        }
    }
    far = 0;
    if (m->fl.b0) {
        if (mn_far(m, e->x, e->y)) {
            far = 1;
        }
    }
    cx = m->f250 + e->x * m->f244;
    cy = m->f254 - e->y * m->f244;
    e->n--;
    for (i = 0; i < 3; i++, q++) {
        if (e->n == 0) {
            e->t[i] = 0;
            q->xyz0 = 0;
            q->xyz1 = 0;
        } else if (e->t[i] <= 0) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        } else {
            if (!far) {
                f32 a = (f32)e->t[i] / 60.0f;
                f32 d = 32.0f * a;
                v.x = cx - d;
                v.y = cy - d;
                v.z = 3.0f;
                v.w = 0.0f;
                q->xyz0 = mn_xyz(&v);
                v.x = cx + d;
                v.y = cy + d;
                v.z = 3.0f;
                v.w = 0.0f;
                q->xyz1 = mn_xyz(&v);
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (u8)(108.0f * (1.0f - a)), 0x3F800000);
            } else {
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            e->t[i]--;
        }
    }
}

//@ func_0021ABF0 0x21ABF0
static void func_0021ABF0(int k, MnEnt *e, MnQuad *q) {
    MnMap *m = &MN[k];
    QVec v;
    f32 cx, cy;
    int i, far;
    {
        int r = e->n % 24;
        int j = e->n / 24 % 3;
        if (r == 0) {
            e->t[j] = 30;
        }
    }
    far = 0;
    if (m->fl.b0) {
        if (mn_far(m, e->x, e->y)) {
            far = 1;
        }
    }
    cx = m->f250 + e->x * m->f244;
    cy = m->f254 - e->y * m->f244;
    e->n++;
    for (i = 0; i < 3; i++, q++) {
        if (e->t[i] <= 0) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        } else {
            if (!far) {
                f32 a = (f32)e->t[i] / 30.0f;
                f32 d = 12.5f * a;
                u8 al;
                v.x = cx - d;
                v.y = cy - d;
                v.z = 3.0f;
                v.w = 0.0f;
                q->xyz0 = mn_xyz(&v);
                v.x = cx + d;
                v.y = cy + d;
                v.z = 3.0f;
                v.w = 0.0f;
                q->xyz1 = mn_xyz(&v);
                al = (u8)(168.0f * (1.0f - a));
                if (e->kind == 0) {
                    q->rgbaq = SCE_GS_SET_RGBAQ(0x20, 0xC0, 0xC0, al, 0x3F800000);
                } else if (e->kind == 1) {
                    q->rgbaq = SCE_GS_SET_RGBAQ(0xDD, 0x40, 0x20, al, 0x3F800000);
                } else {
                    q->rgbaq = SCE_GS_SET_RGBAQ(0xA0, 0xDD, 0x20, al, 0x3F800000);
                }
            } else {
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            e->t[i]--;
        }
    }
}

//@ func_0021B000 0x21B000
static void func_0021B000(int k, u8 v, int b) {
    MnMap *m = &MN[k];
    MnBuf *p;
    MnQuad *q;
    int n, x, y;
    m->f281 = v;
    p = m->buf[b];
    q = &p->q[0];
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q = &p->q[1];
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    n = m->f281 + 1;
    x = (n % 5) * 40 + 200;
    y = (n / 5) * 48;
    q->uv0 = SCE_GS_SET_UV((x << 4) | 8, (y << 4) | 8);
    q->uv1 = SCE_GS_SET_UV(((x + 40) << 4) | 8, ((y + 48) << 4) | 8);
}

//@ func_0021B120 0x21B120
static void func_0021B120(int k, int b) {
    MnMap *m = &MN[k];
    MnBuf *p;
    m->f281 = 0xFF;
    p = m->buf[b];
    p->q[0].rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
    p->q[1].rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
}

//@ func_0021B180 0x21B180
static void func_0021B180(int k) {
    MnMap *m = &MN[k];
    int i, j;
    for (i = 0; i < 12; i++) {
        m->pt[i].n = 0;
        for (j = 0; j < 3; j++) {
            m->pt[i].t[j] = 0;
        }
        m->pt[i].x = -1.0f;
        m->pt[i].y = -1.0f;
        m->pt[i].kind = 0;
    }
    for (i = 0; i < 8; i++) {
        m->ent[i].n = 0;
        for (j = 0; j < 3; j++) {
            m->ent[i].t[j] = 0;
        }
        m->ent[i].x = -1.0f;
        m->ent[i].y = -1.0f;
        m->ent[i].kind = 0;
    }
}

//@ func_0021B220 0x21B220
static void func_0021B220(int k) {
    MnMap *m = &MN[k];
    int i, j;
    f32 s = 0.0f, t = 0.0f;
    m->n27E = 0;
    for (i = 0; i < 2; i++) {
        MnBuf *p = m->buf[i];
        func_00105190(p->tag0);
        p->f10 = 0x32001;
        p->f18 = 0x48;
        func_001054E0(p->f20);
        p->f38 = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
        p->f40 = 0;
        p->f48 = 0;
        for (j = 0; j < 5; j++) {
            func_00105E50(p->fan[j].tag);
            p->fan[j].c0 = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
            p->fan[j].c1 = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
            p->fan[j].xyz0 = 0;
            p->fan[j].v[0] = 0;
            p->fan[j].v[1] = 0;
            p->fan[j].v[2] = 0;
            p->fan[j].v[3] = 0;
            p->fan[j].v[4] = 0;
            p->fan[j].v[5] = 0;
            p->fan[j].v[6] = 0;
            p->fan[j].v[7] = 0;
            p->fan[j].v[8] = 0;
        }
        func_00105190(p->tag1);
        p->f2E0 = 0;
        p->f2E8 = 0x41;
        func_00105190(p->tag2);
        p->f300 = 0x7000D;
        p->f308 = 0x48;
        for (j = 0; j < 48; j++) {
            func_00105190(p->spr[j].tag);
            p->spr[j].f10 = 0;
            p->spr[j].f18 = 9;
            func_00105910(p->spr[j].q.hdr, m->tex, 1);
            p->spr[j].q.rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
            p->spr[j].q.uv0 = MN_ST(s, t);
            p->spr[j].q.xyz0 = 0;
            p->spr[j].q.xyz1 = 0;
        }
        func_00105190(p->map.tag);
        p->map.f10 = 0;
        p->map.f18 = 9;
        func_00105910(p->map.q.hdr, m->tex, 1);
        p->map.q.rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        p->map.q.uv0 = MN_ST(s, t);
        p->map.q.xyz0 = 0;
        p->map.q.xyz1 = 0;
        func_00105190(p->tag3);
        p->f1890 = 0x5000D;
        p->f1898 = 0x48;
    }
}

/* func_0021B470's helpers (batch 95):
   MN_ST2: an ST word from two float constants through the function's f32 locals s / t (the
   original's `lui; dsll32; dsrl32` per use: float bits, not a folded 64-bit constant; an inline
   taking two floats gave 57%);
   MN_YY: the integer screen y of the two corner quads q[0] / q[1];
   MN_QSET: a quad's colour and texture words in the original's store order (uv0, uv1, then the
   two XYZ words; uv0, xyz0, uv1, xyz1 gave 97.0%) */
#define MN_ST2(a, b) (s = (a), t = (b), MN_ST(s, t))
#define MN_YY(y) (((y) + 36) * 640 / 480 * 448 / 512)
#define MN_QSET(q, c, a, b, d, e, x0, x1) (q)->rgbaq = (c); (q)->uv0 = MN_ST2(a, b); \
    (q)->uv1 = MN_ST2(d, e); (q)->xyz0 = (x0); (q)->xyz1 = (x1)

/* Second half of the packet set-up for both buffers of map k (after func_0021B220): the A+D block
   at f18A0 with the map scissor, the strip fB3F0, the quads f9E60 / dyn[0x184] / f9C30[6] /
   ent[8][3] / fA630[8] / pt[12][3] / f9E10 / f18F0[32] (texture ids 0x3F2D..0x3F32 of the pack
   D_004E3070, fixed ST rectangles), the full-screen scissor block at fB470 and the two corner
   quads q[0] / q[1]. The colour of f9E60 and the XYZ words of q[0] / q[1] are loop-invariant
   expressions written in the loop: MWCC hoists them and spills them to the stack (0xA0..0xE0);
   computed before the loop they came out in the wrong place (85.8%). The scissor of fB470[3]
   goes through a local `v` (the pointer taken after the two calls) (batch 95, 7 runs) */
//@ func_0021B470 0x21b470
static void func_0021B470(int k) {
    MnMap *m = &MN[k];
    int i, j, n;
    int y;
    f32 s, t;
    y = 0;
    if (k == 1) {
        y = 0xC0;
    }
    m->f268 = 0;
    m->f26C[0] = 0;
    m->f26C[1] = 0;
    m->f27F = 0;
    for (i = 0; i < 2; i++) {
        MnBuf *p = m->buf[i];
        MnQuad *q;
        MnStrip *r;
        u64 *a;
        u64 v;
        func_001051B0(p->tag5);
        MN_EOP(p->tag5) = 0;
        p->ad5[0][0] = 0x44;
        p->ad5[0][1] = 0x43;
        p->ad5[1][0] = 0x60;
        p->ad5[1][1] = 0x15;
        p->ad5[2][0] = 0x5000D;
        p->ad5[2][1] = 0x48;
        p->f18E0 = SCE_GS_SET_SCISSOR((int)m->f250, 0x1EF, 0x12,
                                      (int)(1.1666666f * (0.5f * m->f254 - 1.0f)));
        p->f18E8 = 0x41;
        r = &p->fB3F0;
        func_00105B60(r->hdr, func_00107040(D_004E3070[0], 0x3F2F), 1);
        MN_EOP(r->hdr) = 0;
        r->rgbaq = SCE_GS_SET_RGBAQ(0x20, 0x80, 0x20, 0x80, 0x3F800000);
        r->v[0][0] = MN_ST2(140.0f / 256.0f, 193.0f / 256.0f);
        r->v[1][0] = MN_ST2(148.0f / 256.0f, 193.0f / 256.0f);
        r->v[2][0] = MN_ST2(140.0f / 256.0f, 208.0f / 256.0f);
        r->v[3][0] = MN_ST2(148.0f / 256.0f, 208.0f / 256.0f);
        r->v[0][1] = 0;
        r->v[1][1] = 0;
        r->v[2][1] = 0;
        r->v[3][1] = 0;
        q = &p->f9E60;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F2E), 1);
        MN_EOP(q->hdr) = 0;
        MN_QSET(q, SCE_GS_SET_RGBAQ(D_0037BD6C[0], D_0037BD6D[0], D_0037BD6E[0], 0x80, 0x3F800000),
                132.0f / 256.0f, 193.0f / 256.0f, 140.0f / 256.0f, 208.0f / 256.0f, 0, 0);
        for (j = 0; j < 0x184; j++) {
            q = &p->dyn[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F2E), 1);
            MN_EOP(q->hdr) = 0;
            MN_QSET(q, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000),
                    132.0f / 256.0f, 193.0f / 256.0f, 140.0f / 256.0f, 208.0f / 256.0f, 0, 0);
        }
        for (j = 0; j < 6; j++) {
            q = &p->f9C30[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F2E), 1);
            MN_EOP(q->hdr) = 0;
            MN_QSET(q, SCE_GS_SET_RGBAQ(0x40, 0x40, 0x80, 0x80, 0x3F800000),
                    132.0f / 256.0f, 193.0f / 256.0f, 140.0f / 256.0f, 208.0f / 256.0f, 0, 0);
        }
        for (j = 0; j < 8; j++) {
            for (n = 0; n < 3; n++) {
                q = &p->ent[j][n];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F2D), 1);
                MN_EOP(q->hdr) = 0;
                MN_QSET(q, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000),
                        116.0f / 256.0f, 192.0f / 256.0f, 132.0f / 256.0f, 224.0f / 256.0f, 0, 0);
            }
        }
        for (j = 0; j < 8; j++) {
            q = &p->fA630[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F30), 1);
            MN_EOP(q->hdr) = 0;
            MN_QSET(q, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000),
                    148.0f / 256.0f, 192.0f / 256.0f, 156.0f / 256.0f, 208.0f / 256.0f, 0, 0);
        }
        for (j = 0; j < 12; j++) {
            for (n = 0; n < 3; n++) {
                q = &p->pt[j][n];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F2D), 1);
                MN_EOP(q->hdr) = 0;
                MN_QSET(q, SCE_GS_SET_RGBAQ(0x40, 0x40, 0x80, 0x80, 0x3F800000),
                        116.0f / 256.0f, 192.0f / 256.0f, 132.0f / 256.0f, 224.0f / 256.0f, 0, 0);
            }
        }
        q = &p->f9E10;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F32), 1);
        MN_EOP(q->hdr) = 0;
        MN_QSET(q, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000),
                164.5f / 256.0f, 192.0f / 256.0f, 172.0f / 256.0f, 208.0f / 256.0f, 0, 0);
        for (j = 0; j < 32; j++) {
            q = &p->f18F0[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F32), 1);
            MN_EOP(q->hdr) = 0;
            MN_QSET(q, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000),
                    156.0f / 256.0f, 192.0f / 256.0f, 164.0f / 256.0f, 208.0f / 256.0f, 0, 0);
        }
        func_001051B0(p->tag4);
        a = p->fB470[0];
        a[0] = 0x8000000044;
        a[1] = 0x43;
        a = p->fB470[1];
        a[0] = 0x5000D;
        a[1] = 0x48;
        a = p->fB470[2];
        a[0] = 0x60;
        a[1] = 0x15;
        v = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        a = p->fB470[3];
        a[0] = v;
        a[1] = 0x41;
        q = &p->q[0];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EED), 0);
        MN_EOP(q->hdr) = 0;
        q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
        q->uv0 = SCE_GS_SET_UV(0xF08, 0x988);
        q->uv1 = SCE_GS_SET_UV(0x1088, 0xB08);
        q->xyz0 = SCE_GS_SET_XYZ(0x88C0, MN_YY(y) * 8 + 0x7900, 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(0x8A40, (MN_YY(y) + 28) * 8 + 0x7900, 0xFFFE);
        q = &p->q[1];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EED), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
        q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
        q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
        q->xyz0 = SCE_GS_SET_XYZ(0x87C0, MN_YY(y) * 8 + 0x7900, 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(0x8900, (MN_YY(y) + 28) * 8 + 0x7900, 0xFFFE);
    }
}

/* the stage object lists D_0039B550 / D_0039BE40 / D_0039BE60 / D_0036FF30 / D_00370030: types.h
   (batch 87; Field.c func_0018E5C0 reads the same tables) */

/* GS CLAMP register (Sony libgraph form) */
#define MN_CLAMP(wms, wmt, minu, maxu, minv, maxv) ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | ((u64)(minv) << 24) | ((u64)(maxv) << 34))

//@ func_0021BF60 0x21BF60
static void func_0021BF60(int k) {
    MnMap *m = &MN[k];
    int st = mn_dd();
    int b, i;
    QVec v;
    m->n27E = 0;
    m->list = 0;
    switch (D_004DEAB0.f4310) {
    case 2:
        st = (st - 0x20) % 0x46;
        for (i = 0; i < 0x14; i++) {
            if (st == D_0039BE40[i]) {
                break;
            }
        }
        if (i < 0x14) {
            m->n27E = i < 0x14 ? D_0039BE60[i] : 0;
            m->list = (MnObj *)(i < 0x14 ? D_00370030[i] : 0);
        }
        break;
    case 3:
        break;
    default:
        m->n27E = st < 0x15 ? D_0039B550[st] : 0;
        m->list = (MnObj *)(st < 0x15 ? D_0036FF30[st] : 0);
        break;
    }
    /* the count is read again for the loops: through the global here, the pointer below */
    if (!MN[k].n27E) {
        return;
    }
    for (b = 0; b < 2; b++) {
        MnBuf *p = m->buf[b];
        for (i = 0; m->n27E > i; i++) {
            int j = m->n27E - i - 1;
            u64 *d;
            MnQuad *q;
            v.x = m->list[j].u0;
            v.y = 256.0f - (1.0f + m->list[j].v0);
            v.z = 0.9f + m->list[j].u1;
            v.w = 0.9f + (256.0f - m->list[j].v1);
            d = &p->spr[i].f10;
            d[0] = MN_CLAMP(2, 2, (int)v.x, (int)v.z, (int)v.y, (int)v.w - 1.0f);
            d[1] = 9;
            q = &p->spr[i].q;
            vu0ScaleVector(&v, &v, 0.00390625f);
            q->uv0 = MN_ST(v.x, v.y);
            q->uv1 = MN_ST(v.z, v.w);
        }
    }
}

/* the stage's map sizes (21 x {w, h}, .data) */
typedef struct { u32 e[21][2]; } MnSizes;
extern u32 D_00369870[21][2];   /* .data: {w, h} per stage (copied to the stack as a whole) */
extern u8 D_003697E0[][2];      /* .data: {w, h} per stage of game mode 2 */

//@ func_0021C3B0 0x21C3B0
static void func_0021C3B0(int st) {
    MnSizes t = *(MnSizes *)D_00369870;
    void *f;
    u64 tex;
    switch (D_004E2DC0[0]) {
        case 2:
            st = (mn_dd() - 0x20) % 0x46;
            f = func_001026A0(1, st + 0x10D, 0, 1, 0, 0, "MiniMap.c", 0x43E);
            MN[0].f248 = 10.0f * D_003697E0[st][0];
                    MN[0].f24C = 10.0f * D_003697E0[st][1];
                    MN[1].f248 = 10.0f * D_003697E0[st][0];
                    MN[1].f24C = 10.0f * D_003697E0[st][1];
            break;
        case 3:
            f = func_001026A0(1, 0x10C, 0, 1, 0, 0, "MiniMap.c", 0x446);
            MN[0].f248 = 50.0f;
                    MN[0].f24C = 50.0f;
                    MN[1].f248 = 50.0f;
                    MN[1].f24C = 50.0f;
            break;
        default:
            f = func_001026A0(1, st + 0xF7, 0, 1, 0, 0, "MiniMap.c", 0x44E);
            MN[0].f248 = 10.0f * t.e[st][0];
                    MN[0].f24C = 10.0f * t.e[st][1];
                    MN[1].f248 = 10.0f * t.e[st][0];
                    MN[1].f24C = 10.0f * t.e[st][1];
            break;
        }
    tex = func_001077F0(f, 0x27A0, 0x3FE3);
    MN[0].tex = tex;
        MN[1].tex = tex;
    func_00102E90(f);
    if (D_004E2DC0[0] == 2) {
        f = func_001026A0(1, 0x14D, 0, 1, 0, 0, "MiniMap.c", 0x45B);
        func_001077D0(f, 0xF0, 0xF0, 0x100, 0x100, 0x27A0, 0x3FE3);
        func_00102E90(f);
    }
}

/* the stage info table pointer D_004C7844 is SIZED in types.h (batch 87): the original orders
   its load before the flag-byte store that follows it in func_0021C720 (an incomplete array is
   never ordered against pointer stores, and MWCC then schedules the store first) */

/* stage info record of the map (index 0x54 / 0x55 in game modes 2 / 3) */
static inline Info64 *mn_info(int st) {
    if (D_004E2DC0[0] == 2) {
        st = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        st = 0x55;
    }
    return &D_004C7844[0][st];
}

//@ func_0021C720 0x21C720
static void func_0021C720(int k, int st) {
    MnMap *m = &MN[k];
    MnFlags *f;
    MnFlags *g;
    Info64 *in;
    int i;
    in = mn_info(st);
    f = &m->fl;
    f->b3 = 0;
    if (in->f0 == 0xF) {
        f->b3 = 1;
    }
    if (D_004E2F70[0] & 2) {
        m->f240 = 0.8f;
    } else {
        m->f240 = 1.0f;
    }
    g = &m->fl;
    g->b4 = 0;
    g->b1 = 0;
    if (!g->b1) {
        f->b0 = 0;
    }
    g->b6 = 0;
    g->b7 = 0;
    g->b5 = 0;
    if (D_004DEAB0.f4310 == 2) {
        g->b6 = 1;
        g->b7 = 0;
        m->f240 = 2.4f;
    } else if (D_004DEAB0.f4310 == 3) {
        g->b6 = 0;
        g->b7 = 1;
        if (!g->b1) {
            f->b0 = 1;
        }
        m->f240 = 10.0f;
    }
    m->f244 = m->f240 / 500.0f;
    m->f250 = 496.0f - 0.5f * (m->f248 * m->f240) - 0.5f * (m->f248 * m->f240);
    m->f254 = 32.0f + 0.5f * (m->f24C * m->f240) + 0.5f * (m->f24C * m->f240);
    if (k == 1) {
        m->f254 += 192.0f;
    }
    m->f258 = 0.5f * (500.0f * m->f248);
    m->f25C = 0.5f * (500.0f * m->f24C);
    m->f260 = 0.0f;
    m->f264 = 0.0f;
    m->bits[0] = 0;
    m->bits[1] = 0;
    m->bits[2] = 0;
    m->bits[3] = 0;
    m->bits[4] = 0;
    m->bits[5] = 0;
    m->f280 = 0;
    m->f281 = 0;
    m->f282 = 0;
    for (i = 0; i < 2; i++) {
        m->buf[i] = func_00102D80(0x10, 0xB550);
    }
    func_0021B220(k);
    func_0021B470(k);
    func_0021B180(k);
    func_0021BF60(k);
    func_00219AA0(k, f->b0 != 0);
    func_002191D0(k, f->b0 != 0, SPR(int, 0x150) ^ 1);
    f->b5 = 0;
    if (D_004E2DC0[0] == 2 || D_004E2DC0[0] == 3) {
        f->b1 = 1;
    }
}

//@ func_0021CB20 0x21CB20
void func_0021CB20(int st) {
    Info64 *in = mn_info(st);
    if (!MN[0].tex) {
        func_0021C3B0(in->f0);
        func_0021C720(0, st);
        func_0021C720(1, st);
    }
}

//@ func_0021CBC0 0x21CBC0
void func_0021CBC0(void) {
    MnMap *m;
    int i;
    m = &MN[0];
    if (MN[0].tex) {
        for (i = 0; i < 2; i++) {
            func_00102E90(m->buf[i]);
            m->buf[i] = 0;
        }
        m->tex = 0;
    }
    m = &MN[1];
    if (m->tex) {
        for (i = 0; i < 2; i++) {
            func_00102E90(m->buf[i]);
            m->buf[i] = 0;
        }
        m->tex = 0;
    }
}

void func_0021A820(int k, MnEnt *e, MnQuad *q);
void func_0021ABF0(int k, MnEnt *e, MnQuad *q);
/* the stage-item slots of the two players (GameState 0x2E1C, 18 bytes each) */
typedef struct { u8 pad0[0x2E1C]; u8 it[2][18]; } MnGsIt;
/* D_0043FA4C seen as the 0x68-byte pads of D_0043FA00 (the trig word at 0x4C) */
typedef struct { u16 trig; u8 pad2[0x66]; } MnPadT;
#define MN_PAD ((Pad68 *)(u8 *)D_0043FA00)
static inline int mn_b0(int k) { if (!MN[k].fl.b0) { return 0; } return 1; }
static inline int mn_b1(int k) { if (!MN[k].fl.b1) { return 0; } return 1; }
static inline int mn_b3(int k) { if (!MN[k].fl.b3) { return 0; } return 1; }
static inline int mn_b5(int k) { if (!MN[k].fl.b5) { return 0; } return 1; }
static inline int mn_pb(int n) { if (!(MN_PAD[n].f64 & 1)) { return 0; } return 1; }
static inline int mn_pok(int n) {
    if (!mn_pb(n)) {
        return 0;
    }
    if ((MN_PAD[n].f65 & 1) == 1) {
        return 1;
    }
    return 0;
}
static inline u16 mn_trig(int n) {
    if (!mn_pok(n)) {
        return 0;
    }
    return ((MnPadT *)&D_0043FA4C)[n].trig;
}
/* the player arrow: the strip fB3F0 turned by the chara's direction around its map position
   (a macro: as an inline function its vu0 helpers stay calls; an inline with the asm
   written in it gave 60.1%); the three float arguments are read FIRST, before the
   record pointer and the strip address (study 302 Part C) */
#define MN_ARROW(K, X, Z, ANG, V, MAT) { \
    f32 aa = (ANG), az = (Z), ax = (X); \
    MnMap *am = &MN[K]; \
    MnStrip *r = &am->buf[SPR(int, 0x150)]->fB3F0; \
    f32 sx, sy; \
    if ((D_004E2F70[0] & 2) || (K) != 1) { \
        if (!mn_b5(K)) { \
            (V).x = 6.0f; \
            (V).y = 0.0f; \
            am->f260 = ax; \
            (V).z = 6.0f; \
            am->f264 = az; \
            (V).w = 1.0f; \
            vu0UnitMatrix(MAT); \
            vu0Micro70(MAT, MAT, -aa); \
            vu0ApplyMatrix(&(V), MAT, &(V)); \
            sx = am->f250 + ax * am->f244; \
            sy = am->f254 - az * am->f244; \
            r->v[0][1] = SCE_GS_SET_XYZ((int)(sx - (V).x) * 16 + 0x7000, (int)(1.1666666f * (sy - (V).z)) * 8 + 0x7900, 0xFFFC); \
            r->v[1][1] = SCE_GS_SET_XYZ((int)(sx + (V).z) * 16 + 0x7000, (int)(1.1666666f * (sy - (V).x)) * 8 + 0x7900, 0xFFFC); \
            r->v[2][1] = SCE_GS_SET_XYZ((int)(sx - (V).z) * 16 + 0x7000, (int)(1.1666666f * (sy + (V).x)) * 8 + 0x7900, 0xFFFC); \
            r->v[3][1] = SCE_GS_SET_XYZ((int)(sx + (V).x) * 16 + 0x7000, (int)(1.1666666f * (sy + (V).z)) * 8 + 0x7900, 0xFFFC); \
        } \
    } \
}

/* the per-frame update of map k: unless the map is locked (fl.b1) redo the packets when fl.b5,
   toggle the map with the pad button of the chara's item 7 or when the timer f280 runs out,
   place the player arrow (map-scaled position when on, else the raw position), set fl.b4 from
   the area, then refresh the icons, the fans and the pt[12] / ent[8] markers */
//@ func_0021CC70 0x21cc70
static void func_0021CC70(int k, f32 dt)
{
    u8 c[2];
    f32 pos[2];
    QVec a;
    QVec b;
    QVec v0;
    QVec mat0[4];
    QVec v1;
    QVec mat1[4];
    MnMap *m = &MN[k];
    MnBuf *p = m->buf[SPR(int, 0x150)];
    int i;
        int on;
        int tg = 0;
    u32 bits;
    u8 *it;
    if (!mn_b1(k)) {
        if (mn_b5(k)) {
            func_002191D0(k, mn_b0(k), SPR(int, 0x150));
            MN[k].fl.b5 = 0;
        }
        bits = 0;
        for (i = 0, it = ((MnGsIt *)&D_004DEAB0)->it[k]; i < 16; i++) {
            if (it[i] == 7) {
                bits = 1 << i;
                break;
            }
        }
        if (bits & mn_trig(k == 0 ? 0 : 4)) {
            m->f280 = 0;
            tg = 1;
        } else if (m->f280 > 0) {
            m->f280--;
            if (m->f280 == 0 && !mn_b0(k)) {
                tg = 1;
            }
        }
    }
    if (mn_b0(k)) {
        on = !tg;
    } else {
        on = tg;
    }
    p->fB3F0.v[0][1] = 0;
    p->fB3F0.v[1][1] = 0;
    p->fB3F0.v[2][1] = 0;
    p->fB3F0.v[3][1] = 0;
    {
            Chara *ch = &D_00484350[k];
            vu0CopyVector(&a, &ch->f90);
            vu0CopyVector(&b, &ch->f50);
        }
    func_00191510(pos, &a);
    c[0] = (int)pos[0] / 5000;
    c[1] = (int)pos[1] / 5000;
    m->f282 = func_00191070(c);
    if (on) {
        MN_ARROW(k, pos[0], pos[1], b.y, v0, mat0)
    } else {
        MN_ARROW(k, a.x, a.z, b.y, v1, mat1)
    }
    if (tg) {
        func_00219AA0(k, on);
    }
    tg = 0;
    if (((Unit88 *)&D_004E5BE0)[k].flags & 0x4000000) {
        tg = 1;
        c[0] = (int)pos[0] / 5000;
        c[1] = (int)pos[1] / 5000;
        if ((m->f282 = func_00191070(c)) > 0) {
                    MN[k].fl.b4 = 1;
                } else {
                    MN[k].fl.b4 = 0;
                }
    } else {
        MN[k].fl.b4 = 0;
        m->f282 = 0;
    }
    if (on) {
        if (tg) {
            func_0021B000(k, m->f282, SPR(int, 0x150));
        } else {
            func_0021B120(k, SPR(int, 0x150));
        }
        func_00219F60(k);
    } else {
        func_0021B120(k, SPR(int, 0x150));
        if (mn_b3(k)) {
            func_0021A460(k, 1);
            func_00218C10(k, SPR(int, 0x150));
        }
    }
    func_00219CD0(k, SPR(int, 0x150));
    p->f9E60.xyz0 = 0;
    p->f9E60.xyz1 = 0;
    p->f9E10.xyz0 = 0;
    p->f9E10.xyz1 = 0;
    for (i = 0; i < 32; i++) {
        p->f18F0[i].xyz0 = 0;
        p->f18F0[i].xyz1 = 0;
    }
    for (i = 0; i < 8; i++) {
        p->fA630[i].xyz0 = 0;
        p->fA630[i].xyz1 = 0;
    }
    for (i = 0; i < 6; i++) {
        p->f9C30[i].xyz0 = 0;
        p->f9C30[i].xyz1 = 0;
    }
    for (i = 0; i < 12; i++) {
        if (m->pt[i].n > 0) {
            func_0021A820(k, &m->pt[i], p->pt[i]);
        }
    }
    for (i = 0; i < 8; i++) {
        if (m->ent[i].n > 0) {
            func_0021ABF0(k, &m->ent[i], p->ent[i]);
        }
    }
    m->f268 = 0;
    m->f27F = 0;
}

//@ func_0021DA50 0x21DA50
void func_0021DA50(f32 dt) {
    func_0021CC70(0, dt);
    if (D_004E2F70[0] & 2) {
        func_0021CC70(1, dt);
    }
}

//@ func_0021DAA0 0x21DAA0
static void func_0021DAA0(int k) {
    MnMap *m = &MN[k];
    MnBuf *p = m->buf[SPR(int, 0x150)];
    int i;
    for (i = m->f268; i < m->f26C[SPR(int, 0x150)]; i++) {
        p->dyn[i].xyz0 = 0;
        p->dyn[i].xyz1 = 0;
    }
    {
        int *n = m->f26C;
        n[SPR(int, 0x150)] = m->f268;
    }
    if (!m->fl.b2) {
        func_00105040(p, 0xB550, 1);
    }
}

//@ func_0021DB60 0x21DB60
void func_0021DB60(void) {
    if (!(D_004E2F70[0] & 0x200)) {
        func_0021DAA0(0);
        if (D_004E2F70[0] & 2) {
            func_0021DAA0(1);
        }
    }
}

//@ func_0021DBB0 0x21DBB0
void func_0021DBB0(void) {
    MnMap *m;
    int i;
    MN[0].tex = 0;
    for (i = 0; i < 2; i++) {
        MN[0].buf[i] = 0;
    }
    m = &MN[1];
    m->tex = 0;
    for (i = 0; i < 2; i++) {
        m->buf[i] = 0;
    }
}
