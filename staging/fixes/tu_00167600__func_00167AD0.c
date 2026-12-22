/* func_00167AD0 (0x167AD0, 0x1000) - batch 324 Part B: MATCH (was 71.3%).
 * What it is: a character's per-frame matrix update: its matrix (following the grab link) and the model instance's, then for kinds < 0x3C the two weapon slots, the ten effect points and the trails.
 *
 * Matched with #pragma opt_propagation off (without it 98.5%: the flag `hit` of the last but one
 * loop is then not in a3). The `if (0)` in the weapon loop is needed (86.5% without it).
 * func_0014D760 is declared again inside the function with a u8 flag: the head's (void *, int)
 * loads a0 before a1 (99.8%). `atk` is set after `m`; the three blade loops have a counter each.
 * The unit's head has everything else the function needs (since batch 201).
 * By hand: the unit's head comment (29 of 30 in C, only func_00168AD0 left).
 * Stays global: MotionManager.c and tu_00161620.c call it. */
/* the hit of t is active at frame f (tu_00151020.c act_in) */
static inline int t167_act_in(Atk *t, f32 f) {
    if (t && (int)t->f05 <= f && !((int)t->f06 < f)) {
        return 1;
    }
    return 0;
}

/* kinds 0x30..0x37 / 0x14..0x1B, as compares */
static inline int t167_k30(int k) {
    if (k == 0x30 || k == 0x31 || k == 0x32 || k == 0x33 || k == 0x34 || k == 0x35 || k == 0x36 || k == 0x37) {
        return 1;
    }
    return 0;
}
static inline int t167_k14(int k) {
    if (k == 0x14 || k == 0x15 || k == 0x16 || k == 0x17 || k == 0x18 || k == 0x19 || k == 0x1A || k == 0x1B) {
        return 1;
    }
    return 0;
}

/* o's model is drawn (not hidden by the side / frame parity) */
static inline int t167_show(Chara *o) {
    int fr;

    if (o->f118 == 0x3C) {
        return 1;
    }
    fr = D_0039C4C8;
    if (o->f14E % 2 == (fr & 1) && o->f181 > 1 && (o->m.f30->f18 & 0x20101)) {
        return 0;
    }
    return 1;
}

/* o's model instance is shown (its f214) */
static inline int t167_mdl_on(Chara *o) {
    if (o->f11C != 0 && ((T167Inst *)o->f11C)->f214 > 0.0f) {
        return 1;
    }
    return 0;
}

/* the model instance's link to the holder's model (its bone b) */
static inline void t167_link(T167Inst *p, int h, u8 b) {
    p->f1FC = h;
    p->f201 = b;
}

/* the attack a leaves blade trails */
static inline int t167_atk_on(Atk *a) {
    return a != NULL && (a->f2C & 0x2000000);
}

/* light weapon w's blades (b4C_5 / b4C_6 when they were not lit) */
#define T167_LIT(w) \
    if (!(w)->b4C_1) { \
        (w)->b4C_5 = 1; \
        (w)->b4C_6 = 1; \
    } \
    (w)->b4C_1 = 1

//@ func_00167AD0 0x167ad0
//== fix
#pragma push
#pragma opt_propagation off
void func_00167AD0(Chara *o)
{
    void func_0014D760(void *p, u8 flag);   /* the unit's head says int: a0 is then loaded first */
    f32 fac;
    QVec v;
    QVec mat[4];
    int on0;
    void *mi;
    int i;
    T167Wpn *w;
    int on1;
    T167Fx *e;
    int on;
    Mov *m;
    Atk *atk;
    f32 spd;
    int ka;
    int kb;
    int kc;
    void *mj;
    int up;
    int act;
    int hit;
    int part;
    T167ChW *cw;

    m = &o->m;
    atk = m->f30->f14;
    if (o->m.f30->f18 & 0x8000000) {
        vu0CopyVector(&o->f40, &m->fA8->f40);
        vu0CopyVector(&o->f50, &m->fA8->f50);
    } else if (t167_held(o)) {
        vu0ApplyMatrix(&o->f40, func_00169350(m->fA4, m->f95), (QVec *)0x70000030);
        vu0DivVector(&o->f40, &o->f40, o->f40.w);
        vu0CopyVector(&o->f50, &m->fA4->f50);
    }
    if (!o->b19C_7 && (o->f1BA <= 3u || o->f118 >= 0x3C)) {
        vu0Micro50(o, &o->f50, &o->f40);
    } else {
        vu0Micro50(o, &o->f50, &o->f40);
        vu0UnitMatrix(mat);
        mat[0].x = o->f60.x;
        mat[1].y = o->f60.y;
        mat[2].z = o->f60.z;
        vu0MulMatrix(o, o, mat);
    }
    if (o->m.f30->f18 & 0x8000000) {
        vu0UnitMatrix(((T167Inst *)o->f11C)->m1A0);
        t167_link((T167Inst *)o->f11C, m->fA8->f11C, m->f94);
    } else if (t167_held(o)) {
        vu0UnitMatrix(((T167Inst *)o->f11C)->m1A0);
        t167_link((T167Inst *)o->f11C, m->fA4->f11C, m->f95);
    } else {
        vu0CopyMatrix(((T167Inst *)o->f11C)->m1A0, o);
        t167_link((T167Inst *)o->f11C, 0, 0);
    }
    ((T167Inst *)o->f11C)->b20C_4 = o->b19C_0;
    if (t167_show(o)) {
        func_0014D760((void *)o->f11C, o->f155);
    } else {
        func_0014D780((void *)o->f11C);
    }
    if (o->f118 < 0x3C) {
        spd = func_0016B100(o);
        w = T167W(o);
        if (o->f148 & 1) {
            on0 = 1;
        } else {
            on0 = 0;
        }
        if (o->f148 & 2) {
            on1 = 1;
        } else {
            on1 = 0;
        }
        for (i = 0; i < 2; i++, w++) {
            if (w->b4C_0) {
                if (w->b4C_2 && (mi = w->f44) != NULL) {
                    func_0014DD70(mi, w->f60, w->f64);
                    if (t167_mdl_on(o)) {
                        func_0014E750(mi);
                    }
                    func_0014DA90(mi);
                    func_0014D760(mi, 3);
                }
                if (!w->b4C_4) {
                    if (w->b4C_3) {
                        if (!w->b4C_1 && (on0 | on1)) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = on0 | on1;
                        w->r50[0]->b60_1 = on0;
                        for (ka = 0; ka < 2; ka++) {
                            if (w->r58[ka] != NULL) {
                                w->r58[ka]->b60_1 = on0;
                            }
                        }
                        w->r50[1]->b60_1 = on1;
                    } else if (o->f148 & (1 << i)) {
                        T167_LIT(w);
                        w->r50[0]->b60_1 = 1;
                        for (kb = 0; kb < 2; kb++) {
                            if (w->r58[kb] != NULL) {
                                w->r58[kb]->b60_1 = 1;
                            }
                        }
                    } else {
                        w->b4C_1 = 0;
                        w->r50[0]->b60_1 = 0;
                        for (kc = 0; kc < 2; kc++) {
                            if (w->r58[kc] != NULL) {
                                w->r58[kc]->b60_1 = 0;
                            }
                        }
                    }
                    if (func_0016B040(o, &fac)) {
                        up = o->m.f30->f14 != NULL;
                        func_0016DCC0(w, func_0014FBE0((void *)o->f11C, w->f49), o->f184, o->b19C_0, up, fac, spd);
                    } else {
                        f32 one;    /* its own local, set after the call: loaded before o->b19C_0 */
                        void *mt;

                        up = o->m.f30->f14 != NULL;
                        mt = func_0014FBE0((void *)o->f11C, w->f49);
                        one = 1.0f;
                        func_0016DCC0(w, mt, o->f184, o->b19C_0, up, one, spd);
                    }
                }
                if (t167_k30(w->f48)) {
                    act = t167_act_in(o->m.f30->f14, o->m.f3C);
                    if (act && (on0 || on1) && (o->m.f30->f1C & 0x2000)) {
                        T167_LIT(w);
                        mj = func_00169350(o, 0x12);
                        func_0016F120(w, 1, mj, func_00169350(o, 0x14), 1);
                    } else if (act && (o->m.f30->f1C & 0x1000)) {
                        T167_LIT(w);
                        mj = func_00169350(o, 0x13);
                        func_0016F120(w, 1, mj, func_00169350(o, 0x15), 0);
                    } else {
                        func_0016F120(w, 0, NULL, NULL, 1);
                    }
                }
                /* &T167W(o)[i], in two steps for the operand order of the sum */
                part = i * 0x70;
                part += (int)o;
                if (t167_k14(((T167ChW *)part)->w[0].f48)) {
                    if (t167_act_in(o->m.f30->f14, o->m.f3C) && on1 && (o->m.f30->f1C & 0x3000)) {
                        T167_LIT(w);
                        mj = func_00169350(o, 0x15);
                        func_0016F540(&T167W(o)[i], 1, mj, func_00169350(o, 0x14));
                    } else {
                        func_0016F540(w, 0, NULL, NULL);
                    }
                }
                /* removed late by the compiler: this loop's code then counts as straight code (the
                   registers, no padding before its labels) */
                if (0) {
                    func_0014E750(w->f44);
                }
            }
        }
        e = T167FX(o);
        for (i = 2; i < 12; i++, e++) {
            if (o->f148 & (1 << i)) {
                part = D_00363010[i];
                vu0CopyVector(&e->f10, &e->f00);
                vu0ApplyMatrix(&v, func_00169350(o, part), (QVec *)0x70000030);
                vu0DivVector(&e->f00, &v, v.w);
                if (!e->b24_0) {
                    vu0CopyVector(&e->f10, &e->f00);
                }
                e->b24_0 = 1;
            } else {
                e->b24_0 = 0;
            }
        }
        if ((o->f181 == 0 || o->b19E_5) && (o->f14E < 2 || func_00211A50() || o->b19E_5)) {
            on = 0;
            if (t167_atk_on(atk) && m->f3C <= (int)atk->f06) {
                on = 1;
            }
            for (i = 0; i < 2; i++) {
                if (T167W(o)[i].b4C_0 && !T167W(o)[i].b4C_4) {
                    hit = atk != NULL ? atk->f12 & (1 << i) : 0;
                    part = atk != NULL ? atk->f12 : 0;
                    cw = (T167ChW *)((u8 *)o + i * 0x70);
                    up = m->f3C <= 1.0f;
                    func_001676C0(o->f14E, cw->w, on, hit, spd, up, part);
                }
            }
            for (i = 0; i < 10; i++) {
                hit = atk != NULL ? atk->f12 & (1 << (i + 2)) : 0;
                if (!on) {
                    hit = 0;
                }
                func_001679C0(o, &T167FX(o)[i], (u8)i, T167FX(o)[i].b24_0 && hit, o->b19C_0);
            }
            for (i = 0; i < 2; i++) {
                T167W(o)[i].b4D_0 = o->b19E_5;
            }
        }
    }
    o->b19C_0 = 0;
}
#pragma pop
