/* func_001F1960 - NON-MATCHING (MovieTelop.c, batch 7).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/MovieTelop/func_001F1960.c --diff
 * Score: 88 bad, orig 243 / comp 239, 67.5% (2 harness runs, 5 variants).
 * Residual pattern: the same parse-loop shape as the parked func_001F0E30 (the original
 * reloads `lbu t0,0(a1)` at the top of the "[text:ruby]" loop, MWCC reuses the loop-test
 * load); also the header words D_00582B78 / D_00582B7C are read twice in the original
 * (separate luis, reload after the store to L->f210) but once here, and found/k sit in
 * v0/t1 vs v1/t1. Parked at first sight per the batch-7 rule (same residual as 0x1F0E30).
 * Tried: while / guarded do-while / for(;;) break loops, "+ 4" header reads, decl order.
 * Structure [V]: clear e[2][22] text/ruby; scan the language list at D_0039C5E8+B74 up to
 * ',' (found = a byte equals D_004E2DC4[0], k = bytes + 1, B74 += k); copy the 4 header
 * words (B78, B7C) into f210/f214/x0/y0; string at B80 (B80 += strlen + 1); if found, parse
 * "[text:ruby]" groups of line 0, a '
' starts line 1 (one text) and ends the parse;
 * f234 = 0; func_001F16D0(L); B78 += 8; B7C += 8. */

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

extern void func_001475B0(void *, void *, int, int, int);
extern void func_00146630(void *, int, int, int, int *);
extern void func_001471D0(void *, int *, int *);

void func_001F0D90(int);
void func_001F0E10(void);
void func_001F0E30(void);
void func_001F1540(void);
void func_001F11E0(u32 t);
void func_001F1870(int);
void func_001F1960(TelopLayout *L);
void func_001F1D30(int);
void func_001F2150(void);

//@ func_001F1960 0x1F1960
void func_001F1960(TelopLayout *L)
{
    int i;
    int j;
    u8 *p;
    int found;
    u8 k;
    int len;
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
    L->f214 = ((int *)((u8 *)D_0039C5E8 + D_00582B78[0]))[1];
    L->x0 = ((int *)((u8 *)D_0039C5E8 + D_00582B7C[0]))[0];
    L->y0 = ((int *)((u8 *)D_0039C5E8 + D_00582B7C[0]))[1];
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
            c = *str;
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
            } else if ((c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xF0) || (c >= 0xFA && c < 0xFD)) {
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
