/* tu_00196D40: written from scratch as a staging file (batch 268). The file map's row
   tu_00196D40 (0x196D40-0x196E60, 2 functions), between the row tu_00196C20 (Stage.c's tail)
   and src/tu_00196E60.c. Boundary: docs/notes/batch268.md, "Unit boundary: tu_00196D40".

   Two VU0 box helpers, written as inline asm in the vu0.h manner (".set noreorder" blocks;
   the `addi` lines are the original's hand-written text): func_00196D40 writes the eight
   corners of the box b (min at 0, max at 0x10) to d[8]; func_00196DB0 transforms the corners
   of the box s by the matrix m and stores their bounding box in d (StgTexture.c's object
   boxes). No data. */

#include "common.h"
#include "types.h"          /* QVec */
#include "vu0.h"            /* VU0_NR / VU0_RE */

/* ---- this unit ---- */

/* the eight corners of the box b (vf3 = min, vf10 = max); global: static, func_00196DB0 falls
   to 57.1% (batch 259) */
//@ func_00196D40 0x196D40
void func_00196D40(void *d, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf3, 0x0(%1)\n"
        "lqc2 $vf10, 0x0(%2)\n"
        "vmove.xyzw $vf4, $vf3\n"
        "vmove.xyzw $vf5, $vf3\n"
        "vmove.xyzw $vf6, $vf3\n"
        "vmove.xyzw $vf7, $vf10\n"
        "vmove.xyzw $vf8, $vf10\n"
        "vmove.xyzw $vf9, $vf10\n"
        "vmove.y $vf5, $vf10\n"
        "vmove.yz $vf6, $vf10\n"
        "vmove.yz $vf7, $vf3\n"
        "vmove.y $vf8, $vf3\n"
        "vmove.z $vf4, $vf10\n"
        "vmove.z $vf9, $vf3\n"
        "sqc2 $vf3, 0x0(%0)\n"
        "sqc2 $vf4, 0x10(%0)\n"
        "sqc2 $vf5, 0x20(%0)\n"
        "sqc2 $vf6, 0x30(%0)\n"
        "sqc2 $vf7, 0x40(%0)\n"
        "sqc2 $vf8, 0x50(%0)\n"
        "sqc2 $vf9, 0x60(%0)\n"
        "sqc2 $vf10, 0x70(%0)\n"
        VU0_RE : : "r"(d), "r"(b), "r"((u8 *)b + 0x10) : "memory");
}

/* the bounding box d (min at 0, max at 0x10) of the box s transformed by the matrix m */
//@ func_00196DB0 0x196db0
void func_00196DB0(void *d, void *m, void *s)
{
    QVec c[8];

    func_00196D40(c, s);
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "vmulax.xyzw $ACC, $vf4, $vf8x\n"
        "vmadday.xyzw $ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw $ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "addi %2, %2, 0x10\n"
        "vmove.xyzw $vf11, $vf9\n"
        "vmove.xyzw $vf12, $vf9\n"
        "addi $7, $0, 7\n"
        "1:\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "vmulax.xyzw $ACC, $vf4, $vf8x\n"
        "vmadday.xyzw $ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw $ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "addi $7, $7, -1\n"
        "vmini.xyz $vf11, $vf11, $vf9\n"
        "vmax.xyz $vf12, $vf12, $vf9\n"
        "addi %2, %2, 0x10\n"
        "bne $0, $7, 1b\n"
        "vnop\n"
        "sqc2 $vf11, 0x0(%0)\n"
        "sqc2 $vf12, 0x0(%3)\n"
        VU0_RE : : "r"(d), "r"(m), "r"(c), "r"((u8 *)d + 0x10) : "memory", "$7");
}
