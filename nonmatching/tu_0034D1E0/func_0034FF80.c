/* func_0034FF80 (0x34FF80, 0x7B0) -- PARKED, batch 223: best 98.0% (17 bad, comp 490 vs orig 490).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0034D1E0.c --variants nonmatching/tu_0034D1E0/func_0034FF80.c --short
   The card strip of treasure row n (its count cnt = D_0039A000[n][0], 1 .. 7, laid out by
   D_0039A140[cnt - 2]): cnt - 1 separators (image 0x2F), the cards of the entries but the cursor
   one (func_001B18F0, 0x40 x 0x30; the entry's image func_0034F7B0 when reached / seen, else
   0x6D; rows 0 .. 0x17 ask func_0034FA70, the others the seen bit of the id), then for a cur
   inside the row the cursor frame (image 0x1A by func_0034E670, again with the blink alpha and
   additive blending - the same pattern as func_00351E80) and the cursor card (func_001B1890).
   Decided in 12 runs (62.0% -> 98.0%): the row index as a local `r = cnt - 2` set at once (the
   original's early spill; 67.8%), the table **const** (its loads leave the loops: 77.3%), the
   separator's x as `x + sx + i * step` with no counter of our own (the compiler's own strength
   reduction: 84.3%), the cursor x written back into x with `px2 = x - 0x12` as a local (the
   original's s4 / s1 and the blink value spilled: 96.5%), the tail's two image choices as
   ternaries in an if / else (97.6%), the blink value a u8 local (98.0%, 490 instructions).
   Residual (17 bad, all in the tail's first func_0034E670 call): the original loads alpha
   (lbu 0x1A3) and moves it to s6 before it computes the cursor x from the spilled r; ours
   computes x first. Not moved by: x += / ROW.x first / step * cur / the assignment inside
   px2's (all 97.3-98.0%), a separate u64 for the second texture (83.9% before the tail fix). */
//@ func_0034FF80 0x34FF80
/* a row layout of the card strip (.rodata D_0039A140, 0x10 per row, indexed by count - 2) */
typedef struct {
    int x;      /* 0x0 the first card's x */
    int f4;
    int sx;     /* 0x8 the first separator's x */
    int step;   /* 0xC card to card */
} T34DRow;
extern const T34DRow D_0039A140[];
/* the game state's "seen" bits D_004E187F as a member (lbu 0x2DCF(base + id / 8)) */
typedef struct {
    u8 pad0[0x2DCF];
    u8 seen[0x10];          /* 0x2DCF (= D_004E187F) */
} T34DGs0;
#define T34D_GS0 ((T34DGs0 *)&D_004DEAB0)
//== best
void func_0034FF80(CpBuf *pa, void *pc, u8 n, int x, int y, int z, int f, u8 alpha, u8 cur) {
    int cnt;
    int r;
    void *img;
    TexInfo *ti;
    u64 tex;
    int i;
    u64 *p;
    int k;
    int id;
    int px2;
    u8 bk;
    cnt = D_0039A000[n][0];
    r = cnt - 2;
    img = CP_IMG(pa, 0x2F);
    ti = func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
    for (i = 0; i < cnt - 1; i++) {
        p = func_00105980(tex, 0);
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        p[5] = SCE_GS_SET_UV(8, 8);
        p[7] = SCE_GS_SET_UV((ti->w - 1) * 16 | 8, (ti->h - 1) * 16 | 8);
        p[6] = SCE_GS_SET_XYZ(T34D_X(x + D_0039A140[r].sx + i * D_0039A140[r].step), T34D_Y(y + 0xE5),
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(T34D_X(x + ti->w + D_0039A140[r].sx + i * D_0039A140[r].step),
                              T34D_Y(y + ti->h + 0xE5), 0xFFFE - z);
        func_00105A20(p, 0);
    }
    if (n < 0x18) {
        for (i = 0; i < cnt; i++) {
            if (func_0034FA70(n, i)) {
                k = func_0034F7B0(n, i);
            } else {
                k = 0x6D;
            }
            if (i != cur) {
                func_001B18F0(pc, k, x + D_0039A140[r].x + i * D_0039A140[r].step, y + 0xD6, z, 0x40,
                              0x30, 0, 0, 0x60, 0x48, alpha, 0, 0);
            }
        }
    } else {
        for (i = 0; i < cnt; i++) {
            id = D_0039A000[n][(u8)i + 1];
            if (T34D_GS0->seen[id >> 3] & (u8)(1 << (id % 8))) {
                k = func_0034F7B0(n, i);
            } else {
                k = 0x6D;
            }
            if (i != cur) {
                func_001B18F0(pc, k, x + D_0039A140[r].x + i * D_0039A140[r].step, y + 0xD6, z, 0x40,
                              0x30, 0, 0, 0x60, 0x48, alpha, 0, 0);
            }
        }
    }
    if (cur < cnt) {
        img = CP_IMG(pa, 0x1A);
        func_001072C0(img);
        tex = func_00107000(func_00104B00(img, 0x1D00, f), func_00104E20(img, 0x3FFC, f));
        x = x + D_0039A140[r].x + cur * D_0039A140[r].step;
        px2 = x - 0x12;
        func_0034E670(tex, px2, y + 0xC8, z, 0x64, 0x4C, alpha, f, 0);
        bk = func_0030C1B0(W.blink);
        p = func_001051D0();
        p[2] = 0x48;                        /* ALPHA (0, 2, 0, 1): additive */
        p[3] = 0x43;
        func_00105310(p, f);
        func_0034E670(tex, px2, y + 0xC8, z, 0x64, 0x4C, bk, f, 0);
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
        p[3] = 0x43;
        func_00105310(p, f);
        if (n < 0x18) {
            k = func_0034FA70(n, cur) ? func_0034F7B0(n, cur) : 0x6D;
        } else {
            id = D_0039A000[n][cur + 1];
            k = D_004E187F[id >> 3] & (u8)(1 << (id % 8)) ? func_0034F7B0(n, cur) : 0x6D;
        }
        func_001B1890(pc, k, x - 0x10, y + 0xCA, z, -1, -1, alpha, f, 0);
    }
}
