/* tu_00100DE0.h - display, vsync and DMA packets (tu_00100DE0.c, 0x100DE0-0x1023E0; batch 234,
 * promoted in batch 235): the functions other C units call, with the definitions' types.
 * include/types.h includes this header (four of these were declared there before).
 */
#ifndef TU_00100DE0_H
#define TU_00100DE0_H

#include "common.h"

void func_00100EA0(int *x, int *y);         /* the screen offset (clamped to +-24) */
void func_00100F60(int *x, int *y);         /* the screen offset */
int func_00100F80(void);                    /* screen width */
int func_00100F90(void);                    /* screen height */
f32 func_00100FA0(void);                    /* screen height (f32) */
u32 func_00100FB0(void);                    /* z buffer base pointer */
void func_001013D0(int mode);               /* the screen mode */
void func_00101440(int mode);
void func_001014A0(int on);
u8 *func_001014B0(int k);
int func_00102090(void);                    /* the vsync counter (D_0039C3A4) */
void func_001020A0(void);
void func_001020B0(void);                   /* wait for the vsync */
void func_00102310(int id);                 /* release an alarm */
int func_00102330(int ticks, void *cb, int *flag);  /* timer with a callback (SetAlarm) */
void func_00102350(void);
void func_00102380(void (*cb)(void));
void func_00102390(void (*cb)(u32 t), u32 n);   /* called before the frame wait */
void func_001023A0(void (*cb)(u32 t), u32 n);   /* called at the DMA end */
void func_001023B0(void);

#endif
