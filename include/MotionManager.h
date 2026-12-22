/* MotionManager.h - types, variables and functions of MotionManager.c. */
#ifndef MOTIONMANAGER_H
#define MOTIONMANAGER_H

#include "common.h"
#include "types.h"

/* effect object (0xC0), pool D_004BD2F0 (.bss, 0x40 entries): func_001776A0 takes the next free
 * slot (b8C_2 = busy; b8C_0 set -> released with func_001B4A30 first). Cleared by 0x177A20. */
typedef struct {
    u8 pad00[0x20];
    QVec f20;           /* 0x20 */
    QVec f30;           /* 0x30 position */
    u8 pad40[0x30];
    int f70;            /* 0x70 */
    u8 pad74[0x10];
    f32 f84;            /* 0x84 (Bullet.c) */
    int f88;            /* 0x88 */
    s8 b8C_0 : 1;       /* 0x8C */
    s8 b8C_1 : 1;
    s8 b8C_2 : 1;       /* busy */
    s8 b8C_3 : 1;
    u8 pad8D[3];
    int f90;            /* 0x90 */
    u16 f94;            /* 0x94 pool index */
    s16 f96;            /* 0x96 */
    int f98;            /* 0x98 */
    int f9C;            /* 0x9C */
    int fA0;            /* 0xA0 */
    int fA4;            /* 0xA4 */
    u8 padA8[4];
    int fAC;            /* 0xAC */
    u64 fB0;            /* 0xB0 */
    int fB8;            /* 0xB8 */
    u8 padBC[4];
} Eff;
extern Eff D_004BD2F0[];
Eff *func_001776A0(void);

/* signed 1-bit flags in bytes inside big .bss objects (size unknown, > 8) */
typedef struct {
    s8 b0 : 1;
    s8 b1 : 1;          /* 0x4C4360 bit 1 */
    s8 rest : 6;
    u8 pad[15];
} Flags4C4360;
extern Flags4C4360 D_004C4360;
extern Flags4C4360 D_004C45A0;
void func_0017AD60(void);
int func_0017ADF0(int i, int b, int w);  /* (SceneTitle.c) */
int func_0017AEF0(int i);
/* (StateBattle.c) */
void func_00177A20(void);
void func_00177C30(void);
void func_00178CC0(int side);
void func_00179AD0(void);
void func_001769A0(int k);
void func_00177CB0(f32 t);
void func_00178440(void);
void func_00178CA0(void);
void func_001798F0(void);
void func_001799A0(int k);
void func_00179BE0(void);
/* the camera object (0x240 bytes). Its layout is in MotionManager.c; other units pass a pointer to
 * their own view with a cast. */
typedef struct MmCam MmCam;
void func_00179EC0(MmCam *c);       /* camera defaults (eye, far clip ...) */
void func_0017A020(MmCam *c, int k);
void func_0017A1F0(MmCam *c);       /* view / projection matrices from eye and target */

#endif /* MOTIONMANAGER_H */
