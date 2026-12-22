/* What it does: hides the caption sprites (func_00202100) in both frame buffers.
   Matched already; this file only makes it static (batch 332): nothing outside the unit calls it,
   and func_00202100 needs it so. Its prototype in the unit becomes static too. */
//@ func_00202090 0x202090
//== fix
static void func_00202090(void) {
    T1FEHud *const h = &D_00583100;
    T1FEQuad *q;
    D_005834C4[0] = 0;
    q = &h->buf[0]->f9C50[0];
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &h->buf[0]->f9C50[1];
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &h->buf[1]->f9C50[0];
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &h->buf[1]->f9C50[1];
    q->xyz0 = 0;
    q->xyz1 = 0;
}
