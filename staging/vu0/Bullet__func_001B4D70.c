/* func_001B4D70 (0x1b4d70, Bullet) - MATCH with staging/vu0/vu0.h
 * Harness: func_001B4D70 MATCH 0 bad orig 69 comp 69 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/Bullet__func_001B4D70.c --data)
 * VU0 helpers: vu0ApplyMatrix, vu0FTOI4Vector (into the SPR packet), vu0Micro50.
 * What must change in the unit's source: src/Bullet.c: with vu0.h included (see func_001B4BD0), replace INCLUDE_ASM(...,
 * func_001B4D70) by the function below (unit types; SPR/PKT macros as in src/StgTexture.c;
 * the externs D_0039C4C0, D_00484300, func_001C5C10, func_0014FD40).
 * Checked in place: unit copy 7/7 MATCH, data OK.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) BulletVec;
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
typedef struct { u8 pad[0x168]; } BulletInst;   /* 0x120: matrix, 0x150: its row 3 */
typedef struct {
    u8 pad00[0x30];
    BulletVec f30;      /* 0x30 */
    u8 pad40[0x60];
    BulletInst *fA0;    /* 0xA0 */
} Bullet;
extern void *D_0039C4C0;            /* .sbss: view matrix pointer */
extern f32 func_001C5C10(f32, f32);
extern void func_0014FD40(BulletInst *);
extern BulletVec D_00484300;

//@ func_001B4D70 0x1b4d70
void func_001B4D70(Bullet *p, f32 a) {
    BulletVec t;
    if (p->fA0 != NULL) {
        f32 w;
        u32 *q;
        vu0ApplyMatrix(&t, D_0039C4C0, (u8 *)p->fA0 + 0x150);
        w = func_001C5C10(t.z, a);
        q = PKT_SP;             /* two words through a local pointer, then PKT32 */
        *q++ = 0x10000001;
        *q++ = 0;
        PKT_SP = q;
        PKT32(0);
        PKT32(0x6C010001);
        D_00484300.w = w;
        vu0FTOI4Vector(PKT_SP, &D_00484300);
        PKT_SP += 4;
        vu0Micro50((u8 *)p->fA0 + 0x120, (void *)0x700000C0, &p->f30);
        func_0014FD40(p->fA0);
    }
}
