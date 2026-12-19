/* tu_0015FFD0: written from scratch as a staging file (batch 262). The file map's row
   tu_0015FFD0 (0x15FFD0-0x161110, 11 functions), between the asm row tu_0015FE20 and
   src/StateInitialize.c. Boundary: docs/notes/batch262.md, "Unit boundary: tu_0015FFD0".

   The title-screen state (a game state of its own, like StateInitialize.c: init / exit /
   update / draw entries): it drives SceneTitle.c's menu (D_005C1860: the cursor
   func_002A37A0, the phase func_002A6900 / func_002A6680, the draw func_002A6A90), counts
   the idle timer down to the demo, starts the chosen mode (func_00160000, one case per
   menu entry) and steps the mode block D_0039C894.

   Data used:
     .rodata 0x376E40-0x376E60  func_00160000's jump table jtbl_00376E40 (C)
     .sdata  0x39BF70-0x39BF78  the idle timer D_0039BF70 (u32), the phase D_0039BF74,
                                the flags D_0039BF75 / D_0039BF76 (u8) - extern
     the message table D_00388EC0 (types.h; entries 117-119, 121-124) */

#include "common.h"
#include "types.h"
#include "macros.h"
#include "SeManager.h"
#include "SceneTitle.h"
#include "SceneCharaSel.h"
#include "SceneStageSel.h"
#include "tu_0017BFE0.h"
#include "tu_003524F0.h"
#include "StateDemo.h"      /* int func_001C5F00 (the demo flag; tested without an andi) */

/* ---- externs ---- */

/* .sdata of this unit (0x39BF70-0x39BF78, defined here since batch 255; only this unit uses it) */
#pragma explicit_zero_data on    /* the zeros below stay in .sdata (else .sbss) */
u32 D_0039BF70 = 0;             /* idle frames left (0x708) before the demo */
u8 D_0039BF74 = 0;              /* the update's phase 0..4 */
u8 D_0039BF75 = 1;              /* func_0015FFF0's flag */
u8 D_0039BF76 = 0;              /* func_0015FFD0's flag */
#pragma explicit_zero_data reset

extern int D_005F4200[];        /* .bss the save block (StateConfig.c / SceneTitle.c: int[]) */
extern s16 D_004E2FCC[];        /* = GS->f451C .. f4522 (tu_001A1EB0.c) */
extern s16 D_004E2FCE[];
extern s16 D_004E2FD0[];
extern s16 D_004E2FD2[];
extern u8 D_004E584B[];         /* .bss flag byte (StateShop.c) */
extern u8 D_004E584C[];         /* .bss: 4 = the floor menu (StateShop.c) */

/* SceneTitle.c (defined there, no header line yet) */
u8 func_002A37A0(void);         /* the menu cursor */
void func_002A37B0(void);       /* cursor up */
void func_002A38E0(void);       /* cursor down */
void func_002A6680(u8 k);       /* set the menu phase */
u8 func_002A6900(void);         /* the menu phase */
void func_002A6A90(void);       /* menu update */
void func_002A6BF0(void);       /* menu draw */
/* SceneCharaSel.c / SceneStageSel.c */
void func_002AD960(void);
void func_002B4FC0(void);
/* tu_001A1EB0.c */
void func_001A52A0(u8 *src);    /* load the save info (asm, parked) */
void func_001A5640(u8 *dst, u8 *src);

static int func_00160000(u8 k);

/* ---- helpers ---- */

/* request mode m unless one is pending (StateBattle.c's mode_req) */
static inline void tt_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* advance the mode block (StateBattle.c's mode_step) */
static inline void tt_mode_step(void) {
    if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.req;
        D_0039C894.next = MODE_NONE;
    } else {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.next;
        D_0039C894.next = D_0039C894.req;
    }
}

/* pad 0's held buttons (D_0043FA4C = D_0043FA00[0].trig) */
static inline u16 tt_pad_btn(void) {
    if (pad_ok()) {
        return D_0043FA00[0].btn;
    }
    return 0;
}

#define TT_SE(id, a) func_00244890(id, a, 0x2CDC, 0x2CDC, 0x1000)

//@ func_0015FFD0 0x15FFD0
void func_0015FFD0(int on) {
    D_0039BF76 = on != 0;
}

//@ func_0015FFE0 0x15FFE0
static int func_0015FFE0(void) {
    return D_0039BF76 == 1;
}

//@ func_0015FFF0 0x15FFF0
void func_0015FFF0(int on) {
    D_0039BF75 = on != 0;
}

//@ func_00160000 0x160000
static int func_00160000(u8 k) {
    int r = 1;
    func_00244840(0x302, 2);
    D_004E2F7C[0] = 0;
    func_002AD960();
    func_002B4FC0();
    switch (k) {
    case 0:
        D_004E2DC0[0] = 0;
        tt_mode_req(3);
        func_002AF330();
        break;
    case 1:
        D_004E2DC0[0] = 1;
        tt_mode_req(4);
        func_002AF330();
        break;
    case 2:
        D_004E2DC0[0] = 2;
        tt_mode_req(5);
        func_002AF330();
        D_004E2FCC[0] = 0;
        D_004E2FCE[0] = 0;
        D_004E2FD0[0] = 0;
        D_004E2FD2[0] = 0;
        break;
    case 3:
        func_0017C150();
        D_004E2DC0[0] = 3;
        tt_mode_req(0x17);
        func_002AF330();
        break;
    case 4:
        D_0039C894.next = 0x15;
        D_0039C894.req = D_0039C894.cur;
        func_0017C150();
        break;
    case 5:
        D_004E2DC0[0] = 6;
        D_0039C894.next = 0x14;
        D_0039C894.req = D_0039C894.cur;
        func_0017C150();
        break;
    case 6:
        func_0017C150();
        if (D_005F4200[0] == 1) {
            func_001A52A0(func_003525B0(8));
            D_004E2F7C[0] = 1;
            tt_mode_req(0x11);
        } else if (D_005F4200[0] == 2) {
            func_001A52A0(func_003525B0(8));
            func_00352660();
            D_004E2F7C[0] = 2;
            tt_mode_req(5);
        }
        if (D_004E2DF0[0] < 0x1A) {
            func_002AD940(D_004E2DF0[0]);
        }
        if (D_004E2E38[0] < 0x1A) {
            func_002AD950(D_004E2E38[0]);
        }
        break;
    case 7:
        tt_mode_req(2);
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

//@ func_00160390 0x160390
static void func_00160390(void) {
    func_001013D0(0);
    func_00103810(0);
    D_0039BF70 = 0x708;
    func_002A6CD0();
    func_002A6DE0();
    func_002A6E60();
    func_002A6910();
    TT_SE(0x302, 2);
    switch (D_0039C894.prev) {
    case 0:
    case 2:
        D_004E5BCE[0] = 0xFF;
        func_001BF590(1, 6, 8);
        if (func_001C5F00() == 0 && func_0015FFE0() == 0) {
            tt_mode_req(2);
            tt_mode_step();
        } else if (D_0039BF75 == 1) {
            D_0039BF74 = 0;
        } else {
            D_0039BF74 = 3;
            func_002A6680(3);
            func_0017C170(0x18);
        }
        break;
    case 0x14:
    case 0x15:
    case 0x17:
    case 0x11:
    case 0x1B:
    case 0x12:
        D_004E5BCE[0] = 0xFF;
        func_001BF590(1, 6, 8);
        if (D_0039BF75 == 1) {
            D_0039BF74 = 0;
        } else {
            D_0039BF74 = 3;
            func_002A6680(4);
            func_0017C170(0x18);
        }
        break;
    case 3:
    case 4:
    case 5:
    default:
        D_0039BF74 = 3;
        func_002A6680(4);
        break;
    }
    D_0039BF75 = 0;
}

//@ func_00160610 0x160610
static void func_00160610(void) {
    func_002447C0();
    if (D_0039C894.cur == 0x17) {
        func_002B6C40();
        func_00103810(1);
    } else if (D_0039C894.cur == 2) {
        func_002B6C40();
        func_002AF460();
        func_002A6A80();
        func_00103810(0);
    } else if (D_0039C894.cur == 0x11) {
        func_002B6C40();
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
        func_00103810(1);
    } else if ((u32)(D_0039C894.cur - 3) < 3) {
        func_00103810(1);
    } else {
        func_002B6C40();
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
        func_00103810(0);
    }
}

//@ func_00160720 0x160720
static void func_00160720(void) {
    func_001013D0(0);
    TT_SE(0x302, 2);
    func_0017C170(0x18);
    switch (D_0039C894.prev) {
    case 0x14:
    case 0x15:
        func_001BF590(1, 6, 8);
        func_001BF220();
        D_0039BF74 = 3;
        func_002A6680(4);
        break;
    case 0:
    case 3:
    case 4:
    case 5:
        break;
    }
}

//@ func_001607E0 0x1607E0
static void func_001607E0(void) {
    func_002447C0();
}

//@ func_00160800 0x160800
static int func_00160800(void) {
    u32 rep = pad_rep();
    u32 trig = pad_trig();
    u32 d;

    if (D_004E584B[0]) {
        if (D_004E584C[0] == 4) {
            if (func_00160000(func_002A37A0())) {
                D_0039BF74 = 4;
                func_002A6680(0xD);
            }
            if (func_002A37A0() == 0 || func_002A37A0() == 1 || func_002A37A0() == 2
                || func_002A37A0() == 3) {
                func_00352660();
            }
        }
        func_002A6A90();
        return 1;
    }
    switch (D_0039BF74) {
    case 0:
        D_0039BF74 = 1;
        func_001BF590(1, 6, 8);
        break;
    case 1:
        if (!ready_4E5BCE()) {
            D_0039BF74 = 2;
        }
        break;
    case 2:
        if (ready_4E5BCE()) {
            break;
        }
        d = D_0039BF70 > 1 ? 1 : D_0039BF70;
        if ((D_0039BF70 -= d) == 0) {
            tt_mode_req(2);
            func_001BF590(0, 6, 8);
            D_0039BF74 = 4;
        } else if (trig & 0x800) {
            TT_SE(0x300, 0);
            func_002A6680(1);
            D_0039BF74 = 3;
            D_0039BF70 = 0x708;
            func_0017C170(0x18);
        }
        break;
    case 3:
        if (func_002A6900() < 6) {
            break;
        }
        if (tt_pad_btn() != 0) {
            D_0039BF70 = 0x708;
        }
        d = D_0039BF70 > 1 ? 1 : D_0039BF70;
        if ((D_0039BF70 -= d) == 0) {
            tt_mode_req(2);
            func_001BF590(0, 6, 8);
            func_0017C150();
            D_0039BF74 = 4;
        } else if (trig & 0x40) {
            if (func_002A37A0() == 0) {
                if (D_005F4200[0]) {
                    func_001B5390(1, (u8 *)D_00388EC0[121], 1);
                    func_001B6640(1);
                    TT_SE(1, 0);
                    break;
                }
            } else if (func_002A37A0() == 1) {
                if (D_005F4200[0]) {
                    func_001B5390(1, (u8 *)D_00388EC0[122], 1);
                    func_001B6640(1);
                    TT_SE(1, 0);
                    break;
                }
            } else if (func_002A37A0() == 2) {
                if (D_005F4200[0]) {
                    func_001B5390(1, (u8 *)D_00388EC0[123], 1);
                    func_001B6640(1);
                    TT_SE(1, 0);
                    break;
                }
            } else if (func_002A37A0() == 3) {
                if (D_005F4200[0]) {
                    func_001B5390(1, (u8 *)D_00388EC0[124], 1);
                    func_001B6640(1);
                    TT_SE(1, 0);
                    break;
                }
            } else if (func_002A37A0() == 6) {
                u8 info[0xC];
                func_001A5640(info, func_003525B0(0));
                if (info[6] == 0) {
                    func_001B5390(1, (u8 *)D_00388EC0[117], 1);
                } else if (info[6] == 1) {
                    func_001B5390(1, (u8 *)D_00388EC0[118], 1);
                } else if (info[6] == 2) {
                    func_001B5390(1, (u8 *)D_00388EC0[119], 1);
                }
                func_001B6640(1);
                TT_SE(1, 0);
                break;
            }
            if (func_00160000(func_002A37A0())) {
                TT_SE(1, 0);
                D_0039BF74 = 4;
                func_002A6680(0xD);
            } else {
                TT_SE(4, 0);
            }
        } else if (rep & 0x9000) {
            u8 old = func_002A37A0();
            func_002A37B0();
            if (old != func_002A37A0()) {
                TT_SE(0, 0);
            }
        } else if (rep & 0x6000) {
            u8 old = func_002A37A0();
            func_002A38E0();
            if (old != func_002A37A0()) {
                TT_SE(0, 0);
            }
        }
        break;
    case 4:
        if (ready_4E5BCE()) {
            break;
        }
        if (D_0039C894.next == 2) {
            tt_mode_step();
        } else if (func_002A6900() == 0x12) {
            if (D_0039C894.next == 3 || D_0039C894.next == 4 || D_0039C894.next == 5
                || (u32)(D_0039C894.next - 0x14) < 2) {
                D_0039C890[0] = 1;
            }
            tt_mode_step();
        }
        break;
    }
    func_002A6A90();
    return 1;
}

//@ func_001610E0 0x1610E0
static void func_001610E0(void) {
}

//@ func_001610F0 0x1610F0
static void func_001610F0(void) {
    func_002A6BF0();
}
