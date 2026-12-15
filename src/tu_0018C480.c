#include "common.h"
#include "types.h"      /* StageHdr *D_0039C4E8, func_00118E30 (memcpy) */
#include "Field.h"      /* FldCell / FldInfo, fld_cell() */
#include "tu_0018C480.h"   /* func_0018C7C0 / func_0018C8C0 (batch 113) */

/* tu_0018C480.c - 0x18C480-0x18C930, the battle map cell helpers (batch 217: the whole unit
 * in C). Cells are (x, z) byte pairs; a cell is 5 x 5 sub-cells of 1000 units, a map cell
 * 5000 units. */

/* sc_ctrl.c's work block D_004C7840 (ScBlk there): the script's 16 argument words at 0x1BA8
 * (0x4C93E8), saved / loaded / cleared here. */
typedef struct {
    u8 pad0[0x1BA8];
    int f1BA8[0x10];            /* 0x1BA8 (0x4C93E8) */
} T18CBlk;
extern T18CBlk D_004C7840;
extern int D_004C93E8[0x10];    /* = D_004C7840.f1BA8: func_0018C570 reaches it by its own label */

int func_00190780(u8 *c);       /* tu_00190780 (asm): fld_cell(D_0039C4E8, c) != NULL */
int func_0011BAB0(int x);       /* abs (im_manager.c) */

//@ func_0018C480 0x18c480
u8 *func_0018C480(u8 *p) {
    u32 i;
    for (i = 0; i < 0x10; i++) {
        func_00118E30(&D_004C7840.f1BA8[i], p, 4);
        p += 4;
    }
    return p;
}

//@ func_0018C4F0 0x18c4f0
u8 *func_0018C4F0(u8 *p) {
    u32 i;
    for (i = 0; i < 0x10; i++) {
        func_00118E30(p, &D_004C7840.f1BA8[i], 4);
        p += 4;
    }
    return p;
}

//@ func_0018C560 0x18c560
void func_0018C560(void) {
}

//@ func_0018C570 0x18c570
void func_0018C570(void) {
    u32 i;
    for (i = 0; i < 0x10; i++) {
        D_004C93E8[i] = 0;
    }
}

//@ func_0018C5C0 0x18c5c0
int func_0018C5C0(f32 *p) {
    u8 c[2];
    c[0] = (int)p[0] / 5000;
    c[1] = (int)p[1] / 5000;
    return func_00190780(c);
}

//@ func_0018C640 0x18c640
int func_0018C640(u8 *c) {
    StageHdr *h = D_0039C4E8;
    u8 t[2];
    FldCell *cell;
    t[0] = c[0] / 5;
    t[1] = c[1] / 5;
    cell = fld_cell(h, t);
    if (cell == NULL) {
        return 0;
    }
    return (cell->f0->f18[(u8)(c[1] % 5)] & (1 << (u8)(c[0] % 5))) == 0;
}

//@ func_0018C740 0x18c740
int func_0018C740(f32 *p) {
    u8 c[2];
    c[0] = (int)p[0] / 1000;
    c[1] = (int)p[1] / 1000;
    return func_0018C640(c);
}

//@ func_0018C7C0 0x18c7c0
int func_0018C7C0(u8 *a, u8 *b) {
    if (a[0] == b[0]) {
        if (a[1] < b[1]) {
            return 2;
        } else if (b[1] < a[1]) {
            return 6;
        } else {
            return 8;
        }
    } else if (a[0] < b[0]) {
        if (a[1] < b[1]) {
            return 1;
        } else if (b[1] < a[1]) {
            return 7;
        } else {
            return 0;
        }
    } else {
        if (a[1] < b[1]) {
            return 3;
        } else if (b[1] < a[1]) {
            return 5;
        } else {
            return 4;
        }
    }
}

/* ---- s11: 0x18c890, float, R5900 mula/madd */
typedef struct { float x, y; } V2;
//@ func_0018C890 0x18c890
float func_0018C890(V2 *a, V2 *b) {
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    return dx * dx + dy * dy;
}

//@ func_0018C8C0 0x18c8c0
int func_0018C8C0(u8 *a, u8 *b) {
    int dx = func_0011BAB0(a[0] - b[0]);
    int dz = func_0011BAB0(a[1] - b[1]);
    if (dz < dx) {
        return dx;
    }
    dx = dz;
    return dx;
}
