/* What it is: draws the item page: the item the player got, four rows of the record list, the list buttons and the scroll bar.
 *
 * func_002C7B50 (0x2C7B50, 0x370, tu_002C2160) - MATCH (218/218), study 330 Part G. Was 97.3%.
 *  - `sel = i == row && g == 3` with sel of an enum type: the compiler keeps the test as a value (`xor; sltiu; beqz`)
 *    without the padded join; with an int it is a branch with 1 / 0 arms.
 * No edit outside the function (its enum goes in with it), no data range, stays global.
 */
//@ func_002C7B50 0x2C7B50
typedef enum { T2C2_OFF, T2C2_ON } T2C2Sw;
//== fix
void func_002C7B50(void *a, CpBuf *b, CpBuf *c, u8 row, u8 pos, u8 f, int g, T2C2A *h, T2C2List *l,
                   u8 j)
{
    s16 r[4];
    u8 fl;
    u8 buf[0x80];
    int done;
    int hide;
    int top;
    int i;
    T2C2Sw sel;
    int idx;
    int y;
    done = func_001B4EF0(&W.lerp[30], r, &fl, 0, 1.0f) ? 0 : 1;
    W.f38C = done;
    if ((done || g != 4) && (done || r[2] >= W.lerp[30].cur[2]) && (!W.f390 || W.lerp[30].tgt[2] < r[2])) {
        hide = (r[2] < W.lerp[30].cur[2] || r[2] == 0) ? 1 : 0;
        func_00316E10(a, b, r[0], r[1], r[2], r[3], 0, &h->e[j], 0, hide);
        if (!hide) {
            func_00120820(buf, D_00388EC0[0x20E], j + 1, h->n);
            func_0030B610(buf, r[0] + 0xD8, r[1] + 6, 0, 0, 6, 16.0f);
        }
    }
    top = pos - row;
    for (i = 0, idx = top, y = 0x4E; i < 4; i++, idx++, y += 0x42) {
        sel = i == row && g == 3;
        if (i == row) {
            done = (func_001B4EF0(&W.lerp[29], r, &fl, 0, 1.0f) ? 0 : 1);
            W.f38C = done || W.f38C;
            func_002C3610(a, b, c, r[0], y, 0, &l->it[(u32)idx], sel);
        } else {
            func_002C3610(a, b, c, 0xF6, y, 0, &l->it[(u32)idx], sel);
        }
    }
    if (g == 2 || g == 3) {
        func_002C2AA0(c, D_0036D010, 2, f, 0, 1);
    } else if (g == 4) {
        func_002C2AA0(c, D_0036D010, 2, f, 0, 0);
    }
    func_001A8860(0x1E0, 0x4E, 0, 0x10, 0x106, 0x80, 8, 4, top, 0);
}
