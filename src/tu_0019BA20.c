/* tu_0019BA20: written from scratch in staging (batch 238). The file map's row
   0x19BA20-0x19CBE0 (10 functions; .rodata 0x377B80-0x377BA0 = the jump table of
   func_0019BA20); boundary: docs/notes/batch238.md, "Unit boundary".

   The placing of a stage's units from its set-up block (sc_ctrl.c's func_001851C0 calls
   func_0019CB90): the 0x20-byte records at D_004C794C.f4 (sc_ctrl.c's ScRec20, tu_001BF8E0.c's
   T1BFW; the block's word 0 holds their count + 4 - the last four are the two players' own
   units and their escorts). func_0019C8B0 places the two players (unit slots 0 / 1), func_0019C590
   the escort of player i next to him (slot i + 2), func_0019C3F0 the records that name a fixed
   unit slot (from slot 4 on), func_0019C050 the troops - for each record the tile ids of its
   soldiers (func_0019BC50: gate / camp tiles, then func_0019B6D0's terrain fill) and a place
   for each beside the record's point (sc_ubase.c's func_0019A780) -, func_0019CAE0 lists the
   placed units. func_0019BD90 is the id of a record's unit (random for the kinds 0x1A2 /
   0x1A3 / 0x1FC), func_0019BF30 its flag bits. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* D_004E5BE0, D_004DEAB0, D_004C794C, D_004E2F70, stg_cur */
#include "vu0.h"            /* wrap_h */

/* ---- types ---- */

/* the module's boolean (tu_001BF8E0.c's T1BFBool): a test stored in it is materialised */
typedef enum { T19B_FALSE, T19B_TRUE } T19BBool;

/* a record of the stage's set-up block (0x20; sc_ctrl.c's ScRec20, tu_001BF8E0.c's T1BFW) */
typedef struct {
    u16 f00;            /* 0x00 the unit's id (0x24C / 0x24D: none / a gate) */
    s16 f02;            /* 0x02 x, in 100 units (0..0x63F) */
    s16 f04;            /* 0x04 z */
    u8 pad06[2];
    u16 f08;            /* 0x08 index into the byte table D_004CA8AC (its +0xB: the side) */
    u8 pad0A[2];
    u8 f0C;             /* 0x0C kind of camp (0..3) */
    u8 f0D;             /* 0x0D kind (func_0019BF30's flag bits) */
    u8 f0E;             /* 0x0E direction */
    u8 f0F;             /* 0x0F number of soldiers */
    u8 f10;             /* 0x10 terrain kind (tu_0019AD10's func_0019B6D0) */
    u8 pad11;
    u8 f12;             /* 0x12 */
    u8 f13;             /* 0x13 */
    u16 f14;            /* 0x14 a fixed unit slot, 0x184 = none */
    u8 f16;             /* 0x16 side */
    u8 f17;
    u8 f18;             /* 0x18 placed already */
    u8 pad19[0x20 - 0x19];
} T19BW; /* 0x20 */

/* a unit slot, D_004E5BE0.unit[k] (types.h Unit88; tu_001BF8E0.c's T1BFU) */
typedef struct T19BU {
    struct T19BU *f00;  /* 0x00 group leader */
    u8 pad04[0x10 - 0x04];
    u32 f10;            /* 0x10 group */
    u8 pad14[0x20 - 0x14];
    f32 f20;            /* 0x20 direction */
    u8 pad24[4];
    f32 f28[2];         /* 0x28 x / z point */
    f32 f30[2];         /* 0x30 the same, used when flags & 0x20000 */
    u8 pad38[0x74 - 0x38];
    u8 f74;             /* 0x74 */
    u8 pad75[0x79 - 0x75];
    u8 f79;             /* 0x79 side */
    u8 pad7A[3];
    u8 f7D;             /* 0x7D */
    u8 pad7E[2];
    u32 flags;          /* 0x80 */
    u32 f84;
} T19BU; /* 0x88 */

#define T19B_U(k)   ((T19BU *)&D_004E5BE0.unit[k])

/* a player of the game state (types.h GsPlayer, 0x48) with the bit this unit reads */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x14 - 0x04];
    int f14;            /* 0x14 the player's unit id */
    int active;         /* 0x18 */
    u8 pad1C[0x44 - 0x1C];
    u8 b44_0 : 1;       /* 0x44 */
    u8 b44_1 : 1;
    u8 b44_r : 6;
    u8 pad45[3];
} T19BPl; /* 0x48 */

/* the game state (D_004DEAB0) as this unit reads it: a cast view */
typedef struct {
    u8 pad0000[0x4340];
    T19BPl pl[2];       /* 0x4340 */
    struct {
        int f0;         /* 0x43D0 the player's own item, 0x36 = none */
        u32 f4;
    } f43D0[2];
} T19BGs;
#define T19B_GS     ((T19BGs *)&D_004DEAB0)

/* ---- data (extern) ---- */

extern u8 *D_004CA8AC[];        /* .bss: a byte table (sc_ctrl.c) */
extern int D_004CA8B8[];        /* .bss: the troops of side 1 (sc_ctrl.c) */
extern u32 D_004FC480[];        /* .bss: the first unit slot of the troops (tu_001BF8E0.c) */
extern int D_004FC4C0[];        /* .bss: the most units a side had (tu_001BF8E0.c; parked func_0019C050) */

/* ---- other units' functions ---- */

int func_0019A780(T19BW *w, int k, int x, int z);       /* sc_ubase.c (UbObj *) */
void func_0019B6D0(T19BW *w, int *p, u32 n, int flag);  /* tu_0019AD10 */
void func_001C1E70(T19BW *w, T19BU *u, Rec6C *g);       /* tu_001BF8E0.c (T1BFW *, T1BFU *) */
void func_001C2770(T19BW *w, T19BU *u, int id, u32 f);  /* tu_001BF8E0.c */
void func_001F9FC0(T19BU *u);                           /* tu_001F6F20.c */
int func_0019A520(u32 i);                               /* sc_ubase.c (sc_ubase.h) */

/* this unit's functions still in asm (parked; static once they match - only func_0019CB90
   calls them) */
void func_0019C050(u32 m);
static void func_0019C3F0(void);

/* ---- helpers ---- */

#define T19B_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)

/* sc_ctrl.c's sc_unit_ok (tu_001BF8E0.c's t1bf_unit_ok): active and none of 0xC40002 */
static inline int t19b_unit_ok(T19BU *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* a byte flag of a record as the module's boolean (materialised: sltu before the branch) */
#define T19B_ON(x) ((T19BBool)((x) != 0))

/* the clamp of a point to 0..0x63F (sc_ubase.c's CLAMP_POS) */
#define T19B_MIN(v) ((v) > 0x63F ? 0x63F : (v))
#define T19B_CLAMP(v) (T19B_MIN(v) > 0 ? T19B_MIN(v) : 0)

/* ---- code ---- */

//@ func_0019BA20 0x19ba20
static int func_0019BA20(void)
{
    int a;
    int b;
    if (D_004E2F70[0] & 2) {
        switch (stg_cur()) {
        case 7:
            return (T19B_RAND() & 1) ? 0x1FB : 0x1FD;
        case 8:
            return (T19B_RAND() & 1) ? 0x1FB : 0x1FD;
        case 12:
            return 0x1FC;
        case 13:
            return 0x1FD;
        case 20:
            return 0x1FD;
        case 44:
            return 0x1FD;
        }
    }
    switch (D_004E2F94[0]) {
    case 0:
        a = 0x1F9;
        b = 0x1FD;
        break;
    case 1:
        a = 0x1FA;
        b = 0x1FC;
        break;
    case 2:
        a = 0x1FB;
        b = 0x1FD;
        break;
    case 3:
        a = 0x1F9;
        b = 0x1FC;
        break;
    case 4:
        a = 0x1F9;
        b = 0x1FA;
        break;
    case 5:
        a = 0x1FA;
        b = 0x1FD;
        break;
    case 6:
        a = 0x1FB;
        b = 0x1FC;
        break;
    case 7:
        a = 0x1FA;
        b = 0x1FB;
        break;
    default:
        return 0x1FD;
    }
    return (T19B_RAND() & 1) ? a : b;
}

//@ func_0019BC50 0x19bc50
static u32 func_0019BC50(T19BW *w, int *p, u32 m)
{
    u32 c;
    u32 n;
    int b;
    switch (w->f00) {
    case 0x24C:
        c = 0;
        break;
    case 0x24D:
        *p = 0x1E2;
        c = 1;
        break;
    default:
        c = w->f0F;
        n = 0;
        if (m < 2) {
            b = w->f16;
            switch (w->f0C) {
            case 0:
            case 1:
            case 2:
                p[0] = 0x1E6;
                p[1] = 0x1E6;
                n += 2;
                p += 2;
                if ((u8)b) {
                    n++;
                    *p++ = func_0019BA20();
                }
                break;
            case 3:
                *p++ = 0x1E4;
                n++;
                if ((u8)b) {
                    n++;
                    *p++ = func_0019BA20();
                }
                break;
            }
        }
        if (c) {
            func_0019B6D0(w, p, c, 0);
            if (c <= n) {
                c = n + 1;
            }
        } else {
            c = n;
        }
        break;
    }
    return c;
}

//@ func_0019BD90 0x19bd90
int func_0019BD90(T19BW *w)
{
    u16 id = w->f00;
    if (id == 0x1A2) {
        int ok = 0;
        u32 r;
        do {
            r = T19B_RAND() % 36;
            switch (r) {
            case 4:
            case 8:
            case 0x10:
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x21:
            case 0x22:
                break;
            default:
                ok = 1;
                break;
            }
        } while (!ok);
        return r;
    }
    if (id == 0x1A3) {
        return T19B_RAND() % 342 + 0x28;
    }
    if (id == 0x1FC && (D_004E2F70[0] & 8) && D_004E2DC8[0] != 5) {
        if (D_004E2DC8[0] == 3) {
            return 0x1FA;
        }
        return T19B_RAND() % 5 + 0x1F9;
    }
    return id;
}

//@ func_0019BF30 0x19bf30
static u32 func_0019BF30(T19BW *w, int id, int m)
{
    u32 f = 0;
    if (m) {
        f |= 8;
        switch (w->f0D) {
        case 2:
            f |= 0x400000;
            break;
        case 1:
            f |= 0x100000;
            break;
        case 3:
            f |= 0x4000;
            break;
        case 4:
            f |= 0x800000;
            break;
        }
        if (T19B_ON(w->f13)) {
            f |= 0x80000;
        }
        switch (id) {
        case 0x239:
        case 0x23A:
        case 0x23B:
            f |= 0x8000;
            break;
        }
    } else {
        switch (w->f0D) {
        case 1:
            f |= 0x100000;
            break;
        case 2:
            f |= 0x2000;
            break;
        }
    }
    if (T19B_ON(w->f12)) {
        f |= 0x40000;
    }
    if (T19B_ON(w->f18)) {
        f |= 6;
    }
    return f;
}

/* the per-side counters behind the unit list (tu_001BF8E0.c's T1BFSide) */
typedef struct {
    u8 pad00000[0x168E0];
    int mx[3];          /* 0x168E0 (= D_004FC4C0) */
    int n[3];           /* 0x168EC (= D_004FC4CC) */
} T19BSide;
#define T19B_SIDE   ((T19BSide *)&D_004E5BE0)

/* Places the troops of the stage's set-up block: for each record its soldiers around its point */
//@ func_0019C050 0x19c050
void func_0019C050(u32 m)
{
    Sc4C794C *const s = &D_004C794C;
    u32 n;
    u32 i;
    int stop;       /* no unit slot is left */
    u32 k;
    T19BW *w;
    T19BU *u;
    u32 f;
    u32 c;
    s16 x;
    s16 z;
    int side;
    int ids[12];    /* the soldiers' tile ids */
    n = *s->p - 4;
    w = (T19BW *)s->f4;
    u = T19B_U(D_004FC480[0]);
    stop = 0;
    for (i = 0; i < n; i++, w++) {
        if (T19B_U(w->f14)->flags & 0x30) {
            continue;
        }
        if (T19B_ON(w->f18)) {
            continue;
        }
        if (stop) {
            w->f0F = 0;
            continue;
        }
        f = func_0019BF30(w, 0x252, 0);
        c = func_0019BC50(w, ids, m);
        z = w->f04;
        x = w->f02;
        for (k = 0; k < c; k++) {
            if (ids[k] != 0x1E2 && !func_0019A780(w, k, x, z)) {
                continue;
            }
            func_001C2770(w, u, ids[k], f);
            side = u->f79;
            {
                int v = ++T19B_SIDE->n[side];
                if (T19B_SIDE->mx[side] < v) {
                    T19B_SIDE->mx[side] = v;
                }
            }
            func_001C1E70(w, u, &D_004E5BE0.grp[u->f00->f10]);
            func_001F9FC0(u);
            if ((u8)side) {
                D_004CA8B8[0] += u->f74 + 1;
            }
            u++;
            if ((u32)(u - T19B_U(0)) >= 0x184) {
                break;
            }
        }
        w->f02 = T19B_CLAMP(x);
        w->f04 = T19B_CLAMP(z);
        w->f0F = k;
        if (k < c) {
            stop = 1;
        }
    }
    D_004FC4C0[0] = D_004FC4C0[0] * 7 / 5;
}

/* Places the records of the stage's set-up block that name a fixed unit slot, from slot 4 on */
//@ func_0019C3F0 0x19c3f0
static void func_0019C3F0(void)
{
    Sc4C794C *const s = &D_004C794C;
    u8 *t = D_004CA8AC[0];
    u32 i;
    int k = 4;      /* unit slot */
    int g = 4;      /* its group record */
    T19BW *w = (T19BW *)s->f4;
    u32 n = *s->p - 4;
    for (i = 0; i < n; i++, w++) {
        T19BBool none = w->f14 != 0x184;
        if (!none) {
            int side = t[w->f08 + 0xB];
            int id;
            w->f16 = side;
            id = func_0019BD90(w);
            func_001C2770(w, T19B_U(k), id, func_0019BF30(w, id, 1));
            func_001C1E70(w, T19B_U(k), &D_004E5BE0.grp[g]);
            func_001F9FC0(T19B_U(k));
            if ((u8)side) {
                if (t19b_unit_ok(T19B_U(k)) || !(T19B_U(k)->flags & 0x40000)) {
                    D_004CA8B8[0] += T19B_U(k)->f74 + 1;
                }
            }
            g++;
            k++;
        }
    }
    D_004FC480[0] = k;
}

//@ func_0019C590 0x19c590
void func_0019C590(int i)
{
    u8 *t;
    Sc4C794C *s;
    T19BW *w;
    T19BU *u;
    T19BU *e;
    f32 *pos;
    int dx;
    int dz;
    int x;
    int z;
    u16 id;
    int k;
    int d;
    if (T19B_GS->f43D0[i].f0 == 0x36) {
        return;
    }
    s = &D_004C794C;
    t = D_004CA8AC[0];
    d = i == 0 ? -2 : -1;
    w = &((T19BW *)s->f4)[d + *s->p];
    id = i + 0x250;
    u = T19B_U(i);
    w->f16 = t[w->f08 + 0xB];
    w->f00 = id;
    pos = (u->flags & 0x20000) ? u->f30 : u->f28;
    dx = (T19B_RAND() & 1) ? -2 : 2;
    x = (int)pos[0] / 100 + dx;
    dz = (T19B_RAND() & 1) ? -1 : 1;
    z = (int)pos[1] / 100 + dz;
    w->f02 = T19B_CLAMP((s16)x);
    w->f04 = T19B_CLAMP((s16)z);
    w->f0E = 0;
    k = i + 2;
    e = T19B_U(k);
    func_001C2770(w, e, id, (i == 0 ? 0x80 : 0x100) | 8);
    e->f7D = 0;
    e->f20 = wrap_h(u->f20);
    func_001C1E70(w, e, &D_004E5BE0.grp[k]);
    func_001F9FC0(e);
}

//@ func_0019C8B0 0x19c8b0
static void func_0019C8B0(int m)
{
    Sc4C794C *const s = &D_004C794C;
    int i;
    u8 *t = D_004CA8AC[0];
    int n = *s->p;
    u32 cnt;
    cnt = n - 4;
    for (i = 0; i < 2; i++) {
        if (T19B_GS->pl[i].active) {
            int c = func_0019A520(T19B_GS->pl[i].chara);
            T19BW *w = (T19BW *)s->f4;
            u32 j;
            u32 f;
            int d;
            u16 id;
            T19BU *u;
            if (m == 2) {
                j = cnt;
            } else {
                for (j = 0; j < cnt; j++, w++) {
                    if (t[w->f08 + 0xB] == 0) {
                        if (w->f00 == c) {
                            break;
                        }
                        if (c == 0xF && w->f00 == 0x25) {
                            break;
                        }
                    }
                }
            }
            if (j >= cnt) {
                w = &((T19BW *)s->f4)[n + (i == 0 ? -4 : -3)];
            }

            w->f16 = t[w->f08 + 0xB];
            u = T19B_U((u32)i);
            w->f00 = id = T19B_GS->pl[i].f14;
            f = 8;
            if (!i) {
                f |= 0x10;
            } else {
                f |= 0x20;
            }
            if ((D_004E2F70[0] & 0x10) || (m == 3 && T19B_GS->pl[i].b44_1)) {
                f |= 0x40;
            }
            func_001C2770(w, u, id, f);
            u->f7D = 0;
            func_001C1E70(w, u, &D_004E5BE0.grp[(u32)i]);
            func_001F9FC0(u);
        }
    }
}

//@ func_0019CAE0 0x19cae0
static void func_0019CAE0(void)
{
    Sc4C794C *const s = &D_004C794C;
    u32 n = *s->p - 4;
    u32 i;
    T19BW *w = (T19BW *)s->f4;
    for (i = 0; i < n; i++, w++) {
        if (T19B_ON(w->f18)) {
            continue;
        }
        if (w->f0C) {
            continue;
        }
        if ((u32)w->f14 < 0x184) {
            D_004E5BE0.list[D_004E5BE0.n] = &D_004E5BE0.unit[w->f14];
            D_004E5BE0.n++;
        }
    }
}

//@ func_0019CB90 0x19cb90
void func_0019CB90(int m)
{
    D_004CA8B8[0] = 0;
    func_0019C8B0(m);
    func_0019C3F0();
    func_0019C050(m);
    func_0019CAE0();
}
