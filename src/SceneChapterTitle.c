/* SceneChapterTitle.c -- 0x355230-0x356100 (15 functions, 0xED0 bytes).
   Batch 7 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. No VU0 functions in this unit. Status: 14/15 MATCH (--data clean); the
   last one, func_003560D0, matches too but stays INCLUDE_ASM (end-of-text padding, see there).
   Chapter title scene: three title entries (D_00614740, 0x98 bytes each) drawn between their
   first/last frame with GS sprite packets (func_00355230), the scene's mode switch through
   the D_0039C894 block.

   Data of this unit:
     .rodata 0x39B610 "SceneChapterTitle.c" (func_003554A0; units.csv range 0x39B610-0x39B624)
     .sbss   0x39C850 u8 loaded flag, 0x39C854 int saved value of func_00103810
     .bss    0x614740 ChapEnt[3], 0x614908 int frame, 0x61490C int "show all" flag */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SeManager.h"
#include "tu_0017BFE0.h"
#include "macros.h"
#include "SceneLoading.h"

#define MODE_NONE 0x1C

/* 0x98 bytes, D_00614740[3]: a title element animated over 4 key frames */
typedef struct {
    int t[4];           /* 0x00 key frames */
    int key[4][5];      /* 0x10 values at the key frames (x, y, w, h, alpha [I]) */
    float cur[5];       /* 0x60 current values */
    float step[5];      /* 0x74 per-frame steps */
    int f88;            /* 0x88 */
    int f8C;            /* 0x8C */
    int f90;            /* 0x90 */
    void *f94;          /* 0x94 loaded texture file (freed by func_00355810) */
} ChapEnt;

extern ChapEnt D_00614740[3];
/* element k > 0 through a cast base: keeps &D_00614740[k] in a register with the member
   offsets in the loads (plain D_00614740[k].f folds into %lo(D_00614740+ofs), as entry 0 does) */
#define CHAP(k) ((ChapEnt *)((u8 *)D_00614740 + (k) * 0x98))
extern int D_00614908[];        /* frame counter */
extern int D_0061490C[];        /* skipped: draw all entries, fade out */
extern int D_00614910[];        /* skippable (cleared at frame 0x12A) */
extern u8 D_004E5BCC[];
extern u8 D_0039C850;
extern int D_0039C854;

int func_00103810(int);
int func_00104B00(void *file, int vram, int a);
int func_00104E20(void *file, int cbp, int a);
u64 func_00107000(int a, int b);
void func_00355230(void *file, int a1, int x, int y, int w, int h, int u, int v, int alpha);
void func_003554A0(int);
int func_00355870(void);
void func_00355CE0(void);

/* draws one title element: texture upload, then a sprite packet (RGBAQ, UV, XYZ2 pairs) with
   y scaled 640/480 * 448/512 and divided by the SPR 0x154 word (as StateInitialize 0x1612E0) */
//@ func_00355230 0x355230
void func_00355230(void *file, int a1, int x, int y, int w, int h, int u, int v, int alpha)
{
    int a;
    int b;
    u64 *p;

    func_001072C0(file);
    a = func_00104B00(file, 0x1D00, a1);
    b = func_00104E20(file, 0x3FFC, a1);
    p = func_00105980(func_00107000(a, b), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(((u - 1) << 4) | 8, ((v - 1) << 4) | 8);
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000,
                          ((y * 640 / 480 * 448 / 512) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ((x + w) * 16 + 0x7000,
                          (((y + h) * 640 / 480 * 448 / 512) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE);
    func_00105A20(p, a1);
}

/* scene init (id = D_004E2DC4[0], 0..0x17): loads the three title textures and sets the key
   frames; the values are written per value column (key[0..3][j]), as the original stores */
//@ func_003554A0 0x3554A0
void func_003554A0(int id)
{
    u32 i;

    if (id >= 0x18) {
        id = 0;
    }
    D_00614908[0] = 0;
    D_0061490C[0] = 0;
    D_00614910[0] = 1;
    func_0017C170(0x23);
    for (i = 0; i < 3; i++) {
        func_00118BC0(&D_00614740[i], sizeof(ChapEnt));
    }
    D_00614740[0].f94 = func_001026A0(1, D_004E2DF0[0] + 0x6F, NULL, 1, 0, 0, "SceneChapterTitle.c", 261);
    D_00614740[0].t[0] = 0;
    D_00614740[0].t[1] = 0x22;
    D_00614740[0].t[2] = 0xC8;
    D_00614740[0].t[3] = 0x12C;
    D_00614740[0].key[0][0] = -0x48;
    D_00614740[0].key[1][0] = -0x3D;
    D_00614740[0].key[2][0] = -0x3D;
    D_00614740[0].key[3][0] = 0;
    D_00614740[0].key[0][1] = -0x36;
    D_00614740[0].key[1][1] = -0x2E;
    D_00614740[0].key[2][1] = -0x2E;
    D_00614740[0].key[3][1] = 0;
    D_00614740[0].key[0][2] = 0x290;
    D_00614740[0].key[1][2] = 0x27A;
    D_00614740[0].key[2][2] = 0x27A;
    D_00614740[0].key[3][2] = 0x200;
    D_00614740[0].key[0][3] = 0x1EC;
    D_00614740[0].key[1][3] = 0x1DC;
    D_00614740[0].key[2][3] = 0x1DC;
    D_00614740[0].key[3][3] = 0x180;
    D_00614740[0].key[0][4] = 0;
    D_00614740[0].key[1][4] = 0x80;
    D_00614740[0].key[2][4] = 0x80;
    D_00614740[0].key[3][4] = 0;
    D_00614740[0].f88 = 0x200;
    D_00614740[0].f8C = 0x180;
    D_00614740[0].f90 = 0;
    CHAP(1)->f94 = func_001026A0(1, 0x6E, NULL, 1, 0, 0, "SceneChapterTitle.c", 299);
    CHAP(1)->t[0] = 0xC;
    CHAP(1)->t[1] = 0x16;
    CHAP(1)->t[2] = 0xC8;
    CHAP(1)->t[3] = 0x104;
    CHAP(1)->key[0][0] = 0;
    CHAP(1)->key[1][0] = 0;
    CHAP(1)->key[2][0] = 0;
    CHAP(1)->key[3][0] = 0;
    CHAP(1)->key[0][1] = 0x54;
    CHAP(1)->key[1][1] = 0x54;
    CHAP(1)->key[2][1] = 0x54;
    CHAP(1)->key[3][1] = 0x54;
    CHAP(1)->key[0][2] = 0x200;
    CHAP(1)->key[1][2] = 0x200;
    CHAP(1)->key[2][2] = 0x200;
    CHAP(1)->key[3][2] = 0x200;
    CHAP(1)->key[0][3] = 0xD8;
    CHAP(1)->key[1][3] = 0xD8;
    CHAP(1)->key[2][3] = 0xD8;
    CHAP(1)->key[3][3] = 0xD8;
    CHAP(1)->key[0][4] = 0;
    CHAP(1)->key[1][4] = 0x80;
    CHAP(1)->key[2][4] = 0x80;
    CHAP(1)->key[3][4] = 0;
    CHAP(1)->f88 = 0x200;
    CHAP(1)->f8C = 0xD8;
    CHAP(1)->f90 = 1;
    CHAP(2)->f94 = func_001026A0(1, id + 0x56, NULL, 1, 0, 0, "SceneChapterTitle.c", 336);
    CHAP(2)->t[0] = 0xC;
    CHAP(2)->t[1] = 0x16;
    CHAP(2)->t[2] = 0xC8;
    CHAP(2)->t[3] = 0x104;
    CHAP(2)->key[0][0] = -0x5C;
    CHAP(2)->key[1][0] = 0;
    CHAP(2)->key[2][0] = 0;
    CHAP(2)->key[3][0] = 0;
    CHAP(2)->key[0][1] = 0x79;
    CHAP(2)->key[1][1] = 0x8C;
    CHAP(2)->key[2][1] = 0x8C;
    CHAP(2)->key[3][1] = 0x8C;
    CHAP(2)->key[0][2] = 0x2B8;
    CHAP(2)->key[1][2] = 0x200;
    CHAP(2)->key[2][2] = 0x200;
    CHAP(2)->key[3][2] = 0x200;
    CHAP(2)->key[0][3] = 0x8E;
    CHAP(2)->key[1][3] = 0x68;
    CHAP(2)->key[2][3] = 0x68;
    CHAP(2)->key[3][3] = 0x68;
    CHAP(2)->key[0][4] = 0;
    CHAP(2)->key[1][4] = 0x80;
    CHAP(2)->key[2][4] = 0x80;
    CHAP(2)->key[3][4] = 0;
    CHAP(2)->f88 = 0x200;
    CHAP(2)->f8C = 0x68;
    CHAP(2)->f90 = 2;
}

//@ func_00355810 0x355810
void func_00355810(void)
{
    u32 i;
    ChapEnt *e = D_00614740;

    for (i = 0; i < 3; i++, e++) {
        if (e->f94) {
            func_00102E90(e->f94);
            e->f94 = NULL;
        }
    }
}

/* per-frame update: steps the three elements between their key frames; start (0x800) skips
   to frame 0x12A and fades the elements out over 2 frames. Returns 0 at frame 0x12C. */
//@ func_00355870 0x355870
int func_00355870(void)
{
    u32 i;
    ChapEnt *e;
    int t;
    int j;

    t = D_00614908[0];
    if (!D_0061490C[0]) {
        for (i = 0, e = D_00614740; i < 3; i++, e++) {
            if (t == e->t[0]) {
                for (j = 0; j < 5; j++) {
                    e->cur[j] = e->key[0][j];
                    e->step[j] = (e->key[1][j] - e->cur[j]) / (e->t[1] - e->t[0]);
                }
            } else if (t == e->t[1]) {
                for (j = 0; j < 5; j++) {
                    e->cur[j] = e->key[1][j];
                    e->step[j] = 0.0f;
                }
            } else if (t == e->t[2]) {
                e->cur[4] = e->key[2][4];
                e->step[4] = (e->key[3][4] - e->cur[4]) / (e->t[3] - e->t[2]);
            } else if (t >= e->t[3]) {
                e->cur[4] = e->key[3][4];
                e->step[4] = 0.0f;
            } else {
                for (j = 0; j < 5; j++) {
                    e->cur[j] += e->step[j];
                }
            }
        }
        if (D_00614910[0] && (pad_trig() & 0x800)) {
            D_00614910[0] = 0;
            D_0061490C[0] = 1;
            D_00614908[0] = 0x12A;
            func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00614740[0].step[4] = -D_00614740[0].cur[4] / 2.0f;
            CHAP(1)->step[4] = -CHAP(1)->cur[4] / 2.0f;
            CHAP(2)->step[4] = -CHAP(2)->cur[4] / 2.0f;
        }
    } else {
        D_00614740[0].cur[4] += D_00614740[0].step[4];
        CHAP(1)->cur[4] += CHAP(1)->step[4];
        CHAP(2)->cur[4] += CHAP(2)->step[4];
    }
    if (++D_00614908[0] >= 0x12A) {
        D_00614910[0] = 0;
    }
    if (D_00614908[0] >= 0x12B && func_0017C020()) {
        func_0017C0E0(1);
    }
    return D_00614908[0] < 0x12C;
}

//@ func_00355CE0 0x355CE0
void func_00355CE0(void)
{
    u32 i;
    ChapEnt *e = D_00614740;
    int t;

    for (i = 0; i < 3; i++, e++) {
        t = D_00614908[0] - 1;
        if ((t >= e->t[0] && t <= e->t[3]) || D_0061490C[0]) {
            func_00355230(e->f94, e->f90, e->cur[0], e->cur[1], e->cur[2], e->cur[3], e->f88, e->f8C,
                          e->cur[4]);
        }
    }
}

//@ func_00355DC0 0x355DC0
void func_00355DC0(void)
{
    func_00101440(1);
    func_00103810(0);
    D_004E5BCE[0] = 0;
    D_0039C850 = 0;
    D_004E5BCC[0] = 1;
}

//@ func_00355E00 0x355E00
void func_00355E00(void)
{
    D_004E5BCE[0] = 0xFF;
    func_003550D0();
}

//@ func_00355E30 0x355E30
int func_00355E30(void)
{
    func_00355130();
    if (D_0039C850 && !ready_4E5BCE()) {
        if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.req;
            D_0039C894.next = MODE_NONE;
        } else {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.next;
            D_0039C894.next = D_0039C894.req;
        }
        if (!(D_004E2F70[0] & 0x10)) {
            func_00103810(1);
        }
    } else if (func_00102930(0)) {
        func_001BF590(0, 6, 0x20);
        D_0039C850 = 1;
    }
    return 1;
}

//@ func_00355F50 0x355F50
void func_00355F50(void)
{
}

//@ func_00355F60 0x355F60
void func_00355F60(void)
{
    func_00355150();
}

//@ func_00355F80 0x355F80
void func_00355F80(void)
{
    D_0039C854 = func_00103810(0);
    func_002447C0();
    func_003554A0(D_004E2DC4[0]);
}

//@ func_00355FB0 0x355FB0
void func_00355FB0(void)
{
    func_00355810();
    func_00103810(D_0039C854);
}

//@ func_00355FE0 0x355FE0
int func_00355FE0(void)
{
    int done = !func_00355870();

    if (done) {
        if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
            D_0039C894.next = 0x10;
        }
        if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.req;
            D_0039C894.next = MODE_NONE;
        } else {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.next;
            D_0039C894.next = D_0039C894.req;
        }
    }
    return 1;
}

//@ func_003560C0 0x3560C0
void func_003560C0(void)
{
}

/* func_003560D0 stays asm: it is the last function of the main text segment and its asm
   carries the 16 zero bytes 0x3560F0-0x356100 before main_DATA_START. This C matches the
   function itself (harness MATCH), but compiled from C the build ends .text at 0x3560F0 and
   comes out 16 bytes short (verified batch 7):
       void func_003560D0(void) { func_00355CE0(); }                                        */
INCLUDE_ASM("asm/nonmatchings/SceneChapterTitle", func_003560D0);
