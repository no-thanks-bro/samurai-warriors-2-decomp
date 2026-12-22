/* ObjAction.h - functions of ObjAction.c (0x2B9890-0x2BBF00) used by other units. */
#ifndef OBJACTION_H
#define OBJACTION_H

#include "common.h"
#include "types.h"

/* Type of action entry i (D_0039C71C[i].type, a byte). Returns `int`: with `u8` the callers in
   StgTexture.c mask it again. */
int func_002BB320(int i);

/* (sc_ctrl.c 0x18A490) a1 is int: the callers pass it unmasked */
void func_002BB340(int i, int a1);
/* (sc_ctrl.c) */
void func_002BA080(int mode, u8 a1);

/* (Field.c) */
void func_002B9E70(u8 *pos);
void func_002B9FC0(void);
/* nearest crossing of the segment p1-p2 (cell pairs) */
void func_002BA170(int a0, u8 *p1, u8 *p2, QVec *out, f32 *dir);

/* (tu_001DDC50.c) */
void func_002BB9E0(void);
void func_002BBB60(void);
/* (tu_00196E60.c) */
void func_002BB610(void);
void func_002BB640(void);
void func_002BB7B0(void);

/* the scratchpad bit per stage object,
   0x50 bytes */
#define OBJ_SEEN ((u8 *)0x700001E0)

#endif /* OBJACTION_H */
