/* tu_002DB8E0: written from scratch as a staging file (batch 254). The file map's row
   tu_002DB8E0 (0x2DB8E0-0x2DBD20, 6 functions). Boundary: docs/notes/batch254.md, "Unit
   boundary: tu_002DB8E0".

   The springs of the battle camera (tu_00161620.c calls the three wrappers): a damped spring
   that pulls a point towards a rest distance from another one, for a vector (func_002DB8E0),
   a value (func_002DBA40) and an angle wrapped into -pi..pi (func_002DBAB0); the wrappers
   func_002DBC30 / func_002DBC80 / func_002DBCD0 call them with the camera's constants
   (stiffness 4, damping 0.25, rest length 0, the step dt / the time scale).

   Data: none. */

#include "common.h"
#include "types.h"          /* QVec */
#include "vu0.h"
#include "tu_002DB8E0.h"    /* this unit's wrappers other units call */

/* ---- functions ---- */

/* |x| through the EE abs.s (fabsf_ee in StgTexture.c) */
static inline f32 t2db_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* move a towards b, b towards c by the spring of stiffness k, damping d and rest length len
   over the step t; out = the new point */
//@ func_002DB8E0 0x2DB8E0
static void func_002DB8E0(QVec *out, QVec *a, QVec *b, QVec *c, f32 t, f32 k, f32 d, f32 len) {
    QVec dv;
    QVec v;
    f32 dist;
    f32 f;

    vu0SubVector(&dv, a, b);
    vu0SubVector(&v, c, b);
    vu0ScaleVector(&v, &v, t);
    dist = vu0Distance(a, b);
    if (0.0001f > t2db_fabs(dist)) {
        vu0CopyVector(out, b);
        return;
    }
    f = vu0InnerProduct(&dv, &v);
    f = 0.0f + k * (len - dist) + d * (f / dist);
    vu0Normalize(&dv, &dv);
    f *= t;
    vu0ScaleVector(&dv, &dv, f);
    vu0AddVector(out, a, &dv);
}

//@ func_002DBA40 0x2DBA40
static f32 func_002DBA40(f32 a, f32 b, f32 c, f32 t, f32 k, f32 d, f32 len) {
    f32 diff = a - b;
    f32 dist = t2db_fabs(diff);
    f32 f;
    if (0.0001f > dist) {
        return b;
    }
    f = k * (len - dist) + d * (diff * (t * (c - b)) / dist);
    return a + t * (diff * f) / dist;
}

/* an angle difference wrapped into -pi..pi (func_002DBAB0: an inline, not wrap_h - the
   register numbers of its values need the inline's copy) */
static inline f32 t2db_wrap(f32 a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

//@ func_002DBAB0 0x2DBAB0
static f32 func_002DBAB0(f32 a, f32 b, f32 c, f32 t, f32 k, f32 d, f32 len) {
    f32 diff = t2db_wrap(a - b);
    f32 dist = t2db_fabs(diff);
    f32 v;
    f32 f;
    if (0.0001f > dist) {
        return b;
    }
    v = t2db_wrap(c - b);
    f = k * (len - dist) + d * (diff * (t * v) / dist);
    return wrap_h(a + t * (diff * f) / dist);
}

//@ func_002DBC30 0x2DBC30
void func_002DBC30(QVec *out, QVec *a, QVec *b, QVec *c, f32 x, f32 y) {
    func_002DB8E0(out, c, a, b, x / y, 4.0f, 0.25f, 0.0f);
}

//@ func_002DBC80 0x2DBC80
f32 func_002DBC80(f32 a, f32 b, f32 c, f32 x, f32 y) {
    return func_002DBA40(c, a, b, x / y, 4.0f, 0.25f, 0.0f);
}

//@ func_002DBCD0 0x2DBCD0
f32 func_002DBCD0(f32 a, f32 b, f32 c, f32 x, f32 y) {
    return func_002DBAB0(c, a, b, x / y, 4.0f, 0.25f, 0.0f);
}
