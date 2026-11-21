/* func_00343A10 - NON-MATCHING (parked in batch 2; notes from the attempt):
 * Harness now (exact original length, score = equal insns / longer side): 33 bad, orig 59 / compiled 56 insns, 52.5%.
 * PARKED func_00343A10 (0x343A10, 0xF0, VU0): best 37.5% (35 of 56 differ).
 * Two inlined VU0 helpers (sceVu0ApplyMatrix(v, m, v) and sceVu0AddVector(dst, v, pos) bodies).
 * MWCC accepts both GCC-style __asm__("..." : : "r"(p)) and asm { } blocks with VU0 mnemonics and
 * encodes them identically to the original, BUT it optimises inside them: it folds the
 * destination address into the store (sqc2 vf3, 0x1C0(a2) instead of addiu v1, t0, 0x1C0;
 * sqc2 vf3, 0(v1)), turns sqc2 vf6 + lqc2 vf1 of the same slot into vmove, and schedules C
 * loads across the asm. The second "v[3] = 0" is a swc1 of an mtc1-zero register in the
 * original (the first is sw zero). Needs the original helper macros/asm form; not found.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/RelayCamera/func_00343A10.c --diff
 */
#include "common.h"

#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define SCE_GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u64)(scax0) | ((u64)(scax1) << 16) | ((u64)(scay0) << 32) | ((u64)(scay1) << 48))
#define SCE_GS_SCISSOR_1 0x40

/* screen -> GS primitive coordinates (12.4 fixed point, offset 2048-256 / 2048-224) */
#define GS_X(x) (((x) << 4) + 0x7000)
#define GS_Y(y) (((y) << 4) + 0x7900)

typedef float Vec4[4];
typedef struct {
    float v[4];
} __attribute__((aligned(16))) Vec4s; /* aligned(16): copied with one lq/sq (MWCC honours it) */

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

typedef struct {
    u32 ofs;
    u32 size;
} PackEntry;

typedef struct {
    u32 count;
    PackEntry e[1];
} PackHeader;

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

extern void *func_001026A0(int arc, int idx, void *buf, int wait, u32 size, u32 ofs, char *file, int line);
extern void func_00102E90(void *);
extern u64 *func_001051D0(void);
extern void func_00105490(u64 *);
extern u64 *func_00105510(void);
extern void func_00105670(u64 *);
extern u64 *func_00106170(void);
extern void func_00106210(u64 *, int);
extern void func_001062E0(u64 *);
extern void func_00179AD0(void);
extern void func_00179EC0(Camera *);
extern void func_0017A1F0(Camera *);
extern void func_00191550(int);
extern void func_00193B30(int, Camera *);
extern void func_00196100(void);
extern void func_001FCB90(void);
extern u8 *func_002211D0(int, int);

extern Camera *D_0039C4C0; /* current camera */
extern int D_0039C650;
extern Camera *D_0039C7F0;  /* .sbss */
extern Vec4 D_005F3150[4];  /* .bss matrix */
extern Vec4s D_005F3190;    /* .bss */
extern Camera D_005F31A0;   /* .bss */
extern RelayCam D_005F33E0; /* .bss */

void func_00343710(int x, int y, int w, int h, int z);
void func_00343800(int x, int y, int w, int h);
void func_00343A10(RelayCam *r);
void func_00343B40(Camera *cam);

void func_00343B00(RelayCam *r);

inline void am(float *dst, Vec4 *mtx, float *src) {
    asm {
        lqc2 vf1, 0x0(mtx)
        lqc2 vf2, 0x10(mtx)
        lqc2 vf3, 0x20(mtx)
        lqc2 vf4, 0x30(mtx)
        lqc2 vf5, 0x0(src)
        vmulax.xyzw ACC, vf1, vf5x
        vmadday.xyzw ACC, vf2, vf5y
        vmaddaz.xyzw ACC, vf3, vf5z
        vmaddw.xyzw vf6, vf4, vf5w
        sqc2 vf6, 0x0(dst)
    }
}
inline void av(float *dst, float *sa, float *sb) {
    asm {
        lqc2 vf1, 0x0(sa)
        lqc2 vf2, 0x0(sb)
        vadd.xyzw vf3, vf1, vf2
        sqc2 vf3, 0x0(dst)
    }
}

//@ func_00343A10 0x343A10
void func_00343A10(RelayCam *r) {
    Vec4 v;
    RelayKey *k = r->key;
    Camera *cam = r->cam;
    v[0] = k->eye[0];
    v[1] = k->eye[1];
    v[2] = k->eye[2];
    v[3] = 0.0f;
    am(v, r->mat, v);
    av(cam->eye, v, r->pos->v);
    v[0] = k->at[0];
    v[1] = k->at[1];
    v[2] = k->at[2];
    v[3] = 0.0f;
    am(v, r->mat, v);
    av(cam->at, v, r->pos->v);
    cam->f224 = k->f18;
    cam->f220 = k->f1C;
}
