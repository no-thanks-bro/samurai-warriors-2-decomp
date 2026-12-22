/* What it is: draws the option list D_004E5BD0: a text in the colour of its state (the four font colour words saved and restored), or a list of sprite packets.
 *
 * func_001BF3A0 (0x1BF3A0, 0x1C0, tu_001B5390) - MATCH (111/111), study 334 Part K. Was 91.0%.
 *  - only the arm of the item that is not selected changed: the colour goes into an int local first (int c = m->c6;)
 *    and the text pointer is read after the four colour stores (t = it->a;). Each of the two alone does not match
 *    (the late pointer without the local: 86.5%);
 *  - the selected arm keeps the direct reads m->c7 and the pointer at its head.
 * No edit outside the function.
 */
//@ func_001BF3A0 0x1BF3A0
//== fix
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
                T1B5Txt *t;
                int c = m->c6;
                col = D_0047C0A4[0];
                D_0047C0A4[0] = c;
                D_0047C0A8[0] = c;
                D_0047C0AC[0] = c;
                D_0047C0B0[0] = c;
                t = it->a;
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
