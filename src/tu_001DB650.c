/* tu_001DB650 -- 0x1DB650-0x1DD9B0 (31 functions, 0x2360 bytes). Staging file (batch 112).
   The unit groups ("squads") of the battle: Big4E5BE0.grp[0x70] (types.h Rec6C, 0x6C each, at
   D_004E5BE0 + 0xCE20 = D_004F2A00), each a list of up to 13 Unit88 slots of D_004E5BE0.unit
   (u[0] = the leader). The 13-member wrappers 0x1DC040-0x1DC640 apply one sc_ctrl unit setter of
   tu_001F2180 / tu_001F5F00 (func_001F42B0 ... func_001F6A10) to every member (sc_ctrl.c calls
   them when a script command targets a unit that is in a group); 0x1DB920 / 0x1DBA80 change the
   groups' value f48 (clamped 1..1000) and post a message (func_002484A0); 0x1DBC10 takes a unit
   out of its group and hands the members to another group (0x1DB650 finds one) or to a new one;
   0x1DC960 / 0x1DCC30 pick a group to send towards the players (0x1DC6A0 picks the cell);
   0x1DD720 is the per-frame update of all groups (0x1DD460 contacts, 0x1DD0D0 / 0x1DCF10
   messages). The unit owns no data: everything is in types.h's blocks (D_004E5BE0, D_004DEAB0
   words, Chara D_00484350).
   Functions tagged "//@ name 0xADDR"; promote.py placeholders for the asm ones. */

#include "common.h"
#include "types.h"          /* Unit88 / Rec6C / Big4E5BE0 D_004E5BE0, Chara D_00484350, QVec, D_004E2F70 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0Distance2 */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "Field.h"          /* func_0018FA80 */

/* ---- types ---- */

/* a cell (x, z) of the battle map, copied as one halfword (Field.h's cells are u16 too) */
typedef union {
    u16 w;
    struct {
        u8 x;
        u8 z;
    };
} TdbCell;

/* func_00191510's x / z pair (tu_00300360.c's T302XZ) */
typedef struct {
    f32 x;
    f32 z;
} TdbXZ;

/* the object at Unit88 + 4 (byte 0xF = its level) */
typedef struct {
    u8 pad0[0xF];
    u8 fF;              /* 0x0F */
} TdbF04;

/* a unit slot (types.h Unit88, 0x88) with the members this unit reads that Unit88 lacks */
typedef struct TdbUnit {
    struct TdbUnit *f00;    /* 0x00 the group leader (set when the unit joins a group) */
    TdbF04 *f04;            /* 0x04 */
    UBaseRec *info;         /* 0x08 record of the sc_ubase table D_004C7850 */
    u8 pad0C[4];
    u32 f10;                /* 0x10 group index (Big4E5BE0.grp), 0x70 = none */
    u32 f14;                /* 0x14 index into Big4E5BE0.e */
    struct TdbUnit *f18;    /* 0x18 the unit it fights */
    struct TdbUnit *f1C;    /* 0x1C target unit */
    u8 pad20[4];
    f32 f24;                /* 0x24 clamped to 1..20 */
    f32 f28[2];             /* 0x28 */
    f32 f30[2];             /* 0x30 */
    u64 f38;                /* 0x38 copied with ld / sd */
    TdbCell f40;            /* 0x40 cell */
    u8 pad42[2];
    u16 f44;                /* 0x44 */
    u8 pad46[0x4E - 0x46];
    s16 f4E;                /* 0x4E */
    s16 f50;                /* 0x50 */
    s16 f52;                /* 0x52 */
    u8 pad54[4];
    f32 f58;                /* 0x58 */
    f32 f5C;                /* 0x5C */
    u8 pad60[0x74 - 0x60];
    u8 f74;                 /* 0x74 */
    u8 pad75[0x79 - 0x75];
    u8 f79;                 /* 0x79 side */
    u8 f7A;                 /* 0x7A state (2 = fighting, 3 = ...) */
    u8 f7B;                 /* 0x7B */
    u8 f7C;                 /* 0x7C */
    u8 pad7D;
    u8 f7E;                 /* 0x7E */
    u8 pad7F;
    u32 flags;              /* 0x80 */
    u32 f84;                /* 0x84 */
} TdbUnit;

/* a group (types.h Rec6C, 0x6C) */
typedef struct {
    TdbUnit *u[13];     /* 0x00 members, u[0] = leader */
    TdbUnit *f34[5];    /* 0x34 */
    int f48;            /* 0x48 value, 1..1000 */
    int f4C;            /* 0x4C */
    int f50;            /* 0x50 countdown */
    u8 pad54[4];
    u32 bits[4];        /* 0x58 one bit per group (0x70) */
    u32 flags;          /* 0x68 bit 0: used */
} TdbGrp;

/* the object at TdbE + 8 (flag word at 0xB8) */
typedef struct {
    u8 pad0[0xB8];
    u32 fB8;            /* 0xB8 */
} TdbE08;

/* an entry of Big4E5BE0.e (types.h Obj4F5940, 0xC0); e[0] / e[1] are the players */
typedef struct TdbE {
    u8 pad00[4];
    struct TdbE *f04;   /* 0x04 next */
    TdbE08 *f08;        /* 0x08 */
    u8 pad0C[8];
    Chara *f14;         /* 0x14 */
    u8 pad18[0xC0 - 0x18];
} TdbE;

/* the unit's enum, a boolean: a 0 / 1 select assigned to it keeps its two arms (not
   if-converted: func_001DBA80, func_001DD380), and a test stored in it is materialised before
   the branch (`sltu; beqz`: func_001DD380) */
typedef enum { TDB_FALSE, TDB_TRUE } TdbBool;

#define TDB_GRP(k)  ((TdbGrp *)&D_004E5BE0.grp[k])
#define TDB_UNITS   ((TdbUnit *)D_004E5BE0.unit)
#define TDB_E(k)    ((TdbE *)&D_004E5BE0.e[k])
/* e[k].f14 as a direct member of the global (constant k: the offset folds into %lo; types.h's
   Obj4F5940 is opaque, the promotion can give it the member) */
#define TDB_ECHARA(k) (*(Chara **)&D_004E5BE0.e[k].data[0x14])

/* ---- data (all extern) ---- */

extern int D_004CA8C0[];        /* .bss, = 1 when a group value changed (sc_ctrl.c) */
extern int D_004E2F94[];        /* game state word (sc_ctrl.c) */

/* the current id table (sc_ctrl.c's Sc4C794C) */
typedef struct {
    int *p;
    u8 *f4;
    int pad[6];
} Tdb4C794C;
extern Tdb4C794C D_004C794C;

/* ---- functions of other units ---- */

void func_002484A0(u16 *m, int a, int b);                   /* post a message (asm; sc_ctrl.c) */
int func_0018C8C0(u8 *a, u8 *b);                            /* tu_0018C480 (asm): cell distance */
void func_00190F10(QVec *out, u32 k);                       /* tu_00190F10 (asm) */
u32 func_00190F40(void);                                    /* tu_00190F10 (asm) */
void func_00191510(TdbXZ *d, QVec *pos);                    /* Stage (asm) */
u16 *func_0021E010(u8 *c, u8 k);                            /* tu_0021DBE0.c */
void func_001C1E70(void *a, TdbUnit *u, TdbGrp *g);         /* tu_001BF8E0 (asm): join a group */
void func_001F4880(TdbUnit *u, TdbUnit *t, int a);          /* tu_001F2180 (asm) */
void func_001F42B0(TdbUnit *u, int a, int b);               /* tu_001F2180 (asm; sc_ctrl.c) */
void func_001F5C10(TdbUnit *u);
void func_001F5DC0(TdbUnit *u);
void func_001F5F00(TdbUnit *u, int a);                      /* sc_ctrl.c: (Unit88 *, u8) */
void func_001F5FA0(TdbUnit *u, int a);                      /* sc_ctrl.c: (Unit88 *, u8) */
void func_001F6240(TdbUnit *u, int a);                      /* sc_ctrl.c: (Unit88 *, u8) */
void func_001F6470(TdbUnit *u);
void func_001F64D0(TdbUnit *u);
void func_001F6560(TdbUnit *u, int a);
void func_001F6660(TdbUnit *u, int a);
void func_001F6760(TdbUnit *u, int a);
void func_001F6A10(TdbUnit *u, int a, int b, int c);

/* ---- helpers ---- */

/* sc_ctrl.c's sc_unit_ok: active and none of 0xC40002 */
static inline int tdb_unit_ok(TdbUnit *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* the game's LCG on the scratchpad seed (sc_ctrl.c's sc_rand) */
static inline u32 tdb_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

static inline float tdb_fmin(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline float tdb_fmax(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

#define TDB_MIN(a, b) ((a) > (b) ? (b) : (a))
#define TDB_MAX(a, b) ((a) > (b) ? (a) : (b))

/* ---- code ---- */

/* the number of members of a group: the do-while with the chained zero init `i = n = 0` gives
   the original's unfolded pointer set-up (`sll v0, i, 2; addu a0, g, v0`) with no guard */
static inline int tdb_count(TdbGrp *g) {
    u32 i;
    int n;
    i = n = 0;
    do {
        if (g->u[i]) {
            n++;
        }
    } while (++i < 13);
    return n;
}

/* the member cap of a leader's group: f->fF * num / den, at most 9; 7 without f */
static inline int tdb_cap(TdbF04 *f, int num, int den) {
    if (f) {
        return TDB_MIN(f->fF * num / den, 9);
    }
    return 7;
}

//@ func_001DB650 0x1DB650
TdbGrp *func_001DB650(TdbGrp *self, TdbUnit *u, u32 *out) {
    TdbCell c;
    TdbCell d;
    u8 x0, x1, z0, z1;
    u8 side;
    u32 k;
    TdbGrp *g;
    TdbGrp *best;
    TdbUnit *l;
    c.w = u->f40.w;
    x0 = c.x > 0 ? c.x - 1 : 0;
    x1 = c.x + 1;
    z0 = c.z > 0 ? c.z - 1 : 0;
    z1 = c.z + 1;
    side = u->f79;
    for (g = TDB_GRP(4), best = NULL, k = 4; k < 0x70; k++, g++) {
        if (!(g->flags & 1)) {
            continue;
        }
        if (g == self) {
            continue;
        }
        l = g->u[0];
        if (!tdb_unit_ok(l)) {
            continue;
        }
        if (l->flags & 0xC000) {
            continue;
        }
        if (side != l->f79) {
            continue;
        }
        if (l->f7A == 3) {
            continue;
        }
        d.w = l->f40.w;
        if (d.x < x0) {
            continue;
        }
        if (x1 < d.x) {
            continue;
        }
        if (d.z < z0) {
            continue;
        }
        if (z1 < d.z) {
            continue;
        }
        if (func_0018FA80((s8 *)&c, (s8 *)&d, 0) < 5) {
            u32 n;
            int lim;
            TdbF04 *f = l->f04;
            n = tdb_count(g) - 1;
            lim = tdb_cap(f, 6, 5);
            if (l->flags & 0x800) {
                if (n >= lim) {
                    continue;
                }
                *out = lim - n;
            } else {
                if (n < lim && !best) {
                    *out = lim - n;
                    best = g;
                }
                continue;
            }
            return g;
        }
    }
    if (best) {
        return best;
    }
    best = NULL;
    return best;
}

//@ func_001DB920 0x1DB920
void func_001DB920(int side, int pct, int d) {
    u16 m[3];
    u32 k;
    TdbGrp *g;
    if (D_004E2F70[0] & 8) {
        return;
    }
    for (g = TDB_GRP(0), k = 0; k < 0x70; k++, g++) {
        TdbUnit *l;
        int t;
        if (!(g->flags & 1)) {
            continue;
        }
        l = g->u[0];
        if (!tdb_unit_ok(l)) {
            continue;
        }
        if (l->flags & 0x1180) {
            continue;
        }
        if (side != l->f79) {
            continue;
        }
        if (pct) {
            d = pct * g->f48 / 100;
        }
        t = g->f48 + d;
        g->f48 = TDB_MAX(TDB_MIN(t, 1000), 1);
    }
    D_004CA8C0[0] = 1;
    m[0] = 5;
    m[1] = side;
    m[2] = d > 0;
    func_002484A0(m, 1, 0);
}

//@ func_001DBA80 0x1DBA80
void func_001DBA80(TdbGrp *g, int d, int notify) {
    u16 m[3];
    u32 fl;
    int old;
    int t;
    if (D_004E2F70[0] & 8) {
        return;
    }
    fl = g->u[0]->flags;
    if (fl & 0x1000) {
        return;
    }
    if (fl & 0x180) {
        TdbBool k;  /* the enum keeps the two arms (not if-converted) */
        if (fl & 0x80) {
            k = 0;
        } else {
            k = 1;
        }
        g = TDB_GRP(k);
    }
    old = g->f48 / 100;
    t = g->f48 + d;
    g->f48 = TDB_MAX(TDB_MIN(t, 1000), 1);
    D_004CA8C0[0] = 1;
    if (notify) {
        int now = g->f48 / 100;
        if (old != now) {
            m[0] = 6;
            m[1] = g - TDB_GRP(0);
            m[2] = old < now;
            func_002484A0(m, 1, 0);
        }
    }
}

//@ func_001DBBF0 0x1DBBF0
void func_001DBBF0(TdbGrp *g) {
    g->bits[0] = 0;
    g->bits[1] = 0;
    g->bits[2] = 0;
    g->bits[3] = 0;
}

/* take u out of the member list of g */
static inline void tdb_leave(TdbGrp *g, TdbUnit *u) {
    u32 j;
    for (j = 0; j < 13; j++) {
        if (g->u[j] == u) {
            g->u[j] = NULL;
            break;
        }
    }
    u->f10 = 0x70;
}

/* func_001DBC10: NON-MATCHING (97.4% (/44 magic scheduling, one nop)), best attempt in nonmatching/tu_001DB650/func_001DBC10.c */
INCLUDE_ASM("asm/nonmatchings/tu_001DB650", func_001DBC10);

//@ func_001DC040 0x1DC040
void func_001DC040(TdbGrp *g, int on) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            if (on) {
                func_001F64D0(g->u[i]);
            } else {
                func_001F6470(g->u[i]);
            }
        }
    }
}

//@ func_001DC0C0 0x1DC0C0
void func_001DC0C0(TdbGrp *g, int a, int b, int c) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F6A10(g->u[i], a, b, c);
        }
    }
}

//@ func_001DC140 0x1DC140
void func_001DC140(TdbGrp *g, int a, int b) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F42B0(g->u[i], a, b);
        }
    }
}

//@ func_001DC1B0 0x1DC1B0
void func_001DC1B0(TdbGrp *g, f32 v) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            g->u[i]->f24 = tdb_fmax(tdb_fmin(v, 20.0f), 1.0f);
        }
    }
}

//@ func_001DC200 0x1DC200
void func_001DC200(TdbGrp *g, int a) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F6560(g->u[i], a);
        }
    }
}

//@ func_001DC260 0x1DC260
void func_001DC260(TdbGrp *g, int a) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F6660(g->u[i], a);
        }
    }
}

//@ func_001DC2C0 0x1DC2C0
void func_001DC2C0(TdbGrp *g, int a) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F6760(g->u[i], a);
        }
    }
}

//@ func_001DC320 0x1DC320
void func_001DC320(TdbGrp *g, u64 *pt, u16 *v) {
    u32 i;
    for (i = 0; i < 13; i++) {
        TdbUnit *u = g->u[i];
        if (u) {
            u->f38 = *pt;
            u->f84 |= 0x10;
            u->f44 = *v;
        }
    }
}

//@ func_001DC370 0x1DC370
void func_001DC370(TdbGrp *g, TdbUnit *t) {
    u32 i;
    for (i = 0; i < 13; i++) {
        TdbUnit *u = g->u[i];
        if (u) {
            u->f1C = t;
            u->f84 |= 0x10;
        }
    }
}

//@ func_001DC3B0 0x1DC3B0
void func_001DC3B0(TdbGrp *g) {
    u32 i;
    for (i = 0; i < 13; i++) {
        TdbUnit *u = g->u[i];
        if (u) {
            tdb_leave(g, u);
            func_001F5C10(u);
        }
    }
    g->flags = 0;
}

//@ func_001DC460 0x1DC460
void func_001DC460(TdbGrp *g) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F5DC0(g->u[i]);
        }
    }
}

//@ func_001DC4C0 0x1DC4C0
void func_001DC4C0(TdbGrp *g, int a) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F5F00(g->u[i], a);
        }
    }
}

//@ func_001DC520 0x1DC520
void func_001DC520(TdbGrp *g, int a) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F5FA0(g->u[i], a);
            g->flags &= ~2;
        }
    }
}

//@ func_001DC5A0 0x1DC5A0
void func_001DC5A0(TdbGrp *g, int a) {
    f32 v = 0.01f * a;
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            g->u[i]->f5C = v;
        }
    }
}

//@ func_001DC5F0 0x1DC5F0
void func_001DC5F0(TdbGrp *g, int a) {
    f32 v = 0.01f * a;
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            g->u[i]->f58 = v;
        }
    }
}

//@ func_001DC640 0x1DC640
void func_001DC640(TdbGrp *g, int a) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (g->u[i]) {
            func_001F6240(g->u[i], a);
        }
    }
}

/* the cell of a world position (5000 units per cell) */
#define TDB_CELL(c, px, pz) ((c).x = (int)(px) / 5000, (c).z = (int)(pz) / 5000)

//@ func_001DC6A0 0x1DC6A0
int func_001DC6A0(TdbCell *out, TdbCell *p1, TdbCell *p2, TdbUnit *l, int side) {
    TdbCell c;
    TdbXZ xz;
    u32 n;
    u32 j;
    u32 k;
    if (D_004E2F70[0] & 4) {
        n = func_00190F40();
        n = n > 2 ? n - 2 : 0;
        if (n) {
            k = n ? tdb_rand() % n : 0;
            for (j = 0; j < n; j++) {
                QVec q;
                func_00190F10(&q, k + 2);
                func_00191510(&xz, &q);
                TDB_CELL(c, xz.x, xz.z);
                if (func_0018FA80((s8 *)&c, (s8 *)p1, 0) >= 4) {
                    break;
                }
                k++;
                if (k >= n) {
                    k = 0;
                }
            }
        }
        if (!n || j >= n) {
            QVec q2;
            func_00190F10(&q2, 1);
            func_00191510(&xz, &q2);
            TDB_CELL(c, xz.x, xz.z);
            if (func_0018FA80((s8 *)&c, (s8 *)p1, 0) < 4) {
                return 0;
            }
        }
    } else {
        u16 *p = func_0021E010((u8 *)&l->f40, side);
        if (!p) {
            return 0;
        }
        c.w = *p;
        if (func_0018FA80((s8 *)&c, (s8 *)p1, 0) == 0xFFF) {
            if (!(D_004E2F70[0] & 2) || func_0018FA80((s8 *)&c, (s8 *)p2, 0) == 0xFFF) {
                return 0;
            }
        }
    }
    out->w = c.w;
    return 1;
}

//@ func_001DC960 0x1DC960
TdbGrp *func_001DC960(TdbCell *out, int side) {
    TdbCell p1;
    TdbCell p2;
    TdbCell c;
    u32 s;
    u32 k;
    TDB_CELL(p1, D_00484350[0].f40.x, D_00484350[0].f40.z);
    if (D_004E2F70[0] & 2) {
        TDB_CELL(p2, D_00484350[1].f40.x, D_00484350[1].f40.z);
    }
    s = tdb_rand() % 0x70;
    for (k = 0; k < 0x70; k++) {
        TdbGrp *g = TDB_GRP((s + k) % 0x70);
        TdbUnit *l;
        if (!(g->flags & 1)) {
            continue;
        }
        l = g->u[0];
        if (!tdb_unit_ok(l)) {
            continue;
        }
        if (l->flags & 0xC1B0) {
            continue;
        }
        if (l->f84 & 0x400) {
            continue;
        }
        if (side != l->f79) {
            continue;
        }
        if (l->f7A == 3) {
            continue;
        }
        if (func_001DC6A0(&c, &p1, &p2, l, side)) {
            out->w = c.w;
            return g;
        }
    }
    return NULL;
}

//@ func_001DCBA0 0x1DCBA0
TdbGrp *func_001DCBA0(int first) {
    u32 k;
    TdbGrp *g;
    if (first) {
        k = 4;
    } else {
        k = *D_004C794C.p;
    }
    for (g = TDB_GRP(k); k < 0x70; k++, g++) {
        if (!(g->flags & 1)) {
            return g;
        }
    }
    return NULL;
}

//@ func_001DCC30 0x1DCC30
TdbGrp *func_001DCC30(TdbCell *io, int side) {
    TdbCell c;
    TdbCell bc;
    TdbCell p1;
    TdbCell p2;
    u32 k;
    int bv;
    TdbGrp *g;
    TdbGrp *best;
    TDB_CELL(p1, D_00484350[0].f40.x, D_00484350[0].f40.z);
    if (D_004E2F70[0] & 2) {
        TDB_CELL(p2, D_00484350[1].f40.x, D_00484350[1].f40.z);
    }
    bc.w = io->w;
    best = NULL;
    bv = 0;
    for (g = TDB_GRP(4), k = 4; k < 0x70; k++, g++) {
        TdbUnit *l;
        TdbF04 *f;
        int n;
        int lim;
        int lv;
        int v;
        if (!(g->flags & 1)) {
            continue;
        }
        l = g->u[0];
        if (!tdb_unit_ok(l) && !(l->flags & 0x800000)) {
            continue;
        }
        if (l->flags & 0xC000) {
            continue;
        }
        if (l->f84 & 0x400) {
            continue;
        }
        if (side != l->f79) {
            continue;
        }
        if (l->f7A == 3) {
            continue;
        }
        f = l->f04;
        n = tdb_count(g);
        if (f) {
            lv = f->fF;
            lim = TDB_MIN(lv * 3 / 2, 9);
        } else {
            lv = 1;
            lim = 7;
        }
        if (n - 1 > lim) {
            continue;
        }
        v = lv * 100 / n;
        if (bv < v && func_001DC6A0(&c, &p1, &p2, l, side)) {
            bc.w = c.w;
            bv = v;
            best = g;
        }
    }
    io->w = bc.w;
    return best;
}

/* the position of an e[] entry's chara: the record pointer passed in keeps &e[k] apart from
   the member offset (formed in the caller, 0xFD60 + 0x14 fold into one constant) */
static inline QVec *tdb_epos(TdbE *e) {
    return &e->f14->f40;
}

//@ func_001DCF10 0x1DCF10
void func_001DCF10(TdbGrp *g, TdbUnit *u) {
    u16 m[3];
    QVec *pos = tdb_epos(TDB_E(u->f14));
    if (vu0Distance2(pos, &TDB_ECHARA(0)->f40) <= 1000000.0f) {
        g->flags |= 4;
        m[0] = 0xF;
        m[1] = 0;
        m[2] = u - TDB_UNITS;
        func_002484A0(m, 3, 0);
        return;
    }
    if (D_004E2F70[0] & 2) {
        if (vu0Distance2(pos, &TDB_ECHARA(1)->f40) <= 1000000.0f) {
            g->flags |= 4;
            m[0] = 0xF;
            m[1] = 1;
            m[2] = u - TDB_UNITS;
            func_002484A0(m, 3, 0);
        }
    }
}

/* a group's strength: by side in the 0xC game modes, else f4C */
static inline int tdb_power(TdbGrp *g, u32 mode) {
    if (mode) {
        return g->u[0]->f79 == 0 ? 350 : 650;
    }
    return g->f4C;
}

/* func_001DD0D0: NON-MATCHING (82.9% (parameters coloured first)), best attempt in nonmatching/tu_001DB650/func_001DD0D0.c */
INCLUDE_ASM("asm/nonmatchings/tu_001DB650", func_001DD0D0);
void func_001DD0D0(TdbGrp *g, TdbUnit *l);

//@ func_001DD380 0x1DD380
int func_001DD380(TdbUnit *u, TdbUnit *t) {
    u32 fl = t->flags;
    TdbE *e;
    if (fl & 0x30) {
        TdbBool r;
        if (fl & 0x10) {
            r = 0;
        } else {
            r = 1;
        }
        return r;
    }
    fl = u->flags;
    if ((fl & 0x20000) && !(fl & 4)) {
        for (e = TDB_E(u->f14); e; e = e->f04) {
            TdbBool has = e->f08 != NULL;
            if (has) {
                u32 b = e->f08->fB8;
                if (b & 0xC) {
                    TdbBool r;
                    if (b & 4) {
                        r = 0;
                    } else {
                        r = 1;
                    }
                    return r;
                }
            }
        }
    }
    return 2;
}

//@ func_001DD460 0x1DD460
void func_001DD460(TdbGrp *g, int unused) {
    u16 m[3];
    u32 idx = g - TDB_GRP(0);
    u32 bit = 1 << (idx & 0x1F);
    u32 i;
    for (i = 0; i < 13; i++) {
        TdbUnit *u = g->u[i];
        TdbUnit *t;
        u32 k;
        if (!u) {
            continue;
        }
        if (!tdb_unit_ok(u)) {
            continue;
        }
        if (u->f7A != 2) {
            continue;
        }
        t = u->f18;
        {
            TdbBool has = t != NULL;
            if (!has) {
                continue;
            }
        }
        if (i == 0 && !(u->f84 & 0x10000)) {
            int r = func_001DD380(u, t);
            if (r < 2) {
                if ((u32)(u->info - D_004C7850[0]) < 0x28) {
                    m[0] = 0x13;
                    m[1] = r;
                    m[2] = u - TDB_UNITS;
                    func_002484A0(m, 4, 0);
                } else if (u->flags & 0x400) {
                    m[0] = 0x10;
                    m[1] = u - TDB_UNITS;
                    func_002484A0(m, 4, 0);
                }
                u->f84 |= 0x10000;
            }
        }
        if (t->flags & 0x2180) {
            continue;
        }
        k = t->f10;
        if (k < 0x70) {
            TdbGrp *h = TDB_GRP(k);
            if (!(g->bits[k >> 5] & (1 << (k & 0x1F)))) {
                g->bits[k >> 5] |= 1 << (k & 0x1F);
                h->bits[idx >> 5] |= bit;
            }
        }
    }
}

/* count a group's timer down: 1 when it has run out */
static inline int tdb_tick(TdbGrp *g) {
    if (g->f50 > 0) {
        g->f50--;
        return 0;
    }
    return 1;
}

//@ func_001DD720 0x1DD720
void func_001DD720(void) {
    u32 k;
    TdbGrp *g;
    int early;
    if (D_004E2F70[0] & 0x10000000) {
        return;
    }
    early = D_004E2FAC[0] < 600;
    for (g = TDB_GRP(0), k = 0; k < 0x70; k++, g++) {
        TdbUnit *l;
        u8 side;
        if (!(g->flags & 1)) {
            continue;
        }
        l = g->u[0];
        if (!l) {
            continue;
        }
        if (!(l->flags & 8)) {
            continue;
        }
        side = l->f79;
        if (!(l->flags & 0x4001B0)) {
            func_001DD460(g, early);
        }
        if (tdb_unit_ok(l) && !(l->flags & 0x1B0) && side == 0 && (l->flags & 0x800)) {
            if (tdb_tick(g)) {
                func_001DD0D0(g, l);
            }
        }
        if ((g->flags & 2) && !(g->flags & 4) && (l->flags & 0x20000) && (l->flags & 0x400)) {
            func_001DCF10(g, l);
        }
        if (g->flags & 8) {
            if (tdb_tick(g)) {
                func_001DC040(g, 0);
                g->flags &= ~8;
            }
        }
    }
}

//@ func_001DD930 0x1DD930
void func_001DD930(TdbGrp *g) {
    u32 i;
    for (i = 0; i < 13; i++) {
        g->u[i] = NULL;
    }
    g->f34[0] = NULL;
    g->f34[1] = NULL;
    g->f34[2] = NULL;
    g->f34[3] = NULL;
    g->f34[4] = NULL;
    g->f50 = 0;
    func_001DBBF0(g);
    g->flags = 0;
}
