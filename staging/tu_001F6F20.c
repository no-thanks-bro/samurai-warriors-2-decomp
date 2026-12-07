/* tu_001F6F20: 0x1F6F20-0x1FA130 (45 functions). Staging file (batch 124).
   The unit tu_001F6F20 is in the build as src/tu_001F6F20.c (only func_001F90B0 is C there,
   batch 10); this file holds the other 44 functions and goes in place of their INCLUDE_ASM
   lines at the merge (docs/notes/batch124.md, promotion list). func_001F90B0 stays where it
   is in src.
   A library of the battle-map units (types.h Unit88, here the view T1F6U) and of the battle
   entries (D_004E5BE0.e[], here T1F6E): who can see / reach whom on the 32 x 32 cell grid of
   the stage (D_0039C4E8, Field.h's fld_cell; here the counters T1F6Cell f08[side] / f0C[k]),
   random unit-base ids (D_004C7850 records), per-kind constants for the units and the
   entries (switches over u8 kinds), and the per-cell unit counts kept by
   func_001F9EC0 / func_001F9FC0 (leave / enter a cell). */

#include "common.h"
#include "types.h"          /* Unit88, UnitCell, D_004E5BE0, StageHdr D_0039C4E8, Chara, QVec */
#include "macros.h"         /* SPR, MIN, MAX */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "Field.h"          /* fld_cell, func_0018FA80 */
#include "tu_0018C480.h"    /* func_0018C8C0 */
#include "vu0.h"            /* vu0ScaleVector / vu0OuterProduct / vu0AddVector (0x1F89F0), vu0CopyVector (parked 0x1F6F20) */

/* ---- types ---- */

/* the unit's enum, a boolean (tu_001DB650.c's TdbBool): a test stored in it is materialised
   before the branch (`sltu; beqz`) */
typedef enum { T1F6_FALSE, T1F6_TRUE } T1F6Bool;

/* an x / z pair (copied with ld / sd; tu_001D5740.c's T57XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T1F6XZ;

/* the unit record of a battle-map unit at UnitInfo (Unit88.info) */
typedef struct {
    u8 pad00[0x1F];
    u8 f1F;             /* 0x1F kind (func_001F9030) */
} T1F6Info;

/* the record at Unit88.f04 (func_001F7D70 reads its u16 at 0x0A) */
typedef struct T1F6W {
    u8 pad00[0xA];
    u16 f0A;            /* 0x0A */
} T1F6W;

/* a unit slot (types.h Unit88, 0x88) as this unit reads it */
typedef struct T1F6U {
    struct T1F6U *f00;  /* 0x00 */
    struct T1F6W *f04;  /* 0x04 (u16 f0A: func_001F7D70) */
    T1F6Info *info;     /* 0x08 */
    u8 pad0C[4];
    u32 f10;            /* 0x10 group */
    u32 f14;            /* 0x14 index into D_004E5BE0.e */
    struct T1F6U *f18;  /* 0x18 the unit it fights */
    struct T1F6U *f1C;  /* 0x1C target unit */
    u8 pad20[8];
    T1F6XZ f28;         /* 0x28 x / z point */
    T1F6XZ f30;         /* 0x30 the same, used when flags & 0x20000 */
    T1F6XZ f38;         /* 0x38 goal point (0 = none) */
    UnitCell f40;       /* 0x40 map cell */
    u16 f42;
    u16 f44;            /* 0x44 */
    UnitCell f46;       /* 0x46 goal cell */
    u8 pad48[0x70 - 0x48];
    int f70;            /* 0x70 passed to func_0018FA80 */
    u8 f74;             /* 0x74 */
    u8 pad75[0x79 - 0x75];
    u8 f79;             /* 0x79 side */
    u8 f7A;             /* 0x7A state (3 = ...) */
    u8 f7B;             /* 0x7B kind */
    u8 f7C;             /* 0x7C */
    u8 f7D;             /* 0x7D */
    u8 pad7E[2];
    u32 flags;          /* 0x80 */
    u32 f84;            /* 0x84 */
} T1F6U; /* 0x88 */

/* the motion set of a battle entry (tu_001D5740.c's T57Mot) */
typedef struct {
    u8 pad00[6];
    u8 f06;             /* 0x06 kind (func_001F8FD0) */
    u8 pad07[0x1C - 7];
    u8 f1C;             /* 0x1C character id */
    u8 pad1D[0x28 - 0x1D];
    u32 f28;            /* 0x28 flags (func_001F9580) */
} T1F6Mot;

/* the life block of a battle entry (+0x80; tu_001D5740.c's T57Life) */
typedef struct {
    s16 f0;             /* 0x80 maximum */
    s16 f2;             /* 0x82 */
    s16 f4;             /* 0x84 */
} T1F6Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_001D5740.c's T57E) */
typedef struct T1F6E {
    u8 pad00[0xC];
    struct T1F6E *f0C;  /* 0x0C grab partner */
    T1F6U *f10;         /* 0x10 its map unit (func_001F89F0) */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x68 - 0x18];
    T1F6Mot *f68;       /* 0x68 */
    u8 pad6C[0x7A - 0x6C];
    u8 f7A;             /* 0x7A */
    u8 f7B;             /* 0x7B */
    u8 pad7C[4];
    T1F6Life f80;       /* 0x80 */
    u8 pad86[0xB8 - 0x86];
    u32 fB8;            /* 0xB8 flags */
    u32 fBC;            /* 0xBC */
} T1F6E;

#define T1F6_E(k) ((T1F6E *)&D_004E5BE0.e[k])

/* a stage cell (Field.h FldCell, 0x80) with its per-side counters */
typedef struct {
    u8 pad00[8];
    u8 f08[4];          /* 0x08 units of side k in the cell */
    u8 f0C[4];          /* 0x0C load per kind (< 0x1E free) */
} T1F6Cell;

/* MotionManager.c's MmRec (0xD0), its flag bit at 0x50 */
typedef struct {
    u8 pad00[0x50];
    s8 b50_0 : 1;       /* 0x50 */
    u8 pad51[0xD0 - 0x51];
} T1F6Mm;

/* the item records at D_00378680 + 0x1890 (12 bytes; StateShop.c's ShopDef) and the
   character rows at + 0x1550 (0x20 bytes), read through a cast view: the record offset stays
   in the load's displacement (a plain D_00378680[k * 12 + 0x1891] folds it into %lo) */
typedef struct {
    u8 f0;              /* 0x0 row of the sale list (func_001F98B0) */
    u8 f1;              /* 0x1 level (func_001F97F0) */
    u8 pad2[9];
    u8 fB;              /* 0xB (func_001F9850) */
} T1F6Def;
typedef struct {
    u8 f0;              /* 0x00 (func_001F9910) */
    u8 pad1[0x1F];
} T1F6Row;
typedef struct {
    u8 pad[0x1550];
    T1F6Row row[26];    /* 0x1550 */
    T1F6Def def[0x36];  /* 0x1890 */
} T1F6Tbl;
#define T1F6_TBL ((T1F6Tbl *)D_00378680)

/* a 0x150-byte record of D_0051F8A4 */
typedef struct {
    int f0;
    u8 pad04[0x150 - 4];
} T1F6R150;

/* ---- data (all extern) ---- */

extern u32 D_0037B400[];            /* .rodata values (func_001F7D70, 7 used) */
extern u32 D_0037B420[];            /* .rodata thresholds of rand() % 100 (7) */
extern u32 D_0037B440[];            /* .rodata values (6 used) */
extern u32 D_0037B460[];            /* .rodata thresholds (6) */
extern int D_0037B690[17];          /* .rodata unit-base ids (func_001F8DA0) */
extern int D_0037B6E0[8];           /* .rodata (func_001F8E60) */
extern int D_0037B700[4];           /* .rodata (func_001F8F10) */
extern f32 D_0037B7B0[][3];         /* .rodata per character id (func_001F9580) */
extern f32 D_0037B888[3];           /* .rodata */
extern f32 D_0037B8A0[][3];         /* .rodata */
extern T1F6XZ D_0037B8F0[][9];      /* .rodata */
extern u8 D_00397B30[][20][15];     /* .rodata (outside the unit's rows) */
extern u8 D_0038AEF0[][20][15];     /* .rodata (outside the unit's rows) */
extern T1F6R150 D_0051F8A4[];       /* .bss */
extern T1F6Mm D_004C45D0[62];       /* .bss MotionManager.c */
extern u8 D_004E2FC3[16];           /* types.h */
/* .data 0, 500, -500, 1000, -1000 (data_0035D6B0, labels D_00369110..D_00369120): the
   template of func_001F89F0's side offsets, copied whole as a T1F6D5 through a cast (element
   by element, lwc1 / swc1); the original was an initialised local array */
extern f32 D_00369110[];
/* D_004E2DC0 / D_004E2DDC / D_004E2FA8 / D_004E18C5 / D_004E2DF0 / D_004E2E38 / D_004E2E80 /
   D_004E2E88 / D_00378680 / D_004E2F70: types.h */

/* ---- functions of other units ---- */

int func_00190890(u8 *c, int k);            /* tu_00190890 (asm) */
int func_00191070(u8 *c);                   /* tu_00190F10 (asm) */
int func_0018C640(u8 *c);                   /* tu_0018C480 (asm) */
int func_001FC110(void *a, void *b);        /* StgTexture.c (void there; it returns
                                               func_001FBB50's result) */
u8 func_0016C170(int k);                    /* Weapon.c */

/* this unit (C in src/tu_001F6F20.c) */
int func_001F90B0(int x);
/* this unit, defined further down */
int func_001F75A0(T1F6U *a, T1F6U *b);
int func_001F9190(u8 type, int f);
void func_001F9580(T1F6E *e, int b, f32 *out);
int func_001F98B0(T1F6E *e);
int func_001F9910(T1F6E *e);
void func_001F9970(u8 *c, UnitCell *out);
int func_001F9AA0(u8 *c, u8 k, u8 n);
int func_001F9CC0(u8 *c, u8 k);
void func_001F9D80(u8 *c, u8 k, u8 n);
void func_001F9E20(u8 *c, u8 k, u8 n);
int func_001FA0C0(u8 *c);

/* ---- helpers ---- */

/* sc_ctrl.c's sc_unit_ok: active and none of 0xC40002 */
static inline int t1f6_unit_ok(T1F6U *u) {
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
static inline u32 t1f6_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

#define T1F6_CELL(c) ((T1F6Cell *)fld_cell(D_0039C4E8, (c)))

/* ---- functions ---- */

/* func_001F6F20: asm -- PARKED 99.0% (one addu operand order), staging/nonmatching/tu_001F6F20/func_001F6F20.c */

//@ func_001F70B0 0x1f70b0
int func_001F70B0(T1F6U *u, u8 *a, u8 *b, u8 *c) {
    if (!func_00190890(a, 0x20)) {
        return 0;
    }
    if (!func_00190890(b, 0x20) || !func_00190890(c, 0x20)) {
        return 0;
    }
    return func_0018FA80((s8 *)a, (s8 *)c, u->f70) < 4;
}

/* func_001F7160: asm */

/* func_001F75A0: asm */

//@ func_001F7B40 0x1F7B40
int func_001F7B40(T1F6U *u) {
    T1F6U *t;
    UnitCell c;
    if (!(u->f84 & 1)) {
        T1F6Bool has;
        t = u->f18;
        has = t != NULL;
        if (has && t1f6_unit_ok(t) && !(t->f84 & 2) && t->f7A != 3 && u->f79 != t->f79) {
            c.w = t->f40.w;
            if (!func_001FA0C0((u8 *)&c) && func_001F75A0(u, t)) {
                return 1;
            }
        }
    }
    return 0;
}

static inline void t1f6_c1000v(UnitCell *c, T1F6XZ p) {
    c->x = (s32)p.x / 1000;
    c->z = (s32)p.z / 1000;
}
//@ func_001F7C30 0x1f7c30
int func_001F7C30(T1F6U *u) {
    UnitCell c;
    T1F6Bool go = u->f38.x != 0.0f;
    if (go) {
        T1F6XZ *p = &u->f38;
        c.x = (s32)p->x / 1000;
        c.z = (s32)p->z / 1000;
        if (c.w != u->f46.w) {
            return 1;
        }
        if (u->f7A == 3) {
            return 1;
        }
        u->f38.x = 0.0f;
        u->f38.z = 0.0f;
        u->f84 |= 0x10;
    }
    {
        T1F6Bool has = u->f1C != NULL;
        if (has) {
            if (t1f6_unit_ok(u->f1C) && u->f1C->f7A != 3) {
                return 1;
            }
            u->f1C = NULL;
            u->f84 |= 0x10;
        }
    }
    return 0;
}

//@ func_001F7D70 0x1f7d70
int func_001F7D70(T1F6U *u) {
    int r = 0x17;
    u32 v;
    u32 i;
    if (!(u->flags & 0x1000000)) {
        if (u->flags & 8) {
            int t = u->f04 != NULL ? u->f04->f0A : r;
            if (t < 0x17) {
                r = t;
            }
        } else {
            switch ((UBaseRec *)u->info - D_004C7850[0]) {
            case 0x1E2: {
                T1F6W *w = u->f04;
                if (w != NULL) {
                    r = w->f0A;
                }
                if (r < 0x17) {
                    w->f0A = 0x17;
                } else {
                    r = 1;
                }
                break;
            }
            case 0x1E4:
            case 0x1E6: {
                T1F6U *t = u->f00;
                if (t == NULL) {
                    r = 2;
                } else if ((t->flags & 0x200) || t->f7C == 2) {
                    switch (t1f6_rand() % 3) {
                    case 0: r = 2; break;
                    case 1: r = 3; break;
                    default: r = 4; break;
                    }
                } else if (t->flags & 0x400) {
                    switch (t1f6_rand() % 3) {
                    case 0: r = 1; break;
                    case 1: r = 2; break;
                    default: r = 3; break;
                    }
                } else {
                    r = 1;
                }
                break;
            }
            case 0x1F9: case 0x1FA: case 0x1FB: case 0x1FC: case 0x1FD:
            case 0x227: case 0x229: case 0x22B: case 0x22D: case 0x22F: case 0x231: case 0x233:
                v = t1f6_rand() % 100;
                for (i = 0; i < 7; i++) {
                    if (v < D_0037B420[i]) {
                        return D_0037B400[i];
                    }
                }
                break;
            default:
                v = t1f6_rand() % 100;
                for (i = 0; i < 6; i++) {
                    if (v < D_0037B460[i]) {
                        return D_0037B440[i];
                    }
                }
                break;
            }
        }
    }
    return r;
}

//@ func_001F80E0 0x1F80E0
int func_001F80E0(int a) {
    switch (a) {
    case 0: return 0;
    case 1: case 18: case 21: case 22: case 23: return 1;
    case 2: return 2;
    case 3: case 17: return 3;
    case 4: case 24: return 4;
    case 5: case 25: return 5;
    case 6: case 7: case 14: case 27: case 44: return 6;
    case 8: case 15: case 19: case 20: case 26: case 28: case 35: return 7;
    case 9: case 16: case 34: case 38: case 40: case 47: return 0xD;
    case 10: case 29: return 8;
    case 11: return 9;
    case 12: case 31: return 0xA;
    case 13: case 33: case 36: case 37: case 39: case 41: case 43: case 46: return 0xE;
    case 30: case 45: return 0xC;
    case 32: case 42: return 0xB;
    }
    return 0;
}

//@ func_001F8190 0x1F8190
int func_001F8190(int a) {
    switch (a) {
    case 0: case 19: return 1;
    case 1: case 2: case 20: return 0;
    case 3: case 21: return 2;
    case 4: case 22: return 3;
    case 5: case 23: return 4;
    case 6: case 16: case 24: return 5;
    case 7: case 17: case 25: return 6;
    case 8: case 9: case 15: case 26: return 7;
    case 10: case 27: return 9;
    case 11: case 12: case 13: case 14: case 18: case 28: return 8;
    }
    return 8;
}

/* func_001F8220: asm */

/* func_001F8580: asm -- PARKED 95.2% (CSE of the test load), staging/nonmatching/tu_001F6F20/func_001F8580.c */

//@ func_001F8870 0x1F8870
void func_001F8870(Chara *o) {
    if (t1f6_rand() % 100 < 4) {
        T1F6Life *l = &T1F6_E(o->f178)->f80;
        s16 v = l->f2 - 1;
        if (v > 0) {
            l->f2 = MAX(MIN(l->f0, v), 0);
            if (l->f4 < l->f2) {
                l->f4 = l->f2;
            }
        }
    }
}

//@ func_001F8970 0x1F8970
int func_001F8970(int fl) {
    u32 pct;
    if (fl & 2) {
        pct = 40;
    } else if (fl & 4) {
        pct = 20;
    } else if (fl & 8) {
        pct = 10;
    } else {
        return 0;
    }
    return t1f6_rand() % 100 < pct;
}

/* the five side offsets of func_001F89F0 (copied from the .data template D_00369110) */
typedef struct { f32 a, b, c, d, e; } T1F6D5;

//@ func_001F89F0 0x1f89f0
void func_001F89F0(T1F6E *e, UnitCell *out) {
    UnitCell c1;
    UnitCell c2;
    T1F6XZ xz;
    QVec p;
    QVec a;
    QVec dir;
    QVec b;
    QVec side;
    T1F6D5 d;
    u32 i;
    QVec *pos;
    d = *(T1F6D5 *)D_00369110;
    pos = &e->f14->f40;
    vu0ScaleVector(&dir, &e->f14->f70, -1.0f);
    vu0OuterProduct(&side, &dir, &SPR(QVec, 0x10));
    for (i = 0; i < 10; i++) {
        vu0ScaleVector(&a, &dir, (i & 1) == 0 ? 500.0f : 1000.0f);
        vu0ScaleVector(&b, &side, ((f32 *)&d)[i >> 1]);
        vu0AddVector(&a, &a, &b);
        vu0AddVector(&p, pos, &a);
        func_00191510(&xz, &p);
        out->x = (s32)xz.x / 1000;
        out->z = (s32)xz.z / 1000;
        if (func_0018C640((u8 *)out)) {
            c1.x = (s32)xz.x / 5000;
            c1.z = (s32)xz.z / 5000;
            func_00191510(&xz, pos);
            c2.x = (s32)xz.x / 5000;
            c2.z = (s32)xz.z / 5000;
            if (func_0018FA80((s8 *)&c1, (s8 *)&c2, 0) <= 2) {
                return;
            }
        }
    }
    func_001F9970((u8 *)&e->f10->f40, out);
}

//@ func_001F8CE0 0x1F8CE0
int func_001F8CE0(int id) {
    UBaseRec *r = &D_004C7850[0][id];
    if (D_0051F8A4[r->f06].f0 && D_004C45D0[r->f07].b50_0 && func_0016C170(r->f09)) {
        return 1;
    }
    return 0;
}

//@ func_001F8DA0 0x1F8DA0
int func_001F8DA0(void) {
    u32 i;
    u32 r = t1f6_rand() % 17;
    for (i = 0; i < 17; i++) {
        int id = D_0037B690[(i + r) % 17];
        if (!!func_001F8CE0(id)) {
            return id;
        }
    }
    return 0x252;
}

//@ func_001F8E60 0x1F8E60
int func_001F8E60(void) {
    u32 i;
    u32 r = t1f6_rand() % 8;
    for (i = 0; i < 8; i++) {
        int id = D_0037B6E0[(i + r) % 8];
        if (!!func_001F8CE0(id)) {
            return id;
        }
    }
    return func_001F8DA0();
}

//@ func_001F8F10 0x1F8F10
int func_001F8F10(void) {
    u32 i;
    u32 r;
    if (func_001F8CE0(0x221)) {
        return 0x221;
    }
    r = t1f6_rand() % 4;
    for (i = 0; i < 4; i++) {
        int id = D_0037B700[(i + r) % 4];
        if (!!func_001F8CE0(id)) {
            return id;
        }
    }
    return func_001F8DA0();
}

//@ func_001F8FD0 0x1F8FD0
int func_001F8FD0(T1F6E *e) {
    switch (e->f68->f06) {
    case 5:
        return func_001F8F10();
    case 0x12:
        return func_001F8E60();
    }
    return 0x252;
}

//@ func_001F9030 0x1F9030
u8 func_001F9030(T1F6U *u) {
    if (u->flags & 0x30) {
        switch (D_004E18C5[0]) {
        case 0: return 7;
        case 1: return 5;
        case 2: return 4;
        case 3: return 3;
        }
        return 5;
    }
    return u->info->f1F;
}

//@ func_001F9120 0x1F9120
int func_001F9120(u8 a) {
    switch (a) {
    case 0: return 0;
    case 1: return 0xF0;
    case 2: return 0x168;
    case 3: return 0x1E0;
    case 4: return 0xF0;
    }
    return 0xF0;
}

//@ func_001F9190 0x1f9190
int func_001F9190(u8 type, int f) {
    switch (type) {
    case 0: return 1;
    case 1: return f ? 4 : 1;
    case 2: return 5;
    case 3: return 6;
    case 4: return f ? 4 : 2;
    }
    return 1;
}

//@ func_001F9230 0x1F9230
void func_001F9230(u8 k, f32 *out) {
    switch (k) {
    case 0: *out = 1.0f; break;
    case 1: *out = 3.0f; break;
    case 2: *out = 2.0f; break;
    case 3: *out = 1.5f; break;
    case 4: *out = 1.2f; break;
    case 5: *out = 0.8f; break;
    case 6: *out = 0.6f; break;
    default: *out = 1.0f; break;
    }
}

//@ func_001F92D0 0x1F92D0
int func_001F92D0(void) {
    switch (D_004E18C5[0]) {
    case 0: return 0x14;
    case 1: return 0xC;
    case 2: return 9;
    case 3: return 7;
    }
    return 0xC;
}

//@ func_001F9330 0x1F9330
int func_001F9330(T1F6E *e) {
    switch (func_001F9910(e)) {
    case 0: return 0;
    case 1: return -2;
    case 2: return 2;
    }
    return 0;
}

//@ func_001F9390 0x1F9390
int func_001F9390(T1F6E *e) {
    switch (func_001F98B0(e)) {
    case 8: return -3;
    case 0: case 1: case 10: return -2;
    case 2: case 3: return -1;
    case 4: case 5: return 0;
    case 9: return 1;
    case 6: case 7: return 2;
    }
    return 0;
}

//@ func_001F9410 0x1f9410
f32 func_001F9410(T1F6E *e, int b) {
    f32 d;
    switch (func_001F98B0(e)) {
    case 0: case 1: case 4: case 5: case 8: case 9: case 10:
        d = 500.0f;
        break;
    case 2: case 3:
        d = 600.0f;
        break;
    case 6: case 7:
        d = 400.0f;
        break;
    default:
        d = 500.0f;
        break;
    }
    d = d * d;
    if (e->f68->f1C == 12) {
        T1F6Bool k;
        T1F6Life *l;
        T1F6Life *o;
        T1F6Bool low;
        if (e->fB8 & 0x20) {
            k = T1F6_FALSE;
        } else {
            k = T1F6_TRUE;
        }
        l = &e->f80;
        o = &T1F6_E(k)->f80;
        low = o->f2 < MIN(o->f0 / 4, 50);
        if (low && l->f2 * 4 >= l->f0) {
            d *= 0.67f;
        }
    }
    if (b) {
        d *= 9.0f;
    }
    return d;
}

//@ func_001F9580 0x1F9580
void func_001F9580(T1F6E *e, int b, f32 *out) {
    f32 *t;
    if (e->fB8 & 0x2000) {
        u32 f = e->f68->f28;
        int k;
        if (f & 4) {
            k = 0;
        } else if (f & 8) {
            k = 1;
        } else if (f & 0x10) {
            k = 2;
        } else if (f & 0x20) {
            k = 3;
        } else if (f & 0x40) {
            k = 4;
        } else if (f & 0x80) {
            k = 5;
        } else {
            k = 0;
        }
        t = D_0037B8A0[k];
    } else if (b) {
        t = D_0037B888;
    } else {
        t = D_0037B7B0[e->f68->f1C];
    }
    out[0] = t[0];
    out[1] = t[1];
    out[2] = t[2];
}

//@ func_001F9680 0x1F9680
void func_001F9680(T1F6E *e, int b, int c, f32 *out) {
    u32 i;
    func_001F9580(e, b, out);
    for (i = 0; i < 3; i++) {
        if (c) {
            out[i] += 300.0f;
        }
        out[i] = out[i] * out[i];
    }
}

//@ func_001F96F0 0x1f96f0
u8 *func_001F96F0(T1F6E *e) {
    if ((e->fB8 & 0x10) && (D_004E2F70[0] & 8)) {
        T1F6Bool has = e->f0C != NULL;
        int b = e->f7B;
        u8 k = has ? 4 : e->f7A;
        return D_00397B30[k][b];
    } else {
        T1F6Bool has = e->f0C != NULL;
        int b = e->f7B;
        u8 k = has ? 4 : e->f7A;
        return D_0038AEF0[k][b];
    }
}

//@ func_001F97C0 0x1F97C0
T1F6XZ *func_001F97C0(int a, int b) {
    return &D_0037B8F0[a][b];
}

//@ func_001F97F0 0x1F97F0
u8 func_001F97F0(T1F6E *e) {
    int k;
    if (e->fB8 & 0x20) {
        k = D_004E2E80[0];
    } else if (e->fB8 & 0x40) {
        k = D_004E2E88[0];
    } else {
        return 0;
    }
    return T1F6_TBL->def[k].f1;
}

//@ func_001F9850 0x1F9850
u8 func_001F9850(T1F6E *e) {
    int k;
    if (e->fB8 & 0x20) {
        k = D_004E2E80[0];
    } else if (e->fB8 & 0x40) {
        k = D_004E2E88[0];
    } else {
        return 0;
    }
    return T1F6_TBL->def[k].fB;
}

//@ func_001F98B0 0x1F98B0
int func_001F98B0(T1F6E *e) {
    int k;
    if (e->fB8 & 0x20) {
        k = D_004E2E80[0];
    } else if (e->fB8 & 0x40) {
        k = D_004E2E88[0];
    } else {
        return 0;
    }
    return T1F6_TBL->def[k].f0;
}

//@ func_001F9910 0x1F9910
int func_001F9910(T1F6E *e) {
    int k;
    if (e->fB8 & 4) {
        k = D_004E2DF0[0];
    } else if (e->fB8 & 8) {
        k = D_004E2E38[0];
    } else {
        return 0;
    }
    return T1F6_TBL->row[k].f0;
}

//@ func_001F9970 0x1f9970
void func_001F9970(u8 *c, UnitCell *out) {
    UnitCell t;
    u32 i = 0;
    u32 r = t1f6_rand() % 25;
    u8 *cz = c + 1;
    for (; i < 25; i++) {
        t.x = r % 5;
        t.z = r / 5;
        t.x += (u8)(c[0] * 5);
        t.z += (u8)(*cz * 5);
        if (!!func_0018C640((u8 *)&t)) {
            out->w = t.w;
            return;
        }
        r = (r + 1) % 25;
    }
    out->w = t.w;
}

//@ func_001F9AA0 0x1f9aa0
int func_001F9AA0(u8 *c, u8 k, u8 n) {
    T1F6Cell *p;
    u32 i;
    u32 sum;
    if (func_001FA0C0(c)) {
        return 0;
    }
    p = T1F6_CELL(c);
    if (n + ((u8 *)p + k)[0xC] >= 0x1E) {
        return 0;
    }
    sum = n;
    for (i = 0; i < 3; i++) {
        sum += p->f0C[(u8)i];
        if (sum > 0x2D) {
            return 0;
        }
    }
    return 1;
}

//@ func_001F9BB0 0x1f9bb0
int func_001F9BB0(u8 *c, T1F6U *u) {
    T1F6Cell *p;
    u8 k;
    if (func_001FA0C0(c)) {
        return 0;
    }
    if (!(u->f84 & 8) && ((u->flags & 0x9B0) || (u->f84 & 4))) {
        return 1;
    }
    k = u->f79;
    p = T1F6_CELL(c);
    if (p->f08[k] >= 6) {
        return 0;
    }
    return func_001F9AA0(c, k, u->f74 + 1);
}

//@ func_001F9CC0 0x1f9cc0
int func_001F9CC0(u8 *c, u8 k) {
    T1F6Cell *p;
    u8 *q;
    if (func_001FA0C0(c)) {
        return 0;
    }
    p = T1F6_CELL(c);
    q = (u8 *)p + k;
    if (q[8] >= 6) {
        return 0;
    }
    return q[0xC] < 0x1E;
}

//@ func_001F9D80 0x1f9d80
void func_001F9D80(u8 *c, u8 k, u8 n) {
    T1F6Cell *p = T1F6_CELL(c);
    if (p != NULL) {
        int m = n;
        u8 *q = (u8 *)p + k;
        if (q[0xC] >= m) {
            q[0xC] = q[0xC] - m;
        } else {
            q[0xC] = 0;
        }
    }
}

//@ func_001F9E20 0x1f9e20
void func_001F9E20(u8 *c, u8 k, u8 n) {
    T1F6Cell *p = T1F6_CELL(c);
    if (p != NULL) {
        u8 *q = (u8 *)p + k;
        int v = q[0xC] + n;
        if (v < 0xFF) {
            q[0xC] = v;
        } else {
            q[0xC] = 0xFF;
        }
    }
}

//@ func_001F9EC0 0x1f9ec0
void func_001F9EC0(T1F6U *u) {
    UnitCell c;
    T1F6Cell *p;
    if (t1f6_unit_ok(u) && !(u->flags & 0x1B0)) {
        c.w = u->f40.w;
        p = T1F6_CELL((u8 *)&c);
        if (p != NULL) {
            u8 k = u->f79;
            u8 *q = (u8 *)p + k;
            if (q[8] > 0) {
                q[8] = q[8] - 1;
            }
            func_001F9D80((u8 *)&c, k, u->f74 + 1);
        }
    }
}

//@ func_001F9FC0 0x1f9fc0
void func_001F9FC0(T1F6U *u) {
    UnitCell c;
    T1F6Cell *p;
    if (t1f6_unit_ok(u) && !(u->flags & 0x1B0)) {
        c.w = u->f40.w;
        p = T1F6_CELL((u8 *)&c);
        if (p != NULL) {
            u8 k = u->f79;
            u8 *q = (u8 *)p + k;
            if (q[8] < 0xFF) {
                q[8] = q[8] + 1;
            }
            func_001F9E20((u8 *)&c, k, u->f74 + 1);
        }
    }
}

//@ func_001FA0C0 0x1FA0C0
int func_001FA0C0(u8 *c) {
    return T1F6_CELL(c) == NULL;
}
