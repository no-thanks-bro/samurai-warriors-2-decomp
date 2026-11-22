#include "common.h"
#include "linkdata.h"
#include "SeManager.h"
#include "im_manager.h"

/* 0x597AB0 (.bss, absolute): the im_manager object (Im, include/im_manager.h).
 * Referenced by name only here and in tu_00223410 (reads 0x00) [V: refs.py];
 * im_manager.c reaches it through its Im * parameters. */
extern Im D_00597AB0;
extern void *D_0039C674;    /* .sbss: buffer from LINKDATA BNS */


//@ func_00223270 0x223270
void func_00223270(int idx) {
    D_0039C674 = func_001026A0(1, idx, 0, 1, 0, 0, "im_main.c", 0xD9);
    func_00229070(&D_00597AB0);
    func_0022A980(&D_00597AB0, D_0039C674);
    func_0022A9D0(&D_00597AB0);
    func_0022A980(&D_00597AB0, D_0039C674);
    /* store-forwarded 0: the original keeps "0" in a register for f3C[0] */
    D_00597AB0.f38 = 0;
    D_00597AB0.f7C = D_00597AB0.f3C[D_00597AB0.f38++];
    func_00244210(D_00597AB0.f7C);
    func_00102930(1);
    func_00229120(&D_00597AB0);
    func_00102930(0);
}

//@ func_00223340 0x223340
void func_00223340(void) {
    if (!(D_00597AB0.f00 & 0x10)) {
        func_00102960();
        func_00102930(1);
    }
    func_002291C0(&D_00597AB0);
    func_00229230(&D_00597AB0);
    if (D_0039C674 != NULL) {
        func_00102E90(D_0039C674);
        D_0039C674 = NULL;
    }
}

//@ func_002233B0 0x2233b0
void func_002233B0(void) {
    func_002292F0(&D_00597AB0);
}

//@ func_002233D0 0x2233d0
int func_002233D0(f32 dt) {
    func_00229260(&D_00597AB0, dt);
    func_0022A880(&D_00597AB0);
    return !(D_00597AB0.f00 & 8);
}
