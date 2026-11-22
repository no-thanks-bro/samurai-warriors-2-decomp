/* RelayCamera.h - RelayCamera.c types and functions other C units use (batch 29). */
#ifndef RELAYCAMERA_H
#define RELAYCAMERA_H

#include "common.h"

typedef struct {
    float v[4];
} __attribute__((aligned(16))) Vec4s; /* aligned(16): copied with one lq/sq (MWCC honours it) */

void func_00343BA0(Vec4s *pos, int idx, float rot);   /* (Field.c 0x18FCA0) */

#endif /* RELAYCAMERA_H */
