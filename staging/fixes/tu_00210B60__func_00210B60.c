/* Builds the packet of one trail: a DMA tag with the character's alpha (f14D / 128 as a float word), the texture's
   tag, the GIF tag / UNPACK count of the packet half t->fB and a ref tag to it, then the end tag (func_00210E20).
   func_00210B60 (tu_00210B60, 0x170): MATCH, study 328 Part F (was 21.5%). What did it: a pointer local per packet
   part (q = p + 8, r = q + 4, the second one stepped only after the half's own stores), `> 2` as the test, t->f14 and
   the count read before the stores. No edit outside the function (its prototype is in the unit; static candidate:
   only func_002118E0 calls it). */
//@ func_00210B60 0x210b60
//== fix
u32 *func_00210B60(u32 *p, T211Trail *t) {
    if (t->f9 > 2) {
        T211Half *h;
        u32 n;
        u32 tex;
        u32 *q;
        u32 *r;
        union { f32 f; u32 u; } a;
        Chara *c = &D_00484350[t->f1C];
        a.f = (f32)(int)c->f14D / 128.0f;
        p[0] = 0x10000001;
        p[1] = 0;
        p[2] = 0x11000000;
        p[3] = 0x6C010008;
        p[4] = 0xFF0;
        p[5] = 0x8FF0;
        p[6] = 0;
        p[7] = a.u;
        q = p + 8;
        h = &t->h[t->fB];
        n = t->f9 * 3 + 1;
        tex = t->f14;
        q[0] = 0x30000004;
        q[1] = tex;
        q[2] = 0x13000000;
        q[3] = 0x51000004;
        h->tag = t->f9 | 0x302E400000008000;
        h->regs = 0x412;
        h->vif[3] = (n << 16) | 0x6C00000C;
        r = q + 4;
        r[0] = (n + 1) | 0x30000000;
        r[1] = (u32)h;
        r[2] = 0;
        r[3] = 0;
        p = func_00210E20(r + 4);
    }
    return p;
}
