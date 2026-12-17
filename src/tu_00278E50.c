/* tu_00278E50: written from scratch as a staging file (batch 220). The file map's row
   0x278E50-0x27B5C0 (14 functions); its .rodata 0x38C150-0x38C320 is six jump tables (four
   of the two large asm functions, two of this file's C), its .sbss the two step bytes
   D_0039C6F4 / D_0039C6F8. Boundary: docs/notes/batch220.md, "Unit boundary - tu_00278E50".

   Two game states of the state table at .rodata 0x374300 (tu_00100240's row; entries of
   0x24 bytes: the state number, then seven handlers): state 3 is 0x278E50 (start),
   0x278F30 (end), 0x278FD0 (step, large), 0x27A440, 0x27A450 (draw), 0x278F80 (restart),
   0x278FC0; state 4 is the same layout from 0x27A4B0 (0x27A620 is its large step). Both
   load SceneTitle's / SceneCharaSel's / SceneStageSel's parts when they come from mode 0x11
   or 0x12 (D_0039C894.prev) and free them at the end unless the next mode is 1; the step
   byte (D_0039C6F4 / D_0039C6F8) chooses which scene the draw handler draws (the character
   choice, or the stage choice). The table words are plain data (no relocation), so the
   handlers are static as in StateShop.c (batch 221: tools/static_scan.py, sha1 OK). */

#include "common.h"
#include "types.h"          /* D_0039C894, func_001BF590 */
#include "tu_0017BFE0.h"    /* func_0017C170 */
#include "SceneTitle.h"     /* func_002A6910 / 6A80 / 6CD0 / 6D50 / 6DE0 / 6E60 / 6F30 */
#include "SceneCharaSel.h"  /* func_002AF330 / F3A0 / F460 / F680 */
#include "SceneStageSel.h"  /* func_002B6AE0 / 6B50 / 6C40 / 6D50; func_002B4FB0 .. 6C90 (batch 229) */
#include "SeManager.h"      /* func_00244890 */
#include "StateShop.h"      /* func_002E60D0 */

/* ---- data (all extern) ---- */

extern u8 D_0039C6F4;               /* .sbss state 3's step */
extern u8 D_0039C6F8;               /* .sbss state 4's step */
/* SceneCharaSel's work block (the character choice; StateShop.c reads the same labels) */
extern u8 D_005C1CD5[];
extern u8 D_005C1CD6[];             /* cursor */
extern u8 D_005C1CDA[];             /* 1 / 2 = two players */
extern u8 D_005C1CDB[];
extern u8 D_005C1CDC[];             /* the characters under the cursors */
extern u8 D_005C1CF7[];
/* SceneStageSel's work block D_005C1D30 + 0x1C2 .. 0x1C6 (SceneStageSel.c's SsWork) */
extern u8 D_005C1EF2[];
extern u8 D_005C1EF4[];             /* grp: cursor in the group list */
extern u8 D_005C1EF5[];             /* cur: cursor in the stage list */
extern u8 D_005C1EF6[];

/* ---- helpers ---- */

#define GS  ((GameState *)&D_004DEAB0)
/* a menu sound (StateShop.c's SH_SND) */
#define T278_SND(k, b) func_00244890((k), (b), 0x2CDC, 0x2CDC, 0x1000)
/* request mode m unless one is pending; advance the mode block (StateShop.c's sh_mode_req /
   sh_mode_step) */
static inline void t278_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}
static inline void t278_mode_step(void) {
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
/* types.h's ready_4E5BCE() with the byte read twice (StateShop.c's sh_ready): its `u8 x`
   copy gets an `andi 0xFF` where the original reuses the loaded byte (case 11) */
static inline int t278_ready(void) {
    if (D_004E5BCE[0] == 0 || D_004E5BCE[0] == 0xFF) {
        return 0;
    }
    return 1;
}
/* the chosen group / stage list is empty (game modes 0 / 1) */
static inline int t278_none(void) {
    if (D_004E2DC0[0] == 0) {
        return D_005C1EF5[0] == 0;
    }
    if (D_004E2DC0[0] == 1) {
        return D_005C1EF4[0] == 0;
    }
    return 0;
}

/* ---- functions ---- */

/* state 3: start */
//@ func_00278E50 0x278E50
static void func_00278E50(void) {
    func_0017C170(0x18);
    if (D_0039C894.prev == 0x11) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_002B6AE0();
        func_002B6B50();
        D_0039C6F4 = 0xB;
    } else if (D_0039C894.prev == 0x12) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_002B6AE0();
        func_002B6B50();
        D_0039C6F4 = 0xB;
    } else {
        func_002AF3A0();
        D_0039C6F4 = 0;
    }
}

/* state 3: end */
//@ func_00278F30 0x278F30
static void func_00278F30(void) {
    if (D_0039C894.cur != 1) {
        func_002B6C40();
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
    }
}

/* state 3: restart */
//@ func_00278F80 0x278F80
static void func_00278F80(void) {
    func_0017C170(0x18);
    D_0039C6F4 = 0xB;
    func_001BF590(1, 6, 8);
}

//@ func_00278FC0 0x278FC0
static void func_00278FC0(void) {
}

INCLUDE_ASM("asm/nonmatchings/tu_00278E50", func_00278FD0);

//@ func_0027A440 0x27A440
static void func_0027A440(void) {
}

/* state 3: draw */
//@ func_0027A450 0x27A450
static void func_0027A450(void) {
    switch (D_0039C6F4) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        func_002AF680();
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        func_002B6D50();
        break;
    }
}

/* state 4: start */
//@ func_0027A4B0 0x27A4B0
static void func_0027A4B0(void) {
    func_0017C170(0x18);
    if (D_0039C894.prev == 0x11) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_002B6AE0();
        func_002B6B50();
        D_0039C6F8 = 8;
    } else if (D_0039C894.prev == 0x12) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_002B6AE0();
        func_002B6B50();
        D_0039C6F8 = 8;
    } else {
        func_002AF3A0();
        D_0039C6F8 = 0;
    }
}

/* state 4: end */
//@ func_0027A590 0x27A590
static void func_0027A590(void) {
    if (D_0039C894.cur != 1) {
        func_002B6C40();
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
    }
}

/* state 4: restart */
//@ func_0027A5E0 0x27A5E0
static void func_0027A5E0(void) {
    func_0017C170(0x18);
    D_0039C6F8 = 8;
    func_001BF590(1, 6, 8);
}

//@ func_0027A610 0x27A610
static void func_0027A610(void) {
}

/* state 4: step - the phase switch on D_0039C6F8 (StateShop.c's func_002DD770 is its twin):
   the character choice (phases 0-7, SceneCharaSel) and the stage choice (8-12, SceneStageSel).
   Batch 229, 3 runs: the second test of `CDA == 1 || CDA == 2` is spelled through a cast (one
   spelling for both is fused into a range test `addiu -1; sltiu 2`); the flag word D_004E2F70
   is updated before the two stores (its `lw` comes first); the mode word is read back through
   the member D_004DEAB0.f4310 after stg_cur() (a second symbol: MWCC loads it again). */
//@ func_0027A620 0x27A620
static int func_0027A620(void) {
    int rep;
    int trig;
    int rep1;
    int trig1;

    rep = pad_rep();
    trig = pad_trig();
    rep1 = pad1_rep();
    trig1 = pad1_trig();
    if (ready_4E5BCE()) {
        return 1;
    }
    if (D_004E5723[0]) {
        return 1;
    }
    switch (D_0039C6F8) {
    case 0:
        D_005C1CDA[0] = 0;
        D_005C1CDB[0] = 0;
        D_0039C6F8 = 1;
        func_002B6AE0();
        break;
    case 1:
        if (D_005C1CD5[0] == 0) {
            int i;
            D_0039C6F8 = 4;
            for (i = 0; i < 0x1A; i++) {
                if (GS->chara[i + 1].pad0[2] == 1) {
                    D_0039C6F8 = 2;
                    GS->chara[i + 1].pad0[2] = 0;
                    D_005C1CF7[0] = i;
                    func_002ADEE0(2);
                    break;
                }
            }
            if (D_0039C6F8 == 4) {
                func_002ADEE0(6);
            }
        }
        break;
    case 2:
        if (D_005C1CD5[0] == 0 && (trig & 0x40)) {
            D_0039C6F8 = 1;
            func_002ADEE0(3);
        }
        break;
    case 3:
        if (func_002AF320() == 1) {
            D_0039C890[0] = 1;
            t278_mode_step();
        }
        break;
    case 4:
        if (func_002AF320() >= 9) {
            if (rep & 0x8000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD730();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (rep & 0x2000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD520();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (trig & 0x40) {
                int k;
                T278_SND(1, 0);
                T278_SND(D_005C1CDC[D_005C1CD6[0]] + 0x305, 1);
                k = D_005C1CDC[D_005C1CD6[0]];
                D_004E2DF0[0] = k;
                func_002AD940(k);
                if (D_005C1CDA[0] == 1 || *(u8 *)D_005C1CDA == 2) {
                    D_0039C6F8 = 5;
                    D_005C1CDA[0] = 3;
                    D_005C1CDB[0] = 0;
                    func_002ADEE0(0xB);
                } else {
                    D_0039C6F8 = 6;
                    func_002ADEE0(0x13);
                }
                func_002E60D0(0);
            } else if (trig & 0x20) {
                T278_SND(1, 0);
                if (func_002AF320() == 9) {
                    func_002ADEE0(0xA);
                } else {
                    func_002ADEE0(9);
                }
            } else if (trig & 0x10) {
                T278_SND(2, 0);
                D_0039C6F8 = 3;
                func_002ADEE0(0x14);
                t278_mode_req(1);
            } else if (trig1 & 0x800) {
                T278_SND(1, 0);
                D_004E2F70[0] = (D_004E2F70[0] | 2) & ~1;
                D_005C1CDA[0] = 1;
                D_005C1CDB[0] = 0;
            }
        }
        break;
    case 5:
        if (func_002AF320() >= 0xD) {
            if (rep1 & 0x8000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD730();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (rep1 & 0x2000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD520();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (trig1 & 0x40) {
                int k;
                T278_SND(1, 0);
                T278_SND(D_005C1CDC[D_005C1CD6[0]] + 0x305, 1);
                k = D_005C1CDC[D_005C1CD6[0]];
                D_004E2E38[0] = k;
                func_002AD950(k);
                D_0039C6F8 = 6;
                func_002ADEE0(0x13);
                func_002E60D0(1);
            } else if (trig1 & 0x20) {
                T278_SND(1, 0);
                if (func_002AF320() == 0xD) {
                    func_002ADEE0(0xE);
                } else {
                    func_002ADEE0(0xD);
                }
            } else if (trig1 & 0x10) {
                T278_SND(2, 0);
                D_0039C6F8 = 4;
                D_005C1CDA[0] = 0;
                D_005C1CDB[0] = 0;
                func_002ADEE0(8);
            }
        }
        break;
    case 6:
        if (func_002AF320() == 1) {
            D_0039C6F8 = 8;
            func_002B6B50();
        }
        break;
    case 7:
        if (func_002B6AD0() == 8) {
            D_0039C6F8 = 4;
            func_002ADEE0(7);
            D_005C1CDA[0] = 0;
            D_005C1CDB[0] = 0;
        }
        break;
    case 8:
        if (func_002B6AD0() >= 3) {
            if (rep & 0x8000) {
                T278_SND(0, 0);
                func_002B5730();
            } else if (rep & 0x2000) {
                T278_SND(0, 0);
                func_002B5500();
            } else if (trig & 0x40) {
                T278_SND(1, 0);
                if (!t278_none()) {
                    func_002B4FB0(func_002B5090());
                    func_002B5D10(4);
                    D_0039C6F8 = 9;
                } else {
                    D_0039C6F8 = 0xB;
                    func_0017C150();
                    func_001BF590(0, 6, 8);
                    D_0039C894.next = 0x18;
                    D_0039C894.req = D_0039C894.cur;
                }
            } else if (trig & 0x10) {
                T278_SND(2, 0);
                D_0039C6F8 = 7;
                func_002B5D10(7);
            } else if ((trig & 0x20) && func_002B4FD0()) {
                T278_SND(0, 0);
            }
        }
        break;
    case 9:
        if (rep & 0x1000) {
            u8 s = func_002B5100();
            func_002B5730();
            if (s != func_002B5100()) {
                T278_SND(0, 0);
            }
        } else if (rep & 0x4000) {
            u8 s = func_002B5100();
            func_002B5500();
            if (s != func_002B5100()) {
                T278_SND(0, 0);
            }
        } else if (trig & 0x40) {
            int k;
            T278_SND(1, 0);
            D_004E2DC8[0] = func_002B5100();
            k = stg_cur();
            if (D_004DEAB0.f4310 == 2) {
                k = 0x54;
            } else if (D_004DEAB0.f4310 == 3) {
                k = 0x55;
            }
            D_004E2DDC[0] = D_004C7844[0][k].f0;
            D_0039C6F8 = 0xA;
            func_002B5D10(5);
        } else if (trig & 0x10) {
            T278_SND(2, 0);
            D_0039C6F8 = 8;
            func_002B5D10(3);
        }
        break;
    case 10:
        if (rep & 0x8000) {
            u8 s = D_005C1EF6[0];
            func_002B5730();
            if (s != D_005C1EF6[0]) {
                T278_SND(0, 0);
            }
        } else if (rep & 0x2000) {
            u8 s = D_005C1EF6[0];
            func_002B5500();
            if (s != D_005C1EF6[0]) {
                T278_SND(0, 0);
            }
        } else if (trig & 0x40) {
            T278_SND(1, 0);
            D_004E18C5[0] = D_005C1EF6[0];
            D_0039C6F8 = 0xC;
            func_002B5D10(6);
        } else if (trig & 0x10) {
            T278_SND(2, 0);
            D_0039C6F8 = 9;
            func_002B5D10(4);
        }
        break;
    case 11:
        if (!t278_ready() && !func_0017C020()) {
            D_005C1EF2[0] = 0;
            t278_mode_step();
        }
        break;
    case 12:
        if (func_0017C020()) {
            func_0017C150();
        }
        if (func_002B6AD0() == 8) {
            t278_mode_req(0x11);
            t278_mode_step();
        }
        break;
    }
    func_002AF4B0();
    func_002B6C90();
    return 1;
}

//@ func_0027B550 0x27B550
static void func_0027B550(void) {
}

/* state 4: draw */
//@ func_0027B560 0x27B560
static void func_0027B560(void) {
    switch (D_0039C6F8) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        func_002AF680();
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        func_002B6D50();
        break;
    }
}
