/* tu_00204B00.h - the stage objects' draw code (src/tu_00204B00.c, batch 168 / 167): the
   functions other units call. C callers: StgTexture.c, Stage.c, tu_00196E60.c,
   tu_00212E40.c, tu_00300360.c, tu_00332E20.c, ScenePreBattle.c, StatePreBattle.c,
   tu_0023C8C0.c; asm callers: MotionManager (func_00205150), tu_002081B0 / tu_00208760
   (func_002065B0), tu_002106E0 (func_00207F70). */
#ifndef TU_00204B00_H
#define TU_00204B00_H

#include "common.h"
#include "types.h"          /* Obj70 */

int func_00204F90(Obj70 *o, f32 f);         /* put o into this side's draw list (200 places); 1 = added (callers ignore it) */
void func_00205000(void);                   /* draw this side's list D_00583570 in passes 1..9 */
int func_002050E0(Obj70 *o, f32 f);         /* put o into the second list (32 places, 128 * f); 1 = added */
void func_00205150(void);                   /* the second list drawn as sprites (VU0; asm) */
void func_00205930(void);                   /* reset the draw list counters */
void func_00205BD0(int k, void *m);         /* draw model k (func_00210630) with matrix m (ScenePreBattle.c: PbMat) */
void func_00205D80(void);                   /* (ScenePreBattle.c, StatePreBattle.c, tu_0023C8C0.c; was in types.h, batch 87) */
void func_00205DC0(void);
void func_002065B0(Obj70 *o, u16 id, void *m, f32 f); /* object o's model id with matrix m */
void func_002066F0(int flag);
void func_002068C0(void);
void func_002069F0(void);
void func_00206AA0(int a, int b);
void func_00206C70(void);
void func_002075F0(int b);
void func_00207EB0(int b);                  /* the grid walk around the camera */
void func_00208170(void);                   /* empty */
void func_00208180(void);                   /* clear the draw list D_00583570 */

#endif /* TU_00204B00_H */
