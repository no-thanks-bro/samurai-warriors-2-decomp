/* Score (batch 184, 3 runs): best 99.8% (1 bad) against src/StateShop.c as it is (func_002DEA30
   static since batch 179). What moved it from 92.8%:
   - the full-row branch with the count read in an else: `if (cnt[row] >= 5) { k = roll % 6;
     ...; k = 4; } else { k = cnt[row]; }` - gives the original's `b .L; addiu t4, zero, 4`
     (a branch to the next instruction, the `k = 4` in its slot) where `k = cnt[row]; if (k >= 5)
     {...}` left a nop (93.0%);
   - the else branch's running index n as a **reuse of the u8 `sum`** (dead after the roll),
     initialised in the loop head `for (j = 0, sum = 0; ...)` (99.8%; `sum = 0;` as a statement
     before the loop 99.5%): a fresh `u8 n` is a real local, numbered before the reuse webs of
     j / k, so it got the highest register (t4) where the original has the lowest (a1) - guide
     §6 "Register numbering" (batch 96). Own loop counters jj / kk made it worse (91.1%), as did
     n declared first.
   Left (1 bad): `bne v1, a1` (the item's f8, then the count + 1) in
   `if (D.item[p][row][k - 1].f8 == SHOP_CNT(i) + 1 && i > ...)`; ours `bne a1, v1`. Swapping the
   operands or writing `!= ... {} else if` changes nothing (MWCC canonicalises). Lead: the order
   in which the two values are numbered (the count + 1 is also the `slt` operand just above), or
   the count computed once into a local for both compares.
   Earlier header (batch 90 / 179) below. */
/* Score (batch 179, tools/check_parked.sh): 92.8% against src/StateShop.c as it is - batch 179 made func_002DEA30 static in src (the static scan); the pragma sweep (57 forms) on it moved nothing. */
/* func_002DEA60 (0x2DEA60, 0x920) -- PARKED, batch 90: best 92.8% (52 bad, comp 584 vs orig
   584), no pragma, func_002DEA30 made `static` (the original keeps a2 / a3 / t0 .. t6 across
   its calls).
   Re-run (static): copy src/StateShop.c to a scratch dir, make func_002DEA30 `static`, then
     tools/dk.sh python3 tools/mwcc_try.py scratch_x/StateShop.c --variants nonmatching/StateShop/func_002DEA60.c --short
   (checked so in batch 90 with scratch_loop/StateShop.c: best  diff  52 bad  comp 584  92.8%;
   batch 90 wrote it as staging/fixes/StateShop__func_002DEA60.c, batch 91 moved it here)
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
            if (cnt[row] >= 5) {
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
            } else {
                k = cnt[row];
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
        
        for (j = 0; j < 4; j++) {
            sum += D.f7A0[p][j];
        }
        if (shop_rand() % 100 < 50) {
            sel = shop_roll(sum);
        } else {
            sel = 0xFF;
        }
        for (j = 0, sum = 0; j < 4; j++) {
            for (k = 0; k < D.f7A0[p][j]; k++, sum++) {
                ShopItem *it = &D.item[p][j][k];
        
                if ((it->id == 9 && it->f8 == 4) || (it->id == 0x13 && it->f8 == 4) || (it->id == 0x25 && it->f8 == 4)) {
                    it->fC = 0;
                } else if (sum == sel) {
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
