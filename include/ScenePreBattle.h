#ifndef SCENEPREBATTLE_H
#define SCENEPREBATTLE_H
/* ScenePreBattle.c (0x2CDB80-0x2DB8E0) functions other C units call (batch 65). */

#include "common.h"

void func_002DA280(int ch, u8 side);    /* (StateShop.c func_002E5BD0) */

/* (batch 75) StatePreBattle.c loads / frees the scene's files and fills its lists. The record
   types stay in ScenePreBattle.c (only their tags here, the defining unit's types): callers with
   their own views cast at the call (same code) */
struct PbTeam;
struct PbList;
struct PbFiles;
struct PbSide;
void func_002CDBF0(int a);                  /* asm */
void func_002CEF70(struct PbTeam *t);
void func_002CF4C0(struct PbSide *s);       /* asm (parked) */
void func_002CF860(struct PbList *l);
void func_002CF960(struct PbFiles *f);
void func_002CFD40(struct PbFiles *f);
/* the work block's W.done words (0x5C50F0 + 0x330; tu_002BBF00.c, StatePreBattle.c) */
extern int D_005C5420[4];

#endif /* SCENEPREBATTLE_H */
