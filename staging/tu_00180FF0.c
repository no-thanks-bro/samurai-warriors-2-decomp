/* tu_00180FF0: written from scratch as a staging file (batch 260). The file map's row
   tu_00180FF0 (0x180FF0-0x181470, 4 functions), after the asm row tu_0017DAE0. Boundary:
   docs/notes/batch260.md, "Unit boundary: tu_00180FF0" (probably the tail of the unit file
   tu_0017DAE0, as the group pool's four functions 0x1DD9B0-0x1DDC50 follow tu_001DB650).

   The battle's unit pool D_004E5BE0.unit (0x184 slots of 0x88; types.h Unit88): its load
   (func_00180FF0: the slots from the save block, the indexes there made pointers again), its
   save (func_001811C0: the slots into the save block with every pointer made an index, -1
   for none; a unit that walks a route (flag 0x20000) is stepped once, func_0017FE10, and
   taken off its route when that is done), its end (empty) and its start (clear the slots,
   the next unit to update D_004FC484 = 0, the unit limit SPR 0x160 by the mode bit 1 of
   D_004E2F70). Called by tu_001BF8E0.c (func_001C3350 / 0x1C39D0 / 0x1C3D80 / 0x1C3DB0) in
   the order groups (tu_001DD9B0), units, entries (tu_00181970). No data. */

#include "common.h"
#include "types.h"          /* Big4E5BE0 D_004E5BE0, Sc4C794C D_004C794C, D_004E2F70,
                               func_00118E30 / func_00118BC0 */
#include "macros.h"         /* SPR */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */

/* ---- types ---- */

/* a 0x20-byte record of D_004C794C.f4 (tu_001BF8E0.c's T1BFW) */
typedef struct {
    u8 pad[0x20];
} T180W;

/* a unit slot as the save sees it (types.h Unit88; tu_001BF8E0.c's T1BFU): the pointers that
   the save block holds as indexes */
typedef struct T180U {
    struct T180U *f00;  /* 0x00 group leader */
    T180W *f04;         /* 0x04 */
    UBaseRec *f08;      /* 0x08 unit-base record */
    UBaseRec *f0C;      /* 0x0C its original record */
    u32 f10;            /* 0x10 group */
    u32 f14;            /* 0x14 index into D_004E5BE0.e */
    struct T180U *f18;  /* 0x18 the unit it fights */
    struct T180U *f1C;  /* 0x1C target unit */
    u8 pad20[0x80 - 0x20];
    u32 flags;          /* 0x80 bit 0: used, 0x20000: on a route */
    u32 f84;            /* 0x84 */
} T180U; /* 0x88 */

#define T180_UNITS      ((T180U *)D_004E5BE0.unit)

/* D_004C794C as this file reads it (types.h Sc4C794C) */
typedef struct {
    int *p;
    T180W *w;           /* 0x04 the 0x20-byte records */
} T180Sc;
#define T180_SC         ((T180Sc *)&D_004C794C)

/* ---- other units ---- */

extern u32 D_004FC484[];        /* .bss: the unit the next update starts with (tu_001F2180.c) */

void func_0017FE10(T180U *u);   /* tu_0017DAE0 (asm): one step along the route */

/* ---- this unit ---- */

/* load the unit slots from the save block at src; returns the end of the block. sc, a
   pointer local, keeps &D_004C794C in s0 with the member's 4 in the load (the cast view
   T180_SC->w hoists &D_004C794C + 4: 99.1%) */
//@ func_00180FF0 0x180FF0
u8 *func_00180FF0(u8 *src)
{
    u32 i;
    T180U *u;
    T180Sc *sc = T180_SC;

    for (i = 0, u = T180_UNITS; i < 0x184; i++, src += 0x88, u++) {
        func_00118E30(u, src, 0x88);
        if (u->flags & 1) {
            u->f00 = ((int)u->f00 != -1) ? &T180_UNITS[(int)u->f00] : NULL;
            u->f04 = ((int)u->f04 != -1) ? &sc->w[(int)u->f04] : NULL;
            u->f08 = ((int)u->f08 != -1) ? &D_004C7850[0][(int)u->f08] : NULL;
            u->f0C = ((int)u->f0C != -1) ? &D_004C7850[0][(int)u->f0C] : NULL;
            u->f18 = ((int)u->f18 != -1) ? &T180_UNITS[(int)u->f18] : NULL;
            u->f1C = ((int)u->f1C != -1) ? &T180_UNITS[(int)u->f1C] : NULL;
        }
    }
    return src;
}

/* save the unit slots into the save block at dst; returns the end of the block (sc as in
   func_00180FF0) */
//@ func_001811C0 0x1811C0
u8 *func_001811C0(u8 *dst)
{
    u32 i;
    T180U *u;
    T180U *d;
    T180Sc *sc = T180_SC;

    for (i = 0, u = T180_UNITS; i < 0x184; i++, dst += 0x88, u++) {
        d = (T180U *)dst;
        func_00118E30(d, u, 0x88);
        if (d->flags & 1) {
            *(int *)&d->f00 = (d->f00 != NULL) ? d->f00 - T180_UNITS : -1;
            *(int *)&d->f04 = (d->f04 != NULL) ? d->f04 - sc->w : -1;
            *(int *)&d->f08 = (d->f08 != NULL) ? d->f08 - D_004C7850[0] : -1;
            *(int *)&d->f0C = (d->f0C != NULL) ? d->f0C - D_004C7850[0] : -1;
            *(int *)&d->f18 = (d->f18 != NULL) ? d->f18 - T180_UNITS : -1;
            *(int *)&d->f1C = (d->f1C != NULL) ? d->f1C - T180_UNITS : -1;
            if (d->flags & 0x20000) {
                func_0017FE10(d);
                if (!(d->flags & 0x1B0)) {
                    d->f14 = 0x8F;
                    d->flags &= ~0x20000;
                }
            }
        }
    }
    return dst;
}

/* the pool's end */
//@ func_00181410 0x181410
void func_00181410(void)
{
}

/* the pool's start */
//@ func_00181420 0x181420
void func_00181420(void)
{
    func_00118BC0(&D_004E5BE0, 0xCE20);
    D_004FC484[0] = 0;
    SPR(int, 0x160) = (D_004E2F70[0] & 2) ? 0x48 : 0x76;
}
