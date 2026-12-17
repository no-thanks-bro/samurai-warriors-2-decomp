/* tu_0019CBE0: written from scratch in staging (batch 238). The file map's row
   0x19CBE0-0x19D020 (6 functions, no data of its own); boundary: docs/notes/batch238.md,
   "Unit boundary".

   Two groups: func_0019CBE0 / func_0019CC60 copy the stage's 0x20-byte unit records
   (D_004C794C, see tu_0019BA20) from / to a save buffer, func_0019CCE0 is empty and
   func_0019CCF0 hooks a loaded set-up block in (word 0 the count, the records from +0x10) and
   clears each record's placement fields - the interface sc_ctrl.c calls. func_0019CDF0 maps
   the name id 0x297 to 0x17 / 0x18 by the current stage (byte 5 of its D_004C7844 record),
   func_0019CEC0 is the width of a two-part name (glyph widths of the font D_00361E70, scaled
   by sc / 20, a space of 8 between). */

#include "common.h"
#include "types.h"          /* D_004C794C, D_004C7844, stg_cur, func_00118E30 */

/* ---- types ---- */

/* the module's boolean (materialised: sltu before the branch) */
typedef enum { T19C_FALSE, T19C_TRUE } T19CBool;

/* a record of the stage's set-up block (0x20; tu_0019BA20's T19BW) */
typedef struct {
    u8 pad00[0x14];
    u16 f14;            /* 0x14 a fixed unit slot, 0x184 = none */
    u8 f16;             /* 0x16 side */
    u8 f17;
    u8 f18;             /* 0x18 placed already */
    u8 pad19[0x20 - 0x19];
} T19CW; /* 0x20 */

/* the font state (cmnparts.c's CpFont) as this unit reads it */
typedef struct {
    u8 pad00[0x18];
    u8 *width;          /* 0x18 glyph widths */
} T19CFont;

/* ---- data (extern) ---- */

extern T19CFont D_00361E70;     /* .data: font 1 (cmnparts.c CpFont) */

/* ---- helpers ---- */

/* the scaled width of glyph c (0 past the last glyph 0x2C7); the width is converted as an
   unsigned int (the original's bltz / srl / or path) */
#define t19c_gw(f, c, sc) ((c) >= 0x2C8 ? 0 : (int)((sc) * (f32)(u32)(f)->width[c] / 20.0f))

/* ---- code ---- */

//@ func_0019CBE0 0x19cbe0
u8 *func_0019CBE0(u8 *src)
{
    Sc4C794C *const s = &D_004C794C;
    u32 n = *s->p;
    u32 i;
    u8 *w = s->f4;
    for (i = 0; i < n; i++) {
        func_00118E30(w, src, 0x20);
        src += 0x20;
        w += 0x20;
    }
    return src;
}

//@ func_0019CC60 0x19cc60
u8 *func_0019CC60(u8 *dst)
{
    Sc4C794C *const s = &D_004C794C;
    u32 n = *s->p;
    u32 i;
    u8 *w = s->f4;
    for (i = 0; i < n; i++) {
        func_00118E30(dst, w, 0x20);
        dst += 0x20;
        w += 0x20;
    }
    return dst;
}

//@ func_0019CCE0 0x19cce0
void func_0019CCE0(void)
{
}

//@ func_0019CCF0 0x19ccf0
void func_0019CCF0(u8 *a)
{
    Sc4C794C *const s = &D_004C794C;
    u32 n;
    u32 i;
    T19CW *w;
    s->p = (int *)a;
    s->f4 = (u8 *)(w = (T19CW *)(a + 0x10));
    n = *(u32 *)a;
    for (i = 0; i < n; i++, w++) {
        w->f14 = 0x184;
        w->f16 = 0;
        w->f17 = 0;
        w->f18 = 0;
    }
}

//@ func_0019CDF0 0x19cdf0
int func_0019CDF0(int a)
{
    if (a == 0x297) {
        int k = stg_cur();
        if (D_004DEAB0.f4310 == 2) {
            k = 0x54;
        } else if (D_004DEAB0.f4310 == 3) {
            k = 0x55;
        }
        {
            Info64 *r = &D_004C7844[0][k];
            return (T19CBool)(r->pad5 != 0) ? 0x18 : 0x17;
        }
    }
    return a;
}

//@ func_0019CEC0 0x19cec0
int func_0019CEC0(int a, int b, f32 sc)
{
    T19CFont *const f = &D_00361E70;
    int w;
    a = func_0019CDF0(a);
    w = t19c_gw(f, a, sc);
    if (a != b) {
        int sp = (int)(8.0f * sc / 20.0f);
        int bw = t19c_gw(f, b, sc);
        w += bw + sp;
    }
    return w + 1;
}
