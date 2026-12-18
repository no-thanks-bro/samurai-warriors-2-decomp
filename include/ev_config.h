#ifndef EV_CONFIG_H
#define EV_CONFIG_H
/* ev_config.c (0x2167F0-0x2179F0) functions other C units call (batch 60). */

#include "common.h"

void func_00217750(void);   /* (StateBattle.c) */
void func_002176E0(void);   /* (StateBattle.c; batch 67) */
/* (batch 123, tu_001DDC50.c) */
int func_00216A80(void);
int func_00216AB0(void);
int func_00216AE0(void);
int func_00216B30(void);    /* func_00216A80() || func_00216AB0() */
void func_00216DE0(void);
void func_002177A0(void);
/* (batch 245, tu_0031DDD0.c: the event requests; the definitions' types) */
int func_00216C50(u8 x);                    /* the event person of an officer's person byte */
void func_00216CF0(int which);
void func_00216DB0(void);
void func_00216E10(int x);
void func_00216E30(int on, int ev, u32 sub);
void func_00216FB0(int on, int ev, u32 sub, int ev2, u32 sub2);
void func_00217020(void);
void func_00217230(void);
void func_00217490(int wait, int alt);
void func_00217670(void);
void func_00217690(int i, int reset, int mark);
void func_00217810(void);
void func_00217980(void);

#endif /* EV_CONFIG_H */
