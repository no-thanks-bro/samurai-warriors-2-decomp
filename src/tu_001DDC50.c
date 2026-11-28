#include "common.h"
#include "tu_001DDC50.h"

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DDC50);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DDD50);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DDF60);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DE0A0);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DE500);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DE570);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DE600);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DE640);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DE780);

INCLUDE_ASM("asm/nonmatchings/tu_001DDC50", func_001DE860);

/* ---- s12: 0x1de880, gp-relative floats */
extern float D_0039C5AC;  /* gp-0x7944 */
extern float D_0039C5A8;  /* gp-0x7948 */
extern int D_0039C5A0;    /* gp-0x7950 */
//@ func_001DE880 0x1de880
int func_001DE880(float t) {
    D_0039C5A0 = 0;
    D_0039C5AC += t;
    D_0039C5A8 += t;
    return 0;
}
