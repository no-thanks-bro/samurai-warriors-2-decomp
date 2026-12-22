/* tu_0020A1F0: 0x20A1F0-0x210220 (66 functions) - the file map's rows tu_0020A1F0 (0x20A1F0-0x20ABD0,
   9 functions, written in staging by batch 236; the timed reactions picked by func_0020AA80) and
   tu_0020ABD0 (0x20ABD0-0x210220) joined in batch 235: they call each other both ways and share
   the entry type and helpers (docs/notes/batch236.md "Unit boundary"). Of the old tu_0020ABD0.c:
   func_0020D890 / func_0020D930 since batch 10;
   group A (the 44 functions under 0x260) written in staging by batch 126 and merged in batch
   125: 40 as C, the last ones by batch 313; of group B (0x260 and up) batch 125
   wrote 0x20B440 / 0x20B8A0 / 0x20BF40 / 0x20CFF0 / 0x20D2C0 / 0x20FBB0 / 0x20FE90, batch 135
   0x20AC50 / 0x20BBB0 / 0x20F2E0; 0x20E140 (a hit's damage) by batch 307 (docs/notes/batch126.md,
   batch125.md, batch135.md, batch307.md). .rodata 0x37BC30-0x37BCF0 (four C jump tables).
   The battle entries' behaviour (D_004E5BE0.e[], types.h Obj4F5940, 0xC0; here the view
   T20AE): func_0020D600 runs a time-limited round robin over the 143 entries (cursor at
   D_004E5BE0 + 0x168AC) and dispatches on the entry's mode bits (fB8) to the per-mode
   updates (0x20C8D0 normal, 0x20CFF0, 0x20CAA0 escort, 0x20CDB0, 0x20CCF0, 0x20CBF0);
   0x20C650 / 0x20C430 / 0x20ABD0 pick a character-kind specific routine (e->f68->f1C) in
   other units; the small functions near 0x20D840 are wrappers around the entry's character
   (e->f14, Chara) and are called from many units. */

#include "common.h"
#include "types.h"          /* Chara, Act, Atk, Unit88, UnitCell, D_004E5BE0, QVec, D_00377170, D_004E2F70 / D_004E2DC8 / D_004E18C5, func_00191510 / func_001914B0 */
#include "macros.h"         /* SPR, MIN */
#include "sc_ubase.h"       /* D_004C7850 */
#include "Field.h"          /* func_0018FA80 */
#include "tu_0018C480.h"    /* func_0018C8C0 */
#include "vu0.h"            /* vu0SubVector / vu0CopyVector / vu0Distance2 / vu0Distance2XZ / vu0InnerProduct / vu0Normalize / vu0OuterProduct */
#include "tu_002E9440.h"    /* func_002EAB30 / B0E0 (batch 155) */
#include "tu_00258A10.h"    /* func_0025C3B0 */
#include "model.h"          /* func_00150660 / 0x150980 / 0x150CC0 / 0x150CE0 (tu_0014FF00, batch 251) */

/* ---- types ---- */

/* the unit's enum, a boolean (tu_001DB650.c's TdbBool): a test stored in it is materialised
   before the branch (`sltu; beqz`) */
typedef enum { T20A_FALSE, T20A_TRUE } T20ABool;

/* an x / z pair (copied with ld / sd; tu_001D5740.c's T57XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T20AXZ;

/* a unit slot (types.h Unit88, 0x88) as this unit reads it (tu_001F6F20.c's T1F6U) */
typedef struct T20AU {
    struct T20AU *f00;  /* 0x00 */
    void *f04;          /* 0x04 */
    UnitInfo *info;     /* 0x08 */
    u8 pad0C[4];
    u32 f10;            /* 0x10 group */
    u32 f14;            /* 0x14 index into D_004E5BE0.e (its battle entry) */
    struct T20AU *f18;  /* 0x18 the unit it fights */
    struct T20AU *f1C;  /* 0x1C target unit */
    f32 f20;            /* 0x20 direction (func_0020AC50) */
    u8 pad24[4];
    T20AXZ f28;         /* 0x28 x / z point */
    T20AXZ f30;         /* 0x30 the same, used when flags & 0x20000 */
    T20AXZ f38;         /* 0x38 goal point (0 = none) */
    UnitCell f40;       /* 0x40 map cell */
    u8 pad42[0x79 - 0x42];
    u8 f79;             /* 0x79 side */
    u8 f7A;             /* 0x7A state (2 = fighting, 3 = ...) */
    u8 f7B;             /* 0x7B kind */
    u8 f7C;             /* 0x7C (func_0020E140: under 3 halves a blow's extra damage) */
    u8 pad7D[3];
    u32 flags;          /* 0x80 */
    u32 f84;            /* 0x84 */
} T20AU; /* 0x88 */

/* the record a battle entry points to (e->f68): a 0x2C-byte record of the sc_ubase table
   D_004C7850 (sc_ubase.h UBaseRec; tu_001D5740.c's T57Mot) */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C character kind (0..17) */
    u8 pad1D;
    u8 f1E;             /* 0x1E */
    u8 pad1F[0x28 - 0x1F];
    u32 f28;            /* 0x28 flags */
} T20ARec; /* 0x2C */

/* the life block of a battle entry (+0x80; tu_001D5740.c's T57Life) */
typedef struct {
    s16 f0;             /* 0x80 maximum */
    s16 f2;             /* 0x82 current */
    s16 f4;             /* 0x84 (func_0020D2C0 counts it down to f2) */
    s16 f6;             /* 0x86 */
    s16 f8;             /* 0x88 */
} T20ALife;

/* the block at +0x98 (func_0020C350: timed flags) */
typedef struct {
    f32 f0;             /* 0x98 */
    f32 f4;             /* 0x9C */
    u8 pad08[4];
    u16 fC;             /* 0xA4 timer */
    u8 fE;              /* 0xA6 (func_0020E140: a throw's factor) */
    u8 padF[2];
    u8 f11;             /* 0xA9 */
    u8 f12;             /* 0xAA per hit of a player's combo */
    u8 pad13;
} T20A98;

/* the walker at e + 0x38 (tu_00236970.c's TuNav, 0x30; func_00210220 passes it to
   func_00239890 / 9920 / 9DD0) */
typedef struct {
    u8 pad00[0x30];
} T20ANav;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_001D5740.c's T57E) */
typedef struct T20AE {
    struct T20AE *f00;  /* 0x00 */
    struct T20AE *f04;  /* 0x04 next */
    struct T20AE *f08;  /* 0x08 the entry it targets */
    struct T20AE *f0C;  /* 0x0C grab partner */
    T20AU *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T20AXZ f18;         /* 0x18 x / z of f20 */
    QVec f20;           /* 0x20 goal position */
    T20AXZ f30;         /* 0x30 the point the entry walks to */
    union {
        T20AXZ f38;     /* 0x38 */
        T20ANav nav;    /* 0x38 the walker (func_00210220) */
    };
    T20ARec *f68;       /* 0x68 */
    int f6C;            /* 0x6C */
    u8 pad70[4];
    int f74;            /* 0x74 */
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B kind */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E;
    u8 f7F;             /* 0x7F */
    T20ALife f80;       /* 0x80 */
    s16 f8A;            /* 0x8A attack value (scaled by f98.f0) */
    s16 f8C;            /* 0x8C defence value (scaled by f98.f4; func_00210220 sets 1) */
    s16 f8E;            /* 0x8E a grab's share: (f8E + 200) / 400 */
    f32 f90;            /* 0x90 (func_00210220 scales it: 0.6 .. 0.9 times, clamped 1 .. 24) */
    u8 pad94[0x98 - 0x94];
    T20A98 f98;         /* 0x98 */
    u8 padAC[4];
    u8 fB0;             /* 0xB0 */
    u8 padB1[0xB8 - 0xB1];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T20AE; /* 0xC0 */

/* the attack record of a hit (tu_001D34B0.c's T1D3Mot) */
typedef struct {
    u8 pad00[4];
    u8 f4;              /* 0x4 power */
} T20AMot;

#define T20A_E(k) ((T20AE *)&D_004E5BE0.e[k])

/* the ground block at Chara + 0xD0 (types.h pad0D0; tu_00151020.c's Gnd, MotionManager.c's
   MmGnd) */
typedef struct {
    u8 pad00[0x10];
    f32 f10;            /* 0xE0 ground height */
} T20AGnd;
#define T20A_GND(c) ((T20AGnd *)(c)->pad0D0)

/* ---- data (all extern) ---- */

extern T20AE D_004F5940[];          /* = D_004E5BE0.e (a second symbol; ItemModel.c) */
extern u8 D_00397FE0[][7];          /* .rodata per entry kind */
/* D_004E5BE0 / D_004E2F70 / D_004E2DC8 / D_004E18C5 / D_00377170: types.h; D_004C7850:
   sc_ubase.h */

/* .data (data_0035D6B0, labels D_00369160..D_00369184): func_0020FBB0's offset template */
extern f32 D_00369160[];

/* .bss */
extern f32 D_004E2F9C[];            /* game-state words read as floats (tu_001F2180.c) */
extern f32 D_004FC4EC[];            /* the unit size factor (tu_001BF8E0.c func_001C3DB0) */

/* ---- functions of other units (asm) ---- */

/* func_00150660 / func_00150980 / func_00150CC0 / func_00150CE0: model.h (tu_0014FF00, batch 251) */
int func_00173DA0(QVec *a, f32 r);          /* MotionManager.c (Vec *) */
void func_00181A00(T20AE *e);
int func_0016BCF0(Chara *c);
void func_001659F0(Chara *o, QVec *p);      /* tu_00151020.c (Vec *, its typedef of QVec) */
void func_00278750(T20AE *e, int k);        /* tu_00277F50 */
int func_0018C740(T20AXZ *p);               /* tu_0018C480 (sc_ubase.c: f32 *) */
f32 func_0018C890(T20AXZ *a, T20AXZ *b);    /* tu_0018C480 (tu_00236970.c: XY8 *) */
int func_00190890(u8 *c, int k);            /* tu_00190890 */
int func_00190910(QVec *pos, int k);        /* (tu_001D5740.c) */
int func_001C32D0(int a, int b, int c, int *d);
u8 func_001F97F0(T20AE *e);                 /* tu_001F6F20.c (T1F6E *): the level */
int func_0029DA60(Chara *c);                /* tu_0029D080.c */
u8 *func_001F96F0(T20AE *e);                /* tu_001F6F20.c (T1F6E *) */
int func_001F75A0(T20AU *a, T20AU *b);      /* tu_001F6F20.c */
int func_001F7D70(T20AU *u);                /* tu_001F6F20.c */
int func_001F92D0(void);                    /* tu_001F6F20.c */
int func_001F9330(T20AE *e);                /* tu_001F6F20.c (T1F6E *) */
int func_001F9390(T20AE *e);                /* tu_001F6F20.c (T1F6E *) */
f32 func_001F9410(T20AE *e, int b);         /* tu_001F6F20.c */
void func_001F9680(T20AE *e, int b, int c, f32 *out);   /* tu_001F6F20.c */
int func_001F9CC0(u8 *c, u8 k);             /* tu_001F6F20.c */
void func_001F9970(u8 *c, UnitCell *out);   /* tu_001F6F20.c */
T20AXZ *func_001F97C0(int a, int b);        /* tu_001F6F20.c (T1F6XZ *) */
int func_001FC110(void *a, void *b);        /* StgTexture.c (void there; it returns func_001FBB50's result) */
int func_00239890(T20ANav *n, T20AXZ *from, T20AXZ *to);   /* tu_00236970.c (TuNav *, XY8 *) */
int func_00239920(T20ANav *n, T20AXZ *out);                /* tu_00236970.c */
int func_00239DD0(T20ANav *n, T20AXZ *p);                  /* tu_00236970.c */
void func_00241AA0(T20AE *e);               /* tu_002413E0.c (T241E *) */
void func_002561A0(int k, Chara *c);        /* ItemModel.c */
int func_00278BB0(T20AE *e);                /* tu_00277F50.c */
void func_00240DC0(T20AE *e);
void func_00242560(T20AE *e, int k);
void func_002410F0(T20AE *e);
void func_00241300(T20AE *e);
void func_00241480(T20AE *e);
void func_00241670(T20AE *e);
int func_00241C30(T20AE *e);
void func_00241D10(T20AE *e);
void func_002424A0(T20AE *e);
void func_00243720(T20AE *e);
void func_00243C80(T20AE *e);
void func_00243F20(T20AE *e);
void func_002B7290(T20AE *e);
int func_002B7310(T20AE *e, T20AE *t, f32 r);
void func_002B7920(T20AE *e);
void func_002B7D80(T20AE *e);
int func_002B7E10(T20AE *e, T20AE *t, f32 r);
void func_002B8450(T20AE *e, int k);
void func_002B87F0(T20AE *e);
int func_002B8870(T20AE *e, T20AE *t, f32 r);
void func_002B8C40(T20AE *e, int k);
void func_002B8ED0(T20AE *e);
int func_002B8F50(T20AE *e, T20AE *t, f32 r);
void func_002B94A0(T20AE *e);
int func_002B9520(T20AE *e, T20AE *t, f32 r);
void func_002F5DA0(T20AE *e);
void func_002F63A0(T20AE *e, int k);
void func_002F6B50(T20AE *e);
void func_002F7010(T20AE *e);
void func_002F7210(T20AE *e, int k);
void func_002F7520(T20AE *e);
void func_002F7A50(T20AE *e);
void func_002F7D30(T20AE *e);
void func_002F8110(T20AE *e);
void func_002F8220(T20AE *e);
void func_002F8970(T20AE *e);
void func_002F8B30(T20AE *e);
void func_002F9270(T20AE *e);
void func_002F98A0(T20AE *e);
void func_002F99C0(T20AE *e);
void func_002F9C50(T20AE *e);
void func_0031F7A0(T20AE *e);
void func_0031FB00(T20AE *e);
void func_00339CF0(T20AE *e);
void func_0033A5E0(T20AE *e, int k);
void func_0033A640(T20AE *e);
void func_0033B430(T20AE *e, int k);
void func_0033B5C0(T20AE *e);
void func_0033B6D0(T20AE *e);
void func_0033BDC0(T20AE *e);
void func_00353EC0(T20AE *e);

/* ---- this unit ---- */

static void func_0020A1F0(T20AE *e);
static void func_0020A3D0(T20AE *e);
static void func_0020A500(T20AE *e);
static void func_0020A560(T20AE *e);
static void func_0020A5E0(T20AE *e);
static void func_0020A880(T20AE *e);
static void func_0020A8F0(T20AE *e);
static void func_0020A980(T20AE *e);
void func_0020AA80(T20AE *e);
static void func_0020AC50(T20AE *e);
static int func_0020B440(T20AE *e);
static int func_0020B750(T20AE *e);   /* asm (batch 169: was called without a prototype) */
static int func_0020B8A0(T20AE *e);
static void func_0020BBB0(T20AE *e);
static void func_0020BF40(T20AE *e);
static void func_0020CFF0(T20AE *e);
void func_0020D890(T20AE *e);
void func_0020D930(T20AE *e);
void func_0020D970(T20AE *e, QVec *d, int k);
void func_0020D990(T20AE *e, QVec *d);
void func_0020D840(T20AE *e, int k);
void func_0020D9B0(T20AE *e, u32 m);
void func_0020D9E0(T20AE *e, u32 m);
void func_0020DA00(T20AE *e);
void func_0020DA90(T20AE *e, int b);
void func_0020DB80(T20AE *e);
static int func_0020DC40(T20AE *e);
int func_0020DEB0(T20AE *e, int b);
void func_0020EC00(T20AE *e);
int func_0020EE40(T20AE *e);
void func_0020F030(T20AE *e, int b, int dbl);
int func_0020F2E0(T20AE *e);
static int func_0020F690(T20AE *e);
static int func_0020F8C0(T20AE *e);
int func_0020F9B0(T20AE *e);
void func_0020FB30(T20AE *e, QVec *p);
void func_0020FB70(T20AE *e, T20AXZ *p);
void func_0020FE90(T20AE *e, QVec *p, int k, f32 dir);
static int func_00210120(T20AE *e);
void func_00210220(T20AE *e);

/* ---- helpers ---- */

/* the game's LCG on the scratchpad seed (sc_ctrl.c's sc_rand) */
static inline u32 t20a_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* the same without the mask: `t20a_rand16() & 1` gives srl; andi 1 (t20a_rand() & 1 keeps the
   0xFFFF in a register when an earlier t20a_rand() is in the function; func_0020B440) */
static inline u32 t20a_rand16(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return x >> 16;
}

/* the same LCG as one expression: the seed stored, then read back (the stored value stays in a
   register for the next draw and the store moves into the branch's delay slot; func_0020A5E0) */
#define T20A_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
#define T20A_RAND16() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, SPR(u32, 0x15C) >> 16)

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t20a_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* min.s / max.s (effect.c's fx_min / fx_max; MIN / MAX give c.lt.s branches; func_00210220) */
static inline f32 t20a_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 t20a_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t20a_state(T20AE *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* set the target entry; a new target clears fBC bit 1 */
static inline void t20a_target(T20AE *e, T20AE *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* sc_ctrl.c's sc_unit_ok: active and none of 0xC40002 */
static inline int t20a_unit_ok(T20AU *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* tu_00151020.c's act_in: the attack's active frames */
static inline int t20a_act_in(Atk *t, f32 f) {
    if (t && (int)t->f05 <= f && !((int)t->f06 < f)) {
        return 1;
    }
    return 0;
}

/* abs.s right after its sub.s (volatile: the constant's lui stays after it) */
static inline f32 t20a_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* a random 0 .. n-1 with n = 5 - r / 20 (0 when n is 0); an inline: the caller's u8 read
   before it and the n / b registers match only so (func_0020BF40) */
static inline u32 t20a_rnd5(int r) {
    int n = 5 - r / 20;
    return n ? t20a_rand() % n : 0;
}

/* the flag words of a character's current attack (0 without one; func_0020BBB0) */
static inline u32 t20a_atk2C(Chara *c, u32 m) {
    Atk *a = c->m.f30->f14;
    return a ? a->f2C & m : 0;
}
static inline u32 t20a_atk28(Chara *c, u32 m) {
    Atk *a = c->m.f30->f14;
    return a ? a->f28 & m : 0;
}

/* the attack has not reached its next action's frame yet; the frame read after the NULL
   test, in a local (an argument or a direct operand loads it in the other order; 0x20BBB0) */
static inline int t20a_act_pre(Chara *c) {
    Atk *t = c->m.f30->f14;
    if (t) {
        f32 f = c->m.f3C;
        if (!((f32)t->f22 < f)) {
            return 1;
        }
    }
    return 0;
}

/* a percent chance as a materialised 0 / 1 (`b; li 1` / `li 0`, then beqz; 0x20BBB0) */
static inline int t20a_chance(u32 n) {
    if (t20a_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* character kinds 8..11; the result through the enum (`slti a3; bnez` + `slti at`; 0x20BBB0) */
static inline int t20a_kind_8_11(int k) {
    T20ABool b = k >= 8 && k < 12;
    return b;
}

/* the two entries are on the same side (t's side read first; 0x20BBB0) */
static inline int t20a_same_side(T20AE *e, T20AE *t) {
    u8 s = t->f10->f79;
    return e->f10->f79 == s;
}

/* an angle difference into -pi .. pi (`x > pi` / `x < -pi`: c.le.s / c.lt.s; the add as x + 2pi);
   an inline: its result is numbered after the locals (func_0020AC50's x in f3) */
static inline f32 t20a_wrap(f32 x) {
    if (x > 3.1415927f) {
        x -= 6.2831855f;
    } else if (x < -3.1415927f) {
        x += 6.2831855f;
    }
    return x;
}

/* ---- functions ---- */

/* 0x40000: use an item on the player's character (8 / 9 / 10 / 12 at random, 0 when its life
   is under a quarter of the maximum, at most 50) */
/* the life test (the unit's materialised boolean, MIN as a ?:); the player index is an
   enum-typed local set in an if / else (batch 235: the branches stay without
   `#pragma opt_rebuildconditionals off`, the form of func_0020CFF0) */
static inline T20ABool t20a_lowe(T20AE *t) {
    T20ALife *l = &t->f80;
    return l->f2 < MIN(l->f0 / 4, 50);
}

//@ func_0020A1F0 0x20a1f0
static void func_0020A1F0(T20AE *e)
{
    T20AE *t;
    T20ABool p;
    int k;
    if (e->f78 > 0) {
        return;
    }
    if (e->fB8 & 0x20) {
        p = T20A_FALSE;
    } else {
        p = T20A_TRUE;
    }
    t = T20A_E(p);
    if (t->fB8 & 2) {
        e->fBC &= ~0x40000;
        t20a_stop(e->f14);
        t20a_state(e, 0);
        return;
    }
    if (t20a_lowe(t)) {
        k = 0;
    } else {
        switch (t20a_rand16() & 3) {
        case 0:
            k = 8;
            break;
        case 1:
            k = 9;
            break;
        case 2:
            k = 10;
            break;
        case 3:
            k = 12;
            break;
        default:
            return;
        }
    }
    func_002561A0(k, t->f14);
    e->fBC &= ~0x40000;
    t20a_stop(e->f14);
    t20a_state(e, 0);
}

/* 0x20000 */
//@ func_0020A3D0 0x20a3d0
static void func_0020A3D0(T20AE *e)
{
    Chara *c = e->f14;
    T20ALife *l;
    int k;
    if (c->m.f30->f18 & 0x800) {
        e->fBC &= ~0x20000;
        func_0025C3B0(0xB, c);
        t20a_stop(c);
        t20a_state(e, 0);
        return;
    }
    l = &e->f80;
    if (e->f78 > 0 && (T20ABool)(l->f6 > l->f8)) {
        return;
    }
    e->fBC &= ~0x20000;
    func_0025C3B0(0xB, c);
    t20a_stop(c);
    func_002561A0((t20a_rand16() & 1) == 0 ? 8 : 9, c);
}

/* 0x10000: wait */
//@ func_0020A500 0x20a500
static void func_0020A500(T20AE *e)
{
    if (e->f78 > 0) {
        func_0020D930(e);
        return;
    }
    e->fBC &= ~0x10000;
    t20a_stop(e->f14);
}

/* 0x4000 */
//@ func_0020A560 0x20a560
static void func_0020A560(T20AE *e)
{
    Chara *c = e->f14;
    if (e->f78 != 0 && func_00278BB0(e)) {
        return;
    }
    e->fBC &= ~0x4000;
    e->f6C = 0;
    e->f74 = -1;
    t20a_stop(c);
}

/* 0x200: step aside from the target (back, to the side or the other side at random by the
   distance class) */

//@ func_0020A5E0 0x20a5e0
static void func_0020A5E0(T20AE *e)
{
    QVec d;
    f32 r;
    int q;
    int p;
    if (e->f78 > 0) {
        r = vu0DistanceXZ(&e->f08->f14->f40, &e->f14->f40);
        vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
        d.y = 0.0f;
        if (!(e->fBC & 0x3C00)) {
            if (e->f7C == 0) {
                p = 1;
                q = 90;
            } else if (e->f7C == 1) {
                p = 25;
                q = 20;
            } else if (e->f7C == 2) {
                p = 20;
                q = 10;
            } else {
                p = 10;
                q = 1;
            }
            if (T20A_RAND() % 100 < p) {
                e->fBC |= 0x400;
            } else if (T20A_RAND() % 100 < q) {
                e->fBC |= 0x800;
            } else {
                e->fBC |= (T20A_RAND16() & 1) ? 0x1000 : 0x2000;
            }
        }
        if (e->fBC & 0x800) {
            vu0ScaleVector(&d, &d, -1.0f);
        } else if (e->fBC & 0x1000) {
            vu0OuterProduct(&d, &d, &SPR(QVec, 0x10));
        } else if (e->fBC & 0x2000) {
            vu0OuterProduct(&d, &d, &SPR(QVec, 0x10));
            vu0ScaleVector(&d, &d, -1.0f);
        }
        func_0020D990(e, &d);
        return;
    }
    e->fBC &= ~0x3E00;
    t20a_stop(e->f14);
}

/* 0x100 */
//@ func_0020A880 0x20a880
static void func_0020A880(T20AE *e)
{
    func_0020D890(e);
    if (!e->f14->b19C_1) {
        e->fBC &= ~0x100;
        t20a_stop(e->f14);
    }
}

/* 0x80 */
//@ func_0020A8F0 0x20a8f0
static void func_0020A8F0(T20AE *e)
{
    if (e->f78 > 0) {
        return;
    }
    if (e->f14->m.f30->f18 & 0x400000) {
        e->fBC &= ~0x80;
        e->f80.f8 = e->f80.f6;
        func_0020D840(e, 0x20004);
        e->fBC |= 0x100;
    } else {
        e->fBC &= ~0x80;
    }
}

/* 0x40 */
//@ func_0020A980 0x20a980
static void func_0020A980(T20AE *e)
{
    Chara *c = e->f14;
    T20ALife *l;
    if (c->m.f30->f18 & 0x800) {
        e->fBC &= ~0x40;
        func_0025C3B0(0xB, c);
        t20a_stop(c);
        t20a_state(e, 0);
        return;
    }
    l = &e->f80;
    if (e->f78 > 0 && (T20ABool)(l->f6 > l->f8)) {
        return;
    }
    e->fBC &= ~0x40;
    func_0025C3B0(0xB, c);
    t20a_stop(c);
    e->fBC |= 0x80;
    e->f78 = 1;
}

/* the entry's reaction: one by its reaction bits, else func_0020EC00 when its character runs no
   attack */
//@ func_0020AA80 0x20aa80
void func_0020AA80(T20AE *e)
{
    u32 m = e->fBC;
    if (m & 0x7FFC0) {
        if (m & 0x200) {
            func_0020A5E0(e);
        } else if (m & 0x4000) {
            func_0020A560(e);
        } else if (m & 0x10000) {
            func_0020A500(e);
        } else if (m & 0x40) {
            func_0020A980(e);
        } else if (m & 0x80) {
            func_0020A8F0(e);
        } else if (m & 0x100) {
            func_0020A880(e);
        } else if (m & 0x8000) {
            func_00241AA0(e);
        } else if (m & 0x20000) {
            func_0020A3D0(e);
        } else if (m & 0x40000) {
            func_0020A1F0(e);
        }
        return;
    }
    if (e->f14->m.f30->f14 == NULL) {
        func_0020EC00(e);
    }
}

//@ func_0020ABD0 0x20abd0
static void func_0020ABD0(T20AE *e) {
    switch (e->f68->f1C) {
    case 8:
    case 12:
    case 13:
    case 15:
        func_002F63A0(e, 0);
        break;
    case 9:
    case 10:
    case 11:
        func_002F7210(e, 0);
        break;
    case 16:
        func_002B8C40(e, 0);
        break;
    case 17:
        func_002B8450(e, 1);
        break;
    }
}

/* turn the entry's character towards its target (the entry it targets, its unit's direction, or
   its formation entry): a step of at most 4 degrees * m.f6C per frame */
//@ func_0020AC50 0x20ac50
static void func_0020AC50(T20AE *e) {
    T20AE *t = e->f08;
    T20ABool has = t != NULL;
    QVec d;
    QVec *r;
    f32 a;
    f32 x;
    f32 ax;
    f32 lim;
    f32 s;

    if (!has) {
        if (e->fB8 & 0x180) {
            T20AU *u = e->f10;
            if (u->f7B != 4 && u->f7B != 3) {
                return;
            }
            vu0Micro20(u->f20, &d.x, &d.z);
            d.w = 0.0f;
            d.y = 0.0f;
        } else {
            T20AE *o = T20A_E(e->f10->f14);
            vu0CopyVector(&d, &o->f14->f70);
        }
    } else if (t20a_same_side(e, t)) {
        vu0CopyVector(&d, &t->f14->f70);
    } else {
        vu0SubVector(&d, &t->f14->f40, &e->f14->f40);
    }
    r = &e->f14->f50;
    a = vu0Micro30(d.x, d.z);
    x = t20a_wrap(a - r->y);
    ax = t20a_fabs(x);
    {   /* the rate in a block local: the load gets the higher register */
        f32 rate = e->f14->m.f6C;
        lim = 0.06981317f * rate;
    }
    if (!(ax <= lim)) {
        if (x >= 0.0f) {
            s = lim;
        } else {
            s = -lim;
        }
        a = wrap_h(r->y + s);
    }
    if (e->fBC & 1) {
        Chara *c;
        f32 p;
        if (ax <= 0.06981317f) {
            p = -vu0Micro30(d.y, vu0DistanceXZ(&d, &SPR(QVec, 0xC0)));
        } else {
            p = 0.0f;
        }
        c = e->f14;
        c->m.f58 = a;
        c->m.b9C_0 = 0;
        c->m.f50 = 0.034906585f;
        c->m.f60 = p;
        c->m.f60 = 0.5235988f > c->m.f60 ? c->m.f60 : 0.5235988f;
        c->m.f60 = -0.5235988f > c->m.f60 ? -0.5235988f : c->m.f60;
    } else if (ax <= 0.7853982f) {
        Chara *c = e->f14;
        c->m.f58 = a;
        c->m.b9C_0 = 0;
        c->f50.y = a;
    } else {
        d.y = 0.0f;
        func_0020D990(e, &d);
        e->fBC |= 0x10;
    }
}

//@ func_0020B060 0x20b060
static void func_0020B060(T20AE *e) {
    T20AE *t = e->f08;
    Chara *c;
    Chara *tc;
    u32 v;
    u8 s;
    if (t == NULL || !(t->fB8 & 1)) {
        return;
    }
    s = t->f10->f79;
    if (e->f10->f79 == s) {
        return;
    }
    if (t->fB8 & 0x2000) {
        return;
    }
    c = e->f14;
    if (!(c->m.f30->f18 & 2)) {
        return;
    }
    func_001F96F0(e);
    v = func_0020DEB0(e, 0);
    if (!(t20a_rand() % 100 < v)) {
        return;
    }
    tc = t->f14;
    if (tc->m.f30->f14 == NULL) {
        return;
    }
    if (!t20a_act_in(tc->m.f30->f14, tc->m.f3C)) {
        return;
    }
    if (vu0Distance2(&c->f40, &tc->f40) <= 250000.0f) {
        t20a_stop(c);
        func_0020D9B0(e, 0x80000);
        t20a_state(e, 6);
        e->fBC &= ~0x80000;
    }
}

//@ func_0020B260 0x20b260
static int func_0020B260(T20AE *e) {
    T20ABool has;
    T20AE *t;
    Chara *tc;
    Chara *c;
    QVec d;
    f32 dot;
    int in;
    u8 k;
    if (e->fB8 & 0x2000) {
        return 0;
    }
    t = e->f08;
    has = t != NULL;
    if (!has) {
        return 0;
    }
    if (e->f7C >= 2) {
        return 0;
    }
    tc = t->f14;
    if (!tc->b19C_1) {
        return 0;
    }
    c = e->f14;
    {
        QVec *pb = &c->f90;
        QVec *pa = &tc->f90;
        QVec *pd = &d;
        vu0SubVector(pd, pa, pb);
    }
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    dot = vu0InnerProduct(&d, &c->f70);
    if (dot < 0.0f || dot * dot < 0.5f) {
        return 0;
    }
    k = e->f68->f1C;
    in = 0;
    if (k >= 8 && k < 12) {
        in = 1;
    }
    if (in) {
        if (!(c->m.f30->f18 & 2)) {
            return 0;
        }
        t20a_stop(c);
        func_0020D9B0(e, 0x80000);
        t20a_state(e, 6);
        e->fBC &= ~0x80000;
    } else {
        func_0020EC00(e);
    }
    return 1;
}

//@ func_0020B440 0x20b440
static int func_0020B440(T20AE *e) {
    Chara *c = e->f14;
    T20AE *t;
    Chara *tc;
    u32 v;
    QVec d;
    {   /* the previous action's id (NULL test first: the 0xFFFF path falls through) */
        u16 id = c->m.f34 == NULL ? 0xFFFF : c->m.f34->f00;
        if (id != 0x70 && id != 0x72) {
            return 0;
        }
    }
    t = e->f08;
    if (t == NULL || !(t->fB8 & 1)) {
        return 0;
    }
    {
        u8 s = t->f10->f79;
        if (e->f10->f79 == s) {
            return 0;
        }
    }
    func_001F96F0(e);
    v = func_0020DEB0(e, 1);
    if (!(t20a_rand() % 100 < v)) {
        return 0;
    }
    tc = t->f14;
    if (tc->m.f30->f14 == NULL) {
        return 0;
    }
    if (!t20a_act_in(tc->m.f30->f14, tc->m.f3C)) {
        return 0;
    }
    if (!(vu0Distance2(&c->f90, &tc->f90) <= 250000.0f)) {
        return 0;
    }
    t20a_stop(c);
    vu0SubVector(&d, &tc->f90, &c->f90);
    if (vu0InnerProduct(&d, &c->f70) >= 0.0f) {
        func_0020AC50(e);
        func_0020D9B0(e, 0x80000);
        t20a_state(e, 6);
        e->fBC &= ~0x80000;
    } else {
        vu0OuterProduct(&d, &d, &SPR(QVec, 0x10));
        if (t20a_rand16() & 1) {
                    vu0ScaleVector(&d, &d, -1.0f);
                }
        d.y = 0.0f;
        func_0020D970(e, &d, 0x40);
    }
    return 1;
}

/* n of 100 cases, as a plain compare (t20a_chance gives a materialised 0 / 1) */
static inline int t20a_roll(u32 n) {
    return t20a_rand() % 100 < n;
}

/* An enemy starts its character kind's own routine (func_0020ABD0) by chance: with a target on
   the other side, in (setting + 1) * 20 of 100 cases */
//@ func_0020B750 0x20b750
static int func_0020B750(T20AE *e) {
    Chara *c = e->f14;
    Act *a = c->m.f30;
    Act *b = c->m.f34;
    T20AE *t;
    if (!(*(f32 *)c->m.pad5C < 2.0f) || (a != NULL && (a->f18 & 0x10)) ||
        (b != NULL && !(b->f18 & 0x10))) {
        return 0;
    }
    if (!(e->fBC & 0x80000)) {
        return 0;
    }
    t = e->f08;
    if (t == NULL || !(t->fB8 & 0xC)) {
        return 0;
    }
    if (e->f10->f79 == t->f10->f79) {
        return 0;
    }
    if (!(a->f18 & 4)) {
        return 0;
    }
    if (!t20a_roll((D_004DEAB0.f2E15 + 1) * 20)) {
        return 0;
    }
    func_0020ABD0(e);
    return 1;
}

//@ func_0020B8A0 0x20b8a0
static int func_0020B8A0(T20AE *e) {
    Chara *c = e->f14;
    T20AE *t;
    T20ABool has;
    u32 k;
    u32 n;
    QVec a;
    QVec b;
    f32 d;
    int sel;

    if (!(c->m.f30->f18 & 0x1000)) {
        return 0;
    }
    t = e->f08;
    has = t != NULL;
    if (!has) {
        return 0;
    }
    k = func_001F96F0(e)[0xA];
    vu0CopyVector(&a, &e->f14->f40);
    vu0CopyVector(&b, &t->f14->f40);
    d = vu0Distance2(&b, &a);
    if (d <= 160000.0f) {
        if (!(t20a_rand() % 100 < k / 3)) {
            return 0;
        }
        t20a_state(e, 2);
        {
            /* two definitions: f94 is loaded before the ground height */
            f32 y = c->f90.y;
            y = y - T20A_GND(c)->f10;
            if (!(t20a_fabs(y) <= 200.0f) || (t20a_rand() & 1)) {
                sel = 0x23;
            } else {
                sel = 0x22;
            }
        }
        func_00278750(e, sel);
        return 1;
    }
    /* n has two definitions, so k / n is divided before the LCG as in the original */
    if (d <= 640000.0f) {
        n = 10;
    } else {
        n = 3;
    }
    n = k / n;
    if (!(t20a_rand() % 100 < n)) {
        return 0;
    }
    func_0020D9E0(e, 0x10);
    return 1;
}

//@ func_0020BB00 0x20bb00
static int func_0020BB00(T20AE *e) {
    if (func_0020B8A0(e)) {
        return 1;
    }
    if (!(D_004E2F70[0] & 8) || (e->fB8 & 0x10)) {
        if (func_0020B750(e)) {
            return 1;
        }
        if (func_0020B440(e)) {
            return 1;
        }
    }
    return 0;
}

//@ func_0020BB90 0x20bb90
static int func_0020BB90(T20AE *e) {
    return func_0020B8A0(e) != 0;
}

//@ func_0020BBB0 0x20bbb0
static void func_0020BBB0(T20AE *e) {
    T20AE *t = e->f08;
    Chara *c = e->f14;
    Chara *tc;
    u32 m;
    QVec d;
    f32 a;

    if (t == NULL || !(t->fB8 & 1) || t20a_same_side(e, t)) {
        t20a_stop(c);
        t20a_state(e, 0);
        return;
    }
    tc = t->f14;
    m = e->fB8 & 0x60;
    if (m || t20a_kind_8_11(e->f68->f1C)) {
        if ((c->m.f30->f18 & 4) && t20a_atk2C(tc, 0x8000000)) {
            u32 n;
            if (m) {
                n = 6;
            } else {
                n = D_004E18C5[0] * 2 + 4;
            }
            if (t20a_chance(n)) {
                t20a_stop(c);
                func_0020ABD0(e);
                return;
            }
        }
    }
    vu0SubVector(&d, &tc->f40, &c->f40);
    a = vu0Micro30(d.x, d.z);
    if (!tc->b19C_1) {
        if ((t->fB8 & 2) || t20a_atk28(tc, 0x4000000) || tc->m.f30->f14 == NULL
            || (!t20a_act_in(tc->m.f30->f14, tc->m.f3C) && !t20a_act_pre(tc))
            || !(t20a_fabs(wrap_h(a - c->f50.y)) <= 1.4835298f)) {
            t20a_stop(c);
            t20a_state(e, 0);
            return;
        }
    }
    func_0020D9B0(e, 0x80000);
}

//@ func_0020BF40 0x20bf40
static void func_0020BF40(T20AE *e) {
    Chara *c = e->f14;
    Chara *t;
    int r;
    int v;

    if (!c->m.b9C_2) {
        t20a_state(e, 0);
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    t = c->m.fA0;
    if (!t) {
        t = c->m.fA4;
    }
    if (!t) {
        t20a_state(e, 0);
        return;
    }
    {
        int ca = c->f159;
        int ta = t->f159;
        if (ca == 0 && ta == 0) {
            r = 50;
        } else {
            r = ca * 100 / (ca + ta);
        }
    }
    if (e->fB8 & 0x60) {
        u8 b = e->f7B;
        u32 rnd = t20a_rnd5(r);
        v = (20 - b) / 2 + 11 + func_001F9390(e) - rnd;
    } else {
        u8 b = e->f7B;
        u32 rnd = t20a_rnd5(r);
        v = func_001F92D0() + func_001F9330(e) + (20 - b) / 2 - rnd;
    }
    e->f78 = v;
    func_0020D9E0(e, 1);
}

//@ func_0020C1A0 0x20c1a0
static void func_0020C1A0(T20AE *e) {
    if (!(e->f14->m.f30->f18 & 0x200000)) {
        t20a_state(e, 0);
    } else if (e->f78 <= 0) {
        u8 b = e->f7B;
        u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
        SPR(u32, 0x15C) = x;
        e->f78 = (int)((x >> 16 & 0xFFFF) % 20 * 5 + 80) / (b + 1);
        func_0020D9E0(e, 0x783F);
    }
}

//@ func_0020C260 0x20c260
static void func_0020C260(T20AE *e) {
    if (!(e->f14->m.f30->f18 & 0x40)) {
        t20a_state(e, 0);
    } else if (e->f78 <= 0) {
        func_0020D9E0(e, 0x783F);
    }
}

//@ func_0020C2C0 0x20c2c0
static void func_0020C2C0(T20AE *e) {
    switch (e->f7D) {
    case 3:
        func_0020C260(e);
        break;
    case 4:
        func_0020C1A0(e);
        break;
    case 5:
        func_0020BF40(e);
        break;
    case 6:
        func_0020BBB0(e);
        break;
    }
}

//@ func_0020C350 0x20c350
static void func_0020C350(T20AE *e) {
    T20A98 *p = &e->f98;
    if (p->fC > 0) {
        p->fC--;
    }
    if (e->fBC & 0x8000000) {
        if (!((T20ABool)(p->fC > 0))) {
            p->f0 = 1.0f;
            e->fBC &= ~0x8000000;
        }
    } else if (e->fBC & 0x10000000) {
        if (!((T20ABool)(p->fC > 0))) {
            p->f4 = 1.0f;
            e->fBC &= ~0x10000000;
        }
    } else if (e->fBC & 0x20000000) {
        if (!((T20ABool)(p->fC > 0))) {
            p->f11 = 0;
            e->fBC &= ~0x20000000;
        }
    }
}

//@ func_0020C430 0x20c430
static void func_0020C430(T20AE *e) {
    switch (e->f68->f1C) {
    case 0:
        func_00243720(e);
        break;
    case 1:
        func_002410F0(e);
        break;
    case 2:
        func_0033BDC0(e);
        break;
    case 3:
        func_00241480(e);
        break;
    case 4:
        func_00243F20(e);
        break;
    case 5:
        func_00243C80(e);
        break;
    case 6:
        func_002424A0(e);
        break;
    case 7:
        func_00241300(e);
        break;
    case 8:
        func_002F6B50(e);
        break;
    case 9:
        func_002F7520(e);
        break;
    case 10:
        func_002F5DA0(e);
        break;
    case 11:
        func_002F7010(e);
        break;
    case 12:
        func_002B94A0(e);
        break;
    case 13:
        func_002B7290(e);
        break;
    case 14:
        func_002B7920(e);
        break;
    case 15:
        func_002B7D80(e);
        break;
    case 16:
        func_002B8ED0(e);
        break;
    case 17:
        func_002B87F0(e);
        break;
    }
}

//@ func_0020C590 0x20c590
static void func_0020C590(T20AE *e) {
    u32 f = e->f68->f28;
    if (f & 4) {
        func_002F98A0(e);
    } else if (f & 8) {
        func_002F9C50(e);
    } else if (f & 0x10) {
        func_002F7A50(e);
    } else if (f & 0x20) {
        func_002F8110(e);
    } else if (f & 0x40) {
        func_002F8970(e);
    } else if (f & 0x80) {
        func_002F9270(e);
    }
}

//@ func_0020C650 0x20c650
static void func_0020C650(T20AE *e, int b) {
    T20AXZ p;
    UnitCell c;
    T20ABool has;
    if (!func_0020EE40(e)) {
        return;
    }
    func_0020F030(e, b, 0);
    if (e->f7D == 2) {
        func_0020AA80(e);
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    func_00191510(&p, &e->f14->f40);
    c.x = (s32)p.x / 5000;
    c.z = (s32)p.z / 5000;
    if (func_00190890((u8 *)&c, 2)) {
        func_00210220(e);
        return;
    }
    if (e->f14->m.f30->f18 & 0x20) {
        return;
    }
    if (e->fB8 & 0x2000) {
        func_0020C590(e);
        return;
    }
    has = e->f08 != NULL;
    if (has && (e->f08->f14->m.b9C_2 || (e->f08->f14->m.f30->f1C & 0x20))) {
        func_0020D9B0(e, 0x80000);
        func_0020D930(e);
        return;
    }
    if (b) {
        func_00241D10(e);
    } else {
        func_0020C430(e);
    }
}

//@ func_0020C800 0x20c800
static int func_0020C800(T20AE *e) {
    T20ABool has;
    if (func_0020F8C0(e)) {
        if (!(e->f08->fB8 & 0xC)) {
            func_0020F690(e);
        }
    } else if (!func_0020F2E0(e) && !func_0020F690(e)) {
        if (e->fB8 & 0x180) {
            e->f10->f7A = 1;
        }
        t20a_state(e, 0);
        return 0;
    }
    has = e->f08 != NULL;
    if (has) {
        func_0020C650(e, e->f0C != NULL);
    }
    return 1;
}

//@ func_0020C8D0 0x20c8d0
static void func_0020C8D0(T20AE *e) {
    T20AU *u = e->f10;
    UnitCell c;
    T20ABool has;
    if (u->f84 & 0x200) {
        func_00353EC0(e);
        return;
    }
    if (u->f7A != 2) {
        t20a_target(e, NULL);
        if (func_0020EE40(e)) {
            if (((u->flags & 0x4000000) || (e->fB8 & 0x180)) && u->f79 == 0 && !(u->flags & 0x800) &&
                u->f7A != 3) {
                c.x = (s32)e->f30.x / 5000;
                c.z = (s32)e->f30.z / 5000;
                if (c.w != u->f40.w && !func_001F9CC0((u8 *)&c, 0)) {
                    t20a_state(e, 0);
                    return;
                }
            }
            has = e->f0C != NULL;
            if (!has || func_00241C30(e)) {
                func_00210220(e);
            }
        } else {
            t20a_state(e, 0);
        }
    } else {
        func_0020C800(e);
    }
}

//@ func_0020CAA0 0x20caa0
static void func_0020CAA0(T20AE *e) {
    T20AU *u = e->f10;
    u32 f;
    if ((e->fB8 & 0x180) && !func_0020DC40(e)) {
        func_0020DB80(e);
        return;
    }
    if (u->f7A != 2) {
        t20a_target(e, NULL);
        if (e->fBC & 0x210000) {
            f = e->f68->f28;
            if (f & 0x20) {
                goto stop;
            }
            if ((e->fB8 & 0x180) && ((f & 0x10) || (f & 4))) {
                func_0020DB80(e);
                return;
            }
            e->fBC &= ~0x210000;
        }
    stop:
        t20a_stop(e->f14);
    } else if (!func_0020C800(e) && (e->fB8 & 0x180)) {
        func_0020DB80(e);
    }
}

//@ func_0020CBF0 0x20cbf0
static void func_0020CBF0(T20AE *e) {
    if (D_004E2F70[0] & 0x10) {
        func_0020C8D0(e);
        return;
    }
    if (D_004E2F70[0] & 8) {
        if (D_004E2F70[0] & 0x4000000) {
            t20a_stop(e->f14);
            return;
        }
        switch (D_004E2DC8[0]) {
        case 0:
            func_0033B5C0(e);
            break;
        case 1:
            func_0033B6D0(e);
            break;
        case 2:
            func_00339CF0(e);
            break;
        case 3:
            func_0033A5E0(e, 1);
            break;
        case 4:
            func_0033A640(e);
            break;
        case 5:
            func_0033B430(e, 1);
            break;
        }
    }
}

//@ func_0020CCF0 0x20ccf0
static void func_0020CCF0(T20AE *e) {
    if (func_0020EE40(e)) {
        if (func_0020F9B0(e)) {
            func_0031FB00(e);
            return;
        }
        if (e->fBC & 0x100000) {
            t20a_stop(e->f14);
        } else {
            func_00210220(e);
        }
        func_0020DA90(e, 0);
    } else {
        t20a_state(e, 0);
        func_0020DA00(e);
    }
}

//@ func_0020CDB0 0x20cdb0
static void func_0020CDB0(T20AE *e) {
    T20ABool has = e->f0C != NULL;
    Chara *c;
    if (has) {
        t20a_stop(e->f14);
        return;
    }
    if (e->fB8 & 0x60000) {
        if (e->fBC & 0x1000000) {
            if (func_0020EE40(e)) {
                if (func_0020F9B0(e)) {
                    t20a_stop(e->f14);
                    e->fBC &= ~0x1000000;
                } else {
                    func_00210220(e);
                }
            } else {
                t20a_state(e, 0);
                e->fBC &= ~0x1000000;
            }
        } else {
            t20a_stop(e->f14);
            t20a_state(e, 0);
        }
    } else {
        c = e->f14;
        if (!(vu0Distance2XZ(&c->f40, &D_004F5940[0].f14->f40) <= SPR(f32, 0x170) ||
              ((D_004E2F70[0] & 2) && vu0Distance2XZ(&c->f40, &D_004F5940[1].f14->f40) <= SPR(f32, 0x170)))) {
            func_00181A00(e);
        } else {
            t20a_stop(c);
        }
    }
}

//@ func_0020CFF0 0x20cff0
static void func_0020CFF0(T20AE *e) {
    T20ABool i;
    T20AE *t;
    f32 r;
    f32 d;

    if (e->fB8 & 0x20) {
        i = T20A_FALSE;
    } else {
        i = T20A_TRUE;
    }
    t = T20A_E(i);
    r = func_001F9410(e, 1);
    d = vu0Distance2XZ(&e->f14->f40, &t->f14->f40);
    if (d > r) {
        {   /* the pointer local and the ?: keep addiu v1, s1, 0x98 (a plain compare folds it into 0xA9(s1)) */
            T20A98 *p = &e->f98;
            p->f11 = d > SPR(f32, 0x170) ? 1 : 0;
        }
        t20a_target(e, t);
        e->fBC |= 0x2000000;
        if (func_0020EE40(e)) {
            func_00210220(e);
        }
    } else {
        T20AE *g;
        T20ABool has;
        int ok;

        g = e->f08;
        e->fBC &= ~0x2000000;
        has = e->f08 != NULL;
        if (has && (g->fB8 & 1) && !(g->fB8 & 2) && g != t && !func_00190910(&g->f14->f40, 2)) {
            ok = 1;
        } else {
            switch (e->f68->f1C) {
            case 12:
                ok = func_002B9520(e, t, r);
                break;
            case 16:
                ok = func_002B8F50(e, t, r);
                break;
            case 13:
                ok = func_002B7310(e, t, r);
                break;
            case 14:
            case 15:
                ok = func_002B7E10(e, t, r);
                break;
            case 17:
                ok = func_002B8870(e, t, r);
                break;
            default:
                ok = 0;
                break;
            }
        }
        if (ok) {
            func_0020C650(e, 0);
        } else {
            t20a_stop(e->f14);
            t20a_state(e, 0);
            t20a_target(e, NULL);
        }
    }
}

//@ func_0020D2C0 0x20d2c0
void func_0020D2C0(T20AE *e) {
    Chara *c = e->f14;
    u32 st = e->f7D;                /* u32: sltiu for st >= 3 (u8: andi + slti) */

    if (e->f78 > 0) {
        e->f78--;
    }
    if (!(e->fB8 & 0xC)) {
        func_0020C350(e);
    }
    if (e->fBC & 0x10) {
        e->fBC &= ~0x10;
        e->fBC |= 0x20;
    } else if (e->fBC & 0x20) {
        e->fBC &= ~0x20;
        t20a_stop(c);
    }
    {
        T20ALife *l = &e->f80;      /* kept in a1 for the store */
        if (l->f4 > l->f2) {        /* f4 first: lh 0x84 before lh 0x82 */
            l->f4--;
        }
    }
    if (st == 1) {
        if (c->f188 >= 0xB4) {
            T20AXZ xz;
            func_00191510(&xz, &e->f14->f40);
            e->f30 = xz;
            c->f188 = 0;
            e->fBC &= ~2;
            e->fBC |= 4;
        } else if (c->f188 == 300) {
            if (!func_0016BCF0(c)) {
                func_0020D840(e, 0x100020);
            }
        }
    }
    if (e->fB8 & 0x8400) {
        if (e->fB8 & 0x8000) {
            func_0031F7A0(e);
        }
        return;
    }
    if (st >= 3) {
        func_0020C2C0(e);
        return;
    }
    if (!func_0020B260(e)) {
        if (e->fBC & 0x100000) {
            func_00242560(e, st);
        } else if (e->fB8 & 0x60) {
            if (func_0020BB90(e)) {
                return;
            }
        } else {
            u8 k = e->f68->f1C;
            int in = 0;
            if (k >= 8 && k < 12) {
                in = 1;
            }
            if (in && func_0020BB00(e)) {
                return;
            }
        }
    }
    if (e->fB8 & 0x2000) {
        u32 f = e->f68->f28;
        if (f & 0x20) {
            func_002F7D30(e);
        } else if (f & 8) {
            func_002F99C0(e);
        } else if (f & 0x40) {
            func_002F8220(e);
        } else if (f & 0x80) {
            func_002F8B30(e);
        }
    } else {
        T20ABool has = e->f0C != NULL;
                if (!has && !(e->fBC & 0x200) && !(c->m.f30->f18 & 0x800) && !(c->m.f30->f18 & 0x20) && (e->f7D == 0 || (e->fBC & 1))) {
                    func_0020AC50(e);
                }
    }
    if (!(e->fB8 & 0x1000)) {
        func_0020B060(e);
    }
}

//@ func_0020D600 0x20d600
void func_0020D600(void) {
    int flag;
    u32 f;
    T20AE *e;
    u32 i;
    u32 k;
    int h;
    flag = 0;
    h = func_00102330(0x8340, func_001C32D0, &flag);
    k = *(u32 *)&D_004E5BE0.padFE20[0x168AC - 0xFE20];
    for (i = 0; i < SPR(u32, 0x164); i++) {
        if (flag) {
            break;
        }
        e = T20A_E(k);
        if (k < 0x8E) {
            k++;
        } else {
            k = 0;
        }
        if (!(e->fB8 & 1) || (e->fB8 & 2) || e->f7D >= 3) {
            continue;
        }
        if (!(e->fB8 & 0xB000) && !(e->fBC & 0x200) && e->f7D == 0) {
            t20a_stop(e->f14);
        }
        f = e->fB8;
        if (!(f & 0xA46C)) {
            func_0020C8D0(e);
        } else if (f & 0x60) {
            func_0020CFF0(e);
        } else if (f & 0x2000) {
            func_0020CAA0(e);
        } else if (f & 0x400) {
            func_0020CDB0(e);
        } else if (f & 0x8000) {
            func_0020CCF0(e);
        } else if (f & 0x10) {
            func_0020CBF0(e);
        }
    }
    *(u32 *)&D_004E5BE0.padFE20[0x168AC - 0xFE20] = k;
    func_00102310(h);
}

/* func_0020D840 (tu_0020A1F0, 0x50) - MATCH, batch 288 Part C (study): the parked best with vu0SubVector written as an asm statement whose operand list is (b, a, d) - T20A_SUBV(&d, &e->f20, &e->f14->f40) with "r"(b), "r"(a), "r"(d) - so &e->f20 and the e->f14 load come before &d (tools/regwhatif.py: an order question, the instructions in the original's order give every register). The asm text is vu0SubVector's; of the six operand orders only (b, a, d) matches ((d, b, a) / (b, d, a) keep 88.2%). The "not tried" lead of batch 126. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0020A1F0.c --variants staging/fixes/tu_0020A1F0__func_0020D840.c */
/* vu0SubVector(d, a, b) with the asm operands listed b, a, d (func_0020D840) */
#define T20A_SUBV(d, a, b) __asm__ __volatile__(VU0_NR \
        "lqc2 $vf1, 0x0(%1)\n" \
        "lqc2 $vf2, 0x0(%0)\n" \
        "vsub.xyzw $vf3, $vf1, $vf2\n" \
        "sqc2 $vf3, 0x0(%2)\n" \
        VU0_RE : : "r"(b), "r"(a), "r"(d) : "memory")

//@ func_0020D840 0x20d840
void func_0020D840(T20AE *e, int k) {
    QVec d;
    T20A_SUBV(&d, &e->f20, &e->f14->f40);
    d.y = 0.0f;
    func_00150660(e->f14, &d, k);
}

//@ func_0020D890 0x20d890
void func_0020D890(T20AE *e) {
    QVec d;
    vu0SubVector(&d, &e->f20, &e->f14->f40);
    d.y = 0.0f;
    func_00150980(e->f14, &d);
}

//@ func_0020D8D0 0x20d8d0
void func_0020D8D0(T20AE *e) {
    QVec d;
    QVec *b = &e->f20;
    vu0SubVector(&d, &e->f14->f40, b);
    d.y = 0.0f;
    vu0OuterProduct(&d, &D_00377170, &d);
    func_00150980(e->f14, &d);
}

//@ func_0020D930 0x20d930
void func_0020D930(T20AE *e) {
    QVec d;
    QVec *b = &e->f20;  /* without this local: v0/v1 swapped for the two sources */
    vu0SubVector(&d, &e->f14->f40, b);
    d.y = 0.0f;
    func_00150980(e->f14, &d);
}

//@ func_0020D970 0x20d970
void func_0020D970(T20AE *e, QVec *d, int k) {
    func_00150660(e->f14, d, k);
}

//@ func_0020D990 0x20d990
void func_0020D990(T20AE *e, QVec *d) {
    func_00150980(e->f14, d);
}

//@ func_0020D9B0 0x20d9b0
void func_0020D9B0(T20AE *e, u32 m) {
    func_00150CE0(e->f14, m & 0x3FFF8000);
}

//@ func_0020D9E0 0x20d9e0
void func_0020D9E0(T20AE *e, u32 m) {
    func_00150CC0(e->f14, m & 0x7FFF);
}

//@ func_0020DA00 0x20da00
void func_0020DA00(T20AE *e) {
    int k;
    if (e->fBC & 0x40000000) {
        k = e - D_004F5940;
        func_002EAB30(k, 0x717);
        func_002EAB30(k, 0x719);
        e->fBC &= ~0x40000000;
    }
}

//@ func_0020DA90 0x20da90
void func_0020DA90(T20AE *e, int b) {
    int k;
    if (!(e->fBC & 0x40000000)) {
        k = e - D_004F5940;
        switch (e->f68 - (T20ARec *)D_004C7850[0]) {
        case 0x239:
            func_002EB0E0(k, b ? 0x719 : 0x717);
            break;
        case 0x23A:
        case 0x23B:
            func_002EB0E0(k, 0x717);
            break;
        }
        e->fBC |= 0x40000000;
    }
}

//@ func_0020DB80 0x20db80
void func_0020DB80(T20AE *e) {
    if (!(e->fB8 & 0x180)) {
        e = T20A_E(e->f10->f14);
    }
    for (; e != NULL; e = e->f04) {
        e->fB8 &= ~0x6000;
        e->fBC &= ~0x210000;
        func_0020EC00(e);
        t20a_stop(e->f14);
    }
}

//@ func_0020DC40 0x20dc40
static int func_0020DC40(T20AE *e) {
    T20AU *u = e->f10;
    T20ARec *m;
    int i;
    int cnt;
    int lim;
    int chk;
    T20AE *p;
    int n;
    T20ABool has;
    QVec d;
    if (u->f7A == 3) {
        return 0;
    }
    switch (u->f7B) {
    case 4:
    case 3:
        if (!func_001F75A0(u, u)) {
            return 0;
        }
        break;
    }
    m = e->f68;
    if (m->f28 & 4) {
        lim = 2;
        chk = 0;
    } else if (m->f28 & 0x20) {
        lim = 3;
        chk = 0;
    } else {
        lim = 3;
        chk = u->f7A == 2;
    }
    n = m->f1E + 1;
    i = 1;
    cnt = 0;
    for (p = e->f04; p != NULL; p = p->f04, i++) {
        if (p->fB8 & 0x4000) {
            cnt++;
        }
    }
    if (!(cnt + (n - i) < lim)) {
        return 0;
    }
    if (chk) {
        has = e->f08 != NULL;
        if (has) {
            vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
            if (e->fB8 & 0x1000) {
                if (vu0Distance2(&d, &SPR(QVec, 0xC0)) <= 90000.0f) {
                    return 0;
                }
            } else if (vu0InnerProduct(&e->f14->f70, &d) < 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

//@ func_0020DE60 0x20de60
int func_0020DE60(T20AE *e) {
    if (!(e->fB8 & 0x80) || (D_004E2F70[0] & 0x4000000)) {
        return 0x17;
    }
    return func_001F7D70(e->f10);
}

//@ func_0020DEB0 0x20deb0
int func_0020DEB0(T20AE *e, int b) {
    u8 k = e->f68->f1C;
    int v;
    u8 *p;
    int m;
    f32 cur;
    f32 max;
    if (k == 2) {
        m = 2;
        if (b) {
            m = 3;
        }
        return m * (e->f7B + 2);
    }
    p = func_001F96F0(e);
    if (b) {
        v = p[0xC];
    } else {
        v = p[0xB];
    }
    if (k == 0x10) {
        cur = e->f80.f2;
        max = e->f80.f0;
        if (cur < 0.5f * max) {
            f32 r = cur / max;
            v -= (s32)(v * ((50.0f - 100.0f * r) / 100.0f));
            if (v > 0) {
                return v;
            }
            return 0;
        }
    }
    return v;
}

//@ func_0020DFD0 0x20dfd0
static int func_0020DFD0(int a, int b, int n, T20AE *d, T20AE *e, int *out) {
    T20ALife *l;
    u32 r;
    u32 v;
    if (e->fB8 & 0x846C) {
        return 0;
    }
    if ((e->fB8 & 0x80) && (e->f10->flags & 0x800)) {
        return 0;
    }
    if (a == 2) {
        return 1;
    }
    if (b == 5 && n > 0) {
        r = D_004E18C5[0] + 4;
        l = &d->f80;
        if (!((T20ABool)(l->f2 < MIN(l->f0 / 4, 50)))) {
            r *= 2;
        }
        if (r) {
            v = t20a_rand() % r;
        } else {
            v = 0;
        }
        if (!((T20ABool)(n - 1 < v))) {
            *out = 1;
            return 1;
        }
    }
    return 0;
}

//@ func_0020E100 0x20e100
static int func_0020E100(T20AE *e) {
    if ((e->fB8 & 0x80) && (e->f10->f84 & 0x800)) {
        return 1;
    }
    return 0;
}

/* a player's record; an inline: the row's address first, then its member (`lw 0x4348(v0)`;
   func_0020E140) */
static inline GsPlayer *t20a_pl(int k) {
    return &D_004DEAB0.pl[k];
}

/* f168 runs and f18B is set, as a 0 / 1 value (f18B: `slti; xori`; func_0020E140) */
static inline int t20a_boost(Chara *c) {
    return c->f168 > 0.0001f ? c->f18B >= 1 : 0;
}

/* the life (l->f2) under a quarter of the maximum (at most 50) / under half (at most 100) */
static inline T20ABool t20a_lowq(T20ALife *l) {
    return l->f2 < MIN(l->f0 / 4, 50);
}
static inline T20ABool t20a_lowh(T20ALife *l) {
    return l->f2 < MIN(l->f0 / 2, 100);
}

/* the damage of a hit on the entry e by t (NULL with kind 5: only the record's power). kind:
   0..2 = attack against defence, 3 / 4 = the two throws' formulas; a = 1 / 2 a stronger blow,
   b = 4 / 5 with the count n: a charge's extra damage; *out: func_0020DFD0. In a battle between
   plain entries the levels scale it; at most 32767 */
//@ func_0020E140 0x20e140
int func_0020E140(T20AE *t, T20AE *e, T20AMot *m, int kind, int a, int b, int n, int *out) {
    f32 dmg;
    f32 r;
    Chara *c;
    Chara *o;
    T20ABool has;
    if (D_004E2F70[0] & 0x14280000) {
        return 0;
    }
    if (e->fBC & 0x4000000) {
        return 0;
    }
    if (D_0039C4A8 != 0 && (e->fB8 & 0x80000)) {
        return 0;
    }
    if (kind == 5) {
        if (func_0020E100(e)) {
            return 0;
        }
        r = t20a_max((f32)m->f4 * D_004E2F9C[0], 1.0f);
        goto out;
    }
    if (t == NULL) {
        return 0;
    }
    if (!(t->fB8 & 0xC) && func_0020E100(e)) {
        return 0;
    }
    if (func_0020DFD0(a, b, n, t, e, out)) {
        r = e->f80.f0;
        goto out;
    }
    switch (kind) {
    case 0:
    case 2:
    case 1:
        dmg = (f32)m->f4 * ((f32)t->f8A * t->f98.f0) / ((f32)e->f8C * e->f98.f4);
        has = t->f0C != NULL;
        if (has) {
            dmg *= 0.0025f * (f32)(t->f8E + 200);
        }
        has = e->f0C != NULL;
        if (has) {
            dmg /= 0.0025f * (f32)(e->f8E + 200);
        }
        break;
    case 3:
        has = t->f0C != NULL;
        if (has) {
            dmg = 250.0f * (5.0f + (f32)t->f0C->f8A * t->f0C->f98.f0) / ((f32)e->f8C * e->f98.f4);
            dmg *= 0.0025f * (200.0f + (1.0f + 0.5f * (f32)t->f98.fE) * (f32)t->f8E);
        } else {
            dmg = 250.0f * (5.0f + (f32)t->f8A * t->f98.f0) / ((f32)e->f8C * e->f98.f4);
        }
        break;
    case 4:
        dmg = 5.0f * (200.0f + (f32)t->f8C * t->f98.f4) / ((f32)e->f8C * e->f98.f4);
        break;
    default:
        dmg = 0.0f;
        break;
    }
    if (t->fB8 & 0xC) {
        T20ABool pl;
        int cnt;
        if (t->fB8 & 4) {
            pl = T20A_FALSE;
        } else {
            pl = T20A_TRUE;
        }
        cnt = t20a_pl(pl)->f08;
        if (cnt >= 20) {
            cnt = MIN(cnt, 300);
            dmg *= 1.0f + 0.00055555557f * (f32)(cnt * t->f98.f12);
        }
    }
    if (e->fB8 & 0xC) {
        T20ALife *l = &e->f80;
        if (t20a_lowq(l)) {
            dmg *= 0.5f;
        } else if (t20a_lowh(l)) {
            dmg *= 0.75f;
        }
        dmg *= D_004FC4EC[0];
        if (D_004E2DC0[0] == 0 && D_004E2F94[0] == 7) {
            dmg *= 1.5f;
        }
    }
    c = t->f14;
    o = e->f14;
    if (a == 1) {
        dmg *= 1.5f;
    }
    if (a == 2) {
        dmg *= 1.5f;
    }
    if (c->f176 > 0) {
        dmg *= 1.5f;
    }
    if (o->f176 > 0) {
        dmg *= 1.5f;
    }
    if (c->b19E_0) {
        dmg *= 1.2f;
    }
    if (o->b19E_0) {
        dmg *= 1.2f;
    }
    if (o->m.f30->f18 & 0x20) {
        dmg *= 0.5f;
    }
    if (c->b19C_1 && t->fB0 > 0) {
        dmg *= 1.2f;
    }
    if (c->f168 > 0.0001f) {
        if (t20a_boost(c)) {
            dmg *= 1.1f;
        }
        if (func_0029DA60(c)) {
            dmg *= 1.2f;
        }
    }
    if (e->f14->f172 > 0) {
        dmg += 1.0f + 0.06666667f * (f32)n;
    }
    switch (b) {
    case 4:
        dmg += 2.0f * (f32)n;
        break;
    case 5:
        if (n > 0) {
            f32 x = (f32)e->f80.f2 / (f32)(D_004E18C5[0] + 6);
            if ((e->fB8 & 0x80) && e->f10->f7C < 3) {
                x *= 0.5f;
            }
            dmg += t20a_max(x, 1.0f);
        }
        break;
    }
    dmg = t20a_max(dmg, 1.0f);
    if (!(t->fB8 & 0xC) && !(e->fB8 & 0x6C)) {
        if (e->fB8 & 0x200) {
            if (!(t->fB8 & 0x200)) {
                dmg = t20a_max(0.5f * dmg, 1.0f);
            }
            if ((e->f10->flags & 0x200) && e->f10->f79) {
                if (e->f80.f2 * 3 < e->f80.f0) {
                    dmg = 0.0f;
                } else {
                    dmg = MIN(e->f80.f2 - 1, (int)dmg);
                }
            }
        } else if (t->fB8 & 0x60) {
            dmg *= 2.5f + 0.1f * (f32)func_001F97F0(t);
        } else if (t->fB8 & 0x200) {
            if (t->f10->flags & 0x200) {
                dmg *= 4.0f;
            } else if ((u32)(t->f68 - (T20ARec *)D_004C7850[0]) < 40) {
                dmg *= 4.0f;
            } else {
                dmg *= 3.0f;
            }
        } else {
            dmg *= 2.0f;
        }
    }
    r = t20a_min(dmg, 32767.0f);
out:
    return (s16)r;
}

//@ func_0020EC00 0x20ec00
void func_0020EC00(T20AE *e) {
    u8 t;
    u8 *p;
    u32 f;
    t20a_state(e, 0);
    if (e->fB8 & 0x2000) {
        u8 *row = D_00397FE0[e->f7B];
        f = e->f68->f28;
        if (f & 0x40) {
            t = row[4];
        } else if (f & 0x80) {
            t = row[6];
        } else {
            t = 0;
        }
    } else {
        p = func_001F96F0(e);
        if (e->fB8 & 0x10) {
            t = p[0xD];
            if (D_004E2F70[0] & 8) {
                switch (D_004E2DC8[0]) {
                case 1:
                    t = (t + 1) * 2;
                    break;
                case 3:
                case 5:
                    t = (t + 1) * 5;
                    break;
                case 4:
                    t = 20;
                    break;
                }
            }
            t20a_stop(e->f14);
            func_0020D9E0(e, 0x10);
        } else {
            if (e->f10 != NULL && (e->f10->f84 & 0x200)) {
                t = (20 - e->f7B) * 4;
            } else {
                u8 b = p[0xD];
                t = b + t20a_rand() % 40;
            }
            if (e->fB8 & 0x1000) {
                func_00240DC0(e);
            } else {
                t20a_stop(e->f14);
                if (e->f68->f1C == 2) {
                    func_0020D9B0(e, 0x80000);
                }
            }
        }
    }
    e->f78 = t;
}

//@ func_0020EE40 0x20ee40
int func_0020EE40(T20AE *e) {
    T20AXZ old = e->f18;
    T20AU *u = e->f10;
    T20AU *v;
    T20AE *t;
    T20ABool has;
    QVec pos;
    u64 cur;
    u64 p;
    if (func_00210120(e)) {
        goto done;
    }
    t = e->f08;
    has = t != NULL;
    if (has) {
        if (e->fB8 & 0x2000) {
            goto done;
        }
        if ((e->fB8 & 0x400) || !(has = e->f0C != NULL)) {
            vu0CopyVector(&pos, &t->f14->f90);
            func_0020FB30(e, &pos);
        } else {
            func_00241670(e);
        }
        goto done;
    }
    v = u->f18;
    has = v != NULL;
    if (has) {
        p = *(u64 *)((v->flags & 0x20000) ? &v->f30 : &v->f28);
        func_0020FB70(e, (T20AXZ *)&p);
        goto done;
    }
    has = u->f38.x != 0.0f;
    if (has) {
        p = *(u64 *)&u->f38;
        func_0020FB70(e, (T20AXZ *)&p);
        goto done;
    }
    v = u->f1C;
    has = v != NULL;
    if (has) {
        p = *(u64 *)((v->flags & 0x20000) ? &v->f30 : &v->f28);
        func_0020FB70(e, (T20AXZ *)&p);
        goto done;
    }
    return 0;
done:
    cur = *(u64 *)&e->f18;
    if (cur != *(u64 *)&old) {
        e->fBC |= 4;
        if (!(func_0018C890(&e->f38, (T20AXZ *)&cur) <= 1000000.0f)) {
            e->fBC &= ~2;
        }
    }
    return 1;
}

//@ func_0020F030 0x20f030
void func_0020F030(T20AE *e, int b, int dbl) {
    T20AE *t = e->f08;
    T20ABool has = t != NULL;
    f32 d;
    f32 lim[3];
    u32 i;
    if (has) {
        u8 s = t->f10->f79;
        if (e->f10->f79 == s) {
            e->f7C = 3;
            return;
        }
        d = vu0Distance2(&e->f14->f40, &t->f14->f40);
        if (dbl) {
            d *= 2.0f;
        }
        func_001F9680(e, b, t->fB8 & 0x8000, lim);
        for (i = 0; i < 3; i++) {
            if (d < lim[i]) {
                break;
            }
        }
        e->f7C = i;
    }
}

//@ func_0020F140 0x20f140
int func_0020F140(T20AE *e) {
    u8 side;
    u32 i;
    T20AE *p;
    T20AE *best;
    f32 bd;
    QVec pos;
    f32 d;
    t20a_target(e, NULL);
    best = NULL;
    bd = 1.5625e10f;
    vu0CopyVector(&pos, &e->f14->f40);
    side = e->f10->f79;
    for (p = &D_004F5940[4], i = 4; i < 143; i++, p++) {
        if ((p->fB8 & 1) && !(p->fB8 & 2) && side != p->f10->f79 && !(p->f14->m.f30->f18 & 0x40) &&
            func_00173DA0(&p->f14->f40, 300.0f) >= 3) {
            d = vu0Distance2XZ(&pos, &p->f14->f40);
            if (d < bd) {
                bd = d;
                best = p;
            }
        }
    }
    if (best) {
        t20a_target(e, best);
        return 1;
    }
    return 0;
}

//@ func_0020F2E0 0x20f2e0
int func_0020F2E0(T20AE *e) {
    T20AU *u;
    T20AU *f;
    T20AE *o;
    T20AE *p;
    T20AE *q;
    u32 k;
    QVec *ppos;
    f32 bd;     /* player 0's distance, later the best distance: the reuse is numbered last (f0) */
    QVec *pos;
    T20AE *best;
    f32 d;

    t20a_target(e, NULL);
    u = e->f10;
    f = u->f18;
    if (!(f->flags & 0x20000)) {
        return 0;
    }
    if (u->f79 == f->f79) {
        return 0;
    }
    o = T20A_E(f->f14);
    if (e->fB8 & 0x2000) {
        if (u->f79 == 0 || (f->flags & 0x400)) {
            if (o->fB8 & 2) {
                return 0;
            }
            t20a_target(e, o);
        } else {
            /* the nearer player (ppos is not pos: a second web of pos takes a1) */
            p = &D_004F5940[0];
            ppos = &e->f14->f40;
            if (D_004E2F70[0] & 2) {
                T20AE *p1;
                bd = vu0Distance2XZ(ppos, &p->f14->f40);
                p1 = &D_004F5940[1];
                if (vu0Distance2XZ(ppos, &p1->f14->f40) < bd) {
                    p = p1;
                }
            }
            if (p->fB8 & 2) {
                return 0;
            }
            t20a_target(e, p);
        }
        return 1;
    }
    if ((f->flags & 0x30) || (e->fB8 & 0x180) || (u->flags & 0x180)) {
        if (!(o->fB8 & 2)) {
            t20a_target(e, o);
            return 1;
        }
    }
    /* the partner entry: f7F's other half of the pair */
    k = e->f7F;
    if (k != 0) {
        int j;
        j = (k & 1) == 0 ? k - 1 : k + 1;
        for (q = o; q != NULL; q = q->f04) {
            if (j == q->f7F && !(q->fB8 & 2)) {
                t20a_target(e, q);
                return 1;
            }
        }
    }
    /* else the nearest free entry of the list (from its second entry when f7F >= 4) */
    bd = 1.5625e10f;
    pos = &e->f14->f40;
    if (!(k < 4)) {
        o = o->f04;
    }
    best = NULL;
    for (q = o; q != NULL; q = q->f04) {
        d = vu0Distance2XZ(pos, &q->f14->f40);
        if (d < bd && !(q->fB8 & 2)) {
            bd = d;
            best = q;
        }
    }
    if (best != NULL) {
        t20a_target(e, best);
        return 1;
    }
    return 0;
}

/* a player's record: stepped in a local, so its address stays in a register of its own */
static inline T20AE *t20a_player(int i) {
    T20AE *p = (T20AE *)&D_004F5940;
    p += i;
    return p;
}

/* Picks the nearer of the two players as an enemy's target when he is on the other side, nearer
   than the target it has and within its reach (1 = taken) */
//@ func_0020F690 0x20f690
static int func_0020F690(T20AE *e) {
    u8 side = e->f10->f79;
    QVec *pp = &e->f14->f40;
    QVec *pos = *(QVec **)&pp;
    T20AE *t = e->f08;
    T20ABool has = t != NULL;
    f32 bd = 1.5625e10f;
    f32 d = bd;
    T20AE *best;
    T20AE *q;
    f32 d2;
    f32 r;
    f32 lim;
    if (has && ((t->fB8 & 0x200) || (e->fB8 & 0x2000))) {
        d = vu0Distance2XZ(pos, &t->f14->f90);
    }
    best = t20a_player(0);
    if (side != best->f10->f79) {
        bd = vu0Distance2XZ(pos, &best->f14->f90);
    }
    if (D_004E2F70[0] & 2) {
        q = &D_004F5940[1];
        if (side != q->f10->f79) {
            d2 = vu0Distance2XZ(pos, &q->f14->f90);
            if (d2 < bd) {
                bd = d2;
                best = q;
            }
        }
    }
    if (!(bd < d)) {
        return 0;
    }
    if (best->fB8 & 2) {
        return 0;
    }
    r = 10 - e->f7F;
    lim = 300.0f + 0.75f * (r * (r * r));
    if (!(bd <= lim * lim)) {
        return 0;
    }
    t20a_target(e, best);
    return 1;
}

//@ func_0020F8C0 0x20f8c0
static int func_0020F8C0(T20AE *e) {
    T20AE *t = e->f08;
    T20AU *u;
    T20ABool has = t != NULL;
    if (!has) {
        return 0;
    }
    if (!(t->fB8 & 1)) {
        return 0;
    }
    if (t->fB8 & 2) {
        return 0;
    }
    u = e->f10->f18;
    has = u != NULL;
    if (!has) {
        return 0;
    }
    if (!t20a_unit_ok(u)) {
        return 0;
    }
    if (u->f7A == 3) {
        return 0;
    }
    return !(func_00190910(&t->f14->f40, 2) != 0);
}

//@ func_0020F9B0 0x20f9b0
int func_0020F9B0(T20AE *e) {
    f32 lim;
    T20ABool has;
    
    if (D_004E2F70[0] & 8) {
        lim = 22500.0f;
    } else if (e->fB8 & 0x60) {
        if (e->fBC & 0x2000000) {
            lim = func_001F9410(e, 0);
        } else {
            lim = 90000.0f;
        }
    } else if (e->fB8 & 0x400) {
        if (e->fBC & 0x1000000) {
            lim = 800.0f;
        } else {
            lim = 400.0f;
        }
        lim *= lim;
    } else {
        has = e->f0C != NULL;
        if (has) {
            lim = 600.0f;
            lim *= lim;
        } else if (e->fB8 & 0x8000) {
            lim = 10000.0f;
        } else {
            lim = 90000.0f;
        }
    }
    {
        QVec *b = &e->f20;
        QVec *a = &e->f14->f40;
        return vu0Distance2XZ(a, b) < lim;
    }
}

//@ func_0020FB30 0x20fb30
void func_0020FB30(T20AE *e, QVec *p) {
    func_00191510(&e->f18, p);
    vu0CopyVector(&e->f20, p);
}

//@ func_0020FB70 0x20fb70
void func_0020FB70(T20AE *e, T20AXZ *p) {
    func_001914B0(&e->f20, p);
    e->f18 = *p;
}

/* the five neighbour offsets of func_0020FBB0, (x, z) int pairs read through a cast; the .data
   template D_00369160 is copied whole as ten floats (element by element, lwc1 / swc1), as
   tu_001F6F20.c's func_001F89F0 */
typedef struct { f32 a, b, c, d, e, f, g, h, i, j; } T20AOff10;
typedef struct { int x; int z; } T20AOff;

//@ func_0020FBB0 0x20fbb0
void func_0020FBB0(T20AE *e, QVec *pos) {
    QVec v;                 /* declared before o: o gets the lower slot (0x50, v 0x80) */
    T20AOff10 o;
    T20AXZ xz;
    UnitCell a;             /* declared a, b, d, c: c gets the lowest slot (0xA0 .. 0xAC) */
    UnitCell b;
    UnitCell d;
    UnitCell c;
    u32 i;
    u32 j;
    u32 k;

    o = *(T20AOff10 *)D_00369160;
    func_00191510(&xz, pos);
    a.x = (int)xz.x / 5000; /* the casts written out each time (int x / z locals: other temps) */
    a.z = (int)xz.z / 5000;
    d.x = (int)xz.x / 1000;
    d.z = (int)xz.z / 1000;
    k = t20a_rand() % 5;
    for (i = 0; i < 5; i++) {
        {
            T20AOff *p = &((T20AOff *)&o)[k];
            b.x = a.x + p->x;
            b.z = a.z + p->z;
        }
        k++;
        if (k >= 5) {
            k = 0;
        }
        if (!func_00190890((u8 *)&b, 8) && func_0018FA80((s8 *)&a, (s8 *)&b, 0) < 3) {
            for (j = 0; j < 5; j++) {
                int n;
                func_001F9970((u8 *)&b, &c);
                n = func_0018C8C0((u8 *)&d, (u8 *)&c);
                if (n >= 3 && n <= 6) { /* n <= 6: slti at (n < 7: slti v0) */
                    break;
                }
            }
            if (j < 5) {
                break;
            }
        }
    }
    if (i >= 5) {
        func_001F9970((u8 *)&a, &c);
    }
    xz.x = (int)c.x * 1000.0f + 500.0f;     /* (int): cvt.s.w (a bare u8 converts as unsigned) */
    xz.z = (int)c.z * 1000.0f + 500.0f;
    func_001914B0(&v, &xz);
    func_001659F0(e->f14, &v);
}

//@ func_0020FE90 0x20fe90
void func_0020FE90(T20AE *e, QVec *p, int k, f32 dir) {
    u32 lv = e->f7F;
    int m;
    f32 r0;
    f32 r1;
    T20AXZ xz;
    QVec q;
    T20AXZ *t;

    if (!lv) {
        return;
    }
    if (D_004E2F70[0] & 4) {
        m = 2;
    } else if (e->fB8 & 0x2000) {
        u32 f = e->f68->f28;
        if (f & 4) {
            m = 3;
        } else if (f & 0x20) {
            m = 5;
        } else if (f & 0x80) {
            m = 6;
        } else {
            m = 4;
        }
    } else if (e->fB8 & 0x1000) {
        m = 1;
    } else {
        m = 0;
    }
    vu0Micro20(dir, &r0, &r1);
    if (k) {
        QVec v;
        v.x = r0;
        v.y = 0.0f;
        v.z = r1;
        v.w = 0.0f;
        if (vu0InnerProduct(&e->f14->f70, &v) < 0.0f) {
            if (m == 3 || m == 5) {
                if (lv > 1) {
                    if (!(lv & 1)) {
                        lv++;
                    } else {
                        lv--;
                    }
                }
            } else if (m == 6) {
                if (lv < 5) {
                    if (!(lv & 1)) {
                        lv--;
                    } else {
                        lv++;
                    }
                } else if (lv > 5) {
                    if (!(lv & 1)) {
                        lv++;
                    } else {
                        lv--;
                    }
                }
            } else {
                if (!(lv & 1)) {
                    lv--;
                } else if (lv < 9) {
                    lv++;
                }
            }
            e->f7F = lv;
        }
    }
    t = func_001F97C0(m, lv - 1);
        q.x = p->x + r0 * t->z + r1 * t->x;
        q.y = p->y;
        q.z = p->z + r1 * t->z - r0 * t->x;
        q.w = 1.0f;
    func_00191510(&xz, &q);
    if (func_0018C740(&xz) && func_001FC110(p, &q)) {
        p->x = q.x;
        p->z = q.z;
    }
}

/* a vector of a record by its offset: the parameter is changed, so the address is not folded into the load */
static inline QVec *t20a_vec(void *c, int o) {
    c = (u8 *)c + o;
    return c;
}

/* A follower takes its leader's place and heading: the leader's position goes to func_0020FE90 /
   func_0020FB30 */
//@ func_00210120 0x210120
static int func_00210120(T20AE *e) {
    if (!(e->fB8 & 0xC5EC)) {
        T20AU *u = e->f10;
        if (!(u->flags & 0x4000000)) {
            if (u->f7A == 0 || u->f7A == 1 || (u->f7A == 2 && e->f7C == 3)) {
                QVec pos;
                T20AE *t = T20A_E(u->f14);
                Chara *c = t->f14;
                QVec *rot;
                vu0CopyVector(&pos, &t->f14->f90);
                rot = t20a_vec(c, 0x50); /* f50 */
                func_0020FE90(e, &pos, !(func_0020F9B0(t) != 0), rot->y);
                func_0020FB30(e, &pos);
                e->fBC |= 4;
                return 1;
            }
        }
    }
    return 0;
}

/* (batch 247: the row tu_00210220's first function, written in staging by batch 248)
   the walk step of a battle entry on its route (the walker at e->nav): the three entry
   pointers are locals set where the original first computes them (s1 / s0 / s3; declared t,
   d, n for the register numbers); the goal copy takes its source through a block pointer
   (src address first) and the walk point is stored through e, not t */
//@ func_00210220 0x210220
void func_00210220(T20AE *e) {
    T20AXZ p;
    QVec g;
    int ok;
    T20AXZ *t;
    T20AXZ *d;
    T20ANav *n;
    t20a_stop(e->f14);
    n = &e->nav;
    func_00191510(&p, &e->f14->f90);
    d = &e->f18;
    if (e->fBC & 4) {
        if (!(e->fBC & 2)) {
            if (!func_00239890(n, &p, d)) {
                e->fBC &= 0xFFF8003F;
                e->f7D = 0;
                return;
            }
            e->fBC |= 2;
            e->fBC &= ~8;
        } else if (!func_00239DD0(n, d)) {
            e->fBC &= ~2;
            return;
        }
        e->fBC &= ~4;
    }
    { QVec *s = &e->f20; vu0CopyVector(&g, s); }
    t = &e->f30;
    if (func_0020F9B0(e)) {
        e->fBC &= ~2;
        ok = 0;
    } else if (*(u64 *)d == *(u64 *)t) {
        e->fBC &= ~8;
        ok = 1;
    } else {
        func_0020FB70(e, t);
        ok = 1;
        if (!(e->fBC & 8) || func_0020F9B0(e)) {
            if (func_00239920(n, &p)) {
                e->fBC |= 8;
                if (p.x != 0.0f && p.z != 0.0f) {
                    func_0020FB70(e, &p);
                    e->f30 = p;
                }
            } else {
                e->fBC |= 4;
                e->fBC &= ~2;
            }
            if (func_0020F9B0(e)) {
                ok = 0;
            }
        }
    }
    if (ok) {
        e->fBC &= 0xFFF8003F;
        e->f7D = 1;
        func_0020D890(e);
        if (!(e->fB8 & 0x8400) && e->f10->f7A == 3) {
            func_0020D9B0(e, 0x1000000);
            if (!(e->fBC & 0x800000)) {
                u32 r;
                e->fBC |= 0x800000;
                r = (t20a_rand() & 3) + 6;
                e->f90 = t20a_max(t20a_min(0.1f * ((f32)(int)r * e->f90), 24.0f), 1.0f);
                e->f8C = 1;
                e->f7B = 0x13;
                if (t20a_rand() % 100 < 10) {
                    func_002EADC0(e->f14->f14E, 0x17);
                }
            }
        }
    } else {
        e->fBC &= 0xFFF8003F;
        e->f7D = 0;
    }
    func_0020FB30(e, &g);
}
