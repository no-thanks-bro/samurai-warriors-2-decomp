/* func_0033B6D0 - NON-MATCHING (batch 264): best 57.3% against src/tu_0033B5C0.c (promoted in batch 255) as it
 * is now. Event mode 1: the entry walks to the best of the nearest items on the field
 * (ItemModel.c's D_005A2450[16]): an insertion sort of the 5 nearest (XZ distance, start
 * 125000), then of the first 5 - level (D_0038C9F0 + 0x780, by the player's f00) the one of
 * the highest kind (13 < 14 < 15 < 16, 16 ends the search), goal = its point + 300 along the
 * line; with none, state 0.
 * Diff class: register allocation of the two loops (the original keeps the level in t0 and
 * the item counter in t4, ours the other way round, so every later register differs), plus
 * three local forms: the level's load `lbu 0x780(base + x*3)` (ours folds 0x780 into the
 * symbol's address, also through the 0x780 cast view of tu_001BF8E0.c), `addiu 0x70; lw 0`
 * for idx[m] in the second loop (ours `lw 0x70(a0)`), and `df + 300.0f` computed before the
 * vsub (ours after the normalize).
 * Tried (8 runs): side int / enum, four spellings of the table read and the 0x780 view, idx
 * read plain / pointer / volatile, the two goal stores' order, the 24 orders of pos / it / k /
 * m, one or two init loops, four item-loop forms (pointer / index / both), the level and
 * 5 - level as one variable, two variables or inline in the loop test, the second loop with
 * its own u32 counter, df + 300 inline or as a float local (the best has it); the full pragma sweep (--set all, best
 * arithtransformation 56.6%).
 * Untried: idx / dist as one struct array {u32 id; f32 d;}; the second loop as a pointer walk;
 * the level read after pos.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0033B5C0.c --variants nonmatching/tu_0033B5C0/func_0033B6D0.c --short
 */
//@ func_0033B6D0 0x33b6d0
//== best
void func_0033B6D0(T33B5E *e) {
    u32 idx[5];
    QVec v;
    f32 dist[5];
    QVec *pos;
    T33B5Item *it;
    T33B5U *u;
    u32 k;
    int m;
    u32 n;
    u32 id;
    u32 best;
    int prio;
    T33B5Bool side;
    f32 d;
    f32 df;
    if (e->f78 > 0) {
        return;
    }
    if (e->fBC & 0x200000) {
        e->fBC &= ~0x200000;
        func_0020EC00(e);
        return;
    }
    if (e->fB8 & 4) {
        side = 0;
    } else {
        side = 1;
    }
    n = D_0038C9F0[T33B5_GS->pl[side].f00 * 3 + 0x780];
    pos = &e->f14->f40;
    for (m = 0; m < 5; m++) {
        idx[m] = 16;
        dist[m] = 125000.0f;
    }
    for (k = 0, it = D_005A2450; k < 16; k++, it++) {
        if (it->used) {
            d = vu0DistanceXZ(pos, &it->f150);
            for (m = 4; m >= 0; m--) {
                if (!(d < dist[m])) {
                    break;
                }
                if (m < 4) {
                    dist[m + 1] = dist[m];
                    idx[m + 1] = idx[m];
                }
                idx[m] = k;
                dist[m] = d;
            }
        }
    }
    n = 5 - n;
    prio = 0;
    for (m = 0; m < n; m++) {
        id = idx[m];
        if (id < 16) {
            switch (D_005A2450[id].f19D) {
            case 13:
                if (prio < 5) {
                    df = dist[m];
                    best = id;
                    prio = 5;
                }
                break;
            case 14:
                if (prio < 25) {
                    df = dist[m];
                    best = id;
                    prio = 25;
                }
                break;
            case 15:
                if (prio < 50) {
                    df = dist[m];
                    best = id;
                    prio = 50;
                }
                break;
            case 16:
                best = id;
                df = dist[m];
                prio = 100;
                m = n;
                break;
            }
        }
    }
    if (prio > 0) {
        f32 r = df + 300.0f;
        it = &D_005A2450[best];
        vu0SubVector(&v, &it->f150, pos);
        vu0Normalize(&v, &v);
        vu0ScaleVector(&v, &v, r);
        vu0AddVector(&v, pos, &v);
        u = e->f10;
        u->f38.z = v.z;
        u->f38.x = v.x;
        u->f84 |= 0x10;
        func_0020EE40(e);
        func_00210220(e);
    } else {
        t33b5_state(e, 0);
    }
}
