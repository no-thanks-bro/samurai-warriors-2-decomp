/* func_00346AF0 (tu_00346AD0, 0x3E0) - MATCH, batch 288 Part C (study): the parked best with the first loop written for (e = p, i = 0; ...) (the copies in the original order) and the second loop counting with its own int l (declared after j), for (e = p, l = 0; l < 100; l++, e++) vu0CopyVector(&q->v[l], &e->b); - with i reused there its later web was numbered after e, swapping t5 / t6 (tools/regwhatif.py: number i r56 before e r55). l anywhere after i and e in the declarations matches; a second pointer f instead (i reused) does not. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00346AD0.c --variants staging/fixes/tu_00346AD0__func_00346AF0.c */
/* func_00346AF0 (0x346AF0, 0x3E0, tu_00346AD0) - PARKED, batch 178. 99.6% (2 bad, 248 / 248).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00346AD0.c --variants nonmatching/tu_00346AD0/func_00346AF0.c
 * Diff class: the order of two register copies before the first loop. The original sets
 * e = p (t6) and then i = 0 (t7); here i = 0 comes first, everything else (registers too)
 * is exact. Written `for (e = p, i = 0; ...)` the copies come in the original's order but
 * the second loop's e / i swap registers (96.8%); `e = p;` before the loop, a second
 * pointer for the second loop, `e = &p[i]` per iteration (90.4%) do not help. What made it
 * 99.6%: (r / 65535.0f) and 0.5f * r written inline (hoisted as compiler values: f1 / f0),
 * `int i;` declared before `T346Pt *e;`, the second loop `for (e = p, i = 0; ...)`, and
 * D_0036FA90 declared with its size [2] (the SPR seed store then makes the second read of
 * D_0036FA90[kind].a load again). The pragma sweep (57 settings) changed nothing. */
//@ func_00346AF0 0x346AF0
//== fix
void func_00346AF0(T346Pt *p, T346Pkt *k, int kind, f32 r) {
    int i;
    T346Pt *e;
    int j;
    int l;
    u32 n;
    u32 m;
    QVec t;
    
    for (e = p, i = 0; i < 100; i++, e++) {
        e->a.x = (r / 65535.0f) * (t346_rand() % 0xFFFF) - 0.5f * r;
        e->a.z = (r / 65535.0f) * (t346_rand() % 0xFFFF) - 0.5f * r;
        e->a.y = T346_CAM->eye.y - 600.0f;
        e->a.w = 1.0f;
        e->f20 = e->b.y;
        vu0CopyVector(&e->b, &e->a);
        n = 1320.0f / D_0036FA90[kind].a;
        if (n != 0) {
            m = t346_rand() % n;
        } else {
            m = 0;
        }
        vu0ScaleVector(&t, &D_005F3400[i % 8], (f32)m * D_0036FA90[kind].a);
        vu0AddVector(&e->b, &e->b, &t);
        e->f24 = 1.0f + D_0039C300[kind] * ((t346_rand() % 100) / 100.0f);
        e->f28 = i % 10;
        e->f2C = -2;
    }
    for (j = 0; j < 2; j++) {
        T346Pkt *q = &k[j];
        q->tag[0] = 0;
        q->tag[1] = 0;
        q->tag[2] = 0x11000000;
        q->tag[3] = 0x6C650018;
        q->gif[0] = 0x3024C00000008064;
        q->gif[1] = 0x441;
        for (e = p, l = 0; l < 100; l++, e++) {
            vu0CopyVector(&q->v[l], &e->b);
        }
    }
}
