#include "common.h"
#include "linkdata.h"
#include "sc_ubase.h"

extern void func_00118E30(void *dst, void *src, u32 size);   /* memcpy */

//@ func_0019A520 0x19a520
int func_0019A520(u32 i) {
    switch (i) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 9;
    case 8: return 0xA;
    case 9: return 0xB;
    case 10: return 0xC;
    case 11: return 0xD;
    case 12: return 0xE;
    case 13: return 0xF;
    case 14: return 0x11;
    case 15: return 0x12;
    case 16: return 0x13;
    case 17: return 0x14;
    case 18: return 0x15;
    case 19: return 0x16;
    case 20: return 0x17;
    case 21: return 0x18;
    case 22: return 0x19;
    case 23: return 0x1A;
    case 24: return 0x1B;
    case 25: return 0x1C;
    }
    return 0;
}

//@ func_0019A630 0x19a630
u8 *func_0019A630(u8 *src) {
    u32 i;
    UBaseRec *rec = &D_004C7850[0][0x24E];
    for (i = 0x24E; i < 0x252; i++, rec++) {
        func_00118E30(rec, src, sizeof(UBaseRec));
        src += sizeof(UBaseRec);
    }
    return src;
}

//@ func_0019A6A0 0x19a6a0
u8 *func_0019A6A0(u8 *dst) {
    u32 i;
    UBaseRec *rec = &D_004C7850[0][0x24E];
    for (i = 0x24E; i < 0x252; i++, rec++) {
        func_00118E30(dst, rec, sizeof(UBaseRec));
        dst += sizeof(UBaseRec);
    }
    return dst;
}

//@ func_0019A710 0x19a710
void func_0019A710(void) {
    func_00102E90(D_004C784C[0]);
}

//@ func_0019A730 0x19a730
void func_0019A730(void) {
    D_004C784C[0] = func_001026A0(1, 0x26, 0, 1, 0, 0, "sc_ubase.c", 0xF2);
    D_004C7850[0] = (UBaseRec *)((u8 *)D_004C784C[0] + 4);
}

/* func_0019A780: nonmatching/sc_ubase/func_0019A780.c (67.5%, VU0 sin/cos asm block) */
INCLUDE_ASM("asm/nonmatchings/sc_ubase", func_0019A780);
