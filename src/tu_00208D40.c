/* tu_00208D40: written from scratch in staging (batch 236). The file map's row
   0x208D40-0x208EC0 (2 functions; .rodata row 0x37BBE0-0x37BC00); boundary:
   docs/notes/batch236.md, "Unit boundary".

   The far distance of the stage draw per draw mode (SPR 0x888): the table D_0037BBE0 (six
   floats, scaled by the camera's f238). func_00208D40 returns it (Stage.c's func_00193B30 /
   func_00195D40); func_00208D60 (tu_00204B00.c's func_002066F0 / func_00205150,
   tu_00208EC0's func_002096E0) puts the view-space depths of the near (D_0039C0E4) and far
   points into a fog vector: the fog alpha of ambience slot 7 over the depth range, the two
   depths and 255 (mode 5: a fixed one).

   Data: .rodata D_0037BBE0 (6 floats + 8 bytes of padding) is read only here; kept extern. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, D_0039C4C0 */
#include "vu0.h"            /* vu0ApplyMatrix */
#include "StgAmbient.h"     /* func_002211D0 */

/* ---- types ---- */

/* the current camera (D_0039C4C0; Stage.c's Cam) as this unit reads it */
typedef struct {
    u8 pad000[0x40];
    QVec m40[4];        /* 0x040 the view matrix */
    u8 pad080[0x238 - 0x80];
    f32 f238;           /* 0x238 the draw distance scale */
} T208DCam;

/* ---- data (extern) ---- */

extern const f32 D_0037BBE0[];      /* .rodata: far distance per draw mode */
extern f32 D_0039C0E4;              /* .sdata: the near distance (ModelManager.c, tu_001DEA00.c) */

//@ func_00208D40 0x208d40
f32 func_00208D40(int mode, u8 *a)
{
    f32 t = D_0037BBE0[mode];
    return t * ((T208DCam *)a)->f238;
}

//@ func_00208D60 0x208d60
void func_00208D60(QVec *v)
{
    T208DCam *c;
    u8 *col;
    QVec a;
    QVec b;
    int mode = SPR(int, 0x888);
    if (mode == 5) {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 1.0f;
        v->w = 255.0f;
        return;
    }
    c = D_0039C4C0;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = c->f238 * D_0039C0E4;
    a.w = 1.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = c->f238 * D_0037BBE0[mode];
    b.w = 1.0f;
    vu0ApplyMatrix(&a, c->m40, &a);
    vu0ApplyMatrix(&b, c->m40, &b);
    col = func_002211D0(7, 0);
    v->x = (f32)col[3] / (b.z - a.z);
    v->y = a.z;
    v->z = b.z;
    v->w = 255.0f;
}
