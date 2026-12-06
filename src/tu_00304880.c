#include "common.h"

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00304880);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00304910);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00304960);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_003049E0);

/* parked 69.7% (nonmatching/tu_00304880/func_00304AB0.c): MATCHES once func_003024E0
   (tu_00302200) is a static C function in front of it - the two units look like one file */
INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00304AB0);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00304BE0);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00304F40);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_003050A0);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00305180);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00305220);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_003053F0);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_003054A0);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_003054D0);

typedef struct { int a[8]; } Blk;
extern Blk D_005EBF50;
extern void func_00302C20(Blk *, int);
//@ func_00305500 0x305500
void func_00305500(int x) {
    func_00302C20(&D_005EBF50, x);
}

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00305530);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00305590);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_003055C0);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_00305610);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_003057F0);

INCLUDE_ASM("asm/nonmatchings/tu_00304880", func_003059A0);
