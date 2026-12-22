/* tu_001D5740 -- 0x1D5740-0x1D8470 (20 functions, 0x2D30 bytes). Written in staging by batch
   116, promoted by batch 117; func_001D5B60 (the step sounds / dust, jump table at 0x378600)
   by batch 119. All C since batch 313; func_001D5B10 matched in batch 155.
   Battle helpers of the characters (Chara, 0x630): most functions take a character and work on
   its battle entry, the record D_004E5BE0.e[o->f178] (types.h Obj4F5940, 0xC0; here the view
   T57E), whose e[0] / e[1] belong to the two players. The callers are the character code
   (tu_00151020.c, tu_00167600, MotionManager.c): grab / release of a partner (0x1D5740 /
   0x1D59D0), the hit and death effects (0x1D7060 / 0x1D71F0 / 0x1D72F0), guard chances
   (0x1D76B0 / 0x1D7820 / 0x1D7A10), the players' flag objects D_004FC4AC[2] (0x1D7BE0), the
   unit list slots D_004FC4E0[2] (0x1D80B0); 0x1D83F0 is the battle's tear-down (StateBattle.c,
   StatePreBattle.c, tu_0023C8C0).
   Functions tagged "//@ name 0xADDR"; promote.py placeholders for the asm ones. */

#include "common.h"
#include "types.h"          /* Chara D_00484350, Unit88 / Big4E5BE0 D_004E5BE0, GameState D_004DEAB0, D_004E2F70, Rec240 D_004C4130 */
#include "macros.h"         /* SPR, MIN, MAX */
#include "vu0.h"            /* vu0InnerProduct, vu0Distance2, vu0CopyVector, wrap_h */
#include "linkdata.h"       /* func_00102930 / 0x102960 */
#include "effect.h"         /* func_001CE480 / 0x1CE5A0 / 0x1CE720 / 0x1CEF70 */
#include "MotionManager.h"  /* Eff, func_001776A0, func_00177C30 */
#include "MiniMap.h"        /* func_0021CBC0 */
#include "sc_ctrl.h"        /* func_00184EA0 / 0x184F10 */
#include "SceneTitle.h"     /* func_002A8ED0 */
#include "Stage.h"          /* func_001942F0 */
#include "Field.h"          /* func_0018CB40 */
#include "StgAmbient.h"     /* func_0021F920 */
#include "DistantView.h"    /* func_0023BA50 */
#include "ev_config.h"      /* func_00217750 */
#include "tu_00234E40.h"    /* func_00235B70, func_00236950 */
#include "tu_001D5740.h"    /* the unit's own functions other units call */
#include "tu_00258A10.h"    /* func_0025C020 / 0x25C3B0 */
#include "tu_001F2180.h"    /* func_001F4880 */
#include "tu_002E9440.h"    /* func_002EB0E0 (batch 155) */

/* ---- types ---- */

/* the unit's enum, a boolean (tu_001DB650.c's TdbBool): a test stored in it is materialised
   before the branch (`sltu; beqz`), a 0 / 1 select assigned to it keeps its two arms */
typedef enum { T57_FALSE, T57_TRUE } T57Bool;

/* the life block of a battle entry (+0x80; tu_00151020.c's E80 view) */
typedef struct {
    s16 f0;             /* 0x80 maximum */
    s16 f2;             /* 0x82 */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 */
    s16 f8;             /* 0x88 */
    s16 fA;             /* 0x8A */
    s16 fC;             /* 0x8C */
    u8 padE[0x14 - 0xE];
    f32 f14;            /* 0x94 */
} T57Life;

/* the motion set a battle entry points to (tu_00151020.c MotSet; f1C = character id) */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C */
} T57Mot;

/* func_00191510's x / z pair (copied with ld / sd) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T57XZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0) */
typedef struct T57E {
    struct T57E *f00;   /* 0x00 */
    struct T57E *f04;   /* 0x04 next */
    struct T57E *f08;   /* 0x08 the entry it targets */
    struct T57E *f0C;   /* 0x0C grab partner */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x30 - 0x18];
    T57XZ f30;          /* 0x30 */
    u8 pad38[0x68 - 0x38];
    T57Mot *f68;        /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    s16 f78;            /* 0x78 timer */
    u8 pad7A[3];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T57Life f80;        /* 0x80 */
    u8 pad98[0xA6 - 0x98];
    u8 fA6;             /* 0xA6 */
    u8 padA7[0xB8 - 0xA7];
    u32 fB8;            /* 0xB8 flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, bit 24 = flag object) */
} T57E;

#define T57_E(k) ((T57E *)&D_004E5BE0.e[k])

/* a unit slot as func_001D80B0 writes it (types.h Unit88; f38 / f3C as two words) */
typedef struct {
    u8 pad00[0x18];
    Unit88 *f18;        /* 0x18 the unit it fights */
    void *f1C;          /* 0x1C target unit */
    u8 pad20[0x38 - 0x20];
    int f38;            /* 0x38 */
    int f3C;            /* 0x3C */
    u8 pad40[0x7A - 0x40];
    u8 f7A;             /* 0x7A state */
    u8 pad7B[0x84 - 0x7B];
    u32 f84;            /* 0x84 */
} T57Unit;

/* the template func_001BFC90 makes a battle entry from (a Unit88 image, 0x88) */
typedef struct {
    u8 pad00[8];
    void *f08;          /* 0x08 */
    u8 pad0C[0x20 - 0x0C];
    f32 f20;            /* 0x20 direction */
    u8 pad24[4];
    T57XZ f28;          /* 0x28 */
    T57XZ f30;          /* 0x30 */
    u8 pad38[0x79 - 0x38];
    u8 f79;             /* 0x79 */
    u8 pad7A[0x80 - 0x7A];
    u32 f80;            /* 0x80 flags */
    u32 f84;            /* 0x84 */
} T57Tmpl;

/* Chara + 0xD0 (types.h pad0D0; tu_00151020.c's Gnd view) */
typedef struct {
    u8 pad00[4];
    u8 f04;             /* 0xD4 kind (0..16) */
    u8 pad05[0x10 - 5];
    f32 f10;            /* 0xE0 ground height */
    f32 f14;            /* 0xE4 */
    u8 pad18[0x40 - 0x18];
} T57Gnd;
#define T57_GND(o) ((T57Gnd *)(o)->pad0D0)

/* a camera (types.h Rec240) with its flag byte at 0x230 (MotionManager.h Flags4C4360) */
typedef struct {
    u8 pad000[0x230];
    s8 b0 : 1;
    s8 b1 : 1;
    s8 rest : 6;
    u8 pad231[0x240 - 0x231];
} T57Cam;

/* an effect object of D_0057E0A0 (0x34: flags) */
typedef struct {
    u8 pad00[0x34];
    u32 f34;
} T57Fx;

#define SPR_VEC ((void *)0x700000C0)

/* the game state through a cast view (the offsets stay in the loads) */
#define T57_GS ((GameState *)&D_004DEAB0)

/* ---- data (all extern) ---- */

extern u16 D_00368D90[][2];     /* .data: two sound ids per kind (func_001D5B10) */
extern u8 D_00368DE0[][3];      /* .data: a frame per character id and step kind, 0xFF = none
                                   (func_001D5B60) */
/* .bss 0x4FC4AC (D_004E5BE0 + 0x168CC, after types.h Big4E5BE0's n): the players' flag
   objects. A struct-typed global: a store through a pointer makes the next read of a slot load
   again, as the original does (an incomplete array would not; func_001D5740). */
typedef struct {
    T57E *flag[2];      /* 0x4FC4AC / 0x4FC4B0 (ScenePreBattle.c: PbFlag *D_004FC4AC[]) */
    u8 pad08[0x2C - 0x08];  /* up to D_004FC4D8 */
} T57Flags;
extern T57Flags D_004FC4AC;
extern int D_004FC4D8[];        /* .bss: a timer per player */
extern int D_004FC4E0[];        /* .bss: a unit index per player, 0x184 = none */
extern int D_004E2FB4[];        /* game state word (StgAmbient.c) */
extern u32 D_005BD9C0[];        /* .bss, per side (tu_00151020.c) */
extern int D_0039C564;          /* .sbss (tu_00151020.c) */
/* void *D_0039C4F0: types.h */

/* ---- functions of other units ---- */

int func_00190910(QVec *pos, int k);
int func_00277F50(Chara *o);
void func_0016BD30(Chara *o, int pad, int a, int b, int c);
void func_00220DC0(int a, int b);       /* StgAmbient.c */
void func_00220F70(int a);              /* StgAmbient.c */
void func_002704E0(int side);
void func_00270570(int side);
void func_001F96F0(T57E *e);
u32 func_0020DEB0(T57E *e, int k);
void func_001B3410(Eff *e, void *a, QVec *b, QVec *c, Chara *o);
void func_00352BB0(int side, int k);
void func_0020D840(T57E *e, int k);
int func_001C0060(int side, T57E *e);
T57E *func_001BFC90(T57Tmpl *t, int k);
void func_0020FBB0(T57E *e, QVec *pos);
void func_001D5310(Chara *o);           /* tu_001D5280 */

/* ---- this unit ---- */

void func_001D5B10(Chara *o, int k);    /* (called before its definition) */

/* ---- helpers ---- */

/* the motion time t passes the frame x in this step (t <= x < t + dt); func_001D5B60 */
static inline int t57_cross(f32 t, f32 dt, f32 x) {
    if (x >= t && t + dt > x) {
        return 1;
    }
    return 0;
}

/* the scratchpad LCG (0x7000015C), as MotionManager.c / tu_00151020.c rand_sp */
inline u32 t57_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* release a player's flag object */
static inline void t57_drop(T57E **slot) {
    T57Bool has = *slot != NULL;
    if (has) {
        (*slot)->fB8 &= ~0x60000;
        (*slot)->fBC &= ~0x1000000;
        *slot = NULL;
    }
}

/* the entry e targets */
static inline void t57_target(T57E *e, T57E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* the pad rumble of a player character */
static inline void t57_rumble(Chara *o) {
    u8 k = T57_GS->pl[o->f14E].f42;
    func_0016BD30(o, k, 1, 0xFF, 0x28);
    func_0016BD30(o, k, 0, 1, 0x3C);
}

/* Pairs the battle entries of two characters, clamps the partner's life and hands it the
   player's flag object */
//@ func_001D5740 0x1d5740
void func_001D5740(Chara *o, Chara *p) {
    T57E *a = T57_E(o->f178);
    T57E *b;
    T57Life *l;
    s16 v;
    u32 f;
    a->f0C = T57_E(p->f178);
    b = a->f0C;         /* read back: b's stores may then alias the flag slots */
    b->f0C = a;
    v = b->f80.f0;
    l = &b->f80;
    l->f2 = MAX(v, 0);
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
    l->f4 = MAX(MIN(l->f0, v), 0);
    b->fBC &= 0xFFF8003F;
    b->f7D = 0;
    f = a->fB8;
    if (f & 0xC) {
        if (f & 4) {
            if (D_004FC4AC.flag[1] == b) {
                t57_drop(&D_004FC4AC.flag[1]);
            }
            t57_drop(&D_004FC4AC.flag[0]);
            b->fB8 |= 0x20000;
            D_004FC4AC.flag[0] = b;
        } else {
            if (D_004FC4AC.flag[0] == b) {
                t57_drop(&D_004FC4AC.flag[0]);
            }
            t57_drop(&D_004FC4AC.flag[1]);
            b->fB8 |= 0x40000;
            D_004FC4AC.flag[1] = b;
        }
        b->fA6 = a->fA6;
    }
}

//@ func_001D59D0 0x1D59D0
void func_001D59D0(Chara *o, Chara *p, int f) {
    T57E *a;
    T57E *b;
    if (o->b19C_7) {
        return;
    }
    a = T57_E(o->f178);
    b = T57_E(p->f178);
    if (a->fB8 & 0xC) {
        b->fA6 = 0;
    }
    a->f0C = NULL;
    b->f0C = NULL;
    b->fBC &= 0xFFF8003F;
    b->f7D = 1;
    b->f78 = 300;
    if (b->f08) {
        b->fBC &= ~2;
    }
    b->f08 = NULL;
    b->f80.f2 = b->f80.f4 = b->f80.f0;
    a->fBC &= 0xFFF8003F;
    a->f7D = 0;
    a->fBC &= 0xFFF8003F;
    a->f78 = 300;
    if (f) {
        a->f10->flags &= ~0x80000;
    }
    o->f13C = 0;
    vu0CopyVector(&o->f1D0, SPR_VEC);
    p->f13C = 0;
    vu0CopyVector(&p->f1D0, SPR_VEC);
}

/* plays the sound D_00368D90[kind][k] of the character's ground kind (Chara+0xD4, kinds
   < 0x11). Parked at 77.8% in batch 116 (the table address order); it matches as it was
   written once func_002EB0E0 takes `u32 obj` (tu_002E9440.h, batch 155) - with `u8 side`
   the caller's andi changed the scheduling. */
//@ func_001D5B10 0x1d5b10
void func_001D5B10(Chara *o, int k) {
    if (T57_GND(o)->f04 < 0x11) {
        func_002EB0E0(o->f14E, D_00368D90[T57_GND(o)->f04][k]);
    }
}

/* the step sounds and dust of a character's motion: on the frames of the current action
   (mv->f30->f00) that the motion time passes in this step, a foot sound (func_002EB0E0, ids
   0x11C.. + 4 on the ground kinds 5 / 11) and a dust effect of the ground (id) at the foot
   part n; kind 0x3C only - the others use the frame table D_00368DE0 */
#define T57_FRAME(x) t57_cross(mv->f3C, dt, x)
//@ func_001D5B60 0x1D5B60
void func_001D5B60(Chara *o, int f, f32 dt) {
    Mov *mv = &o->m;
    int kind = ((T57Mot *)o->f110)->f1C;
    int id;             /* declared before fx: id s2, fx s1 */
    int fx;
    int k;
    T57Bool soft;
    u8 n;
    int c;
    f32 fc;             /* the frame byte converted into its own variable (t then gets f0) */
    void *m;

    if (o->b19C_7) {
        return;
    }
    fx = func_0016B230(o) ? 0x200 : 0;
    if (o->b19D_3) {
        id = 0x17E;
    } else {
        id = 0x17E;
        if ((u32)(D_004E2FB4[0] - 2) < 2) {
            if (!func_00190910(&o->f40, 0x100)) {
                id = 0xDA;
            }
        }
        if (id == 0x17E) {
            switch (T57_GND(o)->f04) {
            case 0:
            case 10:
            case 14:
                id = 0xD8;
                break;
            case 1:
                id = 0xD9;
                break;
            case 4:
                id = 0xDB;
                break;
            case 2:
                id = 0xDC;
                break;
            case 9:
            case 13:
                id = 0xDD;
                break;
            case 5:
                id = 0xE0;
                break;
            case 11:
                id = 0xE0;
                break;
            }
        }
    }
    if (id >= 0xD8 && id < 0xDE) {
        fx |= 0x1000000;
    }
    if (o->f118 == 0x3C) {
        if (o->b19C_7) {
            return;
        }
        /* each compare materialised (xori; sltiu), the second one only when the first is 0 */
        soft = T57_GND(o)->f04 == 5;
        if (!soft) {
            soft = T57_GND(o)->f04 == 11;
        }
        k = soft ? 4 : 0;
        n = 0x16;
        switch (mv->f30->f00) {
        case 3:
            if (T57_FRAME(15.0f)) {
                func_002EB0E0(o->f14E, k + 0x11C);
            } else if (T57_FRAME(25.0f)) {
                func_002EB0E0(o->f14E, k + 0x11D);
            } else if (T57_FRAME(33.0f)) {
                func_002EB0E0(o->f14E, k + 0x11E);
            } else if (T57_FRAME(45.0f)) {
                func_002EB0E0(o->f14E, k + 0x11F);
            }
            if (T57_FRAME(10.0f) || T57_FRAME(28.0f)) {
                n = 8;
            } else if (T57_FRAME(21.0f)) {
                n = 0xA;
            } else if (T57_FRAME(11.0f)) {
                n = 0xB;
            } else if (T57_FRAME(19.0f) || T57_FRAME(41.0f)) {
                n = 9;
            }
            break;
        case 4:
            if (T57_FRAME(15.0f) || T57_FRAME(45.0f)) {
                func_002EB0E0(o->f14E, k + 0x11C);
            } else if (T57_FRAME(23.0f) || T57_FRAME(50.0f)) {
                func_002EB0E0(o->f14E, k + 0x11D);
            } else if (T57_FRAME(25.0f)) {
                func_002EB0E0(o->f14E, k + 0x11E);
            } else if (T57_FRAME(40.0f)) {
                func_002EB0E0(o->f14E, k + 0x11F);
            }
            if (T57_FRAME(10.0f) || T57_FRAME(43.0f)) {
                n = 8;
            } else if (T57_FRAME(17.0f) || T57_FRAME(39.0f)) {
                n = 0xA;
            } else if (T57_FRAME(20.0f) || T57_FRAME(40.0f)) {
                n = 0xB;
            } else if (T57_FRAME(32.0f) || T57_FRAME(56.0f)) {
                n = 9;
            }
            break;
        case 5:
            if (T57_FRAME(10.0f) || T57_FRAME(36.0f)) {
                func_002EB0E0(o->f14E, k + 0x11C);
            } else if (T57_FRAME(19.0f) || T57_FRAME(49.0f)) {
                func_002EB0E0(o->f14E, k + 0x11D);
            } else if (T57_FRAME(24.0f) || T57_FRAME(56.0f)) {
                func_002EB0E0(o->f14E, k + 0x11E);
            } else if (T57_FRAME(31.0f)) {
                func_002EB0E0(o->f14E, k + 0x11F);
            }
            if (T57_FRAME(14.0f) || T57_FRAME(32.0f)) {
                n = 8;
            } else if (T57_FRAME(5.0f) || T57_FRAME(27.0f)) {
                n = 0xA;
            } else if (T57_FRAME(7.0f) || T57_FRAME(28.0f)) {
                n = 0xB;
            } else if (T57_FRAME(19.0f) || T57_FRAME(45.0f)) {
                n = 9;
            }
            break;
        case 6:
            if (T57_FRAME(8.0f) || T57_FRAME(34.0f)) {
                func_002EB0E0(o->f14E, k + 0x11C);
            } else if (T57_FRAME(14.0f) || T57_FRAME(37.0f)) {
                func_002EB0E0(o->f14E, k + 0x11D);
            } else if (T57_FRAME(21.0f) || T57_FRAME(49.0f)) {
                func_002EB0E0(o->f14E, k + 0x11E);
            } else if (T57_FRAME(26.0f)) {
                func_002EB0E0(o->f14E, k + 0x11F);
            }
            if (T57_FRAME(10.0f) || T57_FRAME(32.0f)) {
                n = 8;
            } else if (T57_FRAME(4.0f) || T57_FRAME(27.0f)) {
                n = 0xA;
            } else if (T57_FRAME(21.0f)) {
                n = 0xB;
            } else if (T57_FRAME(16.0f) || T57_FRAME(45.0f)) {
                n = 9;
            }
            break;
        case 7:
        case 0x13:
        case 0x99:
        case 0x9A:
        case 0x1C:
            if (T57_FRAME(2.0f)) {
                func_002EB0E0(o->f14E, k + 0x11C);
            } else if (T57_FRAME(8.0f)) {
                func_002EB0E0(o->f14E, k + 0x11D);
            } else if (T57_FRAME(23.0f)) {
                func_002EB0E0(o->f14E, k + 0x11E);
            } else if (T57_FRAME(25.0f)) {
                func_002EB0E0(o->f14E, k + 0x11F);
            }
            if (T57_FRAME(10.0f)) {
                n = 8;
            } else if (T57_FRAME(4.0f)) {
                n = 0xA;
            } else if (T57_FRAME(1.0f)) {
                n = 0xB;
            } else if (T57_FRAME(26.0f)) {
                n = 9;
            }
            break;
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
            if (T57_FRAME(1.0f)) {
                func_002EB0E0(o->f14E, k + 0x11C);
            } else if (T57_FRAME(21.0f)) {
                func_002EB0E0(o->f14E, k + 0x11E);
            }
            break;
        }
        if (n < 0x16 && id != 0x17E) {
            m = func_00169350(o, n);
            SPR(int, 0xD60) = 0;
            func_001CE5A0(id, m, fx);
        }
    } else {
        c = D_00368DE0[kind][f];
        if (c != 0xFF && T57_FRAME(3.0f)) {
            func_001D5B10(o, 0);
            if (f == 0 && id != 0x17E) {
                m = func_00169350(o, 6);
                SPR(int, 0xD60) = 0;
                func_001CE5A0(id, m, fx);
            }
        } else {
            fc = c;
            if (T57_FRAME(fc)) {
                func_001D5B10(o, 1);
                if (f == 0 && id != 0x17E) {
                    m = func_00169350(o, 7);
                    SPR(int, 0xD60) = 0;
                    func_001CE5A0(id, m, fx);
                }
            }
        }
    }
}
#undef T57_FRAME

//@ func_001D7060 0x1D7060
void func_001D7060(Chara *o) {
    int id;
    int fx;
    if (!o->f11C || o->f181 || (u32)(o->f118 - 0x3D) < 3) {
        return;
    }
    if (o->b19C_7) {
        return;
    }
    id = 0x17E;
    if ((u32)(D_004E2FB4[0] - 2) < 2) {
        if (!func_00190910(&o->f40, 0x100)) {
            id = 0xDA;
        }
    }
    if (id == 0x17E) {
        switch (T57_GND(o)->f04) {
        case 0:
        case 7:
        case 8:
        case 10:
        case 14:
            id = 0xD8;
            break;
        case 1:
            id = 0xD9;
            break;
        case 4:
            id = 0xDB;
            break;
        case 2:
            id = 0xDC;
            break;
        case 6:
            id = 0xDD;
            break;
        case 5:
        case 11:
            id = 0xDE;
            break;
        }
    }
    fx = func_0016B230(o) ? 0x200 : 0;
    if (id == 0x17E) {
        return;
    }
    if ((u32)(id - 0xDE) < 2) {
        QVec v;
        vu0CopyVector(&v, &o->f40);
        v.y = T57_GND(o)->f14;
        SPR(int, 0xD60) = 0;
        func_001CE720(id, &v, NULL, fx);
    } else {
        SPR(int, 0xD60) = 0;
        func_001CE720(id, &o->f40, NULL, fx);
    }
}

/* the effect of a fall on the ground kinds 5 / 11 (0x17E = none) */
static inline int t57_dieid(Chara *o) {
    switch (T57_GND(o)->f04) {
    case 5:
    case 11:
        return 0xDF;
    }
    return 0x17E;
}

//@ func_001D71F0 0x1D71F0
void func_001D71F0(Chara *o) {
    int id;
    int fx;
    void *m;
    if (!o->f11C || o->f181 || (u32)(o->f118 - 0x3D) < 3) {
        return;
    }
    if (o->b19C_7) {
        return;
    }
    id = t57_dieid(o);
    fx = func_0016B230(o) ? 0x200 : 0;
    if (id == 0x17E) {
        return;
    }
    m = func_00169350(o, 8);
    SPR(int, 0xD60) = 0;
    func_001CE720(id, (QVec *)m + 3, NULL, fx);
}

//@ func_001D72F0 0x1D72F0
void func_001D72F0(Chara *o, int f) {
    Mov *mv;
    int fx;
    if (f) {
        mv = &o->m;
        func_0016B370(o, 0.125f);
        if (func_00277F50(o) && !(D_005BD9C0[o->f14E] & 1)) {
            func_0025C3B0(0, o);
            fx = func_0016B230(o) ? 0x200 : 0;
            if (o->f11C) {
                SPR(int, 0xD60) = 0;
                if (o->f14E < 2) {
                    func_001CE720(0x11, &o->f40, NULL, fx | 8);
                    func_00235B70(1);
                    t57_rumble(o);
                } else {
                    func_001CE720(0x11, &o->f40, NULL, fx | 8);
                }
                func_0025C020(1, o);
            }
        } else {
            u8 side = o->f14E;
            if (!(D_005BD9C0[side] & 1)) {
                if (o->f11C) {
                    func_0025C020(0, o);
                }
            } else if (side < 2) {
                int n = *(f32 *)mv->pad5C;
                if (n > 30 && n % 14 == 0) {
                    func_0016BD30(o, T57_GS->pl[side].f42, 1, 0x40, 14);
                }
            }
        }
    } else {
        if (D_005BD9C0[o->f14E] & 1) {
            func_0025C3B0(0, o);
        }
    }
}

//@ func_001D7530 0x1D7530
void func_001D7530(Chara *o) {
    if (o->f14E < 2) {
        func_00220DC0(o->f14E, o->f182);
        func_002704E0(o->f14E);
        if (o->f14E < 2) {
            t57_rumble(o);
        }
    }
}

//@ func_001D75E0 0x1D75E0
void func_001D75E0(Chara *o) {
    u32 i;
    if (o->f14E < 2) {
        func_00220F70(o->f14E);
        func_00236950();
        for (i = 0; i < 2; i++) {
            if (D_0057E0A0[o->f14E][i]) {
                ((T57Fx *)D_0057E0A0[o->f14E][i])->f34 |= 0x800;
                D_0057E0A0[o->f14E][i] = 0;
            }
        }
        D_0039C564 = 0;
        func_00270570(o->f14E);
    }
}

//@ func_001D7690 0x1D7690
void func_001D7690(Chara *o) {
    func_0025C020(5, o);
}

//@ func_001D76B0 0x1D76B0
int func_001D76B0(Chara *o, Chara *p, struct Atk *q, QVec *v) {
    T57E *e = T57_E(o->f178);
    T57Bool ok;
    u32 k;
    u8 c = e->f68->f1C;
    ok = T57_FALSE;
    if (c >= 8 && c < 12) {
        ok = T57_TRUE;
    }
    if (!ok) {
        return 0;
    }
    if (!(o->m.f30->f18 & 2)) {
        return 0;
    }
    if (!(p->f14E < 2)) {
        return 0;
    }
    if (!(q->f28 & 0x40000000)) {
        return 0;
    }
    if (q->f28 & 0x4000000) {
        return 0;
    }
    if (!(0.0f <= vu0InnerProduct(&o->f70, v))) {
        return 0;
    }
    func_001F96F0(e);
    k = func_0020DEB0(e, 1);
    {
        T57Bool r;
        if (!(t57_rand() % 100 < k)) {
            r = T57_FALSE;
        } else {
            r = T57_TRUE;
        }
        return r;
    }
}

//@ func_001D7820 0x1D7820
int func_001D7820(Chara *o, Chara *p, struct Atk *q, QVec *v) {
    T57E *e;
    T57Bool ok;
    u32 k;
    u8 c;
    Act *a;
    u32 f;
    if (o->f14E < 2) {
        return 0;
    }
    e = T57_E(o->f178);
    c = e->f68->f1C;
    ok = T57_FALSE;
    if (c >= 8 && c < 12) {
        ok = T57_TRUE;
    }
    if (!ok) {
        return 0;
    }
    a = o->m.f30;
    if (a->f18 & 0x8000000) {
        return 0;
    }
    if (!(a->f1C & 0x400)) {
        return 0;
    }
    if (!(p->f14E < 2)) {
        return 0;
    }
    f = q->f28;
    if (!(f & 0x4000000) && !(f & 0x8000000)) {
        if (0.0f < vu0InnerProduct(&o->f70, v)) {
            return 0;
        }
    }
    if (p->b19C_1) {
        k = func_0020DEB0(e, 1);
    } else if (f & 0x40000000) {
        k = func_0020DEB0(e, 1);
    } else if (q->f2C & 0x400) {
        k = func_0020DEB0(e, 1) >> 1;
    } else {
        return 0;
    }
    {
        T57Bool r;
        if (!(t57_rand() % 100 < k)) {
            r = T57_FALSE;
        } else {
            r = T57_TRUE;
        }
        return r;
    }
}

//@ func_001D7A10 0x1D7A10
void func_001D7A10(Chara *o, Chara *p) {
    T57E *e = T57_E(o->f178);
    Unit88 *u = e->f10;
    int lv;
    int side;
    int th;
    if (u == NULL) {
        return;
    }
    lv = u->f7C;
    if (e->fB8 & 0x180) {
        return;
    }
    if (lv == 0) {
        return;
    }
    side = p->f14E;
    th = ((f32)lv / 30.0f + (f32)(int)T57_GS->chara[T57_GS->pl[side].chara].f28 / 49.0f) / 3.0f;
    if (t57_rand() % 100 < th) {
        if (e->fB8 & 0x180) {
            func_001F5DC0(u);
        }
    }
}

//@ func_001D7B50 0x1D7B50
void func_001D7B50(Chara *o, Chara *p) {
    T57E *a;
    T57E *b;
    *(s16 *)&o->f176 = 1800;
    a = T57_E(o->f178);
    b = T57_E(p->f178);
    t57_target(a, b);
    func_0025C020(8, o);
}

//@ func_001D7BE0 0x1D7BE0
void func_001D7BE0(Chara *o, int side) {
    int fx = func_0016B230(o) ? 0x200 : 0;
    T57E **slot;
    T57E *e;
    T57Bool has;
    if (!(D_004E2F70[0] & 2)) {
        SPR(int, 0xD60) = 3;
        func_001CEF70(0x45, o, 0xB, fx);
    }
    SPR(int, 0xD60) = 0;
    func_001CEF70(0x46, o, 0xB, fx);
    if (D_004E2F70[0] & 0x1400000C) {
        o->b19F_6 = 1;
        return;
    }
    if (func_00190910(&o->f40, 8)) {
        o->b19F_6 = 1;
        return;
    }
    slot = &D_004FC4AC.flag[side];
    e = *slot;
    has = e != NULL;
    if (has) {
        e = *slot;
    } else {
        T57Tmpl t;
        T57XZ xz;
        func_00191510(&xz, &o->f40);
        *(u64 *)&t.f28 = *(u64 *)&xz;
        *(u64 *)&t.f30 = *(u64 *)&xz;
        t.f20 = wrap_h(o->f50.y);
        t.f79 = 0;
        t.f08 = NULL;
        t.f84 = 0;
        t.f80 = 0;
        e = func_001BFC90(&t, 0);
        if (e == NULL) {
            o->b19F_6 = 1;
            return;
        }
        e->f30 = *((t.f80 & 0x20000) ? &t.f30 : &t.f28);
        t57_drop(slot);
        e->fB8 |= side == 0 ? 0x20000 : 0x40000;
        *slot = e;
    }
    e->fBC |= 0x1000000;
    if (!has || !(vu0Distance2(&o->f40, &e->f14->f40) <= SPR(f32, 0x170))) {
        func_0020FBB0(e, &o->f40);
    }
    t57_target(e, T57_E(side));
}

//@ func_001D7F30 0x1D7F30
void func_001D7F30(Chara *o) {
    void *p = (u8 *)D_0039C4F0 + 0x4030;
    Eff *e;
    e = func_001776A0();
    func_001B3410(e, p, &o->f90, &o->f70, o);
    if (o->f14E < 2) {
        func_00352BB0(o->f14E, 4);
    }
    if (o->f14E < 2) {
        T57Life *l = &T57_E(o->f178)->f80;
        if (l->f6 > l->f8) {
            func_002EB0E0(o->f14E, 0x23B);
        }
    }
}

//@ func_001D7FF0 0x1D7FF0
void func_001D7FF0(Chara *o) {
    if (!(o->f14E < 2)) {
        T57E *e = T57_E(o->f178);
        T57Life *l = &e->f80;
        e->fBC &= 0xFFF8003F;
        e->f7D = 2;
        l->f8 = l->f6;
        func_0020D840(e, 0x20004);
        e->fBC &= 0xFFF8003F;
        e->fBC |= 0x100;
        e->f78 = l->f8;
    }
}

//@ func_001D80B0 0x1D80B0
void func_001D80B0(Chara *o) {
    T57E *e;
    T57Bool side;
    int *slot;
    T57Unit *u;
    int fx;
    if (D_004E2F70[0] & 0x14000008) {
        return;
    }
    e = T57_E(o->f178);
    if (!(e->fB8 & 0xC)) {
        return;
    }
    if (e->fB8 & 4) {
        side = T57_FALSE;
    } else {
        side = T57_TRUE;
    }
    slot = &D_004FC4E0[side];
    {
        T57Bool set = *slot != 0x184;
        if (set) {
            D_004FC4D8[side] = 1800;
        } else if (!func_001C0060(side, e)) {
            return;
        }
    }
    u = (T57Unit *)&D_004E5BE0.unit[*slot];
    u->f7A = 0;
    u->f84 |= 0x101;
    {
        T57Bool has = u->f18 != NULL;
        if (has) {
            func_001F4880((Unit88 *)u, u->f18, 0);
            u->f18 = NULL;
            u->f84 |= 0x10;
        }
    }
    u->f38 = 0;
    u->f3C = 0;
    u->f84 |= 0x10;
    u->f1C = &D_004E5BE0.unit[side];
    u->f84 |= 0x10;
    if (o->f11C) {
        fx = o->f14E < 2 ? 0x200 : 0;
        SPR(int, 0xD60) = 0;
        func_001CE5A0(0xC8, func_00169350(o, 0), fx);
    }
}

/* a grab link is set */
static inline T57Bool t57_held(Chara *o) {
    if (o->m.fA8 || o->m.fAC || o->m.fA0 || o->m.fA4) {
        return T57_TRUE;
    }
    return T57_FALSE;
}

static inline void t57_unlock(Chara *o, int v) {
    o->b19C_3 = v;
    o->b19C_2 = v;
}

//@ func_001D8280 0x1D8280
void func_001D8280(Chara *o) {
    T57Cam *c0 = (T57Cam *)&D_004C4130[0];
    T57Cam *c1 = (T57Cam *)&D_004C4130[1];
    u32 f = ((T57E *)&D_004E5BE0.e[o->f178])->fB8;
    T57Bool held;
    if (f & 0x200) {
        return;
    }
    if (!(f & 2)) {
        return;
    }
    if (o->b19F_0) {
        return;
    }
    held = t57_held(o);
    if (held) {
        return;
    }
    if (o->b19C_5) {
        return;
    }
    if (D_004E2F70[0] & 0x2800000) {
        return;
    }
    if (c0->b0 && c0->b1) {
        return;
    }
    if (c1->b0 && c1->b1) {
        return;
    }
    t57_unlock(o, 0);
    *(s16 *)&o->pad12C[0] = 0;
    *(s16 *)&o->pad12C[2] = 0;
    func_001D5310(o);
}

//@ func_001D83F0 0x1D83F0
void func_001D83F0(void) {
    func_00102960();
    func_00102930(1);
    func_0021CBC0();
    func_00184EA0();
    func_00184F10();
    func_002A8ED0();
    func_00177C30();
    func_001942F0();
    func_0018CB40();
    func_001CE480();
    func_0021F920();
    func_0023BA50();
    func_00217750();
}
