/* Score (batch 227, tools/check_parked.sh): best 80.0% today - func_00270420(p) (the player in a0, which it still holds: the callee takes int k since batch 227); before that 60.0% plain, the pragma sweep 62.9% with opt_propagation off. */
/* func_001A36D0 (0x1A36D0, 0x1B0, tu_001A1EB0) - PARKED, batch 148. 60.0% (43 bad, 105 / 103);
 * the pragma sweep's best is opt_propagation off, 62.9%.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A36D0.c
 * Adds a to player p's counter f04 (64-bit sum, clamped to 9999); every 100 it adds the
 * character's bonus 0x1F (count * rate TBL->kind[0x1F][7]) to the side's gauge in
 * D_004E5BE0.e[side] + 0x80 (max / value / peak), then calls func_00270420.
 * Exact: the gauge part's shape (the side index as an enum keeps the branches, the gauge
 * pointer at e[side].data + 0x80, the bonus inline returning u32 gives the sltu, MIN / MAX
 * recompute). Left: MWCC forms a pointer &GS->pl[p].f04 for the store (addiu a1, a2, 0x4344
 * in the clamp's delay slot) where the original stores through 0x4344(base) with a nop
 * there; from that the registers shift (side in a0, not a1) and the rate load moves.
 * Tried without a change (6 runs): the sum / clamp as int, u32, through a pointer inline,
 * (u32)v % 100, t = v in the store, the gauge as an inline with a pointer (u32 / int n). */
//@ func_001A36D0 0x1A36D0
static inline u32 t1a_bon1F(u8 b) {
    return (u8)(b & ~0x80) * TBL->kind[0x1F][7];
}
//== best
void func_001A36D0(int p, u32 a) {
    u32 t;
    u64 v = (u64)a + GS->pl[p].f04;
    if (v > 9999) {
        v = 9999;
    }
    t = v;
    GS->pl[p].f04 = t;
    if (t % 100 == 0) {
        u8 b = GS->chr[GS->pl[p].chara].bon[0x1F];
        if (t1a_on(b)) {
            T1ASide s = p == 0 ? T1A_S0 : T1A_S1;
            T1AEnt *e = (T1AEnt *)&D_004E5BE0.e[s].data[0x80];
            s16 v1 = MIN(e->hp + t1a_bon1F(b), e->max);
            e->hp = MAX(MIN(e->max, v1), 0);
            if (e->f84 < v1) {
                e->f84 = v1;
            }
        }
    }
    func_00270420(p);
}
