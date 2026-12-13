/* func_00167AD0 (tu_00167600, 0x167AD0, 0x1000) - PARKED (batch 201): m_twice 338 bad of 1022,
 * 71.3% (comp 1037); m_once (the likely source shape) 386 bad, 69.7% (comp 1040); 12 runs (a
 * gen_variants template; the chosen parts are written out below).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00167600.c --variants nonmatching/tu_00167600/func_00167AD0.c --diff
 * A character's per-frame matrix update: follow the grab link (f40 / f50 from the holder or the
 * held), the matrix from f50 / f40 (vu0Micro50) and the scale f60, the model instance's matrix
 * and holder link (T167Inst 0x1A0 / 0x1FC / 0x201), its draw flag (func_0014D760 / 780), then
 * for kinds < 0x3C the two weapon slots (Chara + 0x290: model animation, the lit bits of the
 * blades, func_0016DCC0, the kinds 0x30..0x37 / 0x14..0x1B effects func_0016F120 / 540), the
 * ten effect points (Chara + 0x450, part D_00363010[i]), and the blade / effect trails
 * (func_001676C0 / func_001679C0).
 * Exact (the whole structure; every block's instructions are right up to registers): the enum
 * counter for every loop (all entered with `b test`, o->w[i] recomputed - T167Idx), the weapon
 * pointer w stepped beside the enum i, the kind tests as `if (k == 0x30 || ... ) return 1;
 * return 0;` inlines (a `return a || b ...` value and a u8 parameter merge the chain into one
 * range test `addiu -0x30; sltiu 8`; a switch gives a beq tree), the model instance's two link
 * stores through an inline t167_link(p, h, b) (written in place the second store reloads
 * o->f11C and the bone byte comes after the first store), D_0039C4C8 read into a local before
 * the `% 2` (t167_show; else its load comes after the modulo), `o->f181 > 1` (slti at),
 * `o->f1BA <= 3u` (sltiu at), the 0x214 test and act_in as `if (..) return 1; return 0;`,
 * D_00363010[i] read into an int local before the copy (else lbu of the low byte), the f06
 * compare `<= (int)atk->f06` (else the u32 -> float sequence), Atk.f12 (types.h, batch 201).
 * Left: (1) the s-registers: the original o s0, atk s1, m (= &o->m) s2, on1 / e / on s3, w s4,
 * i s5, mi s6, on0 s7. Ours (m_once): m s7 and the five loop locals one lower (on0 s6, mi s5,
 * i s4, w s3, on1 s2) - the five follow their declaration order, but m is coloured last
 * whatever its declaration place or form (initialiser, inline, cast, defined in each arm, before
 * atk, via an inner block; on0 / on1 as if / ternary). Defined twice (m_twice: again before the
 * trail block) its first web gets s2 and the top block matches, but the weapon loop then has s2
 * free (s7 unused, frame 0xF0). An open "how is m real with one web" question - the source
 * may differ around m / atk (an inline taking Mov *, a reused pointer variable).
 * (2) func_0014D760((void *)o->f11C, o->f155): the original loads a1 first, a0 in the jal delay
 * slot - try an int first parameter (batch 87: a pointer through a cast is evaluated first).
 * (3) the temps of the blade-bit loops (k a2 / v0 / a2 in the original's three loops, ours v1),
 * the stack (mat 0xA0, v 0xE0, fac 0xFC: follows once the frame is 0x100) and a few padding
 * nops follow from (1) / (2) or are open.
 * The unit's head has everything the function needs since batch 201 (T167Wpn bits, T167Fx,
 * T167ChW / T167W / T167FX, T167Inst, the callee prototypes, the forward static declarations of
 * func_0016B040 / func_0016B100, t167_held moved up; func_00167600 / func_001676C0 take the
 * side byte `int side`, not a Chara *).
 */
//@ func_00167AD0 0x167AD0
//== m_twice
/* every loop of func_00167AD0 has an enum counter: entered with `b test`, no strength reduction */
typedef enum { T167_I0 } T167Idx;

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

static inline Mov *t167_mov(Chara *o) {
    return &o->m;
}

static inline int t167_atk_on(Atk *a) {
    return a != NULL && (a->f2C & 0x2000000);
}

void func_00167AD0(Chara *o)
{
    f32 fac;
    QVec v;
    QVec mat[4];
    int on0;
    void *mi;
    T167Idx i;
    T167Wpn *w;
    int on1;
    T167Fx *e;
    int on;
    Mov *m;
    Atk *atk;
    f32 spd;
    T167Idx k;
    void *mj;
    int up;
    int act;
    int hit;
    int part;
    atk = o->m.f30->f14;
    m = &o->m;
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
        }        for (i = 0; i < 2; i++, w++) {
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
                        for (k = 0; k < 2; k++) {
                            if (w->r58[k] != NULL) {
                                w->r58[k]->b60_1 = on0;
                            }
                        }
                        w->r50[1]->b60_1 = on1;
                    } else if (o->f148 & (1 << i)) {
                        if (!w->b4C_1) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = 1;
                        w->r50[0]->b60_1 = 1;
                        for (k = 0; k < 2; k++) {
                            if (w->r58[k] != NULL) {
                                w->r58[k]->b60_1 = 1;
                            }
                        }
                    } else {
                        w->b4C_1 = 0;
                        w->r50[0]->b60_1 = 0;
                        for (k = 0; k < 2; k++) {
                            if (w->r58[k] != NULL) {
                                w->r58[k]->b60_1 = 0;
                            }
                        }
                    }
                    if (func_0016B040(o, &fac)) {
                        up = o->m.f30->f14 != NULL;
                        func_0016DCC0(w, func_0014FBE0((void *)o->f11C, w->f49), o->f184, o->b19C_0, up, fac, spd);
                    } else {
                        up = o->m.f30->f14 != NULL;
                        func_0016DCC0(w, func_0014FBE0((void *)o->f11C, w->f49), o->f184, o->b19C_0, up, 1.0f, spd);
                    }
                }
                if (t167_k30(w->f48)) {
                    act = t167_act_in(o->m.f30->f14, o->m.f3C);
                    if (act && (on0 || on1) && (o->m.f30->f1C & 0x2000)) {
                        if (!w->b4C_1) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = 1;
                        mi = func_00169350(o, 0x12);
                        func_0016F120(w, 1, mi, func_00169350(o, 0x14), 1);
                    } else if (act && (o->m.f30->f1C & 0x1000)) {
                        if (!w->b4C_1) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = 1;
                        mi = func_00169350(o, 0x13);
                        func_0016F120(w, 1, mi, func_00169350(o, 0x15), 0);
                    } else {
                        func_0016F120(w, 0, NULL, NULL, 1);
                    }
                }
                if (t167_k14(T167W(o)[i].f48)) {
                    if (t167_act_in(o->m.f30->f14, o->m.f3C) && on1 && (o->m.f30->f1C & 0x3000)) {
                        if (!w->b4C_1) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = 1;
                        mi = func_00169350(o, 0x15);
                        func_0016F540(&T167W(o)[i], 1, mi, func_00169350(o, 0x14));
                    } else {
                        func_0016F540(w, 0, NULL, NULL);
                    }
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
            m = &o->m;            on = 0;
            if (t167_atk_on(atk) && m->f3C <= (int)atk->f06) {
                on = 1;
            }
            for (i = 0; i < 2; i++) {
                if (T167W(o)[i].b4C_0 && !T167W(o)[i].b4C_4) {
                    func_001676C0(o->f14E, &T167W(o)[i], on, atk != NULL ? atk->f12 & (1 << i) : 0,
                                  spd, m->f3C <= 1.0f, atk != NULL ? atk->f12 : 0);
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
//== m_once
/* every loop of func_00167AD0 has an enum counter: entered with `b test`, no strength reduction */
typedef enum { T167_I0 } T167Idx;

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

static inline Mov *t167_mov(Chara *o) {
    return &o->m;
}

static inline int t167_atk_on(Atk *a) {
    return a != NULL && (a->f2C & 0x2000000);
}

void func_00167AD0(Chara *o)
{
    f32 fac;
    QVec v;
    QVec mat[4];
    int on0;
    void *mi;
    T167Idx i;
    T167Wpn *w;
    int on1;
    T167Fx *e;
    int on;
    Mov *m;
    Atk *atk;
    f32 spd;
    T167Idx k;
    void *mj;
    int up;
    int act;
    int hit;
    int part;
    atk = o->m.f30->f14;
    m = &o->m;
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
        }        for (i = 0; i < 2; i++, w++) {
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
                        for (k = 0; k < 2; k++) {
                            if (w->r58[k] != NULL) {
                                w->r58[k]->b60_1 = on0;
                            }
                        }
                        w->r50[1]->b60_1 = on1;
                    } else if (o->f148 & (1 << i)) {
                        if (!w->b4C_1) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = 1;
                        w->r50[0]->b60_1 = 1;
                        for (k = 0; k < 2; k++) {
                            if (w->r58[k] != NULL) {
                                w->r58[k]->b60_1 = 1;
                            }
                        }
                    } else {
                        w->b4C_1 = 0;
                        w->r50[0]->b60_1 = 0;
                        for (k = 0; k < 2; k++) {
                            if (w->r58[k] != NULL) {
                                w->r58[k]->b60_1 = 0;
                            }
                        }
                    }
                    if (func_0016B040(o, &fac)) {
                        up = o->m.f30->f14 != NULL;
                        func_0016DCC0(w, func_0014FBE0((void *)o->f11C, w->f49), o->f184, o->b19C_0, up, fac, spd);
                    } else {
                        up = o->m.f30->f14 != NULL;
                        func_0016DCC0(w, func_0014FBE0((void *)o->f11C, w->f49), o->f184, o->b19C_0, up, 1.0f, spd);
                    }
                }
                if (t167_k30(w->f48)) {
                    act = t167_act_in(o->m.f30->f14, o->m.f3C);
                    if (act && (on0 || on1) && (o->m.f30->f1C & 0x2000)) {
                        if (!w->b4C_1) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = 1;
                        mi = func_00169350(o, 0x12);
                        func_0016F120(w, 1, mi, func_00169350(o, 0x14), 1);
                    } else if (act && (o->m.f30->f1C & 0x1000)) {
                        if (!w->b4C_1) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = 1;
                        mi = func_00169350(o, 0x13);
                        func_0016F120(w, 1, mi, func_00169350(o, 0x15), 0);
                    } else {
                        func_0016F120(w, 0, NULL, NULL, 1);
                    }
                }
                if (t167_k14(T167W(o)[i].f48)) {
                    if (t167_act_in(o->m.f30->f14, o->m.f3C) && on1 && (o->m.f30->f1C & 0x3000)) {
                        if (!w->b4C_1) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = 1;
                        mi = func_00169350(o, 0x15);
                        func_0016F540(&T167W(o)[i], 1, mi, func_00169350(o, 0x14));
                    } else {
                        func_0016F540(w, 0, NULL, NULL);
                    }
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
                    func_001676C0(o->f14E, &T167W(o)[i], on, atk != NULL ? atk->f12 & (1 << i) : 0,
                                  spd, m->f3C <= 1.0f, atk != NULL ? atk->f12 : 0);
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
