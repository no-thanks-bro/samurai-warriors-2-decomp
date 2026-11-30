#include "common.h"
#include "MiniMap.h"      /* func_00218550 (batch 87) */

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196E60);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196E80);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196EA0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196EC0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196EE0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196F70);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196F80);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196FA0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00196FB0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197000);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197010);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197060);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197070);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_001971B0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_001971E0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197210);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_001972A0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_001972D0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197320);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197370);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_001973E0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197400);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197570);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_001975B0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_001975E0);

/* ---- s15: 0x197620, loop with 2 sq saves, inline helper, break */
typedef struct { u8 pad[0x40]; u8 sub[0x29]; u8 f69; } Obj_197620;
extern Obj_197620 *D_004DEA10[32];
inline int idle_197620(Obj_197620 *o) { return !(o->f69 & 7); }
//@ func_00197620 0x197620
void func_00197620(void) {
    Obj_197620 **pp = D_004DEA10;
    int i;
    for (i = 0; i < 32; i++, pp++) {
        if (!*pp) {
            break;
        }
        if (idle_197620(*pp)) {
            func_00218550((*pp)->sub);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197690);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197790);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197850);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197860);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197980);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_001979D0);

INCLUDE_ASM("asm/nonmatchings/tu_00196E60", func_00197A10);
