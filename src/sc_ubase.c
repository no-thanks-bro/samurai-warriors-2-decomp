#include "common.h"
#include "linkdata.h"
#include "sc_ubase.h"
#include "types.h"   /* func_00118E30 (memcpy) */
#include "vu0.h"
#include "Field.h"
#include "tu_0021DBE0.h"   /* func_0021E060 */

//@ func_0019A520 0x19a520
int func_0019A520(u32 i) {
    switch (i) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 9;
    case 8: return 0xA;
    case 9: return 0xB;
    case 10: return 0xC;
    case 11: return 0xD;
    case 12: return 0xE;
    case 13: return 0xF;
    case 14: return 0x11;
    case 15: return 0x12;
    case 16: return 0x13;
    case 17: return 0x14;
    case 18: return 0x15;
    case 19: return 0x16;
    case 20: return 0x17;
    case 21: return 0x18;
    case 22: return 0x19;
    case 23: return 0x1A;
    case 24: return 0x1B;
    case 25: return 0x1C;
    }
    return 0;
}

//@ func_0019A630 0x19a630
u8 *func_0019A630(u8 *src) {
    u32 i;
    UBaseRec *rec = &D_004C7850[0][0x24E];
    for (i = 0x24E; i < 0x252; i++, rec++) {
        func_00118E30(rec, src, sizeof(UBaseRec));
        src += sizeof(UBaseRec);
    }
    return src;
}

//@ func_0019A6A0 0x19a6a0
u8 *func_0019A6A0(u8 *dst) {
    u32 i;
    UBaseRec *rec = &D_004C7850[0][0x24E];
    for (i = 0x24E; i < 0x252; i++, rec++) {
        func_00118E30(dst, rec, sizeof(UBaseRec));
        dst += sizeof(UBaseRec);
    }
    return dst;
}

//@ func_0019A710 0x19a710
void func_0019A710(void) {
    func_00102E90(D_004C784C[0]);
}

//@ func_0019A730 0x19a730
void func_0019A730(void) {
    D_004C784C[0] = func_001026A0(1, 0x26, 0, 1, 0, 0, "sc_ubase.c", 0xF2);
    D_004C7850[0] = (UBaseRec *)((u8 *)D_004C784C[0] + 4);
}

/* func_0019A780: places a unit near (x, z) facing dir: first try straight ahead (VU0 sin/cos
   micro call 0x20), then a randomised ring search; the table values go through locals
   (A60 first) for the original register choice of the madd chain. Batch 10. */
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
/* func_0021E060: tu_0021DBE0.h (batch 95) */
/* func_0018FA80: Field.h */

#define SPR_RAND (*(u32 *)0x7000015C)

inline u32 ub_rand(void) {
    SPR_RAND = SPR_RAND * 0x41C64E6D + 0x3039;
    return (SPR_RAND >> 16) & 0xFFFF;
}

/* clamp to 0..0x63F; the MIN half spelled "> 0x63F ? 0x63F : v" (slti at, 0x640) */
#define UB_MIN(v) ((v) > 0x63F ? 0x63F : (v))
#define CLAMP_POS(v) (UB_MIN(v) > 0 ? UB_MIN(v) : 0)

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
    vu0Micro20(D_003772B0[obj->f0E], &s, &c);
    {
        f32 ta = D_00377A60[dir];
        f32 tb = D_00377A90[dir];
        p.x = b.x + 1000.0f * (s * tb + c * ta);
        p.z = b.z + 1000.0f * (c * tb - s * ta);
    }
    cp.x = (int)p.x / 5000;
    cp.z = (int)p.z / 5000;
    if (func_0018C5C0(&p.x) && func_0018C740(&p.x) && !func_0021E060((u8 *)&cp) && func_0018FA80((s8 *)&cb, (s8 *)&cp, 0) != 0xFFF) {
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
            if (func_0018C5C0(&p.x) && func_0018C740(&p.x) && !func_0021E060((u8 *)&cp) && func_0018FA80((s8 *)&cb, (s8 *)&cp, 0) != 0xFFF) {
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
