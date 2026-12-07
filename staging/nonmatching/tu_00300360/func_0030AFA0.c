/* func_0030AFA0 - NON-MATCHING (batch 114, harness only): 3 bad of 66 (97.0%), block order.
 * Type 29's f1C: when the object stands on the cell kind of type 21's current row (D_0036DEB0),
 * D_0039C780 = o in state 0 / 2, NULL in 1 / 3.
 * Exact: every register (o s2, st s1, r s0), the r select with its empty then-arm (`b` over
 * r = NULL), the cell inline, `c == r->d04` (cell in v1), the act_on switch.
 * Not exact (3 insns): the original tests `beqz s0` (r != NULL) AFTER the cell's if / else; ours
 * moves that test above it (`beqz s0` right after the jal, the cell's `andi` in its delay slot),
 * one instruction short. Same with early returns, `||`, an inline for the test, the cell as ?: /
 * if-else / u8 k + int c, the comma form, a separate r copy.
 * The spelling of the matched group A function func_00303550 (one `int n`: `n = func_002081B0();
 * if (n == 0) n = 0x28; else n = n - 1;`, its comment: "with ?: the r != NULL test moves above
 * it") gives 66 instructions but 11 bad here (not inspected - run cap); a u8 n 6 bad / 67.
 * Tried (8 runs): the above. Lead: start from the group A spelling and read its diff.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00300360.c --variants staging/nonmatching/tu_00300360/func_0030AFA0.c --short
 */

//@ func_0030AFA0 0x30AFA0
//== best
int func_0030AFA0(Obj70 *o, int st)
{
    T302Rec *r = &D_0036DEB0.rec[D_0036DEB0.f05];
    int c;

    r = (r->d01 == D_0036DEB0.f05) ? r : NULL;
    c = t309_cell(o);
    if (r != NULL && c == r->d04) {
        if (act_on(st)) {
            D_0039C780 = o;
        } else {
            D_0039C780 = NULL;
        }
        return 1;
    }
    return 0;
}
//== groupA
int func_0030AFA0(Obj70 *o, int st)
{
    T302Rec *r;
    int n;

    r = &D_0036DEB0.rec[D_0036DEB0.f05];
    r = (r->d01 == D_0036DEB0.f05) ? r : NULL;
    n = func_002081B0(o->f54, 7);
    if (n == 0) {
        n = 0x28;
    } else {
        n = n - 1;
    }
    if (r != NULL && n == r->d04) {
        if (act_on(st)) {
            D_0039C780 = o;
        } else {
            D_0039C780 = NULL;
        }
        return 1;
    }
    return 0;
}
