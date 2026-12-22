/* MovieTelop.c -- 0x1F0AA0-0x1F2180 (16 functions, 0x16E0 bytes).
   Batch 5 decomp (harness), promoted into the real build in batch 7; functions tagged
   "//@ name 0xADDR" for tools/mwcc_try.py.
   Movie subtitles ("telop"): text blocks loaded from LINKDATA BNS 0x9D7 + n (mode 1) and
   0xA1E + n (mode 2), "[text:ruby]" groups, two lines laid out centred at y 0x194.
   Status: 16/16 MATCH (harness defaults, --data clean); func_001F1960 last (batch 313). func_001F0E30: batch 102's fix, applied in batch 103. func_001F11E0 / func_001F1D30: batch 7.
   See docs/notes/batch5.md, docs/notes/batch7.md.

   Data of this unit:
     .rodata 0x37B340 "MovieTelop.c" (emitted by func_001F0D90 and func_001F1870, 1 copy; units.csv range)
     .sbss   0x39C5E0 int mode, 0x39C5E4/E8/EC buffers -- extern
     .bss    0x582B70.. counters, 0x582B90 TelopLayout (to 0x582DC2), 0x582DD0..DDC reader
             state -- extern */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "macros.h"
#include "font.h"     /* func_001475B0 / func_00146630, D_0047C0B4 / C0 / C4 */

/* Flags4E18F0 D_004E18F0 (f3 = bits 3-4, subtitle setting): include/types.h */

typedef struct {
    void *f0;     /* 0x00 */
    int f4;       /* 0x04 */
    int f8;       /* 0x08 */
} TelopText;

/* text colour bytes D_0047C0C8 .. D_0047C0CB: font.h (batch 73) */

extern int D_0039C5E0;      /* mode: 0 off, 1, 2, 3 */
extern u8 *D_0039C5E4;      /* D_00582B70[0] entries of 0x238 bytes */
extern int *D_0039C5E8;
extern int *D_0039C5EC;     /* loaded telop block: count, then entries */

/* 0x582B90 (.bss): the two subtitle lines being shown */
typedef struct {
    u8 *text;     /* 0x00 */
    u8 *ruby;     /* 0x04 reading of a "[text:ruby]" group */
    int f8;
} TelopEnt;

typedef struct {
    TelopEnt e[2][22]; /* 0x000 */
    int f210;          /* 0x210 = D_00582DA0 */
    int f214;          /* 0x214 = D_00582DA4 */
    int x0;            /* 0x218 */
    int y0;            /* 0x21C */
    int x[2];          /* 0x220 */
    int y[2];          /* 0x228 */
    u8 cnt[2];         /* 0x230 = D_00582DC0, D_00582DC1 */
    int f234;          /* 0x234 (cleared by func_001F1960) */
} TelopLayout; /* 0x238: also the entries of D_0039C5E4 */
extern TelopLayout D_00582B90;

extern int D_00582B70[];
extern int D_00582B74[];
extern int D_00582B78[];
extern int D_00582B7C[];
extern int D_00582B80[];
extern u32 D_00582DD0[];   /* line count */
extern u32 D_00582DD4[];   /* next line (from 1) */
extern int D_00582DD8[];
extern int D_00582DDC[];
/* the labels func_001F0E30's relocations use inside D_00582B90 (batch 102) */
extern u8 D_00582DC0[];
extern u8 D_00582DC1[];
extern int D_00582DA0[];
extern int D_00582DA4[];
#define TL ((TelopLayout *)D_0039C5E4)

/* func_001471D0: font.h (batch 73) */

static void func_001F0D90(int);
static void func_001F0E10(void);
static void func_001F0E30(void);
static void func_001F1540(void);
static void func_001F11E0(u32 t);
static void func_001F1870(int);
static void func_001F1960(TelopLayout *L);
static void func_001F1D30(u32 t);
static void func_001F2150(void);

//@ func_001F0AA0 0x1F0AA0
static void func_001F0AA0(TelopText *t, int a1, int a2, u8 a3, int a4)
{
    u8 buf[0x100];

    D_0047C0C9[0] = D_0047C0C8[0] = a3;
    D_0047C0CB[0] = D_0047C0CA[0] = a3;
    t->f8 = a4;
    if (t->f0) {
        func_001475B0(t->f0, buf, 0x1B8, 0, 0);
        D_0047C0C0[0] = 20.0f;
        D_0047C0C4[0] = 20.0f;
        func_00146630(buf, a1, a2, 2, &t->f8);
    }
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0C8[0] = 0x80;
    D_0047C0C9[0] = 0x80;
    D_0047C0CA[0] = 0x80;
    D_0047C0CB[0] = 0x80;
}

//@ func_001F0B80 0x1F0B80
static int func_001F0B80(int a0)
{
    return a0;
}

//@ func_001F0B90 0x1F0B90
static int func_001F0B90(int a0)
{
    return a0;
}

//@ func_001F0BA0 0x1F0BA0
void func_001F0BA0(int n)
{
    func_001F0B80(n);
    func_001F0B90(n);
    if (n > 0x46) {
        D_0039C5E0 = 0;
    } else if (!D_004E18F0.f3) {
        D_0039C5E0 = 0;
    } else {
        D_0039C5E0 = 1;
    }
    switch (D_0039C5E0) {
    case 3:
        func_001F0D90(n);
        func_001F1870(n);
        break;
    case 1:
        func_001F0D90(n);
        break;
    case 2:
        func_001F1870(n);
        break;
    case 0:
        break;
    }
}

//@ func_001F0C80 0x1F0C80
void func_001F0C80(void)
{
    switch (D_0039C5E0) {
    case 3:
        func_001F0E10();
        func_001F2150();
        break;
    case 1:
        func_001F0E10();
        break;
    case 2:
        func_001F2150();
        break;
    case 0:
        break;
    }
}

//@ func_001F0D00 0x1F0D00
void func_001F0D00(u32 a0)
{
    switch (D_0039C5E0) {
    case 3:
        func_001F11E0(a0);
        func_001F1D30(a0);
        break;
    case 1:
        func_001F11E0(a0);
        break;
    case 2:
        func_001F1D30(a0);
        break;
    case 0:
        break;
    }
}

//@ func_001F0D90 0x1F0D90
static void func_001F0D90(int n)
{
    int count;

    D_0039C5EC = func_001026A0(1, n + 0x9D7, NULL, 1, 0, 0, "MovieTelop.c", 181);
    count = D_0039C5EC[0];
    D_00582DD0[0] = count;
    D_00582DD4[0] = 1;
    D_00582DD8[0] = 4;
    D_00582DDC[0] = count * 8 + 4;
    func_001F0E30();
}

//@ func_001F0E10 0x1F0E10
static void func_001F0E10(void)
{
    func_00102E90(D_0039C5EC);
    D_0039C5EC = NULL;
}

/* func_001F0E30: batch 102 (a named offset local ranks before the unnamed CSE value of the
   base load; `line = 0` before the cnt pair) */
//@ func_001F0E30 0x1F0E30
static void func_001F0E30(void)
{
    int off = D_00582DD8[0];
    int len = 1;
    int *hdr = (int *)((u8 *)D_0039C5EC + (off & ~3));
    u8 *str;
    u8 *q;
    int i;
    int j;
    u8 line;
    u8 c;
    u8 *pc;

    D_00582DA0[0] = hdr[0];
    D_00582DA4[0] = hdr[1];
    str = (u8 *)D_0039C5EC + D_00582DDC[0];
    D_00582DD8[0] = off + 8;
    for (q = str; *q; q++) {
        len++;
    }
    D_00582DDC[0] += len;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 22; j++) {
            D_00582B90.e[i][j].text = NULL;
            D_00582B90.e[i][j].ruby = NULL;
        }
    }
    line = 0;
    D_00582DC0[0] = 0;
    D_00582DC1[0] = 0;
    if (*str != '[') {
        D_00582B90.e[0][0].text = str;
        D_00582DC0[0]++;
    }
    while (*str) {
        c = *(volatile u8 *)str;
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || (c >= 0xFA && c <= 0xFC)) {
            str += 2;
        } else if (c == 0xF0) {
            str += 2;
        } else if (c == '[') {
            *str++ = 0;
            D_00582B90.e[line][D_00582B90.cnt[line]].text = str;
        } else if (c == ':') {
            *str++ = 0;
            D_00582B90.e[line][D_00582B90.cnt[line]].ruby = str;
        } else if (c == ']') {
            *str++ = 0;
            pc = &D_00582B90.cnt[line];
            (*pc)++;
            if (*str != '[' && *str != ']' && *str != 0 && *str != 0x0A) {
                D_00582B90.e[line][*pc].text = str;
                (*pc)++;
            }
        } else if (c == 0x0A) {
            *str++ = 0;
            line++;
            if (*str != '[' && *str != ']' && *str != 0 && *str != 0x0A) {
                D_00582B90.e[line][D_00582B90.cnt[line]].text = str;
                D_00582B90.cnt[line]++;
            }
        } else {
            str++;
        }
    }
    func_001F1540();
    D_00582DD4[0]++;
}

/* per-frame update of mode 1 (called by func_001F0D00 with the movie frame t): draws the two
   lines between f210 and f214, fading over 6 frames at both ends; past f214 loads the next */
//@ func_001F11E0 0x1F11E0
static void func_001F11E0(u32 t)
{
    u8 alpha;
    int i;
    int j;
    int x;
    int w;
    int h;
    u32 d;

    if (t < D_00582B90.f210) {
        return;
    }
    if (t >= D_00582B90.f210 && t <= D_00582B90.f214) {
        d = D_00582B90.f214 - t;
        if ((f32)d <= 6.0f) {
            alpha = (u8)(128.0f * ((f32)d / 6.0f));
        } else {
            d = t - D_00582B90.f210;
            if ((f32)d <= 6.0f) {
                alpha = (u8)(128.0f * ((f32)d / 6.0f));
            } else {
                alpha = 0x80;
            }
        }
        for (i = 0; i < 2; i++) {
            if (D_00582B90.e[i][0].text == NULL) {
                return;
            }
            x = D_00582B90.x[i];
            for (j = 0; j < D_00582B90.cnt[i]; j++) {
                func_001F0AA0((TelopText *)&D_00582B90.e[i][j], x, D_00582B90.y[i], alpha, 0);
                D_0047C0C0[0] = 20.0f;
                D_0047C0C4[0] = 20.0f;
                func_001471D0(D_00582B90.e[i][j].text, &w, &h);
                D_0047C0C0[0] = 16.0f;
                D_0047C0C4[0] = 16.0f;
                x += w;
            }
        }
    } else if (t > D_00582B90.f214) {
        if (D_00582DD0[0] >= D_00582DD4[0]) {
            func_001F0E30();
        }
    }
}

//@ func_001F1540 0x1F1540
static void func_001F1540(void)
{
    int nl = 0;
    int i;
    int width;
    int j;
    int k;
    u8 buf[0x108];
    int w;
    int h;

    k = 0; /* not reset per line */
    for (i = 0; i < 2; i++) {
        if (D_00582B90.e[i][0].text == NULL) {
            break;
        }
        width = 0;
        for (j = 0; j < D_00582B90.cnt[i]; j++) {
            func_001475B0(D_00582B90.e[i][j].text, buf, 0x1B8, 0, 0);
            D_0047C0C0[0] = 20.0f;
            D_0047C0C4[0] = 20.0f;
            func_001471D0(buf, &w, &h);
            D_0047C0C0[0] = 16.0f;
            D_0047C0C4[0] = 16.0f;
            width += w;
        }
        for (; buf[k] != 0; k++) {
            if (buf[k] == '\n') {
                nl = 1;
                break;
            }
        }
        D_00582B90.x[i] = (640 - width) / 2;
        D_00582B90.y[i] = h * i + 0x194 - (nl ? 10 : 0);
    }
}

//@ func_001F16D0 0x1F16D0
static void func_001F16D0(TelopLayout *L)
{
    int i;
    int j;
    u8 buf[0x100];
    int width[2];
    int w;
    int h;

    for (i = 0; i < 2; i++) {
        if (L->e[i][0].text == NULL) {
            break;
        }
        width[i] = 0;
        for (j = 0; j < L->cnt[i]; j++) {
            func_001475B0(L->e[i][j].text, buf, 0x1B8, 0, 0);
            D_0047C0C0[0] = 20.0f;
            D_0047C0C4[0] = 20.0f;
            func_001471D0(buf, &w, &h);
            D_0047C0C0[0] = 16.0f;
            D_0047C0C4[0] = 16.0f;
            width[i] += w;
        }
    }
    for (i = 0; i < 2; i++) {
        L->x[i] = L->x0 + MAX(width[0], width[1]) / 2 - width[i] / 2;
        L->y[i] = L->y0 + i * 20;
    }
}

//@ func_001F1870 0x1F1870
static void func_001F1870(int n)
{
    int cnt;
    u32 i;

    D_0039C5E8 = func_001026A0(1, n + 0xA1E, NULL, 1, 0, 0, "MovieTelop.c", 434);
    cnt = D_0039C5E8[0];
    D_00582B70[0] = cnt;
    D_00582B74[0] = 8;
    D_00582B78[0] = D_00582B74[0] + D_0039C5E8[1];
    D_00582B7C[0] = D_00582B78[0] + cnt * 8;
    D_00582B80[0] = D_00582B7C[0] + cnt * 8;
    D_0039C5E4 = func_00102D00(cnt * 0x238);
    for (i = 0; i < D_00582B70[0]; i++) {
        func_001F1960((TelopLayout *)(D_0039C5E4 + i * 0x238));
    }
}

/* fills one entry of D_0039C5E4 (mode 2): the language list, the times and place, and the
   "[text:ruby]" groups of its string */
//@ func_001F1960 0x1f1960
static void func_001F1960(TelopLayout *L)
{
    int i;
    int j;
    u8 *p;
    int len;
    int found;
    u8 k;
    u8 *str;
    u8 *q;
    u8 c;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 22; j++) {
            L->e[i][j].text = NULL;
            L->e[i][j].ruby = NULL;
        }
    }
    p = (u8 *)D_0039C5E8 + D_00582B74[0];
    k = 1;
    found = 0;
    for (; *p != ','; p++, k++) {
        if (*p == D_004E2DC4[0]) {
            found = 1;
        }
    }
    D_00582B74[0] += k;
    L->f210 = ((int *)((u8 *)D_0039C5E8 + D_00582B78[0]))[0];
    /* the second read of each offset goes through the neighbour label: the original reads it again */
    L->f214 = ((int *)((u8 *)D_0039C5E8 + D_00582B74[1]))[1];
    L->x0 = ((int *)((u8 *)D_0039C5E8 + D_00582B7C[0]))[0];
    L->y0 = ((int *)((u8 *)D_0039C5E8 + D_00582B78[1]))[1];
    str = (u8 *)D_0039C5E8 + D_00582B80[0];
    len = 1;
    for (q = str; *q; q++) {
        len++;
    }
    D_00582B80[0] += len;
    if (found) {
        L->cnt[0] = 0;
        L->cnt[1] = 0;
        if (*str != '[') {
            L->e[0][0].text = str;
            L->cnt[0]++;
        }
        while (*str) {
            c = *(volatile u8 *)str;
            if (c == '[') {
                *str++ = 0;
                L->e[0][L->cnt[0]].text = str;
            } else if (c == ':') {
                *str++ = 0;
                L->e[0][L->cnt[0]].ruby = str;
            } else if (c == ']') {
                *str++ = 0;
                L->cnt[0]++;
                if (*str != '[' && *str != ']' && *str != 0 && *str != 0x0A) {
                    L->e[0][L->cnt[0]].text = str;
                    L->cnt[0]++;
                }
            } else if (c == 0x0A) {
                *str++ = 0;
                if (*str != '[' && *str != ']' && *str != 0 && *str != 0x0A) {
                    L->e[1][L->cnt[1]].text = str;
                    L->cnt[1]++;
                }
                break;
            } else if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || (c >= 0xFA && c <= 0xFC)) {
                str += 2;
            } else if (c == 0xF0) {
                str += 2;
            } else {
                str++;
            }
        }
    }
    L->f234 = 0;
    func_001F16D0(L);
    D_00582B78[0] += 8;
    D_00582B7C[0] += 8;
}

/* per-frame update/draw of mode 2: every entry of D_0039C5E4 visible at frame t, lines
   0x18 apart from y0, fading like func_001F11E0; D_0047C0B4 = 6 while drawing */
//@ func_001F1D30 0x1F1D30
static void func_001F1D30(u32 t)
{
    u32 n;
    u8 alpha;
    int i;
    int j;
    int x;
    int y;
    int w;
    int h;
    u32 d;

    D_0047C0B4[0] = 6;
    for (n = 0; n < D_00582B70[0]; n++) {
        if (t < TL[n].f210) {
            continue;
        }
        if (t >= TL[n].f210 && t <= TL[n].f214) {
            d = TL[n].f214 - t;
            if ((f32)d <= 6.0f) {
                alpha = (u8)(128.0f * ((f32)d / 6.0f));
            } else {
                d = t - TL[n].f210;
                if ((f32)d <= 6.0f) {
                    alpha = (u8)(128.0f * ((f32)d / 6.0f));
                } else {
                    alpha = 0x80;
                }
            }
            y = TL[n].y0;
            for (i = 0; i < 2; i++) {
                if (TL[n].e[i][0].text == NULL) {
                    break;
                }
                x = TL[n].x[i];
                /* [V] the count is read from entry i, byte i (not entry n): written on the byte
                   pointer, as TL[i].cnt[i] the address operands come out swapped */
                for (j = 0; j < (D_0039C5E4 + i * 0x238)[0x230 + i]; j++) {
                    func_001F0AA0((TelopText *)&TL[n].e[i][j], x, y, alpha, 1);
                    if (TL[n].e[i][j].text) {
                        D_0047C0C0[0] = 20.0f;
                        D_0047C0C4[0] = 20.0f;
                        func_001471D0(TL[n].e[i][j].text, &w, &h);
                        D_0047C0C0[0] = 16.0f;
                        D_0047C0C4[0] = 16.0f;
                        x += w;
                    }
                }
                y += 0x18;
            }
            D_0047C0C8[0] = 0x80;
            D_0047C0C9[0] = 0x80;
            D_0047C0CA[0] = 0x80;
            D_0047C0CB[0] = 0x80;
        }
    }
    D_0047C0B4[0] = 5;
}

//@ func_001F2150 0x1F2150
static void func_001F2150(void)
{
    func_00102E90(D_0039C5E8);
    D_0039C5E8 = NULL;
    func_00102E90(D_0039C5E4);
    D_0039C5E4 = NULL;
}
