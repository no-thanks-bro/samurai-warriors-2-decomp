#include "common.h"
#include "macros.h"           /* MIN; macros.h .. font.h: the parked func_002C04C0 needs them */
#include "types.h"            /* (nonmatching/tu_002BBF00/func_002C04C0.c, batch 117) */
#include "vu0.h"
#include "font.h"             /* func_001475B0 / 0x146630, D_0047C0A4 .. D_0047C0CC */
#include "ScenePreBattle.h"   /* D_005C5420 (batch 75) */

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BBF00);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BBF90);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BC010);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BC070);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BCAC0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BCC40);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BD0F0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BD6C0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BDA50);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BDFE0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BE460);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BEDC0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BEE40);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BF6C0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002BFA60);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C0190);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C0460);

/* func_002DA990: ScenePreBattle.h (batch 87) */
/* D_005C5420: ScenePreBattle.h (batch 75) */
extern int D_005C4D40[4];
//@ func_002C0490 0x2c0490
void func_002C0490(int p0, u8 p1, u8 p2, u8 p3, int p4, struct PbTeam *t) {
    func_002DA990(p0, p1, p2, p3, p4, t);
    D_005C4D40[0] = D_005C5420[0];
}

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C04C0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C1570);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C1A70);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C1AE0);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C1E50);

INCLUDE_ASM("asm/nonmatchings/tu_002BBF00", func_002C1FA0);
