/* func_00280960 (0x280960, 0x400) -- PARKED, batch 145: best 95.3% (17 bad, comp 253 vs orig 253).
   Re-run (against the INCLUDE_ASM line of src/tu_0027C110.c):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants nonmatching/tu_0027C110/func_00280960.c --short
   A square event's "pick a marked square" state machine on D_005BE12C (0: the owner test and
   func_00288B30; 1: walk the square list at D_005BE140 + 0x30EA (0x50 ends it), the first
   square with bit 0 of its flag byte (square + 4) set: clear it, the camera target
   D_005C1550 = the square's x / z * 330.0f, then with a2 its price * 0.8f (u32 both ways),
   func_002E7B50 / the SE, else func_00288F40; 2: the timer). func_00280520 is its twin
   (price * 1.2f, effect 0xAA, SE 6, func_00288DB0, and the func_00288B30 result to *out).
   What decided it (12 runs):
   - the two square selections (x, then z; `size == 1` ? big : small board, k * 14 computed
     again in all four arms) need two inlines with different parameter types AND unmasked
     arguments: int + u32 (the u8 one of func_00285670's parked file adds an `andi` here,
     the k is an int from a byte load); int + int merges the arms (241 insns);
   - the flag byte through a pointer `SgBits *f = &((T27SqF *)&T27_GAME->sq[k])->f4` (the
     square's address + 0x2F0C; a T27SqF pointer or the member view put 0x2F08 there);
   - the test after the loop bound-first, `if (n <= i)` (`sltu at`; `i >= n` gives `sltu v0`).
   Residual: the size byte. The original loads it once (via D_005C127F, after the flag
   byte's store, the bit-field value and the size both in a2) and the second selection
   reuses it. Both selections reading the same lvalue (struct member or label) share the
   load, but then the store's value gets a1 and the scheduler moves the store into the
   `bne` delay slot (93.7%); a struct-member read in the first and the label in the second
   keep the store but load the size twice (this version, 95.3%). The `1 == size` spelling
   (here) moved the second selection's registers closer (93.7% -> 95.3%).
   Tried without effect: a volatile flag pointer (still in the delay slot), the flag byte as
   a u8 pointer with a bit-field cast, `k` as u8 (59%), the size label for `n` (65%), every
   `i >= n` / `!(i < n)` / if-else / break spelling of the end test (all `sltu v0`), every
   pragma of tools/pragma_variants.py.
   Batch 152 (3 runs, the lead of 0x284FB0: x through c1lw = u32 and `1 == D_005C127F[0]`, z
   through c1il = int and `D_005C127F[0] == 1`): the load is shared but 93.7% (17 bad, 251
   insns: the flag store goes into the `bne` delay slot and the 1 gets v1, as in the shared-load
   forms above). Also no better: the two inlines swapped, `c1lw(k)->x * 330.0f`, z before x
   (91.7%), cell pointer locals (81.0%), the flag clear as `*(u8 *)f &= ~1` (92.1%), `u32 k`,
   u32 + u32 (84.2%, arms merged), the two spellings swapped. */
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
void func_00288F40(int k, int j);           /* tu_00288D20 (asm) */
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
//@ func_00280960 0x280960
//== best
int func_00280960(int sq, int j, int a2) {
    QVec v;
    u32 i;
    u32 n = D_005C127A.size == 1 ? 0x50 : 0x39;
    switch (D_005BE12C[0]) {
    case 0:
        if (a2 == 0 && j == T27_GAME->sq[sq].f2) {
            D_005BE12C[0] = 3;
            break;
        }
        func_00288B80();
        if (!func_00288B30(j, sq)) {
            D_005BE12C[0] = 3;
            break;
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
                if (a2) {
                    s16 *pp = &T27_GAME->sq[k].f0;
                    *pp = (u32)(0.8f * (u32)*pp);
                    func_002E7B50(k, 0xB9, 0);
                    func_00244890(0x231, 0, 0x2CDC, 0x2CDC, 0x1000);
                } else {
                    func_00288F40(k, j);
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
        return 1;
    }
    return 0;
}
