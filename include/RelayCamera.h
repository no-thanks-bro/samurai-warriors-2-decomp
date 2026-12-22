/* RelayCamera.h - types and functions of RelayCamera.c. */
#ifndef RELAYCAMERA_H
#define RELAYCAMERA_H

#include "common.h"

typedef struct {
    float v[4];
} __attribute__((aligned(16))) Vec4s; /* aligned(16): copied with one lq/sq */

void func_00343BA0(Vec4s *pos, int idx, float rot);   /* (Field.c 0x18FCA0) */

void func_00343B20(void);
int func_00343CA0(f32 dt);
void func_00343D60(void);
void func_00343F20(void);

#endif /* RELAYCAMERA_H */
