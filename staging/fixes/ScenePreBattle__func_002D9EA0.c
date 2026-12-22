/* func_002D9EA0 (0x2D9EA0, 0x3E0) -- MATCH against src/ScenePreBattle.c (batch 324 Part F; was 92.3%).
   What it is: a player's item records: the list rows (the cursor's and the selected one marked), the card of the record under the cursor and the button.
   What made it match: the card's record is indexed by the cursor in an int local set after the character number
   (kept across the byte copy and reused by the compare).
   Outside the function: nothing; it stays global. */
//@ func_002D9EA0 0x2d9ea0
//== fix
void func_002D9EA0(CpBuf *pk, void **tb, u8 cur, u8 b, int p)
{
    GsPlayer *pl = &PGS->pl[p];
    u8 a;
    s16 r[4];
    PbItem it;
    int ch;
    u8 sel;
    u8 n;
    u32 cnt;
    u8 m;
    int i;
    int d;
    int c;
    W.done = 0;
    ch = pl->chara;
    sel = PGS->chara[ch].fC4;
    for (n = 0; n < 8; n++) {
        it = *(PbItem *)(n * 0x13 + (u32)&PGS->chara[ch] + 0x2C);
        if (it.id > 0x7E) {
            break;
        }
    }
    cnt = W.cnt;
    m = cnt >> 1;
    if (m < n) {
        W.cnt = cnt + 1;
    }
    for (i = 0; i < m; i++) {
        it = PGS->chara[pl->chara].f2C[i];
        if (it.id > 0x7E) {
            break;
        }
        {
            int b1 = i == cur;
            int b0 = i == sel;
            d = !func_001B4EF0(&W.list[i], r, &a, 0, 1.0f);
            W.done = d || W.done;
            func_003165C0(pk, tb, r[0], r[1], 0xF0, 0x18, 0, &it, b0, b1);
        }
    }
    d = !func_001B4EF0(PL(24), r, &a, 0, 1.0f);
    W.done = d || W.done;
    ch = pl->chara;
    c = cur;
    it = PGS->chara[ch].f2C[c];
    func_00316A80(pk, tb, r[0], r[1], 0, &it, c == sel);
    if (b != 0xFF) {
        d = !func_001B4EF0(PL(13), r, &a, 0, 1.0f);
        W.done = d || W.done;
        func_002D9DA0(r[0], r[1], 0, r[2], r[3], 0, a, b, d);
    }
}
