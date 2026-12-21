/* func_0029A6F0 - a --variants file for the real unit:
 * best 39.7% (73 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_propagation off` around the
 * function (staging/fixes/PartsSugo6__func_0029A6F0.c, applied here); the version before it is kept as
 * `nopragma`. If it matches one day, keep a comment saying the pragma matched it.
 *   tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants nonmatching/PartsSugo6/func_0029A6F0.c --short
 * Score in the real unit (batch 55): best 81 bad, orig 78 / comp 78, 34.6%. Unchanged from staging.
 * Staging notes (staging/PartsSugo6.c, promoted in batch 55):
   PARKED (batch 47, 3 runs): best 34.6% (78/78 insns, 81 bad) with the u8
   locals below; `int a, b` (any declaration / assignment order, f first, k early,
   opt_rebuildconditionals off) 7.7%, `!w->f20` / ternary 23.1%, if/else 12.0%. Residual: load /
   store scheduling and colouring of the flag computation interleaved with the key stores - the
   twin of StateConfig 0x1EA8C0 (parked there at 82.1% after 25 forms). The original loads f20
   before f21 and stores b2 before reading the key words.
 * study 302 Part D: `#pragma opt_serializeassignments on` around the function - no change (same
 * bad count). */
//@ func_0029A6F0 0x29A6F0
//== best
#pragma push
#pragma opt_propagation off
void func_0029A6F0(int j) {
    PsPadW *w = &D_005C1290.s.padw;
    SgBits *f;
    u8 *k;
    u8 a = w->f20 == 0;
    u8 b = w->f21 == 0;
    f = &SG_GAME->pl[j].f24;
    f->b2 = a != 0;
    f->b3 = b != 0;
    k = (u8 *)&SG_KEY(j);
    *(u8 *)(D_003690F0[0] + 5 + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + 5 + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + 5 + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + 5 + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + 5 + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + 5 + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + 5 + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + 5 + (u32)k) = w->key[7];
}
#pragma pop

//== nopragma
void func_0029A6F0(int j) {
    PsPadW *w = &D_005C1290.s.padw;
    SgBits *f;
    u8 *k;
    u8 a = w->f20 == 0;
    u8 b = w->f21 == 0;
    f = &SG_GAME->pl[j].f24;
    f->b2 = a != 0;
    f->b3 = b != 0;
    k = (u8 *)&SG_KEY(j);
    *(u8 *)(D_003690F0[0] + 5 + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + 5 + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + 5 + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + 5 + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + 5 + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + 5 + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + 5 + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + 5 + (u32)k) = w->key[7];
}
