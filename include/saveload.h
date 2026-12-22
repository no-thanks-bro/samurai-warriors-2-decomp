/* saveload.h - saveload.c functions other C units call (StateInitialize.c, StateConfig.c). */
#ifndef SAVELOAD_H
#define SAVELOAD_H

#include "common.h"

void func_0031FD10(void);      /* (StateInitialize.c, StateConfig.c) */
void func_0031FDF0(void);      /* (StateInitialize.c, StateConfig.c) */
void func_0031FE60(int k);     /* (StatePostBattle.c) */
int func_00322300(void);       /* (StateConfig.c) */
void func_00322530(void);      /* (StateInitialize.c, StateConfig.c) */
int func_00322ED0(void);       /* (StateConfig.c, StatePostBattle.c; tu_0023C8C0.c calls it with an argument) */
void func_00323100(void);      /* (StateConfig.c) */

#endif /* SAVELOAD_H */
