/* tu_00241190: the file map's row 0x241190-0x2413E0 (2 functions), a small C unit of its own
   since batch 157 (the C was drafted in batch 158, docs/notes/batch158.md "What remains";
   no evidence ties it to tu_00240CE0 before it or tu_002413E0 after it).

   The officers' fight routine of character kind 7 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T2411E = tu_002413E0.c's T241E, tu_00240CE0.c's T240E):
   tu_0020A1F0's func_0020C430 calls the dispatcher func_00241300, which switches on the
   distance class e->f7C (0..3) as the other kind files do. A thin routine over the helpers
   of the rows 0x2B6E30-0x2B9xxx (func_002B82D0 / 8410 / 8450 / 8730) and tu_002413E0's.

   No data of its own. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88, D_004E2F70, D_004E2DC8 */
#include "macros.h"         /* SPR */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T2411XZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T2411E {
    struct T2411E *f00; /* 0x00 */
    struct T2411E *f04; /* 0x04 */
    struct T2411E *f08; /* 0x08 the entry it targets */
    struct T2411E *f0C; /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T2411XZ f18;        /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T2411XZ f30;        /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[2];
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xBC - 0x7E];
    u32 fBC;            /* 0xBC flags */
} T2411E; /* 0xC0 */

/* ---- functions of other units ---- */

u8 *func_001F96F0(T2411E *e);                       /* tu_001F6F20.c (T1F6E *) */
void func_0020EC00(T2411E *e);                      /* tu_0020A1F0.c (T20AE *) */
int func_00242860(T2411E *e, f32 *out);             /* tu_002413E0.c (T241E *) */
int func_00242E20(T2411E *e);
void func_00243600(T2411E *e, int b);
int func_002436B0(T2411E *e);
void func_002B82D0(T2411E *e);                      /* tu_002B8110 (asm) */
void func_002B8410(T2411E *e);
void func_002B8450(T2411E *e, int k);               /* tu_0020A1F0.c has (T20AE *, int) */
void func_002B8730(T2411E *e);                      /* tu_002B85C0 (asm) */
void func_0033B430(T2411E *e, int k);               /* tu_0033AAC0 (asm); tu_0020A1F0.c has (T20AE *, int) */

/* ---- this unit ---- */

static void func_00241190(T2411E *e);
void func_00241300(T2411E *e);

/* ---- helpers (tu_002413E0.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form */
static inline u32 t2411_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t2411_chance(u32 n) {
    if (t2411_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* ---- functions ---- */

//@ func_00241190 0x241190
static void func_00241190(T2411E *e) {
    f32 f;
    u8 *p;
    if (func_00242860(e, &f)) {
        p = func_001F96F0(e);
        if (t2411_chance((int)((int)p[0] * f))) {
            func_002B8450(e, 0);
        } else if (t2411_chance((int)((int)p[1] * f))) {
            func_002B8410(e);
        } else if (!func_00242E20(e)) {
            if (t2411_chance(p[3])) {
                func_002B82D0(e);
            } else {
                func_0020EC00(e);
            }
        }
    }
}

//@ func_00241300 0x241300
void func_00241300(T2411E *e) {
    if ((D_004E2F70[0] & 8) && D_004E2DC8[0] == 5) {
        func_0033B430(e, 0);
        return;
    }
    switch (e->f7C) {
    case 0:
        func_00241190(e);
        break;
    case 1:
        func_002B8730(e);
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
