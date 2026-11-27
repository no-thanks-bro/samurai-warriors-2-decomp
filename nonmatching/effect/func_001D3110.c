/* func_001D3110 - NON-MATCHING (moved out of staging/effect.c in batch 35).
 * Score: 41.2% (37 bad, orig 51 / comp 48), re-scored batch 35 and batch 40 (unchanged).
 * Residual: local vector copied twice from its .data template (guide section 7, unsolved); func_001D3230 / func_001D3350 are the same family.
 * Uses the types / prototypes / inlines of src/effect.c: paste the function over its
 * INCLUDE_ASM line there, or run
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants scratch_x/v.c
 * with this file's text after a `//== try` line. */
/* parked (batch 32), best of 4 forms 41.2% (37 bad): local vector copied twice from its
 * .data template - the original does `lq` D_00368D70 -> sp, then two element-wise
 * lwc1/swc1 copies into the SAME slot, then vu0CopyVector to the packet; every form here
 * gives either two element copies into two slots (by-value inline parameter) or none.
 * 0x1D3230 / 0x1D3350 are the same packet family (not attempted, same residual expected). */
extern u8 D_0035BFD0[];
extern Vec D_00368D70;
static inline u32 *pk2(u32 *p, u32 a, u32 b) { p[0] = a; p[1] = b; return p + 2; }
static inline u32 *pk4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a; p[1] = b; p[2] = c; p[3] = d; return p + 4;
}
static inline u32 *pkv1(u32 *p, Vec v) { vu0CopyVector(p, &v); return p + 4; }
//@ func_001D3110 0x1d3110
u32 *func_001D3110(u32 *p) {
    Vec v = D_00368D70;
    p = pk2(p, 0x50000000, (u32)D_0035BFD0);
    p = pk2(p, 0x11000000, 0);
    p = pk2(p, 0x10000001, 0);
    p = pk2(p, 0x11000000, 0x6C010000);
    p = pkv1(p, v);
    return pk4(p, 0x10000000, 0, 0, 0x14000000);
}
