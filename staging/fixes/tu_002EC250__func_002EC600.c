/* Poses the figure: its matrix from rotation, position and scale, the extra bones 0x1A..0x2E from
   D_004C45B0 at frame 0, the motion f8C at f88, then the same for every big weapon.
   func_002EC600 (tu_002EC250, 0x2EC600, 0x3A0, VU0) -- MATCH, batch 318 Part C.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002EC250__func_002EC600.c
   Before it goes in: .rodata 0x38F4F0-0x38F510 in the unit's row of config/units.csv (its jump table
   comes from C now); the function stays global.
   What decided it: the type of a key read once, at the start of the bone block, and the switch on a second
   name of another type (`T2ecTy ty = type; switch (ty)`): type then stays a declared local, the keys in the
   order k, n, cnt, q (docs/notes/batch318.md, Part C). */
/* what a key moves: v10.x / y / z, then v00.x / y / z */
typedef enum { T2EC_TY0, T2EC_TY1, T2EC_TY2, T2EC_TY3, T2EC_TY4, T2EC_TY5 } T2ecTy;
//@ func_002EC600 0x2ec600
//== fix
/* the bones 0x1A..0x2E of an animation at time t */
static inline void t2ec_keys(T2ecBone *bones, T2ecAnm *a, f32 t) {
    T2ecKeys *h = a->f0;
    u32 *p = h->keys;
    u32 i;
    u32 type;
    u32 w;
    u32 k;
    u32 n;
    u32 cnt;
    f32 *q;
    f32 v;
    T2ecTy ty;
    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (k >= 0x1A && k < 0x2F) {
            T2ecBone *b;
            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, d;
                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                d = s[0] - prev;
                u = (t - prev) / d;
                v = s[4] + (s[1] * (u * (u * u)) + s[2] * (u * u) + u * s[3]);
            }
            b = &bones[k];
            b->f68 = 1;
            ty = type;
            switch (ty) {
            case 0: b->v10.x = v; break;
            case 1: b->v10.y = v; break;
            case 2: b->v10.z = v; break;
            case 3: b->v00.x = v; break;
            case 4: b->v00.y = v; break;
            case 5: b->v00.z = v; break;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}
/* the big weapons take their own motion */
static inline void t2ec_wps(T2ecObj *o) {
    T2ecIdx i;
    T2ecWp *w;
    T2ecMi *mi;
    for (i = 0; i < 4; i++) {
        w = &o->w[i];
        if (w->b0 && w->big && (mi = w->mdl) != NULL) {
            func_0014DD70(mi, w->f60, w->f64);
            func_0014DA90(mi);
            func_0014D760(mi, 3);
        }
    }
}
void func_002EC600(T2ecObj *o) {
    QVec m[4];
    vu0UnitMatrix(m);
    m[0].x = o->f40.x;
    m[1].y = o->f40.y;
    m[2].z = o->f40.z;
    vu0Micro50(o->m, &o->f50, &o->f60);
    vu0MulMatrix(o->m, o->m, m);
    o->f80->b2 = 0;
    vu0CopyMatrix(o->f80->m1A0, o->m);
    if (o->f80->f1E8->f29 > 0x1A) {
        T2ecAnm *const a = (T2ecAnm *)D_004C45B0;
        t2ec_keys(o->f80->f1F0, a, 0.0f);
    }
    func_0014DD70(o->f80, o->f8C, o->f88);
    func_0014DA90(o->f80);
    if (o->f70 == 0x3C) {
        func_0014D760(o->f80, 1);
    } else {
        func_0014D760(o->f80, 0);
    }
    if (o->f74 < 0x85) {
        t2ec_wps(o);
    }
}
