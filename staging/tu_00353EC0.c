/* tu_00353EC0 (0x353EC0-0x354200, one function): written in batch 270, parked standalone in batch
   263, matched in batch 332 (Part J). Between tu_00352ED0.c and SceneLoading.c.

   Data: .rodata 0x39B5C0-0x39B5E0 from C (the jump table jtbl_0039B5C0, 6 entries); the two
   weight rows D_00370000 (.data, 0x30 bytes) stay extern. */

#include "common.h"
#include "types.h"          /* Chara, QVec */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector, vu0Distance2XZ */

/* tu_0020A1F0.c's battle entry (its T20AE, 0xC0; D_004E5BE0.e[k]) and unit (T20AU, 0x88)
   seen from here */
typedef struct {
    u8 pad00[0x84];
    u32 f84;            /* 0x84 flags */
} T353U;
typedef struct T353E {
    u8 pad00[8];
    struct T353E *f08;  /* 0x08 the entry it targets */
    u8 pad0C[4];
    T353U *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x7D - 0x18];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xB8 - 0x7E];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T353E; /* 0xC0 */
extern T353E D_004F5940[];          /* .bss = D_004E5BE0.e (tu_0020A1F0.c's second symbol) */

/* the two weight rows, copied word by word into a local (guide §6, the lwc1 / swc1 copy) */
typedef struct {
    int v[2][6];
} T353W;
extern int D_00370000[];            /* .data 0x370000-0x370030 */

/* tu_0020A1F0.c (T20AE *) */
void func_0020D840(T353E *e, int k);
int func_0020EE40(T353E *e);
void func_00210220(T353E *e);
void func_00278750(T353E *e, int k);    /* tu_00277F50 */

/* ---- helpers (tu_0020A1F0.c's forms) ---- */

/* the game's LCG on the scratchpad seed (tu_0020A1F0.c's t20a_rand) */
static inline u32 t353_rand(void)
{
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* stop the character (t20a_stop) */
static inline void t353_stop(Chara *c)
{
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* set the target entry; a new target clears fBC bit 1 (t20a_target) */
static inline void t353_target(T353E *e, T353E *t)
{
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* clear the state field and set the state byte (t20a_state) */
static inline void t353_state(T353E *e, u8 k)
{
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* ---- functions ---- */

/* One step of a battle entry whose unit has flag 0x200 (tu_0020A1F0.c's func_0020C8D0 calls it):
   stop the character and take the first live entry from index 4 on as the target (none, or its
   unit flagged 2: drop the unit's flag and the target); closer than 600 to it pick an action at
   random from one of the two weight rows (by the entry's flag 0x200), else walk (func_00210220).
   `i = sum = 0` in one statement keeps the original's unfolded `&w.v[k][i]` set-up (as in
   SceneMugenSel.c's func_00325E50). */

//@ func_00353EC0 0x353EC0
void func_00353EC0(T353E *e)
{
    T353W w = *(T353W *)D_00370000;
    T353E *p;
    u32 i;
    u32 r;
    u32 sum;

    t353_stop(e->f14);
    for (p = &D_004F5940[4], i = 4; i < 143; i++, p++) {
        if (p->fB8 & 0x8000) {
            break;
        }
    }
    if (i >= 143 || (p->f10->f84 & 2)) {
        if (e->f10) {
            e->f10->f84 &= ~0x200;
        }
        t353_target(e, NULL);
        return;
    }
    t353_target(e, p);
    func_0020EE40(e);
    if (vu0Distance2XZ(&e->f14->f40, &p->f14->f40) < 360000.0f) {
        int k = !(e->fB8 & 0x200);  /* before the draw: its flag load comes first */

        r = t353_rand() % 100;
        for (i = sum = 0; i < 6; i++) {
            sum += w.v[k][i];
            if (r < sum) {
                break;
            }
        }
        t353_state(e, 2);
        switch (i) {
        case 0:
            func_0020D840(e, 1);
            break;
        case 1:
            func_00278750(e, 0);
            break;
        case 2:
            func_00278750(e, 1);
            break;
        case 3:
            func_00278750(e, 2);
            break;
        case 4:
            func_0020D840(e, 2);
            break;
        case 5:
            func_00278750(e, 7);
            break;
        }
    } else {
        func_00210220(e);
    }
}
