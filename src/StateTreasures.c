/* StateTreasures.c -- 0x1EE660-0x1F0AA0 (17 functions, 0x2440 bytes).
   Written as a staging file in batch 78, promoted in batch 81: the treasures state (state table
   entry at .rodata 0x3745F8: init func_001F0120, exit func_001F0410, update func_001F0490,
   func_001F06A0, draw func_001F06B0). It loads eight LINKDATA files, builds two lists of
   characters (W.list[0] from the flag bits of the game state, W.list[1] by func_00318330),
   counts each character's items, and runs eight pages (W.f0FC; func_001EE660 requests a page,
   func_001EE6F0 switches to it) whose input handlers are func_001EEB30 .. func_001EFE30; the
   pages are drawn by tu_0034D1E0 (asm).
   Notes: docs/notes/batch78.md, docs/notes/batch81.md.

   Status: 17 of 17 functions in C (--data clean: the nine C rodata items): all 15 under 0x400
   bytes, func_001EF4C0 (0x430) and func_001EED10 (0x6C0; study 296 Part C, applied in batch
   257 Part E - its three jump tables come from C). No statics, no pragmas.

   Data (docs/notes/batch78.md):
     .bss    0x582A40-0x582B70: ONE work block `TrWork W` (D_00582A40). func_001F0120 reaches
             the per-character counts as `%lo(D_00582A40)` + i + 0x108, every other label of the
             range is a constant member
     .rodata 0x37B110-0x37B340 (all of the unit's .rodata): the jump tables of func_001EE660,
             func_001EE6F0, func_001EED10 (three), func_001F0490, func_001F06B0 (two) and
             "StateTreasures.c" D_0037B2C0 (func_001F0120); the message table D_00388EC0
             (types.h) and the treasure tables D_0039A000 / D_0039A001 are externs */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "linkdata.h"       /* func_001026A0 / 0x102930 / 0x102E90 */
#include "tu_0017BFE0.h"    /* func_0017C020 / 0x17C150 / 0x17C170 */
#include "SeManager.h"      /* func_00244890 */
#include "BriefingCmnParts.h" /* func_0031DD00 / 0x31DD50 */
#include "SceneTitle.h"     /* func_002A6F90 */
#include "tu_002F9D10.h"    /* func_002F9D10 */
#include "tu_0034D1E0.h"    /* the page drawing (its lists are `int *`: the calls cast &W.list[k]) */

/* MODE_NONE, Mode39C894 D_0039C894, pad_trig / pad_rep, ready_4E5BCE, D_005EC5D8,
   func_0030C0C0 / 0x30C100 / 0x30C130, func_001BF590, func_0017BD10, func_001AD6D0,
   D_00388EC0: include/types.h */

/* ---- types ---- */

/* a list of character ids (func_001F0060 / func_00318330 fill it) */
typedef struct {
    int id[0x1A];   /* 0x00 */
    u8 n;           /* 0x68 */
    u8 pad69[3];
} TrList;           /* 0x6C */

/* the unit's .bss 0x582A40-0x582B70 */
typedef struct {
    TrList list[2];     /* 0x000 D_00582A40 / D_00582AAC (n: D_00582B14) */
    void *f0D8;         /* 0x0D8 LINKDATA 1/0x29 */
    void *f0DC;         /* 0x0DC 1/0x38 (the page drawing object of tu_0034D1E0) */
    void *f0E0;         /* 0x0E0 1/0x2B */
    void *f0E4;         /* 0x0E4 1/0x2E */
    void *f0E8;         /* 0x0E8 1/0x3D */
    void *f0EC;         /* 0x0EC 1/0x30 */
    void *f0F0;         /* 0x0F0 1/0x3A */
    void *f0F4;         /* 0x0F4 1/0x3C */
    int f0F8;           /* 0x0F8 scroll direction 0..3 */
    int f0FC;           /* 0x0FC page 0..7 */
    int f100;           /* 0x100 requested page */
    int f104;           /* 0x104 sub-state 0..5 */
    u8 cnt[0x1A];       /* 0x108 items of each character */
    u8 f122;            /* 0x122 cursor */
    u8 f123;            /* 0x123 */
    u8 f124;            /* 0x124 list position */
    u8 f125;            /* 0x125 */
    u8 f126;            /* 0x126 */
    u8 f127;            /* 0x127 sub-page flag */
    u8 pad128[8];
} TrWork;               /* 0x130 */

/* The item records are types.h's direct members D_004DEAB0.chara[i].r[j] (GcItem); the cast
   view TrGs / TrChara / TrItem of batch 78 was dropped at the promotion (batch 81: the only
   user, func_001F0120, matches either way). */

/* ---- data ---- */

extern TrWork D_00582A40;
#define W D_00582A40

extern int D_005F41F8[];        /* tu_0034D1E0 .bss: busy (nonzero while a page change runs) */
extern u8 D_0039A000[][7];      /* treasure table (another unit's .rodata): [k][0] = count, [k][1..] = ids */
extern u8 D_004E187F[];         /* bit array (one bit per treasure id) */

/* ---- functions ---- */

/* other units (asm) */
/* func_002F9D10: tu_002F9D10.h */
void func_00318330(void *p);        /* StateConfig.c has the same declaration */

/* this unit */
static void func_001EE660(int k);
static void func_001EE6F0(void);
static int func_001EE980(TrList *l);
static void func_001EEB30(void);
static void func_001EED10(void);
static void func_001EF3D0(void);
static void func_001EF4C0(void);
static void func_001EF8F0(void);
static void func_001EF990(void);
static void func_001EFBD0(void);
static void func_001EFE30(void);
static void func_001F0060(TrList *l);

/* ---- helpers ---- */

/* advance the mode block (StateBattle.c) */
static inline void mode_step(void) {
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

/* the category of a character id j (0..25; 6 and 12 = 0x18), StateShop.c SHOP_CAT */
#define TR_CAT(t, j)                                                            \
    t = 0;                                                                      \
    switch (j) {                                                                \
    case 0: t = 0; break;                                                       \
    case 1: t = 1; break;                                                       \
    case 2: t = 2; break;                                                       \
    case 3: t = 3; break;                                                       \
    case 4: t = 4; break;                                                       \
    case 5: t = 5; break;                                                       \
    case 6: t = 0x18; break;                                                    \
    case 7: t = 6; break;                                                       \
    case 8: t = 7; break;                                                       \
    case 9: t = 8; break;                                                       \
    case 10: t = 9; break;                                                      \
    case 11: t = 0xA; break;                                                    \
    case 12: t = 0x18; break;                                                   \
    case 13: t = 0xB; break;                                                    \
    case 14: t = 0xC; break;                                                    \
    case 15: t = 0xD; break;                                                    \
    case 16: t = 0xE; break;                                                    \
    case 17: t = 0xF; break;                                                    \
    case 18: t = 0x10; break;                                                   \
    case 19: t = 0x11; break;                                                   \
    case 20: t = 0x12; break;                                                   \
    case 21: t = 0x13; break;                                                   \
    case 22: t = 0x14; break;                                                   \
    case 23: t = 0x15; break;                                                   \
    case 24: t = 0x16; break;                                                   \
    case 25: t = 0x17; break;                                                   \
    }

/* request page k */
//@ func_001EE660 0x1ee660
static void func_001EE660(int k)
{
    W.f100 = k;
    W.f104 = 4;
    switch (k) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        break;
    case 5:
        func_00350B30(W.f0F4);
        break;
    case 8:
        func_001BF590(0, 6, 8);
        func_0017C150();
        W.f104 = 2;
        break;
    }
}

/* switch to the requested page */
//@ func_001EE6F0 0x1ee6f0
static void func_001EE6F0(void)
{
    func_0030C0C0();
    func_0030C100();
    switch (W.f100) {
    case 0:
        if (W.f0FC == 7) {
            W.f122 = 2;
        } else {
            W.f122 = W.f0FC - 1;
        }
        break;
    case 1:
        W.f123 = 0;
        W.f122 = 0;
        W.f124 = 0;
        W.f125 = 0;
        W.f127 = 0;
        func_0034D1E0(5);
        func_0034D1E0(0x12);
        func_0034D1E0(0x19);
        func_0034D1E0(0x1B);
        break;
    case 2:
        if (W.f0FC != 7) {
            W.f127 = 0;
            W.f123 = 0;
            W.f124 = 0;
            func_0034D1E0(0x11);
            func_0034D1E0(0x19);
            func_0034D1E0(0x1B);
        }
        func_0034D1E0(0xA);
        func_0034D1E0(0x12);
        break;
    case 7:
        D_005EC5D8[0] = 0;
        W.f122 = 0x28;
        func_0034D1E0(0xC);
        func_0034D1E0(0x12);
        break;
    case 3:
        W.f127 = 0;
        W.f123 = 0;
        W.f124 = 0;
        func_0034D1E0(0x11);
        func_0034D1E0(0xE);
        func_0034D1E0(0x12);
        func_0034D1E0(0x19);
        func_0034D1E0(0x1B);
        break;
    case 4:
        W.f127 = 0;
        W.f123 = 0;
        W.f124 = 0;
        W.f122 = 7;
        func_0034D1E0(7);
        func_0034D1E0(0x12);
        func_0034D1E0(0x15);
        func_0034D1E0(0x16);
        func_0034D1E0(0x19);
        func_0034D1E0(0x1B);
        break;
    case 5:
        W.f122 = 0;
        W.f124 = 0;
        func_0034D1E0(0xF);
        func_0034D1E0(0x15);
        func_0034D1E0(0x16);
        func_0034D1E0(0x17);
        break;
    case 6:
        W.f122 = 0;
        func_0034D1E0(0x10);
        func_0034D1E0(0x15);
        func_0034D1E0(0x16);
        func_0034D1E0(0x17);
        break;
    case 8:
        break;
    }
    func_0034D1E0(3);
    W.f0FC = W.f100;
    W.f104 = 0;
}

/* scroll list l with the pad's up / down repeat (1 = moved) */
//@ func_001EE980 0x1ee980
static int func_001EE980(TrList *l)
{
    int r = pad_rep();

    W.f0F8 = 0;
    if (r & 0x2000) {
        W.f0F8 = 2;
        if (W.f124 < l->n - 1) {
            W.f124++;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (W.f123 < 5) {
                W.f123++;
            }
        } else {
            W.f124 = 0;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return 1;
    } else if (r & 0x8000) {
        W.f0F8 = 1;
        if (W.f124 > 0) {
            W.f124--;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (W.f123 > 0) {
                W.f123--;
            }
        } else {
            W.f124 = l->n - 1;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return 1;
    }
    return 0;
}

/* page 0: the menu */
//@ func_001EEB30 0x1eeb30
static void func_001EEB30(void)
{
    int t = pad_trig();
    int r = pad_rep();

    if (t & 0x40) {
        if (W.f122 == 9) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EE660(8);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EE660(W.f122 + 1);
        }
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(8);
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        W.f122 = (W.f122 + 5) % 6;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        W.f122 = (W.f122 + 1) % 6;
    }
}

//@ func_001EED10 0x1eed10
static void func_001EED10(void)
{
    int t = pad_trig();
    int r = pad_rep();
    TrList *const l = &W.list[0];

    if (W.f127) {
        int id = l->id[W.f124];
        u8 n;
        if (id < 0x1A) {
            int k;
            TR_CAT(k, id)
            n = D_0039A000[(u8)k][0];
        } else {
            n = D_0039A000[0x18][0];
        }
        if (t & 0x40) {
            if (id == 0x1A) {
                int c = D_0039A000[0x18][1 + W.f122];
                if (D_004E187F[c >> 3] & (u8)(1 << (c % 8))) {
                    func_0017BD10(c);
                    func_0017C170(0x1C);
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                int k2;
                TR_CAT(k2, *(volatile int *)&l->id[W.f124])
                if (func_0034FA70(k2, W.f122)) {
                    u8 c = W.f122;
                    int p = W.f124;
                    int k3;
                    p = l->id[p];
                    TR_CAT(k3, p)
                    func_0017BD10(D_0039A000[(u8)k3][c + 1]);
                    func_0017C170(0x1C);
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            }
        } else if (t & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122 = 7;
            W.f127 = 0;
            W.f0F8 = 0;
            func_0034D1E0(9);
            func_0034D1E0(0x18);
            func_0034D1E0(0x13);
            func_0034D1E0(0x1B);
        } else if (r & 0x8000) {
            if (W.f122 > 0) {
                W.f122--;
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (r & 0x2000) {
            if (W.f122 < n - 1) {
                W.f122++;
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
    } else if (t & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        W.f122 = 0;
        W.f127 = 1;
        W.f0F8 = 3;
        func_0034D1E0(8);
        func_0034D1E0(0x17);
        func_0034D1E0(0x14);
        func_0034D1E0(0x1A);
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(0);
    } else {
        func_001EE980(l);
    }
}

/* page 2 */
//@ func_001EF3D0 0x1ef3d0
static void func_001EF3D0(void)
{
    int t = pad_trig();

    if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(0);
    } else if (t & 0x20) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(7);
    } else if (func_001EE980(&W.list[1])) {
        func_0034D1E0(0xB);
    }
}

/* page 7: a number in tens / units (0xFF = the tens column); func_002F9D10(6) redraws it.
   The redundant `if (W.f127)` in the 0x4000 arm is the original's (`beqz a0` on the byte
   loaded at the top) */
//@ func_001EF4C0 0x1ef4c0
static void func_001EF4C0(void)
{
    int t = pad_trig();
    int r = pad_rep();

    if (W.f127) {
        if (t & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122 = 0x28;
            W.f127 = 0;
            W.f0F8 = 0;
            func_0034D1E0(0x13);
            func_0034D1E0(0x1B);
        } else if (r & 0x4000) {
            if (W.f127) {
                if (W.f122 == 0xFF) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    W.f122 = W.f126 * 10;
                    func_002F9D10(6);
                } else if (W.f122 % 10 < 9) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    W.f122++;
                }
            }
        } else if (r & 0x1000) {
            if (W.f122 != 0xFF) {
                if (W.f122 % 10 == 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    W.f126 = W.f122 / 10;
                    W.f122 = 0xFF;
                    func_002F9D10(6);
                } else {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    W.f122--;
                    func_002F9D10(6);
                }
            }
        } else if (r & 0x2000) {
            if (W.f122 != 0xFF && W.f122 < 0x1E) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                W.f122 += 10;
                func_002F9D10(6);
            }
        } else if (r & 0x8000) {
            if (W.f122 != 0xFF && W.f122 >= 10) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                W.f122 -= 10;
                func_002F9D10(6);
            }
        }
    } else if (t & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        W.f122 = 0;
        W.f127 = 1;
        W.f0F8 = 3;
        func_0034D1E0(0x14);
        func_0034D1E0(0x1A);
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(2);
    } else if (t & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(2);
    } else {
        func_001EE980(&W.list[1]);
    }
}

/* page 3 */
//@ func_001EF8F0 0x1ef8f0
static void func_001EF8F0(void)
{
    if (pad_trig() & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(0);
    } else {
        func_001EE980(&W.list[1]);
    }
}

/* page 1 */
//@ func_001EF990 0x1ef990
static void func_001EF990(void)
{
    int t = pad_trig();
    int r = pad_rep();

    if (W.f127) {
        if (t & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122 = 0;
            W.f127 = 0;
            W.f0F8 = 0;
            func_0034D1E0(0x13);
            func_0034D1E0(0x1B);
        } else if (r & 0x1000) {
            if (W.f122 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                W.f122--;
            }
        } else if (r & 0x4000) {
            if (W.f122 < 3) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                W.f122++;
            }
        }
    } else if (t & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        W.f122 = 0;
        W.f127 = 1;
        W.f0F8 = 3;
        func_0034D1E0(0x14);
        func_0034D1E0(0x1A);
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(0);
    } else {
        func_001EE980(&W.list[1]);
    }
}

/* page 5: a grid of 8 columns */
//@ func_001EFBD0 0x1efbd0
static void func_001EFBD0(void)
{
    int t = pad_trig();
    int r = pad_rep();

    if (t & 0x40) {
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(0);
    } else if (r & 0x4000) {
        if (W.f122 < 0x2E && W.f122 < 0x30) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122 += 8;
        }
    } else if (r & 0x1000) {
        if (W.f122 >= 8) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122 -= 8;
        }
    } else if (r & 0x2000) {
        int c = W.f122;
        if (c < 0x35 && c % 8 < 7) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122++;
        }
    } else if (r & 0x8000) {
        int c = W.f122;
        if (c % 8 > 0) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122--;
        }
    }
}

/* page 6: a grid of 3 columns */
//@ func_001EFE30 0x1efe30
static void func_001EFE30(void)
{
    int t = pad_trig();
    int r = pad_rep();

    if (t & 0x40) {
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(0);
    } else if (r & 0x4000) {
        if (W.f122 < 0xC) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122 += 3;
        }
    } else if (r & 0x1000) {
        if (W.f122 >= 3) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122 -= 3;
        }
    } else if (r & 0x2000) {
        if (W.f122 % 3 < 2) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122++;
        }
    } else if (r & 0x8000) {
        if (W.f122 % 3 > 0) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122--;
        }
    }
}

/* the characters whose flag bit is set (not 6 / 12), then 0x1A */
//@ func_001F0060 0x1f0060
static void func_001F0060(TrList *l)
{
    int i;

    l->n = 0;
    for (i = 0; i < 0x1A; i++) {
        if ((D_004DEAB0.flags[i >> 3] & (u8)(1 << (i % 8))) && i != 12 && i != 6) {
            l->id[l->n] = i;
            l->n++;
        }
    }
    l->id[l->n] = 0x1A;
    l->n++;
}

/* init */
//@ func_001F0120 0x1f0120
static void func_001F0120(void)
{
    int i;
    int j;

    W.f0D8 = func_001026A0(1, 0x29, 0, 1, 0, 0, "StateTreasures.c", 0x343);
    W.f0DC = func_001026A0(1, 0x38, 0, 1, 0, 0, "StateTreasures.c", 0x344);
    W.f0E4 = func_001026A0(1, 0x2E, 0, 1, 0, 0, "StateTreasures.c", 0x345);
    W.f0E0 = func_001026A0(1, 0x2B, 0, 1, 0, 0, "StateTreasures.c", 0x346);
    W.f0F0 = func_001026A0(1, 0x3A, 0, 1, 0, 0, "StateTreasures.c", 0x347);
    W.f0F4 = func_001026A0(1, 0x3C, 0, 1, 0, 0, "StateTreasures.c", 0x348);
    W.f0EC = func_001026A0(1, 0x30, 0, 1, 0, 0, "StateTreasures.c", 0x349);
    W.f0E8 = func_001026A0(1, 0x3D, 0, 1, 0, 0, "StateTreasures.c", 0x34A);
    func_0031DD00();
    func_00102930(1);
    func_001F0060(&W.list[0]);
    func_00318330(&W.list[1]);
    for (i = 0; i < W.list[1].n; i++) {
        W.cnt[i] = 0;
        for (j = 0; j < 8; j++) {
            GcItem it = D_004DEAB0.chara[i].r[j];
            if (it.id < 0x7F) {
                W.cnt[i]++;
            }
        }
    }
    W.f122 = 0;
    W.f0FC = 0;
    W.f104 = 0;
    W.f100 = 0;
    func_0034D1E0(0);
    func_0030C130();
    func_0030C0C0();
    func_0030C100();
    W.f122 = 0;
    W.f123 = 0;
    W.f124 = 0;
    W.f125 = 0;
    W.f126 = 0;
    func_001BF590(1, 6, 8);
    func_0017C170(0x1C);
}

/* exit */
//@ func_001F0410 0x1f0410
static void func_001F0410(void)
{
    func_0031DD50();
    func_00102E90(W.f0E8);
    func_00102E90(W.f0F4);
    func_00102E90(W.f0EC);
    func_00102E90(W.f0F0);
    func_00102E90(W.f0E0);
    func_00102E90(W.f0E4);
    func_00102E90(W.f0DC);
    func_00102E90(W.f0D8);
}

/* update */
//@ func_001F0490 0x1f0490
static int func_001F0490(void)
{
    switch (W.f104) {
    case 0:
        if (D_005F41F8[0] == 0) {
            W.f104 = 3;
        }
        return 1;
    case 3:
        break;
    case 4:
        if (D_005F41F8[0] == 0) {
            func_001EE6F0();
        }
        return 1;
    case 2:
        if (!ready_4E5BCE() && !func_0017C020()) {
            mode_step();
        }
        return 1;
    case 5:
        break;
    }
    switch (W.f0FC) {
    case 0:
        func_001EEB30();
        break;
    case 1:
        func_001EF990();
        break;
    case 2:
        func_001EF3D0();
        break;
    case 7:
        func_001EF4C0();
        break;
    case 3:
        func_001EF8F0();
        break;
    case 4:
        func_001EED10();
        break;
    case 5:
        func_001EFBD0();
        break;
    case 6:
        func_001EFE30();
        break;
    }
    return 1;
}

//@ func_001F06A0 0x1f06a0
static void func_001F06A0(void)
{
}

/* draw */
//@ func_001F06B0 0x1f06b0
static void func_001F06B0(void)
{
    func_002A6F90();
    func_0034E760(W.f0DC);
    switch (W.f0FC) {
    case 0:
        func_0034E960(W.f0DC, W.f122);
        break;
    case 1:
        func_0034F3C0(W.f0E4, W.f0DC, W.f0D8, W.f0EC, W.f0F8, (int *)&W.list[1], W.f123, W.f122, W.f124);
        break;
    case 2:
        func_00351E50(W.f0EC, W.f0E8, (int *)&W.list[1], W.f0F8, W.f123, W.f124);
        break;
    case 7:
        func_00351E20(W.f0EC, (int *)&W.list[1], W.f0F8, W.f123, W.f122, W.f124);
        break;
    case 3:
        func_00351DF0(W.f0EC, (int *)&W.list[1], W.f0F8, W.f123, W.f124);
        break;
    case 4:
        func_00350730(W.f0DC, W.f0EC, W.f0F0, (int *)&W.list[0], W.f0F8, W.f123, W.f122, W.f124);
        break;
    case 5:
        func_00351C30(W.f0DC, W.f0D8, W.f0F4, W.f122);
        break;
    case 6:
        func_00352320(W.f0E0, W.f0DC, W.f0D8, W.f122);
        break;
    }
    func_0034E8B0(W.f0DC, W.f0FC);
    switch (W.f0FC) {
    case 0:
        func_001AD6D0(D_00388EC0[0x111], 0x80, 0);
        break;
    case 1:
        switch (W.f127) {
        case 0:
            func_001AD6D0(D_00388EC0[0x147], 0x80, 0);
            break;
        case 1:
            func_001AD6D0(D_00388EC0[0x148], 0x80, 0);
            break;
        }
        break;
    case 2:
        func_001AD6D0(D_00388EC0[0x149], 0x80, 0);
        break;
    case 7:
        switch (W.f127) {
        case 0:
            func_001AD6D0(D_00388EC0[0x14A], 0x80, 0);
            break;
        case 1:
            func_001AD6D0(D_00388EC0[0x14B], 0x80, 0);
            break;
        }
        break;
    case 3:
        func_001AD6D0(D_00388EC0[0x14C], 0x80, 0);
        break;
    case 4:
        switch (W.f127) {
        case 0:
            func_001AD6D0(D_00388EC0[0x14C], 0x80, 0);
            break;
        case 1:
            func_001AD6D0(D_00388EC0[0x14D], 0x80, 0);
            break;
        }
        break;
    case 5:
        func_001AD6D0(D_00388EC0[0x14E], 0x80, 0);
        break;
    case 6:
        func_001AD6D0(D_00388EC0[0x14F], 0x80, 0);
        break;
    }
}
