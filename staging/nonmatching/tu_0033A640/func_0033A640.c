/* func_0033A640 - NON-MATCHING (batch 264): best 69.0% (111 bad of 287, the same count of
 * instructions) against staging/tu_0033A640.c as it is now. Event mode 4: the side's current
 * square of D_004CA840 moves one step sideways after an attack (fBC 0x200000; column 0
 * right, 2 left, 1 a random side) and the entry advances (fBC 4); an advancing entry takes the
 * first taken square of its row and moves a row down; then the walk to the square's point
 * (past row 15: own x, z 63750), 2000 back when blocked (func_001FB880), and at the goal the
 * attack (func_00278750 0x19, a coin and the motion flag 8) or func_0020D840(e, 1).
 * Diff class: register allocation almost only - the original keeps the side in v0 (ours a0,
 * the inline side helper moves part of it), which renames the temporaries of the whole first
 * half; plus the switch on cur % 3: the original stores each arm's value in its own delay
 * slot (case 1 reloads *p after the coin).
 * Tried (5 runs): the 24 orders of m / c / side / ok, m set before / after the side, the map
 * through m, D_004CA840 directly or a cast pointer, the side through an inline that returns
 * 0 / 1 (the best); the full pragma sweep (--set all) on both: no change.
 * Untried: a pointer local p = &m->cur[side] for the switch (case 1's reload of *p); the switch
 * written with cur = m->cur[side] and stores per arm; side as the inline's result kept in
 * the int returned by a helper that also sets m.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0033A640.c --variants staging/nonmatching/tu_0033A640/func_0033A640.c --short
 */
//@ func_0033A640 0x33a640
//== best
void func_0033A640(T33A6E *e) {
    T33A6XZ xz;
    T33A6Map *m;
    Chara *c;
    T33A6Bool side;
    int ok;
    u32 i;
    u32 k;
    if (e->f7D == 2) {
        func_0020AA80(e);
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    m = &D_004CA840;
    side = t33a6_side(e);
    if (e->fBC & 0x200000) {
        switch (m->cur[side] % 3) {
        case 0:
            m->cur[side]++;
            break;
        case 1:
            if (t33a6_rand() & 1) {
                m->cur[side]++;
            } else {
                m->cur[side]--;
            }
            break;
        case 2:
            m->cur[side]--;
            break;
        }
        e->fBC |= 4;
    } else if (e->fBC & 4) {
        k = m->cur[side] / 3 * 3;
        for (i = 0; i < 3; i++, k++) {
            if (m->cell[side][k]) {
                m->cur[side] = k + 3;
                e->fBC &= ~4;
                break;
            }
        }
    }
    e->fBC &= ~0x200000;
    if (m->cur[side] >= 48) {
        xz.x = e->f18.x;
        xz.z = 63750.0f;
    } else {
        xz.x = 512.5f + (m->cur[side] % 3) * 10;
        if (side == 1) {
            xz.x += 150.0f;
        }
        xz.z = 519.5f + (m->cur[side] / 3) * 20;
        xz.x *= 100.0f;
        xz.z *= 100.0f;
    }
    func_0020FB70(e, &xz);
    ok = 1;
    if (!func_001FB880(&e->f14->f40, &e->f20)) {
        xz.z -= 2000.0f;
        func_0020FB70(e, &xz);
        ok = 0;
    }
    if (func_0020F9B0(e)) {
        c = e->f14;
        t33a6_stop(c);
        if (ok) {
            if (e->fBC & 4) {
                func_0020D840(e, 1);
                e->fBC &= ~4;
            } else if (!(t33a6_rand() & 1) && (c->m.f30->f18 & 8)) {
                t33a6_state(e, 2);
                func_00278750(e, 0x19);
                e->fBC |= 0x200000;
            } else {
                func_0020D840(e, 1);
                e->fBC |= 0x200000;
                e->f78 = 0x28;
            }
        }
    } else {
        func_0020D890(e);
    }
}
