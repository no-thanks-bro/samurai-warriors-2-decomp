/* func_0026A520 (tu_002691D0, 0x480): best 99.0% (3 bad of 287). PARKED by batch 226 after 7 runs (+ one
   pragma_variants run, --set all: no gain). A --variants file against
   src/tu_002691D0.c (the staging file of batch 226 was staging/tu_0026A1B0.c); the two-player twin of func_0026A1B0
   (MATCH): the y of the sprites is T26A_SY(off + 0x99), off = 0 / 0xC0 by player.

   The residue: only the temps of k * 0x2C (the record pointer), the
   same residue as the parked func_00270910: the original computes 5k and 10k in v0 and 11k /
   44k in v1, ours keeps 5k..44k in v1. Everything else is exact.
   What made it (66% -> 96.5%): `y = off + 0x99` assigned TWICE inside the player loop - once
   for the first sprite, once again before the five-sprite loop. With one assignment MWCC
   hoists y and its T26A_SY scaling out of the outer loop (the original keeps both inside:
   it reloads off from its stack slot each time); a variable assigned twice in the loop is
   not loop-invariant there, while the inner loop still hoists its own copy. Then (96.5% ->
   99.0%) the declarations r, i, off, j, x, y: that order puts off in the lower spill slot
   0xA0 and i in 0xB0 (720 orders tried; 180 give 99.0%).
   Tried without a change of the three: the record pointer as &h->r[k], &D_00583100.r[k], a
   cast; assigned before / after off = 0; `!= 0` in the test; if / else instead of the
   ternary (98.3%); `volatile int off` (52%); a do-while player loop (54%).
   Lead: the same k * 0x2C residue in func_00270910 - both have off = 0 / 0xC0 by a nested
   test right after the record pointer; the matched one-player twins have no such test. */
//@ func_0026A520 0x26a520
//== best
void func_0026A520(int k) {
    T26AHud *const h = &D_00583100;
    T26ARec *r;
        int i;
        int off;
        int j;
        int x;
        int y;
    T26AQuad *q;
    T26AHdr *t;
    r = &h->r[k];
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
