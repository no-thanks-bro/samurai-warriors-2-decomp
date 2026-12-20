/* func_00114840 - NON-MATCHING (batch 274): best 93.7% (17 bad, orig 255 / compiled 254 insns)
 * against staging/tu_001145F0.c (a --variants file: the versions below replace the
 * function's placeholder there). Diff class: FP registers - the roll-off factor r and the
 * gain g are f5 / f4 where the original has f4 / f5, the `bc1t` of `r <= 0.0f ||` loses its
 * nop, and the 0.0f of `h == 0.0f` (mtc1 zero, f3) is scheduled above the sqrt.s asm instead
 * of after it. Everything else (the Sony-register ApplyMatrix / SubVector / Normalize /
 * InnerProduct inlines, the dead first root, the pan and Doppler code) is the original's.
 * Version rr_sd (93.3%, 18 bad, the original's length 255): no local for o->f20, so r and
 * the o->f20 temp are f6 / f4 (original f4 / f6); same mtc1 placement.
 * Tried (12 runs + the full pragma sweep on both versions, none better): sqrtf (63.9%) ->
 * the asm s114Sqrt (80.4%), `x * x + z * z`, `else if (d >= o->f44) { g = 0.0f; }` (the
 * original's `bc1t; b` pair), the dead root in its own variable d0, the gain product in a new
 * variable gv (the original's mul operand order), the Doppler ratio in d (93.3%), a local
 * n = o->f20 (93.7%); declaration orders of d / r / g / s; r as a reused x / z / h / d0.
 * Lead: r and g are the last FP colouring pair; try r reusing lv / rv-free names or the gain
 * chain as an inline helper returning g.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001145F0.c --variants staging/nonmatching/tu_001145F0/func_00114840.c --short
 */
//@ func_00114840 0x114840
//== best
void func_00114840(S114Obj *o, S114Lis *l)
{
    S114Vec t;
    f32 x; f32 z; f32 h; f32 lv; f32 rv;
    f32 d;
    f32 n;
    f32 r;
    f32 g;
    f32 s;
    f32 d0;
    f32 gv;

    s114ApplyMatrix(&t, l, o);
    d0 = s114Sqrt(s114InnerProduct(&t, &t));
    s114ApplyMatrix(&t, l, o);
    z = t.z;
    x = t.x;
    h = s114Sqrt(x * x + z * z);
    if (h == 0.0f) {
        lv = rv = 0.70710677f;
    } else if (o->f40 == 0.0f) {
        x = x / h / 2.0f;
        lv = s114Sqrt(0.5f + x);
        rv = s114Sqrt(0.5f - x);
        if (z < 0.0f) {
            lv = -lv;
        }
    } else if (s114Sqrt(s114InnerProduct(&t, &t)) < o->f40) {
        lv = rv = 0.70710677f;
    } else {
        x = x / h / 2.0f;
        lv = s114Sqrt(0.5f + x);
        rv = s114Sqrt(0.5f - x);
        if (z < 0.0f) {
            lv = -lv;
        }
    }

    d = s114Sqrt(s114InnerProduct(&t, &t));
    r = o->f28 * l->f84;
    n = o->f20;
    g = 0.0f;
    if (r <= 0.0f || d < n) {
        g = 1.0f;
    } else if (o->f44 == 0.0f) {
        if (d > o->f24) {
            d = o->f24;
        }
        g = n / (n + r * (d - n));
    } else if (d >= o->f44) {
        g = 0.0f;
    } else if (d > o->f24 && d < o->f44) {
        g = n / (n + r * (o->f24 - n)) * (o->f44 - d) / (o->f44 - o->f24);
    } else {
        g = n / (n + r * (d - n));
    }
    gv = o->f30 * g;
    o->f34 = lv * gv;
    o->f38 = rv * gv;

    s114SubVector(&t, o, &l->pos);
    s114Normalize(&t, &t);
    d = l->f8C + o->f2C * (l->f88 * s114InnerProduct(&t, &o->vel));
    if (d > 0.0f) {
        d = (l->f8C + o->f2C * (l->f88 * s114InnerProduct(&t, &l->vel))) / d;
    }
    if (d <= 0.0f) {
        o->f3C = 0.0f;
    } else {
        if (d == 0.0f) {
            d = 1.0f;
        }
        o->f3C = d;
    }
}
//== rr_sd
void func_00114840(S114Obj *o, S114Lis *l)
{
    S114Vec t;
    f32 x; f32 z; f32 h; f32 lv; f32 rv;
    f32 d;
    f32 r;
    f32 g;
    f32 s;
    f32 d0;
    f32 gv;

    s114ApplyMatrix(&t, l, o);
    d0 = s114Sqrt(s114InnerProduct(&t, &t));
    s114ApplyMatrix(&t, l, o);
    z = t.z;
    x = t.x;
    h = s114Sqrt(x * x + z * z);
    if (h == 0.0f) {
        lv = rv = 0.70710677f;
    } else if (o->f40 == 0.0f) {
        x = x / h / 2.0f;
        lv = s114Sqrt(0.5f + x);
        rv = s114Sqrt(0.5f - x);
        if (z < 0.0f) {
            lv = -lv;
        }
    } else if (s114Sqrt(s114InnerProduct(&t, &t)) < o->f40) {
        lv = rv = 0.70710677f;
    } else {
        x = x / h / 2.0f;
        lv = s114Sqrt(0.5f + x);
        rv = s114Sqrt(0.5f - x);
        if (z < 0.0f) {
            lv = -lv;
        }
    }

    d = s114Sqrt(s114InnerProduct(&t, &t));
    r = o->f28 * l->f84;
    g = 0.0f;
    if (r <= 0.0f || d < o->f20) {
        g = 1.0f;
    } else if (o->f44 == 0.0f) {
        if (d > o->f24) {
            d = o->f24;
        }
        g = o->f20 / (o->f20 + r * (d - o->f20));
    } else if (d >= o->f44) {
        g = 0.0f;
    } else if (d > o->f24 && d < o->f44) {
        g = o->f20 / (o->f20 + r * (o->f24 - o->f20)) * (o->f44 - d) / (o->f44 - o->f24);
    } else {
        g = o->f20 / (o->f20 + r * (d - o->f20));
    }
    gv = o->f30 * g;
    o->f34 = lv * gv;
    o->f38 = rv * gv;

    s114SubVector(&t, o, &l->pos);
    s114Normalize(&t, &t);
    d = l->f8C + o->f2C * (l->f88 * s114InnerProduct(&t, &o->vel));
    if (d > 0.0f) {
        d = (l->f8C + o->f2C * (l->f88 * s114InnerProduct(&t, &l->vel))) / d;
    }
    if (d <= 0.0f) {
        o->f3C = 0.0f;
    } else {
        if (d == 0.0f) {
            d = 1.0f;
        }
        o->f3C = d;
    }
}
