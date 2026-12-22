/* tu_00196E60.h - functions of tu_00196E60.c (0x196E60-0x197AB0), the stage's object tables, used
   by other units. func_00196F70 (the number of stage objects) is in types.h; func_001979D0 /
   func_00197A10 are declared by Stage.c with other types. */
#ifndef TU_00196E60_H
#define TU_00196E60_H

#include "types.h"          /* Obj70, QVec */
#include "model.h"          /* ModelInst2 */

void func_00196EE0(void);                   /* (Stage.c) */
int func_00196FA0(void);                    /* counter (StgTexture.c) */
int func_00196FB0(void);                    /* counter++, returns the old value (StgTexture.c) */
int func_00197000(void);
int func_00197010(void);
int func_00197060(void);
void func_00197070(int k);                  /* the matrix tables of side k (Stage.c) */
void func_00197210(int mode, f32 f);        /* draw distances (Stage.c) */
int func_001972D0(Obj70 *o);                /* add o to the 4 slots: 1, or 0 when full */
int func_00197320(Obj70 *o);                /* remove o: 1, or 0 when not there */
void func_00197370(ModelInst2 *m);          /* (tu_001E2F60.c) */
void func_001973E0(void);                   /* clear the two pointers fAE8 / fAEC (tu_001E2F60.c) */
void func_00197400(void);                   /* draw the slots' objects (StgTexture.c) */
void func_00197570(Obj70 *o);               /* (StgTexture.c) */
void func_001975E0(Obj70 *o);               /* (StgTexture.c) */
void func_00197620(void);                   /* (Stage.c) */
void func_00197980(void);                   /* (Stage.c) */
u8 *func_00197690(u8 *p);                   /* save-block writer / reader (Stage.c) */
u8 *func_00197790(u8 *p);

#endif
