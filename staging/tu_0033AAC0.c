/* tu_0033AAC0: written from scratch as a staging file (batch 264). The file map's row
   tu_0033AAC0 (0x33AAC0-0x33B5C0, 6 functions) with its jump table jtbl_00399470 (the file
   map's .rodata row tu_0033AAC0, 0x399470-0x3994A0). Boundary: docs/notes/batch264.md, "Unit
   boundary: tu_0033AAC0".

   The battle entries' routine of event mode 5 (tu_0020A1F0's func_0020CBF0 calls
   func_0033B430(e, 1) for D_004E2DC8[0] == 5; tu_00241190's func_00241300 calls it too). The
   field is two 5 x 5 grids of 1000-unit cells, one per side (side 0: x cells 10..14, side 1:
   x cells 30..34; z cells 50..54) with four blocked cells (1, 1), (1, 3), (3, 1), (3, 3):
   func_0033AAF0 maps a position to (side, x, z) and func_0033AAC0 back to map cells. k = 0:
   by its unit's kind byte (f7F) the entry steps to a free neighbour cell at random
   (func_0033AB90, kinds 3..6) or away from the player of the side (func_0033AE50, kinds
   0..2 near, the others far); k = 1: func_0033B190, the hunt for the nearest entry of record
   0x1FC (tu_0033A180's func_0033A370 with another record and attack).

   The entry view T33AAE is tu_0020A1F0.c's T20AE. Data: .rodata 0x399470-0x3994A0 (the
   switch's table, from C). */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88, D_004E5BE0, func_00191510 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector, vu0Distance2XZ */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "tu_0024A2C0.h"    /* func_0024A700 */

/* ---- types ---- */

/* an x / z pair (func_00191510's out; copied with ld / sd; tu_0020A1F0.c's T20AXZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T33AAXZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct T33AAE {
    struct T33AAE *f00; /* 0x00 */
    struct T33AAE *f04; /* 0x04 */
    struct T33AAE *f08; /* 0x08 the entry it targets */
    struct T33AAE *f0C; /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x68 - 0x18];
    UBaseRec *f68;      /* 0x68 its record of D_004C7850 */
    u8 pad6C[0x78 - 0x6C];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[3];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0x8C - 0x7E];
    u16 f8C;            /* 0x8C */
    u8 pad8E[2];
    f32 f90;            /* 0x90 */
    u8 pad94[0xB8 - 0x94];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state; 0x10000 =
                           a step is running) */
} T33AAE; /* 0xC0 */

#define T33AA_E(k) ((T33AAE *)&D_004E5BE0.e[k])

extern T33AAE D_004F5C40[];         /* = D_004E5BE0.e[4] (a splat label; tu_002413E0.c) */

/* ---- functions of other units ---- */

int func_0011BAB0(int x);                           /* abs */
u8 *func_001F96F0(T33AAE *e);                       /* tu_001F6F20.c (T1F6E *) */
void func_0020AA80(T33AAE *e);                      /* tu_0020A1F0.c (T20AE *) */
void func_0020D890(T33AAE *e);                      /* tu_0020A1F0.c */
void func_0020D9E0(T33AAE *e, u32 m);               /* tu_0020A1F0.c */
int func_0020EE40(T33AAE *e);                       /* tu_0020A1F0.c */
int func_0020F9B0(T33AAE *e);                       /* tu_0020A1F0.c */
void func_0020FB70(T33AAE *e, T33AAXZ *p);          /* tu_0020A1F0.c */
void func_00210220(T33AAE *e);                      /* tu_0020A1F0.c */
void func_00278750(T33AAE *e, int k);               /* tu_00277F50 (asm; tu_0020A1F0.c) */

/* ---- this unit ---- */

static void func_0033AAC0(int side, u8 *out, int x, int z);
static int func_0033AAF0(T33AAXZ *p, int *x, int *z);
static void func_0033AB90(int side, T33AAE *e, int x, int z);
static void func_0033AE50(int side, T33AAE *e, int x, int z, int tx, int tz, int far);
static void func_0033B190(T33AAE *e);
void func_0033B430(T33AAE *e, int k);

/* ---- helpers (tu_0020A1F0.c's / tu_002B79A0.c's forms) ---- */

/* the game's LCG on the scratchpad seed: the result is read back from the seed, so a second
   roll starts from the stored value in a register */
static inline u32 t33aa_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t33aa_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t33aa_state(T33AAE *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* set the target entry; a new target clears fBC bit 1 */
static inline void t33aa_target(T33AAE *e, T33AAE *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* min.s / max.s (tu_0020A1F0.c's t20a_min / t20a_max) */
static inline f32 t33aa_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 t33aa_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* ---- functions ---- */

/* grid cell (x, z) of the side -> map cell bytes */
//@ func_0033AAC0 0x33aac0
static void func_0033AAC0(int side, u8 *out, int x, int z) {
    if (!side) {
        out[0] = x + 10;
    } else {
        out[0] = x + 30;
    }
    out[1] = z + 50;
}

/* position -> side and grid cell */
//@ func_0033AAF0 0x33aaf0
static int func_0033AAF0(T33AAXZ *p, int *x, int *z) {
    u8 cx = (int)p->x / 1000;
    u8 cz = (int)p->z / 1000;
    int side;
    if (cx >= 10 && cx < 15) {
        *x = cx - 10;
        side = 0;
    } else {
        *x = cx - 30;
        side = 1;
    }
    *z = cz - 50;
    return side;
}

/* a step to a random free neighbour cell (not a blocked one); while it runs (fBC 0x10000)
   wait for the arrival and stop. The forms (with func_0033AE50): one if / else (an early
   `return` gives `b epilogue+4; ld ra`), `i <= 1` for the `slti at` loop tests (`< 2` gives
   `slti v0`), cx / cz both set in the inner loop (MWCC hoists cx itself), one `&&` test of
   the bounds and the distance, `(int)out[k]` (a bare u8 gives the unsigned float conversion) */
//@ func_0033AB90 0x33ab90
static void func_0033AB90(int side, T33AAE *e, int x, int z) {
    u8 out[2];
    T33AAXZ pos;
    int i;
    int j;
    int cx;
    int cz;
    int found;
    int nx;
    int nz;
    /* i, j, cx, cz declared first (found / nx / nz first: 89.3%) */
    if (e->fBC & 0x10000) {
        if (func_0020F9B0(e)) {
            t33aa_stop(e->f14);
            e->fBC &= ~0x10000;
        }
    } else {
        e->fBC |= 0x10000;
        found = 0;
        nx = x;
        nz = z;
        for (i = -1; i <= 1; i++) {
            for (j = -1; j <= 1; j++) {
                cx = x + i;
                cz = z + j;
                if (cx >= 0 && cx < 5 && cz >= 0 && cz < 5 && func_0011BAB0(cx - x) + func_0011BAB0(cz - z) < 2) {
                    if (cx == 1 && (cz == 1 || cz == 3)) {
                        continue;
                    }
                    if (cx == 3 && (cz == 1 || cz == 3)) {
                        continue;
                    }
                    nz = cz;
                    nx = cx;
                    if (t33aa_rand() % ((t33aa_rand() & 3) + 1) == 0) {
                        found = 1;
                        break;
                    }
                }
            }
            if (found) {
                break;
            }
        }
        func_0033AAC0(side, out, nx, nz);
        pos.x = (int)out[0] * 1000.0f + 500.0f;
        pos.z = (int)out[1] * 1000.0f + 500.0f;
        func_0020FB70(e, &pos);
        func_0020D890(e);
        t33aa_state(e, 1);
    }
}

/* a step to a free neighbour cell farther from (tx, tz); while it runs wait for the arrival
   (or, far == 0, for the target to come within one cell), then stop and wait 5..20 frames */
//@ func_0033AE50 0x33ae50
static void func_0033AE50(int side, T33AAE *e, int x, int z, int tx, int tz, int far) {
    u8 out[2];
    T33AAXZ pos;
    int i;
    int j;
    int cx;
    int cz;
    int d;
    int bx;
    int bz;
    if (e->fBC & 0x10000) {
        if (func_0020F9B0(e) || (!far && func_0011BAB0(tx - x) + func_0011BAB0(tz - z) < 2)) {
            t33aa_stop(e->f14);
            e->f78 = (t33aa_rand() & 0xF) + 5;
            t33aa_state(e, 0);
            e->fBC &= ~0x10000;
            func_0020D9E0(e, 1);
        }
    } else {
        e->fBC |= 0x10000;
        d = func_0011BAB0(tx - x) + func_0011BAB0(tz - z);
        bx = x;
        bz = z;
        for (i = -1; i <= 1; i++) {
            for (j = -1; j <= 1; j++) {
                cx = x + i;
                cz = z + j;
                if (cx >= 0 && cx < 5 && cz >= 0 && cz < 5 && func_0011BAB0(cx - x) + func_0011BAB0(cz - z) < 2) {
                    if (cx == 1 && (cz == 1 || cz == 3)) {
                        continue;
                    }
                    if (cx == 3 && (cz == 1 || cz == 3)) {
                        continue;
                    }
                    if (d < func_0011BAB0(tx - cx) + func_0011BAB0(tz - cz)) {
                        bz = cz;
                        bx = cx;
                        if (!(t33aa_rand() & 1)) {
                            break;
                        }
                    }
                }
            }
        }
        func_0033AAC0(side, out, bx, bz);
        pos.x = (int)out[0] * 1000.0f + 500.0f;
        pos.z = (int)out[1] * 1000.0f + 500.0f;
        func_0020FB70(e, &pos);
        func_0020D890(e);
        t33aa_state(e, 1);
    }
}

/* state 2: the reaction; else when the timer has run out, the nearest live entry of record
   0x1FC (within 125000): target it, and when it is nearer than 150 attack (half the time,
   when the character may and its action allows it) or wait, else walk */
//@ func_0033B190 0x33b190
static void func_0033B190(T33AAE *e) {
    QVec p;
    u32 i;
    T33AAE *o;
    T33AAE *best;
    f32 d0;
    f32 d;
    Chara *c;
    if (e->f7D == 2) {
        func_0020AA80(e);
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    best = NULL;
    d0 = 1.5625e10f;
    vu0CopyVector(&p, &e->f14->f40);
    o = D_004F5C40;
    for (i = 4; i < 0x8F; i++, o++) {
        if (!(o->fB8 & 1)) {
            continue;
        }
        if (o->fB8 & 2) {
            continue;
        }
        if (o->f68 - D_004C7850[0] != 0x1FC) {
            continue;
        }
        d = vu0Distance2XZ(&p, &o->f14->f40);
        if (d < d0) {
            d0 = d;
            best = o;
        }
    }
    if (best == NULL) {
        return;
    }
    t33aa_target(e, best);
    func_0020EE40(e);
    c = e->f14;
    if (vu0Distance2XZ(&c->f40, &best->f14->f40) < 22500.0f) {
        if (func_0024A700(c) && (c->m.f30->f18 & 8) && !(t33aa_rand() & 1)) {
            t33aa_state(e, 2);
            func_00278750(e, 0x19);
            return;
        }
        func_0020D9E0(e, 1);
        e->f78 = (func_001F96F0(e)[0xD] + 1) * 5;
        return;
    }
    func_00210220(e);
}

/* the mode's routine: k set - the hunt; else by the unit's kind a step on the side's grid,
   relative to the cell of the player entry of that side */
//@ func_0033B430 0x33b430
void func_0033B430(T33AAE *e, int k) {
    T33AAXZ xz;
    int x;
    int z;
    int tx;
    int tz;
    int side;
    if (k) {
        func_0033B190(e);
        return;
    }
    func_00191510(&xz, &e->f14->f40);
    side = func_0033AAF0(&xz, &x, &z);
    func_00191510(&xz, &T33AA_E(side)->f14->f40);
    func_0033AAF0(&xz, &tx, &tz);
    switch (e->f10->f7F) {
    case 0:
    case 1:
    case 2:
        func_0033AE50(side, e, x, z, tx, tz, 0);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0033AB90(side, e, x, z);
        break;
    case 7:
    case 8:
    case 9:
    default:
        func_0033AE50(side, e, x, z, tx, tz, 1);
        break;
    }
    e->f8C = 1;
    e->f90 = t33aa_max(t33aa_min((int)(t33aa_rand() & 3) + 6, 24.0f), 1.0f);
}
