#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, func_001051D0 / func_00105490 (GS packet) */
#include "MotionManager.h"  /* MmCam, func_0017A1F0 */
#include "vu0.h"

/* tu_002179F0.c - 0x2179F0-0x217CC0: a moving 2D element (tu_0025CDA0.c's T25CEl) and the
 * full-screen GS set-up of the secrets scenes (batch 217: the whole unit in C). */

typedef QVec Vec;
typedef struct { Vec a; Vec b; f32 f20; } O217;

/* the camera's screen offset words (MotionManager.c's struct MmCam f200 / f204) */
typedef struct {
    u8 pad0[0x200];
    f32 f200;           /* 0x200 x offset */
    f32 f204;           /* 0x204 y offset */
} T217Cam;

f32 func_00100FA0(void);    /* the screen height (MotionManager.c) */

//@ func_002179F0 0x2179f0
u32 *func_002179F0(u32 *p) {
    u64 *q;
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x50000002;
    q = (u64 *)(p + 4);
    q[0] = 0x1000000000008001;
    q[1] = 0xE;
    q[2] = 0x32001;
    q[3] = 0x47;
    p = (u32 *)(q + 4);
    p[0] = 0x10000004;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x50000004;
    q = (u64 *)(p + 4);
    q[0] = 0x3007400000008001;
    q[1] = 0x441;
    p = (u32 *)(q + 2);
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x80;
    p[4] = 0x7000;
    p[5] = 0x7900;
    p[6] = 0xFFFF0;
    p[7] = 0;
    p[8] = 0x9000;
    p[9] = 0x8700;
    p[10] = 0xFFFF0;
    p[11] = 0;
    return p + 12;
}

//@ func_00217AE0 0x217ae0
void func_00217AE0(O217 *o, Vec *v, f32 t) {
    vu0CopyVector(&o->a, v);
    o->b.x = v->x / t;
    o->b.y = v->y / t;
    o->b.z = 0.0f;
    o->b.w = 0.0f;
    o->f20 = t;
}

//@ func_00217B20 0x217b20
void func_00217B20(O217 *o, f32 dt) {
    o->f20 -= dt;
    o->f20 = (o->f20 > 0.0f) ? o->f20 : 0.0f;
    vu0ScaleVector(&o->a, &o->b, o->f20);
}

//@ func_00217B70 0x217b70
void func_00217B70(O217 *o, T217Cam *cam, int a, int b) {
    if (b) {
        cam->f200 = o->a.x + 2048.0f;
        if (a == 0) {
            cam->f204 = o->a.y + (2048.0f - 0.25f * func_00100FA0());
        } else {
            cam->f204 = o->a.y + (2048.0f + 0.25f * func_00100FA0());
        }
    } else {
        cam->f200 = o->a.x + 2048.0f;
        cam->f204 = o->a.y + 2048.0f;
    }
    func_0017A1F0((MmCam *)cam);
}

//@ func_00217C60 0x217c60
void func_00217C60(void) {
    u64 *p = func_001051D0();
    SPR(u32 *, 0x158) = func_002179F0(SPR(u32 *, 0x158));
    p[2] = 0x3000D;
    p[3] = 0x48;
    func_00105490(p);
}
