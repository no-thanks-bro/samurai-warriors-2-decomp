/* The bones lo..hi of an animation at time t, each touched one marked (f68).
   func_0014DBB0 (tu_00147B30, 0x14DBB0, 0x1C0) -- MATCH, batch 318 Part C.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00147B30__func_0014DBB0.c
   Before it goes in: .rodata up to 0x376DB0 in the unit's row of config/units.csv (its jump table comes
   from C now); the function stays global.
   What decided it: the type of a key read once, at the start of the bone block, and the switch on a second
   name of another type (`T147Ty ty = type; switch (ty)`): type then stays a declared local;
   the upper bound as `!(hi < idx)`; the bones chosen twice (docs/notes/batch318.md, Part C). */
/* what a key moves: v10.x / y / z, then v00.x / y / z */
typedef enum { T147_TY0, T147_TY1, T147_TY2, T147_TY3, T147_TY4, T147_TY5 } T147Ty;
/* the bones in use: the second model's when it has some */
static inline T147Bone *t147_bonesx(T147Inst2 *p) {
    T147Bone *e;
    if (p->b1 && p->f1F4 != NULL) {
        e = p->f1F4;
    } else {
        e = p->f1F0;
    }
    return e;
}
//@ func_0014DBB0 0x14dbb0
//== fix
void func_0014DBB0(T147Inst2 *p, T147Anm *a, u32 lo, u32 hi, f32 t) {
    T147KeyHdr *h;
    u32 *k;
    T147Bone *b;
    u32 i;
    u32 type;
    u32 w;
    u32 idx;
    u32 n;
    u32 cnt;
    f32 *q;
    T147Ty ty;
    if (a == NULL) {
        return;
    }
    b = t147_bonesx(p);
    b = t147_bonesx(p);
    h = a->f0;
    k = h->keys;
    for (i = 0; i < h->f4; i++) {
        w = *k;
        idx = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(k + 1);
        if (lo <= idx && !(hi < idx)) {
            f32 v;
            T147Bone *e;
            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, u2;
                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                u = (t - prev) / (s[0] - prev);
                u2 = u * u;
                v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
            }
            e = &b[idx];
            e->f68 = 1;
            ty = type;
            switch (ty) {
            case 0: e->v10.x = v; break;
            case 1: e->v10.y = v; break;
            case 2: e->v10.z = v; break;
            case 3: e->v00.x = v; break;
            case 4: e->v00.y = v; break;
            case 5: e->v00.z = v; break;
            }
        }
        k = (u32 *)q + n * cnt;
    }
}
