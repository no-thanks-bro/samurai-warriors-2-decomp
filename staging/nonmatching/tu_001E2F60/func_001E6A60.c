/* func_001E6A60 (0x1E6A60, 0x130) -- PARKED, batch 130: 100% (MATCH) while func_001E6640 is C
   above it, 95.9% (3 bad) with func_001E6640 as asm.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001E2F60.c --variants staging/nonmatching/tu_001E2F60/func_001E6A60.c --short
   Script command: reads model k and entry j, and when the command has more than two arguments
   tests the script condition (e2_cond); then func_001E6640(k, 0, j).
   Blocked by func_001E6640 (parked): the original keeps v0 alive across the call (MWCC knows
   the registers a C function defined above uses) and so takes v1 temporaries after it; with an
   asm callee every caller-saved register is assumed clobbered. Promote both together once
   func_001E6640 matches. The `if (s->f08[6] > 2 && !e2_cond(s)) { } else { call }` shape (empty
   then-block) is what gives the original's `bnez / b` branch pair. */
//@ func_001E6A60 0x1E6A60
//== best
void func_001E6A60(E2Scr *s) {
    u16 k;
    u16 v;
    e2_arg(s, &k);
    e2_arg(s, &v);
    if (s->f08[6] > 2 && !e2_cond(s)) {
    } else {
        func_001E6640(k, 0, v);
    }
}
