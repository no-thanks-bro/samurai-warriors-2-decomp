/* tu_001D34B0: written from scratch as a staging file (batch 264). The file map's row
   tu_001D34B0 (0x1D34B0-0x1D5280, 8 functions), between src/effect.c and the row tu_001D5280.
   Boundary: docs/notes/batch264.md, "Unit boundary: tu_001D34B0".

   Battle helpers of the characters (Chara, 0x630), like tu_001D5740.c: each takes a character
   and works on its battle entry D_004E5BE0.e[o->f178] (types.h Obj4F5940, 0xC0; here the view
   T1D3E). func_001D34B0: a hit's damage through func_0020E140 (with the defender's guard
   gauge drain of a kind-4 attacker); func_001D36F0: the entry is knocked down;
   func_001D5000 / 5150 / 5210: the entry's states 3 / 4 / 5 (stunned, down, ...);
   func_001D51D0 / 51F0: stop / start the character's effect 2 / 7 (tu_00258A10.c).
   func_001D37B0 (0x1850 bytes): the damage of a hit, life, knock-down, effects (parked).

   The callers: tu_00151020.c (func_00153420, func_00153B50, func_00156190, func_00156AF0),
   tu_00167600.c (func_00169C30), tu_001F2180.c, tu_00277F50.c. No data of its own. */

#include "common.h"
#include "types.h"          /* Chara, Unit88, QVec, D_004E5BE0, D_004E2F70 */
#include "macros.h"         /* SPR, MIN, MAX */
#include "effect.h"         /* func_001CE920 */
#include "tu_00258A10.h"    /* func_0025C020 / 0x25C3B0 */
#include "sc_ubase.h"       /* D_004C7850 */
#include "vu0.h"            /* vu0ScaleVector */

/* ---- types ---- */

/* the gauges of a battle entry (+0x80; tu_00151020.c's E80, ItemModel.c's ImE80) */
typedef struct {
    s16 f0;             /* 0x80 cap of f2 */
    s16 f2;             /* 0x82 value, 0..f0 */
    s16 f4;             /* 0x84 highest f2 reached */
} T1D3Life;

/* the motion record of a hit (tu_00167600.c's T167Mot) */
typedef struct {
    u8 pad00[0x28];
    u32 f28;            /* 0x28 flags (0x100000: never kills) */
    u32 f2C;            /* 0x2C flags (0x20000000: ...) */
} T1D3Mot;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_001D5740.c's T57E) */
typedef struct T1D3E {
    u8 pad00[8];
    struct T1D3E *f08;  /* 0x08 the entry it goes for */
    struct T1D3E *f0C;  /* 0x0C the entry that is hit with it */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x68 - 0x18];
    UBaseRec *f68;      /* 0x68 its record of the base table */
    u8 pad6C[0x78 - 0x6C];
    s16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 pad7C;
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T1D3Life f80;       /* 0x80 */
    u8 pad86[0xB1 - 0x86];
    u8 fB1;             /* 0xB1 n: once, a killing hit leaves (n * n + 1) / 10 of the life */
    u8 padB2[0xB8 - 0xB2];
    u32 fB8;            /* 0xB8 flags (2: down) */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T1D3E; /* 0xC0 */

#define T1D3_E(k) ((T1D3E *)&D_004E5BE0.e[k])

/* ---- functions of other units ---- */

int func_0020E140(T1D3E *t, T1D3E *e, T1D3Mot *m, int a, int b, int c, int d, int *out);
                                                    /* tu_0020A1F0 (asm) */
int func_0020DE60(T1D3E *e);                        /* tu_0020A1F0.c (T20AE *) */
int func_001F92D0(void);                            /* tu_001F6F20.c */

/* ---- helpers ---- */

/* clear the state field (fBC bits 6..18) and set the state byte (tu_001D5740.c's form) */
static inline void t1d3_state(T1D3E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* the LCG of the scratchpad seed 0x15C */
static inline u32 t1d3_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* ---- functions ---- */

/* the hit of attacker p (or none) on o with the motion m: the damage of func_0020E140; the
   motion's flag 0x20000000 as the entry's 0x80000; in a cut-scene state only the effect 5;
   a kind-4 attacker drains o's gauge by twice its level (to 1 at least) */
/* func_001D34B0: NON-MATCHING (95.1%), best attempt in nonmatching/tu_001D34B0/func_001D34B0.c */
INCLUDE_ASM("asm/nonmatchings/tu_001D34B0", func_001D34B0);

/* o is knocked down: its entry's flag 2; a unit not yet counted (f79 set, no 0x1000) gets
   o's f185 from func_0020DE60 */
//@ func_001D36F0 0x1d36f0
void func_001D36F0(Chara *c) {
    T1D3E *e = T1D3_E(c->f178);
    Unit88 *u;
    e->fB8 |= 2;
    u = e->f10;
    if (u) {
        if (e->fB8 & 0x80) {
            u->flags |= 4;
        }
        if (!(D_004E2F70[0] & 0x4000000) && u->f79 && !(u->f84 & 0x1000)) {
            c->f185 = func_0020DE60(e);
        }
    }
}

/* p's hit on o: the damage, the life of o's entry and its officer's, the knock-down, the musou of both,
   the effects and counters */
/* func_001D37B0: NON-MATCHING (96.6%), best attempt in nonmatching/tu_001D34B0/func_001D37B0.c */
INCLUDE_ASM("asm/nonmatchings/tu_001D34B0", func_001D37B0);

/* state 3 for 50 - f7B frames plus a random half of that; a downed entry's character gets
   the flags 4 / ~8 of 0x19C and the timers 0x12C / 0x12E = 0x20 */
//@ func_001D5000 0x1d5000
void func_001D5000(Chara *o) {
    T1D3E *e;
    int n;
    int h;
    if (!o->b19C_7) {
        e = T1D3_E(o->f178);
        t1d3_state(e, 3);
        n = 50 - e->f7B;
        h = n / 2;
        e->f78 = n + (h ? t1d3_rand() % h : 0);
        if (e->fB8 & 2) {
            o->b19C_2 = 1;
            o->b19C_3 = 0;
            *(s16 *)&o->pad12C[0] = 0x20;
            *(s16 *)&o->pad12C[2] = 0x20;
            if (o->f14E < 2) {
                D_004E2F70[0] |= 0x20000000;
            }
        }
    }
}

/* state 4; a character with f11C starts its effect 2 */
//@ func_001D5150 0x1d5150
void func_001D5150(Chara *o) {
    if (!o->b19C_7) {
        t1d3_state(T1D3_E(o->f178), 4);
        if (o->f11C) {
            func_0025C020(2, o);
        }
    }
}

//@ func_001D51D0 0x1d51d0
void func_001D51D0(Chara *o) {
    func_0025C3B0(2, o);
}

//@ func_001D51F0 0x1d51f0
void func_001D51F0(Chara *o) {
    func_0025C020(7, o);
}

/* state 5 for three times func_001F92D0's frames (p: the other character, unused) */
//@ func_001D5210 0x1d5210
void func_001D5210(Chara *o, Chara *p) {
    T1D3E *e = T1D3_E(o->f178);
    t1d3_state(e, 5);
    e->f78 = func_001F92D0() * 3;
}
