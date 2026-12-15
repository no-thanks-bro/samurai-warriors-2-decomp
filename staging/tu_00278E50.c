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
   handlers could be static as in StateShop.c; they are global here because the table is
   another unit's. */

#include "common.h"
#include "types.h"          /* D_0039C894, func_001BF590 */
#include "tu_0017BFE0.h"    /* func_0017C170 */
#include "SceneTitle.h"     /* func_002A6910 / 6A80 / 6CD0 / 6D50 / 6DE0 / 6E60 / 6F30 */
#include "SceneCharaSel.h"  /* func_002AF330 / F3A0 / F460 / F680 */
#include "SceneStageSel.h"  /* func_002B6C40 */

/* ---- data (all extern) ---- */

extern u8 D_0039C6F4;               /* .sbss state 3's step */
extern u8 D_0039C6F8;               /* .sbss state 4's step */

/* ---- functions of other units ---- */

void func_002B6AE0(void);           /* SceneStageSel.c */
void func_002B6B50(void);           /* SceneStageSel.c */
void func_002B6D50(void);           /* SceneStageSel.c: draw */

/* ---- functions ---- */

/* state 3: start */
//@ func_00278E50 0x278E50
void func_00278E50(void) {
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
void func_00278F30(void) {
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
void func_00278F80(void) {
    func_0017C170(0x18);
    D_0039C6F4 = 0xB;
    func_001BF590(1, 6, 8);
}

//@ func_00278FC0 0x278FC0
void func_00278FC0(void) {
}

/* func_00278FD0: asm */

//@ func_0027A440 0x27A440
void func_0027A440(void) {
}

/* state 3: draw */
//@ func_0027A450 0x27A450
void func_0027A450(void) {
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
void func_0027A4B0(void) {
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
void func_0027A590(void) {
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
void func_0027A5E0(void) {
    func_0017C170(0x18);
    D_0039C6F8 = 8;
    func_001BF590(1, 6, 8);
}

//@ func_0027A610 0x27A610
void func_0027A610(void) {
}

/* func_0027A620: asm */

//@ func_0027B550 0x27B550
void func_0027B550(void) {
}

/* state 4: draw */
//@ func_0027B560 0x27B560
void func_0027B560(void) {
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
