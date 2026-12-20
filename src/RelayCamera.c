/* RelayCamera.c -- 0x343710-0x343F40 (13 functions, 0x830 bytes).
   Batch 2 decomp, promoted to src/; functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 13/13 MATCH - complete since batch 267 (func_00343800 from study 290's fix file;
   docs/notes/batch290.md).

   Data owned by this unit:
     .rodata 0x3995F0 (0xE, align 8)  "RelayCamera.c" -- emitted by func_003439A0
     .sbss   0x39C7F0 int             D_0039C7F0, saved current camera (only used here -> static?)
     .bss    0x5F3150 (0x40)          D_005F3150, matrix (VU0, 16-aligned)
             0x5F3190 (0x10)          D_005F3190, position vector
             0x5F31A0 (0x240)         D_005F31A0, camera object (layout partly below)
             0x5F33E0 (0x1C)          D_005F33E0, RelayCam state -- unit .bss ends at 0x5F3400
   Not owned: D_0039C4C0 (current camera pointer, 184 refs), D_0039C650 (int, 27 refs). */

#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "types.h"
#include "Stage.h"
#include "vu0.h"
#include "RelayCamera.h"
#include "MotionManager.h"
#include "StgTexture.h"
#include "StgAmbient.h"    /* func_002211D0 (batch 89) */

#define SCE_GS_SCISSOR_1 0x40

/* screen -> GS primitive coordinates (12.4 fixed point, offset 2048-256 / 2048-224) */
#define GS_X(x) (((x) << 4) + 0x7000)
#define GS_Y(y) (((y) << 4) + 0x7900)

typedef float Vec4[4];
/* Vec4s, func_00343BA0: include/RelayCamera.h */

/* camera object at 0x5F31A0 (0x240 bytes); only the fields used here */
typedef struct {
    u8 pad0[0x1C0];
    Vec4 eye;     /* 0x1C0 */
    Vec4 at;      /* 0x1D0 */
    u8 pad1E0[0x18];
    float f1F8;   /* 0x1F8 */
    float f1FC;   /* 0x1FC */
    float f200;   /* 0x200 */
    float f204;   /* 0x204 */
    u8 pad208[0x10];
    float f218;   /* 0x218 */
    float f21C;   /* 0x21C */
    float f220;   /* 0x220 */
    float f224;   /* 0x224 */
    u8 pad228[4];
    float f22C;   /* 0x22C */
    u8 pad230[0x10];
} Camera;

/* one key of the relay camera data, 0x20 bytes */
typedef struct {
    float eye[3]; /* 0x00 */
    float at[3];  /* 0x0C */
    float f18;    /* 0x18 -> cam->f224 */
    float f1C;    /* 0x1C -> cam->f220 */
} RelayKey;

/* 0x5F33E0, 0x1C bytes */
typedef struct {
    float t;          /* 0x00 frame counter */
    float t2;         /* 0x04 */
    RelayKey *key;    /* 0x08 */
    Camera *cam;      /* 0x0C */
    Vec4s *pos;       /* 0x10 */
    Vec4 *mat;        /* 0x14 */
    PackHeader *buf;  /* 0x18 LINKDATA BNS 0x36 -- not cleared by func_00343B00 */
} RelayCam;

/* func_00105490: types.h (batch 46) */
/* func_00105670: types.h (batch 77) */
/* func_00106170 / func_00106210 / func_001062E0: types.h */
/* func_00179AD0: MotionManager.h, func_001FCB90: StgTexture.h (batch 60) */
/* func_00179EC0 / func_0017A1F0: MotionManager.h on MmCam * (batch 67; Camera is cast) */
/* func_002211D0: StgAmbient.h (batch 89) */

/* D_0039C650: types.h (batch 60) */
extern Camera *D_0039C7F0;  /* .sbss */
extern Vec4 D_005F3150[4];  /* .bss matrix */
extern Vec4s D_005F3190;    /* .bss */
extern Camera D_005F31A0;   /* .bss */
extern RelayCam D_005F33E0; /* .bss */

void func_00343710(int x, int y, int w, int h, int z);
void func_00343800(int x, int y, int w, int h);
static void func_00343A10(RelayCam *r);
static void func_00343B40(Camera *cam);

void func_00343B00(RelayCam *r);

/* func_00343710 (RelayCamera, 0xF0) - MATCH, batch 288 Part C (study): the y term of each GS XYZ word in an s64 local, b = (u64)GS_Y(y) << 16; p[8] = (u64)GS_X(x) | b | ((u64)z << 32); and for the second word x + w in an int local, a = x + w; d = (u64)GS_Y(y + h) << 16; p[9] = (u64)GS_X(a) | d | ((u64)z << 32); - the or takes the x term as rs (the original or a0, a0, a1) while the y chain keeps its schedule. tools/regwhatif.py: operand order only. With x + w written in place the second or keeps the local first; u64 locals or the y term reused (one variable for both words) put the local first. Check: tools/dk.sh python3 tools/mwcc_try.py src/RelayCamera.c --variants staging/fixes/RelayCamera__func_00343710.c */

//@ func_00343710 0x343710
void func_00343710(int x, int y, int w, int h, int z) {
    u64 *p = func_00106170();
    s64 b;
    s64 d;
    int a;
    func_00106210(p, z);
    b = (u64)GS_Y(y) << 16;
    p[8] = (u64)GS_X(x) | b | ((u64)z << 32);
    a = x + w;
    d = (u64)GS_Y(y + h) << 16;
    p[9] = (u64)GS_X(a) | d | ((u64)z << 32);
    func_001062E0(p);
}
/* func_00343800 (0x1A0) - MATCH, batch 290 Part A (study; put in by batch 267): the scissor
   word in two locals - the first three terms accumulated in f, the yh << 48 term in e,
   s[2] = f | e - so the last or takes the accumulated word as rs, as the original. The
   macro or the four terms in one expression keep yh << 48 as rs (99.0%;
   docs/notes/batch290.md). */

//@ func_00343800 0x343800
void func_00343800(int x, int y, int w, int h) {
    u64 *s = func_001051D0();
    u64 *p = func_00105510();
    u8 *c = func_002211D0(7, 0);
    int xw;
    int yh;
    s64 b;
    s64 d;
    s64 e;
    s64 f;
    p[3] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0x80, 0x3F800000);
    b = (u64)GS_Y(y) << 16;
    p[4] = (u64)GS_X(x) | b | ((u64)0xFFFF << 32);
    yh = y + h;
    xw = x + w;
    d = (u64)GS_Y(yh) << 16;
    p[5] = (u64)GS_X(xw) | d | ((u64)0xFFFF << 32);
    func_00105670(p);
    func_00343710(x, y, w, h, 0);
    f = (u64)x | ((u64)xw << 16) | ((u64)y << 32);
    e = (u64)yh << 48;
    s[2] = f | e;
    s[3] = SCE_GS_SCISSOR_1;
    func_00105490(s);
}

//@ func_003439A0 0x3439A0
void func_003439A0(void) {
    func_00343B00(&D_005F33E0);
    D_005F33E0.buf = func_001026A0(1, 0x36, 0, 1, 0, 0, "RelayCamera.c", 79);
}

//@ func_003439F0 0x3439F0
void func_003439F0(void) {
    func_00102E90(D_005F33E0.buf);
}

//@ func_00343A10 0x343A10
static void func_00343A10(RelayCam *r) {
    Vec4 v;
    Camera *cam = r->cam;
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

//@ func_00343B00 0x343B00
void func_00343B00(RelayCam *r) {
    r->t = 0;
    r->t2 = 0;
    r->key = 0;
    r->cam = 0;
    r->pos = 0;
    r->mat = 0;
}

//@ func_00343B20 0x343B20
void func_00343B20(void) {
    func_00343B00(&D_005F33E0);
}

//@ func_00343B40 0x343B40
static void func_00343B40(Camera *cam) {
    cam->f200 = 2212.8f;
    cam->f204 = 2066.4f;
    cam->f1F8 = 153.6f;
    cam->f1FC = 44.8f;
    cam->f218 = 1868.7688f;
    cam->f21C = 1958.3688f;
    cam->f22C = 22.4f;
}

//@ func_00343BA0 0x343BA0
void func_00343BA0(Vec4s *pos, int idx, float rot) {
    RelayCam *const r = &D_005F33E0;
    D_0039C7F0 = 0;
    func_00343B00(r);
    r->cam = &D_005F31A0;
    func_00179EC0((MmCam *)&D_005F31A0);
    func_00343B40(r->cam);
    r->pos = &D_005F3190;
    vu0CopyVector(r->pos, pos);
    r->key = (RelayKey *)((u8 *)r->buf + r->buf->e[0].ofs) + idx;
    r->mat = D_005F3150;
    vu0UnitMatrix(r->mat);
    vu0Micro70(r->mat, r->mat, rot);
}

//@ func_00343CA0 0x343CA0
int func_00343CA0(float dt) {
    RelayCam *r = &D_005F33E0; /* needed: direct D.t accesses each get their own lui */
    if (r->cam == 0) {
        return 0;
    }
    r->t += dt;
    r->t2 += dt;
    return r->t < 200.0f;
}

//@ func_00343D00 0x343D00
static void func_00343D00(void) {
    func_00343A10(&D_005F33E0);
    func_0017A1F0((MmCam *)D_005F33E0.cam);
    D_0039C650 = 2;
    func_00193B30(4, D_005F33E0.cam);
    D_0039C7F0 = D_0039C4C0;
    D_0039C4C0 = D_005F33E0.cam;
}

//@ func_00343D60 0x343D60
void func_00343D60(void) {
    int x, y, w, h;
    RelayCam *r = &D_005F33E0;
    if (r->cam == 0) {
        return;
    }
    func_00343D00();
    x = 344;
    y = 108;
    if (r->t < 12.0f) {
        w = 153.6f * r->t / 12.0f;
        h = 44.8f * r->t / 12.0f;
        x += (153 - w) >> 1;
        y += (44 - h) >> 1;
    } else if (188.0f < r->t) {
        float t = 200.0f - r->t;
        w = 153.6f * t / 12.0f;
        h = 44.8f * t / 12.0f;
        x += (153 - w) >> 1;
        y += (44 - h) >> 1;
    } else {
        w = 153;
        h = 44;
    }
    D_0039C650 = 2;
    func_00343800(x, y, w, h);
    func_00191550(4);
    func_00196100();
    func_001FCB90();
    func_00179AD0();
    func_00343710(x, y, w, h, 0xFFF5);
    D_0039C4C0 = D_0039C7F0;
}

//@ func_00343F20 0x343F20
void func_00343F20(void) {
    func_00343B20();
    D_0039C7F0 = 0;
}
