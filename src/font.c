/* font.c -- 0x144340-0x147B20 (17 functions). Written as a staging file in batch 94, promoted in
   batch 95.
   The text renderer. The file map's row (0x146310-0x147B20, 11 functions) is too narrow: the
   six functions of tu_00144340 (0x144340-0x146310) are font.c's per-mode glyph draws - the
   draw table D_00376CE0 (in font.c's .rodata row) holds their addresses, only
   func_00146630 calls through it, and they use font.c's state D_0047C0A0 and font record
   D_00361EA0 (font.c .data); tu_00144340 has no data of its own (docs/notes/batch94.md
   "Unit boundary").
   Data: the two fonts D_00361E40[] (FontRec, 0x30; loaded by func_00147930, 1 = the 2-byte
   font), the draw state D_0047C0A0 (FontState, 0x30: colours, mode, cell size, line height;
   many units set its members through font.h's labels D_0047C0A4 ..), the colour table
   D_00376C80[24] (shared with cmnparts.c). Text: bytes 0x20..0x7E, Shift-JIS lead bytes
   (drawn as glyph 0x40), "\n", "\t", "[nn" (colour nn), "]" (colours back), 0xF0 + code
   (an icon, func_001463B0).
   Notes: docs/notes/batch94.md, batch95.md. */

#include "common.h"
#include "types.h"
#include "macros.h"         /* MAX */
#include "linkdata.h"       /* func_001026A0, func_00102E90 */
#include "font.h"           /* func_001475B0 / 0x146630 / 0x146F10 / 0x147060 / 0x1471D0 */

/* ---- types ---- */

/* a colour of the table D_00376C80 (byte copies: alignment 1) */
typedef struct {
    u8 r, g, b, a;
} FnRgba;

/* a font (D_00361E40[2], 0x30; cmnparts.c's CpFont is a view of [1]) */
typedef struct {
    u64 tex;            /* 0x00 texture handle */
    u64 clut;           /* 0x08 second handle (-1 = none) */
    void *f10;          /* 0x10 non-NULL: 2-byte codes (glyph = code | 0x80000000) */
    u32 n;              /* 0x14 glyphs from 0x20 */
    u8 *wtab;           /* 0x18 glyph widths (NULL = fixed width) */
    u16 tw;             /* 0x1C texture width */
    u16 th;             /* 0x1E */
    u16 gw;             /* 0x20 width the wtab values are relative to */
    u16 f22;
    u16 cw;             /* 0x24 cell width at size 20 */
    u16 ch;             /* 0x26 cell height at size 20 */
    u16 cols;           /* 0x28 */
    u16 rows;           /* 0x2A */
    int f2C;
} FontRec;              /* 0x30 */

struct FontState;

/* the glyph draw context (a local of func_00146630, passed to the draws) */
typedef struct FontCtx {
    int *f00;           /* 0x00 func_00146630's last argument */
    FontRec *rec;       /* 0x04 */
    int code;           /* 0x08 glyph index (func_00146370) / icon code */
    int x;              /* 0x0C */
    int y;              /* 0x10 */
    int w;              /* 0x14 */
    int h;              /* 0x18 */
    int pri;            /* 0x1C func_00146630's a */
    FnRgba col[4];      /* 0x20 the 4 corner colours */
    int n;              /* 0x30 glyphs drawn */
} FontCtx;              /* 0x34 */

/* the draw state D_0047C0A0 (0x30) */
typedef struct FontState {
    void (*cb)(FontCtx *c, struct FontState *s);   /* 0x00 mode 5 draw (func_001462D0) */
    int col[4];         /* 0x04 corner colours (D_00376C80 index) */
    int col2;           /* 0x14 second colour of modes 3..5 */
    int mode;           /* 0x18 draw mode (D_00376CE0 index) */
    int f1C;            /* 0x1C */
    f32 w;              /* 0x20 text size (16.0) */
    f32 h;              /* 0x24 */
    u8 a[4];            /* 0x28 corner alphas */
    u8 lh;              /* 0x2C line height */
    u8 pad2D[2];
    u8 b0 : 1;          /* 0x2F bit 0: fixed advance (centred glyphs) */
    u8 b1 : 1;          /*      bit 1: advance 12 */
} FontState;            /* 0x30 */

/* ---- data (asm) ---- */
extern FontRec D_00361E40[];                    /* .data */
extern FontState D_0047C0A0;                    /* .bss */
extern const FnRgba D_00376C80[];               /* .rodata [24], shared with cmnparts.c */
extern void (*const D_00376CE0[])(FontCtx *);   /* .rodata [8] the draws, index FontState.mode */

/* ---- other units ---- */
void func_001AB080(int x, int y, int z, int a, int pri, u32 w, u32 h);   /* tu_001AABA0 (asm) */
void func_001AB350(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001AADB0(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001AB620(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001ABBC0(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001AB8F0(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001ABE90(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001AC160(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001AC430(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001AC700(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001AC9D0(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001ACCA0(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* tu_001ACD60 (asm) */
void func_001ACD60(int x, int y, int z, int a, int pri, u32 w, u32 h);
void func_001ACF80(int x, int y, int z, int a, int pri, u32 w, u32 h);

/* ---- this unit ---- */
int func_00146370(FontRec *rec, int c);
void func_001463B0(FontCtx *c);
/* func_00146630, func_001471D0: font.h */

/* a Shift-JIS lead byte (the `<=` forms are the original's: with `< 0xA0` the compares of the
   first two ranges land in another register) */
#define FN_SJIS(c) (((c) >= 0x80 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xEF) || \
                    ((c) >= 0xFA && (c) <= 0xFC))

INCLUDE_ASM("asm/nonmatchings/font", func_00144340);

INCLUDE_ASM("asm/nonmatchings/font", func_00144830);

INCLUDE_ASM("asm/nonmatchings/font", func_00144C30);

INCLUDE_ASM("asm/nonmatchings/font", func_00145060);

INCLUDE_ASM("asm/nonmatchings/font", func_00145C30);

/* mode 5: the state's callback */
//@ func_001462D0 0x1462d0
void func_001462D0(FontCtx *c) {
    FontState *s = &D_0047C0A0;
    if (D_0047C0A0.cb != NULL) {
        s->cb(c, s);
    }
}

/* GS set-up before a text draw (not in mode 5) */
//@ func_00146310 0x146310
void func_00146310(int a) {
    u64 *p;

    if (D_0047C0A0.mode != 5) {
        p = func_001051D0();
        p[2] = 0x44;
        p[3] = 0x43;
        func_00105310(p, a);
    }
}

/* the glyph index of character c in font rec (batch 97: the reversed ternary `r >= n ? 8 : r`
   gives the original's `b` over the empty arm; an if without else does not) */
//@ func_00146370 0x146370
int func_00146370(FontRec *rec, int c) {
    int r;
    if (rec->f10 != NULL) {
        return c | 0x80000000;
    }
    r = c - 0x20;
    r = r >= rec->n ? 8 : r;
    return r;
}

/* an icon (0xF0 + code) */
//@ func_001463B0 0x1463B0
void func_001463B0(FontCtx *c) {
    FontState *fs = &D_0047C0A0;

    switch (c->code) {
    case 0:
        func_001AB080(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 1:
        func_001AB350(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 2:
        func_001AADB0(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 3:
        func_001AB620(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 4:
        func_001AC160(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 5:
        func_001AC430(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 6:
        func_001AC700(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 7:
        func_001AC9D0(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 8:
        func_001ACCA0(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w * 2, c->h);
        break;
    case 10:
        func_001ACD60(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w * 2, c->h);
        break;
    case 12:
        func_001ABE90(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 13:
        func_001ABBC0(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 14:
        func_001AB8F0(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w, c->h);
        break;
    case 15:
        func_001ACF80(c->x, c->y, fs->f1C, c->col[0].a, c->pri, c->w * 2, c->h);
        break;
    }
}

/* draw text s at (x, y) */
//@ func_00146630 0x146630
void func_00146630(void *buf, int x, int y, int a, int *b) {
    int x0;
    u8 *s = buf;
    FontState *fs = &D_0047C0A0;
    FontCtx c;
    f32 fw = D_0047C0A0.w;
    f32 fh = D_0047C0A0.h;
    int cw, ch;
    int code;
    f32 t;
    int k;
    int i;

    c.f00 = b;
    c.y = y;
    c.pri = a;
    c.n = 0;
    c.x = x;
    c.rec = D_00361E40;
    cw = (u16)(c.rec->cw * fw / 20.0f);
    ch = (u16)(c.rec->ch * fh / 20.0f);
    c.col[0] = D_00376C80[D_0047C0A0.col[0]];
    c.col[0].a = D_0047C0A0.a[0];
    c.col[1] = D_00376C80[D_0047C0A0.col[1]];
    c.col[1].a = D_0047C0A0.a[1];
    c.col[2] = D_00376C80[D_0047C0A0.col[2]];
    c.col[2].a = D_0047C0A0.a[2];
    c.col[3] = D_00376C80[D_0047C0A0.col[3]];
    c.col[3].a = D_0047C0A0.a[3];
    if (D_0047C0A0.mode == 3 || fs->mode == 4 || fs->mode == 5) {
        c.col[1] = D_00376C80[fs->col2];
        c.col[1].a = fs->a[1];
    }
    func_00146310(a);
    while ((k = *s) != 0) {
        switch (k) {
        case '\n':
            c.y += fs->lh;
            c.x = x;
            break;
        case '\t':
            c.x = (c.x + (((int)fw >> 1) << 2) - 1) / (((int)fw >> 1) << 2) * (((int)fw >> 1) << 2);
            break;
        case '[':
            s++;
            i = (*s - '0') * 10;
            s++;
            i += *s - '0';
            c.col[0] = c.col[1] = c.col[2] = c.col[3] = D_00376C80[i];
            c.col[0].a = fs->a[0];
            c.col[1].a = fs->a[1];
            c.col[2].a = fs->a[2];
            c.col[3].a = fs->a[3];
            break;
        case ']':
            c.col[0] = D_00376C80[fs->col[0]];
            c.col[1] = D_00376C80[fs->col[1]];
            c.col[2] = D_00376C80[fs->col[2]];
            c.col[3] = D_00376C80[fs->col[3]];
            c.col[0].a = fs->a[0];
            c.col[1].a = fs->a[1];
            c.col[2].a = fs->a[2];
            c.col[3].a = fs->a[3];
            break;
        default:
            if (k >= 0x20 && k < 0x7F) {
                code = (u8)k;
            } else if (FN_SJIS(k)) {
                s++;
                code = 0x40;
            } else {
                if (k == 0xF0) {
                    s++;
                    c.code = *s - 0x40;
                    c.w = (u32)fw;
                    c.h = (u32)fh;
                    func_001463B0(&c);
                    c.x += (u32)c.w;
                    if (c.code == 8 || c.code == 10 || c.code == 15) {
                        s += 2;
                        c.x += (u32)c.w;
                    }
                }
                break;
            }
            c.code = func_00146370(c.rec, code);
            c.w = cw;
            c.h = ch;
            if (c.rec->wtab != NULL) {
                x0 = c.x;
                if (D_0047C0A0.b0) {
                    t = (f32)(c.rec->cw * c.rec->wtab[c.code] / c.rec->gw);
                    c.x += (c.w - (int)(t * fw / 20.0f)) / 2;
                } else if (D_0047C0A0.b1) {
                    c.x += (12 - c.rec->wtab[c.code]) / 2;
                }
            }
            D_00376CE0[fs->mode](&c);
            c.n++;
            if (c.rec->wtab == NULL) {
                c.x += (u32)c.w;
            } else if (D_0047C0A0.b0) {
                c.x = x0 + c.w;
            } else if (D_0047C0A0.b1) {
                c.x = x0 + 12;
            } else {
                t = (f32)(c.rec->cw * c.rec->wtab[c.code] / c.rec->gw);
                c.x += (int)(t * fw / 20.0f);
            }
            break;
        }
        s++;
    }
}

/* draw text s in a w x h box at (x, y): the size shrinks to fit */
//@ func_00146F10 0x146F10
void func_00146F10(void *s, int x, int y, int w, int h, int a, int b) {
    f32 sw = D_0047C0A0.w;
    f32 sh = D_0047C0A0.h;
    f32 nw = sw;
    f32 nh = sh;
    int tw, th;

    func_001471D0(s, &tw, &th);
    if (w < tw) {
        nw = (f32)w * sw / (f32)tw;
    }
    if (h < th) {
        nh = (f32)h * sh / (f32)th;
    }
    D_0047C0A0.w = nw;
    D_0047C0A0.h = nh;
    func_00146630(s, x, y, a, (int *)b);
    D_0047C0A0.w = sw;
    D_0047C0A0.h = sh;
}

/* the same, centred in the box */
//@ func_00147060 0x147060
void func_00147060(void *s, int x, int y, int w, int h, int a, int b) {
    f32 sw = D_0047C0A0.w;
    f32 sh = D_0047C0A0.h;
    f32 nw = sw;
    f32 nh = sh;
    int tw, th;

    func_001471D0(s, &tw, &th);
    if (w < tw) {
        nw = (f32)w * sw / (f32)tw;
    }
    if (h < th) {
        nh = (f32)h * sh / (f32)th;
    }
    D_0047C0A0.w = nw;
    D_0047C0A0.h = nh;
    func_001471D0(s, &tw, &th);
    func_00146630(s, x + (w - tw) / 2, y, a, (int *)b);
    D_0047C0A0.w = sw;
    D_0047C0A0.h = sh;
}

/* the width (returned, and *pw) and height (*ph) of text str at the current size (batch 97: the
   width-table test reads through `((FontRec *volatile)rec)->wtab` - the original's
   `lw v0, 0x18(s4)` through the register copy, not CSE'd with the later rec->wtab) */
//@ func_001471D0 0x1471d0
int func_001471D0(void *str, int *pw, int *ph) {
    u8 *s = str;
    FontRec *rec;
    int x = 0;
    int max = 0;
    int h = 0;
    f32 fw = D_0047C0A0.w;
    FontState *fs = &D_0047C0A0;
    int c;
    int code;
    f32 t;

    if (*s != 0) {
        h = fs->h;
    }
    rec = D_00361E40;
    while ((c = *s) != 0) {
        switch (c) {
        case '\n':
            x = MAX(x, max);
            max = x;
            x = 0;
            h += fs->lh;
            break;
        case '\t':
            break;
        case '[':
            s += 2;
            break;
        case ']':
            break;
        default:
            if (c >= 0x20 && c < 0x7F) {
                code = (u8)c;
            } else if (FN_SJIS(c)) {
                s++;
                code = 0x40;
            } else {
                if (c == 0xF0) {
                    s++;
                    x += (int)fw;
                }
                break;
            }
            if (((FontRec *volatile)rec)->wtab == NULL || D_0047C0A0.b0) {
                x += (int)((f32)rec->cw * fw / 20.0f);
            } else if (D_0047C0A0.b1) {
                x += 12;
            } else {
                t = (f32)(rec->cw * rec->wtab[func_00146370(rec, code)] / rec->gw);
                x += (int)(t * fw / 20.0f);
            }
            break;
        }
        s++;
    }
    x = MAX(x, max);
    if (pw != NULL) {
        *pw = x;
    }
    if (ph != NULL) {
        *ph = h;
    }
    return x;
}

/* the number of characters of text s */
//@ func_001474C0 0x1474C0
int func_001474C0(u8 *s) {
    int n = 0;
    int c;

    while ((c = *s) != 0) {
        switch (c) {
        case '\n':
            break;
        case '\t':
            break;
        case '[':
            s += 2;
            break;
        case ']':
            break;
        default:
            if (c >= 0x20 && c < 0x7F) {
                n++;
            } else if (FN_SJIS(c)) {
                n++;
                s++;
            } else if (c == 0xF0) {
                n++;
                s++;
            }
            break;
        }
        s++;
    }
    return n;
}

/* copy text msg to buf, breaking lines at spaces to fit width w; *pw / *ph = the size */
//@ func_001475B0 0x1475b0
int func_001475B0(void *msg, void *buf, int w, int *pw, int *ph) {
    u8 *brk = msg;
    FontState *fs = &D_0047C0A0;
    u8 *s = msg;
    u8 *d = buf;
    int h = 0;
    int x = 0;
    int max = 0;
    int bx = 0;
    f32 fw = D_0047C0A0.w;
    FontRec *rec;
    int c;
    int code;
    f32 t;
    if (*s != 0) {
        h = fs->h;
    }
    while ((c = *s) != 0) {
        if (c != '\n' && x >= w) {
            *brk = '\n';
            max = MAX(max, bx);
            x -= bx;
            h += fs->lh;
        }
        c = *s;
        switch (c) {
        case '\n':
            x = MAX(x, max);
            max = x;
            x = 0;
            h += fs->lh;
            break;
        case '\t':
            break;
        case '[':
            d[0] = c;
            d[1] = s[1];
            s += 2;
            d += 2;
            break;
        case ']':
            break;
        case ' ':
            brk = d;
            bx = x;
        default:
            if (c >= 0x20 && c < 0x7F) {
                code = (u8)c;
            } else if (FN_SJIS(c)) {
                s++;
                code = 0x40;
            } else {
                if (c == 0xF0) {
                    s++;
                    *d++ = c;
                    x += (int)fw;
                }
                break;
            }
            rec = D_00361E40;
            if (D_00361E40[0].wtab == NULL || D_0047C0A0.b0) {
                x += (int)((f32)rec->cw * fw / 20.0f);
            } else {
                t = (f32)(rec->cw * rec->wtab[func_00146370(rec, code)] / rec->gw);
                                x += (int)(t * fw / 20.0f);
            }
            break;
        }
        *d = *s;
        s++;
        d++;
    }
    *d = *s;
    x = MAX(x, max);
    if (pw != NULL) {
        *pw = x;
    }
    if (ph != NULL) {
        *ph = h;
    }
    return x;
}

/* load font i (0: LINKDATA 1/1, 1: 1/2) */
//@ func_00147930 0x147930
void func_00147930(int i) {
    FontRec *r = &D_00361E40[i];
    void *p;

    switch (i) {
    case 0:
        p = func_001026A0(1, 1, NULL, 1, 0, 0, "font.c", 779);
        r->tex = func_001077F0(p, 0x3CA0, 0x3EE2);
        r->clut = -1;
        func_00102E90(p);
        break;
    case 1:
        p = func_001026A0(1, 2, NULL, 1, 0, 0, "font.c", 785);
        r->tex = func_001077F0(p, 0x38A0, 0x3EE0);
        r->clut = func_00107040(r->tex, 0x3EE1);
        func_00102E90(p);
        break;
    }
}

/* load both fonts, reset the draw state */
//@ func_00147A30 0x147A30
void func_00147A30(void) {
    func_00147930(0);
    func_00147930(1);
    D_0047C0A0.cb = NULL;
    D_0047C0A0.col[0] = 5;
    D_0047C0A0.col[1] = 5;
    D_0047C0A0.col[2] = 5;
    D_0047C0A0.col[3] = 5;
    D_0047C0A0.col2 = 5;
    D_0047C0A0.a[0] = 0x80;
    D_0047C0A0.a[1] = 0x80;
    D_0047C0A0.a[2] = 0x80;
    D_0047C0A0.a[3] = 0x80;
    D_0047C0A0.mode = 1;
    D_0047C0A0.f1C = 0;
    D_0047C0A0.w = 16.0f;
    D_0047C0A0.h = 16.0f;
    D_0047C0A0.lh = 0x14;
    D_0047C0A0.b0 = 0;
    D_0047C0A0.b1 = 0;
}
