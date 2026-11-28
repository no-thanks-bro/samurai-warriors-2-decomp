/* func_00354B20 - NON-MATCHING (SceneLoading.c, batch 7).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/SceneLoading/func_00354B20.c --diff
 * Score: 15 bad, orig 152 / comp 152, 94.1% (8 harness runs, ~55 variants).
 * Residual: constant-store scheduling inside switch cases 2 and 4 only (the original keeps
 * each lui right before its store, case 4 loads the 90.0f lui early); everything else matches.
 * Found on the way: the image offset through an inline helper with a u32 index (an int index
 * is strength-reduced into an extra s-register: frame 0x70 vs 0x60); `Layer *last;` declared
 * before `l`; the final two stores through `l = &L->layer[2]`. Tried: all 24 orders of case 2,
 * 12 orders of case 4, chained / separate f14-f18 stores, `last = l` positions.
 * Layer init: six layers, images 0..4 from the BNS 0x89 offset table, layer 5 = file8. */

/* SceneLoading.c -- 0x354200-0x355230 (13 functions, 0x1030 bytes).
   Batch 7 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. 2 of 13 functions use VU0 (func_00354240, func_003542E0: 0x8E0 of
   0x1030 bytes = 55%): INCLUDE_ASM, not attempted (guide section 7).
   Loading screen: six animated sprite layers (Layer, 0x34 bytes) in a block allocated by
   func_00354F90, two LINKDATA files (BNS 0xA2 + a, 0x89 + b), drawn by the VU0 function
   func_003542E0 through func_00354DE0.

   Data of this unit:
     .rodata 0x39B5E0 jump table of func_00354B20 (6 entries), 0x39B5F8 "SceneLoading.c"
     .bss    0x614730 Load (0x10) -- extern */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "macros.h"

/* 0x34 bytes, six in the block Load.layer */
typedef struct {
    u32 flags;          /* 0x00 1: loop (time back to 0 past end), 4: second pass, 0x40: blend */
    u8 pad04[4];
    float f8;           /* 0x08 */
    float fC;           /* 0x0C */
    float f10;          /* 0x10 */
    float f14;          /* 0x14 */
    float f18;          /* 0x18 */
    float f1C;          /* 0x1C */
    float f20;          /* 0x20 */
    float time;         /* 0x24 */
    float f28;          /* 0x28 */
    float end;          /* 0x2C */
    void *tim;          /* 0x30 TIM2 image */
} Layer;

/* 0x614730 */
typedef struct {
    float speed;        /* 0x0 time step (1.0) */
    Layer *layer;       /* 0x4 = D_00614734, 6 layers */
    void *file8;        /* 0x8 = D_00614738, LINKDATA BNS 0xA2 + a */
    int *fileC;         /* 0xC = D_0061473C, BNS 0x89 + b: count, then offsets of 5 images */
} Load;

extern Load D_00614730;

u64 *func_001051D0(void);
void func_00105310(u64 *p, int a);
u64 *func_00105510(void);
void func_001055B0(u64 *p, int a);
u64 func_00104F90(void *tim, int vram, int cbp, int a);
/* func_00105C70 / func_00105D10: types.h (batch 67: the old local copies with other types dropped) */
int func_003542E0(u64 h, Layer *l, int pass);
void func_00354B20(Load *L);
void func_00354D80(Load *L);
void func_00354DE0(Layer *l);
void func_00354F20(Load *L);
void func_00354F90(Load *L);
void func_00354FD0(Load *L);

static inline void *img_u(Load *L, u32 k) { return (u8 *)L->fileC + L->fileC[k + 1]; }
static inline void *img_i(Load *L, int k) { return (u8 *)L->fileC + L->fileC[k + 1]; }
//@ func_00354B20 0x354B20
void func_00354B20(Load *L)
{
    int i;
    Layer *last;
    Layer *l;
    TexInfo *t;

    for (i = 0; i < 6; i++) {
        l = &L->layer[i];
        l->f8 = 128.0f;
        l->f1C = 1.0f;
        l->f20 = 1.0f;
        l->end = 60.0f;
        if (i < 5) {
            l->tim = img_u(L, i);
            func_001072C0(l->tim);
        }
        switch (i) {
        case 0:
            l->flags = 8;
            l->fC = 0.0f;
            l->f14 = 316.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->end = 120.0f;
            l->f28 = 60.0f;
            break;
        case 1:
            l->flags = 0x64;
            l->fC = 0.0f;
            l->f14 = 328.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f8 = 255.0f;
            l->end = 120.0f;
            l->f28 = 60.0f;
            break;
        case 2:
            l->flags = 0x63;
            l->f8 = 255.0f;
            l->end = 105.0f;
            l->f14 = l->f18 = 284.0f;
            l->f28 = 60.0f;
            break;
        case 3:
            l->fC = 128.0f;
            l->f14 = 102.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f1C = 2.3f;
            l->f20 = 2.0f;
            l->end = 50.0f;
            break;
        case 4:
            last = l;
            l->fC = 296.0f;
            l->end = 90.0f;
            l->f1C = 1.2f;
            l->f14 = 280.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f28 = 60.0f;
            break;
        case 5:
            l->tim = L->file8;
            func_001072C0(l->tim);
            l->flags = 0x80;
            l->fC = -50.0f;
            l->end = 15.0f;
            break;
        }
    }
    t = func_001072C0(last->tim);
    l = &L->layer[2];
    l->fC = last->f10 - 64.0f;
    l->f10 = last->f10 + (t->w - 0x20);
}
