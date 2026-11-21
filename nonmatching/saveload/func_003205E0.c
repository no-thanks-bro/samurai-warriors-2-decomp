/* func_003205E0 - NON-MATCHING (saveload.c, batch 8).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/saveload/func_003205E0.c --diff
 * Result: 66 bad, orig 333 / comp 333, 84.7% (9 runs)
 * Residual / tried: instruction scheduling only: the four D_0047C0A4..B0 stores (orig pairs two luis per two stores, value in a0), the eight hoisted msg loads (orig alternates v1/a0 lui registers) and the order of the three magic-number divisions for the time string. Needs the const message table (in src) to hoist at all. Tried: struct vs 4 arrays for the colour words, an inline colour setter, locals for the time parts (3 orders), x2 local.
 */

/* saveload.c -- 0x31FC30-0x323850 (38 functions, 0x3C20 bytes).
   Batch 8 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. No VU0 functions.
   Memory-card save/load: state block D_005EC5E0 (SaveLoad, 0x98, .bss), a 0x23000-byte
   save image (SaveLoad.buf) and a 0x100-byte message buffer (SaveLoad.str).

   Data of this unit (all kept in asm, referenced through externs):
     .rodata 0x398C10-0x398E28 format strings ("saveload.c", "%s", ...), shared by many
             functions of the unit (still mostly asm): extern char D_00398xxx[]
     .bss    0x5EC5E0 SaveLoad (0x98) -- extern
     .sbss   0x39C7CC -- extern */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SeManager.h"

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))

/* Save image (SaveLoad.buf, 0x23000 bytes): two blocks with byte sums (func_00323150) */
typedef struct {
    u8 game[0x2E48];    /* 0x00000 copy of D_004DEAB0 (func_0031FEE0) */
    int sum0;           /* 0x02E48 byte sum of game[] */
    u8 data[0x20028];   /* 0x02E4C copy of D_005F4200 */
    int sum1;           /* 0x22E74 byte sum of data[] */
    int sum;            /* 0x22E78 sum0 + sum1 */
} SaveImage;

/* 0x5EC5E0, 0x98 bytes (cleared by func_0031FC30). Offsets [V], meanings [I]. */
typedef struct {
    void *f0;           /* 0x00 LINKDATA 1/0x35 file */
    u8 *buf;            /* 0x04 save image, 0x23000 bytes (align 0x40) */
    int state;          /* 0x08 (0x14 / 2 tested) */
    int fC;             /* 0x0C */
    int f10;            /* 0x10 (0x256) */
    int f14[5];         /* 0x14 */
    int f28[5];         /* 0x28 */
    u8 *str;            /* 0x3C message buffer, 0x100 bytes */
    int f40;            /* 0x40 */
    int f44;            /* 0x44 */
    int f48;            /* 0x48 */
    int f4C;            /* 0x4C */
    int f50;            /* 0x50 */
    int f54;            /* 0x54 (func_0023A780 result) */
    int f58;            /* 0x58 */
    int f5C;            /* 0x5C */
    int f60;            /* 0x60 */
    int f64;            /* 0x64 */
    int f68;            /* 0x68 */
    int f6C;            /* 0x6C saved value of func_00103810 */
    int f70;            /* 0x70 */
    int f74;            /* 0x74 */
    int f78;            /* 0x78 slot index (name[0x13] - '0') */
    int f7C;            /* 0x7C */
    int f80;            /* 0x80 index into D_0039C2A0 / D_0036E280 */
    int f84;            /* 0x84 */
    int f88;            /* 0x88 */
    int f8C;            /* 0x8C 1 / 2 */
    int f90;            /* 0x90 (5 tested) */
    void (*f94)();      /* 0x94 callback, called with the SaveLoad (func_0031FC10) */
} SaveLoad; /* 0x98 */

extern SaveLoad D_005EC5E0;

/* 0x3C4 bytes = a PS2 icon.sys file (.data 0x36E280, func_00322B50 writes it) */
typedef struct {
    u8 pad000[0xF6];
    u8 fF6;             /* 0xF6 */
    u8 fF7;             /* 0xF7 */
    u8 pad0F8[0x3C4 - 0xF8];
} IconSys;
extern IconSys D_0036E280[];
extern int D_0039C2A0[2];   /* .sdata: sizes, indexed by SaveLoad.f80 */
extern int D_0039C7CC;
extern u8 D_004E5729[];
/* 0x4E3090 block (owner unknown; tu_001B5390 has 20 users): 0x128-byte records from
   +0x2574, indexed by the save slot / player (func_001B5750 sets f0..f8, func_001B5780
   fC/f10). Only offsets are known. */
typedef struct {
    int f0, f4, f8, fC, f10;    /* +0x00 */
    u8 pad14[0x11F - 0x14];
    u8 f11F;                    /* +0x11F */
    u8 f120;                    /* +0x120 */
    u8 pad121[0x126 - 0x121];
    u8 f126;                    /* +0x126 */
    u8 pad127;
} Ent128; /* 0x128 */
typedef struct {
    u8 pad[0x2574];
    Ent128 e[1];
} Big4E3090;
extern u8 D_004E3090[];
#define E3090(i) (((Big4E3090 *)D_004E3090)->e[i])
extern u8 D_005F4200[];
extern u8 D_005C19D0[];
extern u8 D_004E0BF4[];
extern u8 D_004E0BF5[];
extern char D_00398C10[];   /* "saveload.c" */
extern char D_00398C20[];   /* "%s" */
extern char D_00398C28[];   /* "%s%s" */
extern char D_00398C50[];   /* "BASLUS-21080-------%d" */
extern char D_00398C70[];   /* "BASLUS-21462-------%d" */
extern char D_00398C88[];   /* "/%s" */
extern char D_00398C90[];   /* "BASLUS-21080-------?" */
extern char D_00398CB0[];   /* "BASLUS-21462-------?" */
extern char D_00398CC8[];   /* "/%s/%s" */
extern char D_00398CD0[];   /* "icon.ico" */
extern char D_00398CE0[];   /* "icon.sys" */
extern char D_00398CF0[];   /* "/%s/*" */
extern char D_00398D00[];   /* "BASLUS-20878XXXXXXXX" */

/* Message table (in StatePreBattle.c's .rodata; other units use it too): entries
   0..0x2D have a second copy 0x2E entries later (0x388F78), selected by D_0039C7CC
   (= func_001040E0()). const: func_003205E0 hoists the loads out of its loop (the separate
   j keeps func_00320DC0's variable index unfolded: `D_00388EC0[i + 0x2E]` folds the 0x2E into
   the address, `i += 0x2E` stops the hoisting). */
extern char *const D_00388EC0[];
/* Inline with if/return: a ternary evaluates several of these as call arguments right
   to left. */
static inline char *msg(int i)
{
    if (i >= 0x2E) {
        return D_00388EC0[i];
    }
    if (D_0039C7CC) {
        int j = i + 0x2E;
        return D_00388EC0[j];
    }
    return D_00388EC0[i];
}

int func_001040E0(void);
void func_0015FFD0(int);
void func_001A50E0(void);
void func_0011EEF0(void *dst, void *src, u32 size);
void func_001B5390(int, u8 *, int);
void func_001B5750(int, int, int, int);
void func_001B5780(int, int, int);
void func_001B6640(int);
void func_001B6810(int);
void func_001BF220(void);
void func_0023A040(int);
void func_0023A080(int);
int func_0023A7B0(void);
int func_0023A810(void);
void func_0023A890(void);
int func_0023A8A0(void);
void func_0023A8B0(int);
void func_0030C130(void);
void func_0031FBB0();
void func_0031FBE0();
void func_0031FC10(void);
void func_0031FC20(void);
int func_00120820(u8 *buf, char *fmt, ...);
void func_00321110(SaveLoad *s);
void func_003200C0(SaveLoad *s, int mode);
void func_00320330(SaveLoad *s);
void func_00320DC0(SaveLoad *s);
void func_00322580(SaveLoad *s);
void func_00322B50(SaveLoad *s);
void func_00321210(SaveLoad *s);
char *func_0023A710(int);
int func_0023A6E0(void);
void func_0023A6A0(int);
u32 func_0023A780(void);
int func_0023A7E0(void);
void func_00120C98(u8 *dst, char *src);
void func_0023A8C0(void *, int);
void func_0023A900(int, int);
void func_0023A940(int, u8 *);
void func_0023A990(u8 *);
void func_003205E0(SaveLoad *s, int a);
int func_00323150(SaveImage *img, int write);
void func_00352580(void);
void func_003525E0(void);
void func_00352620(void);

void func_00146630(u8 *str, int x, int y, int a, int b);
void func_001475B0(u8 *dst, u8 *src, int w, int *pw, int *ph);
void func_001A9920(int x, int y, int a2, int w, int h, int a5, int a6);
void func_0030B380(u8 *str, int x, int y, int a, int b, float scale);
void func_0030F810(int x, int y, int a2, int w, int h, int a5, int a6);
extern char D_00398C30[];   /* "%2d:%02d:%02d" */
extern char D_00398C40[];   /* "%d:" */
typedef struct {
    int f0;
    int f4, f8, fC, f10;
} Txt47C0A0;
extern Txt47C0A0 D_0047C0A0;
//@ func_003205E0 0x3205e0
void func_003205E0(SaveLoad *s, int a)
{
    u8 num[0x100];
    u8 buf[0x100];
    int w;
    int ww;
    int h;
    int x;
    int x2;
    int y;
    int i;
    int t;
    int big = 0;

    if (s->f44 == 2) {
        func_00120820(buf, D_00398C20, msg(0x25));
        func_001475B0(buf, s->str, 0x12C, &w, &h);
    } else if (s->f44 == 0) {
        func_00120820(buf, msg(0x26), 0x110);
        func_001475B0(buf, s->str, 0x12C, &w, &h);
    } else if (s->f44 == 1) {
        func_00120820(buf, D_00398C20, msg(0x27));
        func_001475B0(buf, s->str, 0x12C, &w, &h);
    }
    ww = w + 0x40;
    x = (0x200 - ww) >> 1;
    func_001A9920(x, 0x82, 0, ww, h + 0x7C, 0x80, a);
    D_0047C0A0.f4 = 6;
    D_0047C0A0.f8 = 6;
    D_0047C0A0.fC = 6;
    D_0047C0A0.f10 = 6;
    func_00146630(s->str, x + 0x20, 0x8E, a, 0);
    x2 = x + 0x2A;
    for (i = 0; i < 5; i++) {
        switch (s->f28[i]) {
        case 1:
            func_00120820(s->str, D_00398C20, msg(0x29));
            break;
        case 2:
            t = s->f14[i];
            if (t > 0xCDFE5C4) {
                t = 0xCDFE5C4;
            }
            func_00120820(s->str, D_00398C30, t / 216000, t % 216000 / 3600, t % 216000 % 3600 / 60);
            big = 1;
            break;
        case 0:
            if (s->f44 == 0) {
                if ((u32)s->f54 >= 0x110) {
                    func_00120820(s->str, D_00398C20, msg(0x2A));
                } else {
                    func_00120820(s->str, D_00398C20, msg(0x2B));
                }
            } else {
                func_00120820(s->str, D_00398C20, msg(0x28));
            }
            break;
        }
        y = h + 0x92 + i * 0x14;
        if (i == func_0023A6E0()) {
            func_0030F810(x2 - 4, y, 0, ww - 0x50, 0x10, 0x80, a);
        } else {
            D_0047C0A0.f4 = 6;
            D_0047C0A0.f8 = 6;
            D_0047C0A0.fC = 6;
            D_0047C0A0.f10 = 6;
        }
        func_00120820(num, D_00398C40, i + 1);
        func_0030B380(num, x2, y, a, 0, 16.0f);
        if (!big) {
            func_00146630(s->str, x2 + 0x2A, y, a, 0);
        } else {
            func_0030B380(s->str, x2 + 0x2A, y, a, 0, 16.0f);
        }
        big = 0;
    }
    D_0047C0A0.f4 = 5;
    D_0047C0A0.f8 = 5;
    D_0047C0A0.fC = 5;
    D_0047C0A0.f10 = 5;
}
