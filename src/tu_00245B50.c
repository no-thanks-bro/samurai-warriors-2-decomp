/* tu_00245B50.c - 0x245B50-0x245B90: func_00245B50: an empty hook (tu_00100240.c's start-up
   calls it); func_00245B60 stops the sound of the current scene (SeManager.c's func_002447C0 /
   func_00244920). */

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
