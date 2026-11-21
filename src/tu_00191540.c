#include "common.h"

/* ---- s05: 0x191540, 4 args, store through 4th */
//@ func_00191540 0x191540
int func_00191540(int a, int b, int c, int *d) {
    *d = 1;
    return 0;
}

/* ---- s06: 0x191550, scratchpad writes */
//@ func_00191550 0x191550
void func_00191550(int x) {
    *(volatile int *)0x70000888 = x;
    *(volatile int *)0x7000088C = (0x18 >> x) & 1;
}
