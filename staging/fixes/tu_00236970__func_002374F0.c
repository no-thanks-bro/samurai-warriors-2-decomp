/* func_002374F0 (0x2374F0, 0x5A0) - batch 328 Part B: MATCH (was 96.9%).
 * What it is: walks the stage cells from src->a towards src->b in two directions, then fills the node sets of p and links them.
 *
 * Two changes to the parked version:
 *   - the step loop is `while (ok)` with D_003775E0[0] read in the body (not a mask local before
 *     a `while (1)`): goal's widened copy is then made after the table pointer (s0 / s1);
 *   - dir is read once through its address, `start = *(u32 *)&dir;`, after goal = src->b: MWCC
 *     does not put the parameter back in for this copy, so the value is numbered after goal and
 *     gets s0. A plain copy (also const, u32, enum, or after a dead reuse of dir) is
 *     substituted away and changes nothing.
 * No edit outside the function. Stays global (its prototype is in the unit's head). */
//@ func_002374F0 0x2374F0
//== fix
int func_002374F0(TuPath *p, FldQ *src, u16 *to, int dir) {
    volatile int k[2];
    int d[2];
    int flags[2];
    FldQ q;
    u16 cells[2];
    u16 c[2];
    StageHdr *h;
    u16 goal;
    int done;
    u32 n;
    int ok;
    TuE i;
    int start;

    done = 0;
    n = 0;
    h = p->h;
    goal = src->b;
    start = *(u32 *)&dir;
    cells[0] = src->a;
    cells[1] = *to;
    q.f0 = src->f0;
    q.a = *to;
    flags[0] = 0;
    d[1] = 0;
    flags[1] = 0;
    d[0] = start;
    q.b = goal;
    ok = func_0018F590(h, &q, &c[0], (int *)&k[0]);
    while (ok) {
        FldCell *cur;
        int e;

        if (n > 0xFF) {
            return 0;
        }
        e = D_0037C410[start];
        cur = fld_cell(h, (u8 *)&q.a);
        if (e >= 0 && e < 8 && !(D_003775E0[0] & (e + (u8 *)cur)[0x18])) {
            ok = 0;
            break;
        }
        done = 1;
        for (i = 0; i < 2; i++) {
            if (flags[i] == 0) {
                int *dp = &d[i];
                int nd = D_0037C150[*dp][k[0]];

                if (nd >= 0 && nd < 0xB) {
                    done = 0;
                    if (c[0] != goal) {
                        *dp = nd;
                    }
                } else {
                    func_00236B30(&p->s[i + 4], cur, k[0]);
                    flags[i] = 1;
                }
            }
        }
        if (done || c[0] == goal) {
            break;
        }
        q.a = c[0];
        n++;
        ok = func_0018F590(h, &q, &c[0], (int *)&k[0]);
    }
    if (ok) {
        if (!done) {
            FldCell *a = fld_cell(h, (u8 *)&q.a);
            FldCell *b = fld_cell(h, (u8 *)&q.b);

            func_00236B20(&p->s[2], a);
            func_00236B20(&p->s[3], b);
        }
    } else {
        FldCell *cur;

        if (k[0] == 0) {
            return 0;
        }
        cur = fld_cell(h, (u8 *)&q.a);
        for (i = 0; i < 2; i++) {
            if (flags[i] == 0) {
                func_00236B30(&p->s[i + 4], cur, k[0]);
                flags[i] = 1;
            }
        }
    }
    {
        int j = 0;

        p->links = NULL;
        for (i = 0; i < 2; i++) {
            TuLink *l;

            func_00236B20(&p->s[i], fld_cell(h, (u8 *)&cells[i]));
            if (flags[i]) {
                l = &p->l[j++];
                l->next = p->links;
                p->links = l;
                func_00236D10(l, &p->s[i], &p->s[i + 4], d[i]);
            } else {
                l = &p->l[j++];
                l->next = p->links;
                p->links = l;
                func_00236D10(l, &p->s[i], &p->s[3], D_0037C150[d[i]][k[0]]);
                l = &p->l[j++];
                l->next = p->links;
                p->links = l;
                func_00236D10(l, &p->s[i], &p->s[2], d[i]);
            }
        }
    }
    p->fC = 0;
    return 1;
}
