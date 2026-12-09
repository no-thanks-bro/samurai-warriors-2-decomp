/* tu_00211C00: staging file (batch 159), written from scratch. The file map's row
   0x211C00-0x212E40 (8 functions); boundary: docs/notes/batch159.md, "Unit boundary".

   The floor-height tests of a point against the stage objects (Obj70, SPR 0x1D0): for every
   object of the grid cells around the point (func_00194A50 lists, seen-bits in OBJ_SEEN)
   whose kind matches, the point is tested against the object's box (SPR 0x1D4, 0x20 bytes
   each; a flat top) or against each shape box of its record (func_002081F0 entries,
   func_00210670 boxes each, func_00210690 their kinds: 4 = flat, 0..3 = a ramp turned k
   quarter turns). func_002121D0 lands the hit record T211Hit (SecretsScene.c's HitObj) on the
   highest floor below it; func_002126F0 / func_00212BE0 return the lowest floor height
   (SecretsScene.c's func_001FA700 / func_001FA740).

   No data of its own (no .rodata / .data / .bss; tools/rodata_range.py --staging). */

#include "common.h"
#include "types.h"          /* Obj70, ObjNode, QVec, Rec2081F0, D_004E2F70, func_002081B0 / 81F0 / 82B0, func_00118920 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector, vu0Normalize */
#include "ObjAction.h"      /* OBJ_SEEN */

/* ---- types ---- */

/* a box: min a, max b (0x20; the object boxes at SPR 0x1D4, the record's shape boxes) */
typedef struct {
    QVec a;             /* 0x00 min */
    QVec b;             /* 0x10 max */
} T211Box;

/* the floor test record (SecretsScene.c HitObj, 0x40) */
typedef struct {
    QVec *f0;           /* 0x00 the point */
    u8 f4;              /* 0x04 byte 6 of the floor object's record */
    u8 f5;              /* 0x05 */
    u8 pad6[0xA];
    f32 f10;            /* 0x10 floor height (mode bit 1) */
    f32 f14;            /* 0x14 floor height (mode bit 2) */
    u8 b18 : 1;         /* 0x18 bit 0: a floor was found */
    u8 : 7;
    u8 pad19[0x17];
    QVec f30;           /* 0x30 the floor's normal */
} T211Hit;

/* an entry of the object record (types.h Rec2081F0 e[], func_002082B0 = next): id first,
   the turn (0..3) of its shape boxes at 8 */
typedef struct {
    u16 id;             /* 0x00 */
    u8 pad2[6];
    u8 f8;              /* 0x08 */
} T211Ent;

/* ---- functions of other units ---- */

void *func_00194A50(QVec *v, int m);                    /* Stage.c: the object list around v */
u32 func_00210670(int id);                              /* tu_00210220 (asm): number of shape boxes */
u8 *func_00210690(int id);                              /* tu_00210220 (asm): their kinds */
int func_00208310(T211Ent *e, u8 v);                    /* tu_002081B0 (asm); compared unmasked */
int func_00208340(T211Ent *e, u8 v);                    /* tu_002081B0 (asm) */

/* ---- helpers ---- */

#define T211_OBJ(n) (&SPR(Obj70 *, 0x1D0)[n])
#define T211_BOX(o) (&SPR(T211Box *, 0x1D4)[(o)->f56])
#define T211_E0(r) ((T211Ent *)(r)->e)  /* the record's first entry */
#define T211_UP ((QVec *)0x70000130)    /* the normal of a flat floor */

/* the entry after e */
static inline T211Ent *t211_next(T211Ent *e) {
    return (T211Ent *)func_002082B0(&e->id);
}

/* EE min.s */
static inline f32 t211_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* the object takes part in the test: kind bits m, not switched off, not hidden */
static inline int t211_ok(Obj70 *o, int m) {
    if (!(o->f64 & m)) {
        return 0;
    }
    if ((D_004E2F70[0] & 0x100000) && func_002081B0(o->f54, 4) == 1) {
        return 0;
    }
    if (o->f69 & 4) {
        return 0;
    }
    return 1;
}

/* p inside b (x / z) with a margin of 0.1 */
static inline int t211_on(QVec *p, T211Box *b) {
    return 0.1f + b->b.x > p->x && 0.1f + b->b.z > p->z && p->x > b->a.x - 0.1f && p->z > b->a.z - 0.1f;
}

/* the height of flat box b at p, 0 when p is not over it */
static inline f32 t211_top(QVec *p, T211Box *b) {
    if (t211_on(p, b)) {
        return b->a.y;
    }
    return 0.0f;
}

/* a flat floor at height y */
static inline int t211_flat(T211Hit *h, f32 y, u8 m) {
    if (y < h->f10) {
        if (m & 1) {
            h->f10 = y;
            h->b18 = 1;
            vu0CopyVector(&h->f30, T211_UP);
        }
        if (m & 2) {
            h->f14 = y;
            return 1;
        }
    }
    return 0;
}

/* ---- functions ---- */

/* the height of ramp b (turned k quarter turns) at p */
//@ func_00211C00 0x211c00
static f32 func_00211C00(T211Box *b, int k, QVec *p) {
    f32 hy = b->b.y - b->a.y;
    f32 t;
    f32 d;
    if (k == 0) {
        d = b->a.x - b->b.x;
        t = (b->b.x - p->x) / d;
    } else if (k == 1) {
        d = b->a.z - b->b.z;
        t = (b->b.z - p->z) / d;
    } else if (k == 2) {
        d = b->a.x - b->b.x;
        t = (p->x - b->a.x) / d;
    } else {
        d = b->a.z - b->b.z;
        t = (p->z - b->a.z) / d;
    }
    return b->b.y + t * hy;
}

/* land h on ramp b */
//@ func_00211CD0 0x211cd0
static int func_00211CD0(T211Hit *h, T211Box *b, int k, u8 m) {
    QVec n;
    f32 hy = b->b.y - b->a.y;
    f32 t;
    f32 y;
    f32 d;
    if (k == 0) {
        d = b->a.x - b->b.x;
        t = (b->b.x - h->f0->x) / d;
        n.x = hy;
        n.y = b->a.x - b->b.x;
        n.z = 0.0f;
        n.w = 1.0f;
    } else if (k == 1) {
        d = b->a.z - b->b.z;
        t = (b->b.z - h->f0->z) / d;
        n.x = 0.0f;
        n.y = b->a.x - b->b.x;     /* x in the original too */
        n.z = hy;
        n.w = 1.0f;
    } else if (k == 2) {
        d = b->a.x - b->b.x;
        t = (h->f0->x - b->a.x) / d;
        n.x = -hy;
        n.y = b->a.x - b->b.x;
        n.z = 0.0f;
        n.w = 1.0f;
    } else {
        d = b->a.z - b->b.z;
        t = (h->f0->z - b->a.z) / d;
        n.x = 0.0f;
        n.y = b->a.x - b->b.x;     /* x in the original too */
        n.z = -hy;
        n.w = 1.0f;
    }
    y = b->b.y + t * hy;
    if (y < h->f10) {
        if (m & 1) {
            h->f10 = y;
            h->b18 = 1;
            vu0Normalize(&h->f30, &n);
        }
        if (m & 2) {
            h->f14 = y;
            return 1;
        }
    }
    return 0;
}

/* land h on the shape boxes of object o */
//@ func_00211EC0 0x211ec0
static void func_00211EC0(T211Hit *h, Obj70 *o) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    T211Box *b = T211_BOX(o);
    u32 mask = o->f5C;
    u8 f = o->f64;
    u8 k0 = func_002081B0(id, 0);
    u32 n;              /* n, m, j before e: e s1, j s2, m s3 */
    u8 m;
    u32 j;
    T211Ent *e;
    u32 i;
    u8 k;
    int ok;
    u8 *q;
    e = T211_E0(r);
    for (i = 0; i < r->f4; i++, e = t211_next(e)) {
        if (mask & (1 << i)) {
            n = func_00210670(e->id);
            m = f & 2;
            if ((f & 1) && func_00208310(e, k0) == 1) {
                m |= 1;
            }
            if ((u8)m == 0) {   /* the andi copy that the flat test's first use reads */
                b += n;
            } else {
                for (j = 0; j < n; j++, b++) {
                    if (t211_on(h->f0, b)) {
                        q = func_00210690(e->id);
                        k = q[j];
                        if (k == 4) {
                            ok = t211_flat(h, b->a.y, m);
                        } else {
                            ok = func_00211CD0(h, b, (k + o->f5B + e->f8) % 4, m);
                        }
                        if (ok) {
                            h->f4 = func_002081B0(o->f54, 6);
                        }
                    }
                }
            }
        }
    }
}

//@ func_002121D0 0x2121d0
void func_002121D0(T211Hit *h) {
    ObjNode *n;
    Obj70 *o;
    u8 f;
    func_00118920(OBJ_SEEN, 0x50);
    for (n = func_00194A50(h->f0, 3); n; n = n->next) {
        u32 id = n->id;
        u8 *bp = OBJ_SEEN + (id >> 3);
        u8 bit = 1 << (id & 7);
        if (!(bit & *bp)) {
            *bp |= bit;
            o = T211_OBJ(id);
            if (t211_ok(o, 3)) {
                f = o->f64;
                if (f & 4) {
                    QVec *p = h->f0;            /* before b: p a1, b v1 */
                    T211Box *b = T211_BOX(o);
                    if (t211_flat(h, t211_top(p, b), f)) {
                        h->f4 = func_002081B0(o->f54, 6);
                    }
                } else {
                    func_00211EC0(h, o);
                }
            }
        }
    }
}

/* the lowest floor of object o's shape boxes at p */
//@ func_002124A0 0x2124a0
static f32 func_002124A0(Obj70 *o, QVec *p) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    T211Box *b = T211_BOX(o);
    u32 mask = o->f5C;
    f32 y = 0.0f;
    u8 k0 = func_002081B0(id, 0);
    T211Ent *e;
    u32 i;
    u32 n;
    u8 *q;
    u32 j;
    u8 k;
    e = T211_E0(r);
    for (i = 0; i < r->f4; i++, e = t211_next(e)) {
        if (mask & (1 << i)) {
            n = func_00210670(e->id);
            if (func_00208310(e, k0) != 1) {
                b += n;
            } else {
                q = func_00210690(e->id);
                for (j = 0; j < n; j++, b++) {
                    if (t211_on(p, b)) {
                        k = q[j];
                        if (k == 4) {
                            y = t211_min(y, b->a.y);
                        } else {
                            y = t211_min(y, func_00211C00(b, (k + o->f5B + e->f8) % 4, p));
                        }
                    }
                }
            }
        }
    }
    return y;
}

//@ func_002126F0 0x2126f0
f32 func_002126F0(QVec *p) {
    ObjNode *n;
    Obj70 *o;
    T211Box *b;
    f32 y = 0.0f;
    func_00118920(OBJ_SEEN, 0x50);
    for (n = func_00194A50(p, 1); n; n = n->next) {
        u32 id = n->id;
        u8 *bp = OBJ_SEEN + (id >> 3);
        u8 bit = 1 << (id & 7);
        if (!(bit & *bp)) {
            *bp |= bit;
            o = T211_OBJ(id);
            if (t211_ok(o, 1)) {
                if (o->f64 & 4) {
                    b = T211_BOX(o);
                    y = t211_min(y, t211_top(p, b));
                } else {
                    y = t211_min(y, func_002124A0(o, p));
                }
            }
        }
    }
    return y;
}

/* as func_002124A0, for the entries that also pass record byte 2's test */
//@ func_00212950 0x212950
static f32 func_00212950(Obj70 *o, QVec *p) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    u32 mask = o->f5C;
    T211Box *b = T211_BOX(o);
    f32 y = 0.0f;
    u8 k0 = func_002081B0(id, 0);
    u8 k1 = func_002081B0(id, 2);
    T211Ent *e;
    u32 i;
    u32 n;
    u8 *q;
    u32 j;
    u8 k;
    e = T211_E0(r);
    for (i = 0; i < r->f4; i++, e = t211_next(e)) {
        if (mask & (1 << i)) {
            n = func_00210670(e->id);
            if (func_00208310(e, k0) != 1) {
                b += n;
            } else if (func_00208340(e, k1) != 1) {
                b += n;
            } else {
                q = func_00210690(e->id);
                for (j = 0; j < n; j++, b++) {
                    if (t211_on(p, b)) {
                        k = q[j];
                        if (k == 4) {
                            y = t211_min(y, b->a.y);
                        } else {
                            y = t211_min(y, func_00211C00(b, (k + o->f5B + e->f8) % 4, p));
                        }
                    }
                }
            }
        }
    }
    return y;
}

//@ func_00212BE0 0x212be0
f32 func_00212BE0(QVec *p) {
    ObjNode *n;
    Obj70 *o;
    T211Box *b;
    f32 y = 0.0f;
    func_00118920(OBJ_SEEN, 0x50);
    for (n = func_00194A50(p, 0x40); n; n = n->next) {
        u32 id = n->id;
        u8 *bp = OBJ_SEEN + (id >> 3);
        u8 bit = 1 << (id & 7);
        if (!(bit & *bp)) {
            *bp |= bit;
            o = T211_OBJ(id);
            if (t211_ok(o, 0x40)) {
                if (o->f64 & 4) {
                    b = T211_BOX(o);
                    y = t211_min(y, t211_top(p, b));
                } else {
                    y = t211_min(y, func_00212950(o, p));
                }
            }
        }
    }
    return y;
}
