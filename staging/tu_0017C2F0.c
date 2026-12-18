/* tu_0017C2F0: written from scratch as a staging file (batch 260). The file map's row
   tu_0017C2F0 runs 0x17C2F0-0x17CF00; the function ends at 0x17CEA0 and the rest is the
   quad-tree file (staging/tu_0017CEA0.c), so this row is 0x17C2F0-0x17CEA0 with its jump
   table jtbl_003771C0 (.rodata 0x3771C0-0x377220). Boundary: docs/notes/batch260.md,
   "Unit boundary: tu_0017C2F0".

   func_0017C2F0 (StatePostBattle.c's result pages, func_0022C6A0): the stage-clear tune.
   For character b (0..0x17), the stage c and the clear kind a (0..3) it picks one of the
   0x4E tunes and plays it (func_0017BD10, tu_0017B170); no entry: nothing. */

#include "common.h"
#include "types.h"          /* func_0017BD10 */

/* ---- this unit ---- */

/* func_0017C2F0: a switch on the character with an else-if chain on the stage and the clear
   kind per case, in the jump table's order (written out from the asm by a script, batch 260) */
//@ func_0017C2F0 0x17c2f0
void func_0017C2F0(int a, int b, int c)
{
    int r = 0x4E;

    switch (b) {
    case 0:
        if (c == 0x3B) {
            if (a == 0) {
                r = 0;
            }
        } else if (c == 0x11) {
            if (a == 0) {
                r = 0x26;
            } else if (a == 1) {
                r = 1;
            }
        } else if (c == 0x49) {
            if (a == 2) {
                r = 2;
            }
        } else if (c == 0xC) {
            if (a == 3) {
                r = 3;
            }
        }
        break;
    case 1:
        if (c == 0x11) {
            if (a == 0) {
                r = 0x20;
            }
        } else if (c == 0x3D) {
            if (a == 0) {
                r = 0x3B;
            }
        } else if (c == 0x9) {
            if (a == 0) {
                r = 0x3C;
            } else if (a == 3) {
                r = 4;
            }
        }
        break;
    case 2:
        if (c == 0x39) {
            if (a == 0) {
                r = 5;
            }
        } else if (c == 0x48) {
            if (a == 0) {
                r = 6;
            } else if (a == 3) {
                r = 7;
            }
        }
        break;
    case 3:
        if (c == 0x16) {
            if (a == 0) {
                r = 8;
            }
        } else if (c == 0xE) {
            if (a == 2) {
                r = 9;
            }
        } else if (c == 0x45) {
            if (a == 2) {
                r = 10;
            }
        } else if (c == 0x4A) {
            if (a == 0) {
                r = 11;
            } else if (a == 2) {
                r = 12;
            }
        } else if (c == 0x51) {
            if (a == 3) {
                r = 13;
            }
        }
        break;
    case 4:
        if (c == 0x1B) {
            if (a == 0) {
                r = 0x3A;
            }
        } else if (c == 0x2E) {
            if (a == 3) {
                r = 14;
            }
        }
        break;
    case 5:
        if (c == 0x44) {
            if (a == 0) {
                r = 15;
            }
        } else if (c == 0xE) {
            if (a == 0) {
                r = 0x10;
            } else if (a == 3) {
                r = 0x11;
            }
        }
        break;
    case 6:
        if (c == 0x0) {
            if (a == 0) {
                r = 0x12;
            }
        } else if (c == 0x46) {
            if (a == 1) {
                r = 0x13;
            }
        } else if (c == 0x18) {
            if (a == 1) {
                r = 0x14;
            }
        } else if (c == 0x50) {
            if (a == 0) {
                r = 0x15;
            } else if (a == 3) {
                r = 0x16;
            }
        }
        break;
    case 7:
        if (c == 0x1C) {
            if (a == 0) {
                r = 0x3A;
            }
        } else if (c == 0x3A) {
            if (a == 1) {
                r = 0x17;
            }
        } else if (c == 0x2F) {
            if (a == 3) {
                r = 0x18;
            }
        }
        break;
    case 8:
        if (c == 0x14) {
            if (a == 0) {
                r = 0x20;
            }
        } else if (c == 0x3E) {
            if (a == 1) {
                r = 0x3B;
            }
        } else if (c == 0x4E) {
            if (a == 0) {
                r = 0x19;
            } else if (a == 3) {
                r = 0x1A;
            }
        }
        break;
    case 9:
        if (c == 0x39) {
            if (a == 0) {
                r = 5;
            }
        } else if (c == 0x48) {
            if (a == 0) {
                r = 6;
            } else if (a == 3) {
                r = 0x1B;
            }
        }
        break;
    case 10:
        if (c == 0x0) {
            if (a == 0) {
                r = 0x24;
            }
        } else if (c == 0x4C) {
            if (a == 2) {
                r = 0x25;
            }
        } else if (c == 0x24) {
            if (a == 0) {
                r = 0x26;
            }
        } else if (c == 0xD) {
            if (a == 1) {
                r = 0x1C;
            } else if (a == 3) {
                r = 0x1D;
            }
        }
        break;
    case 11:
        if (c == 0x50) {
            if (a == 0) {
                r = 0x1E;
            }
        } else if (c == 0x23) {
            if (a == 1) {
                r = 0x1F;
            }
        } else if (c == 0x1F) {
            if (a == 1) {
                r = 0x38;
            }
        } else if (c == 0x12) {
            if (a == 1) {
                r = 0x20;
            } else if (a == 3) {
                r = 0x21;
            }
        }
        break;
    case 12:
        if (c == 0x0) {
            if (a == 0) {
                r = 0x24;
            }
        } else if (c == 0x4C) {
            if (a == 2) {
                r = 0x25;
            }
        } else if (c == 0x4) {
            if (a == 0) {
                r = 0x26;
            }
        } else if (c == 0x2A) {
            if (a == 1) {
                r = 0x27;
            } else if (a == 3) {
                r = 0x22;
            }
        }
        break;
    case 13:
        if (c == 0x14) {
            if (a == 0) {
                r = 0x20;
            }
        } else if (c == 0x2A) {
            if (a == 1) {
                r = 0x27;
            }
        } else if (c == 0xB) {
            if (a == 3) {
                r = 0x23;
            }
        }
        break;
    case 14:
        if (c == 0x0) {
            if (a == 0) {
                r = 0x24;
            }
        } else if (c == 0x4C) {
            if (a == 2) {
                r = 0x25;
            }
        } else if (c == 0x24) {
            if (a == 0) {
                r = 0x26;
            }
        } else if (c == 0x14) {
            if (a == 1) {
                r = 0x20;
            }
        } else if (c == 0x2A) {
            if (a == 1) {
                r = 0x27;
            }
        } else if (c == 0xB) {
            if (a == 3) {
                r = 0x28;
            }
        }
        break;
    case 15:
        if (c == 0x50) {
            if (a == 0) {
                r = 0x1E;
            }
        } else if (c == 0x23) {
            if (a == 1) {
                r = 0x1F;
            }
        } else if (c == 0x12) {
            if (a == 1) {
                r = 0x29;
            }
        } else if (c == 0x2C) {
            if (a == 0) {
                r = 0x2A;
            } else if (a == 3) {
                r = 0x2B;
            }
        }
        break;
    case 16:
        if (c == 0x1) {
            if (a == 0) {
                r = 0x2C;
            }
        } else if (c == 0xF) {
            if (a == 1) {
                r = 0x2D;
            }
        } else if (c == 0x29) {
            if (a == 1) {
                r = 0x2E;
            }
        } else if (c == 0x19) {
            if (a == 1) {
                r = 0x2F;
            } else if (a == 3) {
                r = 0x30;
            }
        }
        break;
    case 17:
        if (c == 0x50) {
            if (a == 0) {
                r = 0x31;
            }
        } else if (c == 0x1F) {
            if (a == 0) {
                r = 0x32;
            }
        } else if (c == 0x11) {
            if (a == 1) {
                r = 0x20;
            }
        } else if (c == 0x2C) {
            if (a == 1) {
                r = 0x33;
            } else if (a == 3) {
                r = 0x34;
            }
        }
        break;
    case 18:
        if (c == 0x21) {
            if (a == 0) {
                r = 0x38;
            }
        } else if (c == 0x14) {
            if (a == 1) {
                r = 0x20;
            }
        } else if (c == 0x37) {
            if (a == 1) {
                r = 0x35;
            }
        } else if (c == 0x32) {
            if (a == 1) {
                r = 0x36;
            }
        } else if (c == 0x8) {
            if (a == 3) {
                r = 0x37;
            }
        }
        break;
    case 19:
        if (c == 0x1F) {
            if (a == 0) {
                r = 0x38;
            }
        } else if (c == 0x14) {
            if (a == 1) {
                r = 0x20;
            }
        } else if (c == 0x2C) {
            if (a == 1) {
                r = 0x27;
            }
        } else if (c == 0x53) {
            if (a == 3) {
                r = 0x39;
            }
        }
        break;
    case 20:
        if (c == 0x1B) {
            if (a == 0) {
                r = 0x3A;
            }
        } else if (c == 0x11) {
            if (a == 0) {
                r = 0x26;
            } else if (a == 1) {
                r = 0x29;
            }
        } else if (c == 0x3D) {
            if (a == 1) {
                r = 0x3B;
            }
        } else if (c == 0x9) {
            if (a == 0) {
                r = 0x3C;
            } else if (a == 3) {
                r = 0x3D;
            }
        }
        break;
    case 21:
        if (c == 0x50) {
            if (a == 0) {
                r = 0x3E;
            }
        } else if (c == 0x23) {
            if (a == 1) {
                r = 0x1F;
            }
        } else if (c == 0x12) {
            if (a == 0) {
                r = 0x3F;
            } else if (a == 3) {
                r = 0x40;
            }
        }
        break;
    case 22:
        if (c == 0x4F) {
            if (a == 0) {
                r = 0x41;
            }
        } else if (c == 0xD) {
            if (a == 0) {
                r = 0x26;
            } else if (a == 1) {
                r = 0x1C;
            }
        } else if (c == 0x22) {
            if (a == 3) {
                r = 0x42;
            }
        }
        break;
    case 23:
        if (c == 0x34) {
            if (a == 0) {
                r = 0x43;
            }
        } else if (c == 0x4B) {
            if (a == 1) {
                r = 0x44;
            }
        } else if (c == 0xC) {
            if (a == 0) {
                r = 0x45;
            }
        } else if (c == 0xA) {
            if (a == 3) {
                r = 0x46;
            }
        }
        break;
    }

    if (r < 0x4E) {
        func_0017BD10(r);
    }
}
