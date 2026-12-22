/* tu_00197AB0: 0x197AB0-0x19A520 (43 functions). Staging file (batch 134).
   The script conditions of sc_ctrl.c: a condition is a tree of 0x12-byte nodes (T197Node) -
   0xFE = any of the children, 0xFF = all of them, any other type (0..0x1F) a leaf test whose
   arguments are the node's eight halfwords. func_0019A470(node, mode) evaluates a tree into
   the nodes' result bytes (0 = no, 1 / 2 = player 1 / 2 only, 3 = yes) and returns the number
   of nodes it took; sc_ctrl.c's func_00182190 / func_00185F60 call it (mode 0 = test, 1 = keep a
   result that is already set, 2 = re-test only the latched kinds 0xE..0x19 whose "again"
   argument is set). The leaves read sc_ctrl.c's .bss (D_004C7840 block, D_004C7954 table, the
   flag bytes at 0x4CA8C8), the game state D_004DEAB0 (players, the 0x2548 records, the words
   from 0x4E2F70) and the unit block D_004E5BE0 (units, groups, entries).
   Only func_0019A470 is called from outside (sc_ctrl.c); everything else is static - several
   callers keep t-registers across calls of func_00197AB0 / func_00197C10 / func_00198010
   (docs/notes/batch134.md "Linkage").
   All 43 in C.
   Functions tagged "//@ name 0xADDR"; promote.py placeholders for the asm ones. */

#include "common.h"
#include "types.h"          /* Unit88 / Rec6C / Big4E5BE0 D_004E5BE0, GameState D_004DEAB0, D_004E2F70, D_004E2DC0 / DC4 / DF0, D_004E2FA8, D_004E18C5, D_004E186E, D_004E2FC1 / C2 / C3, Flags16 D_0058E0B3 */
#include "macros.h"         /* MAX */
#include "tu_00197AB0.h"    /* T197Node (tag), func_0019A470 */
#include "tu_001F2180.h"    /* func_001F4960 / 0x1F4A20 (Unit88 *: the calls cast T197Unit *) */
#include "sc_ctrl.h"         /* func_00185E20 (batch 169) */

/* ---- types ---- */

/* a condition node (0x12): the tree is stored in preorder, a group's children follow it */
struct T197Node {
    u8 type;            /* 0x00 0..0x1F a test, 0xFE any of the children, 0xFF all of them */
    u8 res;             /* 0x01 0 = no, 1 / 2 = player 1 / 2 only, 3 = yes */
    u16 a[8];           /* 0x02 the test's arguments; a group: a[0] = number of children */
}; /* 0x12 */

/* a unit slot of D_004E5BE0.unit (types.h Unit88, 0x88) with the members this file reads */
typedef struct {
    u8 pad00[0x10];
    u32 f10;            /* 0x10 group index (valid if < 0x70) */
    u32 f14;            /* 0x14 index into Big4E5BE0.e */
    u8 pad18[0x28 - 0x18];
    f32 f28[2];         /* 0x28 x / z */
    f32 f30[2];         /* 0x30 x / z, used when flags & 0x20000 */
    u8 pad38[0x4A - 0x38];
    u16 f4A;            /* 0x4A a unit index, 0x184 = none */
    s16 f4C;            /* 0x4C */
    s16 f4E;            /* 0x4E */
    u8 pad50[0x60 - 0x50];
    int f60;            /* 0x60 */
    u8 pad64[0x74 - 0x64];
    u8 f74;             /* 0x74 */
    u8 pad75[0x79 - 0x75];
    u8 f79;             /* 0x79 side */
    u8 f7A;             /* 0x7A state */
    u8 pad7B[0x80 - 0x7B];
    u32 flags;          /* 0x80 bit 0 active, 0x4 / 0x20000 / 0x140000 / 0x400000 tested here */
    u32 f84;            /* 0x84 bits tested by func_00198610 */
} T197Unit; /* 0x88 */

/* the two halfwords at 0x80 of an entry of Big4E5BE0.e (types.h Obj4F5940, 0xC0; read through
   its data bytes, which gives the original's `base + i * 0xC0 + 0xFDE0`) */
typedef struct {
    s16 max;            /* 0x80 */
    s16 cur;            /* 0x82 */
} T197Hp;

/* a player record of GameState.pl (types.h GsPlayer) read as words */
typedef struct {
    int chara;          /* 0x00 */
    int f04;            /* 0x04 */
} T197Pl;

/* sc_ctrl.c's work block at 0x4C7840 (its ScBlk) */
typedef struct {
    int a;
    int b;              /* +4 */
} T197Flag;
typedef struct {
    u8 pad0000[0x1AE8];
    T197Flag f1AE8[24]; /* 0x1AE8 */
    int f1BA8[0x10];    /* 0x1BA8 */
} T197Blk;
extern T197Blk D_004C7840;

/* sc_ctrl.c's table at 0x4C7954 (its Sc4C7954): buf + 0xC is an offset table */
typedef struct {
    u8 *buf;            /* 0x00 */
    int f4;             /* 0x04 */
    int f8;             /* 0x08 base index into the offset table */
} T197Tbl;
extern T197Tbl D_004C7954;

#define T197_U(k)   (&((T197Unit *)D_004E5BE0.unit)[k])
#define T197_BLK    ((T197Blk *)&D_004C7840)
/* the game state through a pointer: a variable index keeps the member offset in the load */
#define T197_GS     ((GameState *)&D_004DEAB0)
/* the unit block through a pointer (the same base register as the unit's address) */
#define T197_UB     ((Big4E5BE0 *)&D_004E5BE0)

/* ---- data (all extern) ---- */

extern u8 *D_004CA8AC[];        /* sc_ctrl.c: pointer, byte table at +0x2C */
extern u8 D_004CA8C8[];         /* sc_ctrl.c flag bytes (func_00187540) */
extern u8 D_004CA8C9[];
extern u8 D_004CA8CA[];
extern u8 D_004CA8CC[];
extern u8 D_004CA8CD[];         /* (ItemModel.c: a counter) */
extern u8 D_004E2FB9[];         /* sc_ctrl.c flag bytes */
extern u8 D_004E2FBA[];
extern u32 D_004E2F84[];        /* the number of D_004E2F88 values (sc_ctrl.c: int, ScenePreBattle.c: u32) */
extern int D_004E2F88[];        /* = GameState + 0x44D8 (sc_ctrl.c's GsX.f44D8) */

/* ---- functions of other units ---- */

u32 func_00185D60(u32 id, int a);                   /* sc_ctrl.c */
/* func_00185E20: sc_ctrl.h (batch 169) */
int func_00185E40(u32 id);                          /* sc_ctrl.c */
int func_00182B70(void);                            /* sc_ctrl.c */
u8 *func_0018AEE0(int id);                          /* sc_ctrl.c (ScEnt *, 0x170) */
f32 func_0018C890(f32 *a, f32 *b);                  /* tu_0018C480.c (V2 *): squared x / z distance */
int func_002BABF0(int i);                           /* ObjAction.c */

/* parked (asm in the build for now, so not static): */
static int func_00197C10(T197Unit *u, u16 *a, int big);
u8 func_00199120(u16 *a);
static u8 func_00199510(u16 *a);
static u8 func_00198C20(u16 *a, int big);

/* ---- helpers ---- */

/* sc_ctrl.c's sc_unit_ok: active and none of 0xC40002 */
static inline int t197_ok(T197Unit *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* the unit's x / z */
static inline f32 *t197_pos(T197Unit *u) {
    if (u->flags & 0x20000) {
        return u->f30;
    }
    return u->f28;
}

/* a test result c against the wanted value w (1 = true, 0 = false) */
#define T197_IS(c, w) (((c) && (w) == 1) || (!(c) && (w) == 0))

/* ---- code ---- */

/* the unit's cell (x / z by 5000, or by 1000) inside the box lo..hi */
//@ func_00197AB0 0x197AB0
static int func_00197AB0(T197Unit *u, u8 *lo, u8 *hi, int big) {
    u8 z;
    u8 x;
    if (big) {
        f32 *p = t197_pos(u);
        x = (int)p[0] / 5000;
        z = (int)p[1] / 5000;
    } else {
        f32 *p = t197_pos(u);
        x = (int)p[0] / 1000;
        z = (int)p[1] / 1000;
    }
    if (lo[0] <= x && x <= hi[0] && lo[1] <= z && z <= hi[1]) {
        return 1;
    }
    return 0;
}

/* a[0] = 0: any member of u's group, 1: u itself, in the box a[2..5] */
//@ func_00197C10 0x197c10
static int func_00197C10(T197Unit *u, u16 *a, int big) {
    u8 lo[2];
    u8 hi[2];
    int r = 0;
    u32 i;
    T197Unit **m;
    lo[0] = a[2];
    lo[1] = a[3];
    hi[0] = a[4];
    hi[1] = a[5];
    switch (a[0]) {
    case 0:
        if (u->f10 < 0x70) {
            m = (T197Unit **)D_004E5BE0.grp[u->f10].u;
            for (i = 0; i < 13; i++, m++) {
                if (*m && t197_ok(*m) && !((*m)->flags & 4) && (*m)->f7A != 3) {
                    r = func_00197AB0(*m, lo, hi, big);
                    if (r) {
                        goto out;
                    }
                }
            }
            return r;
        }
        break;
    case 1:
        r = func_00197AB0(u, lo, hi, big);
        break;
    }
out:
    return r;
}

//@ func_00197D50 0x197D50
static int func_00197D50(T197Unit *u, u16 k) {
    int r;
    switch (k) {
    case 0:
        r = 0;
        if (t197_ok(u)) {
            int z = !((u->flags & 4) != 0);
            if (z) {
                r = 1;
            }
        }
        return r;
    case 1:
        return u->flags & 0x140000;
    case 2:
        return u->flags & 4;
    case 3:
        return u->flags & 2;
    }
    return 0;
}

//@ func_00197E20 0x197E20
static int func_00197E20(int mode, u32 i, int all, u32 j) {
    T197Unit *u = T197_U(i);
    T197Unit *v = T197_U(j);
    int r;
    u32 n;
    u32 g;
    T197Unit **m;
    if (!t197_ok(u) || !t197_ok(v)) {
        return 0;
    }
    r = 0;
    if (mode == 0) {
        if (u->f10 < 0x70) {
            if (all == 0) {
                m = (T197Unit **)D_004E5BE0.grp[u->f10].u;
                g = v->f10;
                if (g < 0x70) {
                    for (n = 0; n < 13; n++, m++) {
                        if (*m && t197_ok(*m)) {
                            r = func_001F4A20((Unit88 *)*m, g);
                            if (r) {
                                break;
                            }
                        }
                    }
                }
            } else {
                r = func_001F4A20((Unit88 *)v, u->f10);
            }
        }
    } else if (all == 0) {
        if (v->f10 < 0x70) {
            r = func_001F4A20((Unit88 *)u, v->f10);
        }
    } else {
        r = func_001F4960((Unit88 *)u, (Unit88 *)v);
        if (!r) {
            r = func_001F4960((Unit88 *)v, (Unit88 *)u);
        }
    }
    return r;
}

/* the compare of the tests: a (op) b */
//@ func_00198010 0x198010
static int func_00198010(int op, int a, int b) {
    switch (op) {
    case 0:
        return a < b;
    case 1:
        return a <= b;
    case 2:
        return a == b;
    case 3:
        return a >= b;
    case 4:
        return a > b;
    }
    return 0;
}

/* 0x1F: bit a[0] of the bit array D_004E186E */
//@ func_00198090 0x198090
static u8 func_00198090(u16 *a) {
    int k = a[0];
    int c = (D_004E186E[k >> 3] & (u8)(1 << (k % 8))) != 0;
    if (T197_IS(c, a[1])) {
        return 3;
    }
    return 0;
}

/* 0x1E: bit 0 / 1 of D_004E2F70 */
//@ func_00198110 0x198110
static u8 func_00198110(u16 *a) {
    if (a[0] == 1) {
        if (D_004E2F70[0] & 1) {
            return 3;
        }
    } else if (a[0] == 2) {
        if (D_004E2F70[0] & 2) {
            return 3;
        }
    }
    return 0;
}

/* 0x1D: a player plays character a[1] (a[0] = player 0 / 1, 2 = any) */
//@ func_00198170 0x198170
static u8 func_00198170(u16 *a) {
    u8 r;
    int i;
    int k = a[0];
    if (k == 2) {
        if (a[2] == 1) {
            r = 0;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && a[1] == D_004DEAB0.pl[i].chara) {
                    r |= (u8)(i == 0 ? 1 : 2);
                }
            }
        } else {
            r = 3;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && a[1] == D_004DEAB0.pl[i].chara) {
                    r = 0;
                    break;
                }
            }
        }
    } else {
        r = 0;
        if ((D_004E2F70[0] & 2) || k == 0) {
            int c = (u32)a[1] == T197_GS->pl[k].chara;
            if (T197_IS(c, a[2])) {
                r = (u8)(k == 0 ? 1 : 2);
            }
        } else if (a[2] == 0) {
            r = 3;
        }
    }
    return r;
}

/* 0x1C: record a[0]'s count (GameState.f2548[k][3]) is 2 or more */
//@ func_001982F0 0x1982F0
static u8 func_001982F0(u16 *a) {
    int k = 0;
    int c;
    switch (a[0]) {
    case 0: k = 0; break;
    case 1: k = 1; break;
    case 2: k = 2; break;
    case 3: k = 3; break;
    case 4: k = 4; break;
    case 5: k = 5; break;
    case 6: k = 7; break;
    case 7: k = 8; break;
    case 8: k = 9; break;
    case 9: k = 10; break;
    case 10: k = 11; break;
    case 11: k = 13; break;
    case 12: k = 14; break;
    case 13: k = 15; break;
    case 14: k = 16; break;
    case 15: k = 17; break;
    case 16: k = 18; break;
    case 17: k = 19; break;
    case 18: k = 20; break;
    case 19: k = 21; break;
    case 20: k = 22; break;
    case 21: k = 23; break;
    case 22: k = 24; break;
    case 23: k = 25; break;
    }
    c = T197_GS->f2548[k][3] >= 2;
    if (T197_IS(c, a[1])) {
        return 3;
    }
    return 0;
}

/* 0x1B: the game mode D_004E2DC0 is a[0] */
//@ func_00198440 0x198440
static u8 func_00198440(u16 *a) {
    int m = D_004E2DC0[0];
    u8 r = 0;
    switch (a[0]) {
    case 0:
        if (m == 0) {
            r = 3;
        }
        break;
    case 1:
        if (m == 1) {
            r = 3;
        }
        break;
    case 3:
        if (m == 3) {
            r = 3;
        }
        break;
    case 2:
        if (m == 2) {
            r = 3;
        }
        break;
    }
    return r;
}

/* 0x1A: D_004E18C5 is a[0] */
//@ func_001984D0 0x1984D0
static u8 func_001984D0(u16 *a) {
    if (a[0] == D_004E18C5[0]) {
        return 3;
    }
    return 0;
}

/* 0x19: unit a[0] (flags & 0x400000) is on side a[1] and its group lacks bit 3 */
//@ func_00198500 0x198500
static u8 func_00198500(u16 *a) {
    u32 id = func_00185E40(a[0]);
    T197Unit *u;
    int c;
    if (func_00185E20(id)) {
        return 0;
    }
    u = T197_U(id);
    if (!(u->flags & 0x400000)) {
        return 0;
    }
    c = (T197_UB->grp[u->f10].flags & 8) ? 0 : a[1] == u->f79;
    if (T197_IS(c, a[2])) {
        return 3;
    }
    return 0;
}

/* 0x18: flag a[1] of unit a[0] */
//@ func_00198610 0x198610
static u8 func_00198610(u16 *a) {
    u32 id = func_00185E40(a[0]);
    T197Unit *u;
    u32 c;
    if (func_00185E20(id)) {
        return 0;
    }
    u = T197_U(id);
    switch (a[1]) {
    case 0: c = u->flags & 0x20000; break;
    case 1: c = u->f84 & 1; break;
    case 2: c = u->f84 & 2; break;
    case 3: c = u->f84 & 4; break;
    case 4: c = u->f84 & 0x400; break;
    case 5: c = u->f84 & 0x800; break;
    case 6: c = u->f84 & 0x1000; break;
    case 7: c = u->f84 & 0x2000; break;
    case 8: c = u->f84 & 0x4000; break;
    case 9: c = u->f84 & 0x8000; break;
    case 10: c = u->f84 & 0x10000; break;
    case 11:
        if (u->f10 < 0x70) {
            c = 0;
        } else {
            c = T197_UB->grp[u->f10].flags & 4;
        }
        break;
    case 12: c = u->f84 & 0x200; break;
    case 13: c = u->f84 & 8; break;
    case 14: c = u->f84 & 0x40000; break;
    case 15: c = u->f84 & 0x80000; break;
    case 16: c = u->f84 & 0x100000; break;
    default:
        return 0;
    }
    if (T197_IS(c, a[2])) {
        return 3;
    }
    return 0;
}

/* 0x17: distance of unit a[0] (or the players) to unit a[1] against a[2] * 100 */
//@ func_00198800 0x198800
static u8 func_00198800(u16 *a) {
    u32 j;
    T197Unit *t;
    int d;
    u32 id;
    u8 r;
    int i;
    j = func_00185D60(a[1], 0);
    if (j >= 0x184) {
        return 0;
    }
    t = T197_U(j);
    d = (s16)a[2] * 100;
    d = d * d;
    id = func_00185E40(a[0]);
    if (func_00185E20(id)) {
        if (a[4] == 1) {
            r = 0;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active &&
                    func_00198010(a[3], (int)func_0018C890(t197_pos(T197_U((u32)i)), t197_pos(t)), d)) {
                    r |= (u8)(i == 0 ? 1 : 2);
                }
            }
        } else {
            r = 3;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active &&
                    func_00198010(a[3], (int)func_0018C890(t197_pos(T197_U((u32)i)), t197_pos(t)), d)) {
                    r = 0;
                    break;
                }
            }
        }
    } else {
        T197Unit *u;
        r = 0;
        u = T197_U(id);
        if (t197_ok(u)) {
            int c = func_00198010(a[3], (int)func_0018C890(t197_pos(u), t197_pos(t)), d);
            if (T197_IS(c, a[4])) {
                r = 3;
            }
        }
    }
    return r;
}

/* 0x15: a unit of side a[0] in the big box a[1..4] */
//@ func_00198B40 0x198B40
static u8 func_00198B40(u16 *a) {
    u8 lo[2];
    u8 hi[2];
    u32 i;
    T197Unit *u = T197_U(0);
    u32 side;
    lo[0] = a[1];
    lo[1] = a[2];
    hi[0] = a[3];
    hi[1] = a[4];
    side = a[0];
    for (i = 0; i < 0x184; i++, u++) {
        if (t197_ok(u) && !(u->flags & 4) && u->f7A != 3 && side == u->f79) {
            if (func_00197AB0(u, lo, hi, 1)) {
                return 3;
            }
        }
    }
    return 0;
}

/* 0x14 / 0x16: unit a[1] (or its group, or the players) in the box a[2..5] */
//@ func_00198C20 0x198c20
static u8 func_00198C20(u16 *a, int big) {
    u32 id;
    int i;
    u8 r;
    T197Unit *u;
    id = func_00185E40(a[1]);
    if (func_00185E20(id)) {
        if (a[6] == 1) {
            r = 0;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && func_00197C10(T197_U((u32)i), a, big)) {
                    r |= (u8)(i == 0 ? 1 : 2);
                }
            }
        } else {
            r = 3;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && func_00197C10(T197_U((u32)i), a, big)) {
                    r = 0;
                    break;
                }
            }
        }
    } else {
        r = 0;
        u = T197_U(id);
        if (t197_ok(u) && !(u->flags & 4)) {
            int c = func_00197C10(u, a, big);
            if (T197_IS(c, a[6])) {
                r = 3;
            }
        }
    }
    return r;
}

/* 0x13: state a[1] of unit a[0] */
//@ func_00198E10 0x198E10
static u8 func_00198E10(u16 *a) {
    u32 id = func_00185E40(a[0]);
    int c;
    if (func_00185E20(id)) {
        return 0;
    }
    c = func_00197D50(T197_U(id), a[1]);
    if (T197_IS(c, a[2])) {
        return 3;
    }
    return 0;
}

/* 0x12: unit a[1] (or the players) fights unit a[3] */
//@ func_00198EC0 0x198EC0
static u8 func_00198EC0(u16 *a) {
    u32 id;
    int i;
    u32 j;
    u8 r;
    r = 0;
    j = func_00185D60(a[3], 0);
    if (j >= 0x184) {
        return 0;
    }
    id = func_00185E40(a[1]);
    if (func_00185E20(id)) {
        for (i = 0; i < 2; i++) {
            if (D_004DEAB0.pl[i].active && func_00197E20(a[0], i, a[2], j)) {
                r |= (u8)(i == 0 ? 1 : 2);
            }
        }
    } else if (func_00197E20(a[0], id, a[2], j)) {
        r = 3;
    }
    return r;
}

/* 0x11: byte 3 of script entry a[0] is a[1] (no entry: a[1] == 3) */
//@ func_00198FE0 0x198FE0
static u8 func_00198FE0(u16 *a) {
    u8 *e = func_0018AEE0(a[0]);
    if (e == NULL) {
        if (a[1] == 3) {
            return 3;
        }
    } else if (a[1] == e[3]) {
        return 3;
    }
    return 0;
}

/* 0xF / 0x10: bit 1 of entry a[0] (+ the table's base index unless abs) of D_004C7954 */
//@ func_00199050 0x199050
static u8 func_00199050(u16 *a, int abs) {
    T197Tbl *const s = &D_004C7954;
    u32 k = a[0];
    if (!abs) {
        k += s->f8;
    }
    if (s->buf[*(u32 *)(s->buf + k * 4 + 0xC)] & 2) {
        if (a[1] == 1) {
            return 3;
        }
    } else if (a[1] == 0) {
        return 3;
    }
    return 0;
}

/* 0xE: script value a[0] (op a[2]) a[1] */
//@ func_001990D0 0x1990D0
static u8 func_001990D0(u16 *a) {
    if (func_00198010(a[2], T197_BLK->f1BA8[a[0]], (s16)a[1])) {
        return 3;
    }
    return 0;
}

/* 0xD */
/* the stage of character chara (0x18 = none) is stage */
static inline int T197SameStage(int chara, int stage) {
    int k = 0;
    switch (chara) {
    case 0: k = 0; break;
    case 1: k = 1; break;
    case 2: k = 2; break;
    case 3: k = 3; break;
    case 4: k = 4; break;
    case 5: k = 5; break;
    case 6: k = 24; break;
    case 7: k = 6; break;
    case 8: k = 7; break;
    case 9: k = 8; break;
    case 10: k = 9; break;
    case 11: k = 10; break;
    case 12: k = 24; break;
    case 13: k = 11; break;
    case 14: k = 12; break;
    case 15: k = 13; break;
    case 16: k = 14; break;
    case 17: k = 15; break;
    case 18: k = 16; break;
    case 19: k = 17; break;
    case 20: k = 18; break;
    case 21: k = 19; break;
    case 22: k = 20; break;
    case 23: k = 21; break;
    case 24: k = 22; break;
    case 25: k = 23; break;
    }
    return stage == k;
}

#pragma opt_propagation off

/* condition 0xD: a[0] = 0: script value D_004CA8CD (op a[1]) a[2]; 1: the stage is the one of
   the player's character and its count (GameState.f2548[k][3]) is 2 or more; 2: the number
   D_004E2FA8 + 1 lies within [a[1], a[2]] (0 = no bound) */
//@ func_00199120 0x199120
u8 func_00199120(u16 *a) {
    switch (a[0]) {
    case 0:
        if (func_00198010((s16)a[2], D_004CA8CD[0], (s16)a[1])) {
            return 3;
        }
        break;
    case 1:
        if (D_004E18C5[0] >= 2 && D_004E2DC0[0] == 0) {
            if (T197SameStage(D_004E2DF0[0], D_004E2DC4[0]) && T197_GS->f2548[D_004E2DC4[0]][3] >= 2) {
                return 3;
            }
        }
        break;
    case 2:
        if (D_004E2F70[0] & 4) {
            int n = D_004E2FA8[0] + 1;
            if (((s16)a[1] == 0 || (s16)a[1] <= n) && ((s16)a[2] == 0 || n <= (s16)a[2])) {
                return 3;
            }
        }
        break;
    }
    return 0;
}
#pragma opt_propagation on

/* 0xC: a player's value (a[2] = 0 / 1, 2 = the higher one) (op a[1]) script value a[0] */
//@ func_00199340 0x199340
static u8 func_00199340(u16 *a) {
    int v;
    if (a[2] == 2) {
        v = D_004DEAB0.pl[0].f08;
        if (D_004E2F70[0] & 2) {
            v = MAX(v, (int)D_004DEAB0.pl[1].f08);
        }
    } else {
        v = T197_GS->pl[a[2]].f08;
    }
    if (func_00198010(a[1], v, T197_BLK->f1BA8[a[0]])) {
        return 3;
    }
    return 0;
}

/* 0xB: script value a[0] (op a[2]) a[3] % of script value a[1] */
//@ func_00199400 0x199400
static u8 func_00199400(u16 *a) {
    if (func_00198010(a[2], T197_BLK->f1BA8[a[0]], T197_BLK->f1BA8[a[1]] * a[3] / 100)) {
        return 3;
    }
    return 0;
}

/* 0xA: the group of unit a[0] has bit 1 */
//@ func_00199480 0x199480
static u8 func_00199480(u16 *a) {
    u32 id = func_00185D60(a[0], 0);
    if (id < 0x184) {
        T197Unit *u = T197_U(id);
        if (u->f10 < 0x70 && (T197_UB->grp[u->f10].flags & 2)) {
            return 3;
        }
    }
    return 0;
}

/* 0x9: player a[0]'s word 4 minus script value a[1] (op a[3]) a[2] */
#pragma opt_propagation off

/* condition 0x9: player a[0]'s word 4 minus script value a[1], compared (op a[3]) with a[2] */
//@ func_00199510 0x199510
static u8 func_00199510(u16 *a) {
    u8 r = 0;
    int k = a[0];
    if (func_00198010(a[3], *(int *)&T197_GS->pl[k].f04 - T197_BLK->f1BA8[a[1]], a[2])) {
        r = (u8)(a[0] == 0 ? 1 : 2);
    }
    return r;
}
#pragma opt_propagation on

/* 0x8: f60 of unit a[0] (or the players) (op a[2]) a[1] */
//@ func_001995A0 0x1995A0
static u8 func_001995A0(u16 *a) {
    u32 id = func_00185E40(a[0]);
    u8 r;
    int i;
    if (func_00185E20(id)) {
        if (a[2] >= 2) {
            r = 0;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && func_00198010(a[2], T197_U((u32)i)->f60, a[1])) {
                    r |= (u8)(i == 0 ? 1 : 2);
                }
            }
        } else {
            r = 3;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && !func_00198010(a[2], T197_U((u32)i)->f60, a[1])) {
                    r = 0;
                    break;
                }
            }
        }
    } else {
        r = 0;
        {
            T197Unit *u = T197_U(id);
            if (t197_ok(u) && func_00198010(a[2], u->f60, a[1])) {
                r = 3;
            }
        }
    }
    return r;
}

/* 0x7: f74 + 1 of unit a[0] (op a[2]) a[1] */
//@ func_00199760 0x199760
static u8 func_00199760(u16 *a) {
    u32 id = func_00185D60(a[0], 0);
    if (id < 0x184 && func_00198010(a[2], T197_U(id)->f74 + 1, a[1])) {
        return 3;
    }
    return 0;
}

/* 0x6: the percentage cur / max of unit a[0] (op a[2]) a[1] */
//@ func_001997E0 0x1997E0
static u8 func_001997E0(u16 *a) {
    u32 id = func_00185D60(a[0], 0);
    int v;
    if (id < 0x184) {
        T197Unit *u = T197_U(id);
        if (u->flags & 0x20000) {
            T197Hp *h = (T197Hp *)(D_004E5BE0.e[u->f14].data + 0x80);
            v = h->cur * 100 / h->max;
        } else {
            v = u->f4E * 100 / u->f4C;
        }
        if (func_00198010(a[2], v, a[1])) {
            return 3;
        }
    }
    return 0;
}

/* 0x5: unit a[1]'s f4A is unit a[0] (or a player) */
//@ func_001998E0 0x1998E0
static u8 func_001998E0(u16 *a) {
    u32 k;
    u32 id;
    u8 r;
    u32 t;
    int i;
    k = func_00185E40(a[0]);
    id = func_00185E40(a[1]);
    r = 0;
    if (func_00185E20(id)) {
        return 0;
    }
    t = T197_U(id)->f4A;
    {
        u8 z = t != 0x184;
        if (!z) {
            return 0;
        }
    }
    if (func_00185E20(k)) {
        for (i = 0; i < 2; i++) {
            if (D_004DEAB0.pl[i].active && i == t) {
                r |= (u8)(i == 0 ? 1 : 2);
            }
        }
    } else if (k == t) {
        r = 3;
    }
    return r;
}

/* 0x4: flag byte a[0] */
//@ func_00199A00 0x199A00
static u8 func_00199A00(u16 *a) {
    int c;
    switch (a[0]) {
    case 0: c = D_004CA8C8[0]; break;
    case 1: c = D_0058E0B3.b2 != 0; break;
    case 2: c = D_004E2FB9[0]; break;
    case 3: c = D_004E2FBA[0]; break;
    case 4: c = D_004CA8CC[0]; break;
    case 5: c = D_004CA8C9[0]; break;
    case 6: c = D_004E2FC1[0]; break;
    case 7: c = D_004E2FC2[0]; break;
    case 8: c = D_004E2FC3[0]; break;
    case 9: c = D_004CA8CA[0]; break;
    default:
        return 0;
    }
    if (T197_IS(c, a[1])) {
        return 3;
    }
    return 0;
}

/* 0x3: ObjAction object a[0] of the stage table */
//@ func_00199B00 0x199B00
static u8 func_00199B00(u16 *a) {
    int c = func_002BABF0(D_004CA8AC[0][a[0] + 0x2C]);
    if (T197_IS(c, a[1])) {
        return 3;
    }
    return 0;
}

/* 0x2: value a[0] in % of all of them (op a[2]) a[1] */
//@ func_00199B70 0x199B70
static u8 func_00199B70(u16 *a) {
    int v = a[0] >= D_004E2F84[0] ? 0 : D_004E2F88[a[0]];
    if (func_00198010(a[2], v * 100 / func_00182B70(), a[1])) {
        return 3;
    }
    return 0;
}

/* 0x1: group value of unit a[0] (op a[2]) a[1] */
//@ func_00199C20 0x199C20
static u8 func_00199C20(u16 *a) {
    u32 id = func_00185D60(a[0], 0);
    if (id < 0x184) {
        T197Unit *u = T197_U(id);
        if (u->f10 < 0x70) {
            Rec6C *g = &D_004E5BE0.grp[u->f10];
            int v;
            if (D_004E2F70[0] & 0xC) {
                v = ((T197Unit *)g->u[0])->f79 == 0 ? 0x15E : 0x28A;
            } else {
                v = g->f4C;
            }
            if (func_00198010(a[2], v, a[1])) {
                return 3;
            }
        }
    }
    return 0;
}

/* 0x0: script timer a[0] in seconds (op a[2]) a[1] */
//@ func_00199D00 0x199D00
static u8 func_00199D00(u16 *a) {
    if (func_00198010(a[2], T197_BLK->f1AE8[a[0]].b / 60, a[1])) {
        return 3;
    }
    return 0;
}

//@ func_00199D80 0x199D80
static u8 func_00199D80(T197Node *n, u32 t) {
    u8 r;
    switch (t) {
    case 0x1A: r = func_001984D0(n->a); break;
    case 0x1B: r = func_00198440(n->a); break;
    case 0x1C: r = func_001982F0(n->a); break;
    case 0x1D: r = func_00198170(n->a); break;
    case 0x1E: r = func_00198110(n->a); break;
    case 0x1F: r = func_00198090(n->a); break;
    default: r = 0; break;
    }
    return r;
}

//@ func_00199E20 0x199E20
static u8 func_00199E20(T197Node *n, u32 t) {
    u8 r;
    switch (t) {
    case 0xE: r = func_001990D0(n->a); break;
    case 0xF: r = func_00199050(n->a, 0); break;
    case 0x10: r = func_00199050(n->a, 1); break;
    case 0x11: r = func_00198FE0(n->a); break;
    case 0x12: r = func_00198EC0(n->a); break;
    case 0x13: r = func_00198E10(n->a); break;
    case 0x14: r = func_00198C20(n->a, 1); break;
    case 0x15: r = func_00198B40(n->a); break;
    case 0x16: r = func_00198C20(n->a, 0); break;
    case 0x17: r = func_00198800(n->a); break;
    case 0x18: r = func_00198610(n->a); break;
    case 0x19: r = func_00198500(n->a); break;
    default: r = 0; break;
    }
    return r;
}

//@ func_00199F30 0x199F30
static u8 func_00199F30(T197Node *n, u32 t) {
    u8 r;
    switch (t) {
    case 0x0: r = func_00199D00(n->a); break;
    case 0x1: r = func_00199C20(n->a); break;
    case 0x2: r = func_00199B70(n->a); break;
    case 0x3: r = func_00199B00(n->a); break;
    case 0x4: r = func_00199A00(n->a); break;
    case 0x5: r = func_001998E0(n->a); break;
    case 0x6: r = func_001997E0(n->a); break;
    case 0x7: r = func_00199760(n->a); break;
    case 0x8: r = func_001995A0(n->a); break;
    case 0x9: r = func_00199510(n->a); break;
    case 0xA: r = func_00199480(n->a); break;
    case 0xB: r = func_00199400(n->a); break;
    case 0xC: r = func_00199340(n->a); break;
    case 0xD: r = func_00199120(n->a); break;
    default: r = 0; break;
    }
    return r;
}

/* test a leaf */
//@ func_0019A050 0x19A050
static void func_0019A050(T197Node *n) {
    u8 r;
    u32 t = n->type;
    if (t < 0xE) {
        r = func_00199F30(n, t);
    } else if (t >= 0xE && t < 0x1A) {
        r = func_00199E20(n, t);
    } else if (t >= 0x1A && t < 0x20) {
        r = func_00199D80(n, t);
    } else {
        r = 0;
    }
    n->res = r;
}

/* test a latched leaf again (kinds 0xE..0x19, when their "again" argument is set) */
//@ func_0019A0F0 0x19A0F0
static void func_0019A0F0(T197Node *n) {
    u8 r;
    u32 t = n->type;
    if (t < 0xE || t >= 0x1A) {
        return;
    }
    r = n->res;
    switch (t) {
    case 0xE:
        if (n->a[3]) {
            r = func_001990D0(n->a);
        }
        break;
    case 0xF:
        if (n->a[2]) {
            r = func_00199050(n->a, 0);
        }
        break;
    case 0x10:
        if (n->a[2]) {
            r = func_00199050(n->a, 1);
        }
        break;
    case 0x11:
        if (n->a[2]) {
            r = func_00198FE0(n->a);
        }
        break;
    case 0x12:
        if (n->a[4]) {
            r = func_00198EC0(n->a);
        }
        break;
    case 0x13:
        if (n->a[3]) {
            r = func_00198E10(n->a);
        }
        break;
    case 0x14:
        if (n->a[7]) {
            r = func_00198C20(n->a, 1);
        }
        break;
    case 0x15:
        if (n->a[5]) {
            r = func_00198B40(n->a);
        }
        break;
    case 0x16:
        if (n->a[7]) {
            r = func_00198C20(n->a, 0);
        }
        break;
    case 0x17:
        if (n->a[5]) {
            r = func_00198800(n->a);
        }
        break;
    case 0x18:
        if (n->a[3]) {
            r = func_00198610(n->a);
        }
        break;
    case 0x19:
        if (n->a[3]) {
            r = func_00198500(n->a);
        }
        break;
    default:
        r = 0;
        break;
    }
    n->res = r;
}

/* any of the children */
//@ func_0019A2D0 0x19A2D0
static int func_0019A2D0(T197Node *n, int mode) {
    u32 i;
    int sum = 0;
    u32 cnt;
    T197Node *c;
    n->res = 0;
    cnt = n->a[0];
    for (i = 0, c = n + 1; i < cnt; i++) {
        int k = func_0019A470(c, mode);
        if (c->res != 0 && n->res != 1) {
            if (c->res == 1) {
                n->res = 1;
            } else if (n->res != 2) {
                if (c->res == 2) {
                    n->res = 2;
                } else {
                    n->res = 3;
                }
            }
        }
        c += k;
        sum += k;
    }
    return sum;
}

/* all of the children */
//@ func_0019A3C0 0x19A3C0
static int func_0019A3C0(T197Node *n, int mode) {
    u32 i;
    int sum = 0;
    u32 cnt;
    T197Node *c;
    n->res = 3;
    cnt = n->a[0];
    for (i = 0, c = n + 1; i < cnt; i++) {
        int k = func_0019A470(c, mode);
        n->res &= c->res;
        c += k;
        sum += k;
    }
    return sum;
}

/* evaluate the tree at n; returns the number of nodes it takes */
//@ func_0019A470 0x19A470
int func_0019A470(T197Node *n, int mode) {
    int k = 1;
    switch (n->type) {
    case 0xFF:
        k += func_0019A3C0(n, mode);
        break;
    case 0xFE:
        k += func_0019A2D0(n, mode);
        break;
    default:
        if (mode == 2) {
            func_0019A0F0(n);
        } else if (mode == 1 && (n->res & 3)) {
            n->res = 3;
        } else {
            func_0019A050(n);
        }
        break;
    }
    return k;
}
