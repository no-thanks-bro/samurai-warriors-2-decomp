/* ObjAction.h - functions of ObjAction.c (0x2B9890-0x2BBF00) that other C units use. */
#ifndef OBJACTION_H
#define OBJACTION_H

#include "common.h"

/* Type of action entry i (D_0039C71C[i].type, a byte). Declared and defined `int`: with a
 * `u8` return StgTexture.c 0x1FD5F0 / 0x1FD8E0 stop matching (6 bad each), and
 * ObjAction.c's definition (`lbu` only) matches either way. */
int func_002BB320(int i);

#endif /* OBJACTION_H */
