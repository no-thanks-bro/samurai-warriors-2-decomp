/* func_00183A20 (sc_ctrl, 0x350): prepares the set-up records of a stage (two values and a byte taken from the stage's own table, clamped), then sets the three digits of the stage: fixed for five stages, else random and all different.
 *
 * MATCH, batch 334 (was 91.0%): the digit loop stores through a pointer that steps with the
 * count (w[0x450B], w++) while the search reads the digits by index, and its counter is the
 * first loop's i used again (its later web is numbered last: the digit registers).
 * Static (only func_00185AC0 calls it): the unit's prototype below becomes static. */
//@ func_00183A20 0x183a20
//== fix
static void func_00183A20(int k, u8 *p) {
    u32 i;
    u32 m;
    ScRec20 *r;
    u8 *b;
    ScRec20 *s;
    u32 n;
    int c;
    c = D_004E2DDC[k];
    n = *(u32 *)p;
    r = (ScRec20 *)(p + 0x10);
    if (c < 0x66) {
        b = NULL;
        s = NULL;
        m = 0;
    } else {
        b = func_001026A0(1, c + 0x7EA, 0, 1, 0, 0, D_00377220, 0x3D8);
        m = *(int *)b;
        s = (ScRec20 *)(b + 0x10);
    }
    for (i = 0; i < n; i++, r++) {
        r->f0 = func_0019BD90(r);
        if (m) {
            ScRec20 *q;
            if (i < n - 4) {
                if (i < m - 4) {
                    q = &s[i];
                } else {
                    r->f18 = 1;
                    continue;
                }
            } else {
                q = &s[m - (n - i)];
            }
            r->f2 = MAX(SC_LIM63F(q->f2), 0);
            r->f4 = MAX(SC_LIM63F(q->f4), 0);
            r->fE = q->fE;
        }
    }
    if (b) {
        func_00102E90(b);
    }
    if (D_004E2FC4[0] == 0x13) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 2;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x1D) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 1;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x20) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 6;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x21) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x22) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 1;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 9;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else {
        u8 v;
        u32 x;
        u8 *w;
        w = (u8 *)&D_004DEAB0;
        for (i = 0; i < 3;) {
            v = sc_rand() % 10;
            for (x = 0; x < i; x++) {
                if (v == ((ScGsDigits *)&D_004DEAB0)->f450B[x]) {
                    break;
                }
            }
            if (x >= i) {
                w[0x450B] = v;
                i++;
                w++;
            }
        }
    }
}
