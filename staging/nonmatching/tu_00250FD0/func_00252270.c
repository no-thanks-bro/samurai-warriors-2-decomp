/* func_00252270 (0x252270, 0x1D0, tu_00250FD0) - PARKED, batch 166. 86.2% (19 bad, 116 / 116).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_00252270.c
 * Everything but the registers of the loop counters: the original has j in s2, the a[]
 * loop counter in s3, the b[] / c[] counter in s4 and the quad pointer in s3 / s5. Tried:
 * one counter or two (k for a[], m for b[] / c[]), four declaration orders, the item
 * through a T250Item pointer (39.7%), the header without a pointer (55.8%).
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_00252270 0x252270
//== best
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
