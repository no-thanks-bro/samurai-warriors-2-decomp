/* What it is: fills one entry of D_0039C5E4 (mode 2): the language list, the times and place, and the "[text:ruby]" groups of its string.
 *
 * func_001F1960 (0x1F1960, 0x3D0, MovieTelop) - MATCH (243/243), study 334 Part J. Was 66.7%.
 *  - the lead byte ranges of the parse loop written with inclusive ends (c <= 0x9F, c <= 0xEF, c <= 0xFC), as in the
 *    matched sibling func_001F0E30; `c < 0xA0` gives the same instructions with a register more in the loop, which
 *    moved every register of the parse part;
 *  - the rest is the parked version of batch 42: the volatile read of c, the second reads of the offsets
 *    D_00582B78 / D_00582B7C through the neighbour labels D_00582B74[1] / D_00582B78[1].
 * No edit outside the function.
 */
//@ func_001F1960 0x1F1960
//== fix
void func_001F1960(TelopLayout *L)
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
