/* The update of the stage-object class D_00399300: four hit tests along the sides of the object's box.
 * func_003376F0 (0x3376F0, 0x300, tu_00332E20) - MATCH, batch 332 Part H (was 98.9%, batch 142).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00332E20__func_003376F0.c
 * What made it: the id read into a local, then a second pointer to the object (its matrix), then
 * the call. The pointer's copy lies between the load and the argument's move, so a0 is still in
 * use and the load stays in v0. No edit outside the function. */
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
    u16 id = o->f54;
    T33Mat *m = (T33Mat *)o;   /* the object starts with its matrix */
    T33Box *h = func_002081F0(id);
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
    vu0ApplyMatrix(&p1, m, &a);
    vu0ApplyMatrix(&p2, m, &b);
    func_001FAED0(&s, 1);
    a.x = 51.0f + h->hi.x;
    b.x = a.x - 398.0f;
    vu0ApplyMatrix(&p1, m, &a);
    vu0ApplyMatrix(&p2, m, &b);
    func_001FAED0(&s, 1);
    a.x = c.x;
    b.x = c.x;
    a.z = h->lo.z - 51.0f;
    b.z = 398.0f + a.z;
    vu0ApplyMatrix(&p1, m, &a);
    vu0ApplyMatrix(&p2, m, &b);
    func_001FAED0(&s, 1);
    a.z = 51.0f + h->hi.z;
    b.z = a.z - 398.0f;
    vu0ApplyMatrix(&p1, m, &a);
    vu0ApplyMatrix(&p2, m, &b);
    func_001FAED0(&s, 1);
}
