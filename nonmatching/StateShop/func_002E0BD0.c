/* func_002E0BD0 (0x2E0BD0, 0xC60) -- PARKED, batch 91: best 97.2% (23 bad, comp 789 vs orig
   789), no pragma, leaf (shop_rand / shop_roll are the unit's inlines).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants nonmatching/StateShop/func_002E0BD0.c
   (a fragment: compiled as one version against the unit; tools/check_parked.sh does it)
   What it does: builds the shop's sale list D.e280[] / D.n7AA: the 12 two-byte records
   T2->r[i] (D_00378680 + 0x1D06: f0 = row < 3, f1 = level) whose level fits the sum of the 26
   characters' f28 + 1 ((f1 + 1) * 24 <= sum) and that are not in D.a62C[0..2] go into
   list[row][0..1] sorted by level (a random slot replaced when the row is full); then the rows
   in order, the specials 12 (levels of the three D_004DEAB0.l2E12 entries sum to >= 6), 13
   (D_004E18C8[0].b1) and 15 (D_004E18C8[0].b2; a random pair dropped when 8 are listed), the
   "new" marks e[k].f8 (all when D_004E18C6[0] == 2, else one random entry at 50%) and
   D.f7C4 / D.f7C8.
   What made it this close (runs 1-12, guide §6 "StateShop (batch 91)"): ShopSp i (enum
   counter: the main loop keeps its constant-init guard, rule (A) of batch 90); the shift loops
   with an init statement (unrolled 8x as in the original); the list init as a 6 x 2 loop over
   int list[3][2] (the original writes past it into cnt, then clears cnt); the 26-chara sum
   through GS->; SHOP_RAND() as a macro in the drop loop's for-init (the unroller's checks
   re-read SPR 0x15C there); the row pointer `int *l = list[row];`; `for (k = 0, n = 0; ...)`
   (n's daddu before k's); a variable used only for the second sum (s2: its own early web
   gives the original's k / pointer / sum registers - a reused `sum` gave 36 bad).
   Left (23 bad): (1) i (s4 in the original) and the shift counter m (s5) swapped - 21 lines;
   a dedicated shift counter (top-declared, last-declared or block-local) made it worse
   (64-117 bad); next idea: i reused by a second loop (its web then a later node) or m
   declared / reused differently; (2) the daddu of s2 = 0 one slot early. */
typedef struct { u8 f0; u8 f1; } ShopDef2;
typedef struct { u8 pad[0x1D06]; ShopDef2 r[1]; } ShopTbl2;
#define T2 ((ShopTbl2 *)D_00378680)
/* ShopSp: the unit's enum type (src/StateShop.c, batch 93) */
extern u8 D_004E18C6[];
#define SHOP_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
#define SH_FOUND(id) for (k = 0, found = 0; k < 3; k++) { if (D.a62C[k] == (id)) { found = 1; } }
void func_002E0BD0(void)
{
    int list[3][2];
    int cnt[3];
    int sum;
    ShopSp i;
    int k;
    int m;
    int n;
    int row;
    int found;
    int lv;
    int s2;
    ShopEnt *e = D.e280;
    ShopDef2 *d;
    for (k = 0; k < 6; k++) {
        for (m = 0; m < 2; m++) {
            list[k][m] = 0x10;
        }
    }
    for (k = 0; k < 3; k++) {
        cnt[k] = 0;
    }
    sum = 0;
    for (k = 0; k < 26; k++) {
        sum += GS->chara[k].f28 + 1;
    }
    D.n7AA = 0;
    for (i = 0; i <= 11; i++) {
        d = &T2->r[i];
        if (sum < (d->f1 + 1) * 24) {
            continue;
        }
        row = d->f0;
        if (row >= 3) {
            continue;
        }
        SH_FOUND(i);
        if (found == 1) {
            continue;
        }
        if (cnt[row] < 2) {
            for (k = 0; k < cnt[row]; k++) {
                if (d->f1 < T2->r[list[row][k]].f1) {
                    break;
                }
            }
            for (m = cnt[row]; m > k; m--) {
                    list[row][m] = list[row][m - 1];
                }
            list[row][k] = i;
            cnt[row]++;
        } else {
            k = (u8)(shop_rand() % 3);
            if (k < 2) {
                int *l = list[row];
                lv = d->f1;
                if (T2->r[l[k]].f1 < lv) {
                    for (; k < 1; k++) {
                        if (lv < T2->r[l[k]].f1) {
                            break;
                        }
                        l[k] = l[k + 1];
                    }
                    l[k] = i;
                } else {
                    for (; k > 0; k--) {
                        if (lv > T2->r[l[k - 1]].f1) {
                            break;
                        }
                        l[k] = l[k - 1];
                    }
                    l[k] = i;
                }
            }
        }
    }
    for (k = 0, n = 0; k < 3; k++) {
        for (m = 0; m < cnt[k]; m++) {
            e[n++].id = list[k][m];
        }
    }
    s2 = 0;
        for (k = 0; k < 3; k++) {
            u8 v = D_004DEAB0.l2E12[k] & ~0xC0;
            if (v < 0x10) {
                s2 += T2->r[v].f1;
            }
        }
        if (s2 >= 6) {
        SH_FOUND(12);
        if (!found) {
            e[n++].id = 12;
        }
    }
    if (D_004E18C8[0].b1) {
        SH_FOUND(13);
        if (!found) {
            e[n++].id = 13;
        }
    }
    if (D_004E18C8[0].b2) {
        SH_FOUND(15);
        if (!found) {
            if (n >= 8) {
                for (k = SHOP_RAND() % 3 * 2; k < 7; k++) {
                    e[k].id = e[k + 1].id;
                }
                n--;
            }
            e[n++].id = 15;
        }
    }
    D.n7AA = n;
    if (D_004E18C6[0] == 2) {
        for (k = 0; k < D.n7AA; k++) {
            if (e[k].id == 15 || e[k].id == 12 || e[k].id == 13) {
                e[k].f8 = 0;
            } else {
                e[k].f8 = 1;
                D.f7C4 = 1;
            }
        }
        D_004E18C6[0] = 0;
    } else {
        u8 sel;
        if (shop_rand() % 100 < 50) {
            sel = shop_roll(D.n7AA);
        } else {
            sel = 0xFF;
        }
        for (k = 0; k < D.n7AA; k++) {
            if (e[k].id == 15 || e[k].id == 12 || e[k].id == 13) {
                e[k].f8 = 0;
            } else {
                e[k].f8 = k == sel;
                if (e[k].f8) {
                    D.f7C4 = 1;
                }
            }
        }
    }
    for (k = 0; k < D.n7AA; k++) {
        if (T2->r[e[k].id].f1 >= 4) {
            D.f7C8 = 1;
            break;
        }
    }
}
