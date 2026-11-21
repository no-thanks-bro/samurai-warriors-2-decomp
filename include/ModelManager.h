/* ModelManager.h - ModelManager.c variables other C units use (HorseModel.c). */
#ifndef MODELMANAGER_H
#define MODELMANAGER_H

#include "common.h"

/* .sbss texture handles set by ModelManager 0x1C4330 (still asm); u64, gp-relative */
extern u64 D_0039C500;
extern u64 D_0039C508;      /* texture handle used for model resource 0x3C */

#endif /* MODELMANAGER_H */
