/* func_00238A50 (0x238A50, 0x430) - batch 328 Part B: MATCH (was 91.4%).
 * What it is: breadth-first fill of the 11 x 8 tables blk / out from the cell entry ent (queue q of neighbour / entry pairs).
 *
 * What made it match:
 *   - the first push copies the pair as a byte, `*(u8 *)&q[tail++] = *(u8 *)&s0;`: with a struct
 *     copy MWCC takes the start of the &q[head] pointer from this store (tail is 0 here), so it
 *     is set up before the loop's guard; the original sets it up after the guard;
 *   - `head = 0;` apart from `k = tail = 0;` (the guard is then `beqz tail`);
 *   - nd = d + 1 declared where it is used, in the inner loop (MWCC hoists it);
 *   - ne, then cb, set before the inner loop.
 * No edit outside the function. Global: its only caller func_00238780 is still asm in the unit. */
//@ func_00238A50 0x238a50
//== fix
void func_00238A50(StageHdr *h, u8 *ent, TuBlk (*blk)[8], u8 (*out)[8])
{
    u8 pos0[2];
    TuSel s0;
    u8 pos[2];
    TuSel s1;
    TuSel q[0x58];
    int tail;
    int head;
    u8 *e = ent;
    int k;
    FldCell *c;
    int m;
    u8 d;

    head = 0;
    k = tail = 0;
    func_00118BC0(blk, 0x80);
    func_00118950(out, 0x80, 0xFF);
    *(u16 *)pos0 = ((TuEnt *)e)->cell;
    c = fld_cell(h, pos0);
    m = (u8)((e - TU_ENTS(c)) / 16);
    s0.k = k;
    s0.m = m;
    *(u8 *)&q[tail++] = *(u8 *)&s0;
    blk[k][m].on = 1;
    out[k][m] = 0;
    for (; head != tail; head++) {
        TuEnt *ne;
        TuBlk *cb;
        u32 j;
        FldCell *n;
        TuFn *t;

        d = out[k][m];
        k = q[head].k;
        m = q[head].m;
        t = &D_0037C460[k];
        *(u16 *)pos = c->f0->f4;
        if (t->fn(h, pos, pos, t->arg) == 0) {
            n = NULL;
        } else {
            n = fld_cell(h, pos);
        }
        ne = &((TuEnt *)n->f4)[m];
        cb = &blk[k][m];
        for (j = 0; j < 4; j++) {
            TuFlag *f = &ne->fl[j];

            if (f->on) {
                int dir = D_0037C410[f->kind];

                if (dir < 0 || dir >= 8 || (D_003775E0[0] & n->f18[dir])) {
                    int nk = D_0037C150[k][f->kind];

                    if (nk >= 0 && nk < 11) {
                        u32 nm = f->b4;
                        u8 nd = d + 1;

                        if (nd < out[nk][nm]) {
                            TuBlk *b;
                            u8 jj;

                            out[nk][nm] = nd;
                            b = &blk[nk][nm];
                            b->on = 1;
                            if (head == 0) {
                                jj = j;
                            } else {
                                jj = cb->j;
                            }
                            b->j = jj;
                            s1.k = nk;
                            s1.m = nm;
                            q[tail++] = s1;
                        }
                    }
                }
            }
        }
    }
}
