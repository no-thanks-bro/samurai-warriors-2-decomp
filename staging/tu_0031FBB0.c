/* tu_0031FBB0: written from scratch as a staging file (batch 246). The file map's row
   tu_0031FBB0 (0x31FBB0-0x31FC30, 4 functions), directly before saveload.c (0x31FC30).

   The four functions are saveload.c's callbacks: saveload.c stores their addresses in the
   SaveLoad block's callback word (SaveLoad.f94 = func_0031FC10 / 0x31FC20 / 0x31FBB0 /
   0x31FBE0 in func_00320D20, func_00321440 and func_00323280) and calls it with the block
   (D_005EC5E0). Nothing else uses them, they write SaveLoad words (0x70, 0x88) and the
   game state byte D_004E18C5, and they have no data of their own: most likely the head of
   saveload.c itself (docs/notes/batch246.md, "Unit boundary: tu_0031FBB0").

   Data used: .bss D_004E18C5 (types.h; the game state's f2E15) - extern. */

#include "common.h"

/* saveload.c's SaveLoad block (0x98, D_005EC5E0) as these callbacks see it */
typedef struct {
    u8 pad00[0x70];
    int f70;            /* 0x70 */
    u8 pad74[0x88 - 0x74];
    int f88;            /* 0x88 */
    u8 pad8C[0x98 - 0x8C];
} T31FBSl; /* 0x98 */

extern u8 D_004E18C5[];         /* .bss (types.h: sc_ctrl.c, StateShop.c) */

int func_001A60E0(int c);       /* tu_001A1EB0: unlock character c */

//@ func_0031FBB0 0x31FBB0
void func_0031FBB0(T31FBSl *s) {
    s->f88 = 2;
    func_001A60E0(4);
    func_001A60E0(0xB);
}

//@ func_0031FBE0 0x31FBE0
void func_0031FBE0(T31FBSl *s) {
    s->f88 = 3;
    func_001A60E0(0xE);
}

//@ func_0031FC10 0x31FC10
void func_0031FC10(T31FBSl *s) {
    D_004E18C5[0] = 0;
}

//@ func_0031FC20 0x31FC20
void func_0031FC20(T31FBSl *s) {
    s->f70 = 1;
}
