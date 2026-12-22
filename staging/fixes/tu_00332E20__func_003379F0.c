/* The update of the stage-object class D_00399308: a row of hit tests along the longer side of the object's box.
 * func_003379F0 (0x3379F0, 0x310, tu_00332E20) - MATCH, batch 332 Part H (was 97.9%, batch 142).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00332E20__func_003379F0.c
 * What made it: as func_003376F0 - the id in a local, then the matrix pointer, then the call.
 * No edit outside the function. */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) T33V4;
typedef struct { u8 pad[0x10]; T33V4 lo; T33V4 hi; } T33BoxV;
//@ func_003379F0 0x3379F0
//== best
void func_003379F0(O33 *o) {
    T33Hit s;
    T33V4 d;
    T33V4 c;
    T33V4 a;
    T33V4 p1;
    T33V4 b;
    T33V4 p2;
    T33V4 st;
    u16 id = o->f54;
    T33Mat *m = (T33Mat *)o;   /* the object starts with its matrix */
    T33BoxV *h = func_002081F0(id);
    int i;
    int j;
    u32 n;
    u32 k;
    f32 w;
    f32 l;
    vu0SubVector(&d, &h->hi, &h->lo);
    vu0InterVector(&c, &h->hi, &h->lo, 0.5f);
    s.f8 = NULL;
    s.f0 = &p1;
    s.f4 = &p2;
    s.f10 = 100.0f;
    s.fC = 100.0f;
    if (d.v[0] >= d.v[2]) {
        i = 2;
        j = 0;
    } else {
        i = 0;
        j = 2;
    }
    w = 202.0f + d.v[i];
    l = d.v[j] - 202.0f;
    n = (u32)(l / vu0Sqrt(88804.0f - w * w)) + 1;
    st.v[i] = 0.0f;
    st.v[j] = l / (f32)n;
    st.v[1] = 0.0f;
    st.v[3] = 0.0f;
    a.v[i] = h->lo.v[i] - 101.0f;
    a.v[j] = 101.0f + h->lo.v[j];
    a.v[1] = 0.0f;
    a.v[3] = 1.0f;
    b.v[i] = w + a.v[i];
    b.v[j] = a.v[j];
    b.v[3] = 1.0f;
    b.v[1] = 0.0f;
    vu0ApplyMatrix(&p1, m, &a);
    vu0ApplyMatrix(&p2, m, &b);
    vu0ApplyMatrix(&st, m, &st);
    for (k = 0; k < n; k++) {
        vu0AddVector(&p2, &p2, &st);
        func_001FAED0(&s, 1);
        vu0AddVector(&p1, &p1, &st);
    }
}
