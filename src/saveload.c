/* saveload.c -- 0x31FBB0-0x323850 (42 functions, 0x3CA0 bytes).
   Batch 8 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. No VU0 functions. Batch 245: the file map's row tu_0031FBB0
   (0x31FBB0-0x31FC30, the four SaveLoad.f94 callbacks, staging file of batch 246) joined
   at the top.
   Status: 42/42 MATCH (--data clean); func_003205E0 last (batch 313).
   Memory-card save/load: state block D_005EC5E0 (SaveLoad, 0x98, .bss), a 0x23000-byte
   save image (SaveLoad.buf, SaveImage) and a 0x100-byte message buffer (SaveLoad.str);
   messages from the shared table D_00388EC0 (msg()).

   Data of this unit:
     .rodata 0x398D20-0x398E00 from this C object (units.csv): jump table of func_00320B20,
             "" (func_00321440), "%s\n%s\n%s" (func_00321740), "%s\n%s" (func_003218C0),
             jump tables of func_00322580 and func_00322B50
             0x398C10-0x398D00 format strings before the range: extern char D_00398xxx[]
     .data   0x36E280 IconSys (icon.sys image) -- extern
     .sdata  0x39C2A0 int[2] -- extern
     .bss    0x5EC5E0 SaveLoad (0x98) -- extern
     .sbss   0x39C7CC message-table selector -- extern */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SeManager.h"
#include "saveload.h"
#include "tu_003524F0.h"    /* func_00352580 / 25E0 / 2620 (batch 229) */
#include "tu_001A1EB0.h"    /* func_001A60E0 (batch 245: the joined callbacks) */
#include "tu_0023A040.h"    /* the memory-card layer (batch 253) */
#include "font.h"           /* the text colour words (func_003205E0) */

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
/* 0x4E3090 block Ent128 / E3090(): types.h (batch 23) */
extern u8 D_005F4200[];
extern u8 D_005C19D0[];
extern u8 D_004E0BF4[];
extern u8 D_004E0BF5[];
extern char D_00398C10[];   /* "saveload.c" */
extern char D_00398C20[];   /* "%s" */
extern char D_00398C28[];   /* "%s%s" */
extern char D_00398C30[];   /* "%2d:%02d:%02d" */
extern char D_00398C40[];   /* "%d:" */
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
   the address, `i += 0x2E` stops the hoisting). The declaration is in types.h (batch 71). */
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

void func_0015FFD0(int);
void func_001A50E0(void);
void func_0011EEF0(void *dst, void *src, u32 size);
void func_001B5750(int, int, int, int);
void func_001B5780(int, int, int);
void func_001B6810(int);
/* func_001BF220: types.h (batch 60) */
/* func_0023A040 .. func_0023A990 (the memory-card layer): include/tu_0023A040.h (batch 253) */
static void func_00321110(SaveLoad *s);
static void func_003200C0(SaveLoad *s, int mode);
static void func_00320330(SaveLoad *s);
static void func_00320DC0(SaveLoad *s);
static void func_00322580(SaveLoad *s);
static void func_00322B50(SaveLoad *s);
static void func_00321210(SaveLoad *s);
static void func_003205E0(SaveLoad *s, int a);
static int func_00323150(SaveImage *img, int write);

/* The four SaveLoad.f94 callbacks (batch 246's staging file tu_0031FBB0, joined in batch
   245): func_00323280 sets func_0031FBB0 / func_0031FBE0, func_00320D20 func_0031FC10,
   func_00321440 func_0031FC20. */
//@ func_0031FBB0 0x31FBB0
void func_0031FBB0(SaveLoad *s) {
    s->f88 = 2;
    func_001A60E0(4);
    func_001A60E0(0xB);
}

//@ func_0031FBE0 0x31FBE0
void func_0031FBE0(SaveLoad *s) {
    s->f88 = 3;
    func_001A60E0(0xE);
}

//@ func_0031FC10 0x31FC10
void func_0031FC10(SaveLoad *s) {
    D_004E18C5[0] = 0;
}

//@ func_0031FC20 0x31FC20
void func_0031FC20(SaveLoad *s) {
    s->f70 = 1;
}

//@ func_0031FC30 0x31fc30
void func_0031FC30(void)
{
    func_00118BC0(&D_005EC5E0, 0x98);
    D_005EC5E0.f0 = func_001026A0(1, 0x35, NULL, 1, 0, 0, D_00398C10, 0x7C);
    func_00352580();
}

/* Fills the save image with pseudo-random nibbles (LCG in SPR 0x15C). The original loop is
   not unrolled (a plain loop with a constant count is unrolled 8x): an int counter tested
   against an unsigned bound gives that (batch 90; it replaced opt_unroll_loops off). */
//@ func_0031FC90 0x31fc90
static void func_0031FC90(SaveLoad *s)
{
    int i;
    u8 *p = s->buf;

    for (i = 0; i < 0x23000u; i++) {   /* signed counter, unsigned bound: not unrolled */
        SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
        *p++ = (SPR(u32, 0x15C) >> 16) & 0xF;
    }
    *(int *)(s->buf + 0x214C) = 0;
}

//@ func_0031FCF0 0x31fcf0
void func_0031FCF0(void)
{
    func_00102E90(D_005EC5E0.f0);
}

//@ func_0031FD10 0x31fd10
void func_0031FD10(void)
{
    func_0023A040(0);
    func_0023A080(0);
    D_005EC5E0.buf = func_00102D80(0x40, 0x23000);
    D_005EC5E0.str = func_00102D00(0x100);
    func_0031FC90(&D_005EC5E0);
    D_005EC5E0.state = 0;
    D_005EC5E0.f48 = 0;
    D_005EC5E0.f4C = 0;
    D_005EC5E0.f50 = 0;
    D_005EC5E0.f58 = 0;
    D_005EC5E0.f5C = 0;
    D_005EC5E0.f88 = 0;
    D_005EC5E0.f94 = 0;
    D_005EC5E0.f60 = 0;
    D_005EC5E0.f64 = 0;
    D_005EC5E0.f68 = 1;
    D_005EC5E0.f8C = 0;
    D_005EC5E0.f70 = 0;
    D_0039C7CC = func_001040E0();
    D_005EC5E0.f6C = func_00103810(0);
    func_0030C130();
}

//@ func_0031FDF0 0x31fdf0
void func_0031FDF0(void)
{
    SaveLoad *const s = &D_005EC5E0;

    func_00102E90(D_005EC5E0.buf);
    D_005EC5E0.buf = NULL;
    func_00102E90(D_005EC5E0.str);
    D_005EC5E0.str = NULL;
    func_001BF220();
    if (D_005EC5E0.state != 2) {
        func_00103810(s->f6C);
    }
}

//@ func_0031FE60 0x31fe60
void func_0031FE60(int a)
{
    D_005EC5E0.f8C = a;
}

/* cuts the message buffer at its last '\n' */
//@ func_0031FE70 0x31fe70
static void func_0031FE70(SaveLoad *s)
{
    u8 *p;
    int i;
    u8 *end = NULL;
    u8 *str = s->str;

    for (i = 0, p = str; i < 0x100; i++, p++) {
        if (*p == 0) {
            end = p;
            break;
        }
    }
    if (end != str) {
        do {
            if (*end == '\n') {
                *end = 0;
                break;
            }
            end--;
        } while (end != str);
    }
}
//@ func_0031FEE0 0x31fee0
static void func_0031FEE0(SaveLoad *s)
{
    u8 *buf = s->buf;

    if (s->f8C == 1) {
        func_003525E0();
    } else if (s->f8C == 2) {
        func_00352620();
    }
    func_0011EEF0(buf, &D_004DEAB0, 0x2E48);
    func_0011EEF0(buf + 0x2E4C, D_005F4200, 0x20028);
    func_00323150((SaveImage *)buf, 1);
}

//@ func_0031FF70 0x31ff70
static void func_0031FF70(SaveLoad *s)
{
    if (s->f90 != 5) {
        func_001B6810(s->f90);
    }
    D_004E5729[0] = 0;
    func_001BF220();
}
//@ func_0031FFB0 0x31ffb0
static void func_0031FFB0(SaveLoad *s, int a1)
{
    func_0031FF70(s);
    func_001B5750(a1, -1, -1, 0);
    func_001B5780(a1, -1, -1);
    func_001B5390(a1, s->str, 1);
    func_001B6640(a1);
    s->f90 = a1;
    E3090(a1).f126 = 1;
}
//@ func_00320050 0x320050
static int func_00320050(void)
{
    int r = 1;

    if (func_0023A8A0() == -1) {
        func_0023A8B0(0);
        func_0023A890();
    }
    func_0023A810();
    if (func_0023A8A0() == 2) {
        r = 0;
    }
    return r;
}

//@ func_003200C0 0x3200c0
static void func_003200C0(SaveLoad *s, int mode)
{
    u16 trig = pad_trig();
    u16 rep = pad_rep();
    int slot = func_0023A6E0();

    if (func_00320050() == 0 && func_0023A7E0() == 0) {
        s->f84 = 3;
    }
    if (trig & 0x40) {
        if (mode == 2) {
            if (func_0023A780() >= 0x110 || s->f28[slot] == 2) {
                s->f84 = 1;
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            if (s->f28[slot] == 2) {
                s->f84 = 1;
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
    } else if (trig & 0x10) {
        s->f84 = 2;
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else if (rep & 0x5000) {
        int k;
        if (rep & 0x1000) {
            k = (slot + 4) % 5;
        } else {
            k = (slot + 1) % 5;
        }
        func_0023A6A0(k);
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
}

//@ func_00320330 0x320330
static void func_00320330(SaveLoad *s)
{
    if (s->f84 == 3) {
        func_00120820(s->str, D_00398C20, msg(1));
        func_0031FFB0(s, 0);
    } else if (s->f84 == 2) {
        if (s->f44 == 2) {
            s->f88 = 5;
        } else {
            if (s->f44 == 1) {
                func_00120820(s->str, D_00398C20, msg(9));
            } else {
                func_00120820(s->str, D_00398C20, msg(8));
            }
            func_0031FFB0(s, 0);
        }
    } else if (s->f44 == 2) {
        s->state = 4;
    } else if (s->f44 == 1) {
        func_00120820(s->str, D_00398C28, msg(0xF), msg(0x19));
        func_0031FFB0(s, 1);
        s->fC = 4;
        s->f10 = 9;
    } else if (s->f28[func_0023A6E0()] == 0) {
        func_00120820(s->str, D_00398C28, msg(0xE), msg(0x17));
        func_0031FFB0(s, 1);
        s->fC = 3;
        s->f10 = 8;
        s->f4C = 1;
    } else {
        func_00120820(s->str, D_00398C28, msg(0xF), msg(0x18));
        func_0031FFB0(s, 1);
        s->fC = 4;
        s->f10 = 8;
    }
}

void func_001A9920(int x, int y, int a2, int w, int h, int a5, int a6);   /* tu_001A9210.c */

/* the four text colour words of font.c */
#define SL_COL(c)                                                                       \
    D_0047C0A4[0] = c;                                                                  \
    D_0047C0A8[0] = c;                                                                  \
    D_0047C0AC[0] = c;                                                                  \
    D_0047C0B0[0] = c;

#define SL_TIME_MAX 0xCDFE5C4   /* 999:59:59 in 1/60 s */

/* the save / load window with its five slots - the message line in a frame sized to its text,
   then per slot the number, the play time or a message, and the cursor bar (func_003205E0,
   0x540) */
//@ func_003205E0 0x3205e0
static void func_003205E0(SaveLoad *s, int a)
{
    u8 num[0x100];
    u8 buf[0x100];
    int w;
    int h;
    int ww;
    int y;
    int x;
    int i;
    int tx;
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
    tx = x + 0x20;
    SL_COL(6)
    func_00146630(s->str, tx, 0x8E, a, NULL);
    tx = x + 0x2A;
    for (i = 0; i < 5; i++) {
        switch (s->f28[i]) {
        case 1:
            func_00120820(s->str, D_00398C20, msg(0x29));
            break;
        case 2:
            {
                int hh, mm;
                t = s->f14[i];
                t = t > SL_TIME_MAX ? SL_TIME_MAX : t;
                hh = t / 216000;
                t %= 216000;
                mm = t / 3600;
                t %= 3600;
                func_00120820(s->str, D_00398C30, hh, mm, t / 60);
            }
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
            func_0030F810(tx - 4, y, 0, ww - 0x50, 0x10, 0x80, a);
        } else {
            SL_COL(6)
        }
        func_00120820(num, D_00398C40, i + 1);
        func_0030B380(num, tx, y, a, 0, 16.0f);
        if (!big) {
            func_00146630(s->str, tx + 0x2A, y, a, NULL);
        } else {
            func_0030B380(s->str, tx + 0x2A, y, a, 0, 16.0f);
        }
        big = 0;
    }
    SL_COL(5)
}

//@ func_00320B20 0x320b20
static void func_00320B20(SaveLoad *s, int kind, u8 *out)
{
    u8 dir[0x100];

    if (s->f88 == 2) {
        func_00120820(dir, D_00398C50, func_0023A6E0());
    } else {
        func_00120820(dir, D_00398C70, func_0023A6E0());
    }
    switch (kind) {
    case 0:
        if (s->f88 == 2) {
            func_00120820(out, D_00398C88, D_00398C90);
        } else {
            func_00120820(out, D_00398C88, D_00398CB0);
        }
        break;
    case 1:
        func_00120820(out, D_00398C88, dir);
        break;
    case 2:
        func_00120820(out, D_00398CC8, dir, dir);
        break;
    case 3:
        func_00120820(out, D_00398CC8, dir, D_00398CD0);
        break;
    case 4:
        func_00120820(out, D_00398CC8, dir, D_00398CE0);
        break;
    case 5:
        func_00120820(out, D_00398CF0, D_00398D00);
        break;
    }
}

//@ func_00320CC0 0x320cc0
static void func_00320CC0(SaveLoad *s)
{
    int i;

    s->f58 = 1;
    s->f74 = func_0023A7B0();
    s->f7C = 4;
    for (i = 0; i < 5; i++) {
        s->f14[i] = 0;
        s->f28[i] = 0;
    }
}

//@ func_00320D20 0x320d20
static void func_00320D20(SaveLoad *s, int a1)
{
    func_00120820(s->str, D_00398C20, msg(0x24));
    func_0031FFB0(s, 1);
    s->state = 0x14;
    s->fC = 0;
    s->f10 = 0x256;
    s->f94 = func_0031FC10;
    s->f64 = 1;
    s->f88 = a1;
    s->f68 = 1;
}

//@ func_00320DC0 0x320dc0
static void func_00320DC0(SaveLoad *s)
{
    if (s->f40 != 4 && s->f40 != 5) {
        if (s->f64 == 0 && func_00320050() == 0 && func_0023A7E0() == 0) {
            func_00120820(s->str, D_00398C20, msg(1));
            func_0031FFB0(s, 0);
        }
    } else if (func_0023A810() != 0) {
        if (s->f64 != 0 || func_0023A8A0() == -1 || func_0023A7E0() != 0) {
            if (s->f40 == 4) {
                s->state = s->fC;
                if (s->f94 != NULL) {
                    s->f94(s);
                }
                s->f60 = 0;
                s->f64 = 0;
            } else if (s->f10 < 0x256) {
                if (s->f10 == 0x2C) {
                    func_00120820(s->str, D_00398C20, msg(s->f10));
                    func_0031FFB0(s, 1);
                    s->fC = 0x16;
                    s->f10 = 0x256;
                    s->f60 = 1;
                    s->f88 = 5;
                    s->f64 = 1;
                } else {
                    func_00120820(s->str, D_00398C20, msg(s->f10));
                    func_0031FFB0(s, 0);
                    s->f64 = 0;
                }
            } else {
                s->state = s->fC;
                if (s->f60 != 0) {
                    s->state = 0;
                    s->f88 = 0;
                    s->f60 = 0;
                    s->f4C = 0;
                }
                s->f64 = 0;
            }
            s->f94 = NULL;
        } else {
            func_00120820(s->str, D_00398C20, msg(1));
            func_0031FFB0(s, 0);
        }
    }
}

//@ func_003210A0 0x3210a0
static int func_003210A0(SaveLoad *s, int r)
{
    if ((u32)(s->f40 - 1) < 2) {
        s->state = 0x16;
        s->f94 = NULL;
        s->f64 = 0;
        if (s->f48 != 0) {
            r = 1;
        } else if (s->f44 == 2) {
            s->state = 0;
            s->f88 = 0;
            s->f4C = 0;
            s->f70 = 0;
        } else {
            r = 2;
        }
    }
    return r;
}

//@ func_00321110 0x321110
static void func_00321110(SaveLoad *s)
{
    int n;

    if (func_0023A8A0() == -1) {
        n = 0x16;
        switch (s->f7C) {
        case 4:
            n = 5;
            break;
        case 5:
            n = 7;
            break;
        case 7:
            n = 9;
            break;
        case 9:
            s->f28[s->f78] = 2;
            s->f14[s->f78] = *(int *)(s->buf + 0x214C);
            s->f74--;
            n = 4;
            break;
        }
        s->f7C = n;
    } else {
        s->f74--;
        s->f7C = 4;
    }
    if (s->f74 <= 0) {
        s->f58 = 0;
        s->f84 = 0;
    }
}

//@ func_00321210 0x321210
static void func_00321210(SaveLoad *s)
{
    u8 path[0x80];
    u8 name[0x80];
    int k = 0xA;

    switch (s->f7C) {
    case 4:
        func_00120C98(name, func_0023A710(s->f74 - 1));
        func_00120820(path, D_00398CC8, name, name);
        s->f78 = name[0x13] - '0';
        s->f28[s->f78] = 1;
        func_0023A940(1, path);
        k = 1;
        break;
    case 5:
        func_0023A900(0, 0);
        k = 3;
        break;
    case 7:
        func_0023A8C0(s->buf, 0x2E48);
        k = 4;
        break;
    case 9:
        k = 2;
        break;
    }
    func_0023A8B0(k);
    func_0023A890();
}

//@ func_00321310 0x321310
static void func_00321310(SaveLoad *s)
{
    int st = func_0023A8A0();

    if (st == -1 || st == 2) {
        func_00321210(s);
    }
    if (func_0023A810() != 0) {
        func_00321110(s);
    }
    if (s->f74 <= 0) {
        func_0031FF70(s);
        s->f90 = 5;
        s->state = 0x14;
    }
}

//@ func_00321390 0x321390
static void func_00321390(SaveLoad *s)
{
    func_00120820(s->str, msg(0x1D), msg(0x1E), 0x110, msg(0x1C));
    func_0031FFB0(s, 1);
    s->fC = 0x16;
    s->f10 = 0x256;
    s->f60 = 1;
    s->f88 = 5;
    s->f64 = 1;
}

//@ func_00321440 0x321440
static int func_00321440(SaveLoad *s)
{
    int r;

    if (s->f44 == 2) {
        r = 0x16;
        if (func_0023A7B0() > 0) {
            func_00320CC0(s);
            s->f5C = 1;
            s->f58 = 0;
        } else if (func_0023A780() < 0x110) {
            if (s->f88 == 0) {
                func_00321390(s);
                r = 0x14;
                s->f88 = 1;
                s->fC = 0;
                s->f94 = func_0031FC20;
            } else if (s->f88 == 4) {
                func_00321390(s);
                r = 0x14;
            }
        } else if (s->f88 == 4) {
            if (s->f50 != 0) {
                r = 3;
                s->f4C = 1;
            } else {
                func_00120820(s->str, D_00398C20, msg(0x2D));
                func_0031FFB0(s, 1);
                s->fC = 3;
                s->f10 = 0x2C;
                s->f4C = 1;
                r = 0x14;
            }
        }
    } else if (s->f44 == 0) {
        if (s->f50 != 0) {
            r = 3;
            s->f4C = 1;
        } else {
            if (func_0023A7B0() > 0) {
                func_00320CC0(s);
                s->f5C = 1;
            } else if (func_0023A780() >= 0x110) {
                func_00120820(s->str, D_00398C28, msg(0xD), msg(0x17));
                func_0031FFB0(s, 1);
                s->fC = 3;
                s->f10 = 8;
                s->f4C = 1;
            } else {
                func_00120820(s->str, msg(0x1D), msg(0x1E), 0x110, "");
                func_0031FE70(s);
                func_0031FFB0(s, 0);
            }
            r = 0x14;
        }
    } else if (s->f44 == 1) {
        if (func_0023A7B0() > 0) {
            func_00320CC0(s);
            r = 0x14;
            s->f5C = 1;
        } else {
            func_00120820(s->str, D_00398C20, msg(0xD));
            func_0031FFB0(s, 0);
            r = 0x14;
        }
    }
    return r;
}

//@ func_00321740 0x321740
static void func_00321740(SaveLoad *s)
{
    func_00120820(s->str, "%s\n%s\n%s", msg(0x15), msg(0x1B), msg(0x1C));
    func_0031FFB0(s, 1);
    s->fC = 0x16;
    s->f10 = 0x256;
    s->f60 = 1;
    s->f88 = 5;
    s->f64 = 1;
}

//@ func_00321800 0x321800
static void func_00321800(SaveLoad *s)
{
    func_00120820(s->str, "%s\n%s\n%s", msg(0x14), msg(0x1B), msg(0x1C));
    func_0031FFB0(s, 1);
    s->fC = 0x16;
    s->f10 = 0x256;
    s->f60 = 1;
    s->f88 = 5;
    s->f64 = 1;
}

//@ func_003218C0 0x3218c0
static void func_003218C0(SaveLoad *s)
{
    func_00120820(s->str, "%s\n%s", msg(0x13), msg(0x1C));
    func_0031FFB0(s, 1);
    s->fC = 0x16;
    s->f10 = 0x256;
    s->f60 = 1;
    s->f64 = 1;
    s->f88 = 5;
}

//@ func_00321960 0x321960
static void func_00321960(SaveLoad *s)
{
    func_00120820(s->str, msg(0x1D), msg(0x1F), 0x110, msg(0x1C));
    func_0031FFB0(s, 1);
    s->fC = 0x16;
    s->f10 = 0x256;
    s->f60 = 1;
    s->f64 = 1;
    s->f88 = 5;
}

//@ func_00321A10 0x321a10
static void func_00321A10(SaveLoad *s)
{
    int r = 0x16;
    int st;

    if (func_0023A8A0() == -1) {
        switch (s->state) {
        case 0:
            D_0039C7CC = func_001040E0();
            st = func_0023A7E0();
            if (st & 0x800000) {
                if (s->f70 == 0) {
                    if (s->f44 != 2) {
                        func_00120820(s->str, "%s\n%s", msg(0x15), msg(0x1B));
                        func_0031FFB0(s, 0);
                    } else if (s->f68 == 0) {
                        func_00320D20(s, 0);
                    } else {
                        func_00321740(s);
                    }
                }
                r = 0x14;
            } else if (st & 0x400) {
                if (s->f44 != 2) {
                    func_00120820(s->str, D_00398C20, msg(0xD));
                    func_0031FFB0(s, 0);
                    r = 0x14;
                }
            } else {
                r = 1;
            }
            break;
        case 1:
            r = func_00321440(s);
            break;
        case 4:
            r = 5;
            break;
        case 5:
            r = 7;
            break;
        case 7:
            r = 9;
            break;
        case 9:
            if (func_00323150((SaveImage *)s->buf, 0) != 0) {
                func_0011EEF0(&D_004DEAB0, s->buf, 0x2E48);
                func_0011EEF0(D_005F4200, s->buf + 0x2E4C, 0x20028);
                if (s->f44 != 2) {
                    func_00120820(s->str, D_00398C20, msg(4));
                    func_0031FFB0(s, 0);
                }
                func_001A50E0();
                s->f48 = 1;
                r = 0x14;
                D_005C19D0[0] = !(*(int *)D_005F4200 == 0);
                func_0015FFD0(1);
            } else {
                func_00120820(s->str, D_00398C20, msg(5));
                func_0031FFB0(s, 0);
                r = 0x14;
            }
            s->f88 = 5;
            break;
        }
    } else if (s->f44 == 2) {
        if (s->f70 == 0) {
            switch (s->state) {
            case 0:
                st = func_0023A7E0();
                D_0039C7CC = func_001040E0();
                if (st & 0x400000) {
                    if (s->f68 == 0) {
                        func_00320D20(s, 0);
                    } else {
                        func_00321800(s);
                    }
                } else if (st & 0x40000000) {
                    if (s->f68 == 0) {
                        func_00320D20(s, 0);
                    } else {
                        func_003218C0(s);
                    }
                } else if (st & 1) {
                    if (s->f68 == 0) {
                        func_00320D20(s, 0);
                    } else {
                        func_00321960(s);
                    }
                } else if (s->f68 == 0) {
                    func_00320D20(s, 0);
                } else {
                    func_00321960(s);
                }
                break;
            case 4:
                func_00120820(s->str, D_00398C20, msg(5));
                func_0031FFB0(s, 0);
                s->f88 = 5;
                break;
            default:
                func_00120820(s->str, D_00398C20, msg(0xB));
                func_0031FFB0(s, 0);
                s->f88 = 5;
                break;
            }
            r = 0x14;
        }
    } else {
        switch (s->state) {
        case 0:
            D_0039C7CC = func_001040E0();
            st = func_0023A7E0();
            if (st & 0x400000) {
                func_00120820(s->str, "%s\n%s", msg(0x14), msg(0x1B));
                func_0031FFB0(s, 0);
            } else if (st & 0x40000000) {
                func_00120820(s->str, D_00398C20, msg(0x13));
                func_0031FFB0(s, 0);
            } else if (st & 1) {
                func_00120820(s->str, D_00398C20, msg(0x1F));
                func_0031FFB0(s, 0);
            } else {
                func_00120820(s->str, "%s\n%s", msg(0x1F), msg(0x1B));
                func_0031FFB0(s, 0);
            }
            break;
        case 4:
            func_00120820(s->str, D_00398C20, msg(5));
            func_0031FFB0(s, 0);
            break;
        default:
            func_00120820(s->str, D_00398C20, msg(0xB));
            func_0031FFB0(s, 0);
            break;
        }
        r = 0x14;
    }
    s->state = r;
}

//@ func_00322110 0x322110
static void func_00322110(SaveLoad *s)
{
    u8 path[0x80];
    int k = 0xA;

    switch (s->state) {
    case 0:
        if (s->f44 != 2) {
            func_00120820(s->str, D_00398C20, msg(0));
            func_0031FFB0(s, 0);
            D_004E5729[0] = 1;
        }
        k = 0;
        break;
    case 1:
        if (s->f88 == 1) {
            func_00320B20(s, 5, path);
        } else {
            func_00320B20(s, 0, path);
        }
        func_0023A990(path);
        k = 8;
        break;
    case 4:
        func_00320B20(s, 2, path);
        func_0023A940(1, path);
        if (s->f44 != 2) {
            func_00120820(s->str, D_00398C28, msg(0x12), msg(0x1A));
            func_0031FFB0(s, 0);
            D_004E5729[0] = 1;
        }
        k = 1;
        break;
    case 5:
        func_0023A900(0, 0);
        k = 3;
        break;
    case 7:
        func_0023A8C0(s->buf, 0x23000);
        k = 4;
        break;
    case 9:
        k = 2;
        break;
    }
    func_0023A8B0(k);
    func_0023A890();
}

/* (inlines of func_00322300) slot state byte E3090(slot).f11F */
static inline int card_kind(int b)
{
    if (b == 1 || b == 8) {
        return 1;
    }
    return 0;
}

static inline int bad_card(int b)
{
    return b || card_kind(b);
}

//@ func_00322300 0x322300
int func_00322300(void)
{
    SaveLoad *const s = &D_005EC5E0;
    int r = 0;
    int k;
    int ok;

    D_005EC5E0.f44 = 1;
    s->f40 = (D_005EC5E0.f90 == 5) ? 0 : E3090(D_005EC5E0.f90).f120;
    if (s->f58 != 0) {
        func_00321310(s);
    } else if (s->state == 0x14) {
        if (s->f90 == 1) {
            func_00320DC0(s);
        } else if (s->f90 == 0) {
            r = func_003210A0(s, 0);
        } else if (s->f84 == 0) {
            func_003200C0(s, 1);
        } else if (func_0023A810() != 0) {
            func_00320330(s);
        }
    } else if (s->state != 0x16) {
        k = func_0023A8A0();
        if (k == -1 || k == 2) {
            func_00322110(s);
        }
        if (func_0023A810() != 0) {
            func_00321A10(s);
        }
    } else if (s->f48 != 0) {
        r = 1;
    } else {
        r = 2;
    }
    if (s->f90 != 5) {
        ok = r && bad_card(E3090(s->f90).f11F);
    } else {
        ok = 0;
    }
    if (ok) {
        r = 0;
        s->state = 0x16;
    }
    return r;
}

//@ func_00322530 0x322530
void func_00322530(void)
{
    SaveLoad *s = &D_005EC5E0;

    if (D_005EC5E0.state == 0x14 && s->f84 == 0 && s->f90 == 5) {
        func_003205E0(s, 5);
    }
}
//@ func_00322580 0x322580
static void func_00322580(SaveLoad *s)
{
    int r;
    int done;
    int st;

    if (func_0023A8A0() == -1) {
        done = 0;
        r = 0x16;
        switch (s->state) {
        case 0:
            st = func_0023A7E0();
            D_0039C7CC = func_001040E0();
            if (st & 0x800000) {
                if (s->f44 == 2) {
                    func_00321740(s);
                } else {
                    func_00120820(s->str, "%s\n%s", msg(0x15), msg(0x1B));
                    func_0031FFB0(s, 0);
                    r = 0x14;
                }
            } else if (st & 0x400) {
                func_00120820(s->str, D_00398C28, msg(0xC), msg(0x16));
                func_0031FFB0(s, 1);
                s->f10 = 7;
                s->fC = 2;
                r = 0x14;
                if (s->f44 == 2) {
                    s->f10 = 0x2C;
                }
            } else {
                r = 1;
                s->f54 = func_0023A780();
            }
            break;
        case 1:
            r = func_00321440(s);
            break;
        case 2:
            r = 0;
            s->f50 = 1;
            break;
        case 3:
            r = 4;
            break;
        case 4:
            r = 5;
            break;
        case 5:
            r = 6;
            break;
        case 6:
            r = 8;
            break;
        case 8:
            r = 9;
            break;
        case 9:
            r = 0xA;
            break;
        case 10:
            r = 0xB;
            break;
        case 11:
            r = 0xC;
            break;
        case 12:
            r = 0xD;
            break;
        case 13:
            r = 0xE;
            break;
        case 14:
            r = 0xF;
            break;
        case 15:
            r = 0x10;
            break;
        case 16:
            r = 0x11;
            break;
        case 17:
            r = 0x12;
            break;
        case 18:
            r = 0x13;
            break;
        case 19:
            done = 1;
            break;
        }
        if (done) {
            s->f48 = 1;
            r = 0x14;
            func_00120820(s->str, D_00398C20, msg(3));
            func_0031FFB0(s, 0);
        }
    } else {
        switch (s->state) {
        case 0:
            D_0039C7CC = func_001040E0();
            st = func_0023A7E0();
            if (st & 0x400000) {
                if (s->f44 == 2) {
                    func_00321800(s);
                } else {
                    func_00120820(s->str, "%s\n%s", msg(0x14), msg(0x1B));
                    func_0031FFB0(s, 0);
                }
            } else if (st & 0x40000000) {
                if (s->f44 == 2) {
                    func_003218C0(s);
                } else {
                    func_00120820(s->str, D_00398C20, msg(0x13));
                    func_0031FFB0(s, 0);
                }
            } else if (st & 1) {
                if (s->f44 == 2) {
                    func_00321960(s);
                } else {
                    func_00120820(s->str, D_00398C20, msg(0x1F));
                    func_0031FFB0(s, 0);
                }
            } else if (s->f44 == 2) {
                func_00321960(s);
            } else {
                func_00120820(s->str, msg(0x1D), msg(0x1F), 0x110, msg(0x1B));
                func_0031FFB0(s, 0);
            }
            break;
        case 2:
            func_00120820(s->str, D_00398C20, msg(2));
            func_0031FFB0(s, 0);
            break;
        case 4:
        case 10:
        case 15:
            func_00120820(s->str, D_00398C20, msg(6));
            func_0031FFB0(s, 0);
            break;
        default:
            func_00120820(s->str, D_00398C20, msg(0xA));
            func_0031FFB0(s, 0);
            break;
        }
        r = 0x14;
    }
    s->state = r;
}

//@ func_00322B50 0x322b50
static void func_00322B50(SaveLoad *s)
{
    u8 path[0x80];
    int k = 0xA;
    IconSys *ic;

    switch (s->state) {
    case 0:
        if (s->f44 != 2) {
            func_00120820(s->str, D_00398C20, msg(0));
            func_0031FFB0(s, 0);
            D_004E5729[0] = 1;
        }
        k = 0;
        break;
    case 1:
        func_00320B20(s, 0, path);
        func_0023A990(path);
        k = 8;
        break;
    case 2:
        func_00120820(s->str, D_00398C28, msg(0x10), msg(0x1A));
        func_0031FFB0(s, 0);
        D_004E5729[0] = 1;
        k = 9;
        break;
    case 3:
        func_00320B20(s, 1, path);
        func_0023A990(path);
        func_00120820(s->str, D_00398C28, msg(0x11), msg(0x1A));
        func_0031FFB0(s, 0);
        D_004E5729[0] = 1;
        k = 7;
        break;
    case 4:
        if (s->f4C == 0) {
            func_00120820(s->str, D_00398C28, msg(0x11), msg(0x1A));
            func_0031FFB0(s, 0);
        }
        func_00320B20(s, 2, path);
        func_0023A940(s->f4C ? 0x202 : 2, path);
        k = 1;
        D_004E5729[0] = 1;
        break;
    case 6:
        func_0031FEE0(s);
        func_0023A8C0(s->buf, 0x23000);
        k = 5;
        break;
    case 10:
        func_00320B20(s, 3, path);
        func_0023A940(s->f4C ? 0x202 : 2, path);
        k = 1;
        break;
    case 12:
        func_0023A8C0(s->f0, D_0039C2A0[s->f80]);
        k = 5;
        break;
    case 15:
        func_00320B20(s, 4, path);
        func_0023A940(s->f4C ? 0x202 : 2, path);
        k = 1;
        break;
    case 17:
        ic = &D_0036E280[s->f80];
        ic->fF6 = 0x82;
        ic->fF7 = func_0023A6E0() + 0x50;
        func_0023A8C0((u8 *)ic, 0x3C4);
        k = 5;
        break;
    case 5:
    case 11:
    case 16:
        func_0023A900(0, 0);
        k = 3;
        break;
    case 9:
    case 14:
    case 19:
        k = 2;
        break;
    case 8:
    case 13:
    case 18:
        k = 6;
        break;
    }
    func_0023A8B0(k);
    func_0023A890();
}
//@ func_00322ED0 0x322ed0
int func_00322ED0(void)
{
    SaveLoad *const s = &D_005EC5E0;
    int r = 0;
    int k;
    int ok;

    D_005EC5E0.f44 = 0;
    s->f40 = (D_005EC5E0.f90 == 5) ? 0 : E3090(D_005EC5E0.f90).f120;
    if (s->f58 != 0) {
        func_00321310(s);
    } else if (s->state == 0x14) {
        if (s->f90 == 1) {
            func_00320DC0(s);
        } else if (s->f90 == 0) {
            r = func_003210A0(s, 0);
        } else if (s->f84 == 0) {
            func_003200C0(s, 2);
        } else if (func_0023A810() != 0) {
            func_00320330(s);
        }
    } else if (s->state != 0x16) {
        k = func_0023A8A0();
        if (k == -1 || k == 2) {
            func_00322B50(s);
        }
        if (func_0023A810() != 0) {
            func_00322580(s);
        }
    } else if (s->f48 != 0) {
        r = 1;
    } else {
        r = 2;
    }
    if (s->f90 != 5) {
        ok = r && bad_card(E3090(s->f90).f11F);
    } else {
        ok = 0;
    }
    if (ok) {
        r = 0;
        s->state = 0x16;
    }
    return r;
}

//@ func_00323100 0x323100
void func_00323100(void)
{
    SaveLoad *s = &D_005EC5E0;

    if (D_005EC5E0.state == 0x14 && s->f84 == 0 && s->f90 == 5) {
        func_003205E0(s, 5);
    }
}
//@ func_00323150 0x323150
static int func_00323150(SaveImage *img, int write)
{
    int i;
    int s0 = 0;
    u8 *p;
    int s1 = 0;
    u8 *q;
    for (p = img->game, i = 0; i < 0x2E48; i++) {
        s0 += *p++;
    }
    for (q = img->data, i = 0; i < 0x20028; i++) {
        s1 += *q++;
    }
    if (write) {
        img->sum0 = s0;
        img->sum1 = s1;
        img->sum = s0 + s1;
    }
    return img->sum0 == s0 && img->sum1 == s1 && img->sum == s0 + s1;
}

//@ func_00323280 0x323280
int func_00323280(void)
{
    SaveLoad *const s = &D_005EC5E0;
    int r = 0;
    int k;
    int ok;

    D_005EC5E0.f44 = 2;
    s->f40 = (D_005EC5E0.f90 == 5) ? 0 : E3090(D_005EC5E0.f90).f120;
    if (s->f88 == 5) {
        if (s->state == 0x14) {
            if (s->f90 == 1) {
                func_00320DC0(s);
            } else if (s->f90 == 0) {
                r = func_003210A0(s, 0);
            } else {
                r = 1;
            }
        } else {
            r = 1;
        }
        if (s->f90 != 5) {
            ok = r && bad_card(E3090(s->f90).f11F);
        } else {
            ok = 0;
        }
        if (ok) {
            r = 0;
            s->state = 0x16;
        }
        return r;
    } else {
        if (s->f58 != 0) {
            func_00321310(s);
        } else if (s->state == 0x14) {
            if (s->f90 == 1) {
                func_00320DC0(s);
            } else if (s->f90 == 0) {
                r = func_003210A0(s, 0);
            } else if (s->f84 == 0) {
                if (s->f88 == 0) {
                    func_003200C0(s, 1);
                } else if (s->f88 == 4) {
                    func_003200C0(s, 2);
                }
            } else if (func_0023A810() != 0) {
                func_00320330(s);
            }
        } else if (s->state == 0x16) {
            if (s->f88 == 0) {
                if (s->f5C == 0) {
                    if (!(D_004E0BF4[0] & 0x10) || !(D_004E0BF5[0] & 8)) {
                        s->state = 0;
                        s->f88 = 1;
                    } else if (!(D_004E0BF5[0] & 0x40)) {
                        s->state = 0;
                        s->f88 = 2;
                    } else {
                        s->state = 0x16;
                        s->f88 = 3;
                    }
                } else {
                    s->state = 0x14;
                    s->f58 = 1;
                }
                s->f5C = 0;
            } else if (s->f88 == 1) {
                if (s->f5C == 0) {
                    s->state = 0;
                } else if (!(D_004E0BF4[0] & 0x10) || !(D_004E0BF5[0] & 8)) {
                    func_00120820(s->str, D_00398C20, msg(0x20));
                    func_0031FFB0(s, 1);
                    s->fC = 0;
                    s->state = 0x14;
                    s->f5C = 0;
                    s->f10 = 0x256;
                    s->f94 = func_0031FBB0;
                } else {
                    s->state = 0;
                }
                s->f5C = 0;
                s->f88 = 2;
            } else if (s->f88 == 2) {
                if (s->f5C == 0) {
                    s->state = 0x16;
                } else if (!(D_004E0BF5[0] & 0x40)) {
                    func_00120820(s->str, D_00398C20, msg(0x21));
                    func_0031FFB0(s, 1);
                    s->f5C = 0;
                    s->state = 0x14;
                    s->fC = 0x16;
                    s->f10 = 0x256;
                    s->f94 = func_0031FBE0;
                } else {
                    s->state = 0x16;
                }
                s->f5C = 0;
                s->f88 = 3;
            } else if (s->f88 == 3) {
                if (s->f68 == 0) {
                    func_00320D20(s, 4);
                    s->f64 = 0;
                } else if (s->f70 == 0) {
                    s->state = 0;
                    s->f88 = 4;
                } else {
                    s->state = 0x16;
                    s->f88 = 5;
                }
            }
        } else {
            k = func_0023A8A0();
            if (k == -1 || k == 2) {
                if (s->f88 == 4) {
                    func_00322B50(s);
                } else {
                    func_00322110(s);
                }
            }
            if (func_0023A810() != 0) {
                if (s->f88 == 4) {
                    func_00322580(s);
                } else {
                    func_00321A10(s);
                }
            }
        }
        if (s->f90 != 5) {
            ok = r && bad_card(E3090(s->f90).f11F);
        } else {
            ok = 0;
        }
        if (ok) {
            r = 0;
            s->f88 = 5;
        }
    }
    return r;
}
