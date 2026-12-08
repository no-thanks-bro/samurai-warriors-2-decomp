/* func_00198C20 (0x198C20) -- PARKED, batch 134: MATCHES (122 insns) as long as func_00197C10 is
   static C in the same file; with func_00197C10 as asm (parked) it gives 71.4% (36 bad).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00197AB0.c --variants staging/nonmatching/tu_00197AB0/func_00198C20.c --short
   Diff class: depends on a parked callee.
   Condition 0x14 / 0x16: units (a[1]; players when a[0] says so) inside the box a[2..5] of
   func_00197C10 (big = 1 for 0x14, 0 for 0x16).
   Why parked: MWCC keeps t4-t6 (the loop's player pointer and the r / i words) across the call
   to func_00197C10 because it knows that static callee's registers; against an extern prototype
   it moves them to s2-s4 and grows the frame (0x40 -> 0x60). Un-park the two together once
   func_00197C10 matches (make both static again). What decided it (2 runs): declaration order
   id, i, r, u, and one `return r;` with if / else (docs/notes/batch134.md). */
//@ func_00198C20 0x198C20
//== best
u8 func_00198C20(u16 *a, int big) {
    u32 id;
    int i;
    u8 r;
    T197Unit *u;
    id = func_00185E40(a[1]);
    if (func_00185E20(id)) {
        if (a[6] == 1) {
            r = 0;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && func_00197C10(T197_U((u32)i), a, big)) {
                    r |= (u8)(i == 0 ? 1 : 2);
                }
            }
        } else {
            r = 3;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && func_00197C10(T197_U((u32)i), a, big)) {
                    r = 0;
                    break;
                }
            }
        }
    } else {
        r = 0;
        u = T197_U(id);
        if (t197_ok(u) && !(u->flags & 4)) {
            int c = func_00197C10(u, a, big);
            if (T197_IS(c, a[6])) {
                r = 3;
            }
        }
    }
    return r;
}
