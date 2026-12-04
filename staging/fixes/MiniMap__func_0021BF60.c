/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_0021BF60 (0x21BF60, 0x450) -- MATCH without the `*(volatile u8 *)&m->n27E` read.
   What replaces it: the early-out test reads the count through the global (`MN[k].n27E`)
   while the loops read it through the pointer (`m->n27E`): two access paths, so MWCC loads
   the count again as in the original - docs/notes/batch90.md (rule D).
   Checked directly against src/MiniMap.c (tagged definition replaced):
     tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants staging/fixes/MiniMap__func_0021BF60.c --short
     -> fix  MATCH
   Apply: tools/dk.sh python3 tools/apply_variant.py src/MiniMap.c staging/fixes/MiniMap__func_0021BF60.c fix
   and check with mwcc_try.py src/MiniMap.c. (func_00219CD0's volatile read stays: the global
   form gives 65.9% there.) */
//@ func_0021BF60 0x21BF60
//== fix
void func_0021BF60(int k) {
    MnMap *m = &MN[k];
    int st = mn_dd();
    int b, i;
    QVec v;
    m->n27E = 0;
    m->list = 0;
    switch (D_004DEAB0.f4310) {
    case 2:
        st = (st - 0x20) % 0x46;
        for (i = 0; i < 0x14; i++) {
            if (st == D_0039BE40[i]) {
                break;
            }
        }
        if (i < 0x14) {
            m->n27E = i < 0x14 ? D_0039BE60[i] : 0;
            m->list = (MnObj *)(i < 0x14 ? D_00370030[i] : 0);
        }
        break;
    case 3:
        break;
    default:
        m->n27E = st < 0x15 ? D_0039B550[st] : 0;
        m->list = (MnObj *)(st < 0x15 ? D_0036FF30[st] : 0);
        break;
    }
    /* the count is read again for the loops: through the global here, the pointer below */
    if (!MN[k].n27E) {
        return;
    }
    for (b = 0; b < 2; b++) {
        MnBuf *p = m->buf[b];
        for (i = 0; m->n27E > i; i++) {
            int j = m->n27E - i - 1;
            u64 *d;
            MnQuad *q;
            v.x = m->list[j].u0;
            v.y = 256.0f - (1.0f + m->list[j].v0);
            v.z = 0.9f + m->list[j].u1;
            v.w = 0.9f + (256.0f - m->list[j].v1);
            d = &p->spr[i].f10;
            d[0] = MN_CLAMP(2, 2, (int)v.x, (int)v.z, (int)v.y, (int)v.w - 1.0f);
            d[1] = 9;
            q = &p->spr[i].q;
            vu0ScaleVector(&v, &v, 0.00390625f);
            q->uv0 = MN_ST(v.x, v.y);
            q->uv1 = MN_ST(v.z, v.w);
        }
    }
}
