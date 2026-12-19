/* tu_00143B50: written from scratch as a staging file (batch 270). The file map's row
   tu_00143B50 (0x143B50-0x143B80, 1 function), before src/tu_00143B80.c.
   Boundary: docs/notes/batch270.md, "Unit boundary: tu_00143B50".

   func_00143B50: 1 when the library call func_001256A8 returns 0 or less. No data. */

#include "common.h"

int func_001256A8(void);        /* library code (asm) */

/* ---- this unit ---- */

//@ func_00143B50 0x143B50
int func_00143B50(void)
{
    return func_001256A8() <= 0;
}
