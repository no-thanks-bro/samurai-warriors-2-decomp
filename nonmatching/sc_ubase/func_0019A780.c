/* func_0019A780 - NON-MATCHING: 123 bad of 354 (67.5%). Time-boxed (5 runs).
 * Harness now (exact original length, score = equal insns / longer side): 123 bad, orig 354 / compiled 379 insns, 73.4%.
 * Structure is right (first try at the probe, two-level retry loop with the scratchpad
 * rand() at 0x7000015C, CLAMP to 0..0x63F, /5000 cells). Residuals:
 *  - the VU0 sin/cos block (vcallms 0x20) gets a nop between "mfc1 $9" and "qmtc2.ni $9":
 *    the same unsolved MWCC asm hazard nop as nonmatching/Bullet/func_001B4BD0.c;
 *  - prologue: the original computes both 100.0f*x / 100.0f*z first (100.0f and the
 *    5000 magic number materialised once) and stores b.x/b.z late; this C materialises
 *    them twice and leaves two dead "li 0x1388";
 *  - stack/locals: b at 0x78, p at 0x80, cb at 0x88, cp at 0x8C (declaration order here
 *    gives that), but MWCC re-reads b from the stack where the original keeps f2/f6.
 * Tried: float arrays (67.2%), scalars bx/bz (55.9%, MWCC moves them to f20/f21),
 * structs {x,z} (67.5%), s8 vs u8 cells, product order in the madd chain (no change).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/sc_ubase/func_0019A780.c --diff
 */
#include "common.h"
#include "linkdata.h"
#include "sc_ubase.h"
#include "macros.h"


typedef struct {
    u8 pad00[2];
    s16 x;          /* 0x02 */
    s16 z;          /* 0x04 */
    u8 pad06[8];
    u8 f0E;         /* 0x0E: angle index */
} UbObj;

extern f32 D_003772B0[];        /* angle table (another unit's .rodata) */
extern const f32 D_00377A60[];
extern const f32 D_00377A90[];
extern const int D_00377AC0[8];
extern const int D_00377AE0[8];
extern int func_0018C5C0(f32 *p);
extern int func_0018C740(f32 *p);
extern int func_0021E060(s8 *cell);
extern u16 func_0018FA80(s8 *from, s8 *to, int flag);

#define SPR_RAND (*(u32 *)0x7000015C)

inline u32 ub_rand(void) {
    SPR_RAND = SPR_RAND * 0x41C64E6D + 0x3039;
    return (SPR_RAND >> 16) & 0xFFFF;
}

#define CLAMP_POS(v) (MIN((v), 0x63F) > 0 ? MIN((v), 0x63F) : 0)

typedef struct { f32 x, z; } UbPos;
typedef struct { u8 x, z; } UbCell;
//@ func_0019A780 0x19a780
int func_0019A780(UbObj *obj, int dir, int x, int z) {
    UbCell cp;
    UbCell cb;
    UbPos p;
    UbPos b;
    f32 s, c;
    u32 r;
    int i, j, k;
    u32 r2;
    s16 v;

    b.x = 100.0f * x;
    b.z = 100.0f * z;
    cb.x = (int)b.x / 5000;
    cb.z = (int)b.z / 5000;
    __asm__ __volatile__(
        "mfc1 $9, %2\n"
        "qmtc2.ni $9, $vf1\n"
        "vcallms 0x20\n"
        "qmfc2.i $9, $vf1\n"
        "mtc1 $9, %0\n"
        "qmfc2.ni $9, $vf2\n"
        "mtc1 $9, %1\n"
        : "=f"(s), "=f"(c) : "f"(D_003772B0[obj->f0E]) : "$9");
    p.x = b.x + 1000.0f * (c * D_00377A60[dir] + s * D_00377A90[dir]);
    p.z = b.z + 1000.0f * (c * D_00377A90[dir] - s * D_00377A60[dir]);
    cp.x = (int)p.x / 5000;
    cp.z = (int)p.z / 5000;
    if (func_0018C5C0(&p.x) && func_0018C740(&p.x) && !func_0021E060((s8 *)&cp) && func_0018FA80((s8 *)&cb, (s8 *)&cp, 0) != 0xFFF) {
        v = p.x / 100.0f;
        obj->x = CLAMP_POS(v);
        v = p.z / 100.0f;
        obj->z = CLAMP_POS(v);
        return 1;
    }
    r = ub_rand() % 5;
    for (i = 0; i < 5; i++) {
        k = (int)(r + i) % 5;
        r2 = ub_rand() & 7;
        for (j = 0; j < 8; j++) {
            int d = (int)(r2 + j) % 8;
            p.x = b.x + k * D_00377AC0[d] * 1000;
            p.z = b.z + k * D_00377AE0[d] * 1000;
            cp.x = (int)p.x / 5000;
            cp.z = (int)p.z / 5000;
            if (func_0018C5C0(&p.x) && func_0018C740(&p.x) && !func_0021E060((s8 *)&cp) && func_0018FA80((s8 *)&cb, (s8 *)&cp, 0) != 0xFFF) {
                v = p.x / 100.0f;
                obj->x = CLAMP_POS(v);
                v = p.z / 100.0f;
                obj->z = CLAMP_POS(v);
                return 1;
            }
        }
    }
    return 0;
}
