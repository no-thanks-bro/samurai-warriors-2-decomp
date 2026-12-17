/* tu_00352ED0: written from scratch as a staging file (batch 230). The file map's row
   0x352ED0-0x353EC0 (11 functions). Boundary: docs/notes/batch230.md, "Unit boundary:
   tu_00352ED0".

   The stage objects of two special stages (game modes 2 and 4: D_004E2DC8[0]), sorted into
   two halves of the map (func_00352ED0: the stripe of the object's x) and placed on a grid
   of cells (func_00352F50 / func_00353030 / func_003530B0). func_00353CC0 (Stage.c, at the
   stage start) places every stage object (func_00353990) and fills the table D_006145B0
   per half, then deals the objects' ids at random: mode 2 (func_00353590 / func_00353370),
   mode 4 (func_00353520 / func_003537D0). func_00353130 (tu_0024EDC0.c) is the hit of such
   an object: it reports the kind and the free cells to func_00346500 (tu_00343F40.c).

   Data used:
     .data   0x36FF90-0x370000  the permutation table D_0036FF90 and two vector templates
                                D_0036FFE0 / D_0036FFF0 - extern here
     .rodata 0x39B568-0x39B598  D_0039B568 (a float per half), D_0039B570 (the cell kinds,
                                3 x 3), D_0039B598 (a float per half) - extern here
     .rodata 0x39B5A0-0x39B5B8  the jump table of func_00353130 (from C)
     .sbss   0x39C848-0x39C84E  the three ids D_0039C848[3] - extern
     .bss    0x6145B0-0x614730  the object table D_006145B0[2][48] - extern */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* Obj70, QVec, D_004E2DC8, func_002081B0, func_00196F70, func_00118BC0 */
#include "vu0.h"            /* vu0Micro70, vu0TransMatrix, vu0Distance2 */
#include "ObjAction.h"      /* func_002BB640 */
#include "tu_0024EDC0.h"    /* func_00250E60 */

/* ---- types ---- */

/* an enum counter: its loop keeps the constant-init guard */
typedef enum { T352_H0, T352_H1, T352_NHALF } T352Half;

/* a materialised truth value (`sltu; xori; beqz`, func_00353130) */
typedef enum { T352_FALSE, T352_TRUE } T352Bool;

/* the object's matrix (Obj70 0x00..0x40): the position row at 0x30 */
typedef struct {
    QVec m[3];
    QVec pos;           /* 0x30 */
} T352Mtx;
#define T352_POS(o) (&((T352Mtx *)(o))->pos)

/* the object table of a half: 8 rows of 6 (func_00353130 / func_00353370), or 16 of 3
   (func_00353520 / func_003537D0). Written through the macro at each use: a pointer local
   for it changes the registers (func_00353370 / 0x353520 / 0x3537D0) */
typedef Obj70 *T352Row6[6];
typedef Obj70 *T352Row3[3];
#define T352_T6(k) ((T352Row6 *)D_006145B0[k])
#define T352_T3(k) ((T352Row3 *)D_006145B0[k])

/* the permutation table D_0036FF90: 6 rows of three column indices */
typedef struct {
    int v[6][3];
} T352Perm; /* 0x48 */

/* a vector template copied whole and element by element (batch 68's union) */
typedef struct {
    f32 x, y, z, w;
} T352V4;
typedef union {
    f32 a[4];
    QVec q;
    T352V4 s;
} T352VU;

/* ---- data (all extern) ---- */

extern Obj70 *D_006145B0[2][48];    /* .bss the objects of each half */
extern u16 D_0039C848[3];           /* .sbss three ids (labels D_0039C848 / 84A / 84C) */
extern int D_0036FF90[];            /* .data a T352Perm, copied through a cast (a T352Perm
                                       extern is 16-aligned: lq / sq instead of the original's
                                       lw / sw pair loop) */
extern T352VU D_0036FFE0;           /* .data */
extern T352VU D_0036FFF0;           /* .data */
extern const f32 D_0039B568[2];     /* .rodata */
extern const int D_0039B570[3][3];  /* .rodata */
extern const f32 D_0039B598[2];     /* .rodata */

/* ---- functions of other units ---- */

QVec *func_00196E80(int i);                 /* tu_00196E60.c */
void func_002BB4A0(void);                   /* ObjAction.c */
u16 func_0024EF60(Obj70 *o);                /* tu_0024EDC0.c */
void func_00346500(int p, int kind, int c, void *pos);  /* tu_00343F40.c */

/* ---- prototypes ---- */

void func_00353130(Obj70 *o);
void func_00353CC0(void);

/* ---- functions ---- */

/* the half of the map position p lies in: 0 or 1 by stripes of x. One result variable
   (returns: the last test materialised); `20000.0f > x` is `c.le.s 20000, x; bc1t` */
//@ func_00352ED0 0x352ED0
static int func_00352ED0(QVec *p)
{
    int r;

    if (20000.0f > p->x) {
        r = 0;
    } else if (40000.0f > p->x) {
        r = 1;
    } else if (60000.0f > p->x) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

/* the cell kind of object o in half k (x and z each in three bands; `x > b` for the
   original's `c.le.s x, b; bc1t`) */
//@ func_00352F50 0x352F50
static int func_00352F50(int k, Obj70 *o)
{
    QVec *p = T352_POS(o);
    f32 b = D_0039B568[k];
    int i;
    int j;

    if (p->x < 52000.0f + b) {
        i = 0;
    } else if (p->x > 53000.0f + b) {
        i = 2;
    } else {
        i = 1;
    }
    if (p->z < 32000.0f) {
        j = 0;
    } else if (p->z > 33000.0f) {
        j = 2;
    } else {
        j = 1;
    }
    return D_0039B570[j][i];
}

/* the grid row of object o (z) */
//@ func_00353030 0x353030
static u32 func_00353030(int k, Obj70 *o)
{
    return (u32)(100.0f + T352_POS(o)->z - 52000.0f) / 2000;
}

/* the grid column of object o in half k (x) */
//@ func_003530B0 0x3530B0
static u32 func_003530B0(int k, Obj70 *o)
{
    return (u32)(100.0f + T352_POS(o)->x - D_0039B598[k]) / 1000;
}

/* object o was hit: report its kind and the number of free objects of its row. The kind test
   of mode 4 a switch (its compare chain 0x6C, 0x66, 0x63 ends in a `beq`); 0x60..0x62 an `||`
   chain (a range test) */
//@ func_00353130 0x353130
void func_00353130(Obj70 *o)
{
    QVec *p = T352_POS(o);
    int h = func_00352ED0(p);
    int st = 6;
    int n = 0;

    if (D_004E2DC8[0] == 2) {
        int r = func_00352F50(h, o);
        u32 i;

        switch ((u8)func_002081B0(o->f54, 10)) {
        case 0x5E:
            st = 1;
            for (i = 0; i < 6; i++) {
                Obj70 *q = T352_T6(h)[r][i];
                u8 t = func_002081B0(q->f54, 10);

                if (t == 0x60 || t == 0x61 || t == 0x62) {
                    q->f65 |= 0x80;
                }
            }
            break;
        case 0x5F:
            st = 0;
            break;
        case 0x60:
            st = 2;
            break;
        case 0x61:
            st = 3;
            break;
        case 0x62:
            st = 4;
            break;
        case 0x63:
            st = 5;
            break;
        }
        for (i = 0; i < 6; i++) {
            T352Bool f = !(T352_T6(h)[r][i]->f69 & 7);

            if (f) {
                n++;
            }
        }
    } else if (D_004E2DC8[0] == 4) {
        switch ((u8)func_002081B0(o->f54, 10)) {
        case 0x63:
        case 0x66:
        case 0x6C:
            st = 5;
            break;
        }
    }
    if (st != 6) {
        func_00346500(h, st, n, p);
    }
}

/* mode 2: sort the objects of half k into its table (`j = ++c[r]` first: the counter's
   address before the row's; i declared before o) */
//@ func_00353370 0x353370
static void func_00353370(int k)
{
    int c[8] = {0};
    u32 n = func_00196F70();
    u32 i;
    Obj70 *o;

    func_00118BC0(T352_T6(k), 0xC0);
    o = SPR(Obj70 *, 0x1D0);
    for (i = 0; i < n; i++, o++) {
        if (k != func_00352ED0(T352_POS(o))) {
            continue;
        }
        switch ((u8)func_002081B0(o->f54, 10)) {
        case 0x5E:
            T352_T6(k)[func_00352F50(k, o)][0] = o;
            break;
        case 0x5F: {
            int r = func_00352F50(k, o);
            int j = ++c[r];

            T352_T6(k)[r][j] = o;
            break;
        }
        case 0x62:
        case 0x61:
        case 0x60:
            T352_T6(k)[func_00352F50(k, o)][5] = o;
            break;
        }
    }
}

/* mode 4: sort the 18 objects l of half k into its grid */
//@ func_00353520 0x353520
static void func_00353520(int k, Obj70 **l)
{
    u32 i;

    for (i = 0; i < 18; i++) {
        Obj70 *o = l[i];
        u32 r = func_00353030(k, o);
        u32 c = func_003530B0(k, o);

        T352_T3(k)[r][c] = o;
    }
}

/* mode 2: deal the ids of the 48 objects l of half k at random (index loops, the last one
   with its own counter) */
//@ func_00353590 0x353590
static void func_00353590(int k, Obj70 **l)
{
    u32 bits = 0;
    u32 i;
    u32 j;
    int sh;

    for (i = 0; i < 48; i++) {
        Obj70 *o = l[i];
        u8 t = func_002081B0(o->f54, 10);

        if (t == 0x60) {
            D_0039C848[2] = o->f54;
        } else if (t == 0x61) {
            D_0039C848[1] = o->f54;
        } else if (t == 0x62) {
            D_0039C848[0] = o->f54;
        }
    }
    for (i = 0, sh = 0; i < 8; i++, sh += 4) {
        u32 v;

        SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
        v = ((SPR(u32, 0x15C) >> 16) & 0xFFFF) % 100 / 40;
        if (v < 2) {
            v += 3;
        } else {
            SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
            v = ((SPR(u32, 0x15C) >> 16) & 0xFFFF) % 99 / 33;
        }
        bits |= v << sh;
    }
    for (j = 0; j < 48; j++) {
        Obj70 *o = l[j];
        u8 t = func_002081B0(o->f54, 10);
        u32 v = (bits >> (func_00352F50(k, o) * 4)) & 0xF;

        if (t == 0x5E) {
            if (v == 3) {
                o->f69 |= 7;
            }
        } else if (t == 0x5F) {
            if (v != 3) {
                o->f69 |= 7;
            }
        } else if (v < 3) {
            o->f54 = D_0039C848[v];
        } else {
            o->f69 |= 7;
        }
    }
}

/* mode 4: deal the ids of a, b and the 0x63 object over the rows of half k at random. An int
   counter against `6u` keeps the second loop rolled (guide section 6, loop pragmas as plain C
   (C)); `ic != 0` gives the `andi 0xFFFF` of the test */
//@ func_003537D0 0x3537D0
static void func_003537D0(int k, Obj70 *a, Obj70 *b)
{
    T352Perm pm = *(T352Perm *)D_0036FF90;
    u16 ia = a->f54;
    u16 ib = b->f54;
    u16 ic = 0;
    int i;
    u32 j;

    for (i = 0; i < 6u; i++) {
        for (j = 0; j < 3; j++) {
            Obj70 *o = T352_T3(k)[i][j];

            if ((u8)func_002081B0(o->f54, 10) == 0x63) {
                ic = o->f54;
                break;
            }
        }
        if (ic != 0) {
            break;
        }
    }
    for (i = 0; i < 6u; i++) {
        u32 r;

        SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
        r = ((SPR(u32, 0x15C) >> 16) & 0xFFFF) % 0x66 % 6;
        T352_T3(k)[i][pm.v[r][0]]->f54 = ia;
        T352_T3(k)[i][pm.v[r][1]]->f54 = ib;
        T352_T3(k)[i][pm.v[r][2]]->f54 = ic;
    }
}

/* place stage object o at pos; returns its half (0 / 1), 2 = not a special object, -1 / -2
   = the two mode-4 markers */
//@ func_00353990 0x353990
static int func_00353990(Obj70 *o, QVec *pos)
{
    T352VU a = D_0036FFE0;
    T352VU b = D_0036FFF0;
    u8 t = func_002081B0(o->f54, 10);

    vu0Micro70(o, (void *)0x70000000, o->f50);
    vu0TransMatrix(o, o, pos);
    o->f67 = 0;
    o->f68 = 0;
    o->f69 = 0;
    switch (D_004E2DC8[0]) {
    case 2:
        if (t == 0x5E) {
            o->f65 |= 0x80;
            return func_00352ED0(T352_POS(o));
        }
        if (t == 0x5F) {
            o->f65 |= 0x80;
            return func_00352ED0(T352_POS(o));
        }
        if (t == 0x60 || t == 0x61 || t == 0x62) {
            o->f65 &= 0x7F;
            return func_00352ED0(T352_POS(o));
        }
        break;
    case 4:
        if (t == 0x63) {
            return func_00352ED0(T352_POS(o));
        }
        if (t == 0x66) {
            if (100.0f > vu0Distance2(T352_POS(o), &a)) {
                return -1;
            }
            return func_00352ED0(T352_POS(o));
        }
        if (t == 0x6C) {
            if (100.0f > vu0Distance2(T352_POS(o), &b)) {
                return -2;
            }
            return func_00352ED0(T352_POS(o));
        }
        break;
    }
    return 2;
}

/* stage start of the two special modes: place the stage objects and deal their ids. An enum
   counter for the two `h < 2` loops (constant-init guard); a second pointer for the last
   loop; `j = cnt[r]++` first */
//@ func_00353CC0 0x353CC0
void func_00353CC0(void)
{
    Obj70 *lst[2][48];
    int cnt[2];
    u32 n;
    Obj70 *o;
    Obj70 *a;
    Obj70 *b;
    Obj70 *p;
    u32 i;
    T352Half h;

    n = func_00196F70();
    a = NULL;
    b = NULL;
    func_002BB640();
    func_00250E60();
    func_002BB4A0();
    for (h = 0; h < 2; h++) {
        cnt[h] = 0;
    }
    o = SPR(Obj70 *, 0x1D0);
    for (i = 0; i < n; i++, o++) {
        int r = func_00353990(o, func_00196E80(i));

        if (r == -1) {
            a = o;
        } else if (r == -2) {
            b = o;
        } else if (r < 2) {
            int j = cnt[r]++;

            lst[r][j] = o;
        }
    }
    for (h = 0; h < 2; h++) {
        if (D_004E2DC8[0] == 2) {
            func_00353590(h, lst[h]);
            func_00353370(h);
        } else if (D_004E2DC8[0] == 4) {
            func_00353520(h, lst[h]);
            func_003537D0(h, a, b);
        }
    }
    p = SPR(Obj70 *, 0x1D0);
    for (i = 0; i < n; i++, p++) {
        p->f58 = func_0024EF60(p);
    }
}
