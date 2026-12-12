/* func_002C4DA0 (0x2C4DA0, 0x330) -- PARKED, batch 188: best 85.1% (41 bad, orig 202 / compiled 200 insns).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_002C2160.c --variants staging/nonmatching/tu_002C2160/func_002C4DA0.c --short
   Diff class: control flow padding + scheduling (two if/else joins padded here, the template copy
   ordered differently).
   The digits of a result page: a is the old, b the new value record (T2C2Lv's ten words), mode
   0 / 1 picks the colour test (func_002C4CB0 / func_002C4BC0 against the .data template
   D_0036D0D0, ten limits) and the position table; draws b[0], b[1] (func_00314660, tables
   D_0038E740 / D_0038E730), the eight values b[2..9] (func_00314810, D_0038E750), and when the
   first word changed the eight differences b - a (func_002C2E40, D_0038E790). In the second
   loop the flag is not set for a mode other than 0 / 1 (the original reuses the stale s4).
   What decided the shape: the template as a union of a struct of ten floats (the element copy
   lwc1 / swc1) and an int array read as t.v[i], copied as `t.s = D.s` (the whole union copied:
   74.3%; a cast `((int *)&t)[i]` keeps &t in its own register and spills i: 62.4%); the flag
   as an if/else (a ternary or an inline helper becomes sltu: 184 insns, 76.7%).
   Residual: (1) the original's two if/else joins per loop are NOT padded (the join label right
   after `daddu s4, zero, zero` at an address ending in 4) - the sign of a rebuilt select
   (docs/notes/select_study.md) - ours pads them with a nop and its `b` skips one more; the
   case labels and the loop's continue label are padded in both; (2) the template copy loads
   words 0, 1, 2 and stores in pairs, ours loads 0, 2 first.
   Tried (6 runs + the pragma sweep): cast vs union views, `T t = D;` / `t = D;`, the flag as
   ternary, `!= 0 ? 1 : 0`, `f = 0; if (x) f = 1;`, `if (x == 0) f = 0; else f = 1;`, inline
   helpers with if / return and ?:, the flag as u8 / s8 / s16 / u32, `b[0] != a[0]` (worse), the
   57 settings of tools/pragma_variants.py (none better).
   Next: the flag through an enum-typed local (select_study's recipe works the other way round:
   it stops the rebuild; here the rebuild is wanted, so look for what blocks it in ours - the
   stale use of f in the second loop's default path is a candidate: give f an initial value or
   a default case), and the 44C0 twins' template spelling once that is found. */
//@ func_002C4DA0 0x2c4da0
typedef struct { f32 a, b, c, d, e, f, g, h, k, l; } T2C2T10;
typedef struct { int x, y; } T2C2XY;
typedef union { T2C2T10 s; int v[10]; } T2C2U10;
extern T2C2U10 D_0036D0D0;
extern T2C2XY D_0038E730[2];
extern T2C2XY D_0038E740[2];
extern T2C2XY D_0038E750[8];
extern T2C2XY D_0038E790[8];
void func_00314810(int v, int a, int x, int y, int z, int w, int h, int c, int b);
//== best
void func_002C4DA0(u32 *a, u32 *b, int mode, u8 c)
{
    T2C2U10 t;
    int i;
    int f;
    t.s = D_0036D0D0.s;
    for (i = 0; i < 2; i++) {
        switch (mode) {
        case 0:
            if (func_002C4CB0(c, t.v[i], b[i])) {
                f = 1;
            } else {
                f = 0;
            }
            func_00314660(b[i], f, D_0038E740[i].x, D_0038E740[i].y, 0, 0xE, 0xE, 0x80, 0);
            break;
        case 1:
            if (func_002C4BC0(c, t.v[i], b[i])) {
                f = 1;
            } else {
                f = 0;
            }
            func_00314660(b[i], f, D_0038E730[i].x, D_0038E730[i].y, 0, 0xE, 0xE, 0x80, 0);
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        switch (mode) {
        case 0:
            if (func_002C4CB0(c, t.v[i + 2], b[i + 2])) {
                f = 1;
            } else {
                f = 0;
            }
            break;
        case 1:
            if (func_002C4BC0(c, t.v[i + 2], b[i + 2])) {
                f = 1;
            } else {
                f = 0;
            }
            break;
        }
        func_00314810(b[i + 2], f, D_0038E750[i].x, D_0038E750[i].y, 0, 0xE, 0xE, 0x80, 0);
    }
    if (b[0] - a[0] != 0) {
        for (i = 0; i < 8; i++) {
            func_002C2E40(b[i + 2] - a[i + 2], 0, D_0038E790[i].x, D_0038E790[i].y, 0, 0xE, 0xE, 0x80, 0);
        }
    }
}
