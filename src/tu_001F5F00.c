/* tu_001F5F00: written from scratch in staging (batch 182, harness only), promoted in batch 184.
   The file map's row 0x1F5F00-0x1F6F20 (11 functions); boundary: docs/notes/batch182.md, "Unit
   boundary".

   func_001F5F00 / func_001F5FA0 are defined on types.h's Unit88 and its prototypes (batch 184:
   Unit88 got the members f78 / f7F). A Unit88 * parameter copied into a T1F5U * local, or read
   through a `((T1F5U *)arg)` macro, swaps the registers of the unit and the value (48.8% /
   65.9%); the direct members match. The other setters still read the slot through T1F5U.

   More setters of the battle-map units (types.h Unit88, D_004E5BE0.unit[0x184]; here the
   view T1F5U, as tu_001F2180.c's T1F2U) that sc_ctrl.c's script and tu_001DB650.c call: the
   kind (func_001F5F00), the side (func_001F5FA0; func_001F61B0 moves a whole side), the move
   kind with its goal (func_001F6240), the map-cell mark (func_001F63F0), stop / restart
   (func_001F64D0 / func_001F6470), percentage changes of the attack / defence / troops
   (func_001F6660 / func_001F6560 / func_001F6760) and a percentage change of the troops
   (func_001F6A10: the unit's own, or with flag 0x20000 those of its officer's entry
   D_004E5BE0.e[f14] and of that entry's list).

   No data of its own; everything is extern. */

#include "common.h"
#include "macros.h"         /* MIN, MAX */
#include "types.h"          /* Unit88, UnitCell, Big4E5BE0 D_004E5BE0, D_004CA8C0, D_004E2FAC, func_001F5F00 / 5FA0 / 6240 / 6470 / 64D0 / 6560 / 6660 / 6760 / 6A10 */
#include "tu_001F2180.h"    /* func_001F4880 */
#include "tu_0021DBE0.h"    /* func_0021E060 */

/* ---- types ---- */

/* a stored test is materialised before the branch (`sltu; beqz`), tu_001F2180.c's T1F2Bool */
typedef enum { T1F5_FALSE, T1F5_TRUE } T1F5Bool;

/* an x / z pair (copied with ld / sd) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T1F5XZ;

/* the object at Unit88 + 4 */
typedef struct {
    u8 pad00[8];
    u16 f08;            /* 0x08 the unit's kind */
    u8 pad0A[0x16 - 0xA];
    u8 f16;             /* 0x16 the unit's side */
    u8 pad17;
    u8 f18;             /* 0x18 */
} T1F5W;

/* a unit slot (types.h Unit88, 0x88) as this unit reads it */
typedef struct T1F5U {
    struct T1F5U *f00;  /* 0x00 group leader */
    T1F5W *f04;         /* 0x04 */
    void *f08;          /* 0x08 */
    void *f0C;          /* 0x0C */
    u32 f10;            /* 0x10 group (index into D_004E5BE0.grp, < 0x70) */
    u32 f14;            /* 0x14 index into D_004E5BE0.e (flag 0x20000) */
    struct T1F5U *f18;  /* 0x18 the unit it fights */
    struct T1F5U *f1C;  /* 0x1C target unit */
    f32 f20;            /* 0x20 */
    f32 f24;            /* 0x24 */
    T1F5XZ f28;         /* 0x28 x / z point */
    T1F5XZ f30;         /* 0x30 the same, used when flags & 0x20000 */
    T1F5XZ f38;         /* 0x38 goal point (x = 0: none) */
    UnitCell f40;       /* 0x40 map cell */
    UnitCell f42;       /* 0x42 */
    UnitCell f44;       /* 0x44 goal cell (5000 units) */
    UnitCell f46;       /* 0x46 */
    UnitCell f48;       /* 0x48 goal cell (1000 units) */
    u16 f4A;            /* 0x4A */
    s16 f4C;            /* 0x4C troops (maximum) */
    s16 f4E;            /* 0x4E troops */
    s16 f50;            /* 0x50 */
    s16 f52;            /* 0x52 */
    s16 f54;            /* 0x54 attack */
    s16 f56;            /* 0x56 defence */
    f32 f58;            /* 0x58 */
    f32 f5C;            /* 0x5C */
    u8 pad60[0xC];
    int f6C;            /* 0x6C frame of the last update (D_004E2FAC) */
    int f70;            /* 0x70 */
    u8 f74;             /* 0x74 */
    u8 pad75[3];
    u8 f78;             /* 0x78 kind */
    u8 f79;             /* 0x79 side */
    u8 f7A;             /* 0x7A state */
    u8 f7B;             /* 0x7B move kind */
    u8 f7C;             /* 0x7C */
    u8 f7D;             /* 0x7D */
    u8 f7E;             /* 0x7E */
    u8 f7F;             /* 0x7F (func_001F8190 of the kind) */
    u32 flags;          /* 0x80 */
    u32 f84;            /* 0x84 */
} T1F5U; /* 0x88 */

/* the troop counts of an entry T1F5E */
typedef struct {
    s16 max;            /* 0x80 maximum */
    s16 cur;            /* 0x82 */
    s16 peak;           /* 0x84 */
} T1F5Tr;

/* Big4E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_001DB650.c's TdbE) */
typedef struct T1F5E {
    u8 pad00[4];
    struct T1F5E *f04;  /* 0x04 next */
    u8 pad08[0x80 - 8];
    T1F5Tr f80;         /* 0x80 troops */
    u8 pad86[0xC0 - 0x86];
} T1F5E;

#define T1F5_POS(u) (((u)->flags & 0x20000) ? &(u)->f30 : &(u)->f28)

/* ---- data (all extern) ---- */

extern int D_004FC4CC[];            /* .bss: units per side (tu_001F2180.c) */
extern int D_004FC4C0[];            /* .bss: [0..2] the most units a side had, [3..5] = D_004FC4CC */

/* ---- functions of other units ---- */

void func_001C02B0(T1F5U *u);       /* tu_001BF8E0.c */
void func_001C1470(T1F5U *u);       /* tu_001BF8E0.c */
int func_001F8190(int a);           /* tu_001F6F20.c */
void func_001F9EC0(T1F5U *u);       /* tu_001F6F20.c */
void func_001F9FC0(T1F5U *u);       /* tu_001F6F20.c */

/* ---- this unit ---- */

void func_001F61B0(u8 side, int a);
void func_001F63F0(T1F5U *u);

/* the value is masked at each use (no common subexpression): the test as `a & 0xFF`, the
   halfword store as `(u16)a & 0xFF`, the call's argument as `(u8)a` */
//@ func_001F5F00 0x1f5f00
void func_001F5F00(Unit88 *u, int a) {
    u32 f;
    if ((a & 0xFF) != u->f78) {
        f = u->flags & 0x20000;
        if (f) {
            func_001C02B0((T1F5U *)u);
        }
        func_001F9EC0((T1F5U *)u);
        u->f78 = a;
        if (u->f04 != NULL) {
            ((T1F5W *)u->f04)->f08 = (u16)a & 0xFF;
        }
        u->f7F = func_001F8190((u8)a);
        func_001F9FC0((T1F5U *)u);
        if (f) {
            func_001C1470((T1F5U *)u);
        }
    }
}

//@ func_001F5FA0 0x1f5fa0
void func_001F5FA0(Unit88 *u, int a) {
    u32 f;
    u32 g;
    int n;
    if ((u8)a != u->f79) {
        f = u->flags & 0x20000;
        if (f) {
            func_001C02B0((T1F5U *)u);
        }
        func_001F9EC0((T1F5U *)u);
        g = u->flags & 8;
        if (!g && !(u->flags & 0x200000) && D_004FC4CC[u->f79] > 0) {
            D_004FC4CC[u->f79]--;
        }
        if (u->f79 == 0) {
            u->f84 |= 0x10000;
        }
        u->f79 = a;
        if (u->f04 != NULL) {
            ((T1F5W *)u->f04)->f16 = (s8)a;
        }
        if (u->flags & 0x400000) {
            func_001F63F0((T1F5U *)u);
        }
        {
            T1F5Bool has = u->f18 != NULL;
            if (has) {
                func_001F4880(u, u->f18, 0);
                u->f18 = NULL;
                u->f84 |= 0x10;
            }
        }
        u->f1C = NULL;
        u->f84 |= 0x10;
        u->f7A = 0;
        if ((u->flags & 0x1800) && u->f10 < 0x70) {
            Rec6C *r = &D_004E5BE0.grp[u->f10];
            D_004CA8C0[0] = 1;
            r->f34[0] = NULL;
            r->f34[1] = NULL;
            r->f34[2] = NULL;
            r->f34[3] = NULL;
            r->f34[4] = NULL;
        }
        /* D_004FC4C0[0..2] / [3..5] (= D_004FC4CC) as one array: the store of the new count
           must stay before the load of the maximum (they may alias), and the two bases are
           built apart (D_004FC4C0 + 0xC + 4 * k); `(u8)a + 3` keeps the masked value in a
           saved register instead */
        if (!g) {
            n = ++D_004FC4C0[(a & 0xFF) + 3];
            if (D_004FC4C0[a & 0xFF] < n) {
                D_004FC4C0[a & 0xFF] = n;
            }
        }
        func_001F9FC0((T1F5U *)u);
        if (f) {
            func_001C1470((T1F5U *)u);
        }
    }
}

//@ func_001F61B0 0x1f61b0
void func_001F61B0(u8 side, int a) {
    u32 i;
    for (i = 4; i < 0x184; i++) {
        if ((D_004E5BE0.unit[i].flags & 1) && D_004E5BE0.unit[i].f79 == side) {
            func_001F5FA0(&D_004E5BE0.unit[i], a);
        }
    }
}

//@ func_001F6240 0x1f6240
void func_001F6240(Unit88 *arg, int a) {
    T1F5U *u = (T1F5U *)arg;
    T1F5XZ p;
    UnitCell c;
    UnitCell b;
    u->f7B = a;
    /* two switches (an if `== 4 || == 3` becomes one range test); the compare chain runs in
       reverse source order, so `case 3:` comes first for the original's test of 4 first */
    switch ((u8)a) {
    case 3:
    case 4:
        u->f38 = *T1F5_POS(u);
        u->f84 |= 0x10;
        break;
    }
    switch ((u8)a) {
    case 3:
    case 4:
        p = *T1F5_POS(u);
        u->f38 = p;
        u->f84 |= 0x10;
        c.x = (s32)p.x / 1000;
        c.z = (s32)p.z / 1000;
        b.x = (s32)p.x / 5000;
        b.z = (s32)p.z / 5000;
        u->f44.w = b.w;
        u->f48.w = c.w;
        u->f84 &= ~0x80000;
        u->f84 |= 0x100000;
        break;
    default:
        u->f38.x = 0;
        u->f38.z = 0;
        u->f84 |= 0x10;
        u->f44.x = 0;
        u->f44.z = 0;
        u->f1C = NULL;
        u->f84 |= 0x10;
        u->f48.x = 0;
        u->f48.z = 0;
        break;
    }
}

//@ func_001F63F0 0x1f63f0
void func_001F63F0(T1F5U *u) {
    u8 *c;
    if (u->flags & 0x400000) {
        c = func_0021E060((u8 *)&u->f40);
        if (c != NULL) {
            if ((u->flags & 0x40002) || (u->f84 & 0x400)) {
                c[1] = 0xFF;
            } else {
                c[1] = u->f79;
            }
        }
    }
}

//@ func_001F6470 0x1f6470
void func_001F6470(Unit88 *arg) {
    T1F5U *u = (T1F5U *)arg;
    u->flags &= ~0x40000;
    u->f6C = D_004E2FAC[0];
    func_001F9FC0(u);
    if (u->flags & 0x400000) {
        func_001F63F0(u);
    }
}

//@ func_001F64D0 0x1f64d0
void func_001F64D0(Unit88 *arg) {
    T1F5U *u = (T1F5U *)arg;
    if (u->flags & 0x20000) {
        func_001C02B0(u);
    }
    func_001F9EC0(u);
    u->flags |= 0x40000;
    {
        T1F5Bool has = u->f18 != NULL;
        if (has) {
            func_001F4880((Unit88 *)u, (Unit88 *)u->f18, 0);
        }
    }
    if (u->flags & 0x400000) {
        func_001F63F0(u);
    }
}

//@ func_001F6560 0x1f6560
void func_001F6560(Unit88 *arg, int a) {
    T1F5U *u = (T1F5U *)arg;
    s16 v;
    if (u->flags & 0x20000) {
        func_001C02B0(u);
    }
    v = MAX(MIN(1000, u->f56 + u->f56 * a / 100), 1);
    u->f56 = MAX(MIN(1000, v), 1);
}

//@ func_001F6660 0x1f6660
void func_001F6660(Unit88 *arg, int a) {
    T1F5U *u = (T1F5U *)arg;
    s16 v;
    if (u->flags & 0x20000) {
        func_001C02B0(u);
    }
    v = MAX(MIN(1000, u->f54 + u->f54 * a / 100), 1);
    u->f54 = MAX(MIN(1000, v), 1);
}

/* the new value in an int local, cast to s16 at each use: an s16 local is kept in a register,
   while the original redoes the sign extension from the int at the second use */
//@ func_001F6760 0x1f6760
void func_001F6760(Unit88 *arg, int a) {
    T1F5U *u = (T1F5U *)arg;
    int n;
    if (u->flags & 0x20000) {
        func_001C02B0(u);
    }
    n = MAX(MIN(1000, u->f4C + u->f4C * a / 100), 0);
    u->f4C = MAX(MIN(1000, (s16)n), 0);
    u->f4E = MAX(MIN(u->f4C, (s16)n), 0);
    n = MAX(MIN(10000, u->f50 + u->f50 * a / 100), 0);
    u->f50 = MAX(MIN(10000, (s16)n), 0);
    n = u->f52 + u->f52 * a / 100;
    u->f52 = MAX(MIN(u->f50, (s16)n), 0);
}

/* Raises the troops of a unit by a percent of their maximum: an officer's own and its list's, or
   a troop unit's two counts (with b the second one follows the first) */
//@ func_001F6A10 0x1f6a10
void func_001F6A10(Unit88 *arg, int a, int b, int c) {
    T1F5U *u = (T1F5U *)arg;
    T1F5E *p;
    T1F5E *e;
    T1F5Tr *t;
    int n;
    s16 v;
    if (c && (u->flags & 0x20000)) {
        return;
    }
    if (u->flags & 0x20000) {
        e = (T1F5E *)&D_004E5BE0.e[u->f14];
        t = &e->f80;
        n = t->cur + t->max * a / 100;
        v = MAX(MIN(t->max, n), 1);
        t->cur = MAX(MIN(t->max, v), 0);
        if (t->peak < t->cur) {
            t->peak = t->cur;
        }
        if (b) {
            return;
        }
        for (p = e->f04; p != NULL; p = p->f04) {
            t = &p->f80;
            n = t->cur + t->max * a / 100;
            v = MAX(MIN(t->max, n), 1);
            t->cur = MAX(MIN(t->max, v), 0);
            if (t->peak < t->cur) {
                t->peak = t->cur;
            }
        }
    } else {
        s16 max = u->f4C;
        s16 old = u->f4E;
        s16 cur;
        s16 add;
        s16 max2;
        s16 cur2;
        n = old + max * a / 100;
        cur = MAX(MIN(max, n), 1);
        u->f4E = MAX(MIN(max, cur), 0);
        cur2 = u->f52;
        if (b) {
            n = cur2 + (cur - old);
            add = MAX(MIN(u->f50, n), 1);
            u->f52 = MAX(MIN(u->f50, add), 0);
        } else {
            s16 cap = u->f50;
            max2 = cap - max;
            max2 = max2 / 9 * u->f74;
            n = cur2 - old + max2 * a / 100;
            add = MAX(MIN(max2, n), 1);
            n = cur + add;
            u->f52 = MAX(MIN(cap, (s16)n), 0);
        }
    }
}
