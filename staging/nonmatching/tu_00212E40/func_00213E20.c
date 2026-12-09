/* func_00213E20 (0x213E20, 0xD0, tu_00212E40) - PARKED, batch 156. 92.2% (4 bad, 51 / 51);
 * the pragma sweep changes nothing (every setting 92.2%).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00212E40.c --variants staging/nonmatching/tu_00212E40/func_00213E20.c
 * Runs the side test func_0033F050 on every shape box of entry e, turned by
 * (kind + o->f5B + e->f8) % 4.
 * Exact: everything but the three byte loads of the turn sum. The original loads e->f8 into
 * v1 first, then the kind (a0) and o->f5B (v0), adds kind + f5B into v0 and then e8 + v0;
 * MWCC colours f5B / e8 the other way round (v1 = f5B, v0 = e8; the same 4 instructions).
 * func_00214090 / 0x214250 / 0x2146D0 / 0x2150D0 match with the same `u8 k = q[i];` local
 * (there k is also tested against 4).
 * Tried without a change (about 60 versions in 10 runs): the 12 operand orders and
 * groupings of the sum, int / u8 / u32 locals for the kind, the sum or each part,
 * every statement order of three block-local parts, the turn as an inline (7 parameter
 * orders), the entry as `u16 *` (adds a hoisted `addiu s0, 8`; a T212Ent pointer fixes that). */
//@ func_00213E20 0x213e20
//== best
T212Box *func_00213E20(T212Hit *h, T212Box *b, Obj70 *o, T212Ent *e) {
    u32 n = func_00210670(e->id);
    u8 *q = func_00210690(e->id);
    u32 i;
    u8 k;
    for (i = 0; i < n; i++, b++) {
        k = q[i];
        func_0033F050(h, b, (k + o->f5B + e->f8) % 4);
    }
    return b;
}
