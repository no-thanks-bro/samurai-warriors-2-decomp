/* BriefingCmnParts.c -- 0x31DD00-0x31DDD0 (3 functions, 0xD0 bytes).
   Batch 2 decomp, promoted to src/; functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 3/3 MATCH with the harness defaults (config/compiler.txt).

   Data owned by this unit:
     .rodata 0x398B80 (0x13, align 16)  "BriefingCmnParts.c" -- emitted by func_0031DD00
     .bss    0x5EC5DC (4)               D_005EC5DC, the loaded LINKDATA buffer. Addressed with
             lui/%lo although it is 4 bytes: the original object was not small data (its
             neighbours 0x5EC5D8 and 0x5EC5E0.. are 4-byte absolute .bss objects too), so it is
             declared as an incomplete array here to get the same addressing. */

#include "common.h"
#include "linkdata.h"

#include "cmnparts.h"
#include "BriefingCmnParts.h"

extern void *D_005EC5DC[]; /* .bss, see above */

//@ func_0031DD00 0x31DD00
void func_0031DD00(void) {
    D_005EC5DC[0] = func_001026A0(1, 0x32, 0, 1, 0, 0, "BriefingCmnParts.c", 4695);
}

//@ func_0031DD50 0x31DD50
void func_0031DD50(void) {
    func_00102E90(D_005EC5DC[0]);
}

/* h is u8: the original masks it (andi) before passing it to func_001B1890, whose alpha
   parameter is int (batch 50, pinned from the cmnparts call chain). */
//@ func_0031DD70 0x31DD70
void func_0031DD70(int a, int b, int c, int d, int e, int f, int g, u8 h) {
    func_001B1890(D_005EC5DC[0], a, b, c, d, e, f, h, g, 0);
}
