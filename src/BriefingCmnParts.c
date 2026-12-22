/* BriefingCmnParts.c - 0x31DD00-0x31DDD0: the common parts of the briefing screens: loads their
   LINKDATA buffer.

   Data owned by this unit:
     .rodata 0x398B80  "BriefingCmnParts.c" (func_0031DD00)
     .bss    0x5EC5DC  D_005EC5DC, the loaded LINKDATA buffer. Not small data although it is
             4 bytes: declared as an incomplete array to get the absolute addressing. */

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

/* h is u8: masked (andi) before it goes to func_001B1890, whose alpha parameter is int. */
//@ func_0031DD70 0x31DD70
void func_0031DD70(int a, int b, int c, int d, int e, int f, int g, u8 h) {
    func_001B1890(D_005EC5DC[0], a, b, c, d, e, f, h, g, 0);
}
