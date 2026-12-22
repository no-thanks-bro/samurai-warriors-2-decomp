/* What it does: adds a to player p's counter f04 (at most 9999); every time the sum is a multiple of 100 the bonus
 * 0x1F of the player's character (count * the kind's rate) goes onto the gauge of his side; then func_00270420.
 * MATCH (batch 326 Part B; was 88.7%). The player is read through a view of the game state that starts p records
 * further on (T1AGv: the record stays at 0x4340, so every access is one offset from the same register and no
 * member address is formed). The gauge's new value is a u32 with two definitions (n = e->hp; n += bonus;): hp is
 * loaded before the product. The peak test uses the stored value h. No edit outside the function. */
/* the game state as seen from player p's record: base + p * 0x48 */
typedef struct {
    u8 pad[0x4340];
    T1APl pl;           /* 0x4340 */
} T1AGv;
//@ func_001A36D0 0x1a36d0
//== fix
void func_001A36D0(int p, u32 a) {
    T1AGv *g = (T1AGv *)((u8 *)GS + p * 0x48);
    u32 t;
    u64 v;
    v = (u64)a + g->pl.f04;
    if (v > 9999) {
        v = 9999;
    }
    t = v;
    g->pl.f04 = t;
    if (t % 100 == 0) {
        u8 b = GS->chr[g->pl.chara].bon[0x1F];
        if (t1a_on(b)) {
            T1ASide s = p == 0 ? T1A_S0 : T1A_S1;
            T1AEnt *e = &T1A_BE(s)->g;
            u32 n = e->hp;
            s16 v1;
            s16 h;
            n += (u8)(b & ~0x80) * TBL->kind[0x1F][7];
            v1 = MIN(n, e->max);
            h = MAX(MIN(e->max, v1), 0);
            e->hp = h;
            if (e->f84 < h) {
                e->f84 = h;
            }
        }
    }
    func_00270420(p);
}
