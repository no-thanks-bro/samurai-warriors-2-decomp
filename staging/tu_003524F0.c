/* tu_003524F0: written from scratch as a staging file (batch 230). The file map's rows
   tu_003524F0 (0x3524F0-0x352660, 5 functions) and tu_00352660 (0x352660-0x352680, 1
   function) as one file: docs/notes/batch230.md, "Unit boundary: tu_003524F0".

   The save block D_005F4200 (0x20028 bytes, copied whole by saveload.c): a state word, the
   offsets of nine sub-blocks and the data. func_003525E0 / func_00352620 lay the block out
   with one of two tables of nine block writers (each takes the write position and returns
   the next; a block starts 16-aligned) and mark the block (state 1 / 2);
   func_00352660 drops it; func_003525B0 is the start of sub-block k (read back by Field,
   ItemModel, ObjAction, SceneTitle, Stage, sc_ctrl, ...).

   Data used:
     .bss    0x5F4200-0x614230  the save block D_005F4200 (extern; its first word sits in
                                tu_0034D1E0's file-map row)
     .bss    D_005C19D0         a flag byte of another unit (extern)
     .rodata 0x39A270-0x39A2D0  the two writer tables D_0039A270 / D_0039A2A0 (from C) */

#include "common.h"
#include "types.h"          /* func_00118BC0, func_00352660 */

/* ---- types ---- */

/* the save block D_005F4200 */
typedef struct {
    int f0;                 /* 0x00 0 = none, 1 / 2 = laid out by func_003525E0 / 0x352620 */
    int off[9];             /* 0x04 the sub-blocks' offsets in data */
    u8 data[0x20000];       /* 0x28 */
} T3524Save; /* 0x20028 */

/* a block writer: writes its block at p, returns the end */
typedef u8 *(*T3524Fn)(u8 *p);

/* ---- data ---- */

extern T3524Save D_005F4200;        /* .bss */
extern u8 D_005C19D0[];             /* .bss a flag byte (saveload.c) */

/* ---- functions of other units (the writers) ---- */

u8 *func_001A5570(u8 *p);           /* tu_001A1EB0.c */
u8 *func_00184CF0(u8 *p);           /* sc_ctrl.c */
u8 *func_001C39D0(u8 *p);           /* tu_001BF8E0 */
u8 *func_00257370(u8 *p);           /* ItemModel.c */
u8 *func_0018D230(u8 *p);           /* Field.c (asm) */
u8 *func_00193CD0(u8 *p);           /* Stage.c (there: void (void), a pass-through) */
u8 *func_002BBE40(u8 *p);           /* ObjAction.c */
u8 *func_00250F90(u8 *p);           /* tu_0024EDC0.c */
u8 *func_001A5260(u8 *p);           /* tu_001A1EB0.c */

/* the two writer tables (0x24 bytes each, 16-aligned) */
T3524Fn const D_0039A270[9] = {
    func_001A5570, func_00184CF0, func_001C39D0, func_00257370, func_0018D230,
    func_00193CD0, func_002BBE40, func_00250F90, func_001A5260,
};
T3524Fn const D_0039A2A0[9] = {
    func_001A5570, NULL, NULL, func_00257370, NULL, NULL, NULL, NULL, func_001A5260,
};

/* ---- prototypes ---- */

void func_003524F0(T3524Save *s, T3524Fn const *fn);
void func_00352580(void);
u8 *func_003525B0(int k);
void func_003525E0(void);
void func_00352620(void);

/* ---- functions ---- */

/* lay out block s: the nine sub-blocks written by fn[] one after the other, 16-aligned (the
   writer read before the offset is stored: its `lw` ahead of the `beqz`) */
//@ func_003524F0 0x3524F0
void func_003524F0(T3524Save *s, T3524Fn const *fn)
{
    u8 *p = s->data;
    int i;

    for (i = 0; i < 9; i++) {
        T3524Fn f = fn[i];

        s->off[i] = p - s->data;
        if (f != NULL) {
            p = f(p);
        }
        p = (u8 *)(((u32)p + 15) & ~15);
    }
}

/* clear the save block */
//@ func_00352580 0x352580
void func_00352580(void)
{
    func_00118BC0(&D_005F4200, sizeof(T3524Save));
}

/* the start of sub-block k */
//@ func_003525B0 0x3525B0
u8 *func_003525B0(int k)
{
    return D_005F4200.data + D_005F4200.off[k];
}

/* lay the save block out with the full table */
//@ func_003525E0 0x3525E0
void func_003525E0(void)
{
    func_003524F0(&D_005F4200, D_0039A270);
    D_005F4200.f0 = 1;
    D_005C19D0[0] = 1;
}

/* lay the save block out with the short table */
//@ func_00352620 0x352620
void func_00352620(void)
{
    func_003524F0(&D_005F4200, D_0039A2A0);
    D_005F4200.f0 = 2;
    D_005C19D0[0] = 1;
}

/* drop the save block */
//@ func_00352660 0x352660
void func_00352660(void)
{
    D_005F4200.f0 = 0;
    D_005C19D0[0] = 0;
}
