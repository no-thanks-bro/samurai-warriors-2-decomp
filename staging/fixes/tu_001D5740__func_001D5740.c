/* Pairs the battle entries of two characters, clamps the partner's life and hands it the player's flag object.
 * func_001D5740 - MATCH (batch 332 Part J, study; was 95.7%). Replaces
 * nonmatching/tu_001D5740/func_001D5740.c. No edit outside the function.
 * What made it match: b is read back from a->f0C after the store. As `b = T57_E(..)` the compiler
 * knows that b points into D_004E5BE0, so `b->fB8 |= bit` cannot touch D_004FC4AC and the slot
 * store after it is scheduled in front of the `or`.
 */

//@ func_001D5740 0x1D5740
//== fix
void func_001D5740(Chara *o, Chara *p) {
    T57E *a = T57_E(o->f178);
    T57E *b;
    T57Life *l;
    s16 v;
    u32 f;
    a->f0C = T57_E(p->f178);
    b = a->f0C;         /* read back: b's stores may then alias the flag slots */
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
