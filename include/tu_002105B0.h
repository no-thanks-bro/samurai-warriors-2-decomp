/* tu_002105B0 (batch 247): the stage model set in SPR 0x180-0x198 - the functions other units
   call, with the definitions' types. The model record is incomplete here (the layout
   `struct T210Mdl` stays in tu_002105B0.c). Not included by tu_00204B00.c: it reads the
   models as its own T204Mdl and masks func_002105B0's result with (u8) - with the u8 return
   its func_00207F70 loses that andi (98.4%), so it keeps an int copy. tu_00332E20.c keeps
   its T33Vec view of func_002106B0. */
#ifndef TU_002105B0_H
#define TU_002105B0_H

#include "common.h"
#include "types.h"          /* QVec */

typedef struct T210Mdl T210Mdl;

u8 func_002105B0(u16 id, int k);            /* byte k of model id's info record */
T210Mdl *func_002105D0(u16 id);             /* the three model lists */
T210Mdl *func_002105F0(u16 id);
T210Mdl *func_00210610(u16 id);
T210Mdl *func_00210630(int k);              /* fixed model k (after the count) */
void *func_00210650(u16 id);                /* the shape-box table of model id */
u32 func_00210670(u16 id);                  /* number of shape boxes */
u8 *func_00210690(u16 id);                  /* their kinds */
QVec *func_002106B0(u16 id);                /* the box (min, max) of model id, or NULL */
void func_002109D0(void);                   /* free the box tables */
void func_00210A30(u8 *a, u32 *b);          /* set up from the stage's model file b */

#endif
