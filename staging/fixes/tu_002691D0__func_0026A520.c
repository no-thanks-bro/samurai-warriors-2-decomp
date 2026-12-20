/* func_0026A520 (tu_002691D0, 0x480) - MATCH, batch 294 Part A (study): the record pointer taken from
 * the symbol itself BEFORE the base pointer - T26ARec *r = &D_00583100.r[k]; then
 * T26AHud *const h = &D_00583100; - the form that matched func_00270910 (the k * 0x2C chain ahead of
 * the la, the flag's lui after 11k). Everything else is batch 226's version: y = off + 0x99 assigned
 * twice in the player loop, the declarations i, off, j, x, y (off in the spill slot 0xA0, i in 0xB0).
 * h first and r = &D_00583100.r[k] after it stays at 99.0%; r and h as statements in that order
 * (both declared plain, either declaration order) match too. Batch 226's best was 99.0% (3 bad).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002691D0.c --variants staging/fixes/tu_002691D0__func_0026A520.c -f func_0026A520
 * then delete nonmatching/tu_002691D0/func_0026A520.c */
//@ func_0026A520 0x26a520
//== fix
void func_0026A520(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26AHud *const h = &D_00583100;
    int i;
    int off;
    int j;
    int x;
    int y;
    T26AQuad *q;
    T26AHdr *t;
    off = 0;
    if (D_004E2F70[0] & 2) {
        off = (k == 0) ? 0 : 0xC0;
    }
    r->f14 = 0;
    r->f1C = 0;
    r->f20 = 0;
    r->f25 = 0;
    r->f26 = 4;
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->part[k].fC30;
        x = 0x1DD;
        y = off + 0x99;
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F02), 0);
        q->rgbaq = T26A_GREY;
        q->uv0 = SCE_GS_SET_UV(0x8, 0x748);
        q->uv1 = SCE_GS_SET_UV(0x388, 0xA48);
        q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
        q->xyz1 = T26A_XYZ(T26A_X(x + 0x1E), T26A_Y8(T26A_SY(y) + 0x1C));
        q->xyz0 = 0;
        q->xyz1 = 0;
        x -= 0x4D;
        y = off + 0x99;
        for (j = 0; j < 5; j++) {
            q = &h->buf[i]->part[k].fC80[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EEF), 0);
            q->rgbaq = T26A_GREY;
            q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
            q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
            q->xyz0 = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
            q->xyz1 = T26A_XYZ(T26A_X(x + 0x15), T26A_Y8(T26A_SY(y) + 0x1C));
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = &h->buf[i]->part[k].fE30[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EEF), 0);
            q->rgbaq = T26A_GREY;
            q->uv0 = SCE_GS_SET_UV(0xC88, 0x8);
            q->uv1 = SCE_GS_SET_UV(0xF08, 0x308);
            q->xyz0 = T26A_XYZ(T26A_X(x + 0x10), T26A_Y8(T26A_SY(y)));
            q->xyz1 = T26A_XYZ(T26A_X(x + 0x25), T26A_Y8(T26A_SY(y) + 0x1C));
            q->xyz0 = 0;
            q->xyz1 = 0;
            x += 0x1D;
            t = &h->buf[i]->part[k].fFC0;
            func_00105190(t->tag);
            t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
            t->reg = 0x43;
            t = &h->buf[i]->part[k].fE10;
            func_00105190(t->tag);
            t->val = T26A_ALPHA(0, 1, 0, 1, 0x80);
            t->reg = 0x43;
        }
    }
}
