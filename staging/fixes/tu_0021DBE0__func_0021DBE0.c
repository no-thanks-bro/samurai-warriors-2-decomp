/* Places the pairs of a stage: each pair's restore byte, its neighbour cell and a sub-cell on the shared edge that is free in both cells.
   func_0021DBE0 (0x21DBE0, 0x3EC, tu_0021DBE0) -- MATCH, study 326 Part I (was 97.6%).
   What made it match: the bit test of a sub-cell through an inline with u32 column / row
   parameters. The CSE'd column then is an unsigned value and `e[2] = *pu + pos[0] * 5`
   sign-extends it again (the missing `dsll32; dsra32`).
   No edit outside the function: the inline goes in with it. Stays global. No data range. */
static inline int sub_free(FldCell *c, u32 x, u32 z)
{
    return (c->f0->f18[z] & (1 << x)) == 0;
}
//@ func_0021DBE0 0x21DBE0
//== fix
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
