/* func_0025D030 (0x25D030, 0x270, tu_0025CDA0) - PARKED, batch 176. best 96.2% (7 bad, 156 / 156; 95.5% until batch 307).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0025CDA0.c --variants nonmatching/tu_0025CDA0/func_0025D030.c
 * Turns character c about its partner's position to heading a (rotates c->f40 about c->f90 by
 * the wrapped angle difference). Exact apart from the FPU colouring of the rotation: the
 * original has x = c->f40.x in $f2 (here $f4), the vu0Micro00 sine s in $f4 (here $f2), the
 * cosine in $f3 (here $f0), dz in $f0 (here $f3). Needed for the rest: `#pragma
 * opt_common_subs off` (85.9% without it; the pragma sweep's only gain), the four early loads
 * in the order pz, px, x, z before the wraps (the perm sweep of 24 orders), the products
 * written `dx * co + dz * s` / `dz * co - dx * s` (mula of s * dz first; `co * dx + ...` gives
 * 94.2%). Declaration-order and dx / dz statement-order variants changed nothing or lost.
 * Batch 175 (2 runs, no gain): x as a later web of `a`, dz of `t` / `d`, all 16 operand orders
 * of the four products.
 * Batch 307: tools/order_sweep.py moved `dx = x - px;` above the first wrap (96.2%; three more seeds from there: no gain).
 * regwhatif: the graph differs - in the original the web of x (f2) also holds dx (`sub.s f2, f2, f6` late). `x -= px`
 * / `z -= pz` for dx / dz with both statement orders and six operand orders (48 versions): 95.5% at best. */
//@ func_0025D030 0x25d030
//== R1_171
#pragma push
#pragma opt_common_subs off
void func_0025D030(Chara *c, f32 a) {
    f32 px, pz, s, d, x, z, t, co, dx, dz;
    d = a - c->f50.y;
    c->m.f58 = wrap_h(a);
    t25c_b9C_0(c, 0);
    a = wrap_h(a);
    c->f50.y = a;
    pz = c->f90.z;
    px = c->f90.x;
    x = c->f40.x;
    z = c->f40.z;
    t = wrap_h(d);
    dx = x - px;
    s = vu0Micro00(t);
    d = wrap_h(d);
    co = vu0Micro10(d);
    dz = z - pz;
    c->f40.x = dx * co + dz * s;
    c->f40.z = dz * co - dx * s;
    c->f40.x += px;
    c->f40.z += pz;
    T25C_GND(c)->pos = &c->f90;
    func_001FA780(T25C_GND(c));
    c->f40.y = T25C_GND(c)->y;
    c->f90.y = c->f40.y + c->f80.y;
    vu0CopyVector(&c->fB0, &c->f90);
    vu0CopyVector(&c->fA0, &c->f40);
}
#pragma pop
