#include "common.h"
#include "tu_0018C480.h"   /* func_0018C7C0 / func_0018C8C0 (batch 113) */

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C480);

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C4F0);

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C560);

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C570);

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C5C0);

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C640);

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C740);

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C7C0);

/* ---- s11: 0x18c890, float, R5900 mula/madd */
typedef struct { float x, y; } V2;
//@ func_0018C890 0x18c890
float func_0018C890(V2 *a, V2 *b) {
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    return dx * dx + dy * dy;
}

INCLUDE_ASM("asm/nonmatchings/tu_0018C480", func_0018C8C0);
