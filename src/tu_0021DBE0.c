/* tu_0021DBE0 -- 0x21DBE0-0x21E350 (7 functions). Staging file of batch 94, promoted in batch 95.
   ONE unit, not the file map's two (tu_0021DBE0 0x21DBE0-0x21DFD0 + tu_0021DFD0
   0x21DFD0-0x21E350): the file map's split there had no evidence ("next to functions with
   no bonding evidence"), and the two halves are one module on the same data - the stage's
   cell pairs (StageHdr f10, f55 of them, 4 bytes apart: [0] = index of an f50 record,
   [1] = the record's f17 or 0xFF, [2] / [3] = a sub-cell position), with the same cell
   helpers (docs/notes/batch94.md "Unit boundary").
   func_0021DBE0 (called by Field.c's set-up) fills [1..3]; the other six look pairs up:
   by cell (func_0021E060), the nearest one to a cell by func_0018F9E0's distance, also among
   the pairs whose [1] is k (func_0021E130 / func_0021E230, wrapped by func_0021DFD0 /
   func_0021E010 with the unit's .sbss query blocks D_0039C618 / D_0039C620).
   Uses the stage header D_0039C4E8 (types.h), the direction tables D_003772E0 / D_00377300
   (Field.h) and the scratchpad random seed.
   The types and the two cell inlines are Field.c's, in Field.h since the promotion (batch 95).
   Notes: docs/notes/batch94.md, batch95.md. */

#include "common.h"
#include "types.h"
#include "macros.h"         /* SPR */
#include "Field.h"          /* D_003772E0, D_00377300, FldQ / FldInfo / FldCell, fld_cell / fld_rec,
                               func_0018F9E0 */
#include "tu_0021DBE0.h"    /* func_0021E060 */

/* ---- types ---- */

/* FldQ, FldInfo, FldCell and the inlines fld_cell / fld_rec: Field.h (batch 95) */

/* a direction counter that keeps its constant-init loop guard (guide §6 "Loop pragmas as
   plain C"; Field.c's FldJ) */
typedef enum { PAIR_K0 } PairK;

/* ---- data ---- */
extern FldQ D_0039C618;             /* .sbss query of func_0021DFD0 */
extern FldQ D_0039C620;             /* .sbss query of func_0021E010 */

/* ---- this unit ---- */
int func_0021E130(StageHdr *h, FldQ *q);
int func_0021E230(StageHdr *h, FldQ *q, u8 k);

/* the game's LCG on the scratchpad seed (0x7000015C), upper 16 bits (= sc_ctrl.c's) */
static inline u32 pair_rand(void)
{
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

static inline int sub_free(FldCell *c, u32 x, u32 z)
{
    return (c->f0->f18[z] & (1 << x)) == 0;
}

/* Places the pairs of a stage: each pair's restore byte, its neighbour cell and a sub-cell on
   the shared edge that is free in both cells */
//@ func_0021DBE0 0x21dbe0
void func_0021DBE0(StageHdr *h)
{
    u8 pos[2];
    s16 v;
    s16 u;
    u8 i;
    s16 n;
    u8 *e;
    FldCell *rec;
    FldCell *cell;
    PairK k;
    int d;
    int dx;
    int dz;
    s16 *pu;
    s16 *pv;
    s16 a;
    s16 b;
    u32 r;
    int c1;
    int c2;

    for (i = 0; i < h->f55; i++) {
        e = h->f10[i];
        rec = fld_rec(h, e[0]);
        if (*(volatile int *)D_004E2F7C == 1) {
            e[1] = rec->f17;
        } else {
            e[1] = 0xFF;
        }
        d = 8;
        for (k = 0; k < 4; k++) {
            d = k * 2;
            if (rec->f18[d] & 0x11) {
                break;
            }
        }
        if (k == 0 || k == 2) {
            pu = &u;
            pv = &v;
        } else {
            pu = &v;
            pv = &u;
        }
        if ((u32)k < 2) {
            a = 4;
            b = 0;
        } else {
            a = 0;
            b = 4;
        }
        n = 0;
        dx = D_003772E0[d];
        dz = D_00377300[d];
        *(u16 *)pos = rec->f0->f4;
        pos[0] = pos[0] + dx;
        pos[1] = pos[1] + dz;
        cell = fld_cell(h, pos);
        for (; ; n++) {
            if (n > 2) {
                r = pair_rand() % 25;
                *pu = 0;
                *pv = 0;
                for (;;) {
                    if (sub_free(cell, *pu, *pv)) {
                        if (r == 0) {
                            goto found;
                        }
                        r--;
                    }
                    if (++*pu == 5) {
                        *pu = 0;
                        if (++*pv == 5) {
                            *pv = 0;
                        }
                    }
                }
            }
            if (n != 0) {
                v = n + 2;
                if (v < 5) {
                    u = a;
                    c1 = sub_free(rec, *pu, *pv);
                    u = b;
                    c2 = sub_free(cell, *pu, *pv);
                    if (c1 && c2) {
                        goto found;
                    }
                }
            }
            v = 2 - n;
            u = a;
            c1 = sub_free(rec, *pu, *pv);
            u = b;
            c2 = sub_free(cell, *pu, *pv);
            if (c1 && c2) {
                goto found;
            }
        }
found:
        e[2] = *pu + pos[0] * 5;
        e[3] = *pv + pos[1] * 5;
    }
}

/* the pair nearest to cell c (func_0018F9E0's distance): its cell, or NULL */
//@ func_0021DFD0 0x21DFD0
u16 *func_0021DFD0(u8 *c)
{
    D_0039C618.a = *(u16 *)c;
    D_0039C618.f0 = 0;
    if (func_0021E130(D_0039C4E8, &D_0039C618)) {
        return &D_0039C618.b;
    }
    return NULL;
}

/* the same among the pairs whose [1] is k */
//@ func_0021E010 0x21E010
u16 *func_0021E010(u8 *c, u8 k)
{
    D_0039C620.a = *(u16 *)c;
    D_0039C620.f0 = 0;
    if (func_0021E230(D_0039C4E8, &D_0039C620, k)) {
        return &D_0039C620.b;
    }
    return NULL;
}

/* the pair of the record at cell c, or NULL */
//@ func_0021E060 0x21E060
u8 *func_0021E060(u8 *c)
{
    StageHdr *h = D_0039C4E8;
    FldCell *cell = fld_cell(h, c);
    if (cell == NULL) {
        return NULL;
    }
    if (cell->f0->f8 == 0xFF) {
        return NULL;
    }
    return h->f10[cell->f0->f8];
}

/* the cell of pair e */
//@ func_0021E100 0x21E100
void func_0021E100(u8 *e, u16 *out)
{
    *out = fld_rec(D_0039C4E8, e[0])->f0->f4;
}

/* q->b = the cell of the pair nearest to q->a; 0 = no pair */
//@ func_0021E130 0x21E130
int func_0021E130(StageHdr *h, FldQ *q)
{
    u8 *best = NULL;
    u16 min = 0xFFF;
    u32 i;
    u16 r;
    u8 *e;

    for (i = 0; i < h->f55; i++) {
        e = h->f10[i];
        q->b = fld_rec(h, e[0])->f0->f4;
        r = func_0018F9E0(h, q);
        if (r < min) {
            best = e;
            min = r;
        }
    }
    if (best != NULL) {
        q->b = fld_rec(h, best[0])->f0->f4;
        return 1;
    }
    return 0;
}

/* the same among the pairs whose [1] is k */
//@ func_0021E230 0x21E230
int func_0021E230(StageHdr *h, FldQ *q, u8 k)
{
    u8 *best = NULL;
    u16 min = 0xFFF;
    u32 i;
    u16 r;
    u8 *e;

    for (i = 0; i < h->f55; i++) {
        e = h->f10[i];
        if (k == e[1]) {
            q->b = fld_rec(h, e[0])->f0->f4;
            r = func_0018F9E0(h, q);
            if (r < min) {
                best = e;
                min = r;
            }
        }
    }
    if (best != NULL) {
        q->b = fld_rec(h, best[0])->f0->f4;
        return 1;
    }
    return 0;
}
