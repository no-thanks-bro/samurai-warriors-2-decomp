/* StateInitialize.c -- 0x161110-0x161620 (8 functions, 0x510 bytes).
   Pilot decomp (docs/notes/pilot1.md), promoted to src/. Functions are tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 8/8 MATCH with the harness defaults (b210, -O4,p no-tailcall no_branch_likely,
   -str readonly, -flag divbyzerocheck: config/compiler.txt).

   Data owned by this unit:
     .rodata 0x376E60 (0x12, align 16)  "StateInitialize.c" -- emitted by func_00161110
     .sbss   0x39C47C u8  D_0039C47C  (logo timer)        only used in this unit -> static?
             0x39C480 u8  D_0039C480  (fade-out started)  only used in this unit
             0x39C488 u64 D_0039C488  (texture/packet handle from func_001077F0)
             0x39C490 int D_0039C490  (sub-state 0..4)
     All four still match when defined here as statics. Note the original spacing (u8 at
     47C and 480) is wider than MWCC's own section alignment for u8 (1). */

#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "types.h"
#include "SeManager.h"
#include "saveload.h"
#include "StateConfig.h"

/* ---- externs ---- */
/* func_0031FD10, func_0031FDF0, func_00322530: saveload.h */
/* func_001EAC80: StateConfig.h */
extern int func_00323280(void);

/* Pad43FA4C D_0043FA4C: include/types.h */

/* .sbss of this unit */
extern u8 D_0039C47C;
extern u8 D_0039C480;
extern u64 D_0039C488;
extern int D_0039C490;

//@ func_00161110 0x161110
static void func_00161110(void) {
    void *p = func_001026A0(1, 3, 0, 1, 0, 0, "StateInitialize.c", 25);
    D_0039C488 = func_001077F0(p, 0x1D00, 0x3FFC);
    func_00102E90(p);
    D_0039C47C = 0xB4;
    D_004E5BCE[0] = 0xFF;
    D_0039C480 = 0;
    func_001BF590(1, 6, 2);
}

/* pad_ok() / pad_trig(): include/types.h */

/* ready_4E5BCE(): include/types.h */

//@ func_001611A0 0x1611A0
static int func_001611A0(void) {
    u8 t;
    u8 d = MIN(D_0039C47C, 1);
    t = (D_0039C47C -= d);
    if (t < 120) {
        if (pad_trig() & 0x800) {
            func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 0;
        }
    }
    if (ready_4E5BCE()) {
        return 1;
    }
    if (D_0039C480 == 1) {
        return 0;
    }
    if (t == 0) {
        D_0039C480 = 1;
    }
    if (D_0039C480 == 1) {
        func_001BF590(0, 6, 8);
    }
    return 1;
}

//@ func_001612E0 0x1612E0
static void func_001612E0(void) {
    u64 *p = func_00105980(D_0039C488, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(0x1108, 0x908);
    p[6] = SCE_GS_SET_XYZ(0x7780, (-0x480 / *(int *)0x70000154) + 0x8000, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(0x8880, (0x480 / *(int *)0x70000154) + 0x8000, 0xFFFE);
    func_00105A20(p, 0);
}

//@ func_001613D0 0x1613D0
static void func_001613D0(void) {
    func_0031FD10();
    D_0039C490 = 0;
}

//@ func_001613F0 0x1613F0
static void func_001613F0(void) {
    func_0031FDF0();
    func_001EAC80();
}

//@ func_00161420 0x161420
static int func_00161420(void) {
    switch (D_0039C490) {
    case 0:
        if (func_00323280()) {
            D_0039C490++;
        }
        break;
    case 1:
        func_0017BD10(0x48);
        func_00161110();
        D_0039C490++;
        break;
    case 2:
        if (!func_001611A0()) {
            D_0039C490++;
        }
        break;
    case 3:
        func_0017BD10(0x4A);
        D_0039C490++;
        break;
    case 4:
        if (D_0039C894.next >= 0x1C && D_0039C894.req >= 0x1C) {
            D_0039C894.next = 1;
        }
        if (D_0039C894.req < 0x1C && D_0039C894.cur != D_0039C894.req) {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.req;
            D_0039C894.next = 0x1C;
        } else {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.next;
            D_0039C894.next = D_0039C894.req;
        }
        break;
    }
    return 1;
}

//@ func_001615A0 0x1615A0
static void func_001615A0(void) {
}

//@ func_001615B0 0x1615B0
static void func_001615B0(void) {
    switch (D_0039C490) {
    case 0:
        func_00322530();
        break;
    case 2:
        func_001612E0();
        break;
    case 1:
    case 3:
    case 4:
        break;
    }
}
