/* The root motion of o at its frame m.f3C: f80 = the motion's offset turned by o's rotation (without a
   motion the holder's height downwards), then f90 = position + f80, 150 higher up with flag 0x8000000.
   func_00166C40 (tu_001652F0, 0x166C40, 0x380) -- MATCH, batch 322 Part H (was parked at 77.8%, batch
   196). No edit outside the function; uses the unit's t165_anm.
   What matched: the key loop as an inline that returns from inside the loop (`if (n >= 3) return;`:
   written out with `break` or `goto`, MWCC fills the switch's default `b` and drops the label padding,
   83.7%); the unit's t165_anm; the curve in the form of the unit's t165_keys (the difference in a local d,
   u * u written out); the bone number in a local before k; n = 0 after the length test; the holder's
   f80.x in a local (operand order of the mul.s). */

/* the three channels 3 / 4 / 5 of bone 0 at time t into o->f80 */
static inline void t165_root(Chara *o, T165Anm *a, f32 t)
{
    T165Keys *h = a->f00;
    u32 *p = h->keys;
    u32 i;
    u32 found;
    u32 w;
    u32 k;
    u32 n;
    u32 type;
    u32 cnt;
    f32 *q;
    f32 v;

    if ((f32)h->f8 <= t) {
        return;
    }
    found = 0;
    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (k == 0) {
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
            switch (type) {
            case 3: found++; o->f80.x = v; break;
            case 4: found++; o->f80.y = v; break;
            case 5: found++; o->f80.z = v; break;
            }
            if (found >= 3) {
                return;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}

//@ func_00166C40 0x166c40
//== fix
void func_00166C40(Chara *o)
{
    T165Mat r;

    if ((o->m.f30->f18 & 0x40020) || o->m.f30->f14) {
        Mov *m = &o->m;
        T165Anm *a = t165_anm(o, o->m.f30);

        t165_root(o, a, m->f3C);
        vu0Micro40(&r, &o->f50);
        vu0MulMatrix(&r, &r, (void *)0x70000080);
        vu0ApplyMatrix(&o->f80, &r, &o->f80);
        o->f80.w = 0.0f;
    } else {
        f32 y;

        o->f80.x = 0.0f;
        y = o->f114->f80.x;
        o->f80.y = -1.0f * y;
        o->f80.z = 0.0f;
        o->f80.w = 0.0f;
    }
    vu0AddVector(&o->f90, &o->f40, &o->f80);
    if (o->m.f30->f18 & 0x8000000) {
        o->f90.y -= 150.0f;
    }
}
