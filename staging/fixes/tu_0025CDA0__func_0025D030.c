/* Turns a character to a heading about its partner's position (its place rotated by the wrapped difference).
 * func_0025D030 (0x25D030, 0x270, tu_0025CDA0) - MATCH, study 330 Part F (was 96.2%).
 * No edit outside the function: the prototype near the top of the unit stays. It is global
 * (callers only in this unit: a static candidate, not tried).
 * What made it match: no `opt_common_subs off` (it hid the right form), the wraps as call arguments,
 * the cosine as the left factor (co * dx + s * dz). */
//@ func_0025D030 0x25d030
//== fix
void func_0025D030(Chara *c, f32 a) {
    f32 d, px, x, z, pz, s, co, dx, dz;
    d = a - c->f50.y;
    c->m.f58 = wrap_h(a);
    t25c_b9C_0(c, 0);
    a = wrap_h(a);
    c->f50.y = a;
    pz = c->f90.z;
    px = c->f90.x;
    x = c->f40.x;
    z = c->f40.z;
    s = vu0Micro00(wrap_h(d));
    co = vu0Micro10(wrap_h(d));
    dx = x - px;
    dz = z - pz;
    c->f40.x = co * dx + s * dz;
    c->f40.z = co * dz - s * dx;
    c->f40.x += px;
    c->f40.z += pz;
    T25C_GND(c)->pos = &c->f90;
    func_001FA780(T25C_GND(c));
    c->f40.y = T25C_GND(c)->y;
    c->f90.y = c->f40.y + c->f80.y;
    vu0CopyVector(&c->fB0, &c->f90);
    vu0CopyVector(&c->fA0, &c->f40);
}
