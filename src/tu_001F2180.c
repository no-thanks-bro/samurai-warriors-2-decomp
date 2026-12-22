/* tu_001F2180: written from scratch in batch 151 (staging), promoted in batch 152. The file
   map's row 0x1F2180-0x1F5F00 (49 functions, all C; func_001F4A20 last, batch 313);
   boundary: docs/notes/batch151.md, "Unit boundary".

   The battle-map units (types.h Unit88, D_004E5BE0.unit[0x184]; here the view T1F2U): their
   per-frame think (func_001F4140 walks all units within a time budget: func_001F3F80 /
   func_001F3FE0 run the move kind (u->f7B, func_001F3EF0) and the state (u->f7A: 0 free,
   1 chasing, 2 fighting, 3 retreating; func_001F3B30 / func_001F3BC0)), the path steps
   (func_001F3410 with func_001F3320 / func_001F3270 / func_001F3210 / func_001F2FE0), the
   fights between units (func_001F2780, damage func_001F2370 / func_001F2180), target searches
   (func_001F51C0, func_001F5480 / func_001F5620 over the groups, func_001F5880) and the
   script setters that sc_ctrl.c and tu_001DB650.c call (func_001F42B0, func_001F5C10,
   func_001F5DC0, func_001F5A90, func_001F57C0, func_001F5D00).

   No data of its own except the jump tables (.rodata 0x37B350-0x37B400); everything else is
   extern. */

#include "common.h"
#include "types.h"          /* Unit88, UnitCell, Rec6C, Big4E5BE0 D_004E5BE0, Chara, D_004E2F70, D_004E2FAC, D_004E2DC8, D_004E2F94, Sc4C794C D_004C794C, func_001F42B0 / 5C10 / 5DC0 / 6240 */
#include "macros.h"         /* SPR, MIN, MAX */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "tu_001DB650.h"    /* func_001DBC10 */
#include "tu_0021DBE0.h"    /* func_0021E060 */
#include "tu_0018C480.h"    /* func_0018C8C0 */
#include "vu0.h"            /* fabs_bits, vu0Micro30, wrap_h (0x1F2CA0) */

/* ---- types ---- */

/* the unit's boolean (tu_001F6F20.c's T1F6Bool): a test stored in it is materialised before
   the branch (`sltu; beqz`) */
typedef enum { T1F2_FALSE, T1F2_TRUE } T1F2Bool;

/* an x / z pair (copied with ld / sd) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T1F2XZ;

/* a unit-base record (sc_ubase.h UBaseRec, 0x2C) as this unit reads it */
typedef struct {
    u8 pad00[9];
    u8 f09;             /* 0x09 */
    u8 pad0A[2];
    s16 f0C;            /* 0x0C */
    u8 pad0E[0x1E - 0xE];
    u8 f1E;             /* 0x1E level */
    u8 pad1F[0x28 - 0x1F];
    u32 f28;            /* 0x28 */
    u8 pad2C[0];
} T1F2Base;

/* the object at Unit88 + 4 (types.h only has the tag) */
typedef struct {
    u8 pad00[0x18];
    u8 f18;             /* 0x18 */
} T1F2W;

/* a unit slot (types.h Unit88, 0x88) as this unit reads it */
typedef struct T1F2U {
    struct T1F2U *f00;  /* 0x00 group leader */
    T1F2W *f04;         /* 0x04 */
    T1F2Base *f08;      /* 0x08 unit-base record (types.h info) */
    T1F2Base *f0C;      /* 0x0C its original record */
    u32 f10;            /* 0x10 group (index into D_004E5BE0.grp, < 0x70) */
    u32 f14;            /* 0x14 index into D_004E5BE0.e */
    struct T1F2U *f18;  /* 0x18 the unit it fights */
    struct T1F2U *f1C;  /* 0x1C target unit */
    f32 f20;            /* 0x20 direction */
    f32 f24;            /* 0x24 speed */
    T1F2XZ f28;         /* 0x28 x / z point */
    T1F2XZ f30;         /* 0x30 the same, used when flags & 0x20000 */
    T1F2XZ f38;         /* 0x38 goal point (x = 0: none) */
    UnitCell f40;       /* 0x40 map cell */
    UnitCell f42;       /* 0x42 next cell */
    UnitCell f44;       /* 0x44 goal cell */
    UnitCell f46;       /* 0x46 */
    UnitCell f48;       /* 0x48 */
    u16 f4A;            /* 0x4A */
    s16 f4C;            /* 0x4C */
    s16 f4E;            /* 0x4E */
    s16 f50;            /* 0x50 */
    s16 f52;            /* 0x52 */
    s16 f54;            /* 0x54 attack */
    s16 f56;            /* 0x56 defence */
    f32 f58;            /* 0x58 attack factor */
    f32 f5C;            /* 0x5C damage factor */
    u8 pad60[4];
    int f64;            /* 0x64 attack timer (func_001F2780) */
    int f68;            /* 0x68 */
    int f6C;            /* 0x6C frame of the last update (D_004E2FAC) */
    int f70;            /* 0x70 passed to func_0018FA10 */
    u8 f74;             /* 0x74 (0..9) */
    u8 pad75[0x79 - 0x75];
    u8 f79;             /* 0x79 side */
    u8 f7A;             /* 0x7A state */
    u8 f7B;             /* 0x7B move kind */
    u8 f7C;             /* 0x7C */
    u8 f7D;             /* 0x7D */
    u8 pad7E[2];
    u32 flags;          /* 0x80 */
    u32 f84;            /* 0x84 */
} T1F2U; /* 0x88 */

/* a unit group (types.h Rec6C, 0x6C) */
typedef struct {
    T1F2U *u[13];       /* 0x00 members, u[0] = the leader */
    T1F2U *f34[5];      /* 0x34 the units that fight it */
    int f48;            /* 0x48 */
    int f4C;            /* 0x4C */
    int f50;            /* 0x50 */
    u8 pad54[4];
    u32 f58;            /* 0x58 */
    u8 pad5C[0x68 - 0x5C];
    u32 flags;          /* 0x68 bit 0: used */
} T1F2Grp;

/* the character as this unit writes it (types.h Chara) */
typedef struct {
    u8 pad000[0x12C];
    s16 f12C;           /* 0x12C */
    s16 f12E;           /* 0x12E */
    u8 pad130[0x19C - 0x130];
    s8 b19C_0 : 1;      /* 0x19C */
    s8 b19C_1 : 1;
    s8 b19C_2 : 1;
    s8 b19C_3 : 1;
    s8 : 4;
} T1F2Chr;

/* the life block of a battle entry (+0x80) */
typedef struct {
    s16 f0;             /* 0x80 maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
} T1F2Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0) */
typedef struct T1F2E {
    u8 pad00[4];
    struct T1F2E *f04;  /* 0x04 next */
    struct T1F2E *f08;  /* 0x08 the entry it targets */
    u8 pad0C[8];
    T1F2Chr *f14;       /* 0x14 its character */
    u8 pad18[0x80 - 0x18];
    T1F2Life f80;       /* 0x80 */
    u8 pad86[0xC0 - 0x86];
} T1F2E;

/* the 0x20-byte records of D_004C794C.f4 (sc_ctrl.c) */
typedef struct {
    u16 f00;            /* 0x00 id */
    u8 pad02[0x12];
    u16 f14;            /* 0x14 unit index (0x184 = none) */
    u8 pad16[0x20 - 0x16];
} T1F2Rec;

#define T1F2_UNIT   ((T1F2U *)D_004E5BE0.unit)
#define T1F2_GRP(k) ((T1F2Grp *)&D_004E5BE0.grp[k])
#define T1F2_E(k)   ((T1F2E *)&D_004E5BE0.e[k])
#define T1F2_POS(u) (((u)->flags & 0x20000) ? &(u)->f30 : &(u)->f28)

/* ---- data (all extern) ---- */

/* D_004E2F70 / D_004E2FAC / D_004E2DC8 / D_004E2F94 / D_004C794C / D_004E5BE0: types.h */
extern u32 D_004FC484[];            /* .bss: the unit the next update starts with */
extern int D_004FC4CC[];            /* .bss: units per side */
extern f32 D_004E2F9C[];            /* game-state words read as floats */
extern f32 D_004E2FA0[];
extern f32 D_004E2FA4[];
extern u32 D_004FC4A8[];            /* .bss: = D_004E5BE0.n (entries in list), read through its own symbol */
extern u8 D_004E5C59[];             /* = D_004E5BE0.unit[0].f79, read through its own symbol */
extern u32 D_004E2F84[];            /* the number of D_004E2F88 values (tu_00197AB0.c: u32, sc_ctrl.c: int) */
extern int D_004E2F88[];            /* = GameState + 0x44D8 */

/* ---- functions of other units ---- */

int func_001C32D0(int a, int b, int c, int *d);             /* tu_001BF8E0.c */
void func_001C02B0(T1F2U *u);                               /* tu_001BF8E0.c */
void func_001C1E70(T1F2W *a, T1F2U *u, T1F2Grp *g);         /* tu_001BF8E0.c: join a group */
void func_001D36F0(T1F2Chr *c);                             /* tu_001D34B0.c */
void func_0015FB70(T1F2Chr *c, u16 k);                      /* tu_0015FB70.c */
T1F2Grp *func_001DCBA0(int first);                          /* tu_001DB650.c */
f32 func_0018C890(T1F2XZ *a, T1F2XZ *b);                    /* tu_0018C480.c: squared distance */
void func_0018FA10(s8 *out, s8 *from, s8 *to, int flag);    /* Field.c */
int func_00190890(u8 *c, int k);                            /* tu_00190780.c */
int func_00190AE0(u8 *c, u8 k);                             /* tu_00190780.c */
int func_00191070(u8 *c);                                   /* tu_00190780.c */
u16 *func_0021DFD0(u8 *c);                                  /* tu_0021DBE0.c */
u16 *func_0021E010(u8 *c, u8 k);                            /* tu_0021DBE0.c */
/* tu_001F6F20.c */
int func_001F7160(T1F2U *a, T1F2U *b);
int func_001F75A0(T1F2U *a, T1F2U *b);
int func_001F7B40(T1F2U *u);
int func_001F7C30(T1F2U *u);
int func_001F8970(int fl);
void func_001F9970(u8 *c, UnitCell *out);
int func_001F9BB0(u8 *c, T1F2U *u);
void func_001F9D80(u8 *c, u8 k, u8 n);
void func_001F9EC0(T1F2U *u);
void func_001F9FC0(T1F2U *u);
/* tu_001F5F00 (asm) */
void func_001F63F0(T1F2U *u);
int func_001F9120(u8 k);                                     /* tu_001F6F20.c: the attack interval of mode k */
int func_00182B70(void);                                     /* sc_ctrl.c */
void func_0017D360(T1F2U *a, T1F2U *t, int n, int dead, int k); /* tu_0017D360.c (C since batch 253; there T17DU) */

/* this unit */
int func_001F46B0(T1F2U *u, int a);
static int func_001F2780(T1F2U *u, T1F2U *t);
static void func_001F2CA0(T1F2U *u, T1F2XZ *p);
static void func_001F2FE0(T1F2U *u);
static int func_001F4C80(T1F2U *u);
void func_001F4880(T1F2U *u, T1F2U *t, int on);
static T1F2U *func_001F51C0(T1F2U *u);
static T1F2U *func_001F5480(T1F2U *u, int all);
static T1F2U *func_001F5620(T1F2U *u, int all);
static T1F2U *func_001F5880(T1F2U *u);

/* ---- helpers ---- */

/* sc_ctrl.c's sc_unit_ok: active and none of 0xC40002 */
static inline int t1f2_unit_ok(T1F2U *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* free to be targeted: not 0x84 bit 1 and not retreating */
static inline int t1f2_free(T1F2U *u) {
    if ((u->f84 & 2) || u->f7A == 3) {
        return 0;
    }
    return 1;
}

/* the game's LCG on the scratchpad seed (sc_ctrl.c's sc_rand) */
static inline u32 t1f2_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}
static inline u32 t1f2_rndn(u32 n) {
    return n ? t1f2_rand() % n : 0;
}

/* the s16 min the original inlined; MAX (macros.h) evaluates it twice (sc_ctrl.c's sc_lt16) */
static inline s16 t1f2_lt16(s16 a, s16 b) {
    return a < b ? a : b;
}

/* f74 = min(v, 9) */
static inline void t1f2_set74(T1F2U *u, u8 v) {
    u->f74 = v > 9 ? 9 : v;
}

/* stop fighting: leave the group of the unit it fights */
static inline void t1f2_drop(T1F2U *u) {
    T1F2Bool has = u->f18 != NULL;
    if (has) {
        func_001F4880(u, u->f18, 0);
        u->f18 = NULL;
        u->f84 |= 0x10;
    }
}

/* ---- functions ---- */

//@ func_001F2180 0x1f2180
static int func_001F2180(T1F2U *u, int *out) {
    int k;
    int n = u->f74;
    int r = 0;
    int w = u->f52;
    int v = u->f4E;
    k = 0;
    if (n > 0) {
        int d = w - v;
        int m = func_001F46B0(u, 0);
        if (t1f2_rndn(n) == 0 && !(d > m * (n - 1))) {
            k++;
            n--;
            t1f2_set74(u, n);
        }
        if (d < n) {
            t1f2_set74(u, d);
            k += n - d;
        } else if (m * n < d) {
            u->f52 = MAX(t1f2_lt16(u->f50, v + m * n), 0);
        }
        func_001F9D80((u8 *)&u->f40, u->f79, k);
    } else if (v == 0) {
        u->flags |= 2;
        k++;
        if (!(u->flags & 4)) {
            r = k;
        }
    }
    *out = k;
    return r;
}

//@ func_001F2370 0x1f2370
static void func_001F2370(T1F2U *u, int dmg, int full) {
    int lo;
    int lo4;
    if (full) {
        lo = 0;
        lo4 = 0;
    } else {
        lo4 = (u->flags & 0x400) ? u->f4E : 1;
        lo = lo4 + u->f74;
    }
    dmg = MAX(dmg, 1);
    if (u->flags & 0x8000) {
        T1F2E *e = T1F2_E(u->f14);
        T1F2Life *l = &e->f80;
        if (dmg < l->f2) {
            dmg = l->f2 - dmg;
            l->f2 = MAX(t1f2_lt16(l->f0, dmg), 0);
            if (l->f4 < l->f2) {
                l->f4 = l->f2;
            }
        } else {
            T1F2Chr *c;
            l->f2 = MAX(t1f2_lt16(l->f0, 0), 0);
            if (l->f4 < l->f2) {
                l->f4 = l->f2;
            }
            c = e->f14;
            func_001D36F0(c);
            c->b19C_2 = 1;
            c->b19C_3 = 0;
            c->f12C = 1;
            c->f12E = 1;
        }
    } else {
        int t = u->f52 - dmg;
        t = MAX(t, lo);
        u->f52 = MAX(t1f2_lt16(u->f50, t), 0);
        if (u->f74 == 0) {
            lo4 = MAX(u->f4E - dmg, lo4);
            u->f4E = MAX(t1f2_lt16(u->f4C, lo4), 0);
        }
        if (t < u->f4E) {
            u->f4E = MAX(t1f2_lt16(u->f4C, t), 0);
        }
    }
}

//@ func_001F26F0 0x1f26f0
static void func_001F26F0(T1F2U *u, int k) {
    if (!(D_004E2F70[0] & 0x14000008)) {
        int n = u->f68;
        if (n >= 8) {
            u->f68 = 0;
            if (func_001F8970(k)) {
                func_001F2370(u, n / 8, 0);
            }
        }
    }
}

/* max.s (SceneTitle.c's st_fmax) */
static inline f32 t1f2_fmax(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* the strength of u's group (350 / 650 by side in the 0xC modes), 1.0 without a group */
static inline f32 t1f2_gval(T1F2U *u) {
    u32 k = u->f10;
    if (k < 0x70) {
        T1F2Grp *g = T1F2_GRP(k);
        int v;
        if (D_004E2F70[0] & 0xC) {
            v = g->u[0]->f79 == 0 ? 350 : 650;
        } else {
            v = g->f4C;
        }
        return v;
    }
    return 1.0f;
}

//@ func_001F2780 0x1f2780
static int func_001F2780(T1F2U *u, T1F2U *t) {
    int cnt;
    int w;
    int lim;
    f32 r;
    f32 dmg;
    f32 a;
    f32 b;
    int side;
    int res;
    int z;
    if (D_004E2F70[0] & 0x14000008) {
        return 0;
    }
    w = u->f64;
    lim = func_001F9120(u->f7D);
    if (w < lim) {
        return 0;
    }
    u->f64 = 0;
    r = (f32)w / (f32)lim;
    side = t->f79;
    if ((t->flags & 0x200) && side) {
        return 1;
    }
    if (t->f84 & 0x800) {
        return 1;
    }
    cnt = u->f74 + 1;
    {
        f32 k = 8.0f * t1f2_fmax(0.2f * cnt, 0.25f);
        dmg = k * u->f54 / t->f56;
        dmg *= r;   /* `k * f54 / f56 * r` in one expression swaps the last mul.s operands */
    }
    a = t1f2_gval(u);
    b = t1f2_gval(t);
    dmg *= 10.0f * a / (a + b);
    switch (u->f7C) {
    case 0:
    case 1:
    case 2:
        dmg *= 2.0f;
        break;
    case 3:
        dmg *= 1.5f;
        break;
    case 5:
        dmg *= 0.75f;
        break;
    case 6:
        dmg *= 0.5f;
        break;
    }
    switch (t->f7C) {
    case 0: {
        u32 n;
        int v;
        f32 f;
        if (t->f52 * 2 >= t->f50) {
            dmg *= 0.1f;
        } else if (t->f52 * 4 >= t->f50) {
            dmg *= 0.075f;
        } else {
            dmg *= 0.05f;
        }
        n = D_004E2F84[0];
        v = side >= n ? 0 : D_004E2F88[side];
        f = (f32)(int)(v * n) / (f32)func_00182B70();
        if (!(f < 1.4f)) {
            dmg *= 0.4f;
        } else if (!(f < 1.0f)) {
            dmg *= 0.6f;
        } else if (!(f < 0.6f)) {
            dmg *= 0.8f;
        }
        break;
    }
    case 1:
    case 2:
        dmg *= 0.1f;
        break;
    case 3:
    case 4:
    case 5:
        dmg *= 0.2f;
        break;
    case 6:
        dmg *= 0.4f;
        break;
    }
    {
        f32 k = dmg * u->f58;
        func_001F2370(t, k * t->f5C, 1);
    }
    res = func_001F2180(t, &cnt);
    if (cnt > 0) {
        func_0017D360(u, t, cnt, res, 1);
    }
    z = !(res != 0);
    func_001F4880(u, t, z);
    if (res) {
        func_001DBC10((Unit88 *)t);
        func_001F5C10((Unit88 *)t);
    }
    return z;
}

/* the cheap distance max(dx, dz) + min(dx, dz) / 2 (|d| through vu0.h's fabs_bits) */
static inline f32 t1f2_len(T1F2XZ *a, T1F2XZ *b) {
    f32 dx = fabs_bits(a->x - b->x);
    f32 dz = fabs_bits(a->z - b->z);
    if (dx < dz) {
        return dz + 0.5f * dx;
    }
    return dx + 0.5f * dz;
}

//@ func_001F2CA0 0x1f2ca0
static void func_001F2CA0(T1F2U *u, T1F2XZ *t) {
    if (!(D_004E2F70[0] & 0x10000008)) {
        int now = D_004E2FAC[0];
                int dt = now - u->f6C;
                f32 step = dt * u->f24;
        T1F2XZ pos;
        T1F2XZ cur;
        int far;
        f32 d;
        f32 e;
        pos = *T1F2_POS(u);
        far = 0;
        cur = *(T1F2XZ *)&u->f30;
        d = t1f2_len(&cur, t);
        e = t1f2_len(&pos, t);
        if (!(e <= 10000.0f)) {
            far = 1;
            d *= 5000.0f / e;
        }
        if (!(func_0018C890(&cur, t) < 10000.0f)) {
            u->f20 = wrap_h(vu0Micro30(t->x - cur.x, t->z - cur.z));
        }
        if (d < step) {
            *(T1F2XZ *)&u->f30 = *t;
            far = 0;
        } else {
            f32 k = step / d;
            pos.x = cur.x + k * (t->x - cur.x);
            pos.z = cur.z + k * (t->z - cur.z);
            *(T1F2XZ *)&u->f30 = pos;
        }
        u->f84 |= 0x40;
        if (far) {
            u->f84 |= 0x80;
        } else {
            u->f84 &= ~0x80;
        }
    }
}

//@ func_001F2FE0 0x1f2fe0
static void func_001F2FE0(T1F2U *u) {
    UnitCell a;
        UnitCell c;
        T1F2XZ p;
        int go = 1;
    a.w = u->f40.w;
    if (a.w == u->f44.w) {
        T1F2Bool has = u->f18 != NULL;
        if (has) {
            *(u64 *)&p = *(u64 *)T1F2_POS(u->f18);
            func_001F2CA0(u, &p);
        } else {
            T1F2Bool z = u->f38.x != 0.0f;
            if (z) {
                *(u64 *)&p = *(u64 *)&u->f38;
                func_001F2CA0(u, &p);
            } else {
                has = u->f1C != NULL;
                if (has) {
                    *(u64 *)&p = *(u64 *)T1F2_POS(u->f1C);
                    func_001F2CA0(u, &p);
                }
            }
        }
    } else {
        T1F2Bool on = *(volatile u8 *)&u->f48.x != 0;
                if (on) {
                    p.x = (int)u->f48.x * 1000.0f + 500.0f;
                    p.z = (int)u->f48.z * 1000.0f + 500.0f;
            c.x = (s32)p.x / 5000;
            c.z = (s32)p.z / 5000;
            if (a.w == c.w || (u->f84 & 1) || func_00190890((u8 *)&a, 2) || func_001F9BB0((u8 *)&c, u)) {
                func_001F2CA0(u, &p);
            }
            go = 0;
        }
    }
    if (go) {
        u->f84 |= 0x10;
        u->f84 &= ~0x20;
    }
}

//@ func_001F3210 0x1f3210
static void func_001F3210(T1F2U *u) {
    UnitCell a;
    UnitCell c;
    UnitCell o;
    a.w = u->f40.w;
    c.w = u->f42.w;
    if (c.w == a.w) {
        u->f48.x = 0;
        u->f48.z = 0;
        return;
    }
    o.w = u->f48.w;
    func_001F9970((u8 *)&c, &o);
    u->f48.w = o.w;
}

//@ func_001F3270 0x1f3270
static void func_001F3270(T1F2U *u) {
    UnitCell a;
    UnitCell b;
    UnitCell g;
    a.w = u->f40.w;
    b.w = u->f42.w;
    g.w = u->f44.w;
    func_0018FA10((s8 *)&b, (s8 *)&a, (s8 *)&g, u->f70);
    if (g.w != b.w && !(u->f84 & 1) && !func_001F9BB0((u8 *)&b, u) && !func_00190890((u8 *)&a, 2)) {
        b.w = a.w;
    }
    u->f42.w = b.w;
}

//@ func_001F3320 0x1f3320
static void func_001F3320(T1F2U *u) {
    UnitCell c;
    T1F2Bool has = u->f18 != NULL;
    if (has && !(u->f84 & 0x80)) {
        c.w = u->f18->f40.w;
    } else {
        T1F2Bool go = u->f38.x != 0.0f;
        if (go) {
            T1F2XZ *p = &u->f38;
            c.x = (s32)p->x / 5000;
            c.z = (s32)p->z / 5000;
        } else {
            has = u->f1C != NULL;
            if (has) {
                c.w = u->f1C->f40.w;
            } else {
                u->f44.w = u->f40.w;
                return;
            }
        }
    }
    u->f44.w = c.w;
}

//@ func_001F3410 0x1f3410
static void func_001F3410(T1F2U *u, int go) {
    if (u->f84 & 0x10) {
        func_001F3320(u);
        u->f84 &= ~0x30;
    }
    if (!(u->f84 & 0x20)) {
        func_001F3270(u);
        func_001F3210(u);
        u->f84 |= 0x20;
    }
    if (go) {
        func_001F2FE0(u);
    }
    if (u->f46.w == u->f48.w) {
        u->f84 &= ~0x20;
        if (u->f40.w == u->f44.w && u->f7A != 3) {
            u->f84 |= 0x10;
        }
    }
}

//@ func_001F34F0 0x1f34f0
static int func_001F34F0(T1F2U *u, int force) {
    if (force || (u->flags & 0x20000) || t1f2_rand() % 10 == 7) {
        T1F2U *t = u->f18;
        T1F2U *n = func_001F51C0(u);
        if (n != t) {
            if (t) {
                func_001F4880(u, t, 0);
            }
            u->f18 = n;
            u->f84 |= 0x10;
        }
        if (n) {
            return 1;
        }
        u->f7A = 0;
    }
    return 0;
}

//@ func_001F35D0 0x1f35d0
static void func_001F35D0(T1F2U *u) {
    if (!(D_004E2F70[0] & 0x14000008)) {
        func_001DBC10((Unit88 *)u);
        func_001F5C10((Unit88 *)u);
    }
}

//@ func_001F3620 0x1f3620
static void func_001F3620(T1F2U *u) {
    T1F2U *t = u->f18;
    if (!func_001F7B40(u)) {
        if (t) {
            func_001F4880(u, t, 0);
            u->f18 = NULL;
            u->f84 |= 0x10;
        }
        u->f7A = 0;
        return;
    }
    if (!(t->flags & 0x20000)) {
        u->f7A = 1;
        func_001F4880(u, t, 0);
    }
}

//@ func_001F36C0 0x1f36c0
static void func_001F36C0(T1F2U *u) {
    T1F2U *t = u->f18;
    u32 fl = t->flags;
    if (fl & 0x8000) {
        if (fl & 0x10000) {
            u->f7A = 1;
            func_001F4880(u, t, 0);
            return;
        }
    } else if (fl & 0x20000) {
        u->f7A = 1;
        func_001F4880(u, t, 0);
        return;
    }
    if (!func_001F7B40(u)) {
        u->f7A = 0;
        func_001F4880(u, t, 0);
        u->f18 = NULL;
        u->f84 |= 0x10;
        return;
    }
    if (!func_001F7160(u, t)) {
        switch (u->f7D) {
        case 2:
        case 3:
            u->f18 = NULL;
            u->f84 |= 0x10;
            u->f7A = 0;
            break;
        default:
            u->f7A = 1;
            break;
        }
        func_001F4880(u, t, 0);
        return;
    }
    if (func_001F2780(u, t) && t1f2_rand() % 100 < 50 && !(t->flags & 0xC000)) {
        T1F2Bool has = t->f18 != NULL;
        if (has) {
            func_001F4880(t, t->f18, 0);
        }
        t->f18 = u;
        t->f84 |= 0x10;
        func_001F4880(t, u, 1);
    }
}

//@ func_001F3890 0x1f3890
static void func_001F3890(T1F2U *u, int go) {
    T1F2U *t;
    if ((u->f84 & 1) || !func_001F7B40(u)) {
        u->f7A = 0;
        t1f2_drop(u);
        return;
    }
    t = u->f18;
    if (func_001F7160(u, t)) {
        u->f7A = 2;
        func_001F4880(u, t, 1);
    } else {
        func_001F34F0(u, 0);
        func_001F3410(u, go);
    }
}

//@ func_001F3970 0x1f3970
static void func_001F3970(T1F2U *u, int go) {
    if (!(u->f84 & 1) && func_001F34F0(u, 1)) {
        u->f7A = 1;
        return;
    }
    t1f2_drop(u);
    {
        T1F2Bool has = u->f38.x != 0.0f;
        if (!has) {
            T1F2XZ p;
            UnitCell c;
            p = *T1F2_POS(u);
            c.x = (s32)p.x / 5000;
            c.z = (s32)p.z / 5000;
            if (func_00190890((u8 *)&c, 2)) {
                u8 *q = func_0021E060((u8 *)&c);
                if (q) {
                    p.x = (int)q[2] * 1000.0f + 500.0f;
                    p.z = (int)q[3] * 1000.0f + 500.0f;
                    u->f38 = p;
                    u->f84 |= 0x10;
                }
            }
        }
    }
    func_001F3410(u, go);
}

//@ func_001F3B30 0x1f3b30
static void func_001F3B30(T1F2U *u) {
    switch (u->f7A) {
    case 0:
        func_001F3970(u, 0);
        break;
    case 1:
        func_001F3890(u, 0);
        break;
    case 2:
        func_001F3620(u);
        break;
    case 3:
        func_001F3410(u, 0);
        break;
    }
}

//@ func_001F3BC0 0x1f3bc0
static void func_001F3BC0(T1F2U *u) {
    switch (u->f7A) {
    case 0:
        func_001F3970(u, 1);
        break;
    case 1:
        func_001F3890(u, 1);
        break;
    case 2:
        func_001F36C0(u);
        break;
    case 3:
        func_001F35D0(u);
        break;
    }
}

//@ func_001F3C50 0x1f3c50
static void func_001F3C50(T1F2U *u) {
    if (u->flags & 0x1800) {
        T1F2U *t = u->f1C;
        if (t && t1f2_unit_ok(t)) {
            u->f38 = *T1F2_POS(t);
            u->f84 |= 0x10;
            return;
        }
        func_001F6240((Unit88 *)u, 0);
        return;
    }
    if (!func_001F4C80(u)) {
        func_001F6240((Unit88 *)u, 0);
    }
}

//@ func_001F3D30 0x1f3d30
static void func_001F3D30(T1F2U *u) {
    T1F2Bool go = u->f38.x != 0.0f;
    if (!go) {
        func_001F6240((Unit88 *)u, 0);
    }
}

//@ func_001F3D70 0x1f3d70
static void func_001F3D70(T1F2U *u) {
    if (!func_001F7C30(u)) {
        u32 fl = u->flags;
        if (fl & 0x1800) {
            u->f1C = func_001F5480(u, fl & 0x800);
            u->f84 |= 0x10;
        } else {
            T1F2U *t = func_001F5480(u, 0);
            if (t) {
                u->f1C = t;
                u->f84 |= 0x10;
            } else {
                func_001F4C80(u);
            }
        }
    }
}

//@ func_001F3E00 0x1f3e00
static void func_001F3E00(T1F2U *u) {
    if (!func_001F7C30(u)) {
        u32 fl = u->flags;
        if (fl & 0x1800) {
            u->f1C = func_001F5620(u, fl & 0x800);
            u->f84 |= 0x10;
        } else {
            T1F2U *t = func_001F5620(u, 0);
            if (t) {
                u->f1C = t;
                u->f84 |= 0x10;
            } else {
                func_001F4C80(u);
            }
        }
    }
}

//@ func_001F3E90 0x1f3e90
static void func_001F3E90(T1F2U *u) {
    if (!func_001F7C30(u)) {
        if (u->flags & 0x1800) {
            u->f1C = func_001F5880(u);
            u->f84 |= 0x10;
        } else {
            func_001F4C80(u);
        }
    }
}

//@ func_001F3EF0 0x1f3ef0
static void func_001F3EF0(T1F2U *u) {
    switch (u->f7B) {
    case 0:
        func_001F3E90(u);
        break;
    case 1:
        func_001F3E00(u);
        break;
    case 2:
        func_001F3D70(u);
        break;
    case 3:
        func_001F3D30(u);
        break;
    case 4:
        break;
    case 5:
        func_001F3C50(u);
        break;
    }
}

//@ func_001F3F80 0x1f3f80
static void func_001F3F80(T1F2U *u) {
    UnitCell c;
    int k;
    func_001F3EF0(u);
    func_001F3BC0(u);
    c.w = u->f40.w;
    k = func_00190AE0((u8 *)&c, u->f79);
    if (k) {
        func_001F26F0(u, k);
    } else {
        u->f68 = 0;
    }
}

//@ func_001F3FE0 0x1f3fe0
static void func_001F3FE0(T1F2U *u) {
    func_001F3EF0(u);
    func_001F3B30(u);
    u->f68 = 0;
}

//@ func_001F4010 0x1f4010
void func_001F4010(T1F2U *u) {
    T1F2XZ p;
    UnitCell c;
    u->flags &= ~0x06000000;
    p = *T1F2_POS(u);
    c.x = (s32)p.x / 5000;
    c.z = (s32)p.z / 5000;
    if (func_00190890((u8 *)&c, 0x40) && !func_00190890((u8 *)&c, 0x1000000)) {
        u->flags |= 0x2000000;
    }
    if (!(D_004E2F70[0] & 4) && (func_00190890((u8 *)&c, 0x80) || func_00191070((u8 *)&c))) {
        u->flags |= 0x4000000;
    }
}

//@ func_001F4140 0x1f4140
void func_001F4140(void) {
    u32 n;
    u32 i;
    int done = 0;
    int t = func_00102330(0xBB80, func_001C32D0, &done);
    i = D_004FC484[0];
    for (n = 0; n < 0x184; n++) {
        T1F2U *u;
        if (done) {
            break;
        }
        u = &T1F2_UNIT[i];
        if (i < 0x183) {
            i++;
        } else {
            i = 0;
        }
        if (t1f2_unit_ok(u)) {
            u32 fl = u->flags;
            if (!(fl & 0x10C1B0)) {
                if (fl & 0x20000) {
                    func_001F3FE0(u);
                } else {
                    func_001F3F80(u);
                }
            } else if (fl & 0x40) {
                func_001F3FE0(u);
            }
            func_001F4010(u);
            u->f6C = D_004E2FAC[0];
        }
    }
    D_004FC484[0] = i;
    func_00102310(t);
}

//@ func_001F42B0 0x1f42b0
void func_001F42B0(Unit88 *u, int k, int on) {
    u32 m = 0;
    switch (k) {
    case 0:
        return;
    case 1:
        m |= 1;
        {
            T1F2Bool has = u->f18 != NULL;
            if (has) {
                func_001F4880((T1F2U *)u, (T1F2U *)u->f18, 0);
                u->f18 = NULL;
                u->f84 |= 0x10;
            }
        }
                if (u->f7A != 3) {
                    u->f7A = 0;
                }
        break;
    case 2:
        m |= 2;
        break;
    case 3:
        m |= 4;
        break;
    case 4:
        m |= 0x400;
        break;
    case 5:
        m |= 0x800;
        break;
    case 6:
        m |= 0x1000;
        break;
    case 7:
        m |= 0x2000;
        break;
    case 8:
        m |= 0x4000;
        break;
    case 9:
        m |= 0x8000;
        break;
    case 10:
        m |= 0x10000;
        break;
    case 11:
        if (u->f10 < 0x70) {
            T1F2Grp *g = T1F2_GRP(u->f10);
            if (on) {
                g->flags |= 4;
            } else {
                g->flags &= ~4;
            }
        }
        return;
    case 12:
        m |= 0x200;
        break;
    case 13:
        m |= 8;
        break;
    case 14:
        if (u->flags & 0x20000) {
            func_0015FB70(T1F2_E(u->f14)->f14, 0x97);
        }
        m |= 0x40000;
        break;
    case 15:
        m |= 0x80000;
        break;
    case 16:
        m |= 0x100000;
        break;
    default:
            return;
    }
    if (on) {
        u->f84 |= m;
    } else {
        u->f84 &= ~m;
    }
    if (u->flags & 0x400000) {
        func_001F63F0((T1F2U *)u);
    }
}

//@ func_001F44D0 0x1f44d0
int func_001F44D0(T1F2U *u, int a) {
    u32 fl;
    int r;
    if ((u->f84 & 0x2000) || ((fl = u->flags) & 0x1000000) || (D_004E2F70[0] & 8)) {
        r = 0;
    } else if (D_004E2F70[0] & 4) {
        if (a && (fl & 0x400)) {
            r = 50;
        } else {
            r = 2;
        }
    } else if (a) {
        if (fl & 0x200) {
            r = 300;
        } else if (fl & 0x400) {
            if ((u32)((UBaseRec *)u->f08 - D_004C7850[0]) < 40) {
                r = 200;
            } else {
                r = 100;
            }
        } else {
            r = 5;
        }
    } else {
        r = 2;
    }
    return r;
}

//@ func_001F45D0 0x1f45d0
f32 func_001F45D0(T1F2U *u, int k) {
    f32 b = D_004E2F9C[0];
    f32 f;
    if (u->flags & 0x800) {
        switch (k) {
        case 0:
        case 1:
            f = D_004E2FA0[0];
            break;
        case 2:
            f = D_004E2FA4[0];
            break;
        default:
            f = 0.9f;
            break;
        }
        b += 0.1f * (f32)D_004E2F94[0];
    } else {
        f = 0.9f;
    }
    switch (k) {
    case 0:
        return f + b;
    case 1:
    case 2:
        return f * b;
    }
    return f;
}

//@ func_001F46B0 0x1f46b0
int func_001F46B0(T1F2U *u, int a) {
    T1F2Base *b = a ? u->f08 : u->f0C;
    if (u->flags & 0x1B0) {
        return b->f0C;
    }
    {
        f32 f = func_001F45D0(u, 0);
        f *= 0.5f;
        return f * b->f0C;
    }
}

//@ func_001F4730 0x1f4730
static T1F2U *func_001F4730(T1F2U *u, T1F2U **l) {
    u32 i;
    T1F2U *r;
    T1F2XZ p;
    T1F2XZ q;
    f32 m;
    p = *T1F2_POS(u);
    r = NULL;
    m = 1.5625e10f;
    for (i = 0; i < 13; i++) {
        T1F2U *t = l[i];
        if (t) {
            f32 d;
            *(u64 *)&q = *(u64 *)T1F2_POS(t);
            d = func_0018C890(&p, &q);
            if (d < m) {
                m = d;
                r = t;
            }
        }
    }
    return r;
}

//@ func_001F4820 0x1f4820
static T1F2U *func_001F4820(T1F2U *u, T1F2Grp *g, int all) {
    if (all) {
        return g == NULL ? func_001F5880(u) : g->u[0];
    }
    return g == NULL ? NULL : func_001F4730(u, g->u);
}

//@ func_001F4880 0x1f4880
void func_001F4880(T1F2U *u, T1F2U *t, int on) {
    u32 k;
    if ((t->flags & 0x1800) && (k = t->f10) < 0x70) {
        T1F2Grp *g = T1F2_GRP(k);
        if (on) {
            u32 i;
            u32 s = 5;
            for (i = 0; i < 5; i++) {
                T1F2U *v = g->f34[i];
                if (v == u) {
                    return;
                }
                if (!v) {
                    s = i;
                }
            }
            if (s < 5) {
                g->f34[s] = u;
            }
        } else {
            u32 i;
            for (i = 0; i < 5; i++) {
                if (g->f34[i] == u) {
                    g->f34[i] = NULL;
                    return;
                }
            }
        }
    }
}

//@ func_001F4960 0x1f4960
int func_001F4960(T1F2U *u, T1F2U *v) {
    if (u->f7A == 2) {
        if (u->f18 == v) {
            return 1;
        }
        if ((u->flags & 0x20000) && (v->flags & 0x30)) {
            T1F2E *e = T1F2_E(u->f14);
            T1F2E *w = T1F2_E(v->f14);
            for (; e; e = e->f04) {
                if (e->f08 == w) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* does unit u fight group k - 1 if u fights a live member (or, for an officer, one entry of its
   chain targets the member's entry), or a live fighting member fights u the same way */
//@ func_001F4A20 0x1f4a20
int func_001F4A20(T1F2U *u, int k) {
    u32 i;
    T1F2E *me;
    T1F2Grp *g = T1F2_GRP(k);
    T1F2E *e;
    if (u->f7A == 2) {
        T1F2U *t = u->f18;
        u32 att = u->flags & 0x20000;
        for (i = 0; i < 13; i++) {
            T1F2U *v = g->u[i];
            if (v && t1f2_unit_ok(v)) {
                if (t == v) {
                    return 1;
                }
                if (att && (v->flags & 0x30)) {
                    me = T1F2_E(v->f14);
                    for (e = T1F2_E(u->f14); e; e = e->f04) {
                        if (e->f08 == me) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    if (u->flags & 0x30) {
        me = T1F2_E(u->f14);
    }
    for (i = 0; i < 13; i++) {
        T1F2U *v = g->u[i];
        if (v && t1f2_unit_ok(v) && v->f7A == 2) {
            if (v->f18 == u) {
                return 1;
            }
            if ((u->flags & 0x30) && (v->flags & 0x20000)) {
                for (e = T1F2_E(v->f14); e; e = e->f04) {
                    if (e->f08 == me) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

//@ func_001F4C80 0x1f4c80
static int func_001F4C80(T1F2U *u) {
    T1F2U *l = u->f00;
    T1F2Bool has;
    if (!l) {
        return 0;
    }
    if (!t1f2_unit_ok(l)) {
        if (l->flags & 0x800000) {
            u->f1C = func_001F5880(u);
            u->f84 |= 0x10;
            return 1;
        }
        return 0;
    }
    has = l->f1C != NULL;
        if (has) {
        u->f1C = l->f1C;
        u->f84 |= 0x10;
    }
    {
        T1F2Bool z = l->f38.x != 0.0f;
        if (z) {
            UnitCell c;
            UnitCell b;
            UnitCell o;
            UnitCell a;
            T1F2XZ p;
            if (u->f7B == 5) {
                c.w = l->f40.w;
                func_001F9970((u8 *)&c, &o);
                p.x = (int)o.x * 1000.0f + 500.0f;
                p.z = (int)o.z * 1000.0f + 500.0f;
            } else {
                p = l->f38;
            }
            a.x = (s32)p.x / 1000;
            a.z = (s32)p.z / 1000;
            o.w = u->f46.w;
            if (func_0018C8C0((u8 *)&o, (u8 *)&a) < 5) {
                u->f38 = *T1F2_POS(u);
                u->f84 |= 0x10;
            } else {
                b.x = (s32)p.x / 5000;
                b.z = (s32)p.z / 5000;
                func_001F9970((u8 *)&b, &o);
                if (a.w == o.w) {
                    func_001F9970((u8 *)&b, &o);
                }
                p.x = (int)o.x * 1000.0f + 500.0f;
                p.z = (int)o.z * 1000.0f + 500.0f;
                u->f38 = p;
                u->f84 |= 0x10;
            }
        }
    }
    return 1;
}

//@ func_001F4F70 0x1f4f70
T1F2U *func_001F4F70(T1F2U *u) {
    int side = u->f79;
    T1F2U *v;
    u32 i;
    u8 lv;
    u8 g;
    UnitCell c;
    if (!side) {
        return NULL;
    }
    g = u->f0C->f09;
    lv = u->f74;
    c = u->f40;
    for (v = &T1F2_UNIT[4], i = 4; i < 0x184; i++, v++) {
        if (u != v && t1f2_unit_ok(v) && (v->flags & 0x20000) && !(v->flags & 0xC000) && side == v->f79) {
            T1F2Base *b = v->f08;
            if (!(b->f28 & 0xFC) && g == v->f0C->f09 && !(v->flags & 4) && v->f7A != 3 &&
                c.w == v->f40.w) {
                int n = b->f1E * 2;
                n = n > 9 ? 9 : n;
                if (lv <= n - v->f74) {
                    int id = (UBaseRec *)b - D_004C7850[0];
                    if (id != 0x214 && id != 0x1E2 && id != 0x215 && id != 0x21D) {
                        return v;
                    }
                }
            }
        }
    }
    return NULL;
}

//@ func_001F5140 0x1f5140
static int func_001F5140(u8 *c, u16 *out, u8 k) {
    u16 *p;
    if (k < 3) {
        p = func_0021E010(c, k);
    } else {
        p = func_0021DFD0(c);
    }
    if (p) {
        *out = *p;
        return 1;
    }
    *out = *(u16 *)c;
    return 0;
}

/* The nearest enemy unit of u that it can attack: over all 0x184 units, a live free enemy that
   func_001F75A0(u, v) accepts; an officer (flags & 0x8000) or a unit with an officer entry
   (flags & 0x30) is returned at once; else of u's own kind the nearest by func_0018C890. Parked
   at 97.1% in batch 151 (r / i in swapped s-registers); matched by study 224 (docs/notes/
   batch224.md, member 3): the declarations side, i, v, r (i before v before r), v = T1F2_UNIT
   as its own statement after the position copy, r = NULL after a.z, the loop's init only
   `i = 0`. Applied in batch 223. */
//@ func_001F51C0 0x1f51c0
static T1F2U *func_001F51C0(T1F2U *u) {
    UnitCell a;
    UnitCell b;
    T1F2XZ p;
    T1F2XZ q;
    u8 side = u->f79;
    u32 i;
    T1F2U *v;
    T1F2U *r;
    f32 m;
    p = *T1F2_POS(u);
    v = T1F2_UNIT;
    a.x = (s32)p.x / 5000;
    a.z = (s32)p.z / 5000;
    r = NULL;
    m = 1.5625e10f;
    for (i = 0; i < 0x184; i++, v++) {
        if (t1f2_unit_ok(v) && side != v->f79 && !(v->flags & 0x100000) && t1f2_free(v) && func_001F75A0(u, v)) {
            if (v->flags & 0x8000) {
                return v;
            }
            if (v->flags & 0x30) {
                return v;
            }
            q = *T1F2_POS(v);
            b.x = (s32)q.x / 5000;
            b.z = (s32)q.z / 5000;
            if (a.w == b.w || func_001F9BB0((u8 *)&b, u)) {
                if ((u->flags & 0x20000) == (v->flags & 0x20000)) {
                    f32 d = func_0018C890(&p, &q);
                    if (d < m) {
                        m = d;
                        r = v;
                    }
                }
            }
        }
    }
    return r;
}

//@ func_001F5480 0x1f5480
static T1F2U *func_001F5480(T1F2U *u, int all) {
    T1F2Grp *r = NULL;
    u32 i;
    int m = 1;
    T1F2Grp *g = T1F2_GRP(0);
    u8 side = u->f79;
    for (i = 0; i < 0x70; i++, g++) {
        if (g->flags & 1) {
            T1F2U *l = g->u[0];
            if (t1f2_unit_ok(l) && side != l->f79 && t1f2_free(l) && !(l->flags & 0x30)) {
                int v;
                if (D_004E2F70[0] & 0xC) {
                    v = l->f79 == 0 ? 350 : 650;
                } else {
                    v = g->f4C;
                }
                if (m < v && func_001F75A0(u, l)) {
                    m = v;
                    r = g;
                }
            }
        }
    }
    return func_001F4820(u, r, all);
}

//@ func_001F5620 0x1f5620
static T1F2U *func_001F5620(T1F2U *u, int all) {
    T1F2Grp *r = NULL;
    u32 i;
    int m = 1000;
    T1F2Grp *g = T1F2_GRP(0);
    u8 side = u->f79;
    for (i = 0; i < 0x70; i++, g++) {
        if (g->flags & 1) {
            T1F2U *l = g->u[0];
            if (t1f2_unit_ok(l) && side != l->f79 && t1f2_free(l) && !(l->flags & 0x30)) {
                int v;
                if (D_004E2F70[0] & 0xC) {
                    v = l->f79 == 0 ? 350 : 650;
                } else {
                    v = g->f4C;
                }
                if (v < m && func_001F75A0(u, l)) {
                    m = v;
                    r = g;
                }
            }
        }
    }
    return func_001F4820(u, r, all);
}

//@ func_001F57C0 0x1f57c0
T1F2U *func_001F57C0(T1F2U *u) {
    Sc4C794C *const s = &D_004C794C;
    u32 i;
    u32 n = *s->p - 4;
    T1F2Rec *r = (T1F2Rec *)s->f4;
    for (i = 0; i < n; i++, r++) {
        if (r->f00 == 0x215) {
            u16 k = r->f14;
            T1F2Bool z = k != 0x184;
            if (z) {
                T1F2U *v = &T1F2_UNIT[k];
                if (t1f2_unit_ok(v)) {
                    u = v;
                    break;
                }
            }
        }
    }
    return u;
}

//@ func_001F5880 0x1f5880
static T1F2U *func_001F5880(T1F2U *u) {
    u8 side = u->f79;
    u32 n = D_004FC4A8[0];
    u32 i;
    T1F2U *v;
    for (i = 0; i < n; i++) {
        T1F2U *l = (T1F2U *)D_004E5BE0.list[i];
        T1F2U *t = l;
        if (t1f2_unit_ok(l) && side != l->f79) {
            if (l->flags & 0x30) {
                t = func_001F57C0(l);
            }
            if (t1f2_free(t)) {
                return t;
            }
        }
    }
    for (v = &T1F2_UNIT[4], i = 4; i < 0x184; i++, v++) {
        if (t1f2_unit_ok(v) && side != v->f79 && t1f2_free(v)) {
            return v;
        }
    }
    v = T1F2_UNIT;
        if (side != D_004E5C59[0]) {
            return v;
        }
        if (D_004E2F70[0] & 2) {
            v = &T1F2_UNIT[1];
            if (side != v->f79) {
                return v;
            }
        }
        return NULL;
}

//@ func_001F5A90 0x1f5a90
void func_001F5A90(T1F2U *u) {
    T1F2Grp *g;
    T1F2W *w;
    u32 fl = u->flags;
    if ((fl & 2) && (fl & 8)) {
        w = u->f04;
        if (w) {
            T1F2Bool busy = w->f18 != 0;
            if (!busy) {
                T1F2Base *b = u->f08;
                u->flags = fl & ~6;
                u->flags |= 0x1000000;
                u->f7A = 0;
                u->f4E = MAX(u->f4C, 0);
                u->f52 = MAX(u->f50, 0);
                t1f2_set74(u, (D_004E2F70[0] & 8) ? (D_004E2DC8[0] == 0 ? b->f1E : 0) : b->f1E);
                u->f4A = 0x184;
                u->f6C = D_004E2FAC[0];
                g = func_001DCBA0(1);
                if (g) {
                    func_001C1E70(w, u, g);
                    func_001F9FC0(u);
                    if (u->f84 & 0x10000) {
                        g->f58 |= 1;
                        g->f58 |= 2;
                    }
                }
            }
        }
    }
}

//@ func_001F5C10 0x1f5c10
void func_001F5C10(Unit88 *arg) {
    T1F2U *u = (T1F2U *)arg;
    if (u->flags & 0x400000) {
        u->flags |= 6;
        func_001F63F0(u);
        return;
    }
    func_001F9EC0(u);
    if (u->flags & 0x20000) {
        func_001C02B0(u);
    }
    if (u->flags & 8) {
        u->flags |= 6;
    } else {
        if (!(u->flags & 0x200000)) {
            int *p = &D_004FC4CC[u->f79];
            if (*p > 0) {
                (*p)--;
            }
        }
        u->f84 = 0;
        u->flags = 0;
    }
    t1f2_drop(u);
}

//@ func_001F5D00 0x1f5d00
void func_001F5D00(int side) {
    u32 i;
    T1F2U *u;
    for (i = 4, u = &T1F2_UNIT[4]; i < 0x184; i++, u++) {
        if (t1f2_unit_ok(u)) {
            if (side) {
                if (u->f79 != 0) {
                    continue;
                }
            } else if (u->f79 == 0) {
                continue;
            }
            func_001F5DC0((Unit88 *)u);
        }
    }
}

//@ func_001F5DC0 0x1f5dc0
void func_001F5DC0(Unit88 *arg) {
    T1F2U *u = (T1F2U *)arg;
    if (!(D_004E2F70[0] & 0xC) && u->f7A != 3) {
        UnitCell c;
        UnitCell o;
        T1F2XZ p;
        if (u->flags & 0x400000) {
            u->flags |= 6;
            func_001F63F0(u);
            return;
        }
        u->f7A = 3;
        func_001F6240((Unit88 *)u, 0);
        func_001F5140((u8 *)&u->f40, &c.w, 3);
        func_001F9970((u8 *)&c, &o);
        p.x = (int)o.x * 1000.0f + 500.0f;
        p.z = (int)o.z * 1000.0f + 500.0f;
        u->f38 = p;
        u->f84 |= 0x10;
        u->f44.w = c.w;
        t1f2_drop(u);
        u->f84 &= ~0x200;
    }
}
