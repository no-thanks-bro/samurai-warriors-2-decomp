/* func_003379F0 (0x3379F0, 0x310, tu_00332E20) - PARKED, batch 142. 97.9% (4 bad, 191 / 193).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00332E20.c --variants staging/nonmatching/tu_00332E20/func_003379F0.c
 * The update callback of class D_00399308 (T33R10.fn, time limit 0.5): a row of hit tests
 * (func_001FAED0) along the longer horizontal side of the object's box record: the segment is
 * set 101 units outside the box, the step count comes from sqrt(298^2 - (202 + side)^2), the
 * step vector is turned by the object matrix and added to both points before / after each test.
 * Exact: everything but the first argument - the same miss as func_003376F0 (lhu v0, 0x54(a0) /
 * jal / daddu a0, v0; ours `lhu a0` in the delay slot); the one instruction less then drops the
 * alignment nop after the loop (2 more bad lines). In the whole asm/ tree only these two functions
 * have this shape. Tried: an unprototyped call through a cast (jalr), the pragma sweep (58 forms;
 * opt_propagation off / rotateloops off nearly the same, nothing better), and for 0x3376F0 the
 * forms listed there. What matched on the way: `if (d.v[0] >= d.v[2]) { i = 2; j = 0; } else
 * { i = 0; j = 2; }` (the `lt` form 95.9%), the u32 count `(u32)(l / vu0Sqrt(...)) + 1`, the
 * indexed f32 [4] views of the vectors and of the box record. */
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
    T33BoxV *h = func_002081F0(o->f54);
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
    vu0ApplyMatrix(&p1, o, &a);
    vu0ApplyMatrix(&p2, o, &b);
    vu0ApplyMatrix(&st, o, &st);
    for (k = 0; k < n; k++) {
        vu0AddVector(&p2, &p2, &st);
        func_001FAED0(&s, 1);
        vu0AddVector(&p1, &p1, &st);
    }
}
