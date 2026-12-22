/* func_00114840 - MATCH (batch 330 Part I; was 93.7%).
 * What it is: computes a sound object's left / right gains (pan and distance roll-off) and its Doppler pitch factor for a listener.
 * What made it match: the sum of the squares in a local of its own before the root (the 0.0f is set up after the root);
 * `n` (the distance of full volume) assigned inside the condition, after `r <= 0.0f ||`; the declaration order d, n, g, r.
 * Edits outside the function: none. No data range. Stays global.
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001145F0__func_00114840.c
 */
//@ func_00114840 0x114840
//== fix
void func_00114840(S114Obj *o, S114Lis *l)
{
    S114Vec t;
    f32 x;
    f32 z;
    f32 h;
    f32 lv;
    f32 rv;
    f32 d;
    f32 n;
    f32 g;
    f32 r;
    f32 q;
    f32 gv;
    f32 d0;

    s114ApplyMatrix(&t, l, o);
    d0 = s114Sqrt(s114InnerProduct(&t, &t));    /* never used */
    s114ApplyMatrix(&t, l, o);
    z = t.z;
    x = t.x;
    q = x * x + z * z;
    h = s114Sqrt(q);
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
    if (r <= 0.0f || d < (n = o->f20)) {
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
