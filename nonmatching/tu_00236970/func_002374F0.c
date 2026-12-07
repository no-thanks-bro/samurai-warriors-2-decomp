/* func_002374F0 (tu_00236970, 0x5A0) - PARKED: 12 bad, 96.9% (batch 115, version `best`).
 * Batch 103: 31 bad, orig 358 / comp 356, 91.6% (12 runs; version `b103`).
 * Batch 115 (2 runs): `volatile int k[2]` (passed as `(int *)&k[0]`) gives the original's k
 * reloads (the first loop's else arm, the label pad nop): 15 bad, 358 insns; `n > 0xFF` for the
 * original's `sltiu at` (`>= 0x100` gives `sltiu v1`): 13 bad; `(e + (u8 *)cur)[0x18]` for its
 * `addu v1, a2, t8`: 12 bad. The order of `done = 0; n = 0;` / `h = p->h;` / `goal = src->b;`
 * changes nothing. The 12 left are point (1) below only. The four values of it, coloured: the
 * original dir s0 / goal s1 / (goal & 0xFFFF) s0 / &D_0037C410[dir] s1, ours s1 / s0 / s1 / s0.
 * dir and goal interfere (both live across the call), so do the andi and the table pointer;
 * the pairs do not, so the original colours dir before goal AND the andi before the table
 * pointer (batch 96: each numbered later) - both pairs are the other way round in ours.
 * A --variants file for the real unit (its head - TuPath, TuE, the three tables and
 * the func_0018F590 prototype - is in src/tu_00236970.c since batch 103):
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants nonmatching/tu_00236970/func_002374F0.c --short
 * What it is: walks the stage cells from src->a towards src->b with func_0018F590 (at most
 * 0x100 steps) for two directions d[0] = dir / d[1] = 0 (next direction from D_0037C150), then
 * fills the six node sets of p and links them (func_00236B20 / B30 / D10, all static C above).
 * Exact: the three 2-pass loops' constant-init guards (TuE counter), the stack frame
 * (0xB0; k as `int k[2]` declared first gives the original's 8-byte slot at 0xA0, c as
 * `u16 c[2]` its 4-byte slot at 0xA8), `int *dp = &d[i]` in the first loop (it also makes d
 * escape, so the third loop reloads d[i] after the call as the original does: 48 -> 31 bad),
 * the static callees keeping a0 / a1 / t1 / v0 / v1 across the calls, the fld_cell inline.
 * Left: (1) s0 / s1 swapped: the original copies dir to s0 and loads src->b into s1, after the
 * call goal & 0xFFFF in s0 and &D_0037C410[dir] in s1; ours the other way round. No change
 * from: 120 orders of the scalar declarations, a local copy of dir, `int goal` with a
 * `(u16)goal` compare, swapped compare operands, a named `int *tab` (before / after the mask
 * load), goal assigned after d[0] = dir, while (ok) / do-while outer loops. (2) The first
 * loop's else arm: the original reloads k (`lw a2, 0xA0(sp)`; ours reuses the table index's
 * k in a2) - one instruction, the label pad nop follows from it. An inline table read
 * (tu_next) and `D_0037C410[dir]` read after the cell did not change it.
 * Tried without gain: a struct for all stack locals (70%), `int d[4]` / `int w[6]` with k
 * inside (75%). */
//@ func_002374F0 0x2374F0
//== best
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
    done = 0;
    n = 0;
    h = p->h;
    goal = src->b;
    cells[0] = src->a;
    cells[1] = *to;
    q.f0 = src->f0;
    q.a = *to;
    flags[0] = 0;
    d[1] = 0;
    flags[1] = 0;
    d[0] = dir;
    q.b = goal;
    ok = func_0018F590(h, &q, &c[0], (int *)&k[0]);
    if (ok) {
        u8 mask = D_003775E0[0];
        while (1) {
            FldCell *cur;
            int e;
            if (n > 0xFF) {
                return 0;
            }
            e = D_0037C410[dir];
            cur = fld_cell(h, (u8 *)&q.a);
            if (e >= 0 && e < 8 && !(mask & (e + (u8 *)cur)[0x18])) {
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
            if (!ok) {
                break;
            }
        }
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
//== b103
int func_002374F0(TuPath *p, FldQ *src, u16 *to, int dir) {
    int k[2];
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
    done = 0;
    n = 0;
    h = p->h;
    goal = src->b;
    cells[0] = src->a;
    cells[1] = *to;
    q.f0 = src->f0;
    q.a = *to;
    flags[0] = 0;
    d[1] = 0;
    flags[1] = 0;
    d[0] = dir;
    q.b = goal;
    ok = func_0018F590(h, &q, &c[0], &k[0]);
    if (ok) {
        u8 mask = D_003775E0[0];
        while (1) {
            FldCell *cur;
            int e;
            if (n >= 0x100) {
                return 0;
            }
            e = D_0037C410[dir];
            cur = fld_cell(h, (u8 *)&q.a);
            if (e >= 0 && e < 8 && !(mask & cur->f18[e])) {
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
            ok = func_0018F590(h, &q, &c[0], &k[0]);
            if (!ok) {
                break;
            }
        }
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
