#include "common.h"
#include "types.h"
#include "vu0.h"
#include "macros.h"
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

/* ---- the stage's two matrix tables, D_004DDFC0.a[k] / .b[k] (10 each per stage side k;
   Stage.c calls func_00197070(k)); the getters index them by the scratchpad word 0x88C */
typedef enum { T196_0 } T196Idx;    /* batch 97: the loop counter (guide §6 "Loop pragmas as plain C" (A)) */
typedef struct { QVec m[4]; } T196Mat;
typedef struct { u8 pad[0x30]; T196Mat a[2][10]; T196Mat b[2][10]; } T196Mats;
extern T196Mats D_004DDFC0;
void *func_002210F0(int a, int i);                              /* StgAmbient, parked */
void func_001434E8(void *d, void *s, void *a, void *b);         /* libvu0_00142E30 (gcc) */
void func_001435A8(void *d, void *s, void *a, void *b, void *c); /* libvu0_00142E30 (gcc) */
#define T196_SPR ((void *)0x700000C0)

/* batch 97: the enum counter keeps the constant-init guard while a / b stay pointer IVs; the
   matrix declared second (m) gets the lower stack slot */
//@ func_00197070 0x197070
void func_00197070(int k) {
    T196Mat v;
    T196Mat m;
    T196Idx i;
    T196Mat *a;
    T196Mat *b;
    void *p;
    a = D_004DDFC0.a[k];
    b = D_004DDFC0.b[k];
    for (i = 0; i < 10; i++, a++, b++) {
        p = func_002210F0(1, i);
        func_001434E8(&v, (u8 *)D_0039C640 + 0x10, T196_SPR, T196_SPR);
        func_001435A8(&m, func_002210F0(2, i), T196_SPR, T196_SPR, p);
        vu0MulMatrix(a, &m, &v);
        func_001435A8(b, T196_SPR, T196_SPR, T196_SPR, p);
    }
}

//@ func_001971B0 0x1971B0
T196Mat *func_001971B0(void) {
    return D_004DDFC0.b[SPR(int, 0x88C)];
}

//@ func_001971E0 0x1971E0
T196Mat *func_001971E0(void) {
    return D_004DDFC0.a[SPR(int, 0x88C)];
}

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
