/* func_001DBC10 - NON-MATCHING (batch 112; promoted in batch 113): 10 bad of 268 (97.4%), scheduling only.
 * The leader leaves its group; the members join the nearest group of the side (func_001DB650,
 * `left` places each) or a new group (func_001DCBA0), else they go home (func_001F5DC0).
 * Exact: the stack (left 0xDC, c 0xD8, c2 0xD4 - declared in that order), every register (the
 * member loop reuses `l`, the leader variable: its later web is coloured first, s1, as in the
 * original; a separate `TdbUnit *m` takes s2), the do-while member count (tdb_count), the
 * materialised `t != NULL` test (TdbBool), `idx == 0x1F9` then the range test as two arms.
 * Not exact (10 insns): the original forms the /44 magic as `lui v0; ori v1, v0` after `lw a1`
 * and puts `addiu v0, 0x1F9; nop` after the mult (ours: `lui v1; ori v1, v1` before), and has
 * one more dead nop after `beqz at` of the range test; the `||` form gives that branch shape
 * (beq to the shared arm) but one nop short (15 bad).
 * Tried (8 runs): ||, nested, range (>= && <=), switch (two case groups), an inline for the
 * test (value / if-return / r = 1 forms), an inline for idx; none moves the magic constant.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_001DB650/func_001DBC10.c --diff
 */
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

TdbGrp *func_001DB650(TdbGrp *self, TdbUnit *u, u32 *out);
void func_001DBA80(TdbGrp *g, int d, int notify);
TdbGrp *func_001DCBA0(int first);
void func_001DD930(TdbGrp *g);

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

//@ func_001DBC10 0x1DBC10
void func_001DBC10(TdbUnit *u) {
    int left;
    TdbCell c;
    TdbCell c2;
    TdbGrp *g;
    TdbUnit *l;
    int side;
    int searched;
    u32 count;
    TdbUnit *p;
    u32 j;
    TdbGrp *best;
    u32 k;
    if (u->f10 == 0x70) {
        return;
    }
    g = TDB_GRP(u->f10);
    l = g->u[0];
    tdb_leave(g, u);
    side = u->f79;
    c.w = u->f40.w;
    searched = 0;
    if (u != l) {
        return;
    }
    count = tdb_count(g);
    best = func_001DB650(g, u, (u32 *)&left);
    for (k = 0; k < 13; k++) {
        l = g->u[k];
        if (!l) {
            continue;
        }
        tdb_leave(g, l);
        if (l->f7A == 3) {
            continue;
        }
        if (best) {
            TdbUnit *lead = best->u[0];
            TdbUnit *t;
            func_001C1E70(NULL, l, best);
            l->f00 = lead;
            func_001DBA80(best, 4, 0);
            l->f7A = 0;
            t = l->f18;
            {
                TdbBool has = t != NULL;
                if (has) {
                    func_001F4880(l, t, 0);
                    l->f18 = NULL;
                    l->f84 |= 0x10;
                }
            }
            func_001F6240(l, lead->f7B);
            left--;
            if (left <= 0) {
                best = func_001DB650(g, u, (u32 *)&left);
            }
        } else {
            int idx = l->info - D_004C7850[0];
            int need = 0;
            if (idx == 0x1F9) {
                need = 1;
            } else if ((u32)(idx - 0x1FA) < 4) {
                need = 1;
            } else if (count >= 5 - D_004E2F94[0] / 2) {
                need = 1;
            } else if (!searched) {

                searched = 1;
                for (p = TDB_UNITS, j = 0; j < 0x184; j++, p++) {
                    if (tdb_unit_ok(p) && side == p->f79 && (p->flags & 0x800)) {
                        c2.w = p->f40.w;
                        if (func_0018C8C0((u8 *)&c2, (u8 *)&c) < 2) {
                            need = 1;
                            break;
                        }
                    }
                }
            }
            if (need) {
                best = func_001DCBA0(0);
                if (!best) {
                    func_001F5DC0(l);
                    continue;
                }
                func_001DD930(best);
                l->f7C = 5;
                l->flags |= 0x1000;
                func_001C1E70(NULL, l, best);
                l->f04 = NULL;
                l->flags &= ~8;
                l->f00 = NULL;
                func_001F6240(l, 0);
                left = 7;
            } else {
                func_001F5DC0(l);
            }
        }
    }
    g->flags = 0;
}
