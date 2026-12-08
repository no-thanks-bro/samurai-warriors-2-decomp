/* ObjAction.h - functions of ObjAction.c (0x2B9890-0x2BBF00) that other C units use. */
#ifndef OBJACTION_H
#define OBJACTION_H

#include "common.h"
#include "types.h"

/* Type of action entry i (D_0039C71C[i].type, a byte). Declared and defined `int`: with a
 * `u8` return StgTexture.c 0x1FD5F0 / 0x1FD8E0 stop matching (6 bad each), and
 * ObjAction.c's definition (`lbu` only) matches either way. */
int func_002BB320(int i);

/* (sc_ctrl.c 0x18A490; batch 31) a1 is int: the callers pass it unmasked */
void func_002BB340(int i, int a1);
/* (sc_ctrl.c; batch 37) */
void func_002BA080(int mode, u8 a1);

/* (Field.c, batch 24) */
void func_002B9E70(u8 *pos);
void func_002B9FC0(void);
/* nearest crossing of the segment p1-p2 (cell pairs); ObjAction.c's OaVec = QVec (types.h) */
void func_002BA170(int a0, u8 *p1, u8 *p2, QVec *out, f32 *dir);

/* (batch 123, tu_001DDC50.c) */
void func_002BB9E0(void);
void func_002BBB60(void);
/* (batch 131, tu_00196E60.c) */
void func_002BB610(void);
void func_002BB640(void);
void func_002BB7B0(void);

/* (batch 111, moved from ObjAction.c; tu_00300360.c) the scratchpad bit per stage object,
   0x50 bytes */
#define OBJ_SEEN ((u8 *)0x700001E0)

#endif /* OBJACTION_H */
