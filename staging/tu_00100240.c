/* tu_00100240: written from scratch as a staging file (batch 234). The first part of the
   file map's row tu_00100240 (0x100240-0x100DE0): 0x100240-0x100840, 6 functions. The rest
   of the row (0x100840-0x100DE0, the CD read queue) is staging/tu_00100840.c - boundary:
   docs/notes/batch234.md, "Unit boundary: tu_00100240 / tu_00100840".

   The game's mode loop. main (tu_001029F0) calls func_00100570, which sets everything up
   (func_00100260: the mode block, the first mode's entry, every system's init), then runs
   one mode after the other until the quit flag is set: each mode is an entry of the table
   D_00374300 (28 entries of 0x24 bytes: id, init, exit, step, draw, ...), copied to the
   current entry D_0039C8A4 whenever the mode block's `cur` changes (func_001004D0).

   Data used:
     .rodata 0x374300-0x3746F0  D_00374300, the mode table (function pointers) - extern
     .bss    0x39C880-0x39C8C8  the frame time D_0039C880, the result D_0039C884, the quit
                                flag D_0039C888, the skip-step flag D_0039C88C, D_0039C890,
                                the mode block D_0039C894 (types.h), the current entry
                                D_0039C8A4 - extern
     .sbss   0x39C40C / 0x39C410 two flags of tu_00103060_pad_multitap (reset request) */

#include "common.h"
#include "types.h"          /* Mode39C894 D_0039C894, D_0039C890, func_00103810 */

/* ---- types ---- */

/* a mode: an entry of the table D_00374300 */
typedef struct {
    int id;                 /* 0x00 the mode number (index of the entry) */
    void (*init)(void);     /* 0x04 start */
    void (*exit)(void);     /* 0x08 end */
    int (*step)(f32 dt);    /* 0x0C one frame; nonzero = draw this frame */
    void (*draw)(void);     /* 0x10 */
    void (*flip)(void);     /* 0x14 after the draw */
    void (*reinit)(void);   /* 0x18 start again (the same mode requested again), or NULL */
    void (*reexit)(void);   /* 0x1C end before a requested mode, or NULL */
    void (*reset)(void);    /* 0x20 soft reset, or NULL */
} T100Mode; /* 0x24 */

/* ---- data (all extern) ---- */

extern u8 D_00374300[];             /* .rodata T100Mode[28] */
#define T100_TBL ((T100Mode *)D_00374300)

extern f32 D_0039C880[];            /* .bss the frame time (1.0) */
extern int D_0039C884[];            /* .bss the result of the loop */
extern int D_0039C888[];            /* .bss quit */
extern int D_0039C88C[];            /* .bss step without the mode's step function */
extern T100Mode D_0039C8A4;         /* .bss the current mode's entry */

extern int D_0039C40C;              /* .sbss (tu_00103060_pad_multitap) */
extern int D_0039C410;              /* .sbss (tu_00103060_pad_multitap) */

extern void _root(void);            /* crt0; _root + 0x10 is an empty function (`jr ra`) */

/* ---- prototypes ---- */

void func_00104050(void);
void func_00147A30(void);
void func_001B2D40(void);
void func_001BF830(void);
void func_001A4E30(void);
void func_00245B20(void);
void func_001945B0(void);
void func_00185D00(void);
void func_00177750(void);
void func_001FA130(void);
void func_003439A0(void);
void func_00216D40(void);
void func_001CDB60(void);
void func_0031FC30(void);
void func_0021DBB0(void);
void func_00177990(void);
void func_001FA1E0(void);
void func_003439F0(void);
void func_00216D90(void);
void func_001CDC70(void);
void func_00185CD0(void);
void func_00194580(void);
void func_001A4F60(void);
void func_0031FCF0(void);
void func_001BF860(void);
void func_00147B20(void);
void func_001B2E60(void);
void func_00245B50(void);
void func_00103FE0(void);
void func_001BF890(void);
void func_00106BD0(f32 dt);
void func_00245B00(void);
void func_00106C10(void);
void func_00106C40(f32 dt);
void func_001A4AD0(void);

void func_001014A0(int a);                      /* tu_00100DE0 */
void func_001020B0(void);                       /* tu_00100DE0: wait for the vsync */
void func_00102390(void (*cb)(u32 t), u32 n);   /* tu_00100DE0: called before the frame wait */
void func_001023A0(void (*cb)(u32 t), u32 n);   /* tu_00100DE0: called at the DMA end */

static void func_00100240(u32 t);
static void func_00100260(void);
static void func_001003F0(void);
static void func_00100480(void);
static void func_001004D0(void);
int func_00100570(void);

//@ func_00100240 0x100240
static void func_00100240(u32 t) {
    *(int *)0x70000174 = t >= 0x107;
}

//@ func_00100260 0x100260
static void func_00100260(void) {
    D_0039C884[0] = 0;
    D_0039C888[0] = 0;
    D_0039C88C[0] = 0;
    D_0039C890[0] = 0;
    D_0039C880[0] = 1.0f;
    D_0039C894.prev = 0x1C;
    D_0039C894.cur = 0;
    D_0039C894.next = 0x1C;
    D_0039C894.req = 0x1C;
    D_0039C8A4 = T100_TBL[D_0039C894.cur];
    func_00104050();
    func_00103810(0);
    func_001B2D40();
    func_00147A30();
    func_001BF830();
    func_001A4E30();
    func_00245B20();
    func_001945B0();
    func_00185D00();
    func_00177750();
    func_001FA130();
    func_003439A0();
    func_00216D40();
    func_001CDB60();
    func_0031FC30();
    func_0021DBB0();
    func_00102390(func_00100240, 100);
    func_001023A0((void (*)(u32))((u8 *)_root + 0x10), 0xF0);
}

//@ func_001003F0 0x1003F0
static void func_001003F0(void) {
    func_00103810(0);
    func_00177990();
    func_001FA1E0();
    func_003439F0();
    func_00216D90();
    func_001CDC70();
    func_00185CD0();
    func_00194580();
    func_001A4F60();
    func_0031FCF0();
    func_001BF860();
    func_00147B20();
    func_001B2E60();
    func_00245B50();
    func_00103FE0();
}

//@ func_00100480 0x100480
static void func_00100480(void) {
    func_001BF890();
    func_00106BD0(D_0039C880[0]);
    func_00245B00();
    func_00106C10();
    func_00106C40(D_0039C880[0]);
    func_001A4AD0();
}

//@ func_001004D0 0x1004D0
static void func_001004D0(void) {
    if (D_0039C894.cur < 0x1C) {
        D_0039C8A4 = T100_TBL[D_0039C894.cur];
    }
}

//@ func_00100570 0x100570
int func_00100570(void) {
    func_001014A0(0);
    func_00100260();
    while (!D_0039C888[0]) {
        func_001004D0();
        if (D_0039C894.req < 0x1C && D_0039C894.cur == D_0039C894.req) {
            D_0039C894.req = 0x1C;
            if (D_0039C8A4.reinit) {
                D_0039C8A4.reinit();
            } else {
                D_0039C8A4.init();
            }
        } else {
            D_0039C8A4.init();
        }
        func_001014A0(1);
        while (D_0039C894.cur == D_0039C8A4.id) {
            if (D_0039C88C[0]) {
                D_0039C8A4.draw();
            } else if (D_0039C8A4.step(D_0039C880[0])) {
                D_0039C8A4.draw();
            }
            if ((D_0039C894.cur == D_0039C8A4.id || D_0039C890[0]) && !D_0039C40C && !D_0039C410) {
                D_0039C8A4.flip();
                D_0039C890[0] = 0;
            } else {
                func_001014A0(0);
            }
            func_00100480();
            if (D_0039C40C || D_0039C410) {
                func_001020B0();
                func_001020B0();
                if (D_0039C8A4.reset) {
                    D_0039C8A4.reset();
                }
                D_0039C40C = 0;
                D_0039C410 = 0;
                D_0039C894.prev = D_0039C894.cur;
                D_0039C894.cur = 0x1B;
                D_0039C894.req = 0x1C;
                D_0039C894.next = 0x1C;
            }
        }
        if (D_0039C894.req < 0x1C) {
            if (D_0039C8A4.reexit) {
                D_0039C8A4.reexit();
            } else {
                D_0039C8A4.exit();
            }
        } else {
            D_0039C8A4.exit();
        }
    }
    func_001014A0(0);
    func_001003F0();
    return D_0039C884[0];
}
