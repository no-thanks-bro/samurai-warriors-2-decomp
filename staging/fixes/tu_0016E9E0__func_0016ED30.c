/* What it is: the textured glow quad between two points, STQ + RGBAQ + XYZ per corner, nothing when a corner is outside the clip volume.
 *
 * func_0016ED30 (0x16ED30, 0x3A0, tu_0016E9E0) - MATCH (232/232), study 334 Part J. Was 88.9%.
 *  - the corner's twelve words are plain p[0..11] with one p += 12 (the parked file's helper chained p);
 *  - the second loop reaches the work vector through a pointer local set at the top of the body
 *    (Vec *o = &d;) in every call: its address is then numbered before the camera load (regwhatif).
 * No edit outside the function.
 */
//@ func_0016ED30 0x16ed30
//== fix
u32 *func_0016ED30(u32 *p, Vec *a, Vec *b, u8 r, u8 g, u8 bl, u8 al) {
    Vec v[4];
    Vec n;
    Vec d;
    int iv[4];
    int i;
    T16ECam *cam;
    vu0SubVector(&d, b, a);
    cam = D_0039C4C0;
    {
        Vec *e = &cam->eye;
        vu0SubVector(&n, &cam->at, e);
    }
    vu0OuterProduct(&n, &n, &d);
    vu0Normalize(&n, &n);
    vu0CopyVector(&v[0], a);
    vu0CopyVector(&v[1], a);
    vu0CopyVector(&v[2], b);
    vu0CopyVector(&v[3], b);
    vu0ScaleVector(&d, &n, 1.0f);
    vu0AddVector(&v[0], &v[0], &d);
    vu0AddVector(&v[2], &v[2], &d);
    vu0ScaleVector(&d, &n, -1.0f);
    vu0AddVector(&v[1], &v[1], &d);
    vu0AddVector(&v[3], &v[3], &d);
    for (i = 0; i < 4; i++) {
        vu0ApplyMatrix(&d, &cam->mC0, &v[i]);
        if (t16e_out(&d)) {
            return p;
        }
    }
    p = t16e_w2(p, 0x1000000D, 0);
    p = t16e_w2(p, 0x13000000, 0x5000000D);
    p = t16e_d2(p, 0x302E400000008004, 0x412);
    for (i = 0; i < 4; i++) {
        f32 q;
        f32 s;
        f32 t;
        Vec *o = &d;
        vu0ApplyMatrix(o, &D_0039C4C0->m100, &v[i]);
        vu0DivVector(o, o, o->w);
        q = 1.0f / o->w;
        vu0ScaleVector(o, o, q);
        vu0FTOI4Vector(iv, o);
        s = q * D_00363040[i].x;
        t = q * D_00363040[i].y;
        p[0] = *(u32 *)&s;
        p[1] = *(u32 *)&t;
        p[2] = *(u32 *)&q;
        p[3] = 0;
        p[4] = r;
        p[5] = g;
        p[6] = bl;
        p[7] = al;
        p[8] = iv[0];
        p[9] = iv[1];
        p[10] = iv[2];
        p[11] = 0;
        p += 12;
    }
    return p;
}
