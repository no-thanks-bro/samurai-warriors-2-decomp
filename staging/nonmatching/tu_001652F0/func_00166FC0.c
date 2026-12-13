/* func_00166FC0 (0x166FC0, 0x3D0) -- PARKED, batch 196: best 72.4% (71 bad, 243 insns for 243).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001652F0.c --variants staging/nonmatching/tu_001652F0/func_00166FC0.c --short
   (types T165Bone / T165Inst2 / T165Mot20 / struct MotSet / T165Keys / T165Anm / T165AnmSet,
   the inline t165_bones and the externs D_004C7838 / D_004C45E8 are in the staging file's head).
   The pose of o's animation at frame o->m.f3C: each key channel of a bone index <= 6 (kind 0x3E)
   or 8 sets that bone's v10 (types 0-2) or v00 (3-5) and marks it (f68); the first bone's v00.y
   scaled by the holder's f80.x / 117.468 (common animations) and kept >= -f80.x unless flag
   0x40020; the instance's f208 = the bones; the marked bones' matrices (VU0 micro 0x50); f80 = 0,
   f90 = f40 (vu0CopyVector).
   Diff class: register allocation only - the instruction sequence is the original's (243 / 243).
   (1) the motion lookup: the original keeps f110 in a3 and e in a2 and loads e->f02 before
   f110->f1C (ours t0 / a3, f1C first); (2) the key loop: w in t8 / type t9 / j t8 (ours t5 / t8 /
   t9), `sltu t5` (ours at); (3) the curve: prev in f2, u2 in f3 (ours f1 / f5) - the same as the
   parked func_00166C40, so probably a shared form (an inline of the curve did not change it);
   (4) after the loop act in t0 and the bones in a3 (ours a3 / t0).
   What helped (59.3% -> 72.4%): act = m->f30 as a local before the instance test, a second
   counter / pointer for the last loop, `if (r->v00.y < -1.0f * y) r->v00.y = -1.0f * y;`,
   b[idx] indexing in the switch, vu0CopyVector for f90, t read as o->c.m.f3C (0x21C(a0)).
   Tried: the lookup / curve / key value as inlines (worse, 21-56%), declaration orders (2) x
   field orders (24), the pragma sweep (58 settings, nothing better).
*/
//@ func_00166FC0 0x166FC0
//== best
void func_00166FC0(T165Ch *o)
{
    Mov *m = &o->c.m;
    u32 lim;
    T165Mot20 *e;
    T165Anm *x;
    T165Bone *b;
    T165Keys *h;
    u32 *p;
    u32 i;
    u32 w;
    u32 idx;
    u32 k;
    u32 type;
    u32 cnt;
    f32 *q;
    f32 t;
    f32 v;
    Act *act;
    T165Bone *r;
    u32 n;

    if (o->c.f118 == 0x3E) {
        lim = 6;
    } else {
        lim = 8;
    }
    e = &o->c.f110->f08[o->c.m.f30->f00];
    if (e->f1C & 0x40000000) {
        x = &D_004C7838[0][e->f02];
    } else if (e->f1C & 0x80000000) {
        x = &D_004C45E8[o->c.f110->f1C].f50[e->f02];
    } else {
        x = &D_004C45E8[o->c.f110->f1C].f00[e->f02];
    }
    b = t165_bones(T165_INST2(o));
    h = x->f00;
    t = o->c.m.f3C;
    p = h->keys;
    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = (w >> 13) & 7;
        idx = w & 0xFF;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (idx <= lim) {
            type = (w >> 8) & 0x1F;
            if (k == 0) {
                v = 0.0f;
            } else if (k == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, u2;
            
                for (j = 0; q[j] <= t; j += k) {
                    prev = q[j];
                }
                s = &q[j];
                u = (t - prev) / (s[0] - prev);
                u2 = u * u;
                v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
            }
            b[idx].f68 = 1;
            switch (type) {
            case 0:
                b[idx].v10.x = v;
                break;
            case 1:
                b[idx].v10.y = v;
                break;
            case 2:
                b[idx].v10.z = v;
                break;
            case 3:
                b[idx].v00.x = v;
                break;
            case 4:
                b[idx].v00.y = v;
                break;
            case 5:
                b[idx].v00.z = v;
                break;
            }
        }
        p = (u32 *)q + k * cnt;
    }
    act = m->f30;
    if (T165_INST2(o) != NULL) {
        f32 y;

        r = t165_bones(T165_INST2(o));
        y = o->c.f114->f80.x;
        if (act->f1C & 0x40000000) {
            r->v00.y = r->v00.y * (y / 117.468f);
        }
        if (!(act->f18 & 0x40020)) {
            if (r->v00.y < -1.0f * y) {
                r->v00.y = -1.0f * y;
            }
        }
    }
    r = t165_bones(T165_INST2(o));
    T165_INST2(o)->f208 = r;
    for (n = 0; n < lim; n++, r++) {
        if (r->f68) {
            r->f68 = 0;
            vu0Micro50(r->m20, &r->v10, &r->v00);
        }
    }
    o->c.f80.x = 0.0f;
    o->c.f80.y = 0.0f;
    o->c.f80.z = 0.0f;
    o->c.f80.w = 0.0f;
    vu0CopyVector(&o->c.f90, &o->c.f40);
}
