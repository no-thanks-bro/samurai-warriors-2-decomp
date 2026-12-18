/* tu_0028CC60: written from scratch as a staging file (batch 270). The file map's row
   tu_0028CC60 (0x28CC60-0x28CD50, 2 functions), before src/PartsSugo6.c (the row tu_0028AFD0
   before it was not part of the item). Boundary: docs/notes/batch270.md, "Unit boundary:
   tu_0028CC60".

   Two image helpers on PartsSugo6.c's picture packs (its work block D_005C1290: img[] at
   0x5C1294, LINKDATA (1, 0xDA + i)): func_0028CC60 draws image j of pack i (cmnparts.c's
   func_001B1460, the form of PartsSugo6.c's func_0028CD50 next to it); func_0028CCA0 uploads
   image a of pack k and its CLUT image b and returns the merged GS texture word
   (PartsSugo6.c's versus screen). No data of its own (.bss extern). */

#include "common.h"
#include "types.h"          /* func_00104B00, func_00107000 */
#include "cmnparts.h"       /* CpBuf, CpEnt, func_001B1460 */

/* PartsSugo6.c's work block (its PsWork) seen from here: the packs */
typedef struct {
    CpBuf *pack;            /* 0x000 D_005C1290 */
    CpBuf *img[26];         /* 0x004 D_005C1294 */
} T28CWork;
extern T28CWork D_005C1290;

u64 func_00104CE0(void *tim, int cbp, int k);   /* tu_00104290: TEX0 of a TIM2 CLUT */

/* ---- this unit ---- */

//@ func_0028CC60 0x28CC60
void func_0028CC60(int i, int j, f32 *pos, int a, f32 sx, f32 sy, int b, int c)
{
    func_001B1460(D_005C1290.img[i], j, pos, a, c, b, sx, sy);
}

//@ func_0028CCA0 0x28CCA0
u64 func_0028CCA0(int k, int a, int b, int c)
{
    CpBuf *p = D_005C1290.img[k];
    CpEnt *e = p->e;        /* the entry table as its own pointer (kept in s0 over the first
                               call); CP_IMG(p, a) twice: 39.5% */
    u64 t;

    t = func_00104B00((u8 *)p + p->size * e[a].idx, 0x1320, c);
    return func_00107000(t, func_00104CE0((u8 *)p + p->size * e[b].idx, 0x3FFC, c));
}
