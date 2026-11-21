/* model.h - the generic model object and model instance of the 0x148xxx/0x14Fxxx module
 * (tu_00147B30 / tu_0014FF00, still asm). Used with the same functions by HorseModel.c
 * and FlagModel.c [V: both match with these declarations]. Field names: only what the
 * C units read so far. */
#ifndef MODEL_H
#define MODEL_H

#include "common.h"

/* Model (0x30 bytes): set up from a loaded model file. */
typedef struct {
    u8 data[0x30];
} Model;

/* Model instance (0x170 bytes). */
typedef struct {
    u8 pad[0x160];
    int f160;       /* 0x160 */
    u8 pad164[4];
    s8 used : 1;    /* 0x168 bit 0: instance allocated */
    u8 pad169[7];
} ModelInst;

void func_00148500(Model *m);                       /* init */
void func_001486C0(void *file, Model *m, u64 tex);  /* set up from a loaded file + texture handle */
void func_00148740(Model *m);                       /* release */
void func_0014FC20(ModelInst *inst);
void func_0014FC80(ModelInst *inst, int);
void func_0014FD20(ModelInst *inst);
void func_00150070(ModelInst *inst, Model *m);

#endif /* MODEL_H */
