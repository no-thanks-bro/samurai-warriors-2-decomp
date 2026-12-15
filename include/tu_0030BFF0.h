#ifndef TU_0030BFF0_H
#define TU_0030BFF0_H

/* tu_0030BFF0 (batch 213 as tu_00310490, renamed in batch 219): what other C units call with the definition's types.
   T310Pl (a player's item list, 0x9A: GcItem r[8], u8 n at 0x98, u8 sel at 0x99) is defined
   in tu_0030BFF0.c; StatePostBattle.c (SpoPl), StatePreBattle.c (SpbPl) and StateShop.c (ShopPl)
   have their own byte views of it and cast. */
typedef struct T310Pl T310Pl;

/* player list p: a copy of character ch's eight items, the number in use and the selected one */
void func_00311E40(T310Pl *p, int ch);

#endif
