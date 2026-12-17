/* tu_00243DB0: the file map's row 0x243DB0-0x243FC0 (2 functions), a small C unit of its own
   since batch 157 (the C was drafted in batch 158, docs/notes/batch158.md "What remains").

   The officers' fight routine of character kind 4 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T243DE = tu_002413E0.c's T241E): tu_0020A1F0's
   func_0020C430 calls the dispatcher func_00243F20, which switches on the distance class
   e->f7C (0..3) as the other kind files do. The twin of tu_00241190 (kind 7) with the
   helpers of the row tu_002B8AF0 (func_002B8BA0 / 8C40 / 8DF0) and no stage test.

   No data of its own. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88 */
#include "macros.h"         /* SPR */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T243DXZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T243DE {
    struct T243DE *f00; /* 0x00 */
    struct T243DE *f04; /* 0x04 */
    struct T243DE *f08; /* 0x08 the entry it targets */
    struct T243DE *f0C; /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T243DXZ f18;        /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T243DXZ f30;        /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[2];
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xBC - 0x7E];
    u32 fBC;            /* 0xBC flags */
} T243DE; /* 0xC0 */

/* ---- functions of other units ---- */

u8 *func_001F96F0(T243DE *e);                       /* tu_001F6F20.c (T1F6E *) */
void func_0020EC00(T243DE *e);                      /* tu_0020A1F0.c (T20AE *) */
int func_00242860(T243DE *e, f32 *out);             /* tu_002413E0.c (T241E *) */
int func_00242E20(T243DE *e);
void func_00243600(T243DE *e, int b);
int func_002436B0(T243DE *e);
void func_002B8BA0(T243DE *e);                      /* tu_002B8AF0 (asm) */
void func_002B8C40(T243DE *e, int k);               /* tu_0020A1F0.c has (T20AE *, int) */
void func_002B8DF0(T243DE *e);

/* ---- this unit ---- */

static void func_00243DB0(T243DE *e);
void func_00243F20(T243DE *e);

/* ---- helpers (tu_002413E0.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form */
static inline u32 t243d_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t243d_chance(u32 n) {
    if (t243d_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* ---- functions ---- */

//@ func_00243DB0 0x243db0
static void func_00243DB0(T243DE *e) {
    f32 f;
    u8 *p;
    if (func_00242860(e, &f)) {
        p = func_001F96F0(e);
        if (t243d_chance((int)((int)p[0] * f))) {
            func_002B8C40(e, 0);
        } else if (t243d_chance((int)((int)p[1] * f))) {
            func_002B8C40(e, 1);
        } else if (!func_00242E20(e)) {
            if (t243d_chance(p[3])) {
                func_002B8BA0(e);
            } else {
                func_0020EC00(e);
            }
        }
    }
}

//@ func_00243F20 0x243f20
void func_00243F20(T243DE *e) {
    switch (e->f7C) {
    case 0:
        func_00243DB0(e);
        break;
    case 1:
        func_002B8DF0(e);
        break;
    case 2:
        func_00243600(e, 0);
        break;
    case 3:
        if (!func_002436B0(e)) {
            func_00243600(e, 0);
        }
        break;
    }
}
