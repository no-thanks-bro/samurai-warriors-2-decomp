/* func_001A2C50 (0x1A2C50, 0x670, tu_001A1EB0) - PARKED, batch 153 (template, ~16 runs). 92.2%
 * (36 bad, 411 / 411).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A2C50.c
 * A random item for player p into the first free drop slot (owner 2): the GcItem's id (chara * 4
 * + a grade drawn from the row D_00363600[GS->f44E4], plus one by luck), f1, n (+ one by luck),
 * then n' = min(n, a draw) kinds (0..9; from the fourth on, a run of equal kinds is broken) with
 * values (rand % (D_004E2F98 + 18) + D_004E2F98 + 4) / 2 capped at 20, sorted by func_001A2830.
 * Exact:
 *  - the four tables are initialised locals copied from extern templates (`T t = *(T *)D_x;`,
 *    16 bytes .data, 5 / 8 / 4 bytes .sdata), in this declaration order;
 *  - the LCG as an expression MACRO (`(SPR = SPR * K + 0x3039, (SPR >> 16) & 0xFFFF)`), with
 *    `n ? rand % n : 0` for the modulo (the explicit zero test of the D_004E2F98 draw);
 *  - the luck term as an INLINE function `t1a_luck(be, chara)` (f68->f1A / 10 + the count of
 *    bonus 0x24 * TBL->kind[0x24][7]): its loads go before the seed update, as the original
 *    (34% -> 76%; the same expression as a macro or written out computes the seed first);
 *  - D_004E2F94 is the byte GS->f44E4 (lbu, re-masked at each use) - added to T1AGs with f44E8;
 *  - D_004E2F98 read into a block local through a SIZED view `(*(int (*)[4])D_004E2F98)[0]`
 *    (types.h's incomplete `int D_004E2F98[]` is hoisted out of the loop; GS->f44E8 keeps 0x44E8
 *    in an addiu base; a volatile read gives the same as the sized view);
 *  - &GS->pl[p] kept as a pointer from the id store on (`pl`); the first luck test reads
 *    GS->pl[p].chara itself; loop 2 counts with j, loop 3 with m (76% -> 91%);
 *  - `v[i - 1 < 0 ? 0 : i - 1]` (MAX() gives blez + b).
 * Left: (1) the side select `switch (p) { case 0: k = 0; default: k = 1; }` is laid out with the
 * default first (beqz; the original bnez with k = 0 falling through); if / else, ?:, an inline,
 * u8 / u32 locals, switch on !p / p == 0 / case 1 all become sltu or worse. (2) The registers of
 * the last two loops: the r6C search swaps counter / pointer (a2 / a3), the fill loop has
 * counter a2 / pointer a3 / flag t0 where the original has t0 / a2 / a3; the loop variable names
 * and five declaration orders change nothing. (3) `addu t3, t3, t6` (draw + v) comes out as
 * `addu t3, t6, t3`. */
//@ func_001A2C50 0x1A2C50
typedef struct { u8 v[8][2]; } T1AR16;
typedef struct { u8 v[5]; } T1AR5;
typedef struct { u8 v[8]; } T1AR8;
typedef struct { u8 v[4]; } T1AR4;
typedef struct { u8 pad[0x1A]; s16 f1A; } T1AEx;
typedef struct { u8 pad[0x68]; T1AEx *f68; } T1ABe2;
extern u8 D_00363600[];
extern u8 D_0039BFE8[5];
extern u8 D_0039BFF0[8];
extern u8 D_0039BFF8[4];
#define T1A_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
#define t1a_rnd(n) ((n) != 0 ? T1A_RAND() % (n) : 0)
static inline int t1a_luck(T1ABe2 *be, int c) {
    return be->f68->f1A / 10 + (u8)(GS->chr[c].bon[0x24] & ~0x80) * TBL->kind[0x24][7];
}
//== best
void func_001A2C50(int p) {
    T1AR16 r40 = *(T1AR16 *)D_00363600;
    T1AR5 r60 = *(T1AR5 *)D_0039BFE8;
    T1AR8 r58 = *(T1AR8 *)D_0039BFF0;
    T1AR4 r6C = *(T1AR4 *)D_0039BFF8;
    u8 lv = GS->f44E4;
    T1ABe2 *be;
    T1APl *pl;
    T1ADrop d;
    int k;
    int i;
    int m;
    int j;
    int fl;
    u32 r;
    int x;
    switch (p) {
    case 0:
        k = 0;
        break;
    default:
        k = 1;
        break;
    }
    be = (T1ABe2 *)&D_004E5BE0.e[k];
    for (k = 0; k < 8; k++) {
        if (GS->drop[k].owner == 2) {
            break;
        }
    }
    if (k < 8) {
        d.owner = p;
        r = t1a_rnd(100);
        for (i = 0; i < 2; i++) {
            if (r < r40.v[lv][i]) {
                break;
            }
        }
        if ((i < 2 && lv >= 2) || (i <= 0 && lv < 2)) {
            if (t1a_rnd(100) < t1a_luck(be, GS->pl[p].chara)) {
                i++;
            }
        }
        pl = &GS->pl[p];
        d.it.id = i + pl->chara * 4;
        r = t1a_rnd(100);
        for (j = 0; j < 5; j++) {
            if (r < r60.v[j]) {
                break;
            }
        }
        d.it.f1 = j;
        r = t1a_rnd(100);
        for (m = 0; m < 8; m++) {
            if (r < r58.v[m]) {
                break;
            }
        }
        d.it.n = m;
        if (d.it.n < 8) {
            if (t1a_rnd(100) < t1a_luck(be, pl->chara)) {
                d.it.n++;
            }
        }
        r = t1a_rnd(100);
        for (i = 0; i < 4; i++) {
            if (r < r6C.v[i]) {
                break;
            }
        }
        m = MIN(d.it.n, i);
        fl = 1;
        for (i = 0; i < 8; i++) {
            if (i < m) {
                d.it.v[i] = t1a_rnd(10);
                if (d.it.v[i] != d.it.v[i - 1 < 0 ? 0 : i - 1]) {
                    fl = 0;
                }
                if (i >= 3 && fl) {
                    d.it.v[i] += (u8)(t1a_rnd(9) + 1);
                    d.it.v[i] %= 10;
                }
                {
                    int v = (*(int (*)[4])D_004E2F98)[0];
                    x = (t1a_rnd(v + 0x12) + v + 4) / 2;
                }
                d.it.v[8 + i] = MIN(x, 20);
            } else {
                d.it.v[i] = 10;
                d.it.v[8 + i] = 0;
            }
        }
        func_001A2830(&d.it);
        GS->drop[k] = d;
    }
}
