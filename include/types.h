/* types.h - declarations shared by several C units whose owner is unknown or still asm.
 * When the owner becomes C, move its entries to the owner's header. Keep one copy of each
 * declaration (docs/decomp_guide.md, "Conventions"). */
#ifndef TYPES_H
#define TYPES_H

#include "common.h"

/* ---- types ---- */

/* Packed resource file loaded from LINKDATA: a count, then (offset, size) pairs; offsets
 * are relative to the start of the block that holds the table. Sub-tables are bare
 * PackEntry arrays without a count. (sc_sysmsg.c, RelayCamera.c) */
typedef struct {
    u32 ofs;
    u32 size;
} PackEntry;

typedef struct {
    u32 count;
    PackEntry e[1];
} PackHeader;

/* Game mode block at 0x39C894 (owner unknown). StateInitialize.c, StateDemo.c, ev_config.c. */
typedef struct {
    int prev; /* 0x39C894 */
    int cur;  /* 0x39C898 */
    int next; /* 0x39C89C */
    int req;  /* 0x39C8A0 */
} Mode39C894;
extern Mode39C894 D_0039C894;

/* ---- variables (small objects the original addresses with lui/%lo: incomplete arrays,
 *      use [0]; see docs/decomp_guide.md "Idioms") ---- */

extern u8 D_004E5BCE[];     /* 0xFF = not ready (StateInitialize.c, StateDemo.c) */
extern u32 D_004E2F70[];    /* flag word in the game state block 0x4DEAB0.. */

/* ---- functions of units that are still asm ---- */

u64 func_001077F0(void *tex, int vram, int cbp);    /* tu_00106E30: texture upload, returns a handle */
void func_00118BC0(void *p, u32 size);              /* tu_00118670: clear memory */
int func_0017BD10(int);                             /* tu_0017B170_gs_dma */

#endif /* TYPES_H */
