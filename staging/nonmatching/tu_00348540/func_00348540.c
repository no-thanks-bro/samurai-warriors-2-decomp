/* func_00348540 (0x348540, 0x3A0, tu_00348540) - PARKED, batch 178. 93.4% (17 bad, 229 / 229).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00348540.c --variants staging/nonmatching/tu_00348540/func_00348540.c
 * Diff class: register numbering of three pairs (no instruction differs otherwise). The
 * original keeps the 0xF4 divisor in t6 and &t in t5 (here swapped), the packet loop's j in
 * t3 and its counter in t6 (here swapped), and copies e = p before i = 0 (here after; the
 * same order as tu_00346AD0's parked func_00346AF0). What made it 93.4%: camera 0's eye.y read
 * through the label D_004C42F4 (`extern f32 D_004C42F4[]`; the cast of D_004C4130 hoists the
 * whole address, 57%), the packet loop over a T348Ent pointer (q->e[i] with a 0x30 stride is
 * not strength-reduced, 83.6%), and a second drop pointer and counter for that loop (e reused
 * gave 92.1%). Tried as well: 120 declaration orders, an inline packet writer, the 0xF4 roll
 * in its own statement (f32 / u32 local), `e = p, i = 0` in either loop; the pragma sweep (57
 * settings) moved nothing upward. */
//@ func_00348540 0x348540
//== best

void func_00348540(T348Pt *p, T348Pkt *k) {
    int i;
    T348Pt *e;
    int j;
    QVec t;
    for (i = 0, e = p; i < 120; i++, e++) {
        e->a.x = (1000.0f / 65535.0f) * (t348_rand() % 0xFFFF) - 500.0f;
        e->a.z = (1000.0f / 65535.0f) * (t348_rand() % 0xFFFF) - 500.0f;
        e->a.y = D_004C42F4[0] - 500.0f;
        e->a.w = 1.0f;
        vu0CopyVector(&e->b, &e->a);
        e->f38 = e->a.y;
        e->d.x = (20.0f / 65535.0f) * (t348_rand() % 0xFFFF);
        e->d.z = (10.0f / 65535.0f) * (t348_rand() % 0xFFFF) - 5.0f;
        e->d.y = 50.0f;
        e->d.w = 0.0f;
        vu0Normalize(&e->d, &e->d);
        e->d.y = 1.0f;
        vu0ScaleVector(&t, &e->d, 4.5f * (t348_rand() % 0xF4));
        vu0AddVector(&e->b, &e->b, &t);
        e->f30 = 0.0f;
    }
    for (j = 0; j < 2; j++) {
        T348Ent *q = k[j].e;
        T348Pt *f = p;
        int n;
        for (n = 0; n < 120; n++, f++, q++) {
            q->tag[0] = 0;
            q->tag[1] = 0;
            q->tag[2] = 0x13000000;
            q->tag[3] = 0x6C010017;
            vu0CopyVector(&q->v, &f->b);
            q->end[0] = 0;
            q->end[1] = 0;
            q->end[2] = 0;
            q->end[3] = 0x14000000;
        }
    }
}
