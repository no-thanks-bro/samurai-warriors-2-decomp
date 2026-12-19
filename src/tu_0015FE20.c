/* tu_0015FE20: written from scratch as a staging file (batch 266). The file map's row
   tu_0015FE20 (0x15FE20-0x15FFD0, 5 functions), between the asm row tu_0015FB70 and the
   staged tu_0015FFD0 (staging/tu_0015FFD0.c). Boundary: docs/notes/batch266.md, "Unit
   boundary: tu_0015FE20".

   A small game state of its own (the five entries have no callers: they sit in the state
   table in .data, like StateInitialize.c's): two empty entries, the update (waits for the
   BGM fade, restores the sound volumes and requests mode 1, then steps the mode block),
   the init (soft reset off, BGM fade, LINKDATA reads finished, the battle / player resets,
   the vsync callback cleared) and the exit (soft reset on again).

   Data used: none of its own. */

#include "common.h"
#include "types.h"
#include "linkdata.h"
#include "SeManager.h"
#include "tu_0017BFE0.h"

/* ---- externs ---- */

extern u8 D_004E18F2[];         /* .bss the BGM volume byte (StateConfig.c) */

/* tu_001A1EB0.c (asm, parked) */
void func_001A72A0(void);
void func_001A50E0(void);
/* tu_00245B50 (asm) */
void func_00245B60(void);

/* ---- helpers ---- */

/* request mode m unless one is pending (staging/tu_0015FFD0.c tt_mode_req) */
static inline void t15e_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* advance the mode block (staging/tu_0015FFD0.c tt_mode_step) */
static inline void t15e_mode_step(void) {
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

/* ---- functions ---- */

//@ func_0015FE20 0x15FE20
static void func_0015FE20(void) {
}

//@ func_0015FE30 0x15FE30
static void func_0015FE30(void) {
}

/* update: once the BGM has faded out, restore the volumes and go to mode 1 */
//@ func_0015FE40 0x15FE40
static int func_0015FE40(void) {
    if (!func_0017C020()) {
        func_0017C270(D_004E18F2[0], 1);
        func_00245070(D_004E18F3[0]);
        t15e_mode_req(1);
        t15e_mode_step();
    }
    return 1;
}

/* init */
//@ func_0015FF30 0x15FF30
static void func_0015FF30(void) {
    func_00103810(0);
    func_0017C0E0(1);
    func_0017C0C0();
    func_00102960();
    func_00102930(1);
    D_004E5BCE[0] = 0;
    D_004E5BCC[0] = 1;
    func_001A72A0();
    func_001A50E0();
    func_001BF220();
    func_00245B60();
    func_00102380(NULL);
}

/* exit */
//@ func_0015FFB0 0x15FFB0
static void func_0015FFB0(void) {
    func_00103810(1);
}
