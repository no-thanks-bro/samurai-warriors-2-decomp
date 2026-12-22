/* tu_001D34B0: written from scratch as a staging file (batch 264). The file map's row
   tu_001D34B0 (0x1D34B0-0x1D5280, 8 functions), between src/effect.c and the row tu_001D5280.
   Boundary: docs/notes/batch264.md, "Unit boundary: tu_001D34B0".

   Battle helpers of the characters (Chara, 0x630), like tu_001D5740.c: each takes a character
   and works on its battle entry D_004E5BE0.e[o->f178] (types.h Obj4F5940, 0xC0; here the view
   T1D3E). func_001D34B0: a hit's damage through func_0020E140 (with the defender's guard
   gauge drain of a kind-4 attacker); func_001D36F0: the entry is knocked down;
   func_001D5000 / 5150 / 5210: the entry's states 3 / 4 / 5 (stunned, down, ...);
   func_001D51D0 / 51F0: stop / start the character's effect 2 / 7 (tu_00258A10.c).
   func_001D37B0 (0x1850 bytes): the damage of a hit, life, knock-down, effects.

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

/* the lower of a and b */
static inline s16 t1d3_lower(int a, int b) { return a < b ? a : b; }
/* n clamped to 0 .. max */
static inline s16 t1d3_clamp(s16 n, s16 max) {
    return t1d3_lower(max, n) > 0 ? t1d3_lower(max, n) : 0;
}
/* set the gauge to n, clamped, and raise the high mark */
static inline void t1d3_gauge(T1D3Life *l, s16 n) {
    l->f2 = t1d3_clamp(n, l->f0);
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
}

/* the hit of attacker p (or none) on o with the motion m: the damage of func_0020E140; the
   motion's flag 0x20000000 as the entry's 0x80000; in a cut-scene state only the effect 5;
   a kind-4 attacker drains o's gauge by twice its level (to 1 at least) */
//@ func_001D34B0 0x1d34b0
int func_001D34B0(Chara *o, Chara *p, T1D3Mot *m, QVec *pos) {
    int tmp = 0;
    T1D3E *t;
    T1D3E *e = T1D3_E(o->f178);
    T1D3Life *l = &e->f80;
    int h;
    s16 v;
    if (p) {
        t = T1D3_E(p->f178);
    } else {
        t = NULL;
    }
    h = (s16)func_0020E140(t, e, m, t == NULL ? 5 : 0, 0, 0, 0, &tmp);
    if (m->f2C & 0x20000000) {
        e->fBC |= 0x80000;
    } else {
        e->fBC &= ~0x80000;
    }
    if (D_004E2F70[0] & 0x14280000) {
        SPR(int, 0xD60) = 1;
        func_001CE920(5, &o->f90, NULL, 8, o->f14E);
        return h;
    }
    if (p && p->f17E == 4 && !(t->fB8 & 2)) {
        v = l->f2;
        v -= (s16)(p->f17F * 2);
        if (v <= 0) {
            v = 1;
        }
        t1d3_gauge(l, v);
    }
    return h;
}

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
struct MotSet { u8 pad0[0x1C]; u8 f1C; /* 0x1C character id */ };
f32 func_0016BBE0(Chara *o);
int func_0016B680(Chara *o, f32 v);
void func_002EB0E0(u32 obj, int se);
void func_002DC6A0(Rec0F0 *r, Chara *a, Chara *b);
void func_0020DB80(T1D3E *e);
void func_0020EC00(T1D3E *e);
void func_003464E0(int k);
void func_00346390(int a, int b);
void func_0017D360(Unit88 *t, Unit88 *u, int a, int b, int c);
int func_0016B230(Chara *o);
void func_001692B0(Chara *o, QVec *v, int k);
void func_002AF8A0(QVec *p, int a, int b, f32 r);
void func_002690B0(int k);
void func_002691A0(int id);
void func_001A1CA0(int pl, int k);
void func_001A1E00(int pl, int k, int n);
void func_001A1F20(int a, int b);
extern int D_004FC4E8[];
typedef enum { T1D3_FALSE, T1D3_TRUE } T1D3Bool;
#define T1D3_288(o) (o)->m.fA8
#define T1D3_58(o) ((o)->f110->f1C == 0x3A)

/* the lower of the life maximum a and the new life b; c is b before its extension */
static inline s16 t1d3_min(int a, int b, s16 c) {
    if (a < b) {
        return a;
    }
    return (u32)c;
}
static inline s16 t1d3_min2(int a, int b) { return a < b ? a : b; }
/* set the life to n, clamped to 0 .. the maximum, and raise the high mark */
static inline void t1d3_life(T1D3Life *l, s16 n) {
    int m = n;
    l->f2 = t1d3_min2(l->f0, m) > 0 ? t1d3_min(l->f0, m, n) : 0;
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
}
typedef struct { u8 pad0[0x4384]; u8 b0 : 1; } T1D3Gr;
typedef struct { u8 b[0x48]; } T1D348;
static inline int t1d3_shr(int a, int b) { return a * b / 10; }
/* p's hit on the life of the entry e: takes *dmg off it (or off the hits left of a kind-0x3A character) and
   returns 1 when it kills; an entry that may not die keeps 1, and *dmg becomes what was really taken */
static inline int t1d3_hit(T1D3E *e, Chara *o, Chara *p, T1D3Mot *m, int h, s16 *dmg) {
    T1D3Life *l;
    int kill;
    u8 n;
    s16 v;
    kill = 0;
    l = &e->f80;
    v = e->f80.f2;
    if (v != 0) {
        if (h && T1D3_58(o)) {
            if (o->f1B8 > *dmg) {
                o->f1B8 -= *dmg;
            } else {
                o->f1B8 = 0;
            }
        } else if (v > *dmg) {
            v -= *dmg;
        } else if ((e->fB8 & 0x400) && !(e->fB8 & 0x800)) {
            v = 0;
            kill = 1;
        } else if (!p || p->f118 >= 0x3C) {
            *dmg = v > 0 ? v - 1 : 0;
            v = 1;
        } else if ((m->f28 & 0x100000) || T1D3_58(o)) {
            *dmg = v > 0 ? v - 1 : 0;
            v = 1;
        } else {
            *dmg = v;
            kill = 1;
            v = 0;
            if (e->fB8 & 0xC) {
                if (D_004E2F70[0] & 0x10) {
                    v = 1;
                    kill = 0;
                } else {
                    T1D3Bool k = (*(u32 *)(((Obj4F5940 *)e)->data + 0xB8) & 4) ? T1D3_FALSE : T1D3_TRUE;
                    T1D3Gr *r = (T1D3Gr *)&((T1D348 *)&D_004DEAB0)[k];
                    if (!r->b0) {
                        r->b0 = 1;
                        n = e->fB1;
                        if (n > 0) {
                            func_002EB0E0(o->f14E, 6);
                            v = t1d3_shr(n * n + 1, l->f0);
                            kill = 0;
                        }
                    }
                }
            } else if (e->fB8 & 0x80) {
                T1D3E *pe = T1D3_E(p->f178);
                Unit88 *q = pe->f10;
                Unit88 *u = e->f10;
                u8 x;
                if (q && u && (u->flags & 0x2000) && (x = u->f79, q->f79 == x)) {
                    v = 1;
                    if (*dmg > 0) {
                        *dmg -= 1;
                    }
                    kill = 0;
                }
            }
        }
    }
    t1d3_life(l, v);
    return kill;
}
/* e's new target t */
static inline void t1d3_target(T1D3E *e, T1D3E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}
/* add to / take one off the capped counter D_004E2FC8 */
static inline void t1d3_cnt(int v) {
    u64 s = (u64)v + D_004E2FC8[0];
    if (s > 9999999) {
        s = 9999999;
    }
    D_004E2FC8[0] = s;
}
static inline void t1d3_cntdn(void) {
    u64 s = D_004E2FC8[0];
    D_004E2FC8[0] = (s > 1 ? s : 1) - 1;
}
static inline void t1d3_b3(Chara *o, int v) { o->b19C_3 = v; }
/* the effect of the hit's element i with the strength j */
static inline int t1d3_fx(Chara *o, int i, int j, int kill) {
    if (i == 1) {
        func_0025C020((j >= 3) + 0xD, o);
    } else if (i == 3) {
        int fl = func_0016B230(o) ? 0x200 : 0;
        SPR(int, 0xD60) = 0;
        func_001CEF70((j >= 3) + 0x4D, o, 0, fl | 8);
    } else if (i == 4) {
        if (!kill) {
            SPR(int, 0xD60) = 1;
            func_001CE920((j >= 3) + 0x53, &o->f90, NULL, 8, o->f14E);
        }
    } else if (i == 5) {
        SPR(int, 0xD60) = 1;
        func_001CE920(0x56, &o->f90, NULL, 8, o->f14E);
    }
    return 1;
}

//@ func_001D37B0 0x1d37b0
s16 func_001D37B0(Chara *o, Chara *p, T1D3Mot *m, QVec *d, QVec *pos, u32 f, int g, int h, int i, int j) {
    int kill = 0;
    s16 dmg = 0;
    int out = 0;
    T1D3E *e = T1D3_E(o->f178);
    T1D3E *t;
    int fx = 0;
    int big = 0;
    int k2;
    int side;
    T1D3Bool has;
    if (p) {
        t = T1D3_E(p->f178);
    } else {
        t = NULL;
    }
    if (m->f2C & 0x200000) {
        o->b19F_0 = 1;
    }
    if (!(e->fB8 & 2)) {
        dmg = func_0020E140(t, e, m, f, g, i, j, &out);
        if (p && p->b19C_7) {
            dmg = dmg * func_0016BBE0(p);
        }
        {
            s16 dmg2 = dmg;
            has = e->f0C != NULL;
            if (has && !(e->fB8 & 0x800)) {
                kill = t1d3_hit(e, o, p, m, h, &dmg);
                if (T1D3_288(o) && T1D3_288(o)->f180 != 0xF) {
                    T1D3E *c = e->f0C;
                    if (o->f14E >= 2 || (m->f28 & 0x1000000)) {
                        dmg2 = c->f80.f0;
                    }
                    (void)t1d3_hit(c, o, p, m, h, &dmg2);
                }
            } else {
                kill = t1d3_hit(e, o, p, m, h, &dmg);
            }
        }
        if (kill) {
            if (p && p->f14E < 2 && !D_0039C4A8 && !(D_004E2F70[0] & 4) && !(D_004E2F70[0] & 2) && (e->fB8 & 0x80000)) {
                D_0039C4A8 = 0x78;
                func_0025CCE0();
                func_002DC6A0(&D_004C3F50[p->f14E], p, o);
                D_004FC4E8[0] = e->f10 - D_004E5BE0.unit;
            }
            o->b19F_4 = 1;
            if (o->f118 < 0x3C && p && p->b19E_3 && !o->b19E_4) {
                o->b19E_4 = 1;
            }
        }
        if (!(h && T1D3_58(o)) && f < 3) {
            Unit88 *u = e->f10;
            if (!p->b19C_1) {
                if (u && u->f7A == 3) {
                    func_0016B680(p, 1.0f);
                } else {
                    func_0016B680(p, dmg / 13.0f);
                }
            }
        }
        {
            T1D3E *q = T1D3_E(o->f178);
            T1D3Life *l = &q->f80;
            has = l->f2 < MIN(l->f0 / 4, 50);
            if (has) {
                func_0016B680(o, dmg / 0.8f);
            } else {
                has = l->f2 < MIN(l->f0 / 2, 100);
                if (has) {
                    func_0016B680(o, dmg / 1.6f);
                } else {
                    func_0016B680(o, dmg / 2.4f);
                }
            }
        }
        if (e->fB8 & 0x2000) {
            if (e->fB8 & 0x180) {
                func_0020DB80(e);
            } else {
                e->fB8 &= ~0x2000;
                e->fB8 |= 0x4000;
                func_0020EC00(e);
            }
        }
        if (t && (f == 0 || f == 2 || f == 3) && e->f10 && e->f10->f7A == 2 && !(e->f10->f84 & 0x200)) {
            has = e->f08 != NULL;
            if (has) {
                if (!(e->f08->fB8 & 0xC) || t1d3_rand() % 100 < 25) {
                    t1d3_target(e, t);
                }
            } else if (t->fB8 & 0x200) {
                t1d3_target(e, t);
            }
        }
        if ((e->fB8 & 0x10) && (D_004E2F70[0] & 8) && D_004E2DC8[0] == 2) {
            func_003464E0((e->fB8 & 4) ? T1D3_FALSE : T1D3_TRUE);
        }
    }
    if (kill) {
        func_001D36F0(o);
        if (t && f != 4 && f != 5) {
          Unit88 *a = t->f10;
          Unit88 *u = e->f10;
          if (a && u) {
            if (D_004E2F70[0] & 8) {
                if (a->flags & 0x30) {
                    int b = 0;
                    switch (D_004E2DC8[0]) {
                    case 0:
                        b = 1;
                        break;
                    case 5:
                        b = e->f68 - D_004C7850[0] == 0x1FC;
                        break;
                    case 3:
                        b = e->f68 - D_004C7850[0] == 0x1FA;
                        break;
                    }
                    if (b) {
                        func_00346390((a->flags & 0x10) ? T1D3_FALSE : T1D3_TRUE, 1);
                    }
                }
            } else {
                T1D3Bool z = T1D3_FALSE;
                if ((a->flags & 0x1800) && (t->fB8 & 0x80)) {
                    z = T1D3_TRUE;
                }
                func_0017D360(a, u, 1, e->fB8 & 0x80, z);
            }
        }
        }
        if (e->fB8 & 0x8000) {
            o->b19C_2 = 1;
            t1d3_b3(o, 0);
            *(s16 *)&o->pad12C[0] = 1;
            *(s16 *)&o->pad12C[2] = 1;
        }
    }
    if (i > 0 && j > 0) {
        if (i == 5) {
            if (out) {
                fx = t1d3_fx(o, i, j, kill);
            }
            big = 1;
        } else if (i != 2) {
            fx = t1d3_fx(o, i, j, kill);
        }
    }
    k2 = out ? 0 : kill;
    if (o->f118 == 0x3D || o->f118 == 0x3E || o->f118 == 0x3F) {
        pos = pos ? pos : &o->f90;
    } else {
        pos = &o->f90;
    }
    SPR(int, 0xD60) = 1;
    side = o->f14E;
    if ((side < 2 && D_004E2FC1[0]) || (p && p->f14E < 2 && D_004E2FC2[0])) {
        if (D_004E2F70[0] & 4) {
            func_001CE920(0xED, pos, d, 4, (u8)side);
            if (o->f14E < 2) {
                t1d3_cntdn();
            } else {
                t1d3_cnt(1);
            }
        }
    } else if (k2) {
        func_001CE920(3, pos, d, 0, (u8)side);
    } else if (h && T1D3_58(o) && o->f1B8 > 0) {
        SPR(int, 0xD60) = 1;
        func_001CE920(5, &o->f90, NULL, 8, o->f14E);
    } else if (!fx) {
        if (g == 1) {
            func_001CE920(4, pos, NULL, 8, (u8)side);
        } else if (g == 2) {
            func_001CE920(4, pos, NULL, 8, (u8)side);
        } else if (h) {
            if (T1D3_58(o)) {
                QVec a;
                QVec b;
                func_001692B0(o, &a, 0x15);
                vu0ScaleVector(&b, d, -1.0f);
                func_001CE920(1, &a, &b, 0, o->f14E);
            } else {
                func_001CE920(1, pos, d, 0, (u8)side);
            }
        } else if (big) {
            func_001CE920(0x55, pos, d, 0, (u8)side);
        } else {
            func_001CE920(2, pos, d, 0, (u8)side);
        }
    }
    if (!h) {
        func_002AF8A0(&o->f90, 4, 0x10, 500.0f);
    }
    if (f < 4 && p && p->f14E < 2) {
        int k = o->f178;
        func_002690B0(k);
        if (p->f14E == 0) {
            func_001A1CA0(0, k);
        } else {
            func_001A1CA0(1, k);
        }
    }
    if (p) {
        if (o->f14E < 2) {
            if (o->f14E == 0) {
                func_001A1E00(0, p->f178, dmg);
            } else {
                func_001A1E00(1, p->f178, dmg);
            }
        }
        if (kill) {
            func_001A1F20(o->f178, p->f178);
        }
    }
    if (kill) {
        func_002691A0(e->f68 - D_004C7850[0]);
    }
    return dmg;
}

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
