#ifndef MINIMAP_H
#define MINIMAP_H
/* MiniMap.h - entry points of the battle mini-map (MiniMap.c, 0x218550-0x21DBE0). The map objects
   are types.h's `u8 D_0058DBA0[]`; MiniMap.c reads them through its own MnMap view. */

void func_00218550(void *p);            /* the item-0x27 officers' marker (tu_00196E60.c) */
void func_00219AA0(int k, int on);      /* map k on / off */
void func_0021CB20(int st);             /* set up both maps for stage st (StateBattle.c) */
void func_0021CBC0(void);               /* free both maps' buffers (StateBattle.c) */
void func_0021DA50(f32 dt);             /* update both maps (StateBattle.c func_001D9300) */
void func_0021DB60(void);               /* send both maps' packets (StateBattle.c) */

#endif
