/* func_00253AD0 (0x253AD0, 0x240, tu_00250FD0) - PARKED, batch 166. 77.8% (39 bad, 143 / 144).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_00253AD0.c
 * First draft with the scissor inline t250_scissor; not studied further for lack of budget.
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_00253AD0 0x253AD0
//== best
void func_00253AD0(void) {
    T250Hud *const hud = &D_00583100;
    void *cam = D_0039C4C0;
    Rec240 *pc = D_004C4130;
    T250St *const s = &D_005833E8;
    int i;
    for (i = 0; i < 2; i++, pc++) {
        T250Hdr *h;
        T250Req *r;
        D_0039C4C0 = pc;
        h = &hud->buf[SPR(int, 0x150)]->side[i].h;
        func_00105190(h->tag);
        if (D_004E2F70[0] & 2) {
            h->sc = t250_scissor(i);
            h->reg = 0x41;
        } else {
            h->sc = T250_SC_ALL;
            h->reg = 0x41;
        }
        if (s->e[0].t[i] > 0) {
            func_002526C0(i, s->e[0].a[i], s->e[0].t[i]);
            s->e[0].t[i]--;
        }
        if (s->e[1].t[i] > 0) {
            func_00252AB0(i, s->e[1].a[i], s->e[1].t[i]);
            s->e[1].t[i]--;
        }
        if (s->e[2].t[i] > 0) {
            func_00252D60(i, s->e[2].a[i], s->e[2].t[i]);
            s->e[2].t[i]--;
        }
        if (s->e[3].t[i] > 0) {
            func_002534C0(i, s->e[3].a[i], s->e[3].t[i]);
            s->e[3].t[i]--;
        }
        if (s->e[4].t[i] > 0) {
            func_002535F0(i, s->e[4].a[i], s->e[4].t[i]);
            s->e[4].t[i]--;
        }
        if (s->e[4].t[i] == 0 && s->e[3].t[i] == 0) {
            s->f52 = 0;
        }
    }
    D_0039C4C0 = cam;
}
