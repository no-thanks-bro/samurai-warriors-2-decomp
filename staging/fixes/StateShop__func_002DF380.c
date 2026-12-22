/* func_002DF380 (0x2DF380, 0x240) - batch 330 Part B: MATCH (was 69.9%).
 * What it is: sets the price of every item in player p's buy grid (by its level, the character's kind and the sale flag).
 *
 * Edits outside the function: none.
 * What matched it: the slot written out as D.item[p][j][i] at every use (no `it` pointer: that gives the
 * loop's base / offset / step registers of the original), the big table through the unit's T8 / T32 casts
 * (a const struct object or a u8 * local gives one more lui / addiu), and the level read before the kind
 * (`n` declared above `kind`: 68.1% -> MATCH).
 * Stays global. */
//@ func_002DF380 0x2DF380
//== fix
void func_002DF380(int p) {
    int ca = T32->r[GS->pl[p].chara].f0;
    int i;
    int j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            if (D.item[p][j][i].id < 0x28) {
                u8 n = D.item[p][j][i].f8;
                int kind = T8->r[D.item[p][j][i].id].f1;
                int v;

                if ((D.item[p][j][i].id == 9 && n == 4) || (D.item[p][j][i].id == 0x13 && n == 4) || (D.item[p][j][i].id == 0x25 && n == 4)) {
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
                if (D.item[p][j][i].fC == 1) {
                    v = v * 8 / 10;
                }
                D.item[p][j][i].price = v;
            }
        }
    }
}
