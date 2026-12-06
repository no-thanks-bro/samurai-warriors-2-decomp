#ifndef TU_0021DBE0_H
#define TU_0021DBE0_H
/* tu_0021DBE0 (0x21DBE0-0x21E350, the stage cell pairs) functions other C units call (batch 95;
   tu_0021DBE0.c includes it). */

#include "common.h"

u8 *func_0021E060(u8 *c);   /* the pair of the record at cell c, or NULL (sc_ubase.c had a local
                               `int (s8 *)` copy; it only tests the result - same code) */

#endif /* TU_0021DBE0_H */
