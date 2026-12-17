/* func_00270910 (tu_002691D0, 0x2F0): best 98.4% (3 bad of 186). PARKED by batch 226 after 8 runs (+ one
   pragma_variants run, --set all: no gain). A --variants file against
   src/tu_002691D0.c (the staging file of batch 226 was staging/tu_0026A1B0.c); the two-player twin of func_002706D0
   (MATCH), with y = T26A_SY(off + 0x8F) computed per player.

   The residue: only the temps of k * 0x2C (the record pointer
   &h->r[k]): the original computes 5k and 10k in v0 and 11k in v1 (v0, v0, v0, v1, v1), ours
   keeps 5k..44k in v1. Everything else is exact.
   What made the rest right (from 93.5%): the 0 / 0xC0 offset in its own local `off` and
   `y = off + 0x8F` as a separate real local (a `y += 0x8F` reuse of one variable put the
   sum in v1 instead of a1: a later reuse is numbered last); the store order f04, f0C, f08,
   f2A (as func_002706D0); the base through `T26AHud *const h` (the record pointer and the
   loop share s2 = &D_00583100; `&D_00583100.r[k]` with `h->buf` gave a second lui, 69%).
   Tried without a change of the three: all 720 orders of the six declarations, the pointer
   as `&h->r[k]`, `h->r + k`, `&h->r[0] + k`, byte-offset casts, `&D_00583100.r[k]` and a
   cast view, assigned before / after `off = 0`, the five head statements in all 120 orders,
   one ternary expression for y (93.1%), if / ternary / two-arm forms of the offset.
   Lead: the multiply chain is shaped by what else is live when it is expanded - the
   matched func_00270570 / func_002704E0 have yet another register pattern for the same
   k * 0x2C. */
//@ func_00270910 0x270910
//== best
void func_00270910(int k) {
    T26AHud *const h = &D_00583100;
    int y;
    int off;
    T26ARec *r;
    int i;
    int j;
    T26AQuad *q;
    T26AStrip *s;
    T26AHdr *t;
    r = &h->r[k];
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
