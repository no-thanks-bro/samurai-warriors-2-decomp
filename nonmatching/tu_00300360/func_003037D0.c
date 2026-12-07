/* func_003037D0 - NON-MATCHING (batch 104, harness): 7 bad of 325 (98.2%), one extra insn.
 * orig 325 / compiled 326 insns. The only real difference: the original reads the player
 * list element with the frame offset folded into the load,
 *     addu a0, v0, sp ; lw a1, 0xD0(a0)
 * where MWCC here emits  addu a0, v0, sp ; addiu a0, a0, 0xD0 ; lw a1, 0(a0)
 * (the other 6 "bad" lines are branch offsets shifted by that insn).
 * The element read sits inside vu0CopyVector's asm operand (&D_00484350[lst[k]].f40); MWCC
 * folds the offset only when the read is in a value context (a struct assignment
 * v = D_00484350[lst[k]].f40 folds it but is no lq/sq a2 copy; k = lst[k]; as its own
 * statement folds it but moves &v and the D_00484350 base out of the original's order).
 * Tried (all the same 98.2% or worse): the read inline in the ?:, via a named k (int / u32),
 * *(lst + k), (&lst[0])[k], a block pointer src / Chara *ch, plain inline wrappers around
 * vu0CopyVector (void * / QVec * parameters, an index parameter), an asm copy with the
 * source operand first, byte-pointer and QVec-pointer arithmetic, lst as int[2] / int[3] /
 * T304Idx[3] / int[4] / a struct member, a pointer to lst for the stores, the store as
 * lst[cnt++] / lst[cnt] = i; cnt++ / *p++.
 * Matched parts kept below: the two nested if / else blocks (the shared "return 0" blocks
 * after each arm), col.n = 0 before col.f0 = r, n = col.n read once, the fx index added inside
 * an inline (two addiu: + 0x10, + i * 0x48, as tu_00151020.c's FXT).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_00300360/func_003037D0.c --diff
 */
#include "common.h"
#include "types.h"          /* Chara D_00484350, Rec240 D_004C4130, D_0039C4F0, QVec */
#include "vu0.h"
#include "macros.h"         /* SPR */
#include "MotionManager.h"  /* Eff */

/* from src/tu_00300360.c (the former src/tu_00302200.c) */
typedef enum { T304_0 } T304Idx;
typedef struct { u8 pad[0x230]; s8 b0 : 1; s8 rest : 7; u8 pad2[0xF]; } T304Cam;

/* a row of a spawner group (0x30), see src/tu_00300360.c */
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[2];
    f32 f04;
    f32 f08;            /* 0x08 mean x */
    f32 f0C;            /* 0x0C mean z */
    u8 d00;
    u8 d01;
    u8 d02;
    u8 d03;             /* 0x13 cell kind (func_00190F50) */
    u8 d04;
    u8 d05;             /* 0x15 effect record */
    u8 d06;             /* 0x16 0 = random cell, else near a player */
    u8 pad17;
    u16 d08;
    u16 d0A;
    f32 d0C;
    f32 d10, d14;
    f32 d18;
    f32 d1C;            /* 0x2C */
} T302Rec;

typedef struct {
    u8 *f0;             /* 0x00 */
    u16 n;              /* 0x04 */
    u16 list[0x15];     /* 0x06 */
} T302Col;

typedef struct { u8 pad[0x39]; u8 f39; u8 pad3A[0xE]; } T302Fx;
typedef struct { f32 x; f32 z; } T302XZ;

int func_00190F50(u8 *cell, u8 k);
void func_001907E0(int (*fn)(u8 *cell, T302Col *c), T302Col *c);
void func_00191510(T302XZ *d, QVec *pos);
f32 func_00193780(int i);
float func_001FA700(void *p);
f32 func_00300360(f32 lo, f32 hi);
int func_00302F90(u8 *cell, T302Col *c);    /* static in the unit */
Eff *func_00303D30(T302Fx *a, QVec *pos, QVec *dir, f32 t);

static inline u32 t302_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

static inline T302Fx *t302_fx(T302Fx *t, int i)
{
    return &t[i];
}

//@ func_003037D0 0x3037D0
Eff *func_003037D0(T302Rec *r)
{
    u8 cell[2];
    int lst[2];
    T302XZ xz;
    QVec w;
    QVec v;
    QVec d;
    T302Col col;
    T302Fx *fx = t302_fx((T302Fx *)((u8 *)D_0039C4F0 + 0x10), r->d05);

    if (r->d06 == 0) {
        u8 *c;
        int n;
        col.n = 0;
        col.f0 = (u8 *)r;
        func_001907E0(func_00302F90, &col);
        n = col.n;
        if (n > 0) {
            c = (u8 *)&col.list[n ? t302_rand() % n : 0];
            v.x = c[0] * 5000 + t302_rand() * 5000 / 0xFFFF;
            v.y = func_00193780(0);
            v.z = c[1] * 5000 + t302_rand() * 5000 / 0xFFFF;
            v.w = 1.0f;
            v.y = func_001FA700(&v);
        } else {
            return 0;
        }
    } else {
        T304Idx i;
        int cnt = 0;
        int k;
        for (i = 0; i < 2; i++) {
            if (((T304Cam *)D_004C4130)[i].b0) {
                func_00191510(&xz, &D_00484350[i].f40);
                cell[0] = (int)xz.x / 5000;
                cell[1] = (int)xz.z / 5000;
                if (func_00190F50(cell, r->d03)) {
                    lst[cnt++] = i;
                }
            }
        }
        if (cnt != 0) {
            k = cnt ? t302_rand() % cnt : 0;
            vu0CopyVector(&v, &D_00484350[lst[k]].f40);   /* the unfolded 0xD0 */
            v.x += 2000.0f * func_00300360(-1.0f, 1.0f);
            v.z += 2000.0f * func_00300360(-1.0f, 1.0f);
            xz.x = v.x;
            xz.z = v.z;
            cell[0] = (int)xz.x / 5000;
            cell[1] = (int)xz.z / 5000;
            if (func_00190F50(cell, r->d03)) {
                v.y = func_001FA700(&v);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    vu0CopyVector(&w, (void *)0x70000030);
    w.x = r->f08;
    w.z = r->f0C;
    vu0SubVector(&d, &v, &w);
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    return func_00303D30(fx, &v, &d, r->d1C);
}
