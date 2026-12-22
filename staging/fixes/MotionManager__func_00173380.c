/* func_00173380 (0x173380, 0x890): the hits of the 64 effect objects (shots) on the characters
   near them and on the stage.
   For each object in use whose record lacks flag 0x80: the characters in a box of 200 + its
   radius (func_0017D2C0). With record flag 0x40000 an attacking player's lit weapon strikes the
   shot back (func_001B4BD0): it gets a new direction, owner and side. Else a character that is
   not immune (func_0016ABA0), not hit before (fB0) and touched (func_0016AA40) takes the effect
   of the record's flags (0x100000, 0x400000: func_0016A1A0 / func_0016A420 / func_0016A690,
   else the hit itself, func_00169C30); then the shot goes on, continues as another record (flag
   0x400) or is released. Last, with D_004E2F70 & 8, a player's shot is tested against the stage
   (func_001FAEF0).

   MATCH (batch 308, 547 / 547). What decided it:
   - func_0016A1A0 / func_0016A420 declared with an int second argument: tu_00167600.c defines
     them with a u8, which would mask i in this caller;
   - the rider select reads o->m.fAC twice (`if (.. && o->m.fAC) p = o->m.fAC; else p = o;`):
     the original's `beqz; b join`; `(p = o->m.fAC) != NULL` gives one `bnez`;
   - MmHit (0x40 bytes), not SecHit, on the stack;
   - `!(0.0001f <= d)`: `c.le.s; bc1t`;
   - mm_restart takes the owner before the record (the order the two saved registers get).
   Edits outside the function: the two #include lines go to the top of the unit at the apply;
   no data range, linkage or header prototype change. func_001B4BD0 is declared int here (as
   tu_00300360.c), Bullet.c defines it void. */

//@ func_00173380 0x173380
#include "effect.h"        /* func_001CE7B0 */
#include "tu_002E9440.h"   /* func_002EB0E0 */

/* an effect parameter record (0x48) at D_0039C4F0 + 0x10 (tu_00151020.c's Rec48); its flags
   at 0x28 are read by the same functions as an attack record's (Atk) */
typedef struct {
    u8 pad00[0x28];
    u32 f28;            /* 0x28 flags (0x80000000: may hit the same group again) */
    u8 pad2C[4];
    u32 f30;            /* 0x30 flags */
    u8 f34;             /* 0x34 (func_002DCFC0's last argument) */
    u8 pad35[0x43 - 0x35];
    u8 f43;             /* 0x43 the record it goes on with (flag 0x400) */
    u8 pad44[4];
} MmFxRec;
#define MM_FXT ((MmFxRec *)((u8 *)D_0039C4F0 + 0x10))

/* an effect object of the pool D_004BD2F0 (MotionManager.h's Eff, Bullet.c's Bullet) */
typedef struct {
    Vec f00;
    Vec f10;            /* 0x10 direction */
    Vec f20;            /* 0x20 */
    Vec f30;            /* 0x30 position */
    Vec f40;            /* 0x40 the previous frame's */
    u8 pad50[0x20];
    MmFxRec *f70;       /* 0x70 its record */
    u8 pad74[4];
    f32 f78;            /* 0x78 radius */
    u8 pad7C[4];
    f32 f80;            /* 0x80 half height */
    u8 pad84[4];
    Chara *f88;         /* 0x88 owner */
    s8 b8C_0 : 1;       /* 0x8C in use */
    u8 pad8D[0x96 - 0x8D];
    u16 f96;            /* 0x96 the owner's side (f154), 3 = none */
    u8 pad98[0xA4 - 0x98];
    int fA4;            /* 0xA4 */
    u32 fA8;            /* 0xA8 */
    u8 padAC[4];
    u64 fB0;            /* 0xB0 the groups it has hit, a bit each */
    u8 padB8[8];
} MmShot;

/* a weapon of a character (Chara + 0x290, 0x70 each; tu_00167600.c T167Wpn) */
typedef struct {
    u8 pad00[0x4C];
    s8 b0 : 1;          /* 0x4C */
    s8 b1 : 1;
    s8 b2 : 1;
    s8 b3 : 1;
    s8 b4 : 1;
    u8 pad4D[0x70 - 0x4D];
} MmShWpn;
typedef struct {
    u8 pad000[0x290];
    MmShWpn w[2];
} MmShCh;
#define MM_SHW(c) (((MmShCh *)(c))->w)

int func_001B4BD0(MmShot *e, MmShWpn *w, Vec *out, Vec *a);    /* Bullet.c */
int func_0016AA40(Chara *o, Vec *p, Vec *prev, Vec *out, f32 r, f32 hr);  /* tu_00167600.c */
void func_0016A1A0(Chara *o, int v);                           /* tu_00167600.c */
void func_0016A420(Chara *o, int v);                           /* tu_00167600.c */
void func_0016A690(Chara *o);                                  /* tu_00167600.c */
void func_00169A70(Chara *o, Chara *p, int k, int on, Vec *v); /* tu_00167600.c */
void func_001D7A10(Chara *o, Chara *p);                        /* tu_001D5740.c */
void func_001D7B50(Chara *o, Chara *p);                        /* tu_001D5740.c */
int func_0029D9C0(Chara *o);                                   /* tu_0029D080.c */
int func_0029D6D0(Chara *o, Atk *a);                           /* tu_0029D080.c */
void func_001B3A30(MmShot *e);                                 /* Bullet.c */
void func_001B4B40(MmShot *e);                                 /* Bullet.c */
void func_001B3410(MmShot *e, MmFxRec *r, Vec *p, Vec *d, Chara *o);  /* Bullet.c */
int func_001FAEF0(SecHit *h, int a);                           /* StgTexture.c */
void func_001B4A30(Eff *p);

/* the end of an effect object: it goes on as another record */
static inline void mm_restart(MmShot *e, Chara *o, MmFxRec *r) {
    func_001B3A30(e);
    func_001B4B40(e);
    func_001B3410(e, r, &e->f30, &e->f20, o);
}

//@ func_00173380 0x173380
//== fix
void func_00173380(void) {
    s16 t;
    Vec pos;
    ChList l;
    f32 box[4];
    Vec d;
    MmHit h;
    int i;
    MmShot *e;

    for (i = 0, e = (MmShot *)D_004BD2F0; i < 0x40; i++, e++) {
        MmFxRec *rec;
        Chara *o;
        f32 s;
        u32 n;
        if (!e->b8C_0) {
            continue;
        }
        rec = e->f70;
        if (rec->f30 & 0x80) {
            continue;
        }
        o = e->f88;
        s = 200.0f + e->f78;
        box[0] = e->f30.x - s;
        box[1] = e->f30.x + s;
        box[2] = e->f30.z - s;
        box[3] = e->f30.z + s;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        for (n = 0; n < l.n; n++) {
            Chara *c = l.e[n];
            Chara *p;       /* the owner, or the rider of an owner that is a horse */
            Chara *q;       /* the character hit, or its rider */
            int r;
            if (!c->b198_1) {
                continue;
            }
            if (o && o->f118 == 0x3C && !o->m.fAC) {
                continue;
            }
            if ((e->f70->f30 & 0x40000) && c->f14E < 2 && o && c->m.f30->f14 && o->f118 < 0x3C &&
                c->f154 != o->f154) {
                int k;
                /* struck back by a player's weapon */
                for (k = 0; k < 2; k++) {
                    MmShWpn *w = &MM_SHW(c)[k];
                    if (w->b0 && !w->b4 && func_001B4BD0(e, w, &d, &pos)) {
                        if (!(0.0001f <= vu0Distance2(&d, (void *)0x700000C0))) {
                            vu0ScaleVector(&e->f10, &e->f10, -1.0f);
                        } else {
                            vu0CopyVector(&e->f10, &d);
                        }
                        e->f88 = c;
                        e->f96 = c->f154;
                        func_002EB0E0(c->f14E, 0x22E);
                        *(int *)0x70000D60 = 1;
                        func_001CE7B0(7, &e->f30, &d, 0x200);
                    }
                }
            }
            if (c == o || func_0016ABA0(c, o, (int)rec, i)) {
                continue;
            }
            if (c->f118 >= 0x3C && !c->m.fAC) {
                u32 f = e->f70->f30;
                if ((f & 0x100000) || (f & 0x400000) || (f & 0x2000) || (f & 0x1000)) {
                    continue;
                }
            }
            if (c->f11C && !(rec->f28 & 0x80000000) && (e->fB0 & (1 << ((u8 *)c->f11C)[0x202]))) {
                continue;
            }
            if (!func_0016AA40(c, &e->f30, &e->f40, &pos, e->f78, e->f80)) {
                continue;
            }
            r = 0;
            if (c->f11C) {
                e->fB0 |= 1 << ((u8 *)c->f11C)[0x202];
            }
            if (o && o->f118 == 0x3C && o->m.fAC) {
                p = o->m.fAC;
            } else {
                p = o;
            }
            if (c->f118 == 0x3C) {
                q = c->m.fAC;
            } else {
                q = c;
            }
            if (!q) {
                continue;
            }
            if (e->f70->f30 & 0x100000) {
                if (q->f154 == e->f96 && (!p || e->f96 == q->f154)) {
                    func_0016A1A0(q, i);
                }
            } else if (e->f70->f30 & 0x400000) {
                if (p && q->f154 == e->f96 && e->f96 == q->f154 && q->f14E >= 2) {
                    func_0016A420(q, i);
                    func_0016A690(p);
                }
            } else if (q->f154 != e->f96 && !q->b19F_5) {
                r = func_00169C30(q, p, (int)rec, &pos, &t, i);
                if (p) {
                    func_00169A70(p, q, (int)rec, r, &pos);
                    func_002DCFC0(q, p, (Atk *)rec, e->f70->f34);
                }
            }
            q->b19F_5 = 1;
            e->fA4 = 0;
            if (r && p) {
                if (p->f14E < 2 && (e->f70->f30 & 0x2000)) {
                    func_001D7A10(q, p);
                } else if (e->f70->f30 & 0x1000) {
                    func_001D7B50(q, p);
                }
            }
            if ((e->f70->f30 & 0x40000) && func_0029D9C0(q)) {
                vu0Normalize(&e->f10, &q->f70);
                e->f88 = c;
                if (c) {
                    e->f96 = c->f154;
                } else {
                    e->f96 = 3;
                }
                continue;
            }
            if (p && func_0029D6D0(p, (Atk *)rec)) {
                continue;
            }
            if (e->f70->f30 & 0x20) {
                continue;
            }
            if (p && (e->f70->f30 & 0x40) && q->f154 == p->f154) {
                continue;
            }
            if ((e->f70->f30 & 0x10000000) && e->fA8 <= 10) {
                continue;
            }
            if (e->f70->f30 & 0x400) {
                mm_restart(e, e->f88, &MM_FXT[e->f70->f43]);
            } else {
                func_001B4A30((Eff *)e);
            }
            break;
        }
        if ((D_004E2F70[0] & 8) && e->b8C_0 && o && o->f14E < 2) {
            h.f0 = &e->f40;
            h.f4 = &e->f30;
            h.f8 = o;
            h.fC = e->f78;
            h.f10 = e->f80;
            if (func_001FAEF0((SecHit *)&h, (int)rec)) {
                if (e->f70->f30 & 0x400) {
                    mm_restart(e, e->f88, &MM_FXT[e->f70->f43]);
                } else {
                    func_001B4A30((Eff *)e);
                }
            }
        }
    }
}
