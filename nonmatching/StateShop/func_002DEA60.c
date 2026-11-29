/* func_002DEA60 (0x2DEA60, 0x920) -- PARKED, batch 79 (first attempt): best 60.3% (279 bad, comp 583
   vs orig 584) with `#pragma opt_strength_reduction off` (version "best"), 55.8% (336 bad, comp
   564) without it (version "nopragma") - both with func_002DEA30 made `static` (the original keeps
   a2 / a3 / t0 .. t6 across its calls); against src as it is (global): 34.7% / 28.2%.
   Re-run (static): copy src/StateShop.c to a scratch dir, make func_002DEA30 `static`, then
     tools/dk.sh python3 tools/mwcc_try.py scratch_x/StateShop.c --variants nonmatching/StateShop/func_002DEA60.c
   What it does: builds player p's buy grid D.item[p][4][5] (all 0x28, then the three special
   items 9 / 0x13 / 0x25 when their flag bit (D_004E18C8 b7, D_004E18C9 b0 / b1) is set and the
   character's count byte fC5[id] is 3), then for each of the 0x28 item ids whose row
   T8->r[i].f0 < 4 (table D_00378680 + 0x1B9C, 8-byte records; f1 a kind, 3 = none), count < 3:
   a 25% roll for the kinds that do not fit the character (T32 = D_00378680 + 0x1550 per chara),
   a random slot dropped when the row is full, then an insertion by (count + 1, id); the rows'
   counts into D.f7A0[p][], the "new" marks fC (all, if D_004E18C6 == 3, else one random entry
   with a 50% roll: shop_roll of the sum), f7C4 / f7C8 flags.
   Right in both versions: the init loop, the three flag blocks (direct `D.item[p][r][0]` stores:
   the f8 store's 8 folds into %lo like the original), the count byte through the cast view
   `(u8)(GS->chara[GS->pl[p].chara].fC5[k] & ~0x80)` (types.h GameChara.fC5, batch 79), the two
   rand blocks (shop_rand / shop_roll inlines; shop_roll moved above this function in batch 79).
   Left: (1) the main i loop and the D.f7A0 count loop are the only loops of the original with an
   unfolded guard (`daddu t6, zero, zero; slti at, t6, 0x28; beqz`) AND without strength
   reduction (T8->r[i], &GS + i and the rows recomputed from i / j each iteration); the other
   loops are strength-reduced as usual. The pragma reproduces the main loop exactly (p in t7, i in
   t6, every register) but strength-reduces nothing else, so the init loop / later loops then
   need hand-written pointer IVs - and it cannot be the original's setting (its later loops ARE
   strength-reduced). Minimal tests (od.sh) found no plain C form that keeps a constant-init
   guard: for / while / comma init / chained zero init / u8 / s16 counters all fold it. Next
   idea: what the two loops share (an inner loop ending in `break`, ...), or the pragma with
   pointer IVs written out everywhere else (guide §6 ObjAction batch 39 is the same recipe);
   (2) the k loops' compares materialise `slt a1` / `slt v1` where the original has `slt at`
   (the second insertion loop); (3) the f7A0 count loop's pointers. 3 runs (40 versions). */
//@ func_002DEA60 0x2DEA60
//== best
extern u8 D_004E18C6[];
typedef struct { u8 f0; u8 f1; u8 pad2[6]; } ShopDef8;
typedef struct { u8 pad[0x1B9C]; ShopDef8 r[1]; } ShopTbl8;
#define T8 ((ShopTbl8 *)D_00378680)
typedef struct { u8 f0; u8 pad1[0x1F]; } ShopDef32;
typedef struct { u8 pad[0x1550]; ShopDef32 r[1]; } ShopTbl32;
#define T32 ((ShopTbl32 *)D_00378680)
#define SHOP_CNT(k) (u8)(GS->chara[GS->pl[p].chara].fC5[k] & ~0x80)

#pragma push
#pragma opt_strength_reduction off
void func_002DEA60(int p)
{
    int cnt[4];
    int i;
    int j;
    int k;
    int t;
    int row;

    for (j = 0; j < 4; j++) {
        cnt[j] = 0;
        for (k = 0; k < 5; k++) {
            D.item[p][j][k].id = 0x28;
            D.item[p][j][k].f8 = 0;
        }
    }
    if (D_004E18C8[0].b7 && SHOP_CNT(9) == 3) {
        D.item[p][0][0].id = 9;
        D.item[p][0][0].f8 = 4;
        cnt[0]++;
    }
    if (D_004E18C9[0].b0 && SHOP_CNT(0x13) == 3) {
        D.item[p][1][0].id = 0x13;
        D.item[p][1][0].f8 = 4;
        cnt[1]++;
    }
    if (D_004E18C9[0].b1 && SHOP_CNT(0x25) == 3) {
        D.item[p][3][0].id = 0x25;
        D.item[p][3][0].f8 = 4;
        cnt[3]++;
    }
    t = T32->r[GS->pl[p].chara].f0;
    for (i = 0; i < 0x28; i++) {
        row = T8->r[i].f0;
        if (row < 4 && SHOP_CNT(i) < 3 && T8->r[i].f1 != 3) {
            if ((t == 1 && T8->r[i].f1 == 2) || (t == 2 && T8->r[i].f1 == 1)) {
                if (shop_rand() % 100 >= 25) {
                    continue;
                }
            }
            k = cnt[row];
            if (k >= 5) {
                k = shop_rand() % 6;
                if (k >= 5) {
                    continue;
                }
                if (D.item[p][row][k].id == 9 || D.item[p][row][k].id == 0x13 || D.item[p][row][k].id == 0x25) {
                    continue;
                }
                for (; k < 4; k++) {
                    func_002DEA30(&D.item[p][row][k], &D.item[p][row][k + 1]);
                }
                D.item[p][row][k].id = 0x28;
                k = 4;
            }
            for (; k > 0; k--) {
                if (D.item[p][row][k - 1].f8 < SHOP_CNT(i) + 1) {
                    break;
                }
                if (D.item[p][row][k - 1].f8 == SHOP_CNT(i) + 1 && D.item[p][row][k - 1].id < i) {
                    break;
                }
                func_002DEA30(&D.item[p][row][k], &D.item[p][row][k - 1]);
            }
            cnt[row]++;
            D.item[p][row][k].id = i;
            D.item[p][row][k].f8 = SHOP_CNT(i) + 1;
        }
    }
    D.f7A0[p][0] = 0;
    D.f7A0[p][1] = 0;
    D.f7A0[p][2] = 0;
    D.f7A0[p][3] = 0;
    for (j = 0; j < 4; j++) {
        for (k = 0; k < 5; k++) {
            if (D.item[p][j][k].id >= 0x28) {
                break;
            }
            D.f7A0[p][j]++;
        }
    }
    if (D_004E18C6[0] == 3) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < D.f7A0[p][j]; k++) {
                ShopItem *it = &D.item[p][j][k];

                if ((it->id == 9 && it->f8 == 4) || (it->id == 0x13 && it->f8 == 4) || (it->id == 0x25 && it->f8 == 4)) {
                    it->fC = 0;
                } else {
                    it->fC = 1;
                    D.f7C4 = 1;
                }
            }
        }
        D_004E18C6[0] = 0;
    } else {
        u8 sum = 0;
        u8 sel;
        u8 n;

        for (j = 0; j < 4; j++) {
            sum += D.f7A0[p][j];
        }
        if (shop_rand() % 100 < 50) {
            sel = shop_roll(sum);
        } else {
            sel = 0xFF;
        }
        n = 0;
        for (j = 0; j < 4; j++) {
            for (k = 0; k < D.f7A0[p][j]; k++, n++) {
                ShopItem *it = &D.item[p][j][k];

                if ((it->id == 9 && it->f8 == 4) || (it->id == 0x13 && it->f8 == 4) || (it->id == 0x25 && it->f8 == 4)) {
                    it->fC = 0;
                } else if (n == sel) {
                    it->fC = 1;
                    D.f7C4 = 1;
                } else {
                    it->fC = 0;
                }
            }
        }
    }
    for (j = 0; j < 4; j++) {
        for (k = 0; k < D.f7A0[p][j]; k++) {
            if (T8->r[D.item[p][j][k].id].f1 == 3) {
                D.f7C8 = 1;
                break;
            }
        }
    }
}
#pragma pop
//== nopragma
extern u8 D_004E18C6[];
typedef struct { u8 f0; u8 f1; u8 pad2[6]; } ShopDef8;
typedef struct { u8 pad[0x1B9C]; ShopDef8 r[1]; } ShopTbl8;
#define T8 ((ShopTbl8 *)D_00378680)
typedef struct { u8 f0; u8 pad1[0x1F]; } ShopDef32;
typedef struct { u8 pad[0x1550]; ShopDef32 r[1]; } ShopTbl32;
#define T32 ((ShopTbl32 *)D_00378680)
#define SHOP_CNT(k) (u8)(GS->chara[GS->pl[p].chara].fC5[k] & ~0x80)


void func_002DEA60(int p)
{
    int cnt[4];
    int i;
    int j;
    int k;
    int t;
    int row;

    for (j = 0; j < 4; j++) {
        cnt[j] = 0;
        for (k = 0; k < 5; k++) {
            D.item[p][j][k].id = 0x28;
            D.item[p][j][k].f8 = 0;
        }
    }
    if (D_004E18C8[0].b7 && SHOP_CNT(9) == 3) {
        D.item[p][0][0].id = 9;
        D.item[p][0][0].f8 = 4;
        cnt[0]++;
    }
    if (D_004E18C9[0].b0 && SHOP_CNT(0x13) == 3) {
        D.item[p][1][0].id = 0x13;
        D.item[p][1][0].f8 = 4;
        cnt[1]++;
    }
    if (D_004E18C9[0].b1 && SHOP_CNT(0x25) == 3) {
        D.item[p][3][0].id = 0x25;
        D.item[p][3][0].f8 = 4;
        cnt[3]++;
    }
    t = T32->r[GS->pl[p].chara].f0;
    for (i = 0; i < 0x28; i++) {
        row = T8->r[i].f0;
        if (row < 4 && SHOP_CNT(i) < 3 && T8->r[i].f1 != 3) {
            if ((t == 1 && T8->r[i].f1 == 2) || (t == 2 && T8->r[i].f1 == 1)) {
                if (shop_rand() % 100 >= 25) {
                    continue;
                }
            }
            k = cnt[row];
            if (k >= 5) {
                k = shop_rand() % 6;
                if (k >= 5) {
                    continue;
                }
                if (D.item[p][row][k].id == 9 || D.item[p][row][k].id == 0x13 || D.item[p][row][k].id == 0x25) {
                    continue;
                }
                for (; k < 4; k++) {
                    func_002DEA30(&D.item[p][row][k], &D.item[p][row][k + 1]);
                }
                D.item[p][row][k].id = 0x28;
                k = 4;
            }
            for (; k > 0; k--) {
                if (D.item[p][row][k - 1].f8 < SHOP_CNT(i) + 1) {
                    break;
                }
                if (D.item[p][row][k - 1].f8 == SHOP_CNT(i) + 1 && D.item[p][row][k - 1].id < i) {
                    break;
                }
                func_002DEA30(&D.item[p][row][k], &D.item[p][row][k - 1]);
            }
            cnt[row]++;
            D.item[p][row][k].id = i;
            D.item[p][row][k].f8 = SHOP_CNT(i) + 1;
        }
    }
    D.f7A0[p][0] = 0;
    D.f7A0[p][1] = 0;
    D.f7A0[p][2] = 0;
    D.f7A0[p][3] = 0;
    for (j = 0; j < 4; j++) {
        for (k = 0; k < 5; k++) {
            if (D.item[p][j][k].id >= 0x28) {
                break;
            }
            D.f7A0[p][j]++;
        }
    }
    if (D_004E18C6[0] == 3) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < D.f7A0[p][j]; k++) {
                ShopItem *it = &D.item[p][j][k];

                if ((it->id == 9 && it->f8 == 4) || (it->id == 0x13 && it->f8 == 4) || (it->id == 0x25 && it->f8 == 4)) {
                    it->fC = 0;
                } else {
                    it->fC = 1;
                    D.f7C4 = 1;
                }
            }
        }
        D_004E18C6[0] = 0;
    } else {
        u8 sum = 0;
        u8 sel;
        u8 n;

        for (j = 0; j < 4; j++) {
            sum += D.f7A0[p][j];
        }
        if (shop_rand() % 100 < 50) {
            sel = shop_roll(sum);
        } else {
            sel = 0xFF;
        }
        n = 0;
        for (j = 0; j < 4; j++) {
            for (k = 0; k < D.f7A0[p][j]; k++, n++) {
                ShopItem *it = &D.item[p][j][k];

                if ((it->id == 9 && it->f8 == 4) || (it->id == 0x13 && it->f8 == 4) || (it->id == 0x25 && it->f8 == 4)) {
                    it->fC = 0;
                } else if (n == sel) {
                    it->fC = 1;
                    D.f7C4 = 1;
                } else {
                    it->fC = 0;
                }
            }
        }
    }
    for (j = 0; j < 4; j++) {
        for (k = 0; k < D.f7A0[p][j]; k++) {
            if (T8->r[D.item[p][j][k].id].f1 == 3) {
                D.f7C8 = 1;
                break;
            }
        }
    }
}

