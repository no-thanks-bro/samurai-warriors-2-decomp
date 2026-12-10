/* StateConfig.h - StateConfig.c functions other C units use (batch 29), and the two work
   types the options-screen windows of tu_002F9D10.c take (batch 169). */
#ifndef STATECONFIG_H
#define STATECONFIG_H

#include "common.h"

/* option work copy (StateConfig.c func_001EA370 fills it from the settings) */
typedef struct {
    int f0;             /* 0x00 = D_004E18F5 */
    int f4;             /* 0x04 = D_004E18F6 */
    int f8;             /* 0x08 = D_004E18F5 */
    int fC;             /* 0x0C = D_004E18F6 */
    u8 f10;             /* 0x10 !D_004E18F0.b1 */
    u8 f11;             /* 0x11 D_004E18F0.b2 */
    u8 f12;             /* 0x12 D_004E18F0.f3 == 0 */
    u8 f13;             /* 0x13 D_004E18DC */
    u8 pad14[4];
} CfgOpt; /* 0x18 */

/* work copy of one pad set-up (StateConfig.c's D_00582964; PartsSugo6.c's PsPadW has the
   same layout) */
typedef struct {
    int key[8];         /* 0x00 */
    u8 f20;             /* 0x20 */
    u8 f21;             /* 0x21 */
    u8 pad22[2];
} PadW; /* 0x24 */

void func_001EAC80(void);   /* (StateInitialize.c) */

#endif /* STATECONFIG_H */
