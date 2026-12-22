/* tu_0024A750: written from scratch in staging (batch 334: func_0024A750, batch 336 Part C: func_0024AAE0).
   The file map's row tu_0024A750 (0x24A750-0x24BF70, 2 functions, both C), between src/tu_0024A2C0.c and
   src/tu_0024BF70.c.

   The next action of a character kind < 0x3C whose action does not have flag 0x8000000 (tu_00151020.c's act_pick;
   tu_0024BF70.c is the same for the actions with that flag): func_0024A750, the animation of the last motion record
   of a kind that fits the current action at a level, and its only caller func_0024AAE0, which goes from the
   buttons (Chara f13C) and the current action to the next action id.

   Data: .rodata D_00389C98 (four u16 ids, only func_0024AAE0), left in asm. The type views are tu_0024BF70.c's. */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, D_004DEAB0, D_004C3F50 */
#include "vu0.h"
#include "macros.h"         /* SPR */
#include "effect.h"         /* func_001CE720 */
#include "tu_0024A2C0.h"    /* func_0024A500, func_0024A580 */

/* ---- types ---- */

typedef struct {
    u8 pad0[0xC];
    int f0C;            /* 0x0C number of f0C records */
} T24BHdr;
typedef struct {
    u8 pad00[2];
    u16 f02;            /* 0x02 animation */
    u8 pad04[0x20];
    s16 f24;            /* 0x24 kind */
    u16 f26;            /* 0x26 action id it follows (0 = any) */
    u32 f28;            /* 0x28 flags (0x800 = off) */
    u32 f2C;            /* 0x2C level bits 0x1000 << level */
} T24BRec;              /* 0x30 */
typedef struct {
    u8 pad0[4];
    T24BHdr *f04;       /* 0x04 */
    Act *f08;           /* 0x08 the action records, by action id */
    T24BRec *f0C;       /* 0x0C */
    u8 pad10[0xC];
    u8 f1C;             /* 0x1C character id */
} T24BMs;

typedef struct {
    u8 pad00[0x1C];
    u16 f1C;            /* 0x1C flags */
} T24BAtk;

/* Mov as this file reads it: the combo count at 0x40 (tu_0024A2C0.c's T24AMov) */
typedef struct {
    u8 pad00[0x40];
    int f40;            /* 0x40 */
} T24BMov;

/* the float at 0xE0 of a character (in types.h's pad0D0). Through the member's own address: a cast view of the
   whole Chara puts c + 0xE0 into a register before the loop */
#define T24B_FE0(c) (((QVec *)&(c)->pad0D0[0x10])->x)

/* the counter at 0x190, unsigned here (types.h: s16) */
#define T24A_F190(c) (*(u16 *)&(c)->f190)

#define T24B_GS ((GameState *)&D_004DEAB0)
#define T24B_A(c) ((c)->m.f30)
#define T24B_K(c) ((T24BAtk *)(c)->m.f30->f14)
#define T24B_MS(c) ((T24BMs *)(c)->f110)

extern const u16 D_00389C98[];          /* .rodata: the four waiting actions */

int func_001C5E80(int i);               /* tu_001C5DE0.c */
int func_001C5EA0(int i);               /* tu_001C5DE0.c */
int func_001C5EC0(int i);               /* tu_001C5DE0.c */
void func_00151C00(Chara *o);           /* tu_00151020.c */
u16 func_00151590(Chara *o, Chara *p, int k);   /* tu_00151020.c */
void func_001562D0(Chara *o, f32 v);    /* tu_00151020.c */
void func_0016B2A0(Chara *c);           /* tu_0016B1C0.c */
void func_001D7690(Chara *c);           /* tu_001D5740.c */
int func_0024E5C0(Chara *c);            /* tu_0024DFE0.c */
int func_00278060(Chara *c);            /* tu_00277F50.c */
u16 func_00278190(Chara *c);            /* tu_00277F50.c */
int func_0029D080(Chara *c);            /* tu_0029D080.c */
int func_0029D2A0(Chara *c);            /* tu_0029D080.c */
int func_0029D340();                    /* takes a Chara *; called without an argument here */
int func_0029D400(Chara *c);            /* tu_0029D080.c */
int func_0029D4D0(Chara *c);            /* tu_0029D080.c */
int func_0029D5C0(Chara *c);            /* tu_0029D080.c */

/* |a| through the EE abs.s instruction (volatile: func_0024AAE0 keeps the abs.s before the constant's lui) */
inline float t24b_fabs(float a) {
    float r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

/* a record fits the level: no level bits, or the bit of level lv (> 0) */
inline int t24b_lv(T24BRec *r, int lv) {
    if (!(r->f2C & 0x7F000)) {
        return 1;
    }
    if (lv > 0) {
        lv += 11;
        if (r->f2C & (1 << lv)) {
            return 1;
        }
    }
    return 0;
}

/* ---- functions ---- */

/* the animation of the last record of kind `kind` that fits the current action at level lv, def if none */
//@ func_0024A750 0x24a750
static u16 func_0024A750(Chara *c, u16 def, int kind, int lv) {
    T24BMov *mv = (T24BMov *)&c->m;
    Act *a = T24B_A(c);
    T24BMs *ms = T24B_MS(c);
    T24BAtk *k = T24B_K(c);
    int n = ms->f04->f0C;
    T24BRec *r;
    int i;

    if (n == 0) {
        return def;
    }
    r = &ms->f0C[n - 1];
    for (i = 0; i < n; i++, r--) {
        if (r->f24 != kind) {
            continue;
        }
        if (r->f28 & 0x800) {
            continue;
        }
        if (k) {
            if (kind == 1 && (a->f1C & 0x40)) {
                def = 0xAE;
                break;
            }
            if (t24b_lv(r, lv) && r->f26 == a->f00) {
                def = r->f02;
                break;
            }
            if ((k->f1C & 1) && r->f26 == 0 && (a->f18 & 4) && !(a->f18 & 0x10000000) && !(a->f18 & 0x20)) {
                def = r->f02;
                break;
            }
        } else {
            u16 id = r->f26;
            if (id == 0) {
                if ((a->f18 & 4) && !(a->f18 & 0x10000000) && !(a->f18 & 0x20)) {
                    def = r->f02;
                    break;
                }
            } else if (id == 5) {
                if (kind == 1 && a->f00 == 5 && mv->f40 >= 3) {
                    def = 0xAE;
                    break;
                }
            } else if (id == 11) {
                if ((a->f18 & 4) && (a->f18 & 0x20)) {
                    int air = c->m.b9C_1 ? c->m.f44 <= 0.0f : 0; /* the ?: gives the original's branches, && does not */
                    if (air && t24b_fabs(c->f40.y - T24B_FE0(c)) <= 50.0f) {
                        continue;
                    }
                    def = r->f02;
                    break;
                }
            } else if (id == 0x48) {
                if ((c->f13C & 0x40000) && (a->f18 & 4) && (a->f18 & 0x10000000) && t24b_lv(r, lv)) {
                    def = r->f02;
                    break;
                }
            } else {
                if (t24b_lv(r, lv) && id == a->f00) {
                    def = r->f02;
                    break;
                }
            }
        }
    }
    return def;
}

/* ids of the actions 6..0xA */
inline int t24a_is6(u16 id) {
    if (id == 6 || id == 7 || id == 8 || id == 9 || id == 0xA) {
        return 1;
    }
    return 0;
}

/* ids of the actions 0x48..0x4C */
inline int t24a_is48(u16 id) {
    if (id == 0x48 || id == 0x49 || id == 0x4A || id == 0x4B || id == 0x4C) {
        return 1;
    }
    return 0;
}

/* the level 0..6 of c (7: the timer f168 with f18B == 2) */
inline int t24a_level(Chara *c) {
    u32 side = c->f14E;
    int lv;
    int n;
    if (c->f168 > 0.0001f && c->f18B == 2) {
        lv = 7;
    } else {
        if (side < 2) {
            n = T24B_GS->chara[T24B_GS->pl[side].chara].f28;
        } else if (c->b19C_7) {
            n = T24B_GS->chara[T24B_GS->pl[c->f15B].chara].f28;
        } else {
            n = 0x31;
        }
        lv = n / 3;
        lv = (lv < 6) ? lv : 6;
    }
    return lv;
}

/* the character id of c's motion set (0x3E without one) */
inline u8 t24a_id(Chara *c) {
    if (c->f110) {
        return T24B_MS(c)->f1C;
    }
    return 0x3E;
}

/* LCG on the scratchpad word 0x7000015C (tu_00151020.c's rand_sp) */
inline u32 t24a_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* action 0x45 may start: button bit 0x10, f44 <= 0, and func_0029D2A0 or the flags 0x20 and 0x1000 of the action */
inline int t24a_f10(Chara *c) {
    Mov *mv = &c->m;
    if (c->f13C & 0x10) {
        Act *a = mv->f30;
        if (mv->f44 <= 0.0f) {
            if (func_0029D2A0(c)) {
                return 1;
            }
            if ((a->f18 & 0x20) && (a->f18 & 0x1000)) {
                return 1;
            }
        }
    }
    return 0;
}

/* action a has flag 8 and not 0x20 */
inline int t24a_f8(Act *a) {
    return (a->f18 & 8) && !(a->f18 & 0x20);
}

/* the cleared bit goes through a parameter (the original builds `andi v0, zero, 1`) */
inline void t24a_b7(Mov *mv, int v) {
    mv->b9C_7 = v;
}

/* the angle a - b, wrapped into -pi..pi (the difference must be taken in here: as the argument it
   swaps the two loads' registers) */
inline f32 t24a_angle(f32 a, f32 b) {
    a -= b;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

/* the next action id of c (tu_00151020.c's act_pick); *f = 1: start it at once. m != 0 leaves out the motion
   records of the buttons */
//@ func_0024AAE0 0x24aae0
u16 func_0024AAE0(Chara *c, int *f, int m) {
    Mov *mv = &c->m;
    Act *a = mv->f30;
    u16 id = a->f00;
    int k = func_001C5E80(T24B_MS(c)->f1C);
    int lv = t24a_level(c);

    *f = 0;
    if (!t24a_is6(id) && (a->f18 & 2) && (c->f13C & 0x80000)) {
        id = 6;
    }
    if (c->b19E_2) {
        if ((c->f13C & 8) && !t24a_is48(id) && (a->f18 & 0x2000000)) {
            id = func_0024E5C0(c);
        }
    } else if (!(c->b19C_7 && c->f15A == 1)) {
        if ((c->f13C & 0x40000) && !t24a_is48(id) && (a->f18 & 0x2000000)) {
            id = 0x47;
        }
    }
    if (!SPR(int, 0x174) || c->f14E < 2 || c->f1BA < 5) {
        if (m == 0) {
            if (!(mv->f38 && mv->f38->f14 && (mv->f38->f14->f28 & 1))) {
                if (c->f13C & 0x8000) {
                    id = func_0024A750(c, id, -1, lv);
                }
                if (c->f13C & 1) {
                    id = func_0024A750(c, id, 1, lv);
                }
            }
            if (c->f13C & 0x10000) {
                id = func_0024A750(c, id, -2, lv);
            }
            if (c->f13C & 2) {
                id = func_0024A750(c, id, 2, lv);
                if (func_0029D340()) {
                    id = 0xCD;
                }
            }
            if (c->f13C & 0x100000) {
                id = func_0024A750(c, id, -0x20, lv);
            }
            if (c->f13C & 0x20) {
                id = func_0024A750(c, id, 0x20, lv);
            }
            if (c->f14E >= 2 && (c->f13C & 0x1000000) && !c->b19E_2) {
                if (c->f13C & 0x8000) {
                    id = func_0024A750(c, id, -0x41, lv);
                }
                if (c->f13C & 1) {
                    id = func_0024A750(c, id, 0x41, lv);
                }
                if (c->f13C & 0x10000) {
                    id = func_0024A750(c, id, -0x42, lv);
                }
                if (c->f13C & 2) {
                    id = func_0024A750(c, id, 0x42, lv);
                }
                if (c->f13C & 0x100000) {
                    id = func_0024A750(c, id, -0x60, lv);
                }
                if (c->f13C & 0x20) {
                    id = func_0024A750(c, id, 0x60, lv);
                }
            }
        }
        if (k) {
            if ((c->f13C & 0x20000) && !func_00278060(c) && (a->f18 & 8) && !(a->f18 & 0x20)) {
                id = 0x6D;
            } else if (func_0024A500(c)) {
                id = func_0024A750(c, id, 4, lv);
                c->f182 = 0;
            }
        } else if (c->b19C_1) {
            if (c->f13C & 0x20000) {
                id = func_0024A750(c, id, -4, lv);
            }
        } else if (func_0024A500(c)) {
            c->b19C_1 = 1;
            mv->f64 = 0.0f;
            *f = 1;
            func_00151C00(c);
            id = func_00278190(c);
        } else if (!func_00278060(c) && t24a_f8(c->m.f30) && (c->f13C & 0x20000)) {
            id = 0x6D;
        }
    }
    if (id != mv->f30->f00) {
        Act *n = &T24B_MS(c)->f08[id];
        Atk *t = n->f14;
        if (!(t && (t->f28 & 0x80) && !(t->f28 & 1))) {
            mv->f48 = 0.0f;
        }
        return id;
    }
    if (t24a_f10(c)) {
        mv->f44 = 20.0f;
        mv->b9C_1 = 1;
        vu0CopyVector(&mv->v20, &c->f1D0);
        func_001562D0(c, 8.0f);
        id = 0x45;
    }
    if ((c->f13C & 0x40) && !func_001C5EC0(t24a_id(c)) &&
        (func_0029D4D0(c) || ((a->f1C & 0x400) && !(a->f18 & 0x20)))) {
        if (t24b_fabs(c->f1D0.x) > 0.0001f && t24b_fabs(c->f1D0.z) > 0.0001f) {
            c->f50.y = vu0Micro30(c->f1D0.x, c->f1D0.z);
        }
        id = 0x78;
        *f = 1;
    }
    if (c->f14E < 2) {
        if ((c->f13C & 0x80000) && (c->f13C & 1) && func_0029D080(c)) {
            func_0016B2A0(c);
            SPR(int, 0xD60) = 1;
            func_001CE720(9, &c->f90, 0, 0x208);
        }
        if ((c->f13C & 0x40000) && func_0029D5C0(c)) {
            id = 0x47;
            *f = 1;
        }
    }
    if (c->f13C & 0x20) {
        int done = 0;
        Chara *p = func_0024A580(c);
        if (p) {
            if (c->b19E_2) {
                id = func_0024E5C0(c);
            } else {
                id = func_00151590(c, p, 1);
            }
            done = 1;
        }
        if (!done && !func_001C5EA0(t24a_id(c))) {
            if (func_0029D400(c) && !(a->f18 & 0x20)) {
                mv->b9C_1 = 1;
                mv->f44 = 0.0f;
                t24a_b7(mv, 0);
                mv->f48 *= vu0Distance2XZ(&c->f1D0, (void *)0x700000C0);
                vu0CopyVector(&mv->v20, &c->f1D0);
                func_001562D0(c, 4.0f);
                id = 0xB;
                *f = 1;
            } else if (a->f18 & 8) {
                if (a->f18 & 0x20) {
                    if (!c->b19E_2 && *(u16 *)T24B_MS(c)->f08[0x80].pad02 != 0xFFFF) {
                        if (t24a_id(c) == 6) {
                            mv->f44 = 0.0f;
                            id = 0x82;
                        } else {
                            mv->f44 = 24.0f;
                            id = 0x80;
                        }
                        if (mv->b9C_7) {
                            D_004C3F50[c->f14E].b3C_1 = 1;
                            t24a_b7(mv, 0);
                        }
                        func_001562D0(c, 4.0f);
                        func_001D7690(c);
                    }
                } else {
                    mv->b9C_1 = 1;
                    t24a_b7(mv, 0);
                    mv->f44 = 0.0f;
                    mv->f48 *= vu0Distance2XZ(&c->f1D0, (void *)0x700000C0);
                    vu0CopyVector(&mv->v20, &c->f1D0);
                    func_001562D0(c, 4.0f);
                    id = 0xB;
                }
            }
        }
    }
    if (c->f14E >= 2 && !c->b19E_2) {
        if (id == 5) {
            if (c->f13C & 0x1000000) {
                id = t24a_rand() % 3 + 0x8D;
            }
        } else if (id == 0x8D || id == 0x8E || id == 0x8F) {
            if (!(c->f13C & 0x1000000)) {
                id = 5;
            }
        }
    }
    if (a->f18 & 0x4000000) {
        if (c->f13C & 1) {
            id = 0x4E;
        } else if (c->f13C & 2) {
            id = 0x4F;
        }
    }
    if (!(a->f18 & 0x80000000)) {
        mv->f60 = 0.0f;
    }
    if ((a->f1C & 0x10000000) && !mv->f70) {
        if (c->f13C & 1) {
            if (a->f08 != 0xFFFF) {
                mv->f70 = &T24B_MS(c)->f08[a->f08];
                mv->f74 = 0.0f;
            }
        } else if (c->f13C & 2) {
            if (a->f0A != 0xFFFF) {
                mv->f70 = &T24B_MS(c)->f08[a->f0A];
                mv->f74 = 0.0f;
            }
        }
    }
    if (id != mv->f30->f00) {
        return id;
    }
    switch (mv->f30->f00) {
    case 0:
    case 0x73:
    case 0x74:
    case 0x75:
        if (c->f13C & 0x4000000) {
            id = 1;
        } else if (c->f13C & 0x8000000) {
            id = 2;
        } else if (c->f13C & 0x10000000) {
            id = 3;
        } else if (c->f13C & 0x20000000) {
            id = 4;
        }
        break;
    case 5:
    case 0x8D:
    case 0x8E:
    case 0x8F:
    case 1:
    case 2:
    case 3:
    case 4:
        if (!(c->f13C & 0x4000000) && !(c->f13C & 0x8000000) && !(c->f13C & 0x10000000) &&
            !(c->f13C & 0x20000000)) {
            id = D_00389C98[t24a_rand() & 3];
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xA:
        if (c->f13C & 0x4000000) {
            id = 7;
        } else if (c->f13C & 0x8000000) {
            id = 8;
        } else if (c->f13C & 0x10000000) {
            id = 9;
        } else if (c->f13C & 0x20000000) {
            id = 0xA;
        } else {
            id = 6;
        }
        if (!(c->f13C & 0x80000)) {
            id = D_00389C98[t24a_rand() & 3];
        }
        break;
    case 0xB:
        if (!(c->f13C & 0x100000)) {
            id = 0xC;
        }
        break;
    case 0x24:
        if (((T24BMov *)mv)->f40 > 3) {
            id = 0x3E;
        } else if (((T24BMov *)mv)->f40 > 0 && (c->f13C & 0x783F)) {
            id = 0x3E;
        }
        break;
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
        if (a->f18 & 0x4000000) {
            if (t24b_fabs(t24a_angle(mv->f58, c->f50.y)) < 0.008726646f) {
                id = 0x48;
            } else {
                id = 0x49;
            }
        } else if (c->f13C & 0x4000000) {
            id = 0x49;
        } else if (c->f13C & 0x8000000) {
            id = 0x4A;
        } else if (c->f13C & 0x10000000) {
            id = 0x4B;
        } else if (c->f13C & 0x20000000) {
            id = 0x4C;
        } else {
            id = 0x48;
        }
        if (!(c->f13C & 0x40000)) {
            id = 0x4D;
        }
        break;
    case 0x6D:
        if (func_00278060(c) || !(c->f13C & 0x20000)) {
            id = D_00389C98[t24a_rand() & 3];
        }
        break;
    case 0x38:
        if (func_0016B260(c) || c->b19C_5) {
            id = 0x38;
        } else if (((T24BMov *)mv)->f40 > 5) {
            id = 0x6F;
        } else if (T24A_F190(c) == 0 && (c->f13C & 0x783F)) {
            id = 0x6F;
        }
        if (T24A_F190(c)) {
            T24A_F190(c)--;
        }
        break;
    case 0x39:
        if (func_0016B260(c) || c->b19C_5) {
            id = 0x39;
        } else if (((T24BMov *)mv)->f40 > 5) {
            id = 0x71;
        } else if (T24A_F190(c) == 0 && (c->f13C & 0x783F)) {
            id = 0x71;
        }
        if (T24A_F190(c)) {
            T24A_F190(c)--;
        }
        break;
    case 0x62:
        if (c->f13C & 1) {
            c->f159++;
        }
        break;
    }
    return id;
}
