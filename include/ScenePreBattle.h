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

/* (batch 87) the briefing draws StatePreBattle.c's func_002345D0 calls (the defining unit's types
   as tags; StatePreBattle.c passes its own .bss labels with casts). func_002D9B60's p2 / p5 and
   func_002DA820's second parameter are pointers, func_002DA990's p3 is u8 (and func_002D7E80's,
   which it is passed on to): the caller's argument loads need those types, the definitions match
   either way */
struct CpBuf;
struct PbSel;
void func_002D13E0(struct CpBuf *pk, void *tim, int k, int n, int j);
void func_002D1EF0(struct CpBuf *b, int c);
void func_002D3850(struct PbTeam *t);           /* asm */
void func_002D48F0(int unused, struct PbSide *s);   /* asm (parked) */
void func_002D9870(struct CpBuf *pk, u8 *sel, struct PbList *l, struct PbTeam *t, int *off);
void func_002D9B60(struct CpBuf *pk, struct PbFiles *f, void *p2, u8 k, int p, u8 *p5);
void func_002D9EA0(struct CpBuf *pk, void **tb, u8 cur, u8 b, int p);  /* asm (parked) */
void func_002DA3F0(int x, int y, u8 cur, int pl, struct PbSel *s);
void func_002DA5F0(int x, int *y, u8 cur, int pl, struct PbList *l);
void func_002DA820(struct PbSide *s, void *unused, int p2);
void func_002DA990(int p0, u8 p1, u8 p2, u8 p3, int p4, struct PbTeam *t);
void func_002DAAA0(int i);                      /* asm (parked) */
void func_002DAD00(struct CpBuf *pk, struct CpBuf *b, u8 k);
void func_002DB390(struct CpBuf *pk, struct PbFiles *f, u8 k, int p);
void func_002DB870(void);

/* (batch 121) tu_002BBF00.c's pre-battle windows: the gradient bar (PbBar, the defining unit's type
   as a tag), the background tiles (asm, parked) and the gauge */
struct PbBar;
void func_002CFE10(int x, int y, int z, int k, u8 alpha);
void func_002D17C0(struct PbBar *b);
void func_002D1A40(void);                       /* asm (parked) */
extern struct PbBar D_0036D180, D_0036D190, D_0036D1A0;

/* (batch 129) tu_002BBF00.c's side page (func_002BDFE0): the list panel, the team panel (asm,
   parked) and the strength bar (moved from ScenePreBattle.c's local list) */
void func_002D6F20(int x, int y, int z, int w, u8 alpha, int k, struct PbList *l, u8 sel, int skip);
void func_002D0970(int x, int y, int z, int w, u8 a, struct PbTeam *t);   /* asm (parked) */
void func_002D0070(int x, int y, int k);

#endif /* SCENEPREBATTLE_H */
