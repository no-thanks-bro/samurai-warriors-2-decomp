/* tu_00245B50: written from scratch as a staging file (batch 270). The file map's row
   tu_00245B50 (0x245B50-0x245B90, 2 functions), between src/SeManager.c and
   src/tu_00245B90.c. Boundary: docs/notes/batch270.md, "Unit boundary: tu_00245B50".

   func_00245B50: an empty hook (tu_00100240.c's start-up calls it); func_00245B60 stops
   the sound of the current scene (SeManager.c's func_002447C0 / func_00244920). No data. */

#include "common.h"
#include "SeManager.h"      /* func_002447C0 */

void func_00244920(void);   /* SeManager.c */

/* ---- this unit ---- */

//@ func_00245B50 0x245B50
void func_00245B50(void)
{
}

//@ func_00245B60 0x245B60
void func_00245B60(void)
{
    func_002447C0();
    func_00244920();
}
