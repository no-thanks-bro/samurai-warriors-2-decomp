/* HorseModel.h - HorseModel.c functions other C units call (ModelManager.c). */
#ifndef HORSEMODEL_H
#define HORSEMODEL_H

#include "common.h"

void func_002F3750(void);   /* init (ModelManager 0x1C4330) */
void func_002F38A0(void);   /* release the shared horse data, models and instances */
void func_002F3920(void);   /* mark every horse instance free */

#endif /* HORSEMODEL_H */
