/* func_00270910 (tu_002691D0, 0x2F0) - MATCH, batch 294 Part A (study): the record pointer taken from
 * the symbol itself BEFORE the base pointer - T26ARec *r = &D_00583100.r[k]; then
 * T26AHud *const h = &D_00583100; - so the k * 0x2C chain comes ahead of the la of D_00583100 in the
 * first block and the flag's lui is scheduled after 11k (the original's v0 / v0 / v0 / v1 temps).
 * The same form matches the siblings func_0026A520 and func_002691D0. h first and r = &D_00583100.r[k]
 * after it stays at 98.4%; r as a statement before h = &D_00583100 (h not const) matches too.
 * Batch 226's best was 98.4% (3 bad, the k * 0x2C temps).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002691D0.c --variants staging/fixes/tu_002691D0__func_00270910.c -f func_00270910
 * then delete nonmatching/tu_002691D0/func_00270910.c */
//@ func_00270910 0x270910
//== fix
void func_00270910(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26AHud *const h = &D_00583100;
    int y;
    int off;
    int i;
    int j;
    T26AQuad *q;
    T26AStrip *s;
    T26AHdr *t;
    off = 0;
    if (D_004E2F70[0] & 2) {
        off = (k == 0) ? 0 : 0xC0;
    }
    r->f04 = 0;
    r->f0C = 1;
    r->f08 = 1;
    r->f2A = 5;
    y = off + 0x8F;
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->part[k].fFE0;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EFE), 0);
        q->rgbaq = T26A_GREY;
        q->uv0 = SCE_GS_SET_UV(0x8, 0xB88);
        q->uv1 = SCE_GS_SET_UV(0x308, 0xE08);
        q->xyz0 = T26A_XYZ(T26A_X(0x1B0), T26A_Y8(T26A_SY(y)));
        q->xyz1 = T26A_XYZ(T26A_X(0x1C4), T26A_Y8(T26A_SY(y) + 0x13));
        q->xyz0 = 0;
        q->xyz1 = 0;
        for (j = 0; j < 5; j++) {
            s = &h->buf[i]->part[k].f1030[j];
            func_00105B60(s->hdr, func_00107040(D_004E3070[0], 0x3EF1), 0);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &h->buf[i]->part[k].f1280[j];
            func_00105B60(s->hdr, func_00107040(D_004E3070[0], 0x3EF1), 0);
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        }
        t = &h->buf[i]->part[k].f14B0;
        func_00105190(t->tag);
        t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
        t->reg = 0x43;
        t = &h->buf[i]->part[k].f1260;
        func_00105190(t->tag);
        t->val = T26A_ALPHA(0, 2, 0, 1, 0);
        t->reg = 0x43;
    }
}
