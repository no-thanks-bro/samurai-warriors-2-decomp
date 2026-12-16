#ifndef TU_0034D1E0_H
#define TU_0034D1E0_H

#include "common.h"

/* tu_0034D1E0 (batch 223): the page drawing of the treasures state - what StateTreasures.c
   calls, with the definitions' types. The pack is cmnparts.h's CpBuf (incomplete here); a list
   is passed as `int *` (StateTreasures.c casts its TrList at the calls - same code). */
struct CpBuf;

/* the page change set-up (sets the interpolators and the busy flag) */
void func_0034D1E0(int k);
/* the four corner parts of every page, the page title, page 0 */
void func_0034E760(struct CpBuf *b);
void func_0034E8B0(struct CpBuf *b, int page);
void func_0034E960(struct CpBuf *b, u8 cur);
/* page 1: the records of the character l[pos] */
void func_0034F3C0(struct CpBuf *pk, struct CpBuf *pb, void *unused, struct CpBuf *pc, int dir,
                   int *l, u8 e, u8 cur, u8 pos);
/* 1 when entry cur is below the number of character k's open treasures */
int func_0034FA70(int k, u8 cur);
/* page 4: the character list l */
void func_00350730(struct CpBuf *pa, struct CpBuf *pb, void *pc, int *l, int dir, u8 e, u8 cur,
                   u8 pos);
/* upload the 0x36 images of the pack b */
void func_00350B30(struct CpBuf *b);
/* page 5; pages 3, 7, 2 (the list windows of tu_002F9D10); page 6 */
void func_00351C30(struct CpBuf *pa, void *pb, struct CpBuf *pc, u8 cur);
void func_00351DF0(struct CpBuf *b, int *l, int n, u8 c, u8 sel);
void func_00351E20(struct CpBuf *b, int *l, int n, u8 c, u8 side, u8 sel);
void func_00351E50(struct CpBuf *b, struct CpBuf *pk, int *l, int n, u8 c, u8 sel);
void func_00352320(void *pa, struct CpBuf *pb, struct CpBuf *pc, u8 cur);

#endif
