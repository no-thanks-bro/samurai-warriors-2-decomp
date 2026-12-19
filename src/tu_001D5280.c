/* tu_001D5280: written from scratch as a staging file (batch 268). The file map's row
   tu_001D5280 (0x1D5280-0x1D5740, 2 functions), between the staged tu_001D34B0
   (staging/tu_001D34B0.c) and src/tu_001D5740.c. Boundary: docs/notes/batch268.md,
   "Unit boundary: tu_001D5280".

   func_001D5280 draws a random voice / reaction index (0x10 rarest .. 0x17 most of the time)
   from the scratchpad LCG; func_001D5310 is its only caller. No data. */

#include "common.h"
#include "types.h"
#include "macros.h"         /* SPR */

/* ---- this unit ---- */

/* the game's LCG on the scratchpad word 0x15C (as Field.c fld_rand, PartsSugo6.c ps_rand) */
static inline u32 t1d5_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* 3 / 1000: 0x10, 10: 0xF, 50: 0xE, 270: 0xD, else 0x17 */
//@ func_001D5280 0x1D5280
int func_001D5280(void)
{
    u32 r = t1d5_rand() % 1000;

    if (r < 3) {
        return 0x10;
    }
    if (r < 0xD) {
        return 0xF;
    }
    if (r < 0x3F) {
        return 0xE;
    }
    if (r < 0x14D) {
        return 0xD;
    }
    return 0x17;
}

INCLUDE_ASM("asm/nonmatchings/tu_001D5280", func_001D5310);
