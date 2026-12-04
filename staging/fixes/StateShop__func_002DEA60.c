/* NOT A MATCH - improved parked attempt, batch 90 (study: loops MWCC does not reduce or fold
   the usual way). Do not apply to src: copy this file over nonmatching/StateShop/func_002DEA60.c
   (it replaces batch 79's attempt, 60.3% with `#pragma opt_strength_reduction off`) and update
   the NON-MATCHING comment above the INCLUDE_ASM line of src/StateShop.c (92.8%, no pragma).
   func_002DEA60 (0x2DEA60, 0x920) -- PARKED, batch 90: best 92.8% (52 bad, comp 584 vs orig
   584), no pragma, func_002DEA30 made `static` (the original keeps a2 / a3 / t0 .. t6 across
   its calls).
   Re-run (static): copy src/StateShop.c to a scratch dir, make func_002DEA30 `static`, then
     tools/dk.sh python3 tools/mwcc_try.py scratch_x/StateShop.c --variants nonmatching/StateShop/func_002DEA60.c --short
   (checked so in batch 90 with scratch_loop/StateShop.c: best  diff  52 bad  comp 584  92.8%)
   What it does: builds player p's buy grid D.item[p][4][5] (all 0x28, then the three special
   items 9 / 0x13 / 0x25 when their flag bit is set and the character's count byte fC5[id] is 3),
   then inserts each of the 0x28 item ids whose row T8->r[i].f0 < 4 and count < 3 (25% roll for
   kinds that do not fit the character, a random slot dropped when the row is full) by
   (count + 1, id); the rows' counts into D.f7A0[p][], the "new" marks fC, f7C4 / f7C8 flags
   (batch 79's header has the details).
   What batch 90 found: the two loops of the original with an unfolded constant-init guard and
   no strength reduction (the main i loop and the D.f7A0 count loop's outer r loop) are exactly
   what MWCC gives for an enum-typed counter (guide §6 rule of batch 90; docs/notes/batch90.md):
   `ShopId i`, `ShopRow r`, every other loop plain `int` - no pragma, so the init and later loops
   are strength-reduced as in the original. Plus: the insertion loop's compares written with the
   original's operand order (`SHOP_CNT(i) + 1 > f8`, `i > id`) and the two stores before
   `cnt[row]++`.
   Left (52 bad): (1) the original's `b .L2DEEA0; addiu t4, t4, 4` (a branch to the next
   instruction with the increment in its delay slot) where ours has the increment and a nop pad;
   (2) register colouring of j / k / n in the else-branch's n loop and t3 / t4 in the
   D_004E18C6 == 3 branch. Tried without gain (batch 90, 5 runs): the bne operand order, n's
   init / increment placement, block-local counters. */
extern u8 D_004E18C6[];
typedef struct { u8 f0; u8 f1; u8 pad2[6]; } ShopDef8;
typedef struct { u8 pad[0x1B9C]; ShopDef8 r[1]; } ShopTbl8;
#define T8 ((ShopTbl8 *)D_00378680)
typedef struct { u8 f0; u8 pad1[0x1F]; } ShopDef32;
typedef struct { u8 pad[0x1550]; ShopDef32 r[1]; } ShopTbl32;
#define T32 ((ShopTbl32 *)D_00378680)
#define SHOP_CNT(k) (u8)(GS->chara[GS->pl[p].chara].fC5[k] & ~0x80)
typedef enum { SH_ID0, SH_IDS = 0x28 } ShopId;
typedef enum { SH_ROW0, SH_ROWS = 4 } ShopRow;
//@ func_002DEA60 0x2DEA60
//== best
void func_002DEA60(int p)
{
    int cnt[4];
    ShopId i;
    int j;
    int k;
    int t;
    int row;
    ShopRow r;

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
                if (SHOP_CNT(i) + 1 > D.item[p][row][k - 1].f8) {
                    break;
                }
                if (D.item[p][row][k - 1].f8 == SHOP_CNT(i) + 1 && i > D.item[p][row][k - 1].id) {
                    break;
                }
                func_002DEA30(&D.item[p][row][k], &D.item[p][row][k - 1]);
            }
            D.item[p][row][k].id = i;
            D.item[p][row][k].f8 = SHOP_CNT(i) + 1;
            cnt[row]++;
        }
    }
    D.f7A0[p][0] = 0;
    D.f7A0[p][1] = 0;
    D.f7A0[p][2] = 0;
    D.f7A0[p][3] = 0;
    for (r = 0; r < 4; r++) {
        for (k = 0; k < 5; k++) {
            if (D.item[p][r][k].id >= 0x28) {
                break;
            }
            D.f7A0[p][r]++;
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

