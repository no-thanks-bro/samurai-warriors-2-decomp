/* tu_002F75C0 (0x2F75C0-0x2F9D10): the flag-driven behaviours of the battle entries that
   tu_0020ABD0.c's func_0020C590 picks by e->f68->f28 (4: func_002F98A0, 8: func_002F9C50,
   0x10: func_002F7A50, 0x20: func_002F8110, 0x40: func_002F8970, 0x80: func_002F9270). Each
   entry routine takes the target entry (itself for officers, fB8 & 0x180, else its unit's
   battle entry), clears the state field unless the entry is busy (fBC & 0x10000), and switches
   on the target's distance class f7C: 0 / 1 to the unit's own routine, 2 / 3 to func_002F9C10
   (stop and drop the 0x210000 flags).

   Harness-only, batch 160: the small functions from scratch; the rest stays asm (see
   docs/notes/batch160.md). Data: none of its own (game state owned elsewhere). */

#include "common.h"
#include "types.h"          /* Chara, Act, Mov, QVec, D_004E5BE0 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector */

/* ---- types (tu_0020ABD0.c's T20AE / T20AU / T20ARec views) ---- */

/* the unit of an entry (+0x10; only the index of its battle entry is used here) */
typedef struct {
    u8 pad00[0x14];
    u32 f14;            /* 0x14 index into D_004E5BE0.e */
} T2F7U;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0) */
typedef struct T2F7E {
    struct T2F7E *f00;  /* 0x00 */
    struct T2F7E *f04;  /* 0x04 next */
    struct T2F7E *f08;  /* 0x08 the entry it targets */
    struct T2F7E *f0C;  /* 0x0C grab partner */
    T2F7U *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x78 - 0x18];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B kind */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E;
    u8 f7F;             /* 0x7F */
    u8 pad80[0xB8 - 0x80];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2F7E; /* 0xC0 */

#define T2F7_E(k) ((T2F7E *)&D_004E5BE0.e[k])

typedef enum { T2F7_FALSE, T2F7_TRUE } T2F7Bool;

/* ---- other units ---- */

void func_0020D9B0(T2F7E *e, u32 m);    /* tu_0020ABD0.c (T20AE *) */
void func_0020D9E0(T2F7E *e, u32 m);    /* tu_0020ABD0.c */
void func_0020EC00(T2F7E *e);           /* tu_0020ABD0.c */
void func_0020DB80(T2F7E *e);           /* tu_0020ABD0.c */
int func_0020F9B0(T2F7E *e);            /* tu_0020ABD0.c */
int func_00240E20(T2F7E *e);            /* tu_00240CE0 (staging: T240E *) - the reach test */

/* ---- this unit (asm) ---- */

void func_002F7800(T2F7E *e, T2F7E *t);
f32 func_002F7B20(T2F7E *e);
void func_002F7E80(T2F7E *e, T2F7E *t);
void func_002F9430(T2F7E *e, T2F7E *t);
static void func_002F9C10(T2F7E *e);

/* ---- helpers (staging/tu_002F5C40.c's forms) ---- */

static inline u32 t2f7_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t2f7_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t2f7_state(T2F7E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* the entry whose distance class decides: itself for officers, else its unit's entry */
static inline T2F7E *t2f7_tgt(T2F7E *e) {
    T2F7E *t;
    if (e->fB8 & 0x180) {
        t = e;
    } else {
        t = T2F7_E(e->f10->f14);
    }
    return t;
}

/* ---- code ---- */

/* func_002F75C0: asm */

/* func_002F7800: asm */

//@ func_002F7A50 0x2F7A50
void func_002F7A50(T2F7E *e) {
    T2F7E *t = t2f7_tgt(e);
    if (!(e->fBC & 0x10000)) {
        t2f7_state(e, 0);
    }
    switch (t->f7C) {
    case 0:
    case 1:
        func_002F7800(e, t);
        break;
    case 2:
    case 3:
        func_002F9C10(e);
        break;
    }
}

/* func_002F7B20: asm */

//@ func_002F7D30 0x2f7d30
void func_002F7D30(T2F7E *e) {
    Chara *c;
    T2F7Bool has;
    f32 d;
    int far;
    if (e->fB8 & 0x180) {
        c = e->f14;
        if (e->fBC & 0x10000) {
            if ((c->m.f30->f18 & 1) && c->f13C == 0) {
                func_0020DB80(e);
            }
            return;
        }
        has = e->f08 != NULL;
        if (has) {
            far = func_002F7B20(e) > 1.5707964f;
            d = c->f50.y;
            for (e = e->f04; e != NULL; e = e->f04) {
                if (!(e->fBC & 0x10000)) {
                    Chara *o = e->f14;
                    o->m.f58 = d;
                    o->m.b9C_0 = 0;
                    o->f50.y = d;
                }
                if (far) {
                    u32 k = e->f7F;
                    if (k > 1) {
                        if (!(k & 1)) {
                            k++;
                        } else {
                            k--;
                        }
                    }
                    e->f7F = k;
                }
            }
        }
    }
}

/* func_002F7E80: asm */

//@ func_002F8110 0x2F8110
void func_002F8110(T2F7E *e) {
    T2F7E *t = t2f7_tgt(e);
    if (e->fBC & 0x10000) {
        if (func_0020F9B0(e)) {
            t2f7_stop(e->f14);
        }
    } else {
        t2f7_state(e, 0);
        switch (t->f7C) {
        case 0:
        case 1:
            func_002F7E80(e, t);
            break;
        case 2:
        case 3:
            func_002F9C10(e);
            break;
        }
    }
}

/* func_002F8220: asm */

/* func_002F8690: asm */

//@ func_002F8920 0x2F8920
static void func_002F8920(T2F7E *e) {
    if (func_00240E20(e)) {
        func_0020D9B0(e, 0x40000);
        e->fBC |= 1;
        func_0020EC00(e);
    }
}

/* func_002F8970: asm */

/* func_002F8B30: asm */

/* func_002F8FC0: asm */

/* func_002F9270: asm */

/* func_002F9430: asm */

//@ func_002F97C0 0x2F97C0
static void func_002F97C0(T2F7E *e, T2F7E *o) {
    if (e->fBC & 0x200000) {
        if ((e->f0C->f14->m.f30->f18 & 1) && (o->f0C->f14->m.f30->f18 & 1)) {
            e->fBC &= ~0x210000;
        }
    } else if (func_0020F9B0(e) || (o->fBC & 0x200000)) {
        t2f7_stop(e->f14);
        e->fBC |= 0x200000;
    }
}

//@ func_002F98A0 0x2F98A0
void func_002F98A0(T2F7E *e) {
    T2F7Bool has = e->f0C != NULL;
    T2F7E *t;
    if (!has) {
        e->fB8 &= ~0x6000;
        e->fBC &= ~0x210000;
    } else {
        t = t2f7_tgt(e);
        if (e->fBC & 0x10000) {
            func_002F97C0(e, t);
        } else {
            t2f7_state(e, 0);
            switch (t->f7C) {
            case 0:
            case 1:
                func_002F9430(e, t);
                break;
            case 2:
            case 3:
                func_002F9C10(e);
                break;
            }
        }
    }
}

/* func_002F99C0: asm */

//@ func_002F9B80 0x2F9B80
static void func_002F9B80(T2F7E *e) {
    if (!(e->fBC & 0x200000)) {
        e->fBC |= 0x200000;
        e->f78 = (u8)(t2f7_rand() % 20 + 1);
    } else {
        func_0020D9E0(e, 1);
        func_0020D9B0(e, 0x1008000);
    }
}

//@ func_002F9C10 0x2F9C10
static void func_002F9C10(T2F7E *e) {
    t2f7_stop(e->f14);
    e->fBC &= ~0x210000;
}

//@ func_002F9C50 0x2F9C50
void func_002F9C50(T2F7E *e) {
    T2F7E *t = t2f7_tgt(e);
    t2f7_state(e, 0);
    switch (t->f7C) {
    case 0:
    case 1:
        func_002F9B80(e);
        break;
    case 2:
    case 3:
        func_002F9C10(e);
        break;
    }
}
