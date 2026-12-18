/* func_00210B60 - NON-MATCHING (batch 248): best 21.5% (107 bad of 90) against
 * src/tu_00210B60.c as it is now (batch 247; written against staging/tu_00210B60.c). Builds the packet of one trail (a DMA tag, the alpha
 * of the character D_00484350[t->f1C].f14D / 128 as a float word, the texture's tag, the
 * GIF tag / UNPACK count of the packet half t->fB, a ref tag to it) and ends it with
 * func_00210E20.
 * Diff class: scheduling and registers all through; the shape is right (the test as
 * `if (t->f9 >= 3) { ... } return p;`, the int-converted alpha, the pointer steps 0x20 /
 * 0x10 / 0x10 of the original's addiu chain). The original loads every constant and the
 * alpha before the first store and writes the packet words in pairs; ours interleaves.
 * Tried (3 runs): plain stores through p, an if-return form (13.9%), the alpha computed
 * before or after the first stores, the core pragma sweep (no change).
 * Untried: the pair-writer inline that matched func_00210D60 (`t211_w2b(p, a, b)`: the
 * arguments are evaluated before the stores) for every word pair, the u64 GIF tag words
 * built in locals before the stores.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00210B60.c --variants nonmatching/tu_00210B60/func_00210B60.c --short
 */
//@ func_00210B60 0x210b60
//== best
u32 *func_00210B60(u32 *p, T211Trail *t) {
    if (t->f9 >= 3) {
        union { f32 f; u32 u; } a;
        u32 *q;
        u32 *r;
        T211Half *h;
        a.f = (f32)(int)D_00484350[t->f1C].f14D / 128.0f;
        p[0] = 0x10000001;
        p[1] = 0;
        p[2] = 0x11000000;
        p[3] = 0x6C010008;
        p[4] = 0xFF0;
        p[5] = 0x8FF0;
        p[6] = 0;
        
        p[7] = a.u;
        q = p + 8;
        q[0] = 0x30000004;
        q[1] = t->f14;
        q[2] = 0x13000000;
        q[3] = 0x51000004;
        r = q + 4;
        h = &t->h[t->fB];
        h->tag = t->f9 | 0x302E400000008000;
        h->regs = 0x412;
        h->vif[3] = ((t->f9 * 3 + 1) << 16) | 0x6C00000C;
        r[0] = (t->f9 * 3 + 2) | 0x30000000;
        r[1] = (u32)h;
        r[2] = 0;
        r[3] = 0;
        p = func_00210E20(r + 4);
    }
    return p;
}
