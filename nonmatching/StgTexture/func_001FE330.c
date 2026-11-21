/* func_001FE330 (0x1FE330, 0x1F0, StgTexture) - PARKED, batch 10. Class B.
 * Harness: diff 7 bad, orig 124 / comp 124, 95.2%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/StgTexture/func_001FE330.c --diff)
 * Object box -> grid cells. VU0: vu0InterVector x2 (SOLVED here: block exact), ScaleVector x2,
 * GrowBoxXZ - all exact. Fixed on the way: local order k0, k1, b, c (stack slots), the
 * one-ulp-low scale 0x3B03126E = `0.02f / 10.0f` (0.002f gives ...6F).
 * Residual (colouring): in the FIRST func_001946E0 call the 249.0001f constant gets f1 and
 * the two min.s results f2/f1 (original: f2, results f1/f0, trunc of x scheduled between
 * the min.s); the 2nd/3rd calls match. Tried int locals / a block for the first call's args,
 * volatile min.s. */
#include "common.h"
#include "types.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) StVec;
typedef struct { StVec a, b; } StBox;
typedef struct { u8 pad0[4]; u16 f4; u8 pad6[0x30 - 6]; u16 e[1]; } Rec2081F0;
extern void func_00196DB0(StBox *d, Obj70 *o, void *s);
extern void func_001946E0(u8 *out, int x, int z);
static inline f32 st_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 st_minv(f32 a, f32 b) {
    f32 r;
    __asm__ __volatile__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
//@ func_001FE330 0x1FE330
void func_001FE330(Obj70 *o, u8 *out, int flag) {
    u8 k0[2];
    u8 k1[2];
    StBox b;
    StVec c;
    int x, z;
    Rec2081F0 *r = func_002081F0(o->f54);
    func_00196DB0(&b, o, (u8 *)r + 0x10);
    vu0InterVector((u8 *)o + 0x40, &b.a, &b.b, 0.5f);
    vu0ScaleVector(&b.a, &b.a, 0.02f / 10.0f);
    vu0ScaleVector(&b.b, &b.b, 0.02f / 10.0f);
    vu0GrowBoxXZ(&b, &b, flag ? 0.5f : -0.0001f);
    vu0InterVector(&c, &b.a, &b.b, 0.5f);
    x = st_min(b.a.x, 249.0001f);
    z = st_min(b.a.z, 249.0001f);
    func_001946E0(k0, x, z);
    func_001946E0(k1, (int)st_min(b.b.x, 249.0001f), (int)st_min(b.b.z, 249.0001f));
    func_001946E0(out, (int)st_min(c.x, 249.0001f), (int)st_min(c.z, 249.0001f));
    o->f6C = k0[0];
    o->f6D = k0[1];
    o->f6E = k1[0];
    o->f6F = k1[1];
}
