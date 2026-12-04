/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_00218C10 (0x218C10, 0x300) -- MATCH without the `*(volatile u8 *)&m->n27E` read.
   What replaces it: the count is read through two different access paths, once through the
   pointer (`m->n27E`, in the body) and once through the global (`MN[k].n27E`, in the loop
   test). MWCC does not merge the two reads, so the count is loaded twice as in the original -
   docs/notes/batch90.md (rule D). (The other way round - `m->n27E > i` in the test and
   `MN[k].n27E - i - 1` in the body - and a `(u8)` cast in the body match too.)
   Checked directly against src/MiniMap.c (tagged definition replaced):
     tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants staging/fixes/MiniMap__func_00218C10.c --short
     -> fix  MATCH
   Apply: tools/dk.sh python3 tools/apply_variant.py src/MiniMap.c staging/fixes/MiniMap__func_00218C10.c fix
   and check with mwcc_try.py src/MiniMap.c. */
//@ func_00218C10 0x218C10
//== fix
void func_00218C10(int k, int b) {
    MnMap *m = &MN[k];
    MnBuf *p = m->buf[b];
    QVec v;
    int i;
    v.z = 7.0f;
    v.w = 1.0f;
    for (i = 0; MN[k].n27E > i; i++) {   /* the count through the global: read again */
        int j = m->n27E - i - 1;
        int x0 = m->list[j].x0;
        int x1 = m->list[j].x1;
        if (x0 >= 0xBA) {
            x0 += 0x40;
            x1 += 0x40;
        }
        v.x = m->f250 + (f32)x0 * m->f240;
        v.y = 1.0f + (m->f254 - m->f240 * (f32)(m->list[j].y0 + 1));
        p->spr[i].q.xyz0 = mn_xyz(&v);
        v.x = m->f250 + (f32)(x1 + 1) * m->f240;
        v.y = 2.0f + (m->f254 - m->f240 * (f32)m->list[j].y1);
        p->spr[i].q.xyz1 = mn_xyz(&v);
    }
}
