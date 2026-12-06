/* Fix file, batch 96 (study: which value gets which s-register).
   func_002E0BD0 (0x2E0BD0, 0xC60) -- MATCH. Replaces the parked attempt
   nonmatching/StateShop/func_002E0BD0.c (batch 91: 97.2%, 23 bad: the main loop's enum counter i
   and the shift counter m in s5 / s4 where the original has s4 / s5, and the daddu of s2 = 0 one
   slot early). Two changes to batch 91's best, nothing else:
   (1) `int k; int m; int n; ShopSp i;` - i declared AFTER m (every order with m before i gives
       the original's s4 / s5; all 12 orders with i before m keep the swap). Batch 96's rule: real
       variables (not forward-substituted) are numbered in declaration order and coloured from the
       highest number down, each taking the lowest free register - the variable declared later
       gets the lower register.
   (2) `for (k = 0, s2 = 0; k < 3; k++)` instead of `s2 = 0; for (k = 0; ...)` (k's daddu first;
       `for (s2 = 0, k = 0; ...)` keeps s2's first).
   Checked against src/StateShop.c (commit 93ef307, INCLUDE_ASM line) with batch 96's snapshot of
   include/ and with the live include/:
     tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants staging/fixes/StateShop__func_002E0BD0.c
     -> fix  MATCH  0 bad  comp 789  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/StateShop.c staging/fixes/StateShop__func_002E0BD0.c fix
   (the head's typedefs / macros go above the function; ShopDef2, ShopTbl2, T2, SHOP_RAND and
   SH_FOUND are not used anywhere else in include/ or src/), then delete this file,
   nonmatching/StateShop/func_002E0BD0.c and the NON-MATCHING comment above the INCLUDE_ASM line.
   It is a leaf (shop_rand / shop_roll are the unit's inlines); no new data. */
//@ func_002E0BD0 0x2E0BD0
typedef struct { u8 f0; u8 f1; } ShopDef2;
typedef struct { u8 pad[0x1D06]; ShopDef2 r[1]; } ShopTbl2;
#define T2 ((ShopTbl2 *)D_00378680)
#define SHOP_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
#define SH_FOUND(id) for (k = 0, found = 0; k < 3; k++) { if (D.a62C[k] == (id)) { found = 1; } }
//== fix
void func_002E0BD0(void)
{
    int list[3][2];
    int cnt[3];
    int sum;
    int k;
    int m;
    int n;
    ShopSp i;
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
    for (k = 0, s2 = 0; k < 3; k++) {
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
