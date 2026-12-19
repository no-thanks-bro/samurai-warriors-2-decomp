/* tu_0023BAE0.h - the scenario message window of tu_0023BAE0.c (batch 253; written from
   scratch in batch 258) that sc_ctrl.c, tu_00245B90.c and tu_00343F40.c call. The message
   block D_004C90A0 has no shared type yet (each caller keeps its own view), so
   func_0023BC70 (it takes the block) is not here: its callers keep local prototypes. */
#ifndef TU_0023BAE0_H
#define TU_0023BAE0_H

#include "common.h"

void func_0023BAE0(u8 *flags, int id, int mode);    /* start the voice, open the window */
void func_0023BDB0(u8 *out, int k);                 /* message k of table f4 */
void func_0023BE00(u8 *out, int k);                 /* message k of table f0 */
void func_0023BE50(void);                           /* per frame: open / close the window */
void func_0023C070(int play);                       /* open the window of the message's kind */
void func_0023C860(void);
void func_0023C870(u8 *a, u8 *b);                   /* set the two message tables */
void func_0023C890(void);
void func_0023C8A0(void);                           /* clear four fields */

#endif
