/* tu_0016B970: written from scratch in batch 210 (staging), promoted in batch 211. The file map's row
   0x16B970-0x16BB80 (3 functions); its own .bss D_0047C0E0 (0x47C0E0-0x47CFE0, the map's
   row); boundary: docs/notes/batch210.md, "Unit boundary: tu_0016B970".

   The pose history of the two players: 30 recorded poses per player (D_0047C0E0[2][30],
   0x40 bytes each, newest first), cleared (func_0016B970), pushed every frame
   (func_0016B9E0, both from tu_00151020's func_0015EE50) and read back by the clones that
   follow a player (func_0016BB50, tu_00151020.c's func_00159340). */

#include "common.h"
#include "types.h"          /* QVec, func_00118BC0 */
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

/* a recorded pose (tu_00151020.c's Pose40) */
typedef struct {
    QVec f00;           /* 0x00 position (Chara.f40) */
    QVec f10;           /* 0x10 rotation, .y = direction (Chara.f50) */
    f32 f20;            /* 0x20 the action's frame (Mov.f3C) */
    u8 pad24[8];
    u16 f2C;            /* 0x2C action id, 0xFFFF = none */
    u16 f2E;            /* 0x2E Mov.b9C_1 */
    QVec f30;           /* 0x30 (Chara.f1D0) */
} T16B9Pose; /* 0x40 */

/* ---- data (extern) ---- */

extern T16B9Pose D_0047C0E0[2][30];     /* .bss 0x47C0E0-0x47CFE0 */

/* ---- functions ---- */

/* clear player i's history */
//@ func_0016B970 0x16B970
void func_0016B970(int i)
{
    T16B9Pose *r = D_0047C0E0[i];
    int k;

    /* indexed: `r++` in the loop swaps the pointer and the counter (s1 / s0) */
    for (k = 0; k < 30; k++) {
        func_00118BC0(&r[k], 0x40);
        r[k].f2C = 0xFFFF;
    }
}

/* push a pose to the front of player i's history */
//@ func_0016B9E0 0x16B9E0
void func_0016B9E0(int i, QVec *pos, QVec *rot, QVec *v30, u16 act, int b, f32 t)
{
    /* the declarations in this order (a perm sweep: the counter in a2, the pointer in a0);
       the three vectors with vu0CopyVector (its fixed a2 moves rot to t2 at the entry) */
    int k;
    T16B9Pose *p;
    T16B9Pose *r = D_0047C0E0[i];

    for (k = 0, p = &r[29]; k < 29; k++, p--) {
        *p = *(p - 1);
    }
    vu0CopyVector(&r->f00, pos);
    vu0CopyVector(&r->f10, rot);
    vu0CopyVector(&r->f30, v30);
    r->f2C = act;
    r->f20 = t;
    r->f2E = b != 0;
}

/* pose k (0 = the newest) of player i */
//@ func_0016BB50 0x16BB50
T16B9Pose *func_0016BB50(int i, int k)
{
    return &D_0047C0E0[i][k];
}
