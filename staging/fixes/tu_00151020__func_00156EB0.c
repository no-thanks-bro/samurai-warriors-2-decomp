/* Fix file (study 298 Part B): func_00156EB0 (tu_00151020, 0x156EB0, 0xD40) MATCHES, written
 * fresh from the asm (never tried before).
 * Unit: src/tu_00151020.c; function: func_00156EB0 (replaces its INCLUDE_ASM line; no parked
 * file). Global: the unit's action setter, called from 25 functions of the unit and from
 * tu_0015FB70 (its prototype is in the unit already).
 * EDIT OUTSIDE THE FUNCTION (needed): func_00156350 must not be static - write its definition
 * `void func_00156350(Chara *o, Vec *out) {` (tools/static_scan.py made it static while only this
 * asm function called it). With the static definition MWCC knows the callee's registers and keeps
 * id and the new action record in t-registers across `jal func_00156350`; the original keeps them
 * in s5 / s3. func_00156190 and func_00156230 (also static, also called only from here) do not
 * matter: every value live across them is live across an external call too.
 * The head below goes above the function: Part A's items (MV_LOOPS, MV_T5C, ACT_NEXT,
 * set_b9C_5) word for word, so that Part A's fix file (func_0015DF70, below this one in the unit)
 * finds them as "dup"; the rest is new (Mov +0x98 and Anm20 +0x14 as pad derefs, the slot macro,
 * a view of MotionManager.c's D_004C45D0 records with the bit at 0x6C, six local prototypes,
 * eight inlines).
 * What the function is: the character's action setter. id below the motion set's count, its
 * record not empty and (for a second-table record) the set loaded: the motion step of the old
 * action (func_00156350), Mov f34 = the old action, f30 = the new record; speed kept from f4C,
 * the jump actions 0x34..0x37 (f44, bit 9C.1, speed * 0.5 / 0.75, a pad rumble through
 * func_0016BD30); the grab / hold hooks (func_00156230, func_00156190); a landing height from
 * the new animation (Anm20 +0x14) against the ground block; the facing: toward the scratchpad
 * vector for actions 1..4 (vu0Distance2XZ, vu0Micro30) or +pi / -pi/2 / +pi/2 by flag (then
 * the model is not resynced for a rider, f155 == 1), wrapped into Mov f58 / Chara f50.y and the
 * model's two part angles; the four weapon slots released (func_0016D940, func_00164CD0) on a
 * 0x2000000 flag change; the model, slot and blend timers cleared; func_00156450 when the
 * animation changed; the frame from the attack record's f05; flags; three calls.
 * What made it match (10 compile runs, 70.2% -> MATCH):
 *  - func_00156350 global (above): 70.2 -> 70.7% and id / the record in s5 / s3;
 *  - the two early returns as ONE condition with the record assigned inside it
 *    (`if (n <= id || (e = &ms->f08[id])->f02 == 0xFFFF) return;`): the original's
 *    `bne; nop; b epilogue+4; ld ra` (two ifs merge into one beq), count before id;
 *  - the three-table lookup with the animation index read into a block-local int first in the
 *    two D_004C45E8 arms (`int n = e->f02;`): the original's lhu before the lbu of the set id
 *    (75.9 -> 82.3%; `e->f02 + base` gives the same code as `&base[e->f02]`);
 *  - one function-level loop counter `int i;` declared FIRST, the two slot loops written out
 *    (a macro) instead of an inline with its own counter: regwhatif "number r57 (the new
 *    animation x, the second mot_anm expansion's local) after r65 (the first loop's counter)" -
 *    the counter's number moved before x instead (82.3% -> MATCH);
 *  - the wraps: `ang_wrap()` (if / else-if in an inline: the arm's `b` to a block `b join;
 *    lw 0x118` kept) for the vu0 angle, the ternary PI_WRAP (`b +1` after the 2 pi add) for the
 *    facing and the two model angles; `0.0001f < dist` (c.lt.s const, d); `if (y > ground)`
 *    with the ground store first (bc1t to the y store);
 *  - the slot pointer `(WSlot *)(o->pad290 + i * 0x70)` without a local (addu o, i*0x70 first;
 *    a0 = +0x290 in the jal's delay slot); `((GameState *)&D_004DEAB0)->pl[k].f42` (the 0x4382
 *    stays in the lbu); the bit stores through inlines with an int parameter (`andi rX, zero, 1`
 *    for 0, one shared by b9C_3 and b19F_0).
 * Check: tools/dk.sh python3 tools/check_fixes.py --unit-file <unit with func_00156350 global>
 *        staging/fixes/tu_00151020__func_00156EB0.c staging/fixes/tu_00151020__func_0015DF70.c
 */
/* Mov fields include/types.h leaves in pads: +0x40 the loop count, +0x5C a clock (Part A's
   names); +0x98 a u16 set to 0xFFFF. Act +0x04 the action that follows (0xFFFF = none). The
   animation record's float at +0x14 (a height). Written as derefs of the pads. */
#define MV_LOOPS(mv) (*(int *)(mv)->pad40)
#define MV_T5C(mv) (*(f32 *)(mv)->pad5C)
#define ACT_NEXT(a) (*(u16 *)&(a)->pad02[2])
#define MV_H98(mv) (*(u16 *)&(mv)->pad97[1])
#define ANM_F14(x) (*(f32 *)&(x)->pad[0x10])
/* weapon slot i of a character (Chara + 0x290 + i * 0x70; the address o + i * 0x70 first) */
#define WSLOT(o, i) ((WSlot *)((o)->pad290 + (i) * 0x70))
/* an angle wrapped into -pi..pi (the ternary: the 2 pi add ends with `b +1`) */
#define PI_WRAP(x) ((3.1415927f < (x)) ? (x) - 6.2831855f : ((-3.1415927f >= (x)) ? 6.2831855f + (x) : (x)))
/* MotionManager.c's motion records (MmRec, 0xD0): bit 0 of 0x6C (MmSet s60.bC_0) = the set's
   second table is loaded */
typedef struct { u8 pad00[0x6C]; s8 b6C_0 : 1; u8 pad6D[0xD0 - 0x6D]; } MotRec;
extern MotRec D_004C45D0[];
void func_0016BD30(Chara *o, int pad, int a, int b, int c);
void func_0016D940(WSlot *w);
int func_00164CD0(Chara *o, int v);
void func_00148F30(Mdl *m, int a, int b);
void func_001693A0(Chara *o);
void func_00156AF0(Chara *o);

inline void set_b9C_5(Mov *mv, int v) {
    mv->b9C_5 = v;
}

inline void mv_b0(Mov *mv, int v) {
    mv->b9C_0 = v;
}

inline void mv_b3(Mov *mv, int v) {
    mv->b9C_3 = v;
}

inline void set_b19D_0(Chara *o, int v) {
    o->b19D_0 = v;
}

inline void set_b19F_0(Chara *o, int v) {
    o->b19F_0 = v;
}

inline void set_b19F_6(Chara *o, int v) {
    o->b19F_6 = v;
}

/* the animation record of action a (the three tables of mot_last); the index read first in
   the two D_004C45E8 arms */
inline Anm20 *mot_anm(Chara *o, Act *a) {
    Mot20 *e = &o->f110->f08[a->f00];
    Anm20 *x;
    if (e->f1C & 0x40000000) {
        x = &D_004C7838[0][e->f02];
    } else if (e->f1C & 0x80000000) {
        int n = e->f02;
        x = &D_004C45E8[o->f110->f1C].f50[n];
    } else {
        int n = e->f02;
        x = &D_004C45E8[o->f110->f1C].f00[n];
    }
    return x;
}

/* the four weapon slots released, func_00164CD0 and the flag 0x19D.0; the caller's counter i */
#define WPN_REL(o, v) \
    for (i = 0; i < 4; i++) { \
        if (WSLOT(o, i)->b4C_0) { \
            func_0016D940(WSLOT(o, i)); \
        } \
    } \
    func_00164CD0(o, v); \
    set_b19D_0(o, v);

/* the facing turned by ang: Mov f58 and Chara f50.y, Mov f50 cleared, bit 9C.0 = v */
inline void turn_to(Chara *o, Mov *mv, f32 ang, int v) {
    f32 d = o->f50.y + ang;
    d = PI_WRAP(d);
    mv->f58 = d;
    o->f50.y = d;
    mv->f50 = 0.0f;
    mv_b0(mv, v);
}

/* a model's blend timer stopped: 1 if it ran */
inline int blend_off(Mdl *m) {
    MdlSub *s = &m->s210;
    if (s->f4 > 0.0f) {
        s->f0 = 0.0f;
        s->f4 = 0.0f;
        return 1;
    }
    return 0;
}

inline f32 ang_wrap(f32 a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

//@ func_00156EB0 0x156eb0
//== fix
void func_00156EB0(Chara *o, u16 id) {
    int i;
    Mov *mv = &o->m;
    QVec v = {0};
    int skip;
    Anm20 *old;
    Anm20 *x;
    MotSet *ms;
    Mot20 *e;
    Act *a;
    Atk *t;
    f32 ang;
    skip = 0;
    ms = o->f110;
    if (ms->f04->f08 <= id || (e = &ms->f08[id])->f02 == 0xFFFF) {
        return;
    }
    if ((e->f1C & 0x80000000) && !D_004C45D0[ms->f1C].b6C_0) {
        return;
    }
    if (id != 0x55 && id != 0x56) {
        func_00156350(o, &v);
    }
    mv->f34 = mv->f30;
    old = mot_anm(o, mv->f30);
    mv->f30 = (Act *)e;
    a = mv->f34;
    if (a && (!(a->f18 & 0x20) || (a->f18 & 0x800))) {
        if ((a->f18 & 0x800) && !(a->f18 & 0x40) && id != 0x45) {
            mv->f48 = mv->f4C;
        }
    }
    a = mv->f30;
    t = a->f14;
    if (a->f00 == 0x34 || a->f00 == 0x35) {
        mv->f44 = 5.0f;
        mv_b1(mv, 1);
        mv->f48 *= 0.5f;
        mv->f4C *= 0.5f;
        if (o->f14E < 2) {
            func_0016BD30(o, ((GameState *)&D_004DEAB0)->pl[o->f14E].f42, 1, 0xFF, 0xF);
        }
    } else if (a->f00 == 0x36 || a->f00 == 0x37) {
        mv->f44 = 7.0f;
        mv_b1(mv, 1);
        mv->f48 *= 0.75f;
        mv->f4C *= 0.75f;
        if (o->f14E < 2) {
            func_0016BD30(o, ((GameState *)&D_004DEAB0)->pl[o->f14E].f42, 1, 0xFF, 0xF);
        }
    }
    if (mv->f34 && !(a->f18 & 0x8000000) && (mv->f34->f18 & 0x8000000)) {
        func_00156230(o);
    }
    if (t && (t->f2C & 0x800) && mv->fA0) {
        func_00156190(o, t);
    }
    if (!(a->f18 & 0x800)) {
        o->f16C = NULL;
    }
    x = mot_anm(o, mv->f30);
    if (((mv->f34->f18 & 0x40000000) && (mv->f30->f18 & 0x20)) ||
        ((mv->f34->f18 & 0x40000) && (mv->f30->f18 & 0x800) && (mv->f30->f18 & 0x20))) {
        f32 y = o->f90.y - ANM_F14(x);
        o->m.f44 = mv->f44;
        o->m.b9C_1 = 1;
        vu0CopyVector(&mv->v20, &o->f1D0);
        if (y > GND(o)->f10) {
            o->f40.y = GND(o)->f10;
        } else {
            o->f40.y = y;
        }
    }
    if ((mv->f30->f00 == 1 || mv->f30->f00 == 2 || mv->f30->f00 == 3 || mv->f30->f00 == 4) &&
        0.0001f < vu0Distance2XZ(&o->f1D0, SPR_VEC) && o->f155 == 0) {
        ang = ang_wrap(vu0Micro30(o->f1D0.x, o->f1D0.z) - o->f50.y);
    } else if (mv->f30->f18 & 0x4000) {
        ang = 3.1415927f;
        skip = o->f155 == 1;
    } else if (mv->f30->f18 & 0x8000) {
        ang = -1.5707964f;
        skip = o->f155 == 1;
    } else if (mv->f30->f18 & 0x10000) {
        ang = 1.5707964f;
        skip = o->f155 == 1;
    } else {
        ang = 0.0f;
    }
    if (o->f118 == 0x3C) {
        turn_to(o, mv, ang, 0);
    } else {
        turn_to(o, mv, ang, 1);
    }
    if (o->f11C && o->f155 == 0) {
        MdlSrc *p = &MDL(o)->f208[1];
        f32 d = p->f10 - ang;
        p->f10 = PI_WRAP(d);
        p = &MDL(o)->f208[8];
        d = p->f10 + ang;
        p->f10 = PI_WRAP(d);
    }
    if (o->f11C) {
        if (mv->f30->f1C & 0x2000000) {
            if (!o->b19D_0) {
                WPN_REL(o, 1)
            }
        } else if (o->b19D_0) {
            WPN_REL(o, 0)
        }
        if (mv->f34 && (mv->f34->f1C & 0x10) && o->f11C) {
            func_00148F30(MDL(o), 0xE, 0x15);
        }
    }
    if (o->f11C) {
        if (blend_off(MDL(o))) {
            set_b9C_5(mv, 0);
        }
        if (mv->f30->f0A != 0xFFFF) {
            WSlot *w = &WSL(o)[0];
            if (w->b4C_2) {
                blend_off(w->f44);
            }
        }
        if (mv->f30->f08 != 0xFFFF) {
            WSlot *w = &WSL(o)[1];
            if (w->b4C_2) {
                blend_off(w->f44);
            }
        }
        if (!skip) {
            int k = mv->f30->f06 > 0;
            if (ACT_NEXT(mv->f34) == mv->f30->f00 && (mv->f34->f18 & 0x80000)) {
                k = 0;
            }
            if (k && old != x) {
                func_00156450(o);
            }
        }
    }
    {
        Atk *u = o->m.f30->f14;
        int f0;
        if (u && (u->f28 & 0x800000)) {
            f0 = u->f05;
        } else {
            f0 = 0;
        }
        mv->f3C = f0;
    }
    MV_T5C(mv) = 0.0f;
    MV_LOOPS(mv) = 0;
    mv->f54 = 1.0f;
    mv->f38 = NULL;
    mv->b9C_4 = mv->b9C_3;
    mv_b3(mv, 0);
    MV_H98(mv) = 0xFFFF;
    mv->b9C_6 = 1;
    if (!(mv->f30->f18 & 0x800)) {
        set_b19F_0(o, 0);
    }
    if (!(mv->f30->f18 & 0x8000000)) {
        set_b19F_6(o, 0);
    }
    func_00150D00(o);
    func_001693A0(o);
    func_00156AF0(o);
}
