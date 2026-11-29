/* func_002DF5C0 (0x2DF5C0, 0x760) -- PARKED, batch 75: best 63.2% against src as it is (func_002DEA30 global);
   75.7% (136 bad, comp 470 = orig 470) with func_002DEA30 made `static`, as the original needs.
   State 2 (the buy grid: row j from D.f76C 5..8, column D.f7B4 of player D.f780's
   D.item[][4][5]): u == 1 / s == 4 buys the item under the cursor (count byte of the item id at
   GameChara + 0xC5 + id incremented keeping bit 7, money clamp, D.f7B8++, the row shifted left
   with func_002DEA30, 0x28 at the end, D.f7A0[p][j]-- and the cursor clamped, func_002DF380);
   otherwise pad 0x10 (back to state 2 with the D_005EC594.. words), 0x40 (messages D_00389130 /
   D_00389138 + D_0037F0E0[id]), REP & 0x20 (to state 9 - the original tests rep, not trig),
   rep 0x1000 / 0x4000 the cursor over D.f7A0[p][j].
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants nonmatching/StateShop/func_002DF5C0.c --short
   Needs: func_002DEA30 `static` (the original keeps a2 / t0 / t3 across its call in the shift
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
                SGS->chara[c].fC5[id2] = (u8)((u8)(SGS->chara[c].fC5[id2] & ~0x80) + 1) | (u8)(SGS->chara[c].fC5[id2] & 0x80);
            }
            D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)(u32)D.item[D.f780][j][D.f7B4].price) - (u32)D.item[D.f780][j][D.f7B4].price;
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
