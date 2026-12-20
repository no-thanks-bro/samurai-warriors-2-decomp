/* func_00331B60 (tu_00329680, 0x200) - MATCH, batch 292 Part C (study): the square read into a
 * declared local before the store of last - s = list[r]; pl[k].last = 0x50; pl[k].sq = s; - numbers
 * list[r]'s address before the constant 0x50 (regwhatif: renumber, r85 = 0x50 after r87 = the address),
 * so the original's v1 / v0 and its order follow (int s declared after r, before r, or u8: all match).
 * Not this: a pointer local e = &list[r] (96.8%), the store as a byte offset of D_005BE140 (76.7%),
 * sq stored first (97.6%). Batch 190's best was 96.8% (6 bad).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants staging/fixes/tu_00329680__func_00331B60.c -f func_00331B60
 * then delete nonmatching/tu_00329680/func_00331B60.c */
//@ func_00331B60 0x331b60
//== fix
int func_00331B60(void) {
    char buf[0x100];
    int list[0x50];
    int k;
    int n;
    u32 r;
    int s;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 76);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                n = func_00289BE0(list);
                for (k = 0; k < 4; k++) {
                    r = n ? t329_rand() % n : 0;
                    s = list[r];
                    T329_GAME->pl[k].last = 0x50;
                    T329_GAME->pl[k].sq = s;
                    func_002890D0(T329_GAME->pl[k].sq, k, 1);
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}
