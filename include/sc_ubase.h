/* sc_ubase.h - sc_ubase.c (0x19A520-0x19AD10): the base table loaded from LINKDATA BNS
 * 0x26 by func_0019A730. D_004C7850 is read by 73 functions in 32 units [V: refs.py]. */
#ifndef SC_UBASE_H
#define SC_UBASE_H

#include "common.h"

/* One record of the table (0x2C bytes) [V size; fields unknown]. Records
 * 0x24E..0x251 are copied in/out as a block by func_0019A630/func_0019A6A0. */
typedef struct {
    u8 pad00[6];
    u8 f06;         /* read by ev_config.c (records 0x24E/0x24F) */
    u8 f07;         /* 0x07 / 0x09: read with f06 by sc_ctrl.c 0x1833B0 */
    u8 pad08;
    u8 f09;
    u8 pad0A[0x22];
} UBaseRec;

/* 0x4C784C / 0x4C7850 (.bss): 4-byte pointers that the original addresses with lui/%lo,
 * not $gp - declared as incomplete arrays so MWCC does the same. Use [0]. */
extern void *D_004C784C[];      /* loaded block (BNS 0x26) */
extern UBaseRec *D_004C7850[];  /* = D_004C784C[0] + 4: the record table */

void func_0019A710(void);       /* free the loaded block (sc_ctrl.c 0x185CD0) */
void func_0019A730(void);       /* load it (sc_ctrl.c 0x185D00) */
int func_0019A520(u32 i);       /* (sc_ctrl.c 0x184750; batch 37) */

#endif /* SC_UBASE_H */
