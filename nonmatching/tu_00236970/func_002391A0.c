/* func_002391A0 (tu_00236970, 0x2C0) - PARKED, batch 109: 5 bad, 97.1% (8 runs, ~40 forms).
 * A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants nonmatching/tu_00236970/func_002391A0.c --short
 * Route step: from the current entry r->cur toward r->pos - a free line (func_0018D8E0) or the
 * same region ends the route; without a goal, plan one (func_00237A90 / func_00237EE0); with a
 * goal, check both sides lead to the same region (func_0018F590 / func_0018F8A0); then advance
 * to the next entry (func_002394F0) and drop the goal when the cell changes or it is reached.
 * Not a stamp of 0x238E80 (written from scratch). Stack layout and control flow match.
 * Left: a v0 / v1 swap in the advance step (diff class: register colour) - the original
 * loads the old r->cur and its cell into v0 and st.e / st.cell into v1; ours the other way.
 * Tried: cc as u16 / int / function-scope (declared first) / reused c, the old entry as a
 * TuEnt * local (block or function scope), st.e through a local (before / after the cc load,
 * declared before cc), st through a pointer (17 bad), st.cell through a local (6 bad), operand
 * orders of both compares, a comma expression for the store (25 bad), the `||` as goto (16 bad),
 * a volatile cell load, HEAD with r->cur in a local.
 * Batch 115 (2 runs, 78 versions): the old entry as a later web of `e` (its first web the
 * `xy = e->pos` read above) with cc or c (the call result's later web) for its cell, the cell
 * read after the store (`e->cell`): all 5 bad, no change - batch 96's numbering does not reach
 * these v0 / v1 temps. st.e / st.cell / the old cell each in a named local (u16 or int), all 6
 * declaration orders x 6 read orders: 16-20 bad (the loads move).
 * Batch 290 Part D: unchanged with the static same-unit callee(s) made global - not linkage.
 * Batch 328 Part A (about 900 versions with the sweeps, no gain): the original compares old cell (v0) with st.cell (v1),
 * so the source says `cc != st.cell` (6 bad here: then all six rows are one clean v0 / v1 swap).
 * tools/regwhatif.py on that form: match when the old cell's value is numbered after st.cell's, or
 * st.cell's before the old r->cur. The PCode at codegen entry shows why no local helps: each lhu goes
 * to a temp, zext, then a dmove to the named local, and the dmoves are propagated away, so the temps
 * keep the order in which the statements emit them (cur, cell, st.e, store, st.cell).
 * Tried on top of the above: const / __restrict__ locals and parameters, block boundaries (if (0), a label,
 * do while (0)) between the statements, about 60 inlines for the step (returning a flag or void, by pointer; by value not tried),
 * comma forms, s16 / u32 / s64 locals, a const member, the pragma sweep on both operand orders,
 * order_sweep. `TuRoute *__restrict__ r` does let MWCC move loads over the store, but loses two nops and the
 * tail's reload (77%). Batch 328 Part B (about 750 versions, no gain): copies through the address (`*(u32 *)&x`, a one-word
 * or one-halfword struct) for the old entry, its cell, st.e and st.cell, both operand orders, inlines that take st by value.
 * A one-word struct copy of st.e goes through $f0 and leaves the same v0 / v1 swap of the two cells.
 * Next idea: a form that emits the load of the old cell after that of st.cell. */
//@ func_002391A0 0x2391A0
//== best
int func_002391A0(StageHdr *h, TuRoute *r, XY8 *out)
{
    u16 res[2];
    int kk;
    u16 res2[2];
    FldQ q;
    FldQ q2;
    XY8 xy;
    TuStep st;
    TuPath path;
    TuRay ray;
    u16 c;
    TuEnt *e;
    u8 *se;

    if (r->cur == NULL) {
        if (r->next == NULL) {
            *out = r->pos;
            return 1;
        }
        goto step;
    }
    q.f0 = r->fA;
    q.a = ((TuEnt *)r->cur)->cell;
    q.b = r->cell;
    if (func_0018F590(h, &q, res, &kk)) {
        if (q.a == r->cell || res[0] == r->cell) {
            xy = ((TuEnt *)r->cur)->pos;
            if (((r->f18 & 1) && r->goal == NULL) ||
                (ray.a = &xy, ray.b = &r->pos, ray.mode = 1, ray.r = 500.0f, func_0018D8E0(h, &ray))) {
                r->cur = NULL;
                r->next = NULL;
                *out = r->pos;
                return 1;
            }
        }
    } else if (kk == 0) {
        return 0;
    }
    q2.f0 = r->fA;
    q2.b = r->cell;
    q2.a = res[0];
    c = func_0018F8A0(h, &q2);
    if (r->goal == NULL) {
        path.h = h;
        path.f4 = 0;
        path.to = r->pos;
        if (func_00237A90(&path, r) && func_00237EE0(&path, r)) {
            r->cur = r->next;
            goto step;
        }
        return 0;
    }
    q.b = ((TuEnt *)r->goal)->cell;
    if (q.a != q.b) {
        if (!func_0018F590(h, &q, res2, &kk) && kk == 0) {
            return 0;
        }
        q2.a = res2[0];
        if (c != (u16)func_0018F8A0(h, &q2)) {
            return 0;
        }
    }
step:
    if (r->cur == NULL) {
        r->cur = r->next;
    } else {
        u16 cc;
        if (r->goal == NULL) {
            return 1;
        }
        if (!func_002394F0(h, r->cur, &r->sel, &st)) {
            return 0;
        }
        cc = ((TuEnt *)r->cur)->cell;
        r->cur = st.e;
        if (st.cell != cc || r->cur == r->goal) {
            r->goal = NULL;
        }
    }
    *out = ((TuEnt *)r->cur)->pos;
    return 1;
}
