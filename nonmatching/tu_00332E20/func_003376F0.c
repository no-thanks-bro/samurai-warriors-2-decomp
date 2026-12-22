/* func_003376F0 (0x3376F0, 0x300, tu_00332E20) - PARKED, batch 142; best 98.9% (2 bad, 189 / 190), batch 309.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants nonmatching/tu_00332E20/func_003376F0.c
 * The update callback of class D_00399300 (T33R10.fn, time limit 0.2): four hit tests
 * (func_001FAED0) along the four sides of the object's box record (func_002081F0(o->f54): two
 * corners at 0x10 / 0x20), each a segment of 398 units 51 units outside the box, moved by the
 * object matrix; the hit record says radius 50, height 100.
 * Exact: everything but the first argument. Left: the original loads o->f54 into v0 before the
 * jal and copies it into a0 in the delay slot (lhu v0 / jal / daddu a0, v0); ours loads it into a0
 * in the delay slot (one instruction less). The order part was fixed in batch 309 (the order sweep: the
 * stores s.f8 / s.fC after a.w / b.w). func_003379F0 has
 * the same first three instructions. Tried without a change (7 runs): u16 / int / u32 id locals,
 * `o->f54 & 0xFFFF`, an inline returning the id (u16 / int), an inline wrapping the call (int /
 * u16 parameter), a copy `O33 *q = o`, a `void *` parameter, a K&R definition; the pragma
 * sweep (58 forms) moved nothing. What matched on the way: the hit record as a 0x40-byte local
 * (frame 0xE0; types.h's SecHit is 0x30), declaration order s, d, c, a, p1, b, p2, the hit
 * record's stores f10, f8, fC, f0, f4, group 1 in the order y, z, x, group 3 as x before z.
 * batch 309 (one run, no change): the id through h itself, through a u16 / int / long local with a
 * second definition before or after the call, `id = o->f54` as the argument, (s16) / (long) casts;
 * worse: a ternary, a comma expression, a function-pointer cast.
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - a fixed register: ours a0 at
 * +0x20 where the original has v0. */
typedef struct { u8 pad[0x10]; T33Vec lo; T33Vec hi; } T33Box;
//@ func_003376F0 0x3376F0
//== best
void func_003376F0(O33 *o) {
    T33Hit s;
    T33Vec d;
    T33Vec c;
    T33Vec a;
    T33Vec p1;
    T33Vec b;
    T33Vec p2;
    T33Box *h = func_002081F0(o->f54);
    vu0SubVector(&d, &h->hi, &h->lo);
    vu0InterVector(&c, &h->hi, &h->lo, 0.5f);
    s.f10 = 100.0f;
    s.f0 = &p1;
    s.f4 = &p2;
    a.w = 1.0f;
    b.w = 1.0f;
    s.f8 = NULL;
    s.fC = 50.0f;
    a.y = 100.0f + h->lo.y;
    a.z = c.z;
    a.x = h->lo.x - 51.0f;
    b.x = 398.0f + a.x;
    b.y = a.y;
    b.z = c.z;
    vu0ApplyMatrix(&p1, o, &a);
    vu0ApplyMatrix(&p2, o, &b);
    func_001FAED0(&s, 1);
    a.x = 51.0f + h->hi.x;
    b.x = a.x - 398.0f;
    vu0ApplyMatrix(&p1, o, &a);
    vu0ApplyMatrix(&p2, o, &b);
    func_001FAED0(&s, 1);
    a.x = c.x;
    b.x = c.x;
    a.z = h->lo.z - 51.0f;
    b.z = 398.0f + a.z;
    vu0ApplyMatrix(&p1, o, &a);
    vu0ApplyMatrix(&p2, o, &b);
    func_001FAED0(&s, 1);
    a.z = 51.0f + h->hi.z;
    b.z = a.z - 398.0f;
    vu0ApplyMatrix(&p1, o, &a);
    vu0ApplyMatrix(&p2, o, &b);
    func_001FAED0(&s, 1);
}
