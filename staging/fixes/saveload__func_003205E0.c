/* What it is: the save / load window with its five slots - the message line in a
 * frame sized to its text, then per slot the number, the play time or a message, and the cursor bar (func_003205E0, 0x540).
 * MATCH (study 328 Part H; was 84.7%). What closed it:
 *  - the play time clamped with a ternary, `t = t > MAX ? MAX : t;`, and divided in place
 *    (hh = t / 216000; t %= 216000; mm = t / 3600; t %= 3600;), not `t % 216000 / 3600` in the call;
 *  - the text's x in a variable of its own, set before the colour stores and set again after the
 *    draw (tx = x + 0x20; colours; draw; tx = x + 0x2A;);
 *  - the declaration order ww, y, x, i, tx.
 * Outside the function: needs font.h (the include below), the externs of its two strings and the
 * prototype of func_001A9920. */
#include "font.h"
void func_001A9920(int x, int y, int a2, int w, int h, int a5, int a6);   /* tu_001A9210.c */
extern char D_00398C30[];   /* "%2d:%02d:%02d" */
extern char D_00398C40[];   /* "%d:" */

/* the four text colour words of font.c */
#define SL_COL(c)                                                                       \
    D_0047C0A4[0] = c;                                                                  \
    D_0047C0A8[0] = c;                                                                  \
    D_0047C0AC[0] = c;                                                                  \
    D_0047C0B0[0] = c;

#define SL_TIME_MAX 0xCDFE5C4   /* 999:59:59 in 1/60 s */

//@ func_003205E0 0x3205e0
//== fix
void func_003205E0(SaveLoad *s, int a)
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
