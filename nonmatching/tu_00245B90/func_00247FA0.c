/* func_00247FA0 (0x247FA0, 0x200, tu_00245B90) - PARKED, batch 162. 93.0% (11 bad, 128 / 128);
 * the pragma sweep changes nothing.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00245B90.c --variants nonmatching/tu_00245B90/func_00247FA0.c
 * Command 1: the officer a[0] (record 0x24E + a[0] of D_004C7850) speaks line 0, the camera goes
 * to unit a[0], then unit a[1]'s name goes through line k of D_004C7870's file (k = 0 when its
 * side is 1, else 1) into a floating text at its position (func_0030B0B0).
 * Exact: everything but three registers around the side test: the original has the copied
 * position in a0, the side in v1 and k (sharing the constant 1) in v0; here they are v1, v0, a0
 * (and the lui of D_004C7870 is scheduled one line earlier).
 * What it took: k as a T245Bool set by if / else (`u->f79 == 1 ? 0 : 1` gives xori / sltu, 89.8%).
 * Tried without a change (8 runs, about 40 versions): int / u32 / T245Bool k, if-else and
 * preset-then-clear forms, k declared at the top, in a block, before or after pt, an inline
 * returning k or the whole line, the side in a local, the position copy as a struct, u64 or
 * through a pointer, pt and k in a block with initialisers, a second unit pointer.
 * Batch 164 (4 runs, 334 versions, all 11 bad or worse): every order of the declarations of
 * pt / r / u / k (int and T245Bool k); k as a later web of a variable that first held the
 * t245_say result (`k = t245_say(..); if (k) {..}`); `k = 1; if (u->f79 == k) k = 0;` and
 * `k == u->f79`; declared temps for the copy (`u64 pv`) and the side (`int` / `u8 s`) in every
 * declaration order; switch / `!=` forms (90.0%); k before the position copy (86.0%).
 * The batch 96 numbering rule (k should be numbered last) did not reach it: k seems to be
 * coalesced with the compare's constant 1 before numbering. */
//@ func_00247FA0 0x247fa0
//== best
void func_00247FA0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    T245Msg m;
    u8 name[0x100];
    u8 fmt[0x100];
    u8 text[0x100];
    T245Info *r = (T245Info *)&D_004C7850[0][a[0] + 0x24E];
    Unit88 *u;
    T245Bool k;
    if (r->chara < 0x22u) {
        if (t245_say(w, buf, r->chara, 0)) {
            u = &D_004E5BE0.unit[a[0]];
            func_00182810(T245_POS(u));
            u = &D_004E5BE0.unit[a[1]];
            pt = *T245_POS(u);
            if (u->f79 == 1) {
                k = T245_FALSE;
            } else {
                k = T245_TRUE;
            }
            func_0023BC70(&m, fmt, t245_msg(D_004C7870[0], k));
            func_0019D020((char *)name, T245_INFO(u)->f0, T245_INFO(u)->f2);
            func_00120820(text, (char *)fmt, name);
            func_0030B0B0(&pt, text);
            t245_speaker(w, r, 1, 0);
            func_0023BAE0(p, w->f110, 1);
        }
    }
}
