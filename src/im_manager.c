#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[0x2C]; f32 f2C; } Obj228;
extern int func_00102090(void);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223470);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002234B0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223540);

//@ func_002236C0 0x2236c0
void func_002236C0(f32 *x, f32 *y, f32 cx, f32 cy, f32 a) {
    f32 dx = *x - cx;
    f32 dy = *y - cy;
    *x = dx * vu0Micro10(a) + dy * vu0Micro00(a);
    *y = dy * vu0Micro10(a) - dx * vu0Micro00(a);
    *x += cx;
    *y += cy;
}

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223760);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223AB0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223B00);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223B50);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223B90);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223C20);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223C60);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223CD0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223D50);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223DE0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00223EB0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002241A0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002246A0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00224840);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00224AC0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00225480);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002254F0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00225BF0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002263B0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00226480);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00226660);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00226850);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00226C10);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00227010);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002273C0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002277A0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00227BD0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00227CC0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00227E80);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00228140);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002281B0);

//@ func_00228290 0x228290
void func_00228290(Obj228 *o) {
    int k = (u32)(func_00102090() * 4) % 314;
    f32 a = 0.01f * k;
    o->f2C = 0.5f + 0.5f * vu0Micro00(a);
}

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00228310);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00228530);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00228630);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00228730);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00228A50);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00228D40);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229070);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229120);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002291C0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229230);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229260);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002292F0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229370);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002293A0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229510);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002295C0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229690);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229770);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229830);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_002298E0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229A40);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229A80);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229AD0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229C80);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229D30);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229E60);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229F50);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_00229FF0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A090);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A120);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A210);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A2B0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A2C0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A320);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A370);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A3E0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A430);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A530);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A760);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A7E0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A830);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A880);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A980);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022A9D0);

INCLUDE_ASM("asm/nonmatchings/im_manager", func_0022AAF0);
