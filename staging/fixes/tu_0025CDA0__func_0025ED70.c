/* What it is: mode 2 start: cameras 0 and 1 saved, the two characters' headings kept, both moving elements begun.
 * func_0025ED70 (0x25ED70, 0x240, tu_0025CDA0) - MATCH, study 330 Part F (was 58.0%).
 * No edit outside the function (the two inlines below go in with it).
 * What made it match: the second save is no loop but two inline calls that take the camera's index: camera 0's
 * elements addressed in the argument list (folded into %lo), camera 1's through pointer locals (base registers). */
/* save camera i (its elements as arguments / through pointer locals: the two give other code) */
static inline void t25c_save_n(int i) {
    t25c_save(&D_005BDC20[i], &T25C_CAM[i]);
}
static inline void t25c_save_p(int i) {
    T25CCam *c = &T25C_CAM[i];
    T25CKey *k = &D_005BDC20[i];
    t25c_save(k, c);
}
//@ func_0025ED70 0x25ed70
//== fix
void func_0025ED70(T25CScene *s) {
    func_0025DE90(s);
    func_0034B2C0();
    t25c_save(&D_005BDC20[0], &T25C_CAM[0]);
    s->tend = 500.0f;
    s->f20 = 8;
    func_00179EC0((MmCam *)func_0025CDA0(0));
    func_00179EC0((MmCam *)func_0025CDA0(1));
    t25c_save_n(0);
    t25c_save_p(1);
    s->f34 = s->p28->f50.y;
    s->f38 = s->p2C->f50.y;
    s->f3C = 0;
    s->f40 = 0;
    s->f04 = 0;
    /* the index read back from s->f04 right after its store */
    func_00217AE0(&s->e[0], &D_0036C750[s->f04], D_0036C790[s->f04]);
    s->f04 = 1;
    func_00217AE0(&s->e[1], &D_0036C750[s->f04], D_0036C790[s->f04]);
    D_0039C564 = 1;
}
