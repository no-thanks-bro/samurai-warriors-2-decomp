/* tu_0017D360: written from scratch as a staging file (batch 260). The file map's row
   tu_0017D360 (0x17D360-0x17DAE0, 1 function, no data). Boundary: docs/notes/batch260.md,
   "Unit boundary: tu_0017D360" (no call to or from tu_0017DAE0; kept as its own row).

   func_0017D360 (called by tu_001F2180.c's func_001F2370 path): unit a has beaten n soldiers
   of unit t (dead: t itself fell). It adds the kills to a's player (GameState.pl[p], to 9999,
   func_001A36D0 / func_001A0580) or to the escort's count (GameState.f43D0[p].f4, to 9999),
   to a's own count (+0x60, to 9999) and takes morale from t's group (func_001DBA80). When t
   fell it posts the messages (func_002484A0: officer beaten, the base taken, the leader of
   a group, an escort ...), ends the battle for a fallen player (func_0017C0D0) and records who
   beat t (+0x4A). With k set the kills also go to a's group (+0x54, to 9999): every 50 a
   message, every 100 a player's message, and the side's morale (func_001DB920, 10 or 20 per
   1000 times the leader's weight func_001F9030). */

#include "common.h"
#include "types.h"          /* D_004DEAB0, D_004E5BE0, D_004E2F70, D_004E2F80, func_002484A0 */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */

/* ---- types ---- */

/* a unit slot (types.h Unit88, 0x88; tu_001F2180.c's T1F2U), what this file reads */
typedef struct T17DU {
    struct T17DU *f00;  /* 0x00 group leader */
    u8 pad04[4];
    UBaseRec *f08;      /* 0x08 unit-base record */
    u8 pad0C[4];
    u32 f10;            /* 0x10 group (< 0x70) */
    u8 pad14[0x4A - 0x14];
    u16 f4A;            /* 0x4A the unit that beat it (0x184: none) */
    u8 pad4C[0x60 - 0x4C];
    u32 f60;            /* 0x60 its kills */
    u8 pad64[0x79 - 0x64];
    u8 f79;             /* 0x79 side */
    u8 pad7A[2];
    u8 f7C;             /* 0x7C rank (< 4: an officer) */
    u8 pad7D[3];
    u32 flags;          /* 0x80 */
    u32 f84;            /* 0x84 */
} T17DU; /* 0x88 */

/* a unit group (types.h Rec6C, 0x6C), what this file reads */
typedef struct {
    T17DU *u[13];       /* 0x00 members, u[0] = the leader */
    u8 pad34[0x54 - 0x34];
    u32 f54;            /* 0x54 the group's kills */
    u8 pad58[0x6C - 0x58];
} T17DG; /* 0x6C */

/* GameState.pl[] and .f43D0[] as this file reads them (a cast view: the 0x4344 / 0x43D4 stay
   in the load offset). pl[].f4 is a word here (types.h GsPlayer: s16 f04, lh in sc_ctrl.c) */
typedef struct {
    int chara;          /* 0x00 */
    u32 f4;             /* 0x04 kills */
    u8 pad08[0x48 - 8];
} T17DPl; /* 0x48 */
typedef struct {
    u8 pad0000[0x4340];
    T17DPl pl[2];       /* 0x4340 */
    struct {
        int f0;
        u32 f4;         /* 0x43D4 the escort's kills */
    } f43D0[2];         /* 0x43D0 */
} T17DGs;
#define T17D_GS     ((T17DGs *)&D_004DEAB0)
#define T17D_UNITS  ((T17DU *)D_004E5BE0.unit)
#define T17D_GRP(k) ((T17DG *)&D_004E5BE0.grp[k])
#define T17D_IDX(u) ((u) - T17D_UNITS)

/* the unit's enum, a boolean (keeps if / else arms and materialised tests) */
typedef enum { T17D_FALSE, T17D_TRUE } T17DBool;

/* ---- other units ---- */

void func_001A36D0(int p, int n);                   /* tu_001A1EB0 (asm) */
int func_001A0580(int p, int n, int f);             /* tu_0019E2E0, asm (StatePostBattle.c) */
int func_001F44D0(T17DU *t, int dead);              /* tu_001F2180 */
void func_001DBA80(T17DG *g, int d, int notify);    /* tu_001DB650.c (Rec6C *) */
void func_001DB920(int side, int pct, int d);       /* tu_001DB650.c */
void func_001BFAD0(T17DU **p, T17DU *src);         /* tu_001BF8E0.c (T1BFU **, T1BFU *) */
int func_001F9030(T17DU *u);                        /* tu_001F6F20 (sc_ctrl.c: Unit88 *); keeps its view: the definition (tu_001F6F20) returns u8; with it func_0017D360 falls to 99.0% (batch 261) */
void func_0017C0D0(int a);                          /* tu_0017BFE0.c */

/* ---- this unit ---- */

/* Notes for the match (batch 260): the officer test is one `pl && rank < 4` arm of the
   else-if chain (a nested `if (pl) { if (rank < 4) ... }` gives the same registers but not
   its branch to the t->flags test); the clamps are `if (v > 9999) v = 9999;` (`sltiu at`;
   `>= 10000` gives the value form `sltiu v1`); the escort's index and `has` are T17DBool
   (if / else arms; the `xori; sltu; bnez` of has); t's group is a local before the call (its
   address is formed before the dead ? : argument); l is read before the `% 50` test (the load
   in the branch delay slot); the message words in the original's order per message. */
//@ func_0017D360 0x17d360
void func_0017D360(T17DU *a, T17DU *t, int n, int dead, int k)
{
    u16 m[4];
    u8 side;
    u8 tside;
    u8 rank;
    u32 pl;
    int p;
    int i;
    u32 v;
    T17DBool has;
    T17DU *l;

    side = a->f79;
    tside = t->f79;
    rank = t->f7C;
    pl = a->flags & 0x30;
    if (pl) {
        if (a->flags & 0x10) {
            p = 0;
        } else {
            p = 1;
        }
        if (T17D_GS->pl[p].f4 < 9999) {
            func_001A36D0(p, n);
            func_001A0580(p, func_001F44D0(t, dead), 0);
        }
    } else if (a->flags & 0x180) {
        T17DBool q;
        u32 *c;
        u64 s;

        if (a->flags & 0x80) {
            q = T17D_FALSE;
        } else {
            q = T17D_TRUE;
        }
        c = &T17D_GS->f43D0[q].f4;
        s = (u64)(u32)n + *c;
        if (s > 9999) {
            s = 9999;
        }
        *c = s;
    }
    v = a->f60 + n;
    if (v > 9999) {
        v = 9999;
    }
    a->f60 = v;
    if (t->f10 < 0x70) {
        T17DG *tg = T17D_GRP(t->f10);

        func_001DBA80(tg, dead ? -(n - 1) * 2 - 4 : -n * 2, 1);
    }
    if (dead) {
        if (pl && rank < 4) {
            i = T17D_IDX(t);
            m[1] = p;
            m[0] = 1;
            m[2] = i;
            func_002484A0(m, 3, 0);
            m[0] = 2;
            func_002484A0(m, 3, 1);
            if ((t->flags & 0x200) || (u32)(t->f08 - D_004C7850[0]) < 0x28) {
                m[1] = p;
                m[2] = i;
                m[0] = 0x14;
                if (rank == 0) {
                    func_002484A0(m, 9, 0);
                } else {
                    func_002484A0(m, 3, 1);
                }
            }
        } else if (t->flags & 0x30) {
            D_004E2F70[0] |= 0x4000000;
            D_004E2F80[0] = (t->flags & 0x10) ? 1 : 2;
            func_0017C0D0(0x20);
        } else if (rank < 5) {
            m[1] = side;
            m[0] = 3;
            m[2] = T17D_IDX(t);
            func_002484A0(m, 3, 0);
        }
        if (rank < 5) {
            m[0] = 5;
            m[1] = tside;
            m[2] = 0;
            func_002484A0(m, 1, 0);
        }
        if (t->flags & 0x2000) {
            m[0] = 4;
            m[1] = T17D_IDX(t->f00);
            m[2] = side;
            m[3] = tside;
            func_002484A0(m, 1, 0);
            func_001BFAD0(&t->f00, a);
        }
        if ((t->flags & 0x200) && tside == 0) {
            m[0] = 0xE;
            m[1] = i = T17D_IDX(t);
            func_002484A0(m, 9, 0);
            m[0] = 0x14;
            m[2] = i;
            m[1] = 0;
            func_002484A0(m, 9, 0);
        }
        if (t->flags & 0x180) {
            m[1] = T17D_IDX(t);
            m[0] = 0xC;
            func_002484A0(m, 0, 0);
            m[0] = 0xD;
            func_002484A0(m, 0, 1);
        }
        has = t->f4A != 0x184;
        if (!has) {
            if (a->flags & 8) {
                i = T17D_IDX(a);
            } else if (a->f00 != NULL) {
                i = T17D_IDX(a->f00);
            } else {
                i = T17D_IDX(a);
            }
            t->f4A = i;
        }
    }
    if (k && a->f10 < 0x70) {
        T17DG *g = T17D_GRP(a->f10);
        u32 old = g->f54;

        if (old + n > 9999) {
            n = 9999 - old;
        }
        v = old + n;
        if (v > 9999) {
            v = 9999;
        }
        g->f54 = v;
        l = g->u[0];
        if (old % 50 + n >= 50) {
            if (l != NULL && (l->flags & 0x400)) {
                u32 v = g->f54;

                m[0] = 9;
                m[2] = v;
                m[1] = T17D_IDX(l);
                func_002484A0(m, 1, 0);
                if (pl && old % 100 + n >= 100) {
                    m[0] = 0xA;
                    m[1] = p;
                    m[2] = v;
                    func_002484A0(m, 2, 0);
                    m[0] = 0xB;
                    func_002484A0(m, 2, 1);
                }
            }
            func_001DB920(side, 0, ((old % 1000 + n >= 1000) ? 20 : 10) * func_001F9030(l));
        }
    }
}
