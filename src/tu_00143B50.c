/* tu_00143B50.c - 0x143B50-0x143B80. func_00143B50: 1 when the library call func_001256A8 returns 0
   or less. */

#include "common.h"

int func_001256A8(void);        /* library code */

//@ func_00143B50 0x143B50
int func_00143B50(void)
{
    return func_001256A8() <= 0;
}
