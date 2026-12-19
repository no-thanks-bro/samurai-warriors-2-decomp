/* func_0034C1E0 - NON-MATCHING (batch 278): a draft, best 59.9% (278 bad, orig 583 / compiled
 * 524 insns) against staging/tu_0034B300.c (a --variants file: the version below replaces the
 * function's placeholder there; T34B_ROT and the D_005F3C30 / 3C / 40 / 44 / 48 externs stay
 * in the staging file). Parked by the rule (a large function under 70% after 3 runs; 6 runs
 * + the full pragma sweep, none better).
 * Read from the asm (right): r (s2) starts 0; the switch on SpbCam fB8 tests 2, 1, 0 (the
 * constant 1 of `== 1` is s1's starting value); mode 0: the length step, func_0034B300 and
 * func_0034B680 on the turn record D_005F3C00 into d (sp 0x40), the at point's step into at
 * (sp 0x50) and at stored into D_005F3C70.f1D0 by lq / sq; mode 1: the turn first, then, once
 * fabs(dang * (f40 - f3C) / f40) <= pi/4 (as doubles: fptodp / _dpfle, func_0034C150's
 * compare), the length and the at point; mode 2: the at point and the length first, then the
 * turn (func_0034B680 only while func_0034B300 is done); at the end eye = at + d
 * (vu0AddVector into D_005F3E30) and r returned. Each `r = x || r` is a separate sltu / bnez
 * pair in the original (the busy flags of the three steps or-ed in order).
 * What is right in the draft: the frame (0x60 with the object pointer in s0), the switch, the
 * call sites, the length step's shape (`if (f44 >= f48) return 0;`: bnez to the increment).
 * What is not: (1) the at point's copy of SpbCam f10 is two element copies in the original
 * (x, y, z stored, x and w reloaded, the second pass re-reading the global: the guide's
 * template double copy) - ours is one; SpbCam's f00 / f10 as a vector union (tried in a
 * scratch copy of types.h) does not change it. (2) The lerp's loads: the original reads f38
 * before f34 and keeps f34 in v0 for the `==` test and the conversion. (3) The or-chains:
 * ours materialises `x || r` through t3 where the original branches on the call's v0.
 * Lead: the at point's step is probably a shared vector-lerp inline with a QVec-sized union
 * result; find a twin of the double copy from a global QVec member (StatePreBattle.c
 * func_002336A0 sets f00 / f10).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0034B300.c --variants staging/nonmatching/tu_0034B300/func_0034C1E0.c --short
 */
//@ func_0034C1E0 0x34c1e0
/* a vector as the guide's 4-aligned union (a copy is two element copies) */
typedef struct { f32 x, y, z, w; } T34BV4;
typedef union { f32 v[4]; T34BV4 a; T34BV4 b; } T34BVU;

/* the at point's step from SpbCam f00 to f10 (f34 of f38); 1 while steps are left */
static inline int t34b_at(T34BVU *o)
{
    if ((u32)D_005F3BB0.f38 < (u32)D_005F3BB0.f34) {
        *o = *(T34BVU *)&D_005F3BB0.f10;
        return 0;
    }
    if (D_005F3BB0.f34 == D_005F3BB0.f38) {
        *o = *(T34BVU *)&D_005F3BB0.f10;
    } else {
        f32 t = (f32)(u32)D_005F3BB0.f34 / (f32)(u32)D_005F3BB0.f38;
        f32 dx = D_005F3BB0.f10.x - D_005F3BB0.f00.x;
        f32 dy = D_005F3BB0.f10.y - D_005F3BB0.f00.y;
        f32 dz = D_005F3BB0.f10.z - D_005F3BB0.f00.z;
        f32 dw = D_005F3BB0.f10.w - D_005F3BB0.f00.w;
        o->a.x = D_005F3BB0.f00.x + dx * t;
        o->a.y = D_005F3BB0.f00.y + dy * t;
        o->a.z = D_005F3BB0.f00.z + dz * t;
        o->a.w = D_005F3BB0.f00.w + dw * t;
    }
    D_005F3BB0.f34++;
    return 1;
}

/* the length's step count (turn record f44 of f48) */
static inline int t34b_len(void)
{
    if (D_005F3C44[0] >= D_005F3C48[0]) {
        return 0;
    }
    D_005F3C44[0]++;
    return 1;
}

/* one camera step by mode (SpbCam fB8): 0 all at once, 1 the turn first, then the at point
   and the length once the rest of the turn is under a quarter, 2 the at point and the length
   first; the eye = at + the turned direction. 1 while anything moves */
//== best
int func_0034C1E0(void)
{
    SpbObj *o = &D_005F3C70;
    int r = 0;
    int a;
    T34BVU at;
    QVec d;

    switch (D_005F3BB0.fB8) {
    case 0:
        a = t34b_len();
        r = a || r;
        a = func_0034B300(T34B_ROT, &d) || r;
        r = func_0034B680(T34B_ROT, &d) || a;
        r = t34b_at(&at) || r;
        *(T34BVU *)&o->f1D0 = at;
        break;
    case 1:
        a = func_0034B300(T34B_ROT, &d) || r;
        r = func_0034B680(T34B_ROT, &d) || a;
        if (r && !((double)t34b_fabs(D_005F3C30[0] * ((f32)(D_005F3C40[0] - D_005F3C3C[0]) / (f32)D_005F3C40[0])) <= (double)0.7853982f)) {
            break;
        }
        a = t34b_len() || r;
        r = t34b_at(&at) || a;
        *(T34BVU *)&o->f1D0 = at;
        break;
    case 2:
        a = t34b_at(&at);
        *(T34BVU *)&o->f1D0 = at;
        a = t34b_len() || a;
        r = func_0034B300(T34B_ROT, &d) || a;
        if (!r) {
            r = func_0034B680(T34B_ROT, &d) || r;
        }
        break;
    }
    vu0AddVector(&o->f1C0, &o->f1D0, &d);
    return r;
}

