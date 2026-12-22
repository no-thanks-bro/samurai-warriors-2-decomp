/* func_002391A0 (tu_00236970, 0x2C0) - MATCH, batch 336 Part E (study), with #pragma opt_dead_assignments off.
 * What it is: one step along a route, from the current entry towards the point to walk to.
 * Written new from the asm. Everything up to the last compare matched in plain C; the advance step had a v0 / v1 swap.
 * What closed it: one variable (v) holds st.cell and then r->cur for the second test, and a test of v whose body is dead
 * (`if (v) { v = 0; }`) stands after both paths have joined. The pragma keeps that dead assignment until the compiler's back
 * end drops the branch, after the registers are given out; so v stays one real variable with two definitions, numbered below
 * the temporaries. st.e must be read into `ne` before the old entry's cell. The dead test is a lever, not a claim about the
 * original source; without it, or without the pragma, 96.5%.
 * Edits outside the function: none (the #pragma lines are part of this file).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00236970__func_002391A0.c */
//@ func_002391A0 0x2391A0
//== match
#pragma push
#pragma opt_dead_assignments off
int func_002391A0(StageHdr *h, TuRoute *r, XY8 *out)
{
    u16 res[2];
    int k;
    u16 res2[2];
    FldQ q;
    FldQ q2;
    XY8 pt;
    TuStep st;
    TuPath path;
    u16 kind;
    u16 oc;
    u32 v;      /* st.cell, then the new r->cur */
    u8 *ne;

    if (r->cur == NULL) {
        if (r->next == NULL) {
            *out = r->pos;
            return 1;
        }
    } else {
        q.f0 = r->fA;
        q.a = ((TuEnt *)r->cur)->cell;
        q.b = r->cell;
        if (func_0018F590(h, &q, res, &k)) {
            if (q.a == r->cell || res[0] == r->cell) {
                pt = *(XY8 *)r->cur;
                if ((r->f18 & 1) && r->goal == NULL) {
                    goto direct;
                } else {
                    TuRay ray;
                    ray.a = &pt;
                    ray.b = &r->pos;
                    ray.mode = 1;
                    ray.r = 500.0f;
                    if (func_0018D8E0(h, &ray)) {
direct:
                        r->cur = NULL;
                        r->next = NULL;
                        *out = r->pos;
                        return 1;
                    }
                }
            }
        } else if (k == 0) {
            return 0;
        }
        q2.f0 = r->fA;
        q2.b = r->cell;
        q2.a = res[0];
        kind = func_0018F8A0(h, &q2);
        if (r->goal == NULL) {
            path.h = h;
            path.f4 = 0;
            path.to = r->pos;
            if (func_00237A90(&path, r) && func_00237EE0(&path, r)) {
                r->cur = r->next;
            } else {
                return 0;
            }
        } else {
            q.b = ((TuEnt *)r->goal)->cell;
            if (q.a != q.b) {
                if (!func_0018F590(h, &q, res2, &k) && k == 0) {
                    return 0;
                }
                q2.a = res2[0];
                if (kind != (u16)func_0018F8A0(h, &q2)) {
                    return 0;
                }
            }
        }
    }
    if (r->cur == NULL) {
        r->cur = r->next;
    } else {
        if (r->goal == NULL) {
            return 1;
        }
        if (!func_002394F0(h, r->cur, &r->sel, &st)) {
            return 0;
        }
        ne = st.e;
        oc = ((TuEnt *)r->cur)->cell;
        r->cur = ne;
        v = st.cell;
        if (oc != v || (v = (u32)r->cur, v == (u32)r->goal)) {
            r->goal = NULL;
            if (v) {    /* dead: keeps v one variable (v1) for both tests */
                v = 0;
            }
        }
    }
    *out = *(XY8 *)r->cur;
    return 1;
}
#pragma pop
