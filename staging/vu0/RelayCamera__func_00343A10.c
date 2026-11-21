/* func_00343A10 (0x343a10, RelayCamera) - MATCH with staging/vu0/vu0.h
 * Harness: func_00343A10 MATCH 0 bad orig 59 comp 59 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/RelayCamera__func_00343A10.c --data)
 * VU0 helpers: vu0ApplyMatrix, vu0AddVector (x2).
 * What must change in the unit's source: src/RelayCamera.c: add #include "vu0.h" after the includes, replace INCLUDE_ASM(...,
 * func_00343A10) by the function below (the unit already has Vec4/Camera/RelayKey/RelayCam);
 * delete nonmatching/RelayCamera/func_00343A10.c.
 * Checked in place: unit copy with this and func_00343BA0 = 11/11 MATCH, data OK.
 */
#include "common.h"
#include "vu0.h"

typedef float Vec4[4];
typedef struct { float v[4]; } __attribute__((aligned(16))) Vec4s;
typedef struct {
    u8 pad000[0x1C0];
    Vec4 eye;     /* 0x1C0 */
    Vec4 at;      /* 0x1D0 */
    u8 pad1E0[0x40];
    float f220;   /* 0x220 */
    float f224;   /* 0x224 */
} Camera;
typedef struct {
    float eye[3]; /* 0x00 */
    float at[3];  /* 0x0C */
    float f18;    /* 0x18 */
    float f1C;    /* 0x1C */
} RelayKey;
typedef struct {
    u8 pad00[8];
    RelayKey *key;    /* 0x08 */
    Camera *cam;      /* 0x0C */
    Vec4s *pos;       /* 0x10 */
    Vec4 *mat;        /* 0x14 */
} RelayCam;

//@ func_00343A10 0x343a10
void func_00343A10(RelayCam *r) {
    Vec4 v;
    Camera *cam = r->cam;   /* cam before k: gives k = a3, cam = t0 */
    RelayKey *k = r->key;
    v[0] = k->eye[0];
    v[1] = k->eye[1];
    v[2] = k->eye[2];
    v[3] = 0.0f;
    vu0ApplyMatrix(v, r->mat, v);
    vu0AddVector(cam->eye, v, r->pos->v);
    v[0] = k->at[0];
    v[1] = k->at[1];
    v[2] = k->at[2];
    v[3] = 0.0f;
    vu0ApplyMatrix(v, r->mat, v);
    vu0AddVector(cam->at, v, r->pos->v);
    cam->f224 = k->f18;
    cam->f220 = k->f1C;
}
