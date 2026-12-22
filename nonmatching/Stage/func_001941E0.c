/* func_001941E0 - NON-MATCHING (Stage.c, parked in batch 12, moved here in batch 15).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/Stage/func_001941E0.c --diff
 */
/* PARKED func_001941E0 (0x1941E0, 0x110): 91.0% (7 bad, orig 67 comp 67).
   Residual: temporaries only - the original sets the constant 2 (v1) and loads D_0039C4EC
   into a0 before the base; ours loads D_0039C4EC into v1 and the 2 into v0. Batch 12: the
   mode local "int m = D_004E2DC0[0];" declared first fixed the a1/a2 (base / mode) swap
   (88.1% -> 91.0%). Static-callee / pass-through checks do not apply (void(void), only an
   extern callee). Tried: declaration orders, embedded "(m = ...) == 2", statement orders of
   m / base, record pointer vs indexed f2 (79% -> 88% in batch 11), struct base.
   Study 314 Part E (44 versions, no gain): all reads through D_004DEAB0's members = the same code
   as all through the arrays, mixed views load the word again (69 instructions). Better start:
   `base` assigned before `m` gives every instruction in order with only a1 / a2 swapped (88.1%, 8
   bad); regwhatif: m has to be numbered before base (declaration order, inline forms of base and no
   local for m do not do it). Next step: the header word D_0039C4EC[1] in a local, then m, then
   `base = t + 4` (untried). */

#include "common.h"
#include "types.h"
#include "Stage.h"
#include "linkdata.h"
#include "vu0.h"
#include "macros.h"

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

typedef QVec Vec;  /* include/types.h */
typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) Mat;

static inline f32 fabsf_ee(f32 x) {
    f32 r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* vertex/cell of the stage grid (SPR 0x7F0 array, (w+1) x (h+1), w/h = SPR 0x840/0x841) */
typedef struct {
    void *f00;          /* 0x00 */
    s16 f04;            /* 0x04 height */
    u8 f06;             /* 0x06 low 7 bits */
    u8 pad07[4];
    u8 f0B;             /* 0x0B flags */
    u8 f0C;             /* 0x0C low 7 bits */
    u8 b0D_0 : 2;       /* 0x0D */
    u8 b0D_2 : 3;       /* 0x0D bits 2-4 */
    u8 b0D_5 : 3;
    u8 b0E_0 : 3;       /* 0x0E bits 0-2 */
    u8 b0E_3 : 2;
    u8 b0E_5 : 1;       /* 0x0E bit 5 */
    u8 b0E_6 : 1;       /* 0x0E bit 6 */
    u8 b0E_7 : 1;
    u8 pad0F[4];
    u8 f13;             /* 0x13 flags */
} Cell; /* 0x14 */

/* block record (SPR 0x7F4 + 4*i arrays of 50 x 50) */
typedef struct {
    void *f00;          /* 0x00 */
    u8 pad04[2];
    u8 f06;             /* 0x06 low 7 bits */
    u8 b07_0 : 2;       /* 0x07 bits 0-1: used (bit 0: ...) */
    u8 b07_2 : 3;       /* 0x07 bits 2-4 */
    u8 b07_5 : 3;
    u8 pad08[3];
    u8 f0B;             /* 0x0B flags */
} Blk; /* 0x0C */

/* current camera (D_0039C4C0, types.h void *) */
typedef struct {
    u8 pad000[0x100];
    Mat m100;           /* 0x100 view matrix */
    u8 pad140[0x80];
    Vec v1C0;           /* 0x1C0 position (y = 0x1C4) */
    u8 pad1D0[0x10];
    Vec v1E0;           /* 0x1E0 */
    u8 pad1F0[8];
    f32 f1F8;           /* 0x1F8 */
    f32 f1FC;
    f32 f200;           /* 0x200 */
} Cam;

/* stage words in the game state (D_004E2DDC = D_004DEAB0 + 0x432C) */
typedef struct {
    u8 pad[0x432C];
    int ddc[5];         /* 0x432C */
} Gs432C;

typedef struct { u8 data[0x1E90]; } Rec1E90;
extern Rec1E90 D_004CAE20[2][5];
extern u32 *D_0039C4EC;
extern f32 D_0039BF7C;

/* defined further down in this file */
Blk *func_00194830(int i, int x, int z);
Cell *func_00194800(int x, int z);
void *func_00194940(int x, int z);
int func_00193770(void);

void func_00191550(int x);
void func_00197690(void);
int func_003525B0(int);
void func_00197790(int);
void func_0024F1C0(void);
void func_001FCA60(void);
void func_00197620(void);
void func_00205930(void);
void func_00197980(void);
void func_001FC4D0(void);
void func_00209DE0(void);
void func_00209910(int);
void func_00209000(void);
void func_0020A010(void);
void func_00209B20(void);
void func_002096E0(void);
void *func_002210F0(int a, int i);
f32 func_00208D40(int mode, u8 *a);
void func_00193370(int mode, u8 *a);
void func_00197210(int mode, f32 f);
void func_00195D40(int mode, u8 *a);
void func_00197070(int k);
void func_001FC720(void *t);
void func_00353CC0(void);
void func_00196A90(void);
void func_00194330(void);
void func_002BB8B0(int *p);
void func_00209C60(void);
void func_0020A0A0(void);
void func_00196250(void *p);
void func_00196450(void);
void func_001979D0(int a);
void func_00196EE0(void);
void func_002BB4A0(void);
void func_00194DE0(void);
int func_002090C0(int k, int r);
int func_002093D0(int k, int r);
int func_001948E0(void);
void func_001FC840(void);
int func_00196AA0(void *p);
void func_00196C20(u32 a, u32 b, u32 c);
void func_00197A10(int a);
void func_00193E10(void);
void func_00194080(int n);
void func_00196140(void);
void func_001961D0(void);
void func_00193D20(void);
void func_001941E0(void);
void func_00193CF0(void);
u8 func_00191880(int k, int m, u8 *pt);
u8 func_00191B40(int k, int m, u8 *pt);
u8 func_001920F0(int k, int m, u8 *pt);
u8 func_001927F0(int k, int m, u8 *pt);
u8 func_00192CE0(int k, int m, u8 *pt);
void func_002BA650(void);
void func_00250690(void);

//@ func_001941E0 0x1941e0
void func_001941E0(void) {
    int m = D_004E2DC0[0];
    u8 *base = (u8 *)D_0039C4EC[1] + 4;
    u8 *p;
    int k;
    Info64 *r;
    if (m == 2) {
        p = base + 0x1B0;
    } else {
        k = stg_cur();
        if (m == 2) {
            k = 0x54;
        } else if (m == 3) {
            k = 0x55;
        }
        r = &D_004C7844[0][k];
        p = base + r->f2 * 16;
    }
    func_00118BC0((void *)0x70000870, 0x330);
    func_00118BC0(D_004CAE20, 0x131A0);
    SPR(u8 *, 0xB50) = p;
    SPR(f32, 0x874) = 60.0f;
    SPR(f32, 0x878) = 1.0f / 60.0f;
}
