/* tu_001DE8B0: written from scratch as a staging file (batch 268). The file map's row
   tu_001DE8B0 (0x1DE8B0-0x1DEA00, 4 functions), between src/tu_001DDC50.c and
   src/tu_001DEA00.c. Boundary: docs/notes/batch268.md, "Unit boundary: tu_001DE8B0".

   func_001DE8B0: after an event, the BGM volume back (tu_0031DDD0) and the event bit of the
   game-state flag word cleared (StateBattle.c). The other three are the event script's
   argument readers (tu_001DEA00.c, tu_001E2F60.c, im_manager.c, tu_0027B5C0.c):
   func_001DE8F0 copies one argument of a kind (0..8) from the stream and returns the stream
   past it, func_001DE990 reads a command's start time, func_001DE9D0 is the number of the
   highest set bit plus one. func_001DE8F0's switch owns the jump table jtbl_0037AF20
   (.rodata 0x37AF20-0x37AF50). */

#include "common.h"
#include "types.h"          /* D_004E2F70, func_001DE990 */
#include "tu_0031DDD0.h"    /* func_0031DF80 */

/* ---- this unit ---- */

//@ func_001DE8B0 0x1DE8B0
void func_001DE8B0(void)
{
    func_0031DF80();
    D_004E2F70[0] &= ~0x10000000;
}

/* copy one argument of kind a from p to dst; returns p + b. a and b are u8: the entry's two
   andi say nothing (an int with casts gives the same code here), but func_001DE990 below
   loads its byte arguments in the original's order only with u8 parameters (53.3% with int;
   the callers in other units declare int - see docs/notes/batch268.md) */
//@ func_001DE8F0 0x1DE8F0
u8 *func_001DE8F0(void *dst, u8 *p, u8 a, u8 b)
{
    switch (a) {
    case 0:
        *(u8 *)dst = *(u8 *)p;
        break;
    case 1:
        *(s16 *)dst = *(s16 *)p;
        break;
    case 2:
        *(s32 *)dst = *(s32 *)p;
        break;
    case 3:
        *(u8 *)dst = *(u8 *)p;
        break;
    case 4:
        *(u16 *)dst = *(u16 *)p;
        break;
    case 5:
        *(u32 *)dst = *(u32 *)p;
        break;
    case 6:
        *(f32 *)dst = *(f32 *)p;
        break;
    case 7:
    case 8:
        *(u32 *)dst = *(u32 *)p;
        break;
    default:
        *(u16 *)dst = *(u16 *)p;
        break;
    }
    return p + b;
}

/* a command's start time: its first argument (tu_001DEA00.c's func_001E1600 form) */
//@ func_001DE990 0x1DE990
f32 func_001DE990(u8 *c)
{
    f32 t;
    u8 *q = c + c[6];

    func_001DE8F0(&t, c + q[7] + 7, c[7], q[7]);
    return t;
}

/* the number of the highest set bit of n plus one (0 for n = 0) */
//@ func_001DE9D0 0x1DE9D0
int func_001DE9D0(int n)
{
    int i;

    for (i = 31; i >= 0; i--) {
        if (n & (1 << i)) {
            break;
        }
    }
    return i + 1;
}
