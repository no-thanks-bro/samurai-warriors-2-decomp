/* 2026-11-30 batch 79 (rule candidates of batch 76, 4 runs, ~27 versions): two-definition sums
   (`yh = y; yh = yh + h;`), two-definition or operands, seven or-tree shapes with z first / last,
   the y terms as locals before the stores (gets the or operands in the original order but the
   result in the other register: 87.9%) - none beats 96.6%. The or operand order and the x / y
   chain schedule stay tied. 0x343800 (same class) not retried. */
/* func_00343710 - NON-MATCHING (parked in batch 2; notes from the attempt):
 * Harness now (exact original length, score = equal insns / longer side): 2 bad, orig 58 / compiled 58 insns, 96.6%.
 * PARKED func_00343710 (0x343710, 0xF0): best 96.6% (2 of 58 instructions differ).
 * Residual: the two "x | y<<16" ORs have swapped operands (or a0,a1,a0 instead of or a0,a0,a1).
 * Sony's operand order (SCE_GS_SET_XYZ) gets the ORs right but schedules the x+w chain before
 * y+h, which swaps the s1/s5 parameter registers (41%). Putting the y term first (XYZ_YX below)
 * gets the schedule and registers right but flips the ORs. ~10 variants tried (statement order,
 * locals, macro groupings, inline function, constant-first adds): see docs/notes/batch2.md.
 * PARKED func_00343800 (0x343800, 0x1A0): best 92.1% (8 of 101): the same OR flip, plus the
 * CSE'd sums x+w / y+h land in s6/s7 swapped; with SCE_GS_SET_XYZ 77.2%.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/RelayCamera/func_00343710.c --diff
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

#define XYZ_YX(x, y, z) (((u64)(y) << 16) | (u64)(x) | ((u64)(z) << 32))

//@ func_00343710 0x343710
void func_00343710(int x, int y, int w, int h, int z) {
    u64 *p = func_00106170();
    func_00106210(p, z);
    p[8] = XYZ_YX(GS_X(x), GS_Y(y), z);
    p[9] = XYZ_YX(GS_X(x + w), GS_Y(y + h), z);
    func_001062E0(p);
}
