/* func_001BF3A0 (0x1BF3A0, 0x1C0) -- PARKED, batch 192: best 91.0% (12 bad, 111 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001B5390.c --variants nonmatching/tu_001B5390/func_001BF3A0.c --short
   Diff class: scheduling + registers in one block (the text item that is not selected).
   Draws the option list D_004E5BD0 (T1B5Msg): kind 0 = a text (T1B5Txt: x, y, string at 0x10)
   drawn with func_00146630 in colour c7 when selected, c6 when not (the four font colour words
   D_0047C0A4..B0 saved and restored); kind 1 = sprite packets (T1B5Spr) sent with
   func_00105A20 at their priority. Called by func_001BF1E0 (the per-frame draw).
   Residual: in the not-selected arm the original loads `it->a` AFTER the four colour stores
   (`lw v0, 0(a1)`) and keeps c6 in a0 (two `lui` registers, v0 reused); ours loads it first
   (`lw a2, 0(a1)`) with c6 in a1. The selected arm and everything else match.
   Tried (7 runs + the pragma sweep): `t = it->a` after the stores and the cast form in the call
   (both move `it` from a1 to t1 for the whole loop: 86.5%), chained stores, a local colour, a
   volatile c6 read, every item access through m->list[i] (no `it`); the 57 settings of
   tools/pragma_variants.py (none better).
   Next: the not-selected arm as an inline taking (T1B5Txt *, int colour), or the colour
   save / restore as an inline around both calls.
   Batch 231 (study 232's idiom 1, one run): the arms' text pointers declared at the head
   before i (two typed, reversed, one shared, after i, with `it` at the head): 91.0% each, no
   change.
 */
//@ func_001BF3A0 0x1bf3a0
//== best
void func_001BF3A0(void) {
    T1B5Msg *m = T1B5_MSG;
    int i;
    for (i = 0; i < m->n; i++) {
        T1B5Item *it = &m->list[i];
        switch (it->kind) {
        case 0: {
            int col;
            if (i == m->sel) {
                T1B5Txt *t = it->b;
                col = D_0047C0A4[0];
                D_0047C0A4[0] = m->c7;
                D_0047C0A8[0] = m->c7;
                D_0047C0AC[0] = m->c7;
                D_0047C0B0[0] = m->c7;
                func_00146630(t->s, t->x, t->y, 5, NULL);
            } else {
                T1B5Txt *t = it->a;
                col = D_0047C0A4[0];
                D_0047C0A4[0] = m->c6;
                D_0047C0A8[0] = m->c6;
                D_0047C0AC[0] = m->c6;
                D_0047C0B0[0] = m->c6;
                func_00146630(t->s, t->x, t->y, 5, NULL);
            }
            D_0047C0A4[0] = col;
            D_0047C0A8[0] = col;
            D_0047C0AC[0] = col;
            D_0047C0B0[0] = col;
            break;
        }
        case 1: {
            T1B5Spr *p;
            int j;
            if (i == m->sel) {
                p = it->b;
            } else {
                p = it->a;
            }
            for (j = 0; j < p->n; j++) {
                func_00105A20(p->pk[j].hdr, p->pri);
            }
            break;
        }
        }
    }
}
