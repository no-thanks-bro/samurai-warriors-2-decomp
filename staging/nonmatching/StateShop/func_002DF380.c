/* func_002DF380 (0x2DF380, 0x240) -- PARKED, batch 57: best 69.9% (50 bad, comp 143 vs 141).
   Re-run (after the promotion, against the INCLUDE_ASM line of src/StateShop.c):
     tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants nonmatching/StateShop/func_002DF380.c
   (in staging: paste the function back into staging/StateShop.c under its //@ tag).
   Residual: loop induction variables. The original keeps the grid base in t7 (D + p*0x140), the
   outer offset i*16 in s1, and the inner pointer s0 = t7 + s1 stepping 0x50 (s2 = j, s3 = i,
   s4 = the u8 temp of it->f8). This flat-index form gets the base right but keeps the index
   i + 5*j in s0 and shifts it per access (+2 instructions); `&D.item[p][j][i]` puts the base in
   an s-register (frame 0x60, 71 bad); a pointer `it = &D.item[p][0][i]; it += 5` merges base
   and offset into one outer IV and gives the loop variables t-registers (72 bad). Tried: byte
   offsets, u32 counters, declaration orders, for/do forms (8 runs). Everything else (the
   int `ca` / `kind`, the u8 `n`, the 3-way 10000 test, the 80% / 120% chains) is right. */
//@ func_002DF380 0x2DF380
//== best
void func_002DF380(int p) {
    int i;
    int j;
    u8 *b = D_00378680 + GS->pl[p].chara * 32;
    int ca = b[0x1550];
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            ShopItem *it = &((ShopItem *)D.item[p])[i + j * 5];
            if (it->id < 0x28) {
                int kind = D_00378680[it->id * 8 + 0x1B9D];
                u8 n = it->f8;
                int v;
                if ((it->id == 9 && n == 4) || (it->id == 0x13 && n == 4) || (it->id == 0x25 && n == 4)) {
                    v = 10000;
                } else if (kind == 3) {
                    v = n * 500;
                } else {
                    v = n * 400;
                }
                if ((ca == 1 && kind == 1) || (ca == 2 && kind == 2)) {
                    v = v * 8 / 10;
                } else if ((ca == 1 && kind == 2) || (ca == 2 && kind == 1)) {
                    v = v * 12 / 10;
                }
                if (it->fC == 1) {
                    v = v * 8 / 10;
                }
                it->price = v;
            }
        }
    }
}
