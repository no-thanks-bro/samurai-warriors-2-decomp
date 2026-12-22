/* func_0034C1E0 (0x34C1E0, 0x920) -- MATCH against src/tu_0034B300.c (batch 334 Part G; was 59.9%).
   What it is: one camera step by mode (SpbCam fB8): 0 the turn, the length and the at point together, 1 the turn first and the rest once little of it is left, 2 the at point and the length first; the eye = at + the turned direction; 1 while anything moves.
   What made it match: the at point's copy is two copies, a cast one and a member one (`o->a = X.a` of a global
   declared as the vector union); the lerp per component is an inline that takes the goal first; every step is
   `r = step() || r`.
   Outside the function: nothing (D_005F3BC0 = SpbCam.f10 is a new extern of the unit, below); it stays global
   (callers in StatePreBattle and tu_0023C8C0). */
extern T34BVec D_005F3BC0;          /* SpbCam + 0x10 = the at point's goal f10 */
/* a component between a (t = 0) and b (t = 1) */
static inline f32 t34b_lerp(f32 b, f32 a, f32 t)
{
    f32 d = b - a;
    return a + d * t;
}
/* the share of n steps that is left after k */
static inline f32 t34b_left(u32 k, u32 n)
{
    return (f32)(n - k) / (f32)n;
}
/* the at point's step from SpbCam f00 to f10 (f34 of f38); 1 while steps are left */
static inline int t34b_at(T34BVec *o)
{
    if ((u32)D_005F3BB0.f34 > (u32)D_005F3BB0.f38) {
        /* copied twice, each time with loads of its own: the second copy has to be the member's */
        *(T34BV4u *)o = *(T34BV4u *)&D_005F3BC0;
        o->a = D_005F3BC0.a;
        return 0;
    }
    if (D_005F3BB0.f34 == D_005F3BB0.f38) {
        *(T34BV4u *)o = *(T34BV4u *)&D_005F3BC0;
        o->a = D_005F3BC0.a;
    } else {
        f32 t = (f32)(u32)D_005F3BB0.f34 / (f32)(u32)D_005F3BB0.f38;
        o->a.x = t34b_lerp(D_005F3BB0.f10.x, D_005F3BB0.f00.x, t);
        o->a.y = t34b_lerp(D_005F3BB0.f10.y, D_005F3BB0.f00.y, t);
        o->a.z = t34b_lerp(D_005F3BB0.f10.z, D_005F3BB0.f00.z, t);
        o->a.w = t34b_lerp(D_005F3BB0.f10.w, D_005F3BB0.f00.w, t);
    }
    D_005F3BB0.f34++;
    return 1;
}
/* the length's step count (the turn record's f44 of f48); 1 while steps are left */
static inline int t34b_len(void)
{
    if (D_005F3C44[0] >= D_005F3C48[0]) {
        return 0;
    }
    D_005F3C44[0]++;
    return 1;
}
//@ func_0034C1E0 0x34c1e0
//== fix
int func_0034C1E0(void)
{
    SpbObj *o = &D_005F3C70;
    int r = 0;
    T34BVec at;
    QVec d;

    switch (D_005F3BB0.fB8) {
    case 0:
        r = t34b_len() || r;
        r = func_0034B300(T34B_ROT, &d) || r;
        r = func_0034B680(T34B_ROT, &d) || r;
        r = t34b_at(&at) || r;
        o->f1D0 = *(QVec *)&at;
        break;
    case 1:
        r = func_0034B300(T34B_ROT, &d) || r;
        r = func_0034B680(T34B_ROT, &d) || r;
        if (r && !((double)t34b_fabs(D_005F3C30[0] * t34b_left(D_005F3C3C[0], D_005F3C40[0])) <= (double)0.7853982f)) {
            break;
        }
        r = t34b_len() || r;
        r = t34b_at(&at) || r;
        o->f1D0 = *(QVec *)&at;
        break;
    case 2:
        r = t34b_at(&at);
        o->f1D0 = *(QVec *)&at;
        r = t34b_len() || r;
        r = func_0034B300(T34B_ROT, &d) || r;
        if (!r) {
            r = func_0034B680(T34B_ROT, &d) || r;
        }
        break;
    }
    /* through the global, not o: the addresses are the labels' own */
    vu0AddVector(&D_005F3C70.f1C0, &D_005F3C70.f1D0, &d);
    return r;
}
