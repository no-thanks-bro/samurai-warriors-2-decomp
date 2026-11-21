/* func_001F0E30 - NON-MATCHING (MovieTelop.c, batch 5, promoted in batch 7).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/MovieTelop/func_001F0E30.c --diff
 * Current score (batch 7, with the real-build headers): 25 bad, orig 234 / comp 234, 90.6%.
 * Residual pattern: prologue order / lui sharing / loop-test reload (none of the 7 known patterns).
 */
/* PARKED func_001F0E30 (0x3B0): 25 bad of 234 (90.6%), 4 runs. Residuals: (1) prologue
   order/registers (the original computes `DD8 & ~3` into t0 from t3 before loading DDC);
   (2) cnt[0] = cnt[1] = 0 use two luis in the original (named D_00582DC0/D_00582DC1, i.e.
   probably separate accesses MWCC did not merge), one here; (3) the parse loop reloads
   `lbu t3,0(t1)` at the top in the original, MWCC here reuses the loop-test load (andi).
   Parser for "[text:ruby]" groups and SJIS lead bytes (0x80-0x9F, 0xE0-0xEF, 0xFA-0xFC skip 2,
   0xF0 = 2-byte escape). Found: `>= N && <= M` spelling of the SJIS ranges (35 -> 25 bad). */

/* MovieTelop.c -- 0x1F0AA0-0x1F2180 (16 functions, 0x16E0 bytes).
   Batch 5 decomp (harness), promoted into the real build in batch 7; functions tagged
   "//@ name 0xADDR" for tools/mwcc_try.py.
   Movie subtitles ("telop"): text blocks loaded from LINKDATA BNS 0x9D7 + n (mode 1) and
   0xA1E + n (mode 2), "[text:ruby]" groups, two lines laid out centred at y 0x194.
   Status: 12/16 MATCH (harness defaults, --data clean). Still INCLUDE_ASM: func_001F0E30
   (parked, nonmatching/MovieTelop/), func_001F11E0, func_001F1960, func_001F1D30.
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

/* Flags4E18F0 D_004E18F0 (f3 = bits 3-4, subtitle setting): include/types.h */

typedef struct {
    void *f0;     /* 0x00 */
    int f4;       /* 0x04 */
    int f8;       /* 0x08 */
} TelopText;

/* text drawing state (other unit, lui-addressed) */
extern float D_0047C0C0[];
extern float D_0047C0C4[];
extern u8 D_0047C0C8[];
extern u8 D_0047C0C9[];
extern u8 D_0047C0CA[];
extern u8 D_0047C0CB[];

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
} TelopLayout;
extern TelopLayout D_00582B90;

extern int D_00582B70[];
extern int D_00582B74[];
extern int D_00582B78[];
extern int D_00582B7C[];
extern int D_00582B80[];
extern int D_00582DD0[];
extern int D_00582DD4[];
extern int D_00582DD8[];
extern int D_00582DDC[];

extern void func_001475B0(void *, void *, int, int, int);
extern void func_00146630(void *, int, int, int, int *);
extern void func_001471D0(void *, int *, int *);

void func_001F0D90(int);
void func_001F0E10(void);
void func_001F0E30(void);
void func_001F1540(void);
void func_001F11E0(void);
void func_001F1870(int);
void func_001F1960(void *);
void func_001F1D30(int);
void func_001F2150(void);


//@ func_001F0E30 0x1F0E30
void func_001F0E30(void)
{
    int len = 1;
    int *hdr = (int *)((u8 *)D_0039C5EC + (D_00582DD8[0] & ~3));
    u8 *str = (u8 *)D_0039C5EC + D_00582DDC[0];
    u8 *q;
    int i;
    int j;
    u8 line;
    u8 c;
    u8 *pc;

    D_00582B90.f210 = hdr[0];
    D_00582B90.f214 = hdr[1];
    D_00582DD8[0] += 8;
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
    D_00582B90.cnt[0] = 0;
    D_00582B90.cnt[1] = 0;
    line = 0;
    if (*str != '[') {
        D_00582B90.e[0][0].text = str;
        D_00582B90.cnt[0]++;
    }
    while (*str) {
        c = *str;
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
