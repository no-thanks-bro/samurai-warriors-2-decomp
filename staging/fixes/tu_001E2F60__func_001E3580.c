/* What it is: a link object's callback - puts its last point on bone 0x15 of the link's model and its first on bone 0x11 of the horse model.
 * func_001E3580 (0x1E3580, 0x270, VU0, tu_001E2F60) - MATCH 154/154, batch 324 Part H (was 84.4%).
 *
 * No edit outside the function; the head adds the .data templates' type and externs and func_001E3290's prototype (it is defined
 * above in the unit or still asm). E2Part is the same line as in func_001E3290's fix file.
 * What matched it: the first bone number in a local declared before the vectors (its constant takes the first slot of the
 * block and shifts the schedule of the three copies), the link read after the vectors, the tables through u16 index inlines. */
typedef struct { u8 pad0[0x14]; u16 f14; } E2Part;
/* a vector copied from its .data template member by member (guide section 6, "Template double copy") */
typedef struct { f32 x, y, z, w; } E2V4u;
typedef union { f32 a[4]; Vec q; E2V4u s; } E2VU;
extern E2VU D_00369060;     /* .data */
extern E2VU D_00369070;     /* .data */
extern E2VU D_00369080;     /* .data */
void func_001E3290(E2Link *l, E2Obj *o);
/* model k's resource index */
static inline u16 e2_f18(u16 k) {
    return E2_SET->f18[k];
}
//@ func_001E3580 0x1e3580
//== fix
void func_001E3580(E2Obj *o) {
    int bone = 0x15;
    E2VU a = D_00369060;
    E2VU b = D_00369070;
    E2VU c = D_00369080;
    E2Link *l = o->f28;
    void *m;
    E2VU *p;
    m = func_0014FBE0(e2_mi(l->fC), bone);
    func_001E3290(l, o);
    if (e2_f18(l->fC) == 0x14) {
        c.q.y = -c.q.y;
    }
    vu0ApplyMatrix(&o->f10[o->f1C - 1], m, &c);
    if (l->f0 == o) {
        p = &b;
    } else {
        p = &a;
    }
    vu0ApplyMatrix(o->f10, func_0014FBE0(e2_mi(((E2Part *)l->f8)->f14), 0x11), p);
}
