#include "common.h"

INCLUDE_ASM("asm/nonmatchings/im_main", func_00223270);

INCLUDE_ASM("asm/nonmatchings/im_main", func_00223340);

INCLUDE_ASM("asm/nonmatchings/im_main", func_002233B0);

/* ---- s14: 0x2233d0, two calls, !(x & 8) */
typedef struct { int flags; int pad[15]; } Big_597ab0;
extern Big_597ab0 D_00597AB0;
extern void func_00229260(Big_597ab0 *);
extern void func_0022A880(Big_597ab0 *);
//@ func_002233D0 0x2233d0
int func_002233D0(void) {
    func_00229260(&D_00597AB0);
    func_0022A880(&D_00597AB0);
    return !(D_00597AB0.flags & 8);
}
