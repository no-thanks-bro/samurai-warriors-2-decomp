/* PARKED func_00152DA0 0x152DA0 (0x680, VU0, leaf) - batch 20: 99.8% (1 bad, orig 415 comp 415),
   10 harness runs. A --variants file for the real unit; re-run:
   tools/dk.sh python3 tools/mwcc_try.py src/tu_00151020.c --variants nonmatching/tu_00151020/func_00152DA0.c --short
   (needs the batch-20 unit: Atk.f05, UnitE.fB8, fabsf_ee, vu0Distance2XZ / vu0Micro30).
   Residual (pattern: branch layout / delay-slot scheduling only): at 0x153378, after the last
   arm of the second angle wrap (wrap_pi(PI + ang): "add.s f2, f0(2pi), f2"), the original has
   "b 0x153380" (a branch to the next instruction, filling the mtc1 hazard slot), ours has the
   hazard "nop". Everything else matches.
   Solved on the way: declaration order "mv, cm, ot" (6 permutations: 74-92 %); "(int)t->f05"
   casts (plain u8 -> float gave the unsigned sequence); act_in(Atk *t, f32 f) with the frame
   passed as a VALUE (o->m.f3C is read before the null test, in the beqz delay slot); the
   0xB8 flag word through an inline taking the RECORD pointer (ue_fl: keeps 0xFD60 + 0xB8
   unfolded); wrap_pi with returns for the second wrap, plain if/else-if for the other two.
   No effect on the residual (all 1 bad or worse): wrap with preset local / local copy / else
   arm / non-static inline / ternary chains / reordered tests / a += form, the result in a new
   local, the wrap + difference + test as one inline, an adiff(a, b) inline for the two plain
   wraps (with or without the wrap_pi call as its argument), fabsf_v for the first abs.
   Found on the way: without fabsf_v DEFINED (unused) the first abs.s gets other registers
   (98.8 %, 8 bad) - an identical volatile asm elsewhere in the file changes it. */
//@ func_00152DA0 0x152da0
typedef struct {
    u8 pad00[0x10];
    f32 f10;
    u8 pad14[4];
    u8 b18_0 : 1;
    u8 b18_1 : 1;
    u8 pad19[7];
    Vec f20;
    u8 pad30[0x10];
} GndX;
#define GNDX(o) ((GndX *)(o)->pad0D0)
#define UE(i) ((UnitE *)&D_004E5BE0.e[i])
inline int act_in(Atk *t, f32 f) {
    if (t && (int)t->f05 <= f && !((int)t->f06 < f)) {
        return 1;
    }
    return 0;
}
static inline f32 wrap_pi(f32 a) {
    if (3.1415927f < a) {
        return a - 6.2831855f;
    }
    if (!(-3.1415927f < a)) {
        return 6.2831855f + a;
    }
    return a;
}
inline u32 ue_fl(Obj4F5940 *r) {
    return ((UnitE *)r)->fB8 & 0x26C;
}
/* the same abs.s as volatile asm: merely DEFINING it changes fabsf_ee's colouring in this
   function to the original's (lwc1 f0; abs.s f1, f0) - batch 20 */
static inline float fabsf_v(float a) {
    float r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}
//== best
int func_00152DA0(Chara *o, Chara *c, Atk *t) {
    Vec d;
    Mov *mv = &o->m;
    Mov *cm = &c->m;
    Atk *ot = o->m.f30->f14;
    u32 a;
    u32 b;
    if (!c || !t) {
        return 0;
    }
    if (c->f118 >= 0x3C || o->f118 >= 0x3C) {
        return 0;
    }
    if (t->f28 & 0x40000000) {
        return 0;
    }
    if (!ot || o->b19C_7 || c->b19C_7) {
        return 0;
    }
    if (!o->b19C_1 && !c->b19C_1) {
        if (!act_in(ot, o->m.f3C) || !act_in(c->m.f30->f14, c->m.f3C)) {
            return 0;
        }
    }
    if (GNDX(o)->b18_1 == 1 || GNDX(c)->b18_1 == 1) {
        return 0;
    }
    if (t->f2C & 0x400) {
        return 0;
    }
    if (c->m.b9C_2) {
        return 0;
    }
    if (o->b19E_2 || c->b19E_2) {
        return 0;
    }
    if ((mv->f30->f18 & 0x8000020) || (cm->f30->f18 & 0x8000020)) {
        return 0;
    }
    a = ue_fl(&D_004E5BE0.e[o->f178]);
    b = ue_fl(&D_004E5BE0.e[c->f178]);
    if (a && !b) {
        return 2;
    }
    if (!a && b) {
        return 3;
    }
    if (a && b) {
        if (o->b19C_1 && !c->b19C_1) {
            return 2;
        }
        if (c->b19C_1 && !o->b19C_1) {
            return 3;
        }
    } else if (!a && !b) {
        if ((ot->f28 & 0x1C) && !(t->f28 & 0x1C)) {
            return 2;
        }
        if ((t->f28 & 0x1C) && !(ot->f28 & 0x1C)) {
            return 3;
        }
        if (!(t->f28 & 0x1C) && !(ot->f28 & 0x1C)) {
            return 4;
        }
    }
    if (!o->b19C_1 && !c->b19C_1) {
        if (!(t->f28 & 2) || !(ot->f28 & 2)) {
            return 0;
        }
        if ((t->f28 & 1) || (ot->f28 & 1)) {
            return 0;
        }
    }
    vu0SubVector(&d, &c->f40, &o->f40);
    if (fabsf_ee(d.y) < 20.0f) {
        if (vu0Distance2XZ(&d, SPR_VEC) < 40000.0f) {
            f32 ang = vu0Micro30(d.x, d.z);
            f32 k = ang - o->f50.y;
            if (k > 3.1415927f) {
                k -= 6.2831855f;
            } else if (k < -3.1415927f) {
                k += 6.2831855f;
            }
            if (fabsf_ee(k) < 0.7853982f) {
                ang = wrap_pi(3.1415927f + ang);
                k = ang - c->f50.y;
                if (k > 3.1415927f) {
                    k -= 6.2831855f;
                } else if (k < -3.1415927f) {
                    k += 6.2831855f;
                }
                if (fabsf_ee(k) < 0.7853982f) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
