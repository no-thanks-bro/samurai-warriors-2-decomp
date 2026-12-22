/* The pose of o's bones 0..6 (kind 0x3E) or 0..8 at its frame m.f3C, the first bone's height scaled and limited by the holder's
   f80.x, the matrices of the marked bones; then f80 = 0 and f90 = the position.
   func_00166FC0 (tu_001652F0, 0x166FC0, 0x3D0) -- MATCH, batch 322 Part K (was parked at 72.4%, batch 196). No edit outside the
   function; uses the unit's t165_anm and t165_bones. Its jump table comes from C now: the unit's .rodata range in config/units.csv
   becomes 0x376ED0-0x376F08.
   What matched: the key loop in the form of the unit's t165_keys, as an inline that takes o and picks the bones and the time itself
   (bones, h, p, t in that order; bones as an argument: 97.1%); r declared before i for the last loop. */

/* the bones up to lim of an animation at o's frame m.f3C */
static inline void t165_pose(Chara *o, T165Anm *a, u32 lim)
{
    T165Bone *bones = t165_bones((T165Inst2 *)o->f11C);
    T165Keys *h = a->f00;
    u32 *p = h->keys;
    f32 t = o->m.f3C;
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
            T165Bone *b;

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

//@ func_00166FC0 0x166FC0
//== fix
void func_00166FC0(Chara *o)
{
    Mov *m = &o->m;
    u32 lim;
    T165Bone *r;
    u32 i;

    if (o->f118 == 0x3E) {
        lim = 6;
    } else {
        lim = 8;
    }
    {
        T165Anm *a = t165_anm(o, o->m.f30);

        t165_pose(o, a, lim);
    }
    {
        Act *act = m->f30;

        if (o->f11C) {
            T165Bone *b = t165_bones((T165Inst2 *)o->f11C);
            Act *c = act;
            f32 y = o->f114->f80.x;

            if (c->f1C & 0x40000000) {
                b->v00.y *= y / 117.468f;
            }
            if (!(c->f18 & 0x40020)) {
                if (b->v00.y < -1.0f * y) {
                    b->v00.y = -1.0f * y;
                }
            }
        }
    }
    r = t165_bones((T165Inst2 *)o->f11C);
    ((T165Inst2 *)o->f11C)->f208 = r;
    for (i = 0; i < lim; i++, r++) {
        if (r->f68) {
            r->f68 = 0;
            vu0Micro50(r->m20, &r->v10, &r->v00);
        }
    }
    o->f80.x = 0.0f;
    o->f80.y = 0.0f;
    o->f80.z = 0.0f;
    o->f80.w = 0.0f;
    vu0CopyVector(&o->f90, &o->f40);
}
