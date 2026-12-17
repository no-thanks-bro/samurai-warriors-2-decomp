/* tu_0019D020.h - unit names, titles, stage names and stat bonuses (tu_0019D020.c,
 * 0x19D020-0x19E2E0 = the file map's rows tu_0019D020 + tu_0019D310; batch 238, promoted in
 * batch 237): the functions other C units call, with the definitions' types.
 * include/types.h includes this header (five of these were declared there before).
 */
#ifndef TU_0019D020_H
#define TU_0019D020_H

#include "common.h"

char *func_0019D020(char *out, int a, int b);  /* a unit's (two-part) name into out */
char *func_0019D0B0(char *buf, int n);          /* the name of record n into buf */
char *func_0019D120(char *buf, int id);         /* the two-part name of record id into buf */
u16 func_0019D1E0(int i);                       /* record i's name id (f02) */
u16 func_0019D220(int i);                       /* record i's family name id (f00) */
char *func_0019D260(u8 *buf, int id);           /* item name into buf */
u16 func_0019D310(int i);                       /* record i + 0x1A4: name id */
u16 func_0019D340(int i);                       /* record i + 0x1A4: family name id */
char *func_0019D370(int ch);                    /* a character's title by its level */
char *func_0019D410(char *buf, int i);          /* the stage's name (by the game mode) */
char *func_0019D4B0(char *buf, int i);          /* the stage's place, "(%s)" */
u8 func_0019D550(int i, int k);                 /* an officer's best stat bonus of kind k */
s16 func_0019D650(int c, int k);                /* a character's stat bonus of kind k */
int func_0019D730(int pl, int amt);             /* add a pick-up's money / points (parked):
                                                   returns the new total */
void func_0019DA50(int a, int b);               /* asm */

#endif
