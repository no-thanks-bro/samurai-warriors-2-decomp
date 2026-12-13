/* func_00166C40 (0x166C40, 0x380) -- PARKED, batch 196: best 77.8% (version brk_ocf, with
   `#pragma opt_optimizecontrolflow off`); plain C best 75.1% (loop_cond), the natural form 65.6% (brk).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001652F0.c --variants staging/nonmatching/tu_001652F0/func_00166C40.c --short
   (the types T165Mot20 / struct MotSet / T165Keys / T165Anm / T165AnmSet / T165Mat and the externs
   D_004C7838 / D_004C45E8 are in the staging file's head).
   The root motion of o's animation at frame o->m.f3C: the channels 3 / 4 / 5 of the key stream
   (the curve of tu_00147B30.c func_00147D80) into o->f80, turned by o's rotation (vu0Micro40 of
   f50) times the matrix at scratchpad 0x80; without a motion (no flag 0x40020 and no f14) the
   holder's f80.x downwards. f90 = f40 + f80, 150 lower with flag 0x8000000.
   Diff class: block layout of the loop tail. The original tests `n >= 3` (sltiu) right after the
   switch, inside the `(w & 0xFF) == 0` block, with nop in the delay slot of the switch's default
   `b`; our `if (n >= 3) break;` fills that delay slot from the target (sltiu) and reorders the
   case arms (65.6%); without the test (or the test in the for condition) the switch and arms are
   exact but the test moves after i++ (74-75%). The curve block differs only in FPU registers
   (prev in f2 vs our f1; the s[1] / s[3] loads swapped).
   Tried (13 runs + the pragma sweep, 58 settings): field order of w (6 orders), curve locals
   declaration order (3), switch vs if-chains (both orders), n++ before / after the store,
   `default: break;`, `goto out` / `goto next`, while / for / increment-in-for forms, `(u32)n >= 3`,
   `n > 2`, `n < 3 &&` in the for condition (both orders).
   Next idea: the n test outside the type block with the jump of `(w & 0xFF) != 0` threaded, or a
   do-while body; the curve's prev register (f2) may follow from a different prev / s declaration.
*/
//@ func_00166C40 0x166C40
//== brk_ocf
#pragma push
#pragma opt_optimizecontrolflow off
void func_00166C40(Chara *o)
{
    Mov *m;
    T165Mot20 *e;
    T165Anm *x;
    T165Keys *h;
    u32 *p;
    u32 i;
    u32 n;
    u32 w;
    u32 k;
    u32 type;
    u32 cnt;
    f32 *q;
    f32 t;
    f32 v;
    T165Mat r;

    if ((o->m.f30->f18 & 0x40020) || o->m.f30->f14) {
        m = &o->m;
        e = &o->f110->f08[o->m.f30->f00];
        if (e->f1C & 0x40000000) {
            x = &D_004C7838[0][e->f02];
        } else if (e->f1C & 0x80000000) {
            x = &D_004C45E8[o->f110->f1C].f50[e->f02];
        } else {
            x = &D_004C45E8[o->f110->f1C].f00[e->f02];
        }
        t = m->f3C;
        h = x->f00;
        p = h->keys;
        if (!((f32)h->f8 <= t)) {
            n = 0;
            for (i = 0; i < h->f4; i++) {
                w = *p;
                k = (w >> 13) & 7;
                cnt = (w >> 18) & 0x3FFF;
                q = (f32 *)(p + 1);
                if ((w & 0xFF) == 0) {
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
                    switch (type) {
                    case 3:
                        n++;
                        o->f80.x = v;
                        break;
                    case 4:
                        n++;
                        o->f80.y = v;
                        break;
                    case 5:
                        n++;
                        o->f80.z = v;
                        break;
                    }
                    if (n >= 3) {
                        break;
                    }
                }
            next:;
                p = (u32 *)q + k * cnt;
                
            }
        }
    out:
        vu0Micro40(&r, &o->f50);
        vu0MulMatrix(&r, &r, (void *)0x70000080);
        vu0ApplyMatrix(&o->f80, &r, &o->f80);
        o->f80.w = 0.0f;
    } else {
        o->f80.x = 0.0f;
        o->f80.y = -1.0f * o->f114->f80.x;
        o->f80.z = 0.0f;
        o->f80.w = 0.0f;
    }
    vu0AddVector(&o->f90, &o->f40, &o->f80);
    if (o->m.f30->f18 & 0x8000000) {
        o->f90.y -= 150.0f;
    }
}
#pragma pop
//== loop_cond
void func_00166C40(Chara *o)
{
    Mov *m;
    T165Mot20 *e;
    T165Anm *x;
    T165Keys *h;
    u32 *p;
    u32 i;
    u32 n;
    u32 w;
    u32 k;
    u32 type;
    u32 cnt;
    f32 *q;
    f32 t;
    f32 v;
    T165Mat r;

    if ((o->m.f30->f18 & 0x40020) || o->m.f30->f14) {
        m = &o->m;
        e = &o->f110->f08[o->m.f30->f00];
        if (e->f1C & 0x40000000) {
            x = &D_004C7838[0][e->f02];
        } else if (e->f1C & 0x80000000) {
            x = &D_004C45E8[o->f110->f1C].f50[e->f02];
        } else {
            x = &D_004C45E8[o->f110->f1C].f00[e->f02];
        }
        t = m->f3C;
        h = x->f00;
        p = h->keys;
        if (!((f32)h->f8 <= t)) {
            n = 0;
            for (i = 0; n < 3 && i < h->f4; i++) {
                w = *p;
                k = (w >> 13) & 7;
                cnt = (w >> 18) & 0x3FFF;
                q = (f32 *)(p + 1);
                if ((w & 0xFF) == 0) {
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
                    switch (type) {
                    case 3:
                        n++;
                        o->f80.x = v;
                        break;
                    case 4:
                        n++;
                        o->f80.y = v;
                        break;
                    case 5:
                        n++;
                        o->f80.z = v;
                        break;
                    }
                    
                }
            next:;
                p = (u32 *)q + k * cnt;
                
            }
        }
    out:
        vu0Micro40(&r, &o->f50);
        vu0MulMatrix(&r, &r, (void *)0x70000080);
        vu0ApplyMatrix(&o->f80, &r, &o->f80);
        o->f80.w = 0.0f;
    } else {
        o->f80.x = 0.0f;
        o->f80.y = -1.0f * o->f114->f80.x;
        o->f80.z = 0.0f;
        o->f80.w = 0.0f;
    }
    vu0AddVector(&o->f90, &o->f40, &o->f80);
    if (o->m.f30->f18 & 0x8000000) {
        o->f90.y -= 150.0f;
    }
}
//== brk
void func_00166C40(Chara *o)
{
    Mov *m;
    T165Mot20 *e;
    T165Anm *x;
    T165Keys *h;
    u32 *p;
    u32 i;
    u32 n;
    u32 w;
    u32 k;
    u32 type;
    u32 cnt;
    f32 *q;
    f32 t;
    f32 v;
    T165Mat r;

    if ((o->m.f30->f18 & 0x40020) || o->m.f30->f14) {
        m = &o->m;
        e = &o->f110->f08[o->m.f30->f00];
        if (e->f1C & 0x40000000) {
            x = &D_004C7838[0][e->f02];
        } else if (e->f1C & 0x80000000) {
            x = &D_004C45E8[o->f110->f1C].f50[e->f02];
        } else {
            x = &D_004C45E8[o->f110->f1C].f00[e->f02];
        }
        t = m->f3C;
        h = x->f00;
        p = h->keys;
        if (!((f32)h->f8 <= t)) {
            n = 0;
            for (i = 0; i < h->f4; i++) {
                w = *p;
                k = (w >> 13) & 7;
                cnt = (w >> 18) & 0x3FFF;
                q = (f32 *)(p + 1);
                if ((w & 0xFF) == 0) {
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
                    switch (type) {
                    case 3:
                        n++;
                        o->f80.x = v;
                        break;
                    case 4:
                        n++;
                        o->f80.y = v;
                        break;
                    case 5:
                        n++;
                        o->f80.z = v;
                        break;
                    }
                    if (n >= 3) {
                        break;
                    }
                }
            next:;
                p = (u32 *)q + k * cnt;
                
            }
        }
    out:
        vu0Micro40(&r, &o->f50);
        vu0MulMatrix(&r, &r, (void *)0x70000080);
        vu0ApplyMatrix(&o->f80, &r, &o->f80);
        o->f80.w = 0.0f;
    } else {
        o->f80.x = 0.0f;
        o->f80.y = -1.0f * o->f114->f80.x;
        o->f80.z = 0.0f;
        o->f80.w = 0.0f;
    }
    vu0AddVector(&o->f90, &o->f40, &o->f80);
    if (o->m.f30->f18 & 0x8000000) {
        o->f90.y -= 150.0f;
    }
}
