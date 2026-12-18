/* tu_002F5C40: written from scratch in batch 158 (staging), a C unit since batch 157.
   The file map's row 0x2F5C40-0x2F75C0 (21 functions); boundary: docs/notes/batch158.md, "Unit boundary".

   The officers' fight routines of the character kinds 8 to 11 (the battle entries of
   D_004E5BE0.e[], types.h Obj4F5940; here the view T2F5E = tu_002413E0.c's T241E,
   tu_0020A1F0.c's T20AE): tu_0020A1F0's func_0020C430 picks a routine by the kind
   e->f68->f1C - kind 8 func_002F6B50, kind 9 func_002F7520, kind 10 func_002F5DA0, kind 11
   func_002F7010 - and each routine switches on the distance class e->f7C (0..3), as the kinds
   of tu_002413E0 do. The four kinds share this file's helpers: the musou-or-heal test
   func_002F6680 (with the life chance func_002F6430), the step away / around the target
   func_002F5E40, the attack starts func_002F63A0 / func_002F7210 (combo lengths
   func_002F5FF0 / func_002F6170 / func_002F70B0), the far-class routines func_002F6AC0 /
   func_002F6AE0 (with the item use func_002F6540). They call tu_002413E0's shared helpers
   (func_00242860, func_00242E20, func_00242FC0, func_00242A10, func_00242CB0, func_00243530)
   and tu_0020A1F0's entry actions.

   Data: only the .rodata table D_0038F900 (int [4][4], read by func_002F6540; the file map's
   row 0x38F900-0x38F940), kept extern; everything else is game state owned elsewhere. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Act, D_004E2F70, D_004E18C5 */
#include "macros.h"         /* SPR, MIN, MAX */
#include "vu0.h"            /* vu0SubVector / vu0ScaleVector / vu0OuterProduct / vu0DistanceXZ / vu0Distance2XZ */
#include "tu_00258A10.h"    /* func_0025C020 */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T2F5XZ;

/* the record a battle entry points to (e->f68; tu_002413E0.c's T241Rec) */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C character kind */
} T2F5Rec;

/* the life block of a battle entry (+0x80; tu_002413E0.c's T241Life) */
typedef struct {
    s16 f0;             /* 0x80 life maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou maximum */
    s16 f8;             /* 0x88 musou */
} T2F5Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T2F5E {
    struct T2F5E *f00;  /* 0x00 */
    struct T2F5E *f04;  /* 0x04 */
    struct T2F5E *f08;  /* 0x08 the entry it targets */
    struct T2F5E *f0C;  /* 0x0C grab partner */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T2F5XZ f18;         /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T2F5XZ f30;         /* 0x30 */
    u8 pad38[0x68 - 0x38];
    T2F5Rec *f68;       /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T2F5Life f80;       /* 0x80 */
    u8 pad8A[0xA4 - 0x8A];
    u16 fA4;            /* 0xA4 (func_002F6680: no musou while nonzero) */
    u8 padA6[0xB8 - 0xA6];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2F5E; /* 0xC0 */

/* the unit's boolean (tu_002413E0.c's T241Bool): a test stored in it is materialised */
typedef enum { T2F5_FALSE, T2F5_TRUE } T2F5Bool;

/* ---- data (all extern) ---- */

extern const int D_0038F900[][4];   /* .rodata: per D_004E18C5 the item thresholds */

/* ---- functions of other units ---- */

u8 *func_001F96F0(T2F5E *e);                        /* tu_001F6F20.c (T1F6E *) */
void func_0020D840(T2F5E *e, int k);                /* tu_0020A1F0.c (T20AE *) */
void func_0020D970(T2F5E *e, QVec *d, int k);
void func_0020D9B0(T2F5E *e, u32 m);
void func_0020EC00(T2F5E *e);
void func_00210220(T2F5E *e);                       /* tu_0020A1F0.c (its last function) */
int func_00242860(T2F5E *e, f32 *out);              /* tu_002413E0.c (T241E *) */
void func_00242A10(T2F5E *e, u16 t);
int func_00242CB0(T2F5E *e, int b);
int func_00242E20(T2F5E *e);
int func_00242FC0(T2F5E *e, int b);
void func_00243530(T2F5E *e, int b);
int func_0024A700(Chara *c);                        /* tu_0024A2C0 */
void func_002561A0(int k, Chara *c);                /* ItemModel.c */
void func_00278750(T2F5E *e, int k);                /* tu_00277F50 */

/* ---- this unit ---- */

static void func_002F5C40(T2F5E *e);
void func_002F5DA0(T2F5E *e);
void func_002F5E40(T2F5E *e);
static void func_002F5FF0(T2F5E *e);
void func_002F6170(T2F5E *e, int n);
static int func_002F62F0(T2F5E *e);
void func_002F63A0(T2F5E *e, int b);
static int func_002F6430(T2F5E *e, int a, int b);
static void func_002F6540(T2F5E *e);
static int func_002F6680(T2F5E *e);
static void func_002F6840(T2F5E *e);
static void func_002F6AC0(T2F5E *e);
static int func_002F6AE0(T2F5E *e);
void func_002F6B50(T2F5E *e);
static void func_002F6BF0(T2F5E *e, u8 *p);
static void func_002F6C90(T2F5E *e);
void func_002F7010(T2F5E *e);
static void func_002F70B0(T2F5E *e);
void func_002F7210(T2F5E *e, int b);
static void func_002F72A0(T2F5E *e);
void func_002F7520(T2F5E *e);

/* ---- helpers (tu_002413E0.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form: the result is read back
   from the seed, so a second roll starts from the stored value in a register */
static inline u32 t2f5_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* the same roll without the 16-bit mask (func_002F5E40's coin flip is `srl 16; andi 1`;
   `t2f5_rand() & 1` there keeps the 0xFFFF in a register and an extra `and`) */
static inline u32 t2f5_roll(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return SPR(u32, 0x15C) >> 16;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t2f5_chance(u32 n) {
    if (t2f5_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t2f5_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t2f5_state(T2F5E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* the current action allows a musou: flag 8 and not 0x20 (tu_002413E0.c's t241_act8) */
static inline int t2f5_act8(Act *a) {
    int r = 0;
    if (a->f18 & 8) {
        int z = !((a->f18 & 0x20) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* ---- functions ---- */

//@ func_002F5C40 0x2f5c40
static void func_002F5C40(T2F5E *e) {
    f32 f;
    u8 *p;
    if (func_002F6680(e)) {
        return;
    }
    if (!func_00242860(e, &f)) {
        return;
    }
    if (func_00242E20(e)) {
        return;
    }
    p = func_001F96F0(e);
    if (t2f5_chance((int)((int)p[0] * f))) {
        func_002F7210(e, 0);
    } else if (t2f5_chance((int)((int)p[1] * f))) {
        func_002F63A0(e, 1);
    } else if (t2f5_chance(p[3])) {
        func_002F5E40(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002F5DA0 0x2f5da0
void func_002F5DA0(T2F5E *e) {
    switch (e->f7C) {
    case 0:
        func_002F5C40(e);
        break;
    case 1:
        func_00243530(e, 1);
        break;
    case 2:
        func_002F6AC0(e);
        break;
    case 3:
        if (!func_002F6AE0(e)) {
            func_002F6AC0(e);
        }
        break;
    }
}

//@ func_002F5E40 0x2f5e40
void func_002F5E40(T2F5E *e) {
    QVec d;
    f32 r;
    u8 *p = func_001F96F0(e);
    if (t2f5_chance(p[10])) {
        r = vu0DistanceXZ(&e->f08->f14->f40, &e->f14->f40);
        vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
        d.y = 0.0f;
        if (r <= 100.0f) {
            vu0ScaleVector(&d, &d, -1.0f);
        } else if (r <= 200.0f) {
            vu0OuterProduct(&d, &d, (void *)0x70000010);
            if (!(t2f5_roll() & 1)) {
                vu0ScaleVector(&d, &d, -1.0f);
            }
        }
        func_0020D970(e, &d, 0x40);
    } else {
        func_00242A10(e, 60);
    }
}

//@ func_002F5FF0 0x2f5ff0
static void func_002F5FF0(T2F5E *e) {
    u8 *p = func_001F96F0(e);
    /* the chance in a local: read once before the loop (p[4] in the loop is reloaded after
       each seed store) */
    u32 n = p[4];
    u32 i;
    int k;
    /* k set first (`addiu s0, 6` before `daddu a3, 0`) */
    for (k = 6, i = 0; i < 6; i++, k++) {
        if (!t2f5_chance(n)) {
            break;
        }
    }
    if (k < 7) {
        if (e->f7C == 0 && !(vu0Distance2XZ(&e->f14->f40, &e->f08->f14->f40) <= 22500.0f)) {
            func_00278750(e, 0x25);
        } else {
            func_0020D840(e, 2);
        }
    } else if (func_0024A700(e->f14)) {
        t2f5_stop(e->f14);
    } else {
        func_00278750(e, k);
    }
}

//@ func_002F6170 0x2f6170
void func_002F6170(T2F5E *e, int n) {
    u8 *p;
    u32 c;
    u32 i;
    int k;
    if (func_0024A700(e->f14)) {
        t2f5_stop(e->f14);
        return;
    }
    p = func_001F96F0(e);
    c = p[4];
    for (k = -1, i = 0; i < n - 1; i++, k++) {
        if (!t2f5_chance(c)) {
            break;
        }
    }
    if (k < 0) {
        if (e->f7C == 0 && !(vu0Distance2XZ(&e->f14->f40, &e->f08->f14->f40) <= 22500.0f)) {
            func_00278750(e, 0x24);
        } else {
            func_0020D840(e, 1);
        }
    } else {
        func_00278750(e, k);
    }
}

//@ func_002F62F0 0x2f62f0
static int func_002F62F0(T2F5E *e) {
    T2F5Bool has;
    u32 n;
    /* one shared `return 0` (nested ifs), and the halving in its own u32 statement (`srl`
       before the seed is read; `p[7] >> 1` inline is `sra`) */
    if (e->f14->m.f30->f18 & 8) {
        has = e->f08->f0C != NULL;
        if (!has) {
            n = func_001F96F0(e)[7];
            n >>= 1;
            if (t2f5_chance(n)) {
                func_00278750(e, 0x19);
                return 1;
            }
        }
    }
    return 0;
}

//@ func_002F63A0 0x2f63a0
void func_002F63A0(T2F5E *e, int b) {
    t2f5_state(e, 2);
    if (func_00242FC0(e, 1)) {
        return;
    }
    if (func_002F62F0(e)) {
        return;
    }
    if (b) {
        func_002F5FF0(e);
    } else {
        func_002F6170(e, 8);
    }
}

//@ func_002F6430 0x2f6430
static int func_002F6430(T2F5E *e, int a, int b) {
    u8 *p = func_001F96F0(e);
    f32 f = 1.0f + 0.01f * (50.0f - 100.0f * a / b);
    return t2f5_chance((int)(f * (0.5f * p[9])));
}

//@ func_002F6540 0x2f6540
static void func_002F6540(T2F5E *e) {
    T2F5Bool has;
    const int *t;
    u32 i;
    int x;
    int k;
    if (D_004E2F70[0] & 8) {
        return;
    }
    has = e->f08 != NULL;
    if (!has) {
        return;
    }
    if (!(e->f08->fB8 & 0xC)) {
        return;
    }
    /* the doubled life on the left (`slt at`; `f0 < f2 * 2` puts the test in v1) */
    if (e->f80.f2 * 2 > e->f80.f0) {
        return;
    }
    if (!func_002F6430(e, e->f80.f2, e->f80.f0)) {
        return;
    }
    x = t2f5_rand() % 100 + 1;
    t = D_0038F900[D_004E18C5[0]];
    for (i = 0; i < 4; i++) {
        if (!(t[i] < x)) {
            break;
        }
    }
    switch (i) {
    case 0:
        k = 1;
        break;
    case 1:
        k = 2;
        break;
    case 2:
        k = 3;
        break;
    case 3:
        k = 4;
        break;
    default:
        return;
    }
    func_002561A0(k, e->f14);
}

//@ func_002F6680 0x2f6680
static int func_002F6680(T2F5E *e) {
    Chara *c;
    T2F5Life *s;
    T2F5Bool has;
    T2F5Bool on;
    if (D_004E2F70[0] & 8) {
        return 0;
    }
    has = e->f08 != NULL;
    if (!has) {
        return 0;
    }
    if (!(e->f08->fB8 & 0xC)) {
        return 0;
    }
    on = 0 < e->fA4;
    if (on) {
        return 0;
    }
    c = e->f14;
    if (!t2f5_act8(c->m.f30)) {
        return 0;
    }
    s = &e->f80;
    if (e->f80.f0 < e->f80.f2 * 2) {
        return 0;
    }
    if (!func_002F6430(e, e->f80.f2, e->f80.f0)) {
        return 0;
    }
    t2f5_state(e, 2);
    s->f8 = MAX(MIN(s->f6, (s16)0), 0);
    func_0020D9B0(e, 0x20000);
    e->f78 = func_001F96F0(e)[14];
    e->fBC |= 0x20000;
    SPR(int, 0xD60) = 0;
    func_0025C020(11, c);
    return 1;
}

//@ func_002F6840 0x2f6840
static void func_002F6840(T2F5E *e) {
    f32 f;
    u8 *p;
    if (func_002F6680(e)) {
        return;
    }
    if (!func_00242860(e, &f)) {
        return;
    }
    p = func_001F96F0(e);
    if ((D_004E2F70[0] & 8) && (e->fB8 & 0x10)) {
        if (func_00242E20(e)) {
            return;
        }
        if (t2f5_chance((int)((int)p[0] * f))) {
            func_002F63A0(e, 0);
            return;
        }
        if (t2f5_chance((int)((int)p[1] * f))) {
            func_002F63A0(e, 1);
            return;
        }
    } else {
        if (t2f5_chance((int)((int)p[0] * f))) {
            func_002F63A0(e, 0);
            return;
        }
        if (t2f5_chance((int)((int)p[1] * f))) {
            func_002F63A0(e, 1);
            return;
        }
        if (func_00242E20(e)) {
            return;
        }
    }
    if (t2f5_chance(p[3])) {
        func_002F5E40(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002F6AC0 0x2f6ac0
static void func_002F6AC0(T2F5E *e) {
    func_00210220(e);
}

//@ func_002F6AE0 0x2f6ae0
static int func_002F6AE0(T2F5E *e) {
    T2F5Bool has;
    func_002F6540(e);
    has = e->f08 != NULL;
    if (has && (e->f08->fB8 & 0xC)) {
        return 0;
    }
    if (!func_00242CB0(e, 1)) {
        func_0020EC00(e);
    }
    return 1;
}

//@ func_002F6B50 0x2f6b50
void func_002F6B50(T2F5E *e) {
    switch (e->f7C) {
    case 0:
        func_002F6840(e);
        break;
    case 1:
        func_00243530(e, 1);
        break;
    case 2:
        func_002F6AC0(e);
        break;
    case 3:
        if (!func_002F6AE0(e)) {
            func_002F6AC0(e);
        }
        break;
    }
}

//@ func_002F6BF0 0x2f6bf0
static void func_002F6BF0(T2F5E *e, u8 *p) {
    u32 r;
    int c;
    t2f5_state(e, 2);
    /* both rolls before the select; `r == 0` gives the original's `bnez` (`r ?` / `!r ?`
       give `beqz`) */
    r = t2f5_rand() & 1;
    c = t2f5_chance(p[1]);
    func_00278750(e, r == 0 ? c + 0x15 : c + 0x17);
}

//@ func_002F6C90 0x2f6c90
static void func_002F6C90(T2F5E *e) {
    f32 f;
    u8 *p;
    if (func_002F6680(e)) {
        return;
    }
    if (!func_00242860(e, &f)) {
        return;
    }
    p = func_001F96F0(e);
    if (t2f5_chance((int)((int)p[1] * f))) {
        func_002F6BF0(e, p);
        return;
    }
    if ((D_004E2F70[0] & 8) && (e->fB8 & 0x10)) {
        if (func_00242E20(e)) {
            return;
        }
        if (t2f5_chance((int)((int)p[0] * f))) {
            func_002F7210(e, 0);
            return;
        }
        if (t2f5_chance((int)p[1] * f)) {
            func_002F63A0(e, 1);
            return;
        }
    } else {
        if (t2f5_chance((int)((int)p[0] * f))) {
            func_002F7210(e, 0);
            return;
        }
        if (t2f5_chance((int)p[1] * f)) {
            func_002F63A0(e, 1);
            return;
        }
        if (func_00242E20(e)) {
            return;
        }
    }
    if (t2f5_chance(p[3])) {
        func_002F5E40(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002F7010 0x2f7010
void func_002F7010(T2F5E *e) {
    switch (e->f7C) {
    case 0:
        func_002F6C90(e);
        break;
    case 1:
        func_00243530(e, 1);
        break;
    case 2:
        func_002F6AC0(e);
        break;
    case 3:
        if (!func_002F6AE0(e)) {
            func_002F6AC0(e);
        }
        break;
    }
}

//@ func_002F70B0 0x2f70b0
static void func_002F70B0(T2F5E *e) {
    u8 *p = func_001F96F0(e);
    u32 c;
    u32 i;
    int a;
    int b;
    int k;
    /* each chance in the one local c, the counts set before the index (as func_002F5FF0) */
    c = p[4];
    for (a = 0, i = 0; i < 3; i++, a++) {
        if (!t2f5_chance(c)) {
            break;
        }
    }
    c = p[5];
    for (b = 0, i = 0; i < 2; i++, b++) {
        if (!t2f5_chance(c)) {
            break;
        }
    }
    if (a == 0) {
        if (b == 0) {
            func_0020D840(e, 2);
            return;
        }
        k = b + 6;
    } else if (a == 1) {
        k = b + 0xD;
    } else {
        k = b + 0x11;
    }
    if (func_0024A700(e->f14)) {
        t2f5_stop(e->f14);
    } else {
        func_00278750(e, k);
    }
}

//@ func_002F7210 0x2f7210
void func_002F7210(T2F5E *e, int b) {
    t2f5_state(e, 2);
    if (func_00242FC0(e, 1)) {
        return;
    }
    if (func_002F62F0(e)) {
        return;
    }
    if (b) {
        func_002F70B0(e);
    } else {
        func_002F6170(e, 6);
    }
}

//@ func_002F72A0 0x2f72a0
static void func_002F72A0(T2F5E *e) {
    f32 f;
    u8 *p;
    if (func_002F6680(e)) {
        return;
    }
    if (!func_00242860(e, &f)) {
        return;
    }
    p = func_001F96F0(e);
    if ((D_004E2F70[0] & 8) && (e->fB8 & 0x10)) {
        if (func_00242E20(e)) {
            return;
        }
        if (t2f5_chance((int)((int)p[1] * f))) {
            func_002F7210(e, 1);
            return;
        }
        if (t2f5_chance((int)((int)p[0] * f))) {
            func_002F7210(e, 0);
            return;
        }
    } else {
        if (t2f5_chance((int)((int)p[1] * f))) {
            func_002F7210(e, 1);
            return;
        }
        if (t2f5_chance((int)((int)p[0] * f))) {
            func_002F7210(e, 0);
            return;
        }
        if (func_00242E20(e)) {
            return;
        }
    }
    if (t2f5_chance(p[3])) {
        func_002F5E40(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002F7520 0x2f7520
void func_002F7520(T2F5E *e) {
    switch (e->f7C) {
    case 0:
        func_002F72A0(e);
        break;
    case 1:
        func_00243530(e, 1);
        break;
    case 2:
        func_002F6AC0(e);
        break;
    case 3:
        if (!func_002F6AE0(e)) {
            func_002F6AC0(e);
        }
        break;
    }
}
