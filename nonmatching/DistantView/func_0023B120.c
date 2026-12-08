/* func_0023B120 (0x23B120, 0x700, DistantView) - PARKED, batch 10.
 * best 47.9% (303 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_movepostops off` around the
 * function (staging/fixes/DistantView__func_0023B120.c, applied here); without the two pragma lines it is the
 * older score below. If it matches one day, keep a comment saying the pragma matched it.
 * Harness: diff 325 bad, orig 445 / comp 451, 42.6%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/DistantView/func_0023B120.c --diff)
 * Draws the distant view: two DMA tags through a local copy of the SPR 0x158 packet pointer,
 * 18 vertex STQs from camera angles (func_0023ABD0) and a VU0 projection, a fog value
 * max(0, min(255, 255 * (1 - D_0039C648))) << 4 into every vertex.
 * VU0 blocks: CopyVector (loop + 1), SubVector, Normalize, ScaleVector, AddVector(&e, &d, &d),
 * ApplyMatrix (2), DivVector, Micro80 (base 0x70000000) - all recognised.
 * Non-VU0 asm helpers in the original: min.s / max.s (as SecretsScene's fminf_ee), and a
 * fabs as "mfc1 $t2; lui/ori $t1, 0x7FFFFFFF; and; mtc1" with fixed t1/t2 (dv_fabs below, an
 * asm guess; __fabsf goes through double, fptodp). Angle wrap = ModelManager's wrap_pi.
 * Residual: the compiled code needs one more s-register and f21 (frame 0x1E0 vs 0x1D0): the
 * packet pointer q is split into two registers around the first func_00100FB0 call; then most
 * of the function is offset by 0x10 / recoloured. Tried q/pk declaration order and placement.
 * Not tried: the PKT macros as in src/StgTexture.c (PKT32 through SPR each time). */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) DvVec;
void func_0023ABD0(f32 *yaw, f32 *pitch);
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
typedef struct { f32 stq[4]; u32 rgba[4]; int xyz[4]; } DvVtx3;   /* 0x30 */
typedef struct { u64 h[6]; DvVtx3 v[18]; } DvPkt3;                 /* 0x390 */
typedef struct { f32 s, t; } DvST;
extern DvPkt3 D_00599CF0[2];
extern u64 D_00599380[2];
extern f32 func_00100FA0(void);
extern u32 func_00100FB0(void);
extern u8 *func_002211D0(int, int);
extern void func_001D0060(int);
extern int D_0039C650;
/* D_0039C648: types.h (f32 [2]; batch 67: the local `f32` copy dropped, read as [0]) */
#define Q32(v) (*q++ = (u32)(v))
#define Q64(v) (*(u64 *)q = (v), q += 2)
static inline f32 dv_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 dv_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 dv_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__(".set noreorder\n"
        "mfc1 $10, %1\n"
        "lui $9, 0x7FFF\n"
        "ori $9, $9, 0xFFFF\n"
        "and $10, $10, $9\n"
        "mtc1 $10, %0\n"
        ".set reorder
" : "=f"(r) : "f"(x) : "$9", "$10");
    return r;
}
static inline f32 dv_wrap(f32 a) {
    if (3.1415927f < a) {
        return a - 6.2831855f;
    }
    if (!(-3.1415927f < a)) {
        return 6.2831855f + a;
    }
    return a;
}
#pragma push
#pragma opt_movepostops off
//@ func_0023B120 0x23B120
void func_0023B120(void) {
    DvPkt3 *pk = &D_00599CF0[SPR(int, 0x150)];
    u32 *q = SPR(u32 *, 0x158);
    f32 dt = func_00100FA0();
    DvVec m[4];
    DvVec vt[18];
    DvVec d;
    DvVec e;
    f32 yaw;
    f32 pitch;
    u32 i;
    f32 a, u0, v0;
    u8 *rgb;
    u8 *cam;
    u32 r;
    DvVec *p;
    DvST *st;

    if (D_004E2DC0[0] == 2) {
        return;
    }
    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else if (D_004E2F70[0] & 2) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = 0;
    }
    Q32(0x30000003);
    Q32(D_00599380);
    Q32(0x13000000);
    Q32(0x51000003);
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    r = func_00100FB0();
    Q64((u64)r | 0x3A000000 | ((u64)1 << 32));
    Q64(0x4E);
    func_0023ABD0(&yaw, &pitch);
    for (i = 0, p = vt; i < 18; i++, p++) {
        vu0CopyVector(p, (void *)0x700000C0);
    }
    vt[1].x = -64.0f;
    vt[0].x = -64.0f;
    for (i = 2, p = &vt[2]; i < 18; i++, p++) {
        p->x = 16.0f + vt[i - 2].x;
    }
    a = 4.0f * yaw;
    if (!(dv_fabs(a) <= 6.2831855f)) {
        a = a - 6.2831855f * (int)(a / 6.2831855f);
    }
    a = dv_wrap(a);
    u0 = 0.5f + 0.5f * (a / 3.1415927f);
    cam = D_0039C4C0;
    vu0CopyVector(&e, cam + 0x1C0);
    vu0SubVector(&d, cam + 0x1D0, cam + 0x1C0);
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    vu0ScaleVector(&d, &d, 30000.0f);
    vu0AddVector(&e, &d, &d);
    vu0ApplyMatrix(&e, cam + 0x100, &e);
    vu0DivVector(&e, &e, e.w);
    vt[0].y = -59.136f;
    vt[1].y = 59.136f;
    v0 = 1.0f - (e.y - (2048.0f - 0.5f * dt)) / dt;
    for (i = 2, p = &vt[2]; i < 18; i++, p++) {
        p->y = vt[i - 2].y;
    }
    vu0Micro80(m, (void *)0x70000000, -1.0f * *(f32 *)(cam + 0x220));
    for (i = 0, p = vt, st = (DvST *)pk->v[0].stq; i < 18; i++, p++, st = (DvST *)((u8 *)st + 0x30)) {
        vu0ApplyMatrix(p, m, p);
        p->x *= *(f32 *)(cam + 0x224) / 0.2617994f;
        p->x /= 256.0f;
        p->y /= 128.0f;
        p->x += u0;
        p->y += v0;
        *st = *(DvST *)p;
    }
    a = D_0039C648[0];
    rgb = func_002211D0(7, 0);
    pk->v[0].xyz[3] = pk->v[1].xyz[3] = (int)dv_max(0.0f, dv_min(255.0f, 255.0f * (1.0f - a))) << 4;
    for (i = 0; i < 18; i += 2) {
        pk->v[i].xyz[3] = pk->v[0].xyz[3];
        pk->v[i + 1].xyz[3] = pk->v[1].xyz[3];
    }
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    Q64((u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16));
    Q64(0x3D);
    Q32(0x30000039);
    Q32(pk);
    Q32(0x13000000);
    Q32(0x51000039);
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    r = func_00100FB0();
    Q64((u64)r | 0x3A000000);
    Q64(0x4E);
    SPR(u32 *, 0x158) = q;
    func_001D0060(0);
}
#pragma pop
