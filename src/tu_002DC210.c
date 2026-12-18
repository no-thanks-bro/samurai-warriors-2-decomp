/* tu_002DC210: written from scratch as a staging file (batch 254). The file map's row
   tu_002DC210 (0x2DC210-0x2DC670, 2 functions). Boundary: docs/notes/batch254.md, "Unit
   boundary: tu_002DC210".

   The event camera of a character's special attack: func_002DC210 (tu_00151020.c's
   func_001529E0) tries the three key lists of the character's motion record (D_004C45D0[k],
   MotionManager.c's MmRec m70[3]) and starts the first whose eye / at points at the start
   times of the table D_0036D620[k] neither hit a wall nor sink 50 under the ground;
   func_002DC500 (tu_00161620.c's func_00164090) drops the frame onto the ground and turns
   it round at the first of those times that the running camera passes.

   Data: .data 0x36D620-0x36D730 D_0036D620 (u16 [27][5] + 2 bytes of padding; the row's own, only these two
   functions use it - defined here since batch 251, the unit's data column). */

#include "common.h"
#include "types.h"          /* Chara, Act, QVec, D_0039C4A8 / D_0039C4C8 */
#include "vu0.h"
#include "tu_00258A10.h"    /* func_0025CD50 */

/* ---- types ---- */

/* an event camera's key list (MotionManager.c's MdlObj20, tu_00161620.c's T161Ev) */
typedef struct {
    u8 pad0[0x20];
} T2DCEv;

/* a character's motion record (D_004C45D0[62], 0xD0; MotionManager.c's MmRec) */
typedef struct {
    u8 pad00[0x70];
    T2DCEv m70[3];      /* 0x70 the event cameras */
} T2DCMot;

/* one key as func_00147D80 fills it (tu_00161620.c's T161Key) */
typedef struct {
    f32 eye[3];         /* 0x00 eye offset */
    f32 at[3];          /* 0x0C at offset */
    f32 fov;            /* 0x18 */
    f32 roll;           /* 0x1C */
} T2DCKey;

/* the camera record D_004C3F50[side] (0xF0; tu_00161620.c's T161Rec) */
typedef struct {
    u8 pad00[4];
    Chara *c;           /* 0x04 the followed character */
    u8 pad08[0x20];
    T2DCEv *f28;        /* 0x28 the running event camera */
    u8 pad2C[4];
    f32 f30;            /* 0x30 its time */
    u8 pad34[0x5C];
    QVec f90;           /* 0x90 the event's frame: position */
    QVec fA0;           /* 0xA0 rotation */
} T2DCRec;

/* the motion set (Chara.f110) as this file reads it */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C the character's motion record */
} T2DCMs;

/* the ray test of func_001FB4C0 (StgTexture; tu_00161620.c's T161Ray) */
typedef struct {
    QVec *a;            /* 0x00 */
    QVec *b;            /* 0x04 */
    int f08;            /* 0x08 */
    f32 f0C;            /* 0x0C */
    f32 f10;            /* 0x10 */
    u8 pad14[4];
    union {
        u32 w;          /* 0x18 result flags */
        u8 b;           /* 0x18 its low byte: hit */
    } f18;
    f32 f1C;            /* 0x1C */
    QVec f20;           /* 0x20 */
    QVec f30;           /* 0x30 */
} T2DCRay; /* 0x40 */

/* ---- data ---- */
extern T2DCMot D_004C45D0[62];          /* .bss (MotionManager.c's MmRec) */
/* .data 0x36D620-0x36D730 (the unit's data column, batch 251): the start times of each motion
   record's event cameras, 0xFFFF = none; the row ends with 2 bytes of padding */
u16 D_0036D620[27][5] = {
    { 0x0000, 0x002A, 0x0096, 0xFFFF, 0xFFFF },
    { 0x0000, 0x0025, 0x0097, 0xFFFF, 0xFFFF },
    { 0x0000, 0x0023, 0x0077, 0x00BE, 0xFFFF },
    { 0x0000, 0x0039, 0x0064, 0x00AC, 0xFFFF },
    { 0x0000, 0x0024, 0x0065, 0xFFFF, 0xFFFF },
    { 0x0000, 0x0031, 0x006E, 0xFFFF, 0xFFFF },
    { 0x0000, 0x0023, 0x0051, 0x009C, 0xFFFF },
    { 0x0000, 0x0024, 0x0096, 0xFFFF, 0xFFFF },
    { 0x0000, 0x001E, 0x00BA, 0xFFFF, 0xFFFF },
    { 0x0000, 0x0024, 0x006A, 0x00F6, 0xFFFF },
    { 0x0000, 0x0020, 0x00B5, 0xFFFF, 0xFFFF },
    { 0x0000, 0x0002, 0x002C, 0x007A, 0x00C4 },
    { 0x0000, 0x002D, 0x0057, 0x00B8, 0xFFFF },
    { 0x0000, 0x001F, 0x00A6, 0xFFFF, 0xFFFF },
    { 0x0000, 0x001F, 0x0056, 0x00A1, 0xFFFF },
    { 0x0000, 0x0024, 0x00A7, 0x00D7, 0xFFFF },
    { 0x0000, 0x0028, 0x0083, 0xFFFF, 0xFFFF },
    { 0x0000, 0x002B, 0x0098, 0xFFFF, 0xFFFF },
    { 0x0000, 0x0047, 0x00A6, 0xFFFF, 0xFFFF },
    { 0x0000, 0x005C, 0x00CA, 0xFFFF, 0xFFFF },
    { 0x0000, 0x003A, 0x007B, 0x00C7, 0xFFFF },
    { 0x0000, 0x0038, 0x0055, 0x00D4, 0xFFFF },
    { 0x0000, 0x001A, 0x0067, 0x00BF, 0xFFFF },
    { 0x0000, 0x001F, 0x0072, 0x00F1, 0xFFFF },
    { 0x0000, 0x0032, 0x0079, 0x00BA, 0x010F },
    { 0x0000, 0x0031, 0x0078, 0x00D4, 0xFFFF },
    { 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
};

/* ---- other units ---- */
void func_00147D80(T2DCEv *e, T2DCKey *k, f32 t);   /* tu_00147B30 */
void func_001FB4C0(T2DCRay *r);                     /* StgTexture (asm) */
f32 func_002DBDE0(QVec *p, int k);                  /* tu_002DBD20: ground height */

/* ---- functions ---- */

//@ func_002DC210 0x2DC210
void func_002DC210(T2DCRec *r, int k) {
    T2DCRay ray;
    QVec pos;
    QVec dir;
    QVec mat[4];
    QVec v;
    QVec eye;
    QVec at;
    T2DCKey key;
    Chara *c = r->c;
    T2DCEv *e;
    int hit;
    int i;
    int j;
    u32 t;

    D_0039C4C8 = 0;
    D_0039C4A8 = 0;
    func_0025CD50();
    vu0CopyVector(&pos, &c->f40);
    pos.y = func_002DBDE0(&pos, 1);
    vu0CopyVector(&dir, &c->f50);
    vu0Micro50(mat, &dir, &pos);
    for (i = 0; i < 3; i++) {
        e = &D_004C45D0[(u8)k].m70[i];
        hit = 0;
        for (j = 0; j < 5; j++) {
            t = D_0036D620[(u8)k][j];
            if (t == 0xFFFF) {
                continue;
            }
            func_00147D80(e, &key, t);
            v.x = key.eye[0];
            v.y = key.eye[1];
            v.z = key.eye[2];
            v.w = 0.0f;
            vu0ApplyMatrix(&v, mat, &v);
            vu0AddVector(&eye, &v, &pos);
            v.x = key.at[0];
            v.y = key.at[1];
            v.z = key.at[2];
            v.w = 0.0f;
            vu0ApplyMatrix(&v, mat, &v);
            vu0AddVector(&at, &v, &pos);
            ray.a = &at;
            ray.b = &eye;
            ray.f08 = 0;
            ray.f0C = 30.0f;
            ray.f10 = 0.0f;
            func_001FB4C0(&ray);
            if (ray.f18.b) {
                hit = 1;
                break;
            }
            if (50.0f + func_002DBDE0(&eye, 0) < eye.y) {
                hit = 1;
                break;
            }
        }
        if (!hit) {
            r->f28 = e;
            r->f30 = 0.0f;
            vu0CopyVector(&r->fA0, &dir);
            vu0CopyVector(&r->f90, &pos);
            return;
        }
    }
}

/* the flag 0x4000 of an action that may be missing */
static inline u32 t2dc_f4000(Act *a) {
    if (a == NULL) {
        return 0;
    }
    return a->f18 & 0x4000;
}

/* 1 when lo <= t < lo + d */
static inline int t2dc_in(f32 t, f32 lo, f32 d) {
    if (t >= lo && lo + d > t) {
        return 1;
    }
    return 0;
}

/* the opposite direction: a + pi, back into -pi..pi */
static inline f32 t2dc_turn(f32 a) {
    a += 3.1415927f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    }
    return a;
}

//@ func_002DC500 0x2DC500
void func_002DC500(T2DCRec *r, f32 dt) {
    u16 *p = D_0036D620[((T2DCMs *)r->c->f110)->f1C];
    int j;

    for (j = 0; j < 5; j++) {
        if (t2dc_in((u32)p[j], r->f30, dt)) {
            r->f90.y = func_002DBDE0(&r->f90, 1);
            vu0CopyVector(&r->fA0, &r->c->f50);
            if (!t2dc_f4000(r->c->m.f34) && (r->c->m.f30->f18 & 0x4000)) {
                r->fA0.y = t2dc_turn(r->fA0.y);
            }
            return;
        }
    }
}
