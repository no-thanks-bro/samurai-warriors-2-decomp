/* func_00238780 (0x238780, 0x2D0) - batch 328 Part C: MATCH (was 70.1%).
 * What it is: the cost tables of the entries of stage record idx (func_00238A50), their minima per neighbour test k, and the costs above the minimum into the blocks of h->fF4.
 *
 * What made it match:
 *   - the tables with the types of func_00238A50: buf[8][16][8] (entry, test, neighbour entry) and
 *     h->fF4 as TuBlk [][16][8]; the last pass is a plain bit-field store, b[j].w = s[j] - mn[j];
 *   - row pointers s and b in the last pass, s declared first;
 *   - the count of the last inner loop read as word 0 of the cell (as TU_ENTS reads word 1): with
 *     c->f0->f1D MWCC keeps the value of the first pass, the original loads it again.
 * Outside the function: the prototype of func_00238A50 below (defined after its caller; not
 * needed twice). Its types are those of tu_00236970__func_00238A50.c. */
void func_00238A50(StageHdr *h, u8 *ent, TuBlk (*blk)[8], u8 (*out)[8]);
//@ func_00238780 0x238780
//== fix
void func_00238780(StageHdr *h, int idx)
{
    FldCell *r = &((FldCell *)h->f50)[idx];
    u8 buf[8][16][8];
    u8 pos[4];
    u32 i;
    TuE k;

    for (i = 0; i < r->f0->f1D; i++) {
        u8 *e = TU_ENTS(r) + i * 16;

        func_00238A50(h, e, ((TuBlk (*)[16][8])h->fF4)[(e - h->f5C) / 16], buf[i]);
    }
    for (k = 0; k < 11; k++) {
        FldCell *c;
        TuFn *t = &D_0037C460[k];

        *(u16 *)pos = r->f0->f4;
        if (t->fn(h, pos, pos, t->arg) == 0) {
            c = NULL;
        } else {
            c = fld_cell(h, pos);
        }
        if (c != NULL) {
            u8 *mn = r->f20[k];
            u32 j;
            u32 m;

            for (j = 0; j < c->f0->f1D; j++) {
                u8 v = 0xFF;

                for (m = 0; m < r->f0->f1D; m++) {
                    if (buf[m][k][j] < v) {
                        v = buf[m][k][j];
                    }
                }
                mn[j] = v;
            }
            for (m = 0; m < r->f0->f1D; m++) {
                u8 *s = buf[m][k];
                TuBlk *b = ((TuBlk (*)[16][8])h->fF4)[r->f0->f1E + m][k];

                for (j = 0; j < ((FldInfo **)c)[0]->f1D; j++) {
                    b[j].w = s[j] - mn[j];
                }
            }
        }
    }
}
