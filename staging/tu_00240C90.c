/* tu_00240C90: written from scratch as a staging file (batch 270). The file map's row
   tu_00240C90 (0x240C90-0x240CE0, 5 functions), between the row tu_00240BA0
   (staging/tu_00240BA0.c) and src/tu_00240CE0.c. Boundary: docs/notes/batch270.md,
   "Unit boundary: tu_00240C90".

   Game mode 6's five handlers (the mode table entry at .rodata 0x3743D8: id, then start /
   end / update / draw / after-draw at 0x3743DC..0x3743EC, read by tu_00100240.c's mode
   loop): all empty, the update says "done" (1). No data. */

#include "common.h"

/* ---- this unit ---- */

//@ func_00240C90 0x240C90
void func_00240C90(void)
{
}

//@ func_00240CA0 0x240CA0
void func_00240CA0(void)
{
}

//@ func_00240CB0 0x240CB0
int func_00240CB0(void)
{
    return 1;
}

//@ func_00240CC0 0x240CC0
void func_00240CC0(void)
{
}

//@ func_00240CD0 0x240CD0
void func_00240CD0(void)
{
}
