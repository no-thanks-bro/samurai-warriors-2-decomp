#ifndef MINIMAP_H
#define MINIMAP_H
/* MiniMap.c (0x218550-0x21DBE0, batch 87): the battle mini-map's entry points other units call.
   MiniMap.c includes this header, so the definitions are checked against it. The map objects
   stay types.h's `u8 D_0058DBA0[]` (15 units use it; MiniMap.c reads them through its own
   MnMap cast view). */

void func_00218550(void *p);            /* the item-0x27 officers' marker (tu_00196E60.c) */
void func_00219AA0(int k, int on);      /* map k on / off (sc_ctrl, asm callers) */
void func_0021CB20(int st);             /* set up both maps for stage st (StateBattle.c) */
void func_0021CBC0(void);               /* free both maps' buffers (StateBattle.c) */
void func_0021DA50(f32 dt);             /* update both maps (StateBattle.c func_001D9300) */
void func_0021DB60(void);               /* send both maps' packets (StateBattle.c) */

#endif
