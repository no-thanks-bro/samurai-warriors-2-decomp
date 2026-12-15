/* Fix file, batch 224 (harness only; study: //%%perm sweeps over s-register numbering; a scan
   member). func_00252270 (0x252270, 0x1D0, tu_00250FD0) -- MATCH (was parked at 94.0%,
   batches 166 / 167).
   Clears the ten slots of D_005833E8 and builds the two packet buffers' item headers and
   quads (a[2], b[5], c[4]) of every slot.
   What closed it (docs/notes/batch224.md, scan): the b[] loop REUSES the a[] loop's counter
   (one variable k for both - its second web is a later web, numbered after the compiler's
   pointer IV, so it takes the lower register: counter s4 / IV s5 as in the original). The
   brief called "a loop counter against a compiler-made pointer IV" open; a later web of the
   counter decides it (guide §6 "Register numbering", rule 4). In one 162-version run every
   version with the a[] and b[] loops on one counter matched (54 of 54), whatever the c[]
   loop's counter and the declaration order; one counter k for all three loops is the
   simplest.
   Checked (batch 224) against a scratch copy of src/tu_00250FD0.c and include/ (as on
   2026-12-15), and again against the live src/ and include/:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00250FD0.c --variants staging/fixes/tu_00250FD0__func_00252270.c
     -> fix  MATCH  0 bad  comp 116  100.0%
   Apply: `tools/apply_variant.py src/tu_00250FD0.c staging/fixes/tu_00250FD0__func_00252270.c
   fix`, delete nonmatching/tu_00250FD0/func_00252270.c and this file, update the unit's
   "Parked:" line, `mwcc_try.py --data`, ninja. */
//@ func_00252270 0x252270
//== fix
void func_00252270(void) {
    T250St *const s = &D_005833E8;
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
            for (k = 0; k < 5; k++) {
                q = &b->item[i].b[k];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE5), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            for (k = 0; k < 4; k++) {
                q = &b->item[i].c[k];
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EE6), 1);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
        }
    }
}
