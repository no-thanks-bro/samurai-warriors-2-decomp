/* func_001B4B70 - NON-MATCHING: 3 bad of 21 (85.7%), register only.
 * Harness now (exact original length, score = equal insns / longer side): 3 bad, orig 21 / compiled 21 insns, 85.7%.
 * The original loads q->f1A into $a1 (q's own register); MWCC here always picks $a0
 * (lbu/beqz/beq use a0 instead of a1). Everything else identical.
 * Tried (all a0): u8 *q / struct Q *q, early returns, nested ifs, local u8/int x
 * (outer and inner scope), inline helpers on q / on the u8 (if/return and ternary:
 * those add 5 insns), switch on q->f1A (case orders 0/0xFF and 0xFF/0).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/Bullet/func_001B4B70.c --diff
 */
#include "common.h"
#include "linkdata.h"

typedef struct { f32 x, y, z, w; } BulletVec;

/* Model instance (0x170 bytes) from the 0x14Fxxx module; same "used" bit as
 * HorseInst in HorseModel.c. */
typedef struct {
    u8 pad000[0x168];
    s8 used : 1;        /* 0x168 bit 0 */
    u8 pad169[7];
} BulletInst;

typedef struct {
    u8 pad00[0x30];
    int f30;            /* 0x30: bit 25 tested by func_001B4A30 */
} BulletOwner;

/* Bullet object (size >= 0xBC) [V offsets]. */
typedef struct {
    u8 pad00[0x30];
    BulletVec f30;      /* 0x30: position (passed as a vector) */
    u8 pad40[0x30];
    BulletOwner *f70;   /* 0x70 */
    u8 pad74[4];
    f32 f78;            /* 0x78 */
    u8 pad7C[4];
    f32 f80;            /* 0x80 */
    u8 pad84[4];
    void *f88;          /* 0x88: handle released with func_0016B1C0 */
    s8 b0 : 1;          /* 0x8C bit 0 */
    s8 b1 : 1;          /* 0x8C bit 1 */
    s8 b2 : 1;          /* 0x8C bit 2 */
    s8 b3 : 1;          /* 0x8C bit 3 */
    int f90;            /* 0x90 */
    s16 pad94;
    s16 f96;            /* 0x96 */
    int f98;            /* 0x98 */
    int f9C;            /* 0x9C */
    BulletInst *fA0;    /* 0xA0 */
    int fA4;            /* 0xA4 */
    int padA8;
    int fAC;            /* 0xAC */
    u64 fB0;            /* 0xB0 */
    int fB8;            /* 0xB8 */
} Bullet;


extern void func_0015E9D0(int *);
extern void func_002EACD0(int, int, BulletVec *);

//@ func_001B4B70 0x1b4b70
void func_001B4B70(Bullet *p, u8 *q) {
    int tmp;
    if (q != NULL && q[0x1A] != 0 && q[0x1A] != 0xFF) {
        func_0015E9D0(&tmp);
        func_002EACD0(tmp, 0, &p->f30);
    }
}
