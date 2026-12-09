/* func_00280520 (0x280520, 0x440) -- PARKED, batch 145: best 95.5% (17 bad, comp 269 vs orig 269).
   Re-run (against the INCLUDE_ASM line of src/tu_0027C110.c):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants nonmatching/tu_0027C110/func_00280520.c --short
   The twin of func_00280960 (see its parked file for what decided the form): the owner test
   the other way round (`j != owner`), func_00288B30's result kept (`if (!(r = ...))` - a
   separate statement tests s1 after the move: 92.3%), func_00288060(7, 1) and with r >= 4
   func_002879C0(5, 1, j), the price * 1.2f, effect 0xAA, SE 6, func_00288DB0, and at the end
   r stored to *out when out is set. 4 runs (the twin form at once: 92.3% -> 95.5%).
   Residual: the same as func_00280960's - the size byte loaded once in the original (after
   the flag byte's store), twice here. Solve it there and copy it here. No pragma of
   tools/pragma_variants.py changes it.
   Batch 152: the lead of 0x284FB0 (one load of the size byte for both selections) was run on
   the twin 0x280960 (93.7% there, below its 95.3%; see its file), so not here. */
#include "vu0.h"
/* a board square seen with its flag byte (T27Sq's pad3[1]) */
typedef struct {
    s16 f0;             /* 0x0 price */
    u8 f2;              /* 0x2 owner */
    u8 f3;
    SgBits f4;          /* 0x4 b0: marked */
    u8 f5;
} T27SqF;
extern u8 D_005C127F[];                     /* = D_005C127A.size as its own label (ModelSugo6.c) */
extern QVec D_005C1550;                     /* .bss: the camera target */
void func_00288B80(void);                   /* tu_00288B80 (asm) */
int func_00288B30(int j, int sq);           /* tu_002889A0 (asm) */
void func_00288DB0(int k, int j);           /* tu_00288D20 (asm) */
static inline T27Cell *c1i(int sq) {
    if (1 == D_005C127A.size) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T27Cell *c1lw(u32 sq) {
    if (1 == D_005C127F[0]) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
//@ func_00280520 0x280520
//== best
int func_00280520(int sq, int j, void *out, int a3) {
    QVec v;
    u32 i;
    int r;
    u32 n = D_005C127A.size == 1 ? 0x50 : 0x39;
    switch (D_005BE12C[0]) {
    case 0:
        if (a3 == 0 && j != T27_GAME->sq[sq].f2) {
            D_005BE12C[0] = 3;
            break;
        }
        func_00288B80();
        if (!(r = func_00288B30(j, sq))) {
            D_005BE12C[0] = 3;
            break;
        }
        func_00288060(7, 1);
        if (r >= 4) {
            func_002879C0(5, 1, j);
        }
        D_005BE12C[0]++;
        break;
    case 1:
        for (i = 0; i < n; i++) {
            int k = ((u8 *)T27_GAME)[i + 0x30EA];
            SgBits *f;
            if (k == 0x50) {
                D_005BE12C[0] = 3;
                break;
            }
            f = &((T27SqF *)&T27_GAME->sq[k])->f4;
            if (f->b0) {
                f->b0 = 0;
                v.x = 330.0f * c1i(k)->x;
                v.y = 0.0f;
                v.z = 330.0f * c1lw(k)->z;
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                if (a3) {
                    s16 *pp = &T27_GAME->sq[k].f0;
                    *pp = (u32)(1.2f * (u32)*pp);
                    func_002E7B50(k, 0xAA, 0);
                    func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
                } else {
                    func_00288DB0(k, j);
                }
                D_005BE128[0] = 60;
                D_005BE12C[0]++;
                break;
            }
        }
        if (n <= i) {
            D_005BE12C[0] = 3;
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE12C[0] = 1;
            }
        }
        break;
    }
    if (D_005BE12C[0] >= 3) {
        D_005BE12C[0] = 0;
        if (out) {
            *(int *)out = r;
        }
        return 1;
    }
    return 0;
}
