/* tu_002ED2E0.h - tu_002ED2E0.c functions other C units use (batch 171): the shop's screens
   that StateShop.c's func_002E5BD0 calls one per mode, the sound / mode switch func_002ED2E0
   (StateShop.c) and the 3-part bar func_002EF4D0 (SceneMugenSel.c). The types are the
   definitions'; the list records are the defining unit's structs as incomplete tags
   (StateShop.c casts its own views ShopItem / ShopEnt / ShopRec at the calls - same code). */
#ifndef TU_002ED2E0_H
#define TU_002ED2E0_H

#include "common.h"

struct CpBuf;               /* cmnparts.h */
struct T2EDItem;            /* an item slot of the shop's grid (StateShop.c's ShopItem) */
struct T2EDEnt;             /* an entry of the two sale lists (StateShop.c's ShopEnt) */
struct T2EDRec;             /* a player's record list entry (StateShop.c's ShopRec) */

void func_002ED2E0(int k);                                      /* asm */
void func_002EED40(struct CpBuf *b, int a);
void func_002EEE00(struct CpBuf *b, int m, int pl);
void func_002EF4D0(struct CpBuf *b, int i, int x, int y, int w, int h, int v, int k);
void func_002F1470(struct CpBuf *buf, u8 *f, int id);
void func_002F1920(struct CpBuf *buf, void *b, int m, struct T2EDItem *row, u8 *f, int sel,
                   u8 c);
void func_002F1E40(struct CpBuf *buf, void *b, void *c, struct T2EDRec *r, u8 n, u8 s, u8 k,
                   int p);
void func_002F2240(struct CpBuf *buf, void *b, void *c, struct T2EDEnt *e, u8 n, u8 cur);
void func_002F26A0(struct CpBuf *buf, void *b, void *c, u8 s, u8 *l, int p);
void func_002F28E0(struct CpBuf *buf, void *b, void *c, u8 s, u8 *l, int p);
void func_002F2AC0(struct CpBuf *buf, void *b, void *c, struct T2EDEnt *e, u8 n, u8 x,
                   u8 cur);                                     /* asm (StateShop.c's types) */
void func_002F32D0(struct CpBuf *buf, void *b, void *c, u8 s, u8 *l, int p);
void func_002F3540(struct CpBuf *buf, void *b, void *c, u8 s, u8 *l, int p);

#endif /* TU_002ED2E0_H */
