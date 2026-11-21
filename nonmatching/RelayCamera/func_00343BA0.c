/* func_00343BA0 - NON-MATCHING (parked in batch 2; notes from the attempt):
 * Harness now (exact original length, score = equal insns / longer side): 30 bad, orig 63 / compiled 67 insns, 58.2%.
 * PARKED func_00343BA0 (0x343BA0, 0x100, VU0): best 55.2% (30 of 63 differ).
 * Inlined sceVu0UnitMatrix body + a rotation through VU0 micro subroutine 0x70
 * (qmtc2.ni / vcallms 0x70 / qmfc2.i, the float angle moved to a GPR with mfc1).
 * Residuals: the original forwards the just-stored r->pos / r->mat values into the struct copy
 * and the first asm (no reload), mine reloads them; the angle GPR is t1 in the original (v1 here)
 * and the qmtc2.ni is scheduled later. aligned(16) on Vec4s fixed the lq/sq copy and the
 * parameter registers.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/RelayCamera/func_00343BA0.c --diff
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

inline void vu0UnitMatrix(Vec4 *m) {
    __asm__ volatile(
        "vsub.xyzw $vf1, $vf0, $vf0\n"
        "vadd.w $vf1, $vf1, $vf0\n"
        "vmr32.xyzw $vf2, $vf1\n"
        "vmr32.xyzw $vf3, $vf2\n"
        "vmr32.xyzw $vf4, $vf3\n"
        "sqc2 $vf1, 0x30(%0)\n"
        "sqc2 $vf2, 0x20(%0)\n"
        "sqc2 $vf3, 0x10(%0)\n"
        "sqc2 $vf4, 0x0(%0)\n"
        : : "r"(m));
}

/* rotation about one axis by a VU0 micro subroutine at 0x70 */
inline void vu0RotMatrix70(Vec4 *m, float rot) {
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%0)\n"
        "lqc2 $vf17, 0x10(%0)\n"
        "lqc2 $vf18, 0x20(%0)\n"
        "lqc2 $vf19, 0x30(%0)\n"
        "qmtc2.ni %1, $vf1\n"
        "vcallms 0x70\n"
        "qmfc2.i %1, $vf1\n"
        "sqc2 $vf16, 0x0(%0)\n"
        "sqc2 $vf17, 0x10(%0)\n"
        "sqc2 $vf18, 0x20(%0)\n"
        "sqc2 $vf19, 0x30(%0)\n"
        : : "r"(m), "r"(rot));
}

//@ func_00343BA0 0x343BA0
void func_00343BA0(Vec4s *pos, int idx, float rot) {
    RelayCam *const r = &D_005F33E0;
    D_0039C7F0 = 0;
    func_00343B00(r);
    r->cam = &D_005F31A0;
    func_00179EC0(&D_005F31A0);
    func_00343B40(r->cam);
    r->pos = &D_005F3190;
    *r->pos = *pos;
    r->key = (RelayKey *)((u8 *)r->buf + r->buf->e[0].ofs) + idx;
    r->mat = D_005F3150;
    vu0UnitMatrix(r->mat);
    vu0RotMatrix70(r->mat, rot);
}
