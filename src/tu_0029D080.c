/* tu_0029D080: written from scratch as a staging file (batch 256). The file map's row
   tu_0029D080 (0x29D080-0x29DAD0, 13 functions), between PartsSugo6.c and SceneTitle.c.
   Boundary: docs/notes/batch256.md, "Unit boundary: tu_0029D080".

   Not board-game code: thirteen tests of the characters' special moves. Each takes a
   character (types.h Chara), returns 0 unless it is a player (f14E < 2) whose battle entry
   (D_004E5BE0.e[f178], byte 0xB2 = the character id) is one of a pair of ids, and then
   tests the current action (Mov.f30: id, flags), its attack record (Atk.f28, frames f05 ..
   f06), the musou gauge of the entry (0x86 / 0x88) or a second argument. The callers are
   the action code (tu_00151020, tu_00167600, tu_0020A1F0, tu_0024A750, MotionManager.c).

   Data used: D_004E5BE0 (types.h Big4E5BE0, its battle entries e[]) - extern. */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, Atk, D_004E5BE0 */
#include "macros.h"         /* MIN */

/* ---- types ---- */

/* a battle entry of D_004E5BE0.e[] (types.h Obj4F5940, 0xC0) as these tests read it */
typedef struct {
    u8 pad00[0x80];
    s16 f80;                /* 0x80 cap of f82 (life) */
    s16 f82;                /* 0x82 value */
    u8 pad84[2];
    s16 f86;                /* 0x86 cap of f88 (musou) */
    s16 f88;                /* 0x88 value */
    u8 pad8A[0xB2 - 0x8A];
    u8 id;                  /* 0xB2 character id */
    u8 padB3[0xC0 - 0xB3];
} T29DEnt;

/* Mov as these tests read it: f5C (a float, types.h has pad5C) */
typedef struct {
    u8 pad00[0x3C];
    f32 f3C;                /* 0x3C the current frame */
    u8 pad40[0x5C - 0x40];
    f32 f5C;                /* 0x5C */
} T29DMov;

/* the life gauge of an entry, 0x80 (ItemModel.c's ImE80) */
typedef struct {
    s16 f0;                 /* 0x80 cap of f2 */
    s16 f2;                 /* 0x82 value */
    s16 f4;                 /* 0x84 highest f2 reached */
    s16 f6;                 /* 0x86 cap of f8 */
    s16 f8;                 /* 0x88 value */
} T29DGauge;

typedef enum { T29D_FALSE, T29D_TRUE } T29DBool;

#define T29D_ENT(c) ((T29DEnt *)&D_004E5BE0.e[(c)->f178])

/* ---- prototypes ---- */

int func_0029D080(Chara *c);
int func_0029D130(Chara *c);
int func_0029D1A0(Chara *c, Chara *o);
int func_0029D2A0(Chara *c);
int func_0029D340(Chara *c);
int func_0029D400(Chara *c);
int func_0029D4D0(Chara *c);
int func_0029D5C0(Chara *c);
int func_0029D6D0(Chara *c, Atk *t);
int func_0029D760(Chara *c, Atk *t);
int func_0029D860(Chara *c, int n, f32 *out);
int func_0029D9C0(Chara *c);
int func_0029DA60(Chara *c);

//@ func_0029D080 0x29D080
int func_0029D080(Chara *c) {
    u8 k;
    Act *a;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 3 && k != 0x10) {
        return 0;
    }
    a = c->m.f30;
    if (a->f00 != 0x10 && a->f00 != 0x11 && a->f00 != 0x12) {
        return 0;
    }
    return !(a->f18 & 0x08000000);
}

//@ func_0029D130 0x29D130
int func_0029D130(Chara *c) {
    u8 k;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 4 && k != 0x16) {
        return 0;
    }
    return 1;
}

//@ func_0029D1A0 0x29D1A0
int func_0029D1A0(Chara *c, Chara *o) {
    u8 k;
    Mov *m;
    Act *a;
    u32 v;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 0xE && k != 0x13) {
        return 0;
    }
    a = c->m.f34;
    m = &c->m;
    if (a == NULL) {
        return 0;
    }
    v = a->f18;
    if ((v & 0x10) || (v & 0x20000)) {
        return 0;
    }
    if (!(((T29DMov *)m)->f5C <= 20.0f)) {
        return 0;
    }
    v = o->m.f30->f18;
    if ((v & 0x08000000) || (v & 0x20)) {
        return 0;
    }
    return 1;
}

//@ func_0029D2A0 0x29D2A0
int func_0029D2A0(Chara *c) {
    u8 k;
    u32 v;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 0xB && k != 0x17) {
        return 0;
    }
    v = c->m.f30->f18;
    if (!(v & 0x20) || !(v & 0x800)) {
        return 0;
    }
    return 1;
}

//@ func_0029D340 0x29D340
int func_0029D340(Chara *c) {
    u8 k;
    u32 v;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 1 && k != 0x19) {
        return 0;
    }
    v = c->m.f30->f18;
    if (!(v & 0x800)) {
        return 0;
    }
    if (v & 0x400) {
        return 0;
    }
    if (v & 0x20) {
        return 0;
    }
    return !(v & 0x08000000);
}

//@ func_0029D400 0x29D400
int func_0029D400(Chara *c) {
    u8 k;
    Act *a;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 5 && k != 0xD) {
        return 0;
    }
    if (!c->m.b9C_3) {
        return 0;
    }
    a = c->m.f30;
    if (!(a->f18 & 0x400000) || !(a->f14 ? a->f14->f28 & 1 : 0)) {
        return 0;
    }
    return 1;
}

//@ func_0029D4D0 0x29D4D0
int func_0029D4D0(Chara *c) {
    u8 k;
    Mov *m;
    Atk *t;
    u32 v;
    int n;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 0xC && k != 0x18) {
        return 0;
    }
    m = &c->m;
    t = m->f30->f14;
    v = m->f30->f18;
    if (!(v & 0x400000)) {
        return 0;
    }
    if (t == NULL || !(t->f28 & 1)) {
        return 0;
    }
    n = ((T29DMov *)m)->f3C;
    if (t->f05 > n || t->f06 + 1 < n) {
        return 0;
    }
    return 1;
}

//@ func_0029D5C0 0x29D5C0
int func_0029D5C0(Chara *c) {
    u8 k;
    Mov *m;
    Atk *t;
    u32 v;
    int n;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 0 && k != 0x12) {
        return 0;
    }
    m = &c->m;
    t = m->f30->f14;
    v = m->f30->f18;
    if (!(v & 0x400000)) {
        return 0;
    }
    if (v & 0x40000) {
        return 0;
    }
    if (t == NULL || !(t->f28 & 1)) {
        return 0;
    }
    n = ((T29DMov *)m)->f3C;
    if (t->f05 > n || t->f06 + 1 < n) {
        return 0;
    }
    return 1;
}

//@ func_0029D6D0 0x29D6D0
int func_0029D6D0(Chara *c, Atk *t) {
    u8 k;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 7 && k != 0xF) {
        return 0;
    }
    if (!(t->f28 & 0x20000000)) {
        return 0;
    }
    return 1;
}

//@ func_0029D760 0x29D760
int func_0029D760(Chara *c, Atk *t) {
    T29DEnt *e;
    u8 k;
    u32 v;
    if (c->f14E >= 2) {
        return 0;
    }
    e = T29D_ENT(c);
    k = e->id;
    if (k != 8 && k != 0x14) {
        return 0;
    }
    if (e->f88 < e->f86) {
        return 0;
    }
    v = c->m.f30->f18;
    if ((v & 0x400) || (v & 0x20)) {
        return 0;
    }
    v = t->f28;
    if ((v & 1) || (v & 4) || (v & 8) || (v & 0x10) || (v & 0x4000000)) {
        return 0;
    }
    return 1;
}

//@ func_0029D860 0x29D860
int func_0029D860(Chara *c, int n, f32 *out) {
    T29DEnt *e;
    T29DGauge *s;
    u8 k;
    T29DBool low;           /* a stored compare: slt v0 / beqz (a plain test gives slt at) */
    if (c->f14E >= 2) {
        return 0;
    }
    e = T29D_ENT(c);
    k = e->id;
    if (k != 9 && k != 0xA) {
        return 0;
    }
    s = (T29DGauge *)&e->f80;
    low = s->f2 < MIN(s->f0 / 4, 50);
    if (low) {
        *out = n / 1.6f;
    } else {
        low = s->f2 < MIN(s->f0 / 2, 100);
        if (low) {
            *out = n / 3.2f;
        } else {
            *out = n / 4.8f;
        }
    }
    return 1;
}

//@ func_0029D9C0 0x29D9C0
int func_0029D9C0(Chara *c) {
    u8 k;
    Act *a;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 6 && k != 0x11) {
        return 0;
    }
    a = c->m.f30;
    if (a->f00 != 0x10 && a->f00 != 0x11 && a->f00 != 0x12) {
        return 0;
    }
    return 1;
}

//@ func_0029DA60 0x29DA60
int func_0029DA60(Chara *c) {
    u8 k;
    if (c->f14E >= 2) {
        return 0;
    }
    k = T29D_ENT(c)->id;
    if (k != 2 && k != 0x15) {
        return 0;
    }
    return 1;
}
