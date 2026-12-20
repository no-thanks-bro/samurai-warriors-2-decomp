/* func_001D5740 - NON-MATCHING (batch 116, harness): 11 bad of 164 (95.7%), scheduling of two stores.
 * Pairs the entries of two characters (a->f0C = b, b->f0C = a), clamps b's life record, and when
 * a carries flag 4 / 8 hands b the player 0 / 1 flag slot of D_004FC4AC (dropping the old holder).
 * Everything is exact except the end of each arm: the original keeps the source order
 * `b->fB8 |= bit; D_004FC4AC.flag[k] = b;` (or / sw fB8, then the slot store in the delay slot of
 * `b`); ours moves the slot store above the `or` (the scheduler sees the global and b->fB8 as
 * different objects). The slot reloads of the drops need the struct-typed T57Flags global (an
 * incomplete `T57E *D_004FC4AC[]` is not reloaded after the pointer stores).
 * Tried (8 runs): an inline `t57_set(slot, b, bit)`, a local `T57E **s`, u32 / array / cast
 * spellings of the slot store, swapped statement order (73.2%), the store through the slot, and
 * the slots as members of D_004E5BE0 (ScenePreBattle.c: D_004FC4AC = D_004E5BE0 + 0x168CC; a
 * cast view builds the 0x168CC address in a register, 48.2%) - the original uses its own symbol.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001D5740.c --variants nonmatching/tu_001D5740/func_001D5740.c --short
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - a lower colour free: r120
 * needs a2, a1 comes first in ours.
 */

//@ func_001D5740 0x1D5740
//== best
void func_001D5740(Chara *o, Chara *p) {
    T57E *a = T57_E(o->f178);
    T57E *b = T57_E(p->f178);
    T57Life *l;
    s16 v;
    u32 f;
    a->f0C = b;
    b->f0C = a;
    v = b->f80.f0;
    l = &b->f80;
    l->f2 = MAX(v, 0);
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
    l->f4 = MAX(MIN(l->f0, v), 0);
    b->fBC &= 0xFFF8003F;
    b->f7D = 0;
    f = a->fB8;
    if (f & 0xC) {
        if (f & 4) {
            if (D_004FC4AC.flag[1] == b) {
                t57_drop(&D_004FC4AC.flag[1]);
            }
            t57_drop(&D_004FC4AC.flag[0]);
            b->fB8 |= 0x20000;
            D_004FC4AC.flag[0] = b;
        } else {
            if (D_004FC4AC.flag[0] == b) {
                t57_drop(&D_004FC4AC.flag[0]);
            }
            t57_drop(&D_004FC4AC.flag[1]);
            b->fB8 |= 0x40000;
            D_004FC4AC.flag[1] = b;
        }
        b->fA6 = a->fA6;
    }
}
