/* The body against the ground: the impact effect when it comes in, then the push out of the ground (1 = it touched).
   func_00301530 (tu_00300360, 0x230): MATCH, study 328 Part D (was 92.0%).
   What did it: the depth below the ground as its own local (push = d - dep, not d -= dep) and vn, e declared first
   (one float value more across dep makes it "stuck" in the colouring: docs/notes/batch328.md, Part D).
   No other edit. */
//@ func_00301530 0x301530
//== fix
int func_00301530(T305Phys *c, QVec *n, f32 dt)
{
    T305Gnd g;
    QVec p;
    QVec r;
    QVec pl;
    QVec u;
    QVec w;
    QVec s;
    f32 vn;
    f32 e;
    f32 dep;
    f32 d;
    f32 push;

    g.pos = c->pos;
    func_001FA780(&g);
    vu0CopyVector(&p, c->pos);
    vu0CopyVector(&pl, &g.nrm);
    p.y = g.hit.x;
    pl.w = vu0InnerProduct(&p, &g.nrm);
    dep = ((T301Contact)c->fn[3])(c, &pl, &r);
    p.y = g.hit.y;
    d = vu0InnerProduct(&p, &g.nrm) - pl.w;
    if (dep <= d) {
        func_00300B40((Mat *)c->pos, &r, &u);
        vn = vu0InnerProduct(&u, &g.nrm);
        if (d < dep - vn) {
            push = d - dep;
            e = vn * (vn * func_00300C80(c));
            vu0ScaleVector(&w, &g.nrm, push);
            vu0AddVector(&w, &r, &w);
            vu0AddVector(&w, c->pos, &w);
            func_003003E0(g.f04, &w, e * c->f124);
        }
    }
    if (dep < 0.0f) {
        func_00300F80(c, &r, &g.nrm, dt);
        vu0ScaleVector(&s, &g.nrm, -dep);
        vu0AddVector(c->pos, c->pos, &s);
        if (n != NULL) {
            vu0CopyVector(n, &g.nrm);
        }
        return 1;
    }
    return 0;
}
