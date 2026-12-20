/* Fix file (study 298 Part A): func_0015DF70 (tu_00151020, 0x15DF70, 0xA60) MATCHES, written
 * fresh from the asm (never tried before).
 * Unit: src/tu_00151020.c; function: func_0015DF70 (replaces its INCLUDE_ASM line; no parked
 * file). Global: its only caller func_0015EE50 is asm.
 * Edits outside the function: none - the head below (three Mov / Act pad fields as macros, a
 * weapon-slot view, D_0039BF68, four inlines) goes above the function. A cleaner later header
 * step could name the pads in include/types.h (Mov +0x40 int, +0x5C f32, +0x70 Act *, +0x74 f32;
 * Act +0x04 u16) - the function matches with real fields too, but tu_001D5740.c (mv->pad5C)
 * and tu_0024C7F0.c (T24C_F40) read the same pads and would have to move with them.
 * What the function is: the per-frame motion clock of a character (dt = the frame step times
 * Mov f54): the model blend timer (Chara.f11C + 0x210, both weapon models with it) counts
 * down; while no blend runs, the action frame Mov f3C advances, loops (Act f1C bit 0x40: at
 * most 4 times, then the next action Act f04), ends (f118 0x3C: a queued action or a random
 * one of 0 / 1 / 2) or holds; the weapon slots' own frames advance; the overlay action Mov f70
 * (frame f74) advances and chains; a rider's frame follows its horse (action 7 / 0x13).
 * What made it match (12 compile runs, 80.5% -> MATCH):
 *  - dt is the parameter itself (`dt *= mv->f54`: the `mov.s f20, f12` before the mul);
 *  - the model pointer read into a local before the action pointer (`m = MDL(o); a =
 *    o->m.f30; if (m) s = &m->s210;`): the original's lw 0x11C before lw 0x210;
 *  - Act +0x04 as `*(u16 *)&a->pad02[2]` (a cast struct view `((V *)a)->f04` keeps a + 4 in
 *    s4 across the calls; the same holds for a cast view of Mov);
 *  - the third frame count reads the motion set and its table before the action
 *    (mot_last_cur: `lw t1, 0x110` before the Atk test, `lw t0, 8(t1)` in its delay slot);
 *  - the slot index form `(WSlot *)(o->pad290 + idx * 0x70)` (addu s2, v1 - o first);
 *  - the blend stores in source order f0, f4, then the bit (the lb of 0x9C reuses s's a2);
 *  - the two f74 compares through one block-local `f32 fl` (`fl = lim; if (fl <= f74)`):
 *    with `(f32)lim <= *(f32 *)&mv->pad70[4]` MWCC emits the deref before the conversion and
 *    the two floats swap f0 / f1 (with a real field it does not; two separate block locals
 *    leave one compare swapped).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00151020__func_0015DF70.c
 */
/* Mov fields include/types.h leaves in pads: +0x40 the loop count, +0x5C a clock, +0x70 /
   +0x74 the overlay action and its frame; Act +0x04 the action that follows (0xFFFF = none).
   Written as derefs of the pads: a cast struct view keeps the field's address in a register. */
#define MV_LOOPS(mv) (*(int *)(mv)->pad40)
#define MV_T5C(mv) (*(f32 *)(mv)->pad5C)
#define MV_SUB(mv) (*(Act **)&(mv)->pad70[0])
#define MV_SUBT(mv) (*(f32 *)&(mv)->pad70[4])
#define ACT_NEXT(a) (*(u16 *)&(a)->pad02[2])
/* a weapon slot's own animation (WSlot +0x60 / +0x64) */
typedef struct { u8 pad00[0x60]; Anm20 *f60; f32 f64; } WSlotAnm;
extern int D_0039BF68[2];   /* .sdata: the two slot indices */

inline void set_b9C_5(Mov *mv, int v) {
    mv->b9C_5 = v;
}

/* the last frame of action a (the attack record's f06 with its flag 0x800000) */
inline int mot_last(Chara *o, Act *a) {
    Atk *t = a->f14;
    if (t && (t->f28 & 0x800000)) {
        return t->f06;
    } else {
        Mot20 *e = &o->f110->f08[a->f00];
        Anm20 *x;
        if (e->f1C & 0x40000000) {
            x = &D_004C7838[0][e->f02];
        } else if (e->f1C & 0x80000000) {
            x = &D_004C45E8[o->f110->f1C].f50[e->f02];
        } else {
            x = &D_004C45E8[o->f110->f1C].f00[e->f02];
        }
        return x->f00->f8 - 1;
    }
}

/* mot_last of o's current action with the motion set and its table read first */
inline int mot_last_cur(Chara *o) {
    MotSet *ms = o->f110;
    Mot20 *tab = ms->f08;
    Act *a = o->m.f30;
    Atk *t = a->f14;
    if (t && (t->f28 & 0x800000)) {
        return t->f06;
    } else {
        Mot20 *e = &tab[a->f00];
        Anm20 *x;
        if (e->f1C & 0x40000000) {
            x = &D_004C7838[0][e->f02];
        } else if (e->f1C & 0x80000000) {
            x = &D_004C45E8[ms->f1C].f50[e->f02];
        } else {
            x = &D_004C45E8[ms->f1C].f00[e->f02];
        }
        return x->f00->f8 - 1;
    }
}

/* act_queued with a flag: 1 = an action was started */
inline int act_queued_r(Chara *o) {
    Act *n = o->m.f38;
    Mov *mv = &o->m;
    int r = 0;
    if (n) {
        Atk *u = n->f14;
        if (u && (u->f28 & 0x2000)) {
            if (mv->b9C_3) {
                func_00156EB0(o, n->f00);
                r = 1;
            }
            mv->f38 = NULL;
        } else {
            func_00156EB0(o, n->f00);
            mv->f38 = NULL;
            r = 1;
        }
    }
    return r;
}

//@ func_0015DF70 0x15df70
//== fix
void func_0015DF70(Chara *o, f32 dt) {
    MdlSub *s;
    int done;
    Mov *mv = &o->m;
    Act *a;
    int on;
    int lim;
    Mdl *m;
    s = NULL;
    done = 0;
    dt *= mv->f54;
    m = MDL(o);
    a = o->m.f30;
    if (m) {
        s = &m->s210;
    }
    if (s && s->f4 > 0.0f) {
        on = 1;
    } else {
        on = 0;
    }
    if (on) {
        s->f0 -= dt;
        if (s->f0 < 0.0001f) {
            s->f0 = 0.0f;
            s->f4 = 0.0f;
            set_b9C_5(mv, 0);
        }
        if (mv->f30->f0A != 0xFFFF) {
            WSlot *w = &WSL(o)[0];
            if (w->b4C_2) {
                MdlSub *q = &w->f44->s210;
                q->f0 -= dt;
                if (q->f0 < 0.0001f) {
                    q->f0 = 0.0f;
                    q->f4 = 0.0f;
                }
            }
        }
        if (mv->f30->f08 != 0xFFFF) {
            WSlot *w = &WSL(o)[1];
            if (w->b4C_2) {
                MdlSub *q = &w->f44->s210;
                q->f0 -= dt;
                if (q->f0 < 0.0001f) {
                    q->f0 = 0.0f;
                    q->f4 = 0.0f;
                }
            }
        }
    }
    if (!on || mv->b9C_5) {
        lim = mot_last(o, o->m.f30);
        mv->f3C += dt;
        if (a->f1C & 0x40) {
            if (MV_LOOPS(mv) >= 4) {
                func_00156EB0(o, ACT_NEXT(a));
                done = 1;
            } else if ((f32)lim < mv->f3C) {
                if (dt > (f32)lim) {
                    mv->f3C = 0.0f;
                } else {
                    mv->f3C = mv->f3C - (f32)(lim + 1);
                }
                MV_LOOPS(mv)++;
            }
        } else if (o->f118 == 0x3C && ACT_NEXT(a) == 0) {
            if ((f32)lim < mv->f3C) {
                mv->f3C = (f32)lim;
                if (!act_queued_r(o)) {
                    u32 r = rand_sp() % 100;
                    if (r < 50) {
                        func_00156EB0(o, 0);
                    } else if (r < 75) {
                        func_00156EB0(o, 1);
                    } else {
                        func_00156EB0(o, 2);
                    }
                }
                done = 1;
            }
        } else if (ACT_NEXT(a) != 0xFFFF && a->f00 != ACT_NEXT(a)) {
            if ((f32)lim < mv->f3C) {
                mv->f3C = (f32)lim;
                if (!act_queued_r(o)) {
                    func_00156EB0(o, ACT_NEXT(a));
                }
                done = 1;
            }
        } else if (ACT_NEXT(a) != 0xFFFF) {
            if ((f32)lim < mv->f3C) {
                if (dt > (f32)lim) {
                    mv->f3C = 0.0f;
                } else {
                    mv->f3C = mv->f3C - (f32)(lim + 1);
                }
                MV_LOOPS(mv)++;
            }
        } else if ((f32)lim < mv->f3C) {
            mv->f3C = (f32)lim;
        }
        if (!done) {
            u32 i;
            for (i = 0; i < 2; i++) {
                WSlot *w = (WSlot *)(o->pad290 + D_0039BF68[i] * 0x70);
                if (w->b4C_2) {
                    WSlotAnm *x = (WSlotAnm *)w;
                    if (x->f60) {
                        int n = x->f60->f00->f8;
                        x->f64 += dt;
                        if ((f32)n <= x->f64) {
                            x->f64 = (f32)(n - 1);
                        }
                    }
                }
            }
        }
    }
    if (!on && !mv->b9C_5) {
        if (MV_SUB(mv)) {
            lim = mot_last(o, MV_SUB(mv));
            MV_SUBT(mv) += dt;
            {
                f32 fl;
                if (ACT_NEXT(MV_SUB(mv)) != 0xFFFF && MV_SUB(mv)->f00 != ACT_NEXT(MV_SUB(mv))) {
                    fl = lim;
                    if (fl <= MV_SUBT(mv)) {
                        MV_SUB(mv) = (Act *)&o->f110->f08[ACT_NEXT(MV_SUB(mv))];
                        MV_SUBT(mv) = 0.0f;
                        if (MV_SUB(mv)->f1C & 0x10000000) {
                            MV_SUB(mv) = NULL;
                        }
                        if (o->f11C) {
                            func_00156450(o);
                            set_b9C_5(mv, 1);
                        }
                    }
                } else {
                    fl = lim;
                    if (fl <= MV_SUBT(mv)) {
                        MV_SUBT(mv) = fl;
                    }
                }
            }
            if (!(mv->f30->f1C & 0x10000000)) {
                MV_SUB(mv) = NULL;
                MV_SUBT(mv) = 0.0f;
                if (o->f11C) {
                    func_00156450(o);
                    set_b9C_5(mv, 1);
                }
            }
        }
    }
    if (o->f14E < 2 && o->f118 < 0x3C && mv->f30->f00 == 0x58 && o->f11C) {
        Chara *p = o->m.fA8;
        if (p && (p->m.f30->f00 == 7 || p->m.f30->f00 == 0x13)) {
            lim = mot_last_cur(o);
            mv->f3C = dt + p->m.f3C;
            if ((f32)lim < mv->f3C) {
                if (dt > (f32)lim) {
                    mv->f3C = 0.0f;
                } else {
                    mv->f3C = mv->f3C - (f32)(lim + 1);
                }
                MV_LOOPS(mv)++;
            }
        }
    }
    MV_T5C(mv) += dt;
}
