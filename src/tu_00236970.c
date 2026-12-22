#include "common.h"
#include "vu0.h"

#include "types.h"
#include "Field.h"     /* StageHdr, FldInfo, FldCell (the stage cell grid) */
#include "macros.h"    /* MIN / MAX */
#include "tu_0018C480.h" /* func_0018C7C0 / func_0018C8C0 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { f32 x, y; } __attribute__((aligned(8))) XY8;   /* ld/sd copy */

/* flag byte of a cell entry (entry + 0xC, four of them): kind in the low nibble, bit 7 = used */
typedef struct {
    u8 kind : 4;
    u8 b4 : 3;
    u8 on : 1;
} TuFlag;

/* list node: a 16-byte entry of a cell (FldCell f4 + i * 16) */
typedef struct TuNode {
    struct TuNode *next;    /* 0x0 */
    u8 *e;                  /* 0x4 */
    f32 d;                  /* 0x8 distance (func_00239460) */
    int st;                 /* 0xC 3 / 0 */
} TuNode;

/* the entries of one cell as a node list (0x90) */
typedef struct {
    FldCell *c;             /* 0x00 */
    TuNode *head;           /* 0x04 */
    int ok;                 /* 0x08 list built */
    int fC;
    TuNode n[8];            /* 0x10 */
} TuSet;

/* 16-byte record, linked through f0 (func_00236D10) */
typedef struct TuLink {
    struct TuLink *next;    /* 0x0 */
    TuSet *a;               /* 0x4 */
    TuSet *b;               /* 0x8 */
    int c;                  /* 0xC */
} TuLink;

/* a cost edge between a node of l->a and a node of l->b (TuPath e[], func_00236D20) */
typedef struct TuEdge {
    struct TuEdge *next;    /* 0x0 sorted list (func_00236970) */
    TuLink *l;              /* 0x4 */
    f32 d;                  /* 0x8 cost */
    u8 a;                   /* 0xC node index in l->a */
    u8 b;                   /* 0xD node index in l->b */
    u8 c;                   /* 0xE l->c */
    u8 padF;
} TuEdge;

/* the path object of func_002374F0: the stage, a list of links and six node sets (0xBD0; on
   the stack of func_00238E80 / func_002391A0) */
typedef struct {
    StageHdr *h;            /* 0x00 */
    int f4;                 /* 0x04 edges used */
    TuLink *links;          /* 0x08 list head */
    TuEdge *fC;             /* 0x0C edge list */
    XY8 from;               /* 0x10 */
    XY8 to;                 /* 0x18 */
    u8 *f20;                /* 0x20 the first entry of set 0 that reaches set 3 (func_00236FA0) */
    TuLink *f24;            /* 0x24 its link */
    u8 pad28[0x30 - 0x28];
    TuLink l[4];            /* 0x30 */
    TuSet s[6];             /* 0x70 */
    TuEdge e[128];          /* 0x3D0 */
} TuPath;

/* a 16-byte entry of a cell (FldCell f4): a point, its cell, four flag bytes */
typedef struct {
    XY8 pos;                /* 0x0 */
    u16 cell;               /* 0x8 (x, z bytes) */
    u8 padA[2];
    TuFlag fl[4];           /* 0xC */
} TuEnt;

/* a byte of the h->fF4 blocks (0x80 per entry: [k * 8 + m]) */
typedef struct {
    u8 on : 1;
    u8 j : 3;               /* flag byte of the entry to follow */
    u8 w : 4;               /* cost */
} TuBlk;

/* the neighbour test k and the entry index m of a route step */
typedef struct {
    u8 k : 4;
    u8 m : 4;
} TuSel;

/* a route (0x20; the first part of TuNav, copied whole by func_00239DD0) */
typedef struct {
    XY8 pos;                /* 0x00 the point to walk to */
    union {
        u16 cell;           /* 0x08 its cell (x, z bytes) */
        u8 c[2];            /* (func_00237EE0 writes the bytes) */
    };
    u8 fA;                  /* 0x0A FldQ.f0 */
    TuSel sel;              /* 0x0B */
    u8 *cur;                /* 0x0C current entry (TuEnt) */
    u8 *goal;               /* 0x10 */
    u8 *next;               /* 0x14 */
    union {
        u8 f18;             /* 0x18 bit 0: the goal is not an entry (func_00237EE0) */
        struct { u8 b0 : 1; u8 rest : 7; } f18b;
    };
    u8 pad19[0x20 - 0x19];
} TuRoute;

/* the walker of tu_0020A1F0.c's func_00210220 (func_00239890 / func_00239920 / func_00239DD0) */
typedef struct {
    TuRoute r;              /* 0x00 */
    f32 f20;                /* 0x20 */
    f32 f24;                /* 0x24 */
    XY8 start;              /* 0x28 x == 0: none */
} TuNav;

/* the step out of func_002394F0 */
typedef struct {
    u8 *e;                  /* 0x0 */
    u16 cell;               /* 0x4 (not written by func_002394F0) */
    u8 m;                   /* 0x6 */
} TuStep;

/* the ray of func_0018D8E0 (Field.c, asm) */
typedef struct {
    XY8 *a;                 /* 0x0 */
    XY8 *b;                 /* 0x4 */
    int mode;               /* 0x8 */
    f32 r;                  /* 0xC */
} TuRay;

/* a neighbour test of D_0037C460 (11 x {fn, arg}) */
typedef struct {
    int (*fn)(StageHdr *h, u8 *a, u8 *b, int arg);
    int arg;
} TuFn;

/* loop counter of the 2-pass loops: an enum keeps the original's constant-init guard
   (slti / beqz before the first pass; batch 97) */
typedef enum { TU_E0 } TuE;

extern const u8 D_003775E0[];   /* .rodata bit masks (Field.c); const lets func_00238A50 hoist its
                                   load out of the whole loop (batch 111, all functions unchanged) */
extern int D_0037C410[];        /* per direction */
extern int D_0037C150[][16];    /* [direction][k] next direction, 0..10 */
int func_0018F590(StageHdr *h, FldQ *q, u16 *to, int *k);     /* Field.c */
/* func_0018FB60: Field.h; func_0018C7C0 / func_0018C8C0: tu_0018C480.h (batch 113) */

/* a cell's 16-byte entries (FldCell f4) read as word 1 of the cell: the original keeps &c->f4
   in a register across a loop and reloads through it - only an array-index form does that
   (c->f4 folds the offset into the load; batch 103, func_00236B30) */
#define TU_ENTS(c) (((u8 **)(c))[1])

extern TuFn D_0037C460[11];     /* .rodata the 11 neighbour tests (Field.c 0x18DE30 / 0x18F590 too) */
f32 func_0018C890(XY8 *a, XY8 *b);              /* tu_0018C480.c (V2 *): distance */
int func_0018D8E0(StageHdr *h, TuRay *q);       /* Field.c */
int func_0018F8A0(StageHdr *h, FldQ *q);        /* Field.c */

static f32 func_00239460(XY8 *a, XY8 *b);
/* this unit */
static TuNode *func_00236970(TuNode *head, int (*cmp)(TuNode *, TuNode *));
static void func_00236C40(TuSet *s, XY8 *to);
static void func_00236D20(TuPath *p, TuLink *l);
static int func_002374F0(TuPath *p, FldQ *src, u16 *to, int dir);
static int func_00237A90(TuPath *p, TuRoute *r);     /* C since batch 115 (global: called by func_002391A0) */
static int func_00237EE0(TuPath *p, TuRoute *r);     /* C since batch 115 (global: two same-unit callers) */
void func_00238780(StageHdr *h, int idx);
static int func_00238E80(StageHdr *h, TuRoute *r, XY8 *from, XY8 *to);
static int func_002391A0(StageHdr *h, TuRoute *r, XY8 *out);
static int func_002394F0(StageHdr *h, u8 *e, TuSel *sel, TuStep *out);

/* sorts a node list (a recursive quicksort on the links; cmp < 0 goes in front of the pivot) */
//@ func_00236970 0x236970
static TuNode *func_00236970(TuNode *const head, int (*cmp)(TuNode *, TuNode *)) {
    TuNode *lo;
    TuNode *hi;
    TuNode *p;
    TuNode *next;
    TuNode **q;
    TuNode *pivot;
    pivot = head;
    if (head == NULL) {
        return NULL;
    }
    lo = NULL;
    hi = NULL;
    p = pivot->next;
    while (p != NULL) {
        next = p->next;
        if (cmp(p, pivot) < 0) {
            q = &lo;
        } else {
            q = &hi;
        }
        p->next = *q;
        *q = p;
        p = next;
    }
    lo = func_00236970(lo, cmp);
    hi = func_00236970(hi, cmp);
    if (lo == NULL) {
        lo = pivot;
    } else {
        for (p = lo; p->next != NULL; p = p->next) {
        }
        p->next = pivot;
    }
    pivot->next = hi;
    return lo;
}

//@ func_00236A80 0x236A80
int func_00236A80(TuNode *a, TuNode *b) {
    if (a->d < b->d) {
        return -1;
    }
    if (a->d == b->d) {
        return 0;
    }
    return 1;
}

//@ func_00236AC0 0x236AC0
static void func_00236AC0(TuNode *n, u8 *e) {
    n->e = e;
    n->d = 0.0f;
    n->st = 3;
}

//@ func_00236AE0 0x236AE0
static void func_00236AE0(TuNode *n, u8 *e, XY8 *to) {
    n->e = e;
    n->d = func_00239460((XY8 *)e, to);
    n->st = 0;
}

//@ func_00236B20 0x236B20
static void func_00236B20(TuSet *s, FldCell *c) {
    s->c = c;
    s->ok = 0;
}

/* the entries of c with a used flag of this kind (0 = any) */
//@ func_00236B30 0x236B30
static void func_00236B30(TuSet *s, FldCell *c, int kind) {
    u32 i;      /* declared before tail: i t6, tail t5 */
    TuNode **tail;
    TuNode *n;
    u32 cnt;
    s->c = c;
    s->ok = 1;
    tail = &s->head;
    n = s->n;
    cnt = c->f0->f1D;
    for (i = 0; i < cnt; i++) {
        u8 *e = TU_ENTS(c) + i * 16;
        u32 j;
        int found = 0;
        for (j = 0; j < 4; j++) {
            TuFlag *f = (TuFlag *)(e + j + 0xC);
            if (!f->on) {
                break;
            }
            if (kind == 0 || kind == f->kind) {
                found = 1;
                break;
            }
        }
        if (found) {
            func_00236AC0(n, e);
            *tail = n;
            tail = &n->next;
            n++;
        }
    }
    *tail = NULL;
}

//@ func_00236C00 0x236C00
static void func_00236C00(TuSet *s, FldCell *c, u8 *e) {
    TuNode *n = s->n;
    s->c = c;
    s->ok = 1;
    func_00236AC0(n, e);
    n->next = NULL;
    s->head = n;
}

/* func_00236C40 (tu_00236970, 0xD0) - MATCH, batch 288 Part C (study): the entry pointer as a two-definition local e, e = s->c->f4; e += i * 16; before p = &s->n[i] (tools/regwhatif.py: the node IV s + i * 16 (r38) after the offset IV i * 16 (r39) - with e not forward-substituted the offset IV is made first). A single-definition e (block or function scope, before p) changes nothing; e = e + i * 16 matches too, every place of the declarations of e / p.  Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants staging/fixes/tu_00236970__func_00236C40.c */

//@ func_00236C40 0x236c40
static void func_00236C40(TuSet *s, XY8 *to) {
    if (s->ok == 0 && s->c != NULL) {
        u8 *e;
        u32 i;
        u32 n;
        TuNode **tail;
        
        
        tail = &s->head;
        n = s->c->f0->f1D;
        for (i = 0; i < n; i++) {
            TuNode *p;
            e = s->c->f4;
            e += i * 16;
            p = &s->n[i];
            func_00236AE0(p, e, to);
            *tail = p;
            tail = &p->next;
        }
        *tail = NULL;
        s->ok = 1;
    }
}

//@ func_00236D10 0x236D10
static void func_00236D10(TuLink *l, TuSet *a, TuSet *b, int c) {
    l->a = a;
    l->b = b;
    l->c = c;
}

/* the edges of link l: one TuEdge per node pair (na of l->a, nb of l->b) whose h->fF4 block is on; nodes tested and blocked are unlinked, at most 9 per side */
//@ func_00236D20 0x236D20
static void func_00236D20(TuPath *p, TuLink *l)
{
    StageHdr *h;
    FldCell *ca;
    TuNode *an;
    TuNode *na;
    TuNode *nb;
    TuNode *bn;
    int k;
    FldCell *cb;
    TuNode **pb;
    u32 i;

    func_00236C40(l->a, &p->from);
    func_00236C40(l->b, &p->to);
    i = 0;
    h = p->h;
    k = l->c;
    an = l->a->n;
    ca = l->a->c;
    bn = l->b->n;
    cb = l->b->c;
    nb = l->b->head;
    pb = &l->b->head;
    for (; nb != NULL; i++) {
        if (i >= 9) {
            return;
        }
        if ((nb->st & 1) && !(nb->st & 2)) {
            nb = nb->next;
            *pb = nb;
        } else {
            u8 mb = (nb->e - TU_ENTS(cb)) / 16;
            u32 mn = ca->f20[k][mb];
            f32 nd = nb->d;
            TuNode **pa = &l->a->head;
            u32 j = 0;
            na = *pa;
            for (; na != NULL; j++) {
                TuBlk *b;
                if (j >= 9) {
                    return;
                }
                if ((na->st & 1) && !(na->st & 2)) {
                    na = na->next;
                    *pa = na;
                    continue;
                }
                b = (TuBlk *)((u8 *)h->fF4 + ((na->e - h->f5C) / 16) * 0x80 + k * 8 + mb);
                if (b->on) {
                    TuEdge *ed = &p->e[p->f4++]; ed->l = l; ed->c = k; ed->a = na - an; ed->b = nb - bn; 
                    ed->d = nd + (na->d + 2000.0f * (f32)(mn + b->w));
                    ed->next = p->fC;
                    p->fC = ed;
                }
                pa = &na->next;
                na = na->next;
            }
            pb = &nb->next;
            nb = nb->next;
        }
    }
}

/* test edge e: the start sees its l->a node, its l->b node sees the goal (st bit 0 = tested,
   bit 1 = clear) */
//@ func_00236FA0 0x236FA0
static int func_00236FA0(TuPath *p, TuEdge *e)
{
    StageHdr *h = p->h;
    TuLink *l = e->l;
    TuNode *na = &l->a->n[e->a];
    TuNode *nb = &l->b->n[e->b];
    int st = na->st;

    if (!(st & 1)) {
        TuRay q;
        XY8 t;
        *(u64 *)&t = *(u64 *)na->e;
        q.a = &p->from;
        q.b = &t;
        q.mode = 0;
        if (func_0018D8E0(h, &q)) {
            st = 2;
        }
        na->st = st | 1;
    }
    if (st & 2) {
        st = nb->st;
        if (p->f20 == NULL && l->b == &p->s[3]) {
            p->f20 = na->e;
            p->f24 = l;
        }
        if (!(st & 1)) {
            TuRay q2;
            XY8 t2;
            *(u64 *)&t2 = *(u64 *)nb->e;
            q2.a = &t2;
            q2.b = &p->to;
            q2.mode = 3;
            q2.r = 500.0f;
            if (func_0018D8E0(h, &q2)) {
                st = 2;
            }
            nb->st = st | 1;
        }
        return (st & 2) != 0;
    }
    return 0;
}

/* the entry of c nearest to the point */
//@ func_00237100 0x237100
static u8 *func_00237100(FldCell *c, XY8 *to)
{
    u8 *best = NULL;
    u32 i = 0;
    f32 bd = 0.0f;
    u32 n = c->f0->f1D;

    for (; i < n; i++) {
        u8 *e = TU_ENTS(c) + i * 16;
        XY8 t;
        f32 d;
        *(u64 *)&t = *(u64 *)e;   /* the XY8 copy as u64 sets a0 before a1 (98.0% as `t = *(XY8 *)e`) */
        d = func_0018C890(to, &t);
        if (best == NULL || !(bd <= d)) {
            best = e;
            bd = d;
        }
    }
    return best;
}

/* start and goal in one cell */
//@ func_002371D0 0x2371D0
static void func_002371D0(TuPath *p, u8 *cell)
{
    FldCell *c = fld_cell(p->h, cell);

    func_00236B20(&p->s[0], c);
    func_00236B20(&p->s[3], c);
    func_00236D10(&p->l[0], &p->s[0], &p->s[3], 0);
    p->links = NULL;
    p->fC = NULL;
    func_00236D20(p, &p->l[0]);
    p->fC = (TuEdge *)func_00236970((TuNode *)p->fC, func_00236A80);
}

/* start and goal in neighbouring cells (test k) */
//@ func_002372A0 0x2372A0
static void func_002372A0(TuPath *p, FldQ *q, int k)
{
    FldCell *a = fld_cell(p->h, (u8 *)&q->a);
    FldCell *b = fld_cell(p->h, (u8 *)&q->b);

    func_00236B20(&p->s[0], a);
    func_00236B20(&p->s[1], b);
    func_00236B20(&p->s[2], a);
    func_00236B20(&p->s[3], b);
    func_00236D10(&p->l[0], &p->s[0], &p->s[2], 0);
    func_00236D10(&p->l[1], &p->s[1], &p->s[3], 0);
    func_00236D10(&p->l[2], &p->s[0], &p->s[3], k);
    p->links = &p->l[2];
    p->l[2].next = NULL;
    p->fC = NULL;
    func_00236D20(p, &p->l[0]);
    func_00236D20(p, &p->l[1]);
    p->fC = (TuEdge *)func_00236970((TuNode *)p->fC, func_00236A80);
}

/* the goal cell is unknown: the start cell's entries of this kind */
//@ func_00237420 0x237420
static void func_00237420(TuPath *p, u8 *cell, int kind)
{
    FldCell *c = fld_cell(p->h, cell);

    func_00236B20(&p->s[0], c);
    func_00236B30(&p->s[4], c, kind);
    func_00236D10(&p->l[0], &p->s[0], &p->s[4], 0);
    p->links = NULL;
    p->fC = NULL;
    func_00236D20(p, &p->l[0]);
    p->fC = (TuEdge *)func_00236970((TuNode *)p->fC, func_00236A80);
}

/* walks the stage cells from src->a towards src->b in two directions, then fills the node sets
   of p and links them */
//@ func_002374F0 0x2374f0
static int func_002374F0(TuPath *p, FldQ *src, u16 *to, int dir) {
    volatile int k[2];
    int d[2];
    int flags[2];
    FldQ q;
    u16 cells[2];
    u16 c[2];
    StageHdr *h;
    u16 goal;
    int done;
    u32 n;
    int ok;
    TuE i;
    int start;

    done = 0;
    n = 0;
    h = p->h;
    goal = src->b;
    start = *(u32 *)&dir;
    cells[0] = src->a;
    cells[1] = *to;
    q.f0 = src->f0;
    q.a = *to;
    flags[0] = 0;
    d[1] = 0;
    flags[1] = 0;
    d[0] = start;
    q.b = goal;
    ok = func_0018F590(h, &q, &c[0], (int *)&k[0]);
    while (ok) {
        FldCell *cur;
        int e;

        if (n > 0xFF) {
            return 0;
        }
        e = D_0037C410[start];
        cur = fld_cell(h, (u8 *)&q.a);
        if (e >= 0 && e < 8 && !(D_003775E0[0] & (e + (u8 *)cur)[0x18])) {
            ok = 0;
            break;
        }
        done = 1;
        for (i = 0; i < 2; i++) {
            if (flags[i] == 0) {
                int *dp = &d[i];
                int nd = D_0037C150[*dp][k[0]];

                if (nd >= 0 && nd < 0xB) {
                    done = 0;
                    if (c[0] != goal) {
                        *dp = nd;
                    }
                } else {
                    func_00236B30(&p->s[i + 4], cur, k[0]);
                    flags[i] = 1;
                }
            }
        }
        if (done || c[0] == goal) {
            break;
        }
        q.a = c[0];
        n++;
        ok = func_0018F590(h, &q, &c[0], (int *)&k[0]);
    }
    if (ok) {
        if (!done) {
            FldCell *a = fld_cell(h, (u8 *)&q.a);
            FldCell *b = fld_cell(h, (u8 *)&q.b);

            func_00236B20(&p->s[2], a);
            func_00236B20(&p->s[3], b);
        }
    } else {
        FldCell *cur;

        if (k[0] == 0) {
            return 0;
        }
        cur = fld_cell(h, (u8 *)&q.a);
        for (i = 0; i < 2; i++) {
            if (flags[i] == 0) {
                func_00236B30(&p->s[i + 4], cur, k[0]);
                flags[i] = 1;
            }
        }
    }
    {
        int j = 0;

        p->links = NULL;
        for (i = 0; i < 2; i++) {
            TuLink *l;

            func_00236B20(&p->s[i], fld_cell(h, (u8 *)&cells[i]));
            if (flags[i]) {
                l = &p->l[j++];
                l->next = p->links;
                p->links = l;
                func_00236D10(l, &p->s[i], &p->s[i + 4], d[i]);
            } else {
                l = &p->l[j++];
                l->next = p->links;
                p->links = l;
                func_00236D10(l, &p->s[i], &p->s[3], D_0037C150[d[i]][k[0]]);
                l = &p->l[j++];
                l->next = p->links;
                p->links = l;
                func_00236D10(l, &p->s[i], &p->s[2], d[i]);
            }
        }
    }
    p->fC = 0;
    return 1;
}

/* the path of r's walk from its entry towards r->cell (func_0018F590 steps, at most 0x100, the
   direction from D_0037C150): a blocked step ends it (sets 2 / 3 = the two cells), a direction
   that runs out the entries of that kind (set 4); links set 0 (the entry) to them. Batch 115:
   `volatile int k[2]` - the original reloads k at every use (no reload with a plain int k, the
   one open miss of the sibling func_002374F0); the sizes of start / c / k are the original's
   stack slots; `(e + (u8 *)cur)[0x18]` gives `addu e, cur`; r->fA read into an int before the
   start chain, stored after it (loads / registers in the original's order). */
//@ func_00237A90 0x237a90
static int func_00237A90(TuPath *p, TuRoute *r)
{
    u16 start[2];
    u16 c[2];
    volatile int k[2];
    FldQ q;
    StageHdr *h;
    u16 goal;
    int fa;
    int dir = 0;
    int stuck = 0;
    u32 n = 0;
    int ok;

    h = p->h;
    goal = r->cell;
    fa = r->fA;
    q.a = start[0] = ((TuEnt *)r->cur)->cell;
    q.f0 = fa;
    q.b = goal;
    ok = func_0018F590(h, &q, c, (int *)k);
    if (ok) {
        u8 mask = D_003775E0[0];

        for (;;) {
            FldCell *cur;
            int e;
            int nd;

            e = D_0037C410[dir];
            if (n > 0xFF) {
                return 0;
            }
            cur = fld_cell(h, (u8 *)&q.a);
            if (e >= 0 && e < 8 && !(mask & (e + (u8 *)cur)[0x18])) {
                ok = 0;
                break;
            }
            nd = D_0037C150[dir][k[0]];
            if (nd >= 0 && nd < 0xB) {
                if (c[0] != goal) {
                    dir = nd;
                }
            } else {
                func_00236B30(&p->s[4], cur, k[0]);
                stuck = 1;
                break;
            }
            if (c[0] == goal) {
                break;
            }
            q.a = c[0];
            n++;
            ok = func_0018F590(h, &q, c, (int *)k);
            if (!ok) {
                break;
            }
        }
    }
    if (!stuck) {
        if (ok) {
            FldCell *a = fld_cell(h, (u8 *)&q.a);
            FldCell *b = fld_cell(h, (u8 *)&q.b);

            func_00236B20(&p->s[2], a);
            func_00236B20(&p->s[3], b);
        } else {
            if (k[0] == 0) {
                return 0;
            }
            func_00236B30(&p->s[4], fld_cell(h, (u8 *)&q.a), k[0]);
            stuck = 1;
        }
    }
    p->links = NULL;
    func_00236C00(&p->s[0], fld_cell(h, (u8 *)start), r->cur);
    if (stuck) {
        p->l[0].next = p->links;
        p->links = &p->l[0];
        func_00236D10(&p->l[0], &p->s[0], &p->s[4], dir);
    } else {
        p->l[0].next = p->links;
        p->links = &p->l[0];
        func_00236D10(&p->l[0], &p->s[0], &p->s[3], D_0037C150[dir][k[0]]);
        p->l[1].next = p->links;
        p->links = &p->l[1];
        func_00236D10(&p->l[1], &p->s[0], &p->s[2], dir);
    }
    p->fC = NULL;
    return 1;
}

/* the route r from the sorted edges p->fC: the first edge whose nodes see the start and the
   goal (func_00236FA0), relinking up to 5 times through p->links; else towards the last link's
   first untested nodes (func_00237100 when none). The edge walk is `if (e) { i = 0; do .. }`:
   a for / while puts `i = 0` into the guard's delay slot (2 insns short); the bounds as
   `n > 4` / `i > 0x80` give the original's `sltiu at` (batch 115) */
//@ func_00237EE0 0x237ee0
static int func_00237EE0(TuPath *p, TuRoute *r)
{
    u32 n = 0;
    int found = 0;
    TuLink *l = NULL;
    TuEdge *e;
    u32 i;

    p->f20 = NULL;
    p->f24 = NULL;
    for (;;) {
        if (n > 4) {
            return 0;
        }
        e = p->fC;
        if (e != NULL) {
            i = 0;
            do {
                if (i > 0x80) {
                    return 0;
                }
                l = e->l;
                if (func_00236FA0(p, e)) {
                    u8 *ea = l->a->n[e->a].e;
                    u8 *eb = l->b->n[e->b].e;

                    found = 1;
                    r->f18b.b0 = 0;
                    r->cur = NULL;
                    r->next = ea;
                    if (ea == eb) {
                        r->goal = NULL;
                    } else {
                        r->goal = eb;
                        r->sel.k = e->c;
                        r->sel.m = (eb - TU_ENTS(l->b->c)) / 16;
                    }
                    r->c[0] = (int)p->to.x / 5000;
                    r->c[1] = (int)p->to.y / 5000;
                    r->pos = p->to;
                    break;
                }
                e = e->next;
                i++;
            } while (e != NULL);
        }
        if (found || p->links == NULL) {
            break;
        }
        p->f4 = 0;
        p->fC = NULL;
        l = p->links;
        func_00236D20(p, l);
        p->links = l->next;
        p->fC = (TuEdge *)func_00236970((TuNode *)p->fC, func_00236A80);
        n++;
    }
    if (!found && l != NULL) {
        TuNode *x;
        int far;

        r->cur = NULL;
        if (p->f20 == NULL) {
            TuSet *a = l->a;

            for (x = a->head; x != NULL; x = x->next) {
                if (x->st != 1) {
                    break;
                }
            }
            if (x == NULL) {
                r->next = func_00237100(a->c, &p->from);
            } else {
                r->next = x->e;
            }
            for (x = l->b->head; x != NULL; x = x->next) {
                if (x->st != 1) {
                    break;
                }
            }
        } else {
            r->next = p->f20;
            x = NULL;
            l = p->f24;
        }
        if (x == NULL) {
            r->goal = func_00237100(l->b->c, &p->to);
            far = 1;
        } else {
            r->goal = x->e;
            far = 0;
        }
        r->f18b.b0 = 0;
        if (r->next == r->goal) {
            r->goal = NULL;
            if (far) {
                r->f18b.b0 = 1;
            }
        } else {
            r->sel.k = l->c;
            r->sel.m = (r->goal - TU_ENTS(l->b->c)) / 16;
        }
        r->c[0] = (int)p->to.x / 5000;
        r->c[1] = (int)p->to.y / 5000;
        found = 1;
        r->pos = p->to;
    }
    return found;
}

//@ func_00238320 0x238320
static void func_00238320(TuRoute *r, XY8 *pos)
{
    r->cur = NULL;
    r->next = NULL;
    r->pos = *pos;
}

/* the first set bit of a 0x50-byte bit array (global: func_002384D0 keeps h in s0 across it) */
//@ func_00238340 0x238340
int func_00238340(u8 *bits, u32 *out)
{
    int n = 0;
    u32 i;

    for (i = 0; i < 0x50; i++) {
        u8 v = bits[i];
        if (v == 0) {
            n += 8;
            continue;
        }
        for (;;) {
            if ((v & 1) != 0) {
                *out = n;
                return 1;
            }
            v >>= 1;
            n++;
        }
    }
    return 0;
}

/* the next set bit after *cur (Field.c 0x1905D0) */
//@ func_002383B0 0x2383B0
int func_002383B0(u8 *bits, u32 *cur)
{
    u32 n = *cur + 1;
    u32 i;
    u8 v;
    u32 k;

    if (n >= 0x280) {
        return 0;
    }
    i = n >> 3;
    v = (u32)bits[i] >> (n & 7);
    k = 8 - (n & 7);
    for (;;) {
        if (v == 0) {
            n += k;
        } else {
            while (k != 0) {
                if ((v & 1) != 0) {
                    *cur = n;
                    return 1;
                }
                v >>= 1;
                n++;
            }
        }
        i++;
        if (i >= 0x50) {
            break;
        }
        v = bits[i];
        k = 8;
    }
    return 0;
}

/* (Field.c 0x18CF00) the per-neighbour minima of every record */
//@ func_00238470 0x238470
void func_00238470(StageHdr *h)
{
    u32 i;

    for (i = 0; i < h->f54; i++) {
        func_00238780(h, i);
    }
}

/* sets the bit of every stage record whose cell lies in the box around the cells a */
//@ func_002384D0 0x2384d0
void func_002384D0(StageHdr *h, u8 *a, u8 *b)
{
    u8 x0, z0, x1, z1;
    u8 pos[2];

    x0 = MAX(MAX(a[0], b[0]) - 1, 0);
    z0 = MAX(MAX(a[1], b[1]) - 1, 0);
    x1 = MIN(b[0], a[0]) + 1 > 0x1F ? 0x1F : MIN(b[0], a[0]) + 1;
    z1 = MIN(b[1], a[1]) + 1 > 0x1F ? 0x1F : MIN(b[1], a[1]) + 1;
    for (pos[1] = z0; pos[1] <= z1; pos[1]++) {
        for (pos[0] = x0; pos[0] <= x1; pos[0]++) {
            FldCell *c = fld_cell_u8(h, pos);
            if (c != NULL) {
                u32 r = (u8)(c - (FldCell *)h->f50);
                h->fA0[r >> 3] |= 1 << (r & 7);
            }
        }
    }
    if (func_00238340(h->fA0, &h->fF0)) {
        h->f56 |= 0x80;
    }
}

static void func_00238A50(StageHdr *h, u8 *ent, TuBlk (*blk)[8], u8 (*out)[8]);

/* the cost tables of the entries of stage record idx (func_00238A50), their minima per neighbour
   test k, and the costs above the minimum into the blocks of h->fF4 */
//@ func_00238780 0x238780
void func_00238780(StageHdr *h, int idx)
{
    FldCell *r = &((FldCell *)h->f50)[idx];
    u8 buf[8][16][8];
    u8 pos[4];
    u32 i;
    TuE k;

    for (i = 0; i < r->f0->f1D; i++) {
        u8 *e = TU_ENTS(r) + i * 16;

        func_00238A50(h, e, ((TuBlk (*)[16][8])h->fF4)[(e - h->f5C) / 16], buf[i]);
    }
    for (k = 0; k < 11; k++) {
        FldCell *c;
        TuFn *t = &D_0037C460[k];

        *(u16 *)pos = r->f0->f4;
        if (t->fn(h, pos, pos, t->arg) == 0) {
            c = NULL;
        } else {
            c = fld_cell(h, pos);
        }
        if (c != NULL) {
            u8 *mn = r->f20[k];
            u32 j;
            u32 m;

            for (j = 0; j < c->f0->f1D; j++) {
                u8 v = 0xFF;

                for (m = 0; m < r->f0->f1D; m++) {
                    if (buf[m][k][j] < v) {
                        v = buf[m][k][j];
                    }
                }
                mn[j] = v;
            }
            for (m = 0; m < r->f0->f1D; m++) {
                u8 *s = buf[m][k];
                TuBlk *b = ((TuBlk (*)[16][8])h->fF4)[r->f0->f1E + m][k];

                for (j = 0; j < ((FldInfo **)c)[0]->f1D; j++) {
                    b[j].w = s[j] - mn[j];
                }
            }
        }
    }
}

/* breadth-first fill of the 11 x 8 tables blk / out from the cell entry ent (queue q of
   neighbour / entry pairs) */
//@ func_00238A50 0x238a50
static void func_00238A50(StageHdr *h, u8 *ent, TuBlk (*blk)[8], u8 (*out)[8])
{
    u8 pos0[2];
    TuSel s0;
    u8 pos[2];
    TuSel s1;
    TuSel q[0x58];
    int tail;
    int head;
    u8 *e = ent;
    int k;
    FldCell *c;
    int m;
    u8 d;

    head = 0;
    k = tail = 0;
    func_00118BC0(blk, 0x80);
    func_00118950(out, 0x80, 0xFF);
    *(u16 *)pos0 = ((TuEnt *)e)->cell;
    c = fld_cell(h, pos0);
    m = (u8)((e - TU_ENTS(c)) / 16);
    s0.k = k;
    s0.m = m;
    *(u8 *)&q[tail++] = *(u8 *)&s0;
    blk[k][m].on = 1;
    out[k][m] = 0;
    for (; head != tail; head++) {
        TuEnt *ne;
        TuBlk *cb;
        u32 j;
        FldCell *n;
        TuFn *t;

        d = out[k][m];
        k = q[head].k;
        m = q[head].m;
        t = &D_0037C460[k];
        *(u16 *)pos = c->f0->f4;
        if (t->fn(h, pos, pos, t->arg) == 0) {
            n = NULL;
        } else {
            n = fld_cell(h, pos);
        }
        ne = &((TuEnt *)n->f4)[m];
        cb = &blk[k][m];
        for (j = 0; j < 4; j++) {
            TuFlag *f = &ne->fl[j];

            if (f->on) {
                int dir = D_0037C410[f->kind];

                if (dir < 0 || dir >= 8 || (D_003775E0[0] & n->f18[dir])) {
                    int nk = D_0037C150[k][f->kind];

                    if (nk >= 0 && nk < 11) {
                        u32 nm = f->b4;
                        u8 nd = d + 1;

                        if (nd < out[nk][nm]) {
                            TuBlk *b;
                            u8 jj;

                            out[nk][nm] = nd;
                            b = &blk[nk][nm];
                            b->on = 1;
                            if (head == 0) {
                                jj = j;
                            } else {
                                jj = cb->j;
                            }
                            b->j = jj;
                            s1.k = nk;
                            s1.m = nm;
                            q[tail++] = s1;
                        }
                    }
                }
            }
        }
    }
}

/* plan route r from .. to: straight when the goal is visible, else through the entries of one
   cell, of two neighbour cells (test k of func_0018F590) or of the start cell for test k */
//@ func_00238E80 0x238E80
static int func_00238E80(StageHdr *h, TuRoute *r, XY8 *from, XY8 *to)
{
    u8 cs[2]; u8 ct[2]; int kk; u16 res[2]; u16 tc;
    FldQ fq;
    TuPath path;

    cs[0] = (int)from->x / 5000;
    cs[1] = (int)from->y / 5000;
    ct[0] = (int)to->x / 5000; ct[1] = (int)to->y / 5000; tc = *(u16 *)ct; path.h = h; path.f4 = 0; path.from = *from; path.to = *to;
    if (*(u16 *)cs == tc) {
        TuRay q;
        q.a = from;
        q.b = to;
        q.mode = 1;
        q.r = 500.0f;
        if (func_0018D8E0(h, &q)) {
            func_00238320(r, to);
            return 1;
        }
        func_002371D0(&path, cs);
        return func_00237EE0(&path, r);
    }
    fq.f0 = r->fA;
    fq.a = *(u16 *)cs;
    fq.b = tc;
    if (func_0018F590(h, &fq, res, &kk)) {
        if (res[0] == tc) {
            TuRay q2;
            q2.a = from;
            q2.b = to;
            q2.mode = 1;
            q2.r = 500.0f;
            if (func_0018D8E0(h, &q2)) {
                func_00238320(r, to);
                return 1;
            }
            func_002372A0(&path, &fq, kk);
            return func_00237EE0(&path, r);
        }
        {
            FldCell *c = fld_cell(h, cs);
            int t = D_0037C410[kk];
            if (t < 0 || t >= 8 || (D_003775E0[0] & ((u8 *)c)[t + 0x18])) {
                return func_002374F0(&path, &fq, res, kk) && func_00237EE0(&path, r);
            }
            return 0;
        }
    }
    if (kk == 0) {
        return 0;
    }
    func_00237420(&path, cs, kk);
    return func_00237EE0(&path, r);
}

#pragma push
#pragma opt_dead_assignments off
/* one step along a route, from the current entry towards the point to walk to */
//@ func_002391A0 0x2391a0
static int func_002391A0(StageHdr *h, TuRoute *r, XY8 *out)
{
    u16 res[2];
    int k;
    u16 res2[2];
    FldQ q;
    FldQ q2;
    XY8 pt;
    TuStep st;
    TuPath path;
    u16 kind;
    u16 oc;
    u32 v;      /* st.cell, then the new r->cur */
    u8 *ne;

    if (r->cur == NULL) {
        if (r->next == NULL) {
            *out = r->pos;
            return 1;
        }
    } else {
        q.f0 = r->fA;
        q.a = ((TuEnt *)r->cur)->cell;
        q.b = r->cell;
        if (func_0018F590(h, &q, res, &k)) {
            if (q.a == r->cell || res[0] == r->cell) {
                pt = *(XY8 *)r->cur;
                if ((r->f18 & 1) && r->goal == NULL) {
                    goto direct;
                } else {
                    TuRay ray;
                    ray.a = &pt;
                    ray.b = &r->pos;
                    ray.mode = 1;
                    ray.r = 500.0f;
                    if (func_0018D8E0(h, &ray)) {
direct:
                        r->cur = NULL;
                        r->next = NULL;
                        *out = r->pos;
                        return 1;
                    }
                }
            }
        } else if (k == 0) {
            return 0;
        }
        q2.f0 = r->fA;
        q2.b = r->cell;
        q2.a = res[0];
        kind = func_0018F8A0(h, &q2);
        if (r->goal == NULL) {
            path.h = h;
            path.f4 = 0;
            path.to = r->pos;
            if (func_00237A90(&path, r) && func_00237EE0(&path, r)) {
                r->cur = r->next;
            } else {
                return 0;
            }
        } else {
            q.b = ((TuEnt *)r->goal)->cell;
            if (q.a != q.b) {
                if (!func_0018F590(h, &q, res2, &k) && k == 0) {
                    return 0;
                }
                q2.a = res2[0];
                if (kind != (u16)func_0018F8A0(h, &q2)) {
                    return 0;
                }
            }
        }
    }
    if (r->cur == NULL) {
        r->cur = r->next;
    } else {
        if (r->goal == NULL) {
            return 1;
        }
        if (!func_002394F0(h, r->cur, &r->sel, &st)) {
            return 0;
        }
        ne = st.e;
        oc = ((TuEnt *)r->cur)->cell;
        r->cur = ne;
        v = st.cell;
        if (oc != v || (v = (u32)r->cur, v == (u32)r->goal)) {
            r->goal = NULL;
            if (v) {    /* dead: keeps v one variable (v1) for both tests */
                v = 0;
            }
        }
    }
    *out = *(XY8 *)r->cur;
    return 1;
}
#pragma pop

//@ func_00239460 0x239460
static f32 func_00239460(XY8 *a, XY8 *b) {
    XY8 c = *a;
    Vec vb;
    Vec va;
    va.x = b->x;
    va.z = b->y;
    vb.x = c.x;
    vb.z = c.y;
    return vu0DistanceXZ(&va, &vb);
}

/* the next entry along sel from entry e */
//@ func_002394F0 0x2394F0
static int func_002394F0(StageHdr *h, u8 *e, TuSel *sel, TuStep *out)
{
    u8 cell[4];
    u8 pos[4];
    FldCell *c;
    FldCell *nc;
    u32 g;
    u32 r;
    TuBlk *b;
    TuFlag *f;
    TuFn *t;

    *(u16 *)cell = ((TuEnt *)e)->cell;
    c = fld_cell(h, cell);
    g = c->f0->f1E + (u8)((e - c->f4) / 16);
    r = (u8)(c - (FldCell *)h->f50);
    if ((h->fA0[r >> 3] >> (r & 7)) & 1) {
        return 0;
    }
    b = (TuBlk *)((u8 *)h->fF4 + g * 0x80 + sel->k * 8 + sel->m);
    if (!b->on) {
        return 0;
    }
    f = &((TuEnt *)e)->fl[b->j];
    t = &D_0037C460[f->kind];
    *(u16 *)pos = c->f0->f4;
    if (t->fn(h, pos, pos, t->arg) == 0) {
        nc = NULL;
    } else {
        nc = fld_cell(h, pos);
    }
    out->m = f->b4;
    out->e = nc->f4 + out->m * 16;
    return 1;
}

/* neighbour test 0: the same cell */
//@ func_00239710 0x239710
int func_00239710(StageHdr *h, u8 *a, u8 *b, int arg)
{
    *(u16 *)a = *(u16 *)b;
    return 1;
}

/* neighbour tests 1-8: the cell one step in direction k */
//@ func_00239720 0x239720
int func_00239720(StageHdr *h, u8 *a, u8 *b, int k)
{
    a[0] = b[0] + D_003772E0[k];
    a[1] = b[1] + D_00377300[k];
    return 1;
}

/* neighbour tests 9 / 10: the cell of the record the cell's info names (fA[k]) */
//@ func_00239770 0x239770
int func_00239770(StageHdr *h, u8 *a, u8 *b, int k)
{
    FldCell *c = fld_cell(h, b);
    FldCell *r;
    u8 i;

    if (c == NULL) {
        return 0;
    }
    i = c->f0->fA[k];
    if (i == 0xFF) {
        return 0;
    }
    r = fld_rec(h, i);
    if (r == NULL) {
        return 0;
    }
    *(u16 *)a = r->f0->f4;
    return 1;
}

//@ func_00239830 0x239830
static int func_00239830(TuRoute *r, XY8 *from, XY8 *to)
{
    return func_00238E80(D_0039C4E8, r, from, to);
}

//@ func_00239860 0x239860
static int func_00239860(TuRoute *r, XY8 *out)
{
    return func_002391A0(D_0039C4E8, r, out);
}

/* (tu_00210220) plan the walker's route from .. to */
//@ func_00239890 0x239890
int func_00239890(TuNav *n, XY8 *from, XY8 *to)
{
    XY8 w;

    if (func_00239830(&n->r, from, to) && func_00239860(&n->r, &w)) {
        if (n->f20 == 0.0f) {
            n->f24 = 1000.0f;
        } else {
            n->f24 = n->f20;
        }
        n->start = *from;
        return 1;
    }
    n->start.x = 0.0f;
    return 0;
}

/* abs.s (fabs_bits of vu0.h is the integer form) */
static inline f32 tu_fabs(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* |x| < 0.0001 written as !(0.0001 <= |x|): the materialised 0 / 1 and its `xori` */
static inline int tu_near(f32 x)
{
    return !(0.0001f <= fabs_bits(x));
}

/* the walker moves from start to p unless the cells of start and p are neighbours that the
   field blocks (func_0018FB60): start = p, or start.x = 0 (stopped) */
static inline int tu_reach(TuNav *n, XY8 *p)
{
    u8 a[2];
    u8 b[2];
    /* the caller tested start.x already; the original loads it again (volatile, guide §6
       "Re-reads": nothing lies between the two reads) */
    a[0] = (int)*(volatile f32 *)&n->start.x / 5000;
    a[1] = (int)n->start.y / 5000;
    b[0] = (int)p->x / 5000;
    b[1] = (int)p->y / 5000;
    if (func_0018C8C0(a, b) == 1 && func_0018FB60(a, func_0018C7C0(a, b), n->r.fA) == 0) {
        n->start.x = 0.0f;
        return 0;
    }
    n->start = *p;
    return 1;
}

/* (tu_00210220) one step of the walker: start moves towards the route's current entry by f24
   (<= 1: a fraction, re-planned; else counted down), out = the new start; 0 = stopped */
//@ func_00239920 0x239920
int func_00239920(TuNav *n, XY8 *out)
{
    u8 *cur;
    int go;
    int ok;
    XY8 w;
    XY8 p;

    if (n->start.x == 0.0f) {
        return 0;
    }
    cur = n->r.cur;
    if (cur == NULL) {
        ok = tu_reach(n, &n->r.pos);
    } else {
        p = *(XY8 *)cur;
        go = 1;
        if (n->f24 <= 1.0f) {
            TuRoute tmp;
            Vec a;
            Vec b;
            Vec d;
            func_001914B0(&a, &n->start);
            func_001914B0(&b, &p);
            vu0SubVector(&d, &b, &a);
            vu0ScaleVector(&d, &d, n->f24);
            vu0AddVector(&b, &a, &d);
            func_00191510(&p, &b);
            tmp.fA = 0;
            if (func_00239830(&tmp, &p, &n->r.pos)) {
                if (cur == tmp.next) {
                    if (tu_near(n->f24 - 1.0f)) {
                        n->f24 = 1.0f;
                    } else {
                        n->f24 = n->f24 / (1.0f - n->f24);
                        go = 0;
                    }
                } else {
                    int done;
                    n->f24 = n->f20;
                    done = 0;
                    if (tmp.next) {
                        XY8 q = *(XY8 *)tmp.next;
                        if (tu_near(tu_fabs(q.x - p.x) + tu_fabs(q.y - p.y))) {
                            n->f24 += 1.0f;
                            done = 1;
                        }
                    }
                    if (!done) {
                        func_00118E30(n, &tmp, 0x20);
                    }
                }
            } else {
                n->start.x = 0.0f;
                return 0;
            }
        } else if (n->f20 != 0.0f) {
            n->f24 -= 1.0f;
        }
        if (go && !func_00239860(&n->r, &w)) {
            n->start.x = 0.0f;
            return 0;
        }
        ok = tu_reach(n, &p);
    }
    if (ok) {
        *out = n->start;
        return 1;
    }
    return 0;
}

/* (tu_00210220) move the walker's goal to p */
//@ func_00239DD0 0x239DD0
int func_00239DD0(TuNav *n, XY8 *p)
{
    XY8 w;
    TuRoute tmp;
    TuRay q;
    u8 c[2];
    u8 *cur;
    f32 d;

    if (n->start.x == 0.0f) {
        return 0;
    }
    d = func_0018C890(&n->r.pos, p);
    if (!(d <= 1000000.0f)) {
        return 0;
    }
    if (d == 0.0f) {
        return 1;
    }
    cur = n->r.cur;
    if (cur == NULL) {
        q.a = &n->start;
        q.b = p;
        q.mode = 1;
        q.r = 500.0f;
        if (func_0018D8E0(D_0039C4E8, &q)) {
            n->r.pos = *p;
            ((u8 *)&n->r.cell)[0] = (int)p->x / 5000;
            ((u8 *)&n->r.cell)[1] = (int)p->y / 5000;
            return 1;
        }
        return 0;
    }
    c[0] = (int)p->x / 5000;
    c[1] = (int)p->y / 5000;
    if (*(u16 *)c == n->r.cell) {
        if (n->r.goal == NULL) {
            n->r.pos = *p;
            return 1;
        }
        if (((TuEnt *)n->r.goal)->cell == *(u16 *)c) {
            tmp.fA = 0;
            if (func_00239830(&tmp, &n->start, p)) {
                if (tmp.next == cur) {
                    n->r.pos = *p;
                    n->r.goal = NULL;
                    return 1;
                }
                if (func_00239860(&tmp, &w)) {
                    func_00118E30(n, &tmp, 0x20);
                    n->f24 = n->f20;
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        n->r.pos = *p;
        return 1;
    }
    return 0;
}
