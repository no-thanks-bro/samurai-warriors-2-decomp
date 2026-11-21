/* func_00343BA0 (0x343ba0, RelayCamera) - MATCH with staging/vu0/vu0.h
 * Harness: func_00343BA0 MATCH 0 bad orig 63 comp 63 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/RelayCamera__func_00343BA0.c --data)
 * VU0 helpers: vu0CopyVector, vu0UnitMatrix, vu0Micro70 (d == m).
 * What must change in the unit's source: src/RelayCamera.c: with vu0.h included, replace INCLUDE_ASM(..., func_00343BA0) by the
 * function below (unit types/externs already exist; check PackHeader's real field names);
 * delete nonmatching/RelayCamera/func_00343BA0.c. Checked in place: 11/11 MATCH, data OK.
 */
#include "common.h"
#include "vu0.h"

typedef float Vec4[4];
typedef struct { float v[4]; } __attribute__((aligned(16))) Vec4s;
typedef struct { u8 pad[0x240]; } Camera;
typedef struct { u8 pad[0x20]; } RelayKey;
typedef struct { u32 ofs; u32 size; } PackEntry;      /* include/types.h */
typedef struct { u32 count; PackEntry e[1]; } PackHeader;
typedef struct {
    u8 pad00[8];
    RelayKey *key;    /* 0x08 */
    Camera *cam;      /* 0x0C */
    Vec4s *pos;       /* 0x10 */
    Vec4 *mat;        /* 0x14 */
    PackHeader *buf;  /* 0x18 */
} RelayCam;
extern Camera *D_0039C7F0;
extern Vec4 D_005F3150[4];
extern Vec4s D_005F3190;
extern Camera D_005F31A0;
extern RelayCam D_005F33E0;
extern void func_00179EC0(Camera *);
void func_00343B00(RelayCam *r);
void func_00343B40(Camera *cam);

//@ func_00343BA0 0x343ba0
void func_00343BA0(Vec4s *pos, int idx, float rot) {
    RelayCam *const r = &D_005F33E0;
    D_0039C7F0 = 0;
    func_00343B00(r);
    r->cam = &D_005F31A0;
    func_00179EC0(&D_005F31A0);
    func_00343B40(r->cam);
    r->pos = &D_005F3190;
    vu0CopyVector(r->pos, pos);
    r->key = (RelayKey *)((u8 *)r->buf + r->buf->e[0].ofs) + idx;
    r->mat = D_005F3150;
    vu0UnitMatrix(r->mat);
    vu0Micro70(r->mat, r->mat, rot);
}
