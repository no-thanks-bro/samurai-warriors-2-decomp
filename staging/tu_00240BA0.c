/* tu_00240BA0: written from scratch as a staging file (batch 270). The file map's row
   tu_00240BA0 (0x240BA0-0x240C90, 5 functions), between src/tu_0023C8C0.c and
   src/tu_00240CE0.c. Boundary: docs/notes/batch270.md, "Unit boundary: tu_00240BA0".

   Game mode 0x13's five handlers (the mode table entry at .rodata 0x3745AC: id, then start /
   end / update / draw / after-draw at 0x3745B0..0x3745C0, read by tu_00100240.c's mode
   loop): the start requests mode 1 at once and takes it (no screen of its own); the update
   says "done" (1); the other three do nothing. No data of its own. */

#include "common.h"
#include "types.h"          /* D_0039C894, MODE_NONE */

/* ---- helpers ---- */

/* request mode m unless one is pending (tu_0023C8C0.c's t23_mode_req). The volatile store
   keeps it and makes the mode step below reload every word, as the original does (a plain
   store: 47.7%; guide §6 "StateBattle (batch 59)") */
static inline void t240_mode_req(int m)
{
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        *(volatile int *)&D_0039C894.next = m;
    }
}

/* take the requested mode (tu_0023C8C0.c's t23_mode_step) */
static inline void t240_mode_step(void)
{
    if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.req;
        D_0039C894.next = MODE_NONE;
    } else {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.next;
        D_0039C894.next = D_0039C894.req;
    }
}

/* ---- this unit ---- */

//@ func_00240BA0 0x240BA0
void func_00240BA0(void)
{
    t240_mode_req(1);
    t240_mode_step();
}

//@ func_00240C50 0x240C50
void func_00240C50(void)
{
}

//@ func_00240C60 0x240C60
int func_00240C60(void)
{
    return 1;
}

//@ func_00240C70 0x240C70
void func_00240C70(void)
{
}

//@ func_00240C80 0x240C80
void func_00240C80(void)
{
}
