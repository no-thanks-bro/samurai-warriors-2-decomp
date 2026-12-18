/* tu_00339C10: written from scratch as a staging file (batch 264). The file map's row
   tu_00339C10 (0x339C10-0x33A180, 2 functions). Boundary: docs/notes/batch264.md,
   "Unit boundary: tu_00339C10".

   The battle entries' routine of event mode 2 (tu_0020A1F0's func_0020CBF0 switches on
   D_004E2DC8[0]: 0 / 1 tu_0033B5C0, 2 func_00339CF0, 3 tu_0033A180, 4 tu_0033A640, 5
   tu_0033AAC0). The two sides each hold a 3 x 3 field of squares in D_004CA840 (.bss of the
   sc_ctrl.c row; tu_00343F40's functions fill it): func_00339CF0 walks the entry to its
   side's current square (the one its leader stands on at first) and, when that square is
   taken, to a free neighbour (or a random free square); there it attacks (func_00339C10).

   The entry view T339E is tu_0020A1F0.c's T20AE. No data of its own. */

#include "common.h"
#include "types.h"          /* Chara, QVec, D_00484350, func_00191510 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0Distance2XZ */

/* ---- types ---- */

/* an x / z pair (func_00191510's world pair; tu_0020A1F0.c's T20AXZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T339XZ;

/* the record a battle entry points to (e->f68; sc_ubase.h UBaseRec) */
typedef struct {
    u8 pad00[7];
    u8 f07;             /* 0x07 character kind */
} T339Rec;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct {
    u8 pad00[0x14];
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x20 - 0x18];
    QVec f20;           /* 0x20 goal position */
    u8 pad30[0x68 - 0x30];
    T339Rec *f68;       /* 0x68 its record of D_004C7850 */
    u8 pad6C[0x78 - 0x6C];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[3];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xB8 - 0x7E];
    u32 fB8;            /* 0xB8 mode flags (4: side 0) */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T339E; /* 0xC0 */

/* the two sides' square fields (D_004CA840, .bss; tu_00343F40 writes it) */
typedef struct {
    u32 f00;            /* 0x00 */
    u32 cur[2];         /* 0x04 the current square of each side, -1 = none yet */
    u8 cell[2][0x30];   /* 0x0C the squares of each side (3 x 3; nonzero = taken) */
} T339Map;

extern T339Map D_004CA840;

/* the unit's boolean (tu_0020A1F0.c's T20ABool): a 0 / 1 value assigned in two arms keeps
   its branches */
typedef enum { T339_FALSE, T339_TRUE } T339Bool;

/* ---- functions of other units ---- */

void func_0020AA80(T339E *e);                       /* tu_0020A1F0.c (T20AE *) */
void func_0020D890(T339E *e);                       /* tu_0020A1F0.c */
void func_0020FB70(T339E *e, T339XZ *p);            /* tu_0020A1F0.c */
void func_00278750(T339E *e, int k);                /* tu_00277F50.c (T20AE *) */
int func_0011BAB0(int x);                           /* abs (im_manager.c) */

/* ---- helpers (tu_0020A1F0.c's forms) ---- */

/* the LCG of the scratchpad seed 0x15C */
static inline u32 t339_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t339_state(T339E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* ---- functions ---- */

/* attack: kinds 7, 9, 15 and 16 with attack 0 (20%) or 1, the others 0 (20%), 1 (50%) or 2 */
//@ func_00339C10 0x339c10
static void func_00339C10(T339E *e) {
    /* the kind read first (its loads above the divu), kinds as a chain of == (a switch
       compares 7 first; an if with c first-read gives the compare order 9, 7, 15..16) */
    u8 c = e->f68->f07;
    u32 r = t339_rand() % 100;
    int k;
    if (c == 9 || c == 7 || c == 15 || c == 16) {
        if (r < 20) {
            k = 0;
        } else {
            k = 1;
        }
    } else {
        if (r < 20) {
            k = 0;
        } else if (r < 70) {
            k = 1;
        } else {
            k = 2;
        }
    }
    t339_state(e, 2);
    func_00278750(e, k);
}

/* mode 2: walk to the side's current square; a taken one is changed for a free neighbour
   (or a random free square, none: stay); near the goal attack */
//@ func_00339CF0 0x339cf0
void func_00339CF0(T339E *e) {
    u32 list[8];
    T339XZ xz;
    u8 c[2];
    T339Map *m;
    u32 cur;
    u32 col;
    u32 row;
    T339Bool side;
    int i;
    int n;
    QVec *g;
    if (e->f7D == 2) {
        func_0020AA80(e);
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    m = &D_004CA840;
    if (e->fB8 & 4) {
        side = 0;
    } else {
        side = 1;
    }
    /* the current square read and written as m->cur[side] (the compiler keeps its address
       spilled; a pointer local p = &m->cur[side] swaps the operands of that addu: 99.7%) */
    cur = m->cur[side];
    if (cur == -1) {
        func_00191510(&xz, &D_00484350[side].f90);
        c[0] = (int)xz.x / 1000;
        c[1] = (int)xz.z / 1000;
        /* the row part first (one expression evaluates the ?: first) */
        cur = (c[1] - 31) * 3;
        cur += (side == 0 ? c[0] - 51 : c[0] - 71);
    }
    if (m->cell[side][cur]) {
        col = cur % 3;
        row = cur / 3;
        i = n = 0;     /* (i = 0 before n = 0, the pointer m->cell[side] + i not folded) */
        for (; i < 8; i++) {
            if (!m->cell[side][i] && func_0011BAB0(i % 3 - col) + func_0011BAB0(i / 3 - row) < 2) {
                list[n++] = i;
            }
        }
        if (n > 0) {
            cur = list[n ? t339_rand() % n : 0];
        } else {
            for (i = 0; i < 8; i++) {
                cur = t339_rand() & 7;
                if (!m->cell[side][cur]) {
                    break;
                }
            }
            if (i >= 8) {
                return;
            }
        }
        m->cur[side] = cur;
    }
    xz.x = 515.0f + (cur % 3) * 10;
    xz.z = 315.0f + (cur / 3) * 10;
    if (side == 1) {
        xz.x += 200.0f;
    }
    xz.x *= 100.0f;
    xz.z *= 100.0f;
    func_0020FB70(e, &xz);
    g = &e->f20;   /* the goal's address before the character's */
    if (!(vu0Distance2XZ(&e->f14->f40, g) <= 250000.0f)) {
        func_0020D890(e);
    } else {
        func_00339C10(e);
    }
}
