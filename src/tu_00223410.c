/* tu_00223410: written from scratch as a staging file (batch 270). The file map's row
   tu_00223410 (0x223410-0x223470, 2 functions), between src/im_main.c and
   src/im_manager.c. Boundary: docs/notes/batch270.md, "Unit boundary: tu_00223410".

   func_00223410 runs the im_manager object's draw step (func_00229370) on the game's one
   instance D_00597AB0 (the object im_main.c works on); func_00223430 stops the two looping
   sounds (im_manager.c's func_0022AAF0) and plays sound 5. No data. */

#include "common.h"
#include "SeManager.h"      /* func_00244890 */
#include "im_manager.h"     /* Im */

extern Im D_00597AB0;       /* .bss: the im_manager object (im_main.c's extern) */

void func_00229370(Im *m);  /* im_manager.c (its Scr is a typedef of Im) */
void func_0022AAF0(void);   /* im_manager.c */

/* ---- this unit ---- */

//@ func_00223410 0x223410
void func_00223410(void)
{
    func_00229370(&D_00597AB0);
}

//@ func_00223430 0x223430
void func_00223430(void)
{
    func_0022AAF0();
    func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
}
