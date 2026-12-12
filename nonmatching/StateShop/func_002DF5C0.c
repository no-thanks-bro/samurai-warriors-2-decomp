/* Score (batch 179, tools/check_parked.sh): 76.4% against src/StateShop.c as it is - batch 179 made func_002DEA30 static in src (the static scan). */
/* func_002DF5C0 (0x2DF5C0, 0x760) -- PARKED, batch 79: best 76.4% (126 bad, comp 470 = orig 470)
   with func_002DEA30 made `static` (64.6% against src as it is, where func_002DEA30 is global).
   (batch 75: 75.7% static / 63.2% global.)
   Re-run (static): copy src/StateShop.c to a scratch dir, make func_002DEA30 `static`, then
     tools/dk.sh python3 tools/mwcc_try.py scratch_x/StateShop.c --variants nonmatching/StateShop/func_002DF5C0.c --short
   Batch 79 (5 runs, ~100 versions): the count byte at GameChara + 0xC5 + id is
   `((ShopCnt *)((u8 *)&D_004DEAB0.chara[c] + 4))->cnt[id]` - the original's `addiu id, 0xC1` +
   `lbu 4(base)` exactly (a byte-pointer + 4 cast to a 0xC1-offset view, used as an lvalue; through
   a pointer `u8 *q = &...->cnt[id]` MWCC folds 0xC5 again; SGS / GS / D_004DEAB0 bases all the
   same); the money READ through the game-state object (`D_004DEAB0.money` or `GS->money`; with
   `D_004E0BF8[0]` MWCC hoists the money load above the count store, the original loads it after).
   Left: (1) p is kept in t1 and the pad / f76C / s temporaries in t0 (ours swapped) from the
   first instruction on; (2) the buy block's schedule: the original loads f7B4 FIRST, then f780,
   and computes the item address before the chara load - a volatile f7B4 pin (batch 76's rule) or
   a two-definition k makes it worse (154 bad); locals for id / chara / price in any order, an
   item pointer, all inline: 126-182 bad; (3) the shift loop's i / t registers (follow from 1).

   Batch 75 notes: Needs: func_002DEA30 `static` (the original keeps a2 / t0 / t3 across its call in the shift
   loop: guide §6 "Static callee keeps registers"; its other caller 0x2DEA60 is asm); the
   declaration order k, trig, rep, j, u, s, id, i; the 0x10 arm's stores in the order 594, 598,
   59C; `u8 *pn = (u8 *)D.f7A0 + p * 4 + j;` (%lo(D_005C5BD0) folded, as the original).
   Left: (1) p is kept in t1 and the s / f76C temporaries in t0 (ours swapped); (2) the s == 4
   block's address arithmetic is scheduled differently: the original loads f7B4 before f780
   and adds the count byte's 0xC5 as `addiu id, 0xC1` + `lbu 4(base)` (= a member at +4 of a
   sub-record of GameChara, like StatePostBattle's status block at chara + 4: a GameChara type
   with that block would be the next try); the money clamp then loads after the byte store.
   Tried (9 runs): 24 declaration orders, the money statement before / after the count update,
   five spellings of the count byte (direct, pointer, locals for chara / id, byte-pointer +4 /
   +0xC1, a 0xC1-offset view). */
extern char *const D_00389138;
extern char *D_0037F0E0[];
typedef struct { u8 padC1[0xC1]; u8 cnt[0x27]; } ShopCnt;
//@ func_002DF5C0 0x2DF5C0
//== best
void func_002DF5C0(int p)
{
    int k;
    int trig;
    int rep;
    int j;
    int u = 5;
    int s;
    int id;
    int i;
    u8 buf[0x100];

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    switch (D.f76C) {
    case 5:
        j = 0;
        break;
    case 6:
        j = 1;
        break;
    case 7:
        j = 2;
        break;
    case 8:
        j = 3;
        break;
    }
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return;
    }
    if (u == 1) {
        if (s == 4) {
            {
                int id2 = D.item[D.f780][j][D.f7B4].id;
                int c = GS->pl[D.f780].chara;
                ((ShopCnt *)((u8 *)&D_004DEAB0.chara[c] + 4))->cnt[id2] = (u8)((u8)(((ShopCnt *)((u8 *)&D_004DEAB0.chara[c] + 4))->cnt[id2] & ~0x80) + 1) | (u8)(((ShopCnt *)((u8 *)&D_004DEAB0.chara[c] + 4))->cnt[id2] & 0x80);
                D_004E0BF8[0] = MAX((u64)D_004DEAB0.money, (u64)(u32)D.item[D.f780][j][D.f7B4].price) - (u32)D.item[D.f780][j][D.f7B4].price;
            }
            D.f7B8++;
            for (i = D.f7B4; i < 4; i++) {
                func_002DEA30(&D.item[D.f780][j][i], &D.item[D.f780][j][i + 1]);
            }
            D.item[D.f780][j][i].id = 0x28;
            D.f7A0[p][j]--;
            if (D.f7A0[p][j] > 0) {
                D.f7B4 = MIN(D.f7A0[p][j] - 1, D.f7B4);
            }
            func_002DF380(D.f780);
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return;
    }
    if (u != 5 && shop_busy(E3090(u).f11F)) {
        return;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005EC594[0] = D_005EC596[0];
        D_005EC598[0] = 1;
        D_005EC59C[0] = 0;
        func_002DE5C0(2);
    } else if (trig & 0x40) {
        if (D.f7A0[p][j] <= 0) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return;
        }
        id = D.item[D.f780][j][D.f7B4].id;
        if (id == 0x28) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return;
        }
        if (D_004E0BF8[0] < D.item[D.f780][j][D.f7B4].price) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389130);
            func_001B5390(0, buf, 1);
            func_001B6660(0, k);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389138, D_0037F0E0[id]);
            func_001B5390(1, buf, 1);
            func_001B6660(1, k);
        }
    } else if (rep & 0x20) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(9);
    } else {
        u8 *pn = (u8 *)D.f7A0 + p * 4 + j;
        if (*pn > 1) {
            if (rep & 0x1000) {
                if (*pn > 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D.f7B4 = (D.f7B4 + *pn - 1) % *pn;
                }
            } else if (rep & 0x4000) {
                if (*pn > 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D.f7B4 = (D.f7B4 + 1) % *pn;
                }
            }
        }
    }
}
