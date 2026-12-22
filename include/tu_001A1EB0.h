/* tu_001A1EB0.h - the game-state helpers of tu_001A1EB0.c that other C units call, with the
 * definitions' types (batch 241; tu_001A1EB0.c, ScenePreBattle.c, tu_0019D020.c and tu_0027C110.c include it).
 * ScenePreBattle.c had `void` copies of the first four (it ignores the results - same code),
 * tu_0019D020.c the same `int (int ch)` copies of all eight.
 */
#ifndef TU_001A1EB0_H
#define TU_001A1EB0_H

#include "common.h"

/* a character's stat k (0 .. 7) with its items' bonuses */
int func_001A5660(int ch);
int func_001A5740(int ch);
int func_001A5820(int ch);
int func_001A5900(int ch);
int func_001A59E0(int ch);
int func_001A5AC0(int ch);
int func_001A5BA0(int ch);
int func_001A5C80(int ch);

/* unlock character c (0 = it was unlocked already; tu_0027C110.c's func_00286110) */
int func_001A60E0(int c);

/* the game state from a save buffer, the options kept (tu_0015FFD0.c) */
void func_001A52A0(u8 *src);

#endif
