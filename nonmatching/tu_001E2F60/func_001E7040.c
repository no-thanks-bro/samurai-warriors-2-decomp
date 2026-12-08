/* func_001E7040 (0x1E7040, 0x360) -- PARKED, batch 141: best 84.7% (35 bad, comp 216 vs orig 216).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E7040.c --short
   Model k's animation at its time E2_SET->f10[k]: every channel of the key stream (the
   MdlObj20 at E2_SET->f04 + k * 0x20) sets one value of bone (w & 0xFF) when that index is at
   most nb (6 for resource 0x3E, else 8) and marks the bone; then the marked bones of the bone
   set (f1F4 when bit b1 and f1F4, else f1F0; also stored to f208) rebuild their matrix
   (vu0Micro50). The key evaluation is tu_00147B30.c func_00147D80's (same cubic, same op
   order). The switch's jump table is jtbl_0037AFA0 (rodata 0x37AFA0-0x37AFC0, the unit's
   rodata row) - a match needs that range in config/units.csv.
   What decided it (7 runs + the pragma sweep, ~70 versions):
   - the loop's word fields in the order bi, n, cnt, q (a 24-version permutation run: 48 -> 35
     bad), the compare as `nb >= bi`, the valid test as `e2_valid(k) ? MDL(k).f0 != 0 : 0`,
     a separate counter for the second loop (reusing i: +13 bad).
   Residual (registers only): nb / i swap t3 / t2; the valid test's k / base pair (orig k v1,
   base and n a1); type / j swap t8 / t7; in the cubic prev f2 (ours f1) and u2 f3 (ours f5).
   Tried without effect: every declaration placement of type / v / e / j / prev (function,
   if-block, else-block), int / u32 for i and nb, nb as an initialiser or an if / else, the
   valid test through e2_valid2 / an int or u32 parameter / the macro, four spellings of the
   cubic (u3 local, s[2] term first), the key value or the bone update as inlines (the update
   inline drops 26 instructions), every pragma of tools/pragma_variants.py. */
//@ func_001E7040 0x1e7040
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
//== best
void func_001E7040(u16 k) {
    E2MiB *m;
    E2Bone *b;
    E2Key *h;
    u32 *p;
    u32 i;
    u32 nb;
    f32 t;
    u32 jj;
    int j;
    nb = E2_SET->f18[k] == 0x3E ? 6 : 8;
    if (e2_valid(k) ? ((MdlObj20 *)E2_SET->f04)[k].f0 != 0 : 0) {
        m = (E2MiB *)E2_SET->f00[k];
        b = e2_bones(m);
        t = E2_SET->f10[k];
        h = (E2Key *)((MdlObj20 *)E2_SET->f04)[k].f0;
        p = h->keys;
        for (i = 0; i < h->f4; i++) {
            u32 w = *p;
            u32 bi = w & 0xFF;
            u32 n = (w >> 13) & 7;
            u32 cnt = (w >> 18) & 0x3FFF;
            f32 *q = (f32 *)(p + 1);
            if (nb >= bi) {
                                u32 type;
                                f32 v;
                                E2Bone *e;
                type = (w >> 8) & 0x1F;
                if (n == 0) {
                    v = 0.0f;
                } else if (n == 1) {
                    v = q[0];
                } else {
                                        f32 prev;
                                        f32 *s;
                                        f32 u, u2;
                    prev = 0.0f;
                    for (j = 0; q[j] <= t; j += n) {
                        prev = q[j];
                    }
                    s = &q[j];
                    u = (t - prev) / (s[0] - prev);
                    u2 = u * u;
                    v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
                }
                e = &b[bi];
                e->f68 = 1;
                switch (type) {
                case 0: e->v10.x = v; break;
                case 1: e->v10.y = v; break;
                case 2: e->v10.z = v; break;
                case 3: e->v00.x = v; break;
                case 4: e->v00.y = v; break;
                case 5: e->v00.z = v; break;
                }
            }
            p = (u32 *)q + n * cnt;
        }
        b = m->f208 = e2_bones(m);
        for (jj = 0; jj < nb; jj++, b++) {
            if (b->f68) {
                b->f68 = 0;
                vu0Micro50(&b->m20, &b->v10, &b->v00);
            }
        }
    }
}
