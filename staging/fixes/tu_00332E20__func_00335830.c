/* func_00335830 (tu_00332E20, 0x80) - MATCH, batch 288 Part C (study): the parked best (a standalone file) with the vcallms 0x30 block written as an asm statement into a declared local, T33_M30(t, u, s); return t; instead of return vu0Micro30(u, s); (the same instructions as the inline). tools/regwhatif.py: u (coalesced with vu0Micro30's parameter a, r39) must be numbered before vu0Sqrt's values r36 / r37 - with the second inline gone, u keeps its declared number. Every declaration order of u / s / t matches; vu0Sqrt as a statement macro too (with or without the Micro30 macro) gives no change; vu0Micro30(u, vu0Sqrt(...)) makes vu0Sqrt a call. D_00399150 is declared again here because the unit's extern stands below this function. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_00335830.c */
extern f32 D_00399150[];
#ifndef T33_M30
#define T33_M30(r, a, b) __asm__ __volatile__(VU0_NR \
        "mfc1 $9, %1\n" \
        "qmtc2.ni $9, $vf1\n" \
        "mfc1 $9, %2\n" \
        "qmtc2.ni $9, $vf2\n" \
        "vcallms 0x30\n" \
        "qmfc2.i $9, $vf1\n" \
        "mtc1 $9, %0\n" \
        VU0_RE : "=f"(r) : "f"(a), "f"(b) : "$9")
#endif
//@ func_00335830 0x335830
//== fix
f32 func_00335830(f32 x) {
    f32 u;
    f32 s;
    f32 t;
    u = x * (D_00399150[0] + 0.5f * D_00399150[1] * x);
    s = vu0Sqrt(1.0f - u * u);
    T33_M30(t, u, s);
    return t;
}
