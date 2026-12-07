/* func_001E6640 (0x1E6640, 0x170) -- PARKED, batch 130: best 89.9% (11 bad, comp 89 vs orig 89).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001E2F60.c --variants staging/nonmatching/tu_001E2F60/func_001E6640.c --short
   Sets entry j of model k's current part table to a (f4) and clears f8 when the entry's fC
   flag is set; only for a valid model with flag 2. It is static in the original's sense: its
   caller func_001E6A60 (MATCH) keeps v0 alive across the call only while this body is C
   above it (see the notes of batch 130).
   Residual: (1) k and n (r->n) swap t1 / t2; (2) the end of the e2_has test: the original
   `bnez a3, cont; nop; b exit`, ours `beqz a3, exit`; with the test written as one ternary
   (`e2_valid(k) ? (j < n ? p[j].f0 != NULL : 0) : 0`) the valid-fail branch is right but the
   end still differs (10 bad). Tried (~9 runs): && chains, an empty then-block, goto,
   e2_valid2 in e2_flag2 / e2_has, a table local. */
//@ func_001E6640 0x1E6640
//== best
void func_001E6640(u16 k, int a, u16 j) {
    if (e2_flag2(k)) {
        E2TEnt *e;
        if (!e2_has(k, j)) {
            return;
        }
        e = &e2_tbl(k)->p[j];
        if (e->fC) {
            e->f8 = 0;
            e->f4 = a;
        }
    }
}
