/* What it is: pushes the vectors of object o away from the segment between two bones of its link's model, to 17.4 where they are closer (the point 0x700000C0 of the scratchpad is the reference).
 * func_001E3290 (0x1E3290, 0x2F0, VU0, tu_001E2F60) - MATCH 188/188, batch 324 Part G (was 94.7%). Its only caller is func_001E3580 of the unit (still asm).
 *
 * No edit outside the function.
 * What matched it: the loop reaches the work vector t only through a pointer local set at the top of the loop body, before v
 * (set inside the first call's argument list, `tp = &t`, it does nothing). */
typedef struct { u8 pad0[0x14]; u16 f14; } E2Part;
//@ func_001E3290 0x1e3290
//== fix
void func_001E3290(E2Link *l, E2Obj *o) {
    E2Mi *m;
    QVec a;
    QVec b;
    QVec d;
    QVec t;
    QVec u;
    int i;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    a.w = 1.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    b.w = 1.0f;
    {
        u16 k = ((E2Part *)l->f8)->f14;
        m = E2_SET->f00[k];
    }
    vu0ApplyMatrix(&a, func_0014FBE0(m, 0x11), &a);
    vu0ApplyMatrix(&b, func_0014FBE0(m, 0x10), &b);
    vu0SubVector(&d, &b, &a);
    vu0AddVector(&b, &b, &d);
    vu0ScaleVector(&d, &d, 2.0f);
    for (i = 0; i < o->f1C; i++) {
        QVec *tp = &t;
        QVec *v = &o->f10[i];
        f32 r;
        f32 n;
        vu0SubVector(tp, v, &a);
        r = vu0InnerProduct(tp, &d);
        n = vu0InnerProduct(&d, &d);
        r = r / n;
        if (0.0f < r && r < 1.0f) {
            vu0ScaleVector(tp, &d, r);
            vu0AddVector(tp, tp, &a);
            vu0SubVector(&u, v, tp);
            if (vu0Distance(&u, (void *)0x700000C0) < 17.4f) {
                vu0Normalize(&u, &u);
                vu0ScaleVector(&u, &u, 17.4f);
                vu0AddVector(v, &u, tp);
            }
        }
    }
}
