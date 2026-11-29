/* func_002E2310 (0x2E2310, 0x670) -- PARKED, batch 75: best 98.3% (11 bad, comp 410 = orig 410).
   State 15 (the second sell list, a62C / n62F with the marks f7F0[3] and their count f7B7):
   func_002E3ED0's sibling. u == 1 / s == 4 removes the entry under the cursor (moves the two
   mark bits 6 / 7 of the game list D_004E18C2 down, shifts list and marks, 0x10 at the end),
   s == 5 / pad 0x10 clear the marks; otherwise 0x40 toggles the mark (message D_0038917C with
   the item name D_0037FAE0[id]), 0x20 back, rep 0x1000 / 0x4000 move the cursor.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants nonmatching/StateShop/func_002E2310.c --short
   Everything outside the shift loop is exact. What it needed: the mark bytes through a plain
   `u8 *l = D_004E18C2;` (its register is the original's a2) and the two "move the mark down"
   pairs as block-local pointers `u8 *a = &l[f]; u8 *b = &l[f - 1];` (as direct `l[f - 1]` MWCC
   folds the -1 into the load offset, the original computes f - 1 and adds the base); the second
   pair through the label again (the original materialises D_004E18C2 afresh there).
   Left (the loop body only, the class of the parked func_002E18F0): the original keeps
   a62C[i + 1] in a2, l2E12[i] in a1 -> `andi a1, 0xC0; andi a0, a1, 0xFF; or a0, a2, a0` and
   reloads n62F after the `sb`; ours a1 / a2, both andi into a2, the n62F reload scheduled
   before the second andi. Tried (12 runs, ~90 versions): both operand orders of the or, temps
   (int / u8) for either operand or the masked value, `& 0xC0 & 0xFF`, `+` for `|`, two
   statements (&= then |=), the two loop statements swapped, the store through `ShopGs *const`
   / plain pointer / `GameState *const` / byte-pointer views of D_004DEAB0, `int *f = D.f7F0`.
   Ideas left: the l2E12 list as a member of types.h GameState (batch 57's suggestion for
   func_002E18F0: `D_004DEAB0.l2E12[i]`), a do-while under an if for the loop. */
extern char *const D_0038917C;
static inline void shop_mvi(u8 *l, int f, u8 c, u8 s) {
    l[f] &= c;
    l[f - 1] |= s;
}
static inline void shop_mvp(u8 *a, u8 *b, u8 c, u8 s) {
    *a &= c;
    *b |= s;
}
//@ func_002E2310 0x2E2310
//== best
void func_002E2310(int p)
{
    int u = 5;
    int k;
    int trig;
    int rep;
    int s;
    int n;
    int i;
    u8 buf[0x100];

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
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
            u8 *l = D_004E18C2;
            i = D.f7B4;
            if (l[i] & 0x80) {
                l[i] &= 0x7F;
            } else if (l[i] & 0x40) {
                l[i] &= 0xBF;
            } else {
                if (i < D.f630 && D.f630 < 3) {
                    u8 *a = &l[D.f630];
                    u8 *b = &l[D.f630 - 1];
                    *a &= 0x7F;
                    *b |= 0x80;
                }
                if (i < D.f631 && D.f631 < 3) {
                    u8 *a = &D_004E18C2[D.f631];
                    u8 *b = &D_004E18C2[D.f631 - 1];
                    *a &= 0xBF;
                    *b |= 0x40;
                }
            }
            for (; i < D.n62F - 1; i++) {
                SGS->l2E12[i] = (u8)(SGS->l2E12[i] & 0xC0) | D.a62C[i + 1];
                D.f7F0[i] = D.f7F0[i + 1];
            }
            D_004E18C2[i] = 0x10;
            func_00311F70(D.a62C);
            func_002E18F0();
            func_002DE5C0(4);
            D.f7B4 = MIN(D.n62F - D.f7B7, D.f7B4);
        } else if (s == 5) {
            D.f7B7 = 0;
            D.f7F0[0] = 0;
            D.f7F0[1] = 0;
            D.f7F0[2] = 0;
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B7 = 0;
            D.f7F0[0] = 0;
            D.f7F0[1] = 0;
            D.f7F0[2] = 0;
        }
        return;
    }
    if (u != 5 && shop_busy(E3090(u).f11F)) {
        return;
    }
    n = D.n62F;
    if (n <= 0) {
        func_002DE5C0(4);
        return;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(0);
    } else if (trig & 0x40) {
        if (n <= 0) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else {
            D.f7F0[D.f7B4] = D.f7F0[D.f7B4] != 1;
            if (D.f7F0[D.f7B4] == 1) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D.f7B7++;
                func_00120820(buf, D_0038917C, D_0037FAE0[D.a62C[D.f7B4]]);
                func_001B5390(1, buf, 1);
                func_001B6660(1, k);
            } else {
                D.f7B7--;
            }
        }
    } else if (trig & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(4);
    } else if (n > 1) {
        if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B4 = (D.f7B4 + D.n62F - 1) % D.n62F;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B4 = (D.f7B4 + 1) % D.n62F;
        }
    }
}
