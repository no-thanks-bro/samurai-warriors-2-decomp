#include "common.h"

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00181EC0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00181F00);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00181F90);

/* ---- s09: 0x182040, sq save of s0, call, bit clear */
extern int func_002481A0(u8 *p);
//@ func_00182040 0x182040
int func_00182040(u8 *p) {
    if (!func_002481A0(p)) {
        return 0;
    }
    *p &= ~3;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182090);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182130);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182150);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182190);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182270);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182380);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182500);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182550);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001826E0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001826F0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182700);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182770);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182810);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001829C0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182B50);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182B70);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182BE0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183090);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183130);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183200);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001832F0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001833B0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183440);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183550);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001836C0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183890);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001838F0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183A20);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183D70);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00183F40);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184750);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184840);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184B30);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184CF0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184EA0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00184F10);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185000);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185080);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001851C0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185A80);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185AC0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185C50);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185C70);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185CD0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185D00);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185D60);

/* ---- s03: 0x185e20, absolute global, == */
typedef struct { int *p; int pad[7]; } Big_4c794c;
extern Big_4c794c D_004C794C;
//@ func_00185E20 0x185e20
int func_00185E20(int x) {
    return x == *D_004C794C.p;
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185E40);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185EE0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00185F60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186000);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186130);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186220);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186320);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186420);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186470);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186880);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001868B0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186B80);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186C50);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186E20);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00186F00);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001870F0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001871C0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187290);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187330);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187490);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187540);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187670);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001876E0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187A60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187B30);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187C30);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187E20);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00187F60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188120);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188340);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188420);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001884E0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188660);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188A20);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188E60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00188EC0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001892F0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189370);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189410);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189450);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001894D0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189590);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189740);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189810);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001898D0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_001899E0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189AA0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189B60);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189BA0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189CB0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189CE0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189D90);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189E10);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00189F80);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A120);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A2A0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A340);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A3D0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A400);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A490);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A4D0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A540);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018A5A0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018AAF0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018AC90);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018ADD0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018AE30);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018AEA0);

/* ---- s08: 0x18aee0, search loop over a global array */
typedef struct { u8 f0; u8 id; u8 pad[0x16E]; } Ent_18aee0;
extern Ent_18aee0 D_004C7970[16];
//@ func_0018AEE0 0x18aee0
Ent_18aee0 *func_0018AEE0(int id) {
    u32 i;
    Ent_18aee0 *e = D_004C7970;
    for (i = 0; i < 16; i++, e++) {
        if (id == e->id) {
            return e;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018AF20);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018AFB0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018B020);

/* ---- s10: 0x18b0f0, call result used as pointer */
extern void func_00120C98(void *dst, int arg);
//@ func_0018B0F0 0x18b0f0
void func_0018B0F0(u8 id, int arg) {
    Ent_18aee0 *e = func_0018AEE0(id);
    if (e) {
        func_00120C98((u8 *)e + 0x70, arg);
    }
}

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018B130);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018B1B0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018BA90);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018BAD0);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018BB10);

INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_0018BB20);
