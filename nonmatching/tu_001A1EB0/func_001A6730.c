/* Score (batch 165, tools/check_parked.sh): best 7.6% today, plain (the 19.7% below is the pragma sweep's opt_propagation off). */
/* func_001A6730 (0x1A6730, 0x110, tu_001A1EB0) - PARKED, batch 148. 7.6% by the score (64 bad,
 * 66 / 64), but the shape is the original's: the 8-word stat copy as lw / sw groups of 3, the
 * bonus clear unrolled by 8, the four (kind, value) pairs of the table row.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A6730.c
 * Sets character ch to its start values: stats from TBL->cst[ch], exp / level 0, the bonus
 * bytes 0, then bon[kind] = value | (old bit 7) for the row's 4 pairs (kind < 0x28).
 * Learned (0x1A6840 MATCH): a struct copy of T1ASt comes out as lwc1 / swc1 word copies; the
 * original's lw / sw groups are an element loop. Left: the original keeps ch << 5 in t0 and
 * builds TBL + (ch << 5) twice (copy, then the row loop: lui / addiu / addu again), so its
 * register use and order differ from the first instruction on; MWCC here keeps the one
 * address in v1 for both loops. Also needed: the (u8) on `bon[k] & 0x80` (andi 0xFF).
 * Tried: the copy as a loop through r, through TBL->cst[ch].v[i], through an inline with two
 * pointers, a character pointer; the pragma sweep (best opt_propagation off, 19.7%). */
//@ func_001A6730 0x1A6730
static inline void t1a_cpst(T1ASt *d, T1ASt *s) {
    int k;
    for (k = 0; k < 8; k++) {
        d->v[k] = s->v[k];
    }
}
//== best
void func_001A6730(int ch) {
    int i;
    t1a_cpst(&GS->chr[ch].st, &TBL->cst[ch]);
    GS->chr[ch].exp = 0;
    GS->chr[ch].lv = 0;
    for (i = 0; i < 0x28; i++) {
        GS->chr[ch].bon[i] = 0;
    }
    GS->chr[ch].fE9 = 0;
    for (i = 0; i < 4; i++) {
        u8 k = TBL->crow[ch].kind[i];
        if (k < 0x28) {
            GS->chr[ch].bon[k] = TBL->crow[ch].val[i] | (u8)(GS->chr[ch].bon[k] & 0x80);
        }
    }
}
