/* func_001C6870 - NON-MATCHING (batch 44, 6 runs). A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants nonmatching/effect/func_001C6870.c --short
 * Scores (batch 44): member_idx 42.3% (83 bad, orig 142 / comp 71, rolled), member_ptr 37.3%
 * (93 bad, comp 123, unrolled 5x).
 * Residual (unrolled-init-loop index form): the original unrolls the 15-group loop 5x and
 * computes every copy's index on its own (`addiu v1, t4, k; mult v1, 0x350; sll v1, 2` per
 * copy, bases D_0057EA50 / D_0057EA10 and 0x350 hoisted, no strength reduction). Our forms:
 *   - FX_G-style casts / FxGrp members / int-index inlines / the loop trio: loop stays rolled
 *     with pointer IVs (71-78 insns);
 *   - the FxGrpV struct view (three fake nodes as members) + `FxGrpV *g = &GV[i]`: unrolled 5x
 *     like the original, but strength-reduced (one base, copies at +0x350 / +0x6A0 ...);
 *   - + opt_strength_reduction off (alone, with opt_propagation off, with the trio): one mult
 *     per iteration, the copies still folded into base + k * 0x350 (130-134 insns).
 * FxGrpV is the real layout of FxGrp: FxN1 (0x110) + FxN2 (0x120) + FxLists (0x110) + the
 * three tails = 0x350 (confirmed by the tails pointing at +0 / +0x110 / +0x230).
 * Batch 231 (guide section 6 rule (B), two runs): `&GV[(int)i]` / `D_0057EA10[(int)i]` with
 * u32 i (or int i with (u32)i), as indexed members or through inlines with the other parameter
 * signedness: unrolled 5x with ONE mult per pass and the copies folded to +0x350 (130 insns,
 * 31.0%); the indexed-member form 38.0%. The original's per-copy `i + k` index is not reached
 * by a conversion.
 */
//@ func_001C6870 0x1c6870
typedef struct { FxN1 n1; FxN2 n2; FxLists n3; FxN1 *t1; FxN2 *t2; FxLists *t3; u8 pad34C[4]; } FxGrpV;
#define GV ((FxGrpV *)D_0057EA50)
#define C6870_TAIL \
    func_001D1740(); \
    func_001FA1A0(); \
    if (D_0039C4C0 != NULL) { func_001CF860(); } \
    D_0039C564 = 0; \
    SPR(int, 0xD60) = 0; SPR(int, 0xD64) = 0; SPR(int, 0xD68) = 0; SPR(f32, 0xD6C) = 1.0f; \
    D_00524CC0[0] = NULL; D_00524CC0[1] = NULL; D_00524CC0[2] = NULL; D_00524CC0[3] = NULL; \
    D_00524CC0[4] = NULL; \
    D_0057E0A0[0][0] = 0; D_0057E0A0[0][1] = 0; D_0057E0A0[1][0] = 0; D_0057E0A0[1][1] = 0; \
    func_00217F50(); \
    D_0039C524 = 0.0f; \
    func_00102380(func_001CFB80);
#define GBODY(g) \
        (g)->n1.next = NULL; (g)->n2.next = NULL; (g)->n3.next = NULL; \
        (g)->n1.prev = NULL; (g)->n2.prev = NULL; (g)->n3.prev = NULL; \
        (g)->t1 = &(g)->n1; (g)->t2 = &(g)->n2; (g)->t3 = &(g)->n3;
//== member_idx
void func_001C6870(void) {
    u32 i;
    func_001D2C50(&D_00364B20, D_00364B70);
    for (i = 0; i < 15; i++) {
        D_0057EA10[i] = 0;
        GV[i].n1.next = NULL; GV[i].n2.next = NULL; GV[i].n3.next = NULL;
        GV[i].n1.prev = NULL; GV[i].n2.prev = NULL; GV[i].n3.prev = NULL;
        GV[i].t1 = &GV[i].n1; GV[i].t2 = &GV[i].n2; GV[i].t3 = &GV[i].n3;
    }
    C6870_TAIL
}
//== member_ptr
void func_001C6870(void) {
    u32 i;
    func_001D2C50(&D_00364B20, D_00364B70);
    for (i = 0; i < 15; i++) {
        FxGrpV *g = &GV[i];
        D_0057EA10[i] = 0;
        GBODY(g)
    }
    C6870_TAIL
}
