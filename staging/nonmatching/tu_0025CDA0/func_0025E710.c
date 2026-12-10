/* func_0025E710 (0x25E710, 0x100, tu_0025CDA0) - PARKED, batch 176. 51.6% (57 bad, 62 / 62).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0025CDA0.c --variants staging/nonmatching/tu_0025CDA0/func_0025E710.c
 * Mode 1 start: model on, camera 0 saved to D_005BDC20[0], key D_005BDC00 built. Same
 * instructions; only the save block (the 8 float copies of t25c_save) is scheduled
 * differently: the original never uses $v0 there (temporaries $v1 / $a0..$a3) and computes
 * `addiu a3, s0, 0x40` (&c->f40 for func_0025CDC0) late, after the sixth copy; here $v0 is
 * used and the addiu comes first. The very same save + call matches in func_0025DF00, where a
 * func_00179EC0 call precedes it instead of the func_00147B70 / func_00147D70 pair - so the
 * cause is probably in those two calls (a prototype or return value of func_00147D70?).
 * Tried without effect: locals for the key, camera, model and c, D_0039C564 / s->tend moved,
 * a macro save, an inline around save + call, the pragma sweep (5 versions x 57). */
//@ func_0025E710 0x25e710
//== klocal
void func_0025E710(T25CScene *s) {
    Chara *c = s->p28;
    T25CKey *k = &D_005BDC20[0];
    func_0025DE90(s);
    s->tend = 70.0f;
    func_00147B70(&s->f50);
    func_00147D70((u8 *)s->buf + s->buf->mdl, &s->f50);
    t25c_save(k, &T25C_CAM[0]);
    func_0025CDC0(&D_005BDC00, &T25C_CAM[0], c, &c->f40);
    D_0039C564 = 3;
}
//== camlocal
void func_0025E710(T25CScene *s) {
    Chara *c = s->p28;
    T25CCam *cam = &T25C_CAM[0];
    func_0025DE90(s);
    s->tend = 70.0f;
    func_00147B70(&s->f50);
    func_00147D70((u8 *)s->buf + s->buf->mdl, &s->f50);
    t25c_save(&D_005BDC20[0], cam);
    func_0025CDC0(&D_005BDC00, cam, c, &c->f40);
    D_0039C564 = 3;
}
//== d564first
void func_0025E710(T25CScene *s) {
    Chara *c = s->p28;
    func_0025DE90(s);
    s->tend = 70.0f;
    func_00147B70(&s->f50);
    func_00147D70((u8 *)s->buf + s->buf->mdl, &s->f50);
    t25c_save(&D_005BDC20[0], &T25C_CAM[0]);
    D_0039C564 = 3;
    func_0025CDC0(&D_005BDC00, &T25C_CAM[0], c, &c->f40);
}
//== tendlate
void func_0025E710(T25CScene *s) {
    Chara *c = s->p28;
    MdlObj20 *m = &s->f50;
    func_0025DE90(s);
    s->tend = 70.0f;
    func_00147B70(m);
    func_00147D70((u8 *)s->buf + s->buf->mdl, &s->f50);
    t25c_save(&D_005BDC20[0], &T25C_CAM[0]);
    func_0025CDC0(&D_005BDC00, &T25C_CAM[0], c, &c->f40);
    D_0039C564 = 3;
}
//== posfirst
void func_0025E710(T25CScene *s) {
    Chara *c = s->p28;
    QVec *p;
    func_0025DE90(s);
    s->tend = 70.0f;
    func_00147B70(&s->f50);
    func_00147D70((u8 *)s->buf + s->buf->mdl, &s->f50);
    p = &c->f40;
    t25c_save(&D_005BDC20[0], &T25C_CAM[0]);
    func_0025CDC0(&D_005BDC00, &T25C_CAM[0], c, p);
    D_0039C564 = 3;
}
