#ifndef MODELSUGO6_H
#define MODELSUGO6_H
/* ModelSugo6.c (0x2E6190-0x2E9440) functions other C units call (batch 67, moved from
   StateBattle.c's local list and ModelSugo6.c's forward declaration). */

#include "common.h"

void func_002E72F0(int i, int *t0, int *t1);    /* the two model numbers of board square i (batch 299) */
void func_002E7A60(int i, int t0, int t1);      /* gives square i these two models */
void func_002E87B0(int c);      /* piece colour c for the four parts of a model (batch 301) */
void func_002E8A80(int c);      /* the same for another one */
void func_002E8A90(void);
void func_002E8CA0(void);
void func_002E9140(int load);

#endif /* MODELSUGO6_H */
