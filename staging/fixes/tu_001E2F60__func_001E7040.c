/* What it is: sets the bones of model k from its key stream at the model's time (each channel gives one value of a bone), then rebuilds the matrices of the bones it changed.
 * func_001E7040 (0x1E7040, 0x360, tu_001E2F60) - MATCH 216/216, batch 324 Part G (was 84.7%). Stays global (the unit's own prototype).
 *
 * No edit outside the function: the jump table's range 0x37AFA0-0x37AFC0 is already in the unit's config/units.csv row.
 * What matched it: the key loop as the inline of its twin func_00166FC0 (t165_pose, src/tu_001652F0.c), the inline taking the
 * model index and reading the time before the key stream; the valid test written `n > k` (e2_valid3). */
/* a bone of a model (0x70; tu_001652F0.c's T165Bone) */
typedef struct {
    QVec v00;
    QVec v10;
    f32 m20[4][4];
    void *f60;
    void *f64;
    u8 f68;
    u8 f69;
    u8 pad6A[6];
} E2Bone;
typedef struct {
    u32 f0;
    u32 f4;
    int f8;
    u32 keys[1];
} E2Key;
typedef struct {
    u8 pad000[0x1F0];
    E2Bone *f1F0;
    E2Bone *f1F4;
    u8 pad1F8[0x10];
    E2Bone *f208;
    s8 used : 1;
    s8 b1 : 1;
    s8 b2 : 1;
} E2MiB;
static inline E2Bone *e2_bones(E2MiB *p) {
    E2Bone *e;
    if (p->b1 && p->f1F4 != NULL) {
        e = p->f1F4;
    } else {
        e = p->f1F0;
    }
    return e;
}
/* e2_valid with the count on the left: the count is loaded into the higher register and the
   index scaled before the table is loaded (func_001E7040) */
static inline int e2_valid3(u16 k) {
    E2Set *r = E2_SET;
    return r->n > k ? r->f00[k] != NULL : 0;
}
/* the bones up to lim of model mk at its time f10 (tu_001652F0.c's t165_pose) */
static inline void e2_pose(E2MiB *m, u16 mk, u32 lim) {
    E2Bone *bones = e2_bones(m);
    f32 t = E2_SET->f10[mk];
    E2Key *h = (E2Key *)((MdlObj20 *)E2_SET->f04)[mk].f0;
    u32 *p = h->keys;
    u32 i;
    u32 type;
    u32 w;
    u32 k;
    u32 n;
    u32 cnt;
    f32 *q;
    f32 v;
    u32 ty;

    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (!(lim < k)) {
            E2Bone *b;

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
//@ func_001E7040 0x1e7040
//== fix
void func_001E7040(u16 k) {
    E2MiB *m;
    E2Bone *r;
    u32 i;
    u32 lim;
    if (E2_SET->f18[k] == 0x3E) {
        lim = 6;
    } else {
        lim = 8;
    }
    if (e2_valid3(k) ? ((MdlObj20 *)E2_SET->f04)[k].f0 != 0 : 0) {
        m = (E2MiB *)E2_SET->f00[k];
        e2_pose(m, k, lim);
        r = m->f208 = e2_bones(m);
        for (i = 0; i < lim; i++, r++) {
            if (r->f68) {
                r->f68 = 0;
                vu0Micro50(r->m20, &r->v10, &r->v00);
            }
        }
    }
}
