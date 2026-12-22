/* tu_0033B5C0: written from scratch as a staging file (batch 264). The file map's row
   tu_0033B5C0 (0x33B5C0-0x33BAB0, 2 functions), the row before src/tu_0033BAB0.c. Boundary:
   docs/notes/batch264.md, "Unit boundary: tu_0033B5C0".

   The battle entries' routines of event modes 0 and 1 (tu_0020A1F0's func_0020CBF0 switches
   on D_004E2DC8[0]: 0 func_0033B5C0, 1 func_0033B6D0, 2 tu_00339C10, 3 tu_0033A180, 4
   tu_0033A640, 5 tu_0033AAC0). func_0033B5C0: a live entry runs the routine of its
   character kind (8..11, tu_002F5C40 / tu_002F75C0's functions); func_0033B6D0: the entry
   walks to the best item lying on the field (ItemModel.c's D_005A2450): of the nearest
   5 - (the player's level byte) items within 125000 the one of the highest kind (16 at once,
   15, 14, 13), to a point 300 behind it; with none it stands still.

   The entry view T33B5E is tu_0020A1F0.c's T20AE. No data of its own. */

#include "common.h"
#include "types.h"          /* Chara, QVec, D_004DEAB0, D_0038C9F0 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0DistanceXZ, vu0SubVector, vu0Normalize, vu0ScaleVector,
                               vu0AddVector */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_0020A1F0.c's T20AXZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T33B5XZ;

/* a unit slot (types.h Unit88, 0x88) as this unit writes it (tu_0020A1F0.c's T20AU) */
typedef struct {
    u8 pad00[0x38];
    T33B5XZ f38;        /* 0x38 goal point */
    u8 pad40[0x84 - 0x40];
    u32 f84;            /* 0x84 flags (0x10: walk to f38) */
} T33B5U; /* 0x88 */

/* the record a battle entry points to (e->f68; sc_ubase.h UBaseRec, tu_0020A1F0.c's T20ARec) */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C character kind */
} T33B5Rec;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct T33B5E {
    struct T33B5E *f00; /* 0x00 */
    struct T33B5E *f04; /* 0x04 */
    struct T33B5E *f08; /* 0x08 the entry it targets */
    struct T33B5E *f0C; /* 0x0C */
    T33B5U *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x68 - 0x18];
    T33B5Rec *f68;      /* 0x68 its record of D_004C7850 */
    u8 pad6C[0x78 - 0x6C];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[3];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xB8 - 0x7E];
    u32 fB8;            /* 0xB8 mode flags (4: side 0) */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T33B5E; /* 0xC0 */

/* an item on the field (ItemModel.c's ImItem, D_005A2450[16], 0x1A0) */
typedef struct {
    u8 pad000[0x150];
    QVec f150;          /* 0x150 position (its model's matrix row 3) */
    u8 pad160[0x19D - 0x160];
    u8 f19D;            /* 0x19D item kind */
    u8 pad19E;
    s8 used : 1;        /* 0x19F bit 0 */
} T33B5Item; /* 0x1A0 */

extern T33B5Item D_005A2450[16];    /* .bss ItemModel.c's items */

/* a player of the game state (types.h GsPlayer; tu_002B79A0.c's T2B79Pl) */
typedef struct {
    u32 f00;            /* 0x00 */
    u8 pad04[0x48 - 4];
} T33B5Pl; /* 0x48 */

/* the game state D_004DEAB0 as this unit reads it (types.h GameState) */
typedef struct {
    u8 pad0000[0x4340];
    T33B5Pl pl[2];      /* 0x4340 */
} T33B5Gs;

#define T33B5_GS ((T33B5Gs *)&D_004DEAB0)

/* the unit's boolean (tu_0020A1F0.c's T20ABool): a 0 / 1 value kept with branches */
typedef enum { T33B5_FALSE, T33B5_TRUE } T33B5Bool;

/* ---- functions of other units ---- */

void func_0020AA80(T33B5E *e);                      /* tu_0020A1F0.c (T20AE *) */
void func_0020EC00(T33B5E *e);                      /* tu_0020A1F0.c */
int func_0020EE40(T33B5E *e);                       /* tu_0020A1F0.c */
void func_0020F030(T33B5E *e, int b, int dbl);      /* tu_0020A1F0.c */
int func_0020F140(T33B5E *e);                       /* tu_0020A1F0.c */
void func_00210220(T33B5E *e);                      /* tu_0020A1F0.c */
void func_002F5DA0(T33B5E *e);                      /* tu_002F5C40.c (T2F5E *) */
void func_002F6B50(T33B5E *e);                      /* tu_002F5C40.c */
void func_002F7010(T33B5E *e);                      /* tu_002F5C40.c */
void func_002F7520(T33B5E *e);                      /* tu_002F75C0.c */

/* ---- helpers (tu_0020A1F0.c's forms) ---- */

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t33b5_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t33b5_state(T33B5E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* ---- functions ---- */

/* mode 0: a dead entry stands still; else the routine of its character kind */
//@ func_0033B5C0 0x33b5c0
void func_0033B5C0(T33B5E *e) {
    if (!func_0020F140(e)) {
        t33b5_stop(e->f14);
        return;
    }
    func_0020EE40(e);
    func_0020F030(e, 0, 1);
    if (e->f7D == 2) {
        func_0020AA80(e);
    } else if (e->f78 <= 0) {
        switch (e->f68->f1C) {
        case 8:
            func_002F6B50(e);
            break;
        case 9:
            func_002F7520(e);
            break;
        case 10:
            func_002F5DA0(e);
            break;
        case 11:
            func_002F7010(e);
            break;
        }
    }
}

/* mode 1: walk to the best of the nearest items (see the head comment) */
/* the square tables D_0038C9F0 seen from 0x780: 3-byte rows (tu_001BF8E0.c's T1BFSq) */
typedef struct {
    u8 pad[0x780];
    u8 r[1][3];
} T33B5SqTbl;
#define T33B5_SQ ((T33B5SqTbl *)D_0038C9F0)

/* walk to the point x / z */
static inline void t33b5_go(T33B5E *e, f32 x, f32 z) {
    T33B5U *u = e->f10;
    u->f38.x = x;
    u->f38.z = z;
    u->f84 |= 0x10;
}

/* event mode 1, the entry walks to the best of the nearest items on the field */
//@ func_0033B6D0 0x33b6d0
void func_0033B6D0(T33B5E *e) {
    u32 idx[5];
    QVec v;
    f32 dist[5];
    int j;
    u32 k;
    T33B5Item *it;
    int prio;
    u32 n;
    u32 best;
    QVec *pos;
    u32 i;
    int m;
    T33B5Bool side;
    u32 level;
    u32 id;
    f32 d;

    if (e->f78 > 0) {
        return;
    }
    if (e->fBC & 0x200000) {
        e->fBC &= ~0x200000;
        func_0020EC00(e);
        return;
    }
    if (e->fB8 & 4) {
        side = T33B5_FALSE;
    } else {
        side = T33B5_TRUE;
    }
    level = T33B5_SQ->r[T33B5_GS->pl[side].f00][0];
    pos = &e->f14->f40;
    /* the 5 nearest items, sorted by distance */
    for (m = 0; m < 5; m++) {
        idx[m] = 16;
        dist[m] = 125000.0f;
    }
    it = D_005A2450;
    for (k = 0; k < 16; k++, it++) {
        if (it->used) {
            d = vu0DistanceXZ(pos, &it->f150);
            for (j = 4; j >= 0; j--) {
                if (!(d < dist[j])) {
                    break;
                }
                if (j < 4) {
                    dist[j + 1] = dist[j];
                    idx[j + 1] = idx[j];
                }
                idx[j] = k;
                dist[j] = d;
            }
        }
    }
    /* the highest kind of the first 5 - level; the preset 5 and the reused d give the original's registers */
    best = 5;
    n = best - level;
    prio = 0;
    for (i = 0; i < n; i++) {
        id = *(u32 *)(u32)&idx[i]; /* the integer address keeps `addiu; lw 0` */
        if (id < 16) {
            switch (D_005A2450[id].f19D) {
            case 13:
                if (prio < 5) {
                    d = dist[i];
                    best = id;
                    prio = 5;
                }
                break;
            case 14:
                if (prio < 25) {
                    d = dist[i];
                    best = id;
                    prio = 25;
                }
                break;
            case 15:
                if (prio < 50) {
                    d = dist[i];
                    best = id;
                    prio = 50;
                }
                break;
            case 16:
                best = id;
                d = dist[i];
                prio = 100;
                i = n;
                break;
            }
        }
    }
    if (prio > 0) {
        QVec *q;
        d += 300.0f;
        q = &D_005A2450[best].f150;
        vu0SubVector(&v, q, pos);
        vu0Normalize(&v, &v);
        vu0ScaleVector(&v, &v, d);
        vu0AddVector(&v, pos, &v);
        t33b5_go(e, v.x, v.z);
        func_0020EE40(e);
        func_00210220(e);
    } else {
        t33b5_state(e, 0);
    }
}
