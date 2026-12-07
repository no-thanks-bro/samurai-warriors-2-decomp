/* func_0030AFA0 - NON-MATCHING (batch 114, harness only; in src since batch 115): 3 bad of 66 (97.0%), block order.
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
 * Batch 115 (2 runs in the unit, 13 forms): the groupA form's 11 bad are registers only -
 * o / st / r in s1 / s0 / s2 where the original has s2 / s1 / s0 (block order and length right).
 * r initialised at its declaration, n declared first, a separate `q` for the select, `n = 0;`
 * first, `n--`: all the same 11 bad. A u8 n: registers right but the test moves above again
 * plus an extra andi (6 bad, 67); a u8 / int k with an int n, or `n = t309_cell(o)`: = best.
 * So one int n assigned in both arms keeps the block order and makes r numbered first. Next:
 * the register-numbering rules of guide §6 (batch 96 / 102) on the one-n form.
 * Batch 117 (3 runs, 56 forms, no change): on the one-n form, the cell as an inline with int n,
 * the row as an inline, the whole head as an inline taking the group (59%), a local group
 * pointer, early returns, nested ifs, `int s = st`, a separate q for the select, n first
 * defined by the f05 index load (`n = D_0036DEB0.f05; r = &..rec[n]`), n / st reused for the
 * act_on result, both declaration orders: all the same 11 bad (r s2, o s1, st s0), ?: for the
 * act_on store 79%. On the best form: `(void)c;`, `c;`, `c = c;`, `&& c == c`, the cell in a
 * block with `u8 k`: all the same 3 bad (r test above the cell); `r->d04 == c` 78.8%.
 * Reading: the cell value folds into the `&&` whenever it has one definition (then the r test
 * moves above it, registers right); a reused n keeps it in place but then the parameters are
 * numbered after r (in the order of their first use: r, o, st - guide §6 "Open: a parameter
 * live through the whole function"). Needs a form that keeps the cell unfolded without a
 * later web - or a parameter-numbering rule (batch 120's study class).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00300360.c --variants nonmatching/tu_00300360/func_0030AFA0.c --short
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
