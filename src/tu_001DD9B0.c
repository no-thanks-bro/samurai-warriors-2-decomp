/* tu_001DD9B0: written from scratch as a staging file (batch 268). The file map's row
   tu_001DD9B0 (0x1DD9B0-0x1DDC50, 4 functions), between src/tu_001DB650.c and
   src/tu_001DDC50.c. Boundary: docs/notes/batch268.md, "Unit boundary: tu_001DD9B0"
   (probably the tail of tu_001DB650.c, the group code).

   The battle's group pool D_004E5BE0.grp (0x70 groups of 0x6C at 0xCE20 = D_004F2A00; types.h
   Rec6C): its load (func_001DD9B0: the groups from the save block, the member and enemy indexes
   made pointers again), its save (func_001DDAD0: every pointer made an index, -1 for none), its
   end (empty) and its start (clear the groups). The same quartet as the unit pool's
   (staging/tu_00180FF0.c); tu_001BF8E0.c calls them in the order groups, units, entries.
   No data. */

#include "common.h"
#include "types.h"          /* Big4E5BE0 D_004E5BE0, Rec6C, Unit88, func_00118E30 / func_00118BC0 */

/* ---- this unit ---- */

/* load the groups from the save block at src; returns the end of the block */
//@ func_001DD9B0 0x1DD9B0
u8 *func_001DD9B0(u8 *src)
{
    u32 i;
    u32 j;
    Rec6C *g;

    for (i = 0; i < 0x70; src += 0x6C, i++) {
        g = &D_004E5BE0.grp[i];
        func_00118E30(g, src, 0x6C);
        if (g->flags & 1) {
            for (j = 0; j < 13; j++) {
                g->u[j] = ((int)g->u[j] != -1) ? &D_004E5BE0.unit[(int)g->u[j]] : NULL;
            }
            for (j = 0; j < 5; j++) {
                g->f34[j] = ((int)g->f34[j] != -1) ? &D_004E5BE0.unit[(int)g->f34[j]] : NULL;
            }
        }
    }
    return src;
}

/* save the groups into the save block at dst; returns the end of the block */
//@ func_001DDAD0 0x1DDAD0
u8 *func_001DDAD0(u8 *dst)
{
    u32 i;
    u32 j;
    Rec6C *d;

    for (i = 0; i < 0x70; dst += 0x6C, i++) {
        d = (Rec6C *)dst;
        func_00118E30(d, &D_004E5BE0.grp[i], 0x6C);
        if (d->flags & 1) {
            for (j = 0; j < 13; j++) {
                *(int *)&d->u[j] = (d->u[j] != NULL) ? d->u[j] - D_004E5BE0.unit : -1;
            }
            for (j = 0; j < 5; j++) {
                *(int *)&d->f34[j] = (d->f34[j] != NULL) ? d->f34[j] - D_004E5BE0.unit : -1;
            }
        }
    }
    return dst;
}

/* the pool's end */
//@ func_001DDC10 0x1DDC10
void func_001DDC10(void)
{
}

/* the pool's start */
//@ func_001DDC20 0x1DDC20
void func_001DDC20(void)
{
    func_00118BC0(D_004E5BE0.grp, sizeof(D_004E5BE0.grp));
}
