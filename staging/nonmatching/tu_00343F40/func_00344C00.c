/* func_00344C00 (0x344C00, 0x550, tu_00343F40) - PARKED, batch 174. 85.0% (66 bad, 340 / 338).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00343F40.c --variants staging/nonmatching/tu_00343F40/func_00344C00.c
 * Mode 3 / 4's timer rule (t = the battle timer, two = both players): at t == 0 the message
 * 0x28 / 0x29 and two map markers per player (t343_mark: the oldest of 12 0x1C-byte marker
 * records of the mini-map block D_0058DBA0 + k * 0x290, MiniMap.c's map objects), then each
 * player's kill count is raised to a share of 100 by the height of its unit (51000..63000).
 * Diff class: registers. The structure is right (the four inlined marker searches, the
 * f283 flag read through the global and the records through their own address keep the
 * original's separate lui's; the stores in the original's order f0 / f10 / f14 / f4..fC;
 * `k = k < v ? v : k` gives the original's count of 340 words). Left: the parameters go to
 * s3 / s2 (original s4 / s3, the counter i sharing s3 with t), the player record
 * D_004DEAB0.pl[i] becomes a second induction variable (the original recomputes i * 0x48
 * each pass), one delay slot. Tried: t as the loop counter (79.6%), six declaration orders,
 * the if form of the max (83.7%). The pragma sweep: strength_reduction off gives 86.7% but
 * 346 words and another relocation form - not the original's. */
//@ func_00344C00 0x344C00
//== best
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    f32 f10;
    f32 f14;
    int f18;
} T343MRec;
typedef struct {
    u8 pad0[0x10];
    T343MRec r[12];
    u8 pad160[0x280 - 0x160];
    u8 f280;
    u8 pad281[2];
    u8 f283;
    u8 pad284[0x290 - 0x284];
} T343Map;
void func_00219AA0(int k, int on);
static inline void t343_mark(int k, f32 x) {
        T343Map *b = &((T343Map *)D_0058DBA0)[k];
        T343MRec *r = ((T343Map *)D_0058DBA0)[k].r;
        T343MRec *best = NULL;
        int i;
        int min = 0xF0;
    for (i = 0; i < 12; i++, r++) {
        if (r->f0 == 0) {
            best = r;
            break;
        }
        if (r->f0 < min) {
            min = r->f0;
            best = r;
        }
    }
    if (best) {
                best->f0 = 0xF0;
                best->f10 = x;
                best->f14 = 63500.0f;
                best->f4 = 0;
                best->f8 = 0;
                best->fC = 0;
        if (((T343Map *)D_0058DBA0)[k].f283 & 1) {
            b->f280 = 0xF0;
            func_00219AA0(k, 0);
        } else if (b->f280 > 0) {
            b->f280 = 0xF0;
        }
    }
}

void func_00344C00(int two, int t, int msg) {
        u32 k;
        int id;
        u32 n;
        u32 v;
        f32 y;
        u32 i;
    if (t == 0) {
        if (two) {
            id = 0x29;
            t343_mark(0, 67500.0f);
            if (D_004E2F70[0] & 2) {
                t343_mark(1, 67500.0f);
            }
        } else {
            id = 0x28;
        }
        func_00344250(id, msg);
        t343_mark(0, 52500.0f);
        if (D_004E2F70[0] & 2) {
            t343_mark(1, 52500.0f);
        }
        D_004E5BE0.unit[0].f84 |= 1;
        if (two) {
            D_004E5BE0.unit[1].f84 |= 1;
        }
    }
    if (t < 1800) {
        n = two ? 2 : 1;
                for (i = 0; i < n; i++) {
                    y = (*(f32 **)&D_004E5BE0.e[i].data[0x14])[0x12];
                    v = *(u32 *)&D_004DEAB0.pl[i].f04;
            if (!(y < 63000.0f)) {
                k = 100;
            }
            if (51000.0f <= y && y <= 63000.0f) {
                                k = 100.0f * (y - 51000.0f) / 12000.0f;
                                k = k < v ? v : k;
            } else if (y < 51000.0f) {
                k = v;
            }
            if (k - v != 0) {
                func_00346390(i, k - v);
            }
        }
    }
}
