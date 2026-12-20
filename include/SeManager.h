/* SeManager.h - SeManager.c functions other C units call (im_main.c, im_manager.c, StateInitialize.c, StateConfig.c). */
#ifndef SEMANAGER_H
#define SEMANAGER_H

#include "common.h"

/* One SE bank (0x24 bytes), table of 181 (0xB5) banks at 0x36A9B0 (.data); also read by
   tu_00114ED0.c (func_00117EB0, the sound library slots) - moved here in batch 265 */
typedef struct {
    u32 spu;     /* 0x00 SPU2 address of the bank (set when loaded) */
    int f04;     /* 0x04 */
    int f08;     /* 0x08 */
    int f0C;     /* 0x0C */
    int f10;     /* 0x10 sectors of the second part (0 = none) */
    int f14;     /* 0x14 sector offset in BNS 0xF5 */
    u32 size;    /* 0x18 bytes in SPU2 RAM */
    int lib;     /* 0x1C sound library group/handle (4..10 = loadable banks) */
    int slot;    /* 0x20 library slot, 15 = not loaded */
} SeBank;

extern int D_0039C678;                                      /* (im_manager.c) */

int func_00244110(void);                                   /* (im_manager.c) */
int func_00244260(int id);                                 /* (im_manager.c) */
void func_00244840(int id, int a1);                        /* (im_manager.c) */
int func_00244210(int id);                                  /* 0 if id > 0x5AA */
void func_00244890(int id, int a1, int a2, int a3, int a4); /* play (3D) by id >> 8 bank */

void func_002447C0(void);                                  /* (SceneChapterTitle.c) */
void func_002446F0(u8 vol);                                /* (StateConfig.c) */
void func_00245070(u8 vol);                                /* (StateConfig.c) */
void func_00245A50(int a);                                 /* (StateConfig.c) */
int func_00244080(void);                                   /* (StateShop.c) */
void func_002445C0(void);                                  /* (StateShop.c) */
void func_002440B0(int id);                                /* (StateShop.c, batch 65) */
/* (batch 67, moved from StateBattle.c's local list) */
void func_00245970(void);
void func_002459C0(void);
void func_00245AD0(void);
/* (batch 123, tu_001DDC50.c) */
int func_00244140(int a, int b);
void func_00244E70(void);
/* (batch 125, tu_0023C8C0.c) */
void func_00244F10(int on);
/* (batch 139, tu_0027C110.c) */
int func_00244500(void);

#endif /* SEMANAGER_H */
