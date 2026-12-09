/* func_00252270 (0x252270, 0x1D0, tu_00250FD0) - PARKED, batch 166 / 167. 94.0% (10 bad, 116 / 116).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00250FD0.c --variants nonmatching/tu_00250FD0/func_00252270.c
 * Batch 167 (3 runs, 468 versions): three counters (k for a[], n for b[], m for c[]),
 * declared n, m, k, j, i (the brief's numbering rule: the original's lower register =
 * declared later), and one quad pointer `T250Quad *q;` for the three inner loops, declared
 * in the j block: the a[] and c[] loops and everything else exact. Left: the b[] loop's
 * counter and its compiler-made pointer IV swapped (counter s5 / IV s4 here, s4 / s5 in the
 * original) - the "loop counter against a compiler IV" class the brief calls open.
 * Batch 166's version (86.2%) below. */
//@ func_00252270 0x252270
//== best
void func_00252270(void) {
    T250St *const s = &D_005833E8;
    
    int n;
    int m;
    int k;
    int j;
    int i;
    s->f52 = 0;
    s->f53 = 0;
    for (i = 0; i < 10; i++) {
        s->chara[i] = 0xFF;
        s->kind[i] = 0x1D;
        s->time[i] = -1;
        s->lv[i] = 6;
        for (j = 0; j < 2; j++) {
            T250Buf *b = D_00583100.buf[j];
                        T250Hdr *h = &b->item[i].h;
                        T250Quad *q;
            func_00105190(h->tag);
            h->sc = T250_SC_ALL;
            h->reg = 0x41;
            for (k = 0; k < 2; k++) {
                q = &b->item[i].a[k];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE4), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            for (n = 0; n < 5; n++) {
                q = &b->item[i].b[n];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE5), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            for (m = 0; m < 4; m++) {
                q = &b->item[i].c[m];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE6), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
        }
    }
}
//== batch166
void func_00252270(void) {
    T250St *const s = &D_005833E8;
    int i;
    int k;
    int m;
    int j;
    s->f52 = 0;
    s->f53 = 0;
    for (i = 0; i < 10; i++) {
        s->chara[i] = 0xFF;
        s->kind[i] = 0x1D;
        s->time[i] = -1;
        s->lv[i] = 6;
        for (j = 0; j < 2; j++) {
            T250Buf *b = D_00583100.buf[j];
            T250Hdr *h = &b->item[i].h;
            func_00105190(h->tag);
            h->sc = T250_SC_ALL;
            h->reg = 0x41;
            for (k = 0; k < 2; k++) {
                T250Quad *q = &b->item[i].a[k];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE4), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            for (m = 0; m < 5; m++) {
                T250Quad *q = &b->item[i].b[m];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE5), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            for (m = 0; m < 4; m++) {
                T250Quad *q = &b->item[i].c[m];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE6), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
        }
    }
}
