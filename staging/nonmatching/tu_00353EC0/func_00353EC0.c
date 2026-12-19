/* func_00353EC0 - NON-MATCHING (batch 270): best 91.3% (20 bad, orig 207 / compiled 205 insns)
 * against staging/tu_00353EC0.c (a --variants file: the version below replaces the
 * function's placeholder there). Diff class: the weight loop's pointer start. The original
 * builds it as `&w + k * 24 + i * 4 + 0x30` with i = 0 still a register (`daddu v1, zero,
 * zero; sll a2, v1, 2; addu`), two instructions more than ours, which folds the i * 4 away;
 * the rest of the random block differs only in register names (seed product t1 / ours t0,
 * the 100 in t0 / ours a3, k in t2 / ours t1). Everything else (the entry scan, the target,
 * the VU0 distance, the switch and its jump table contents apart from the 8-byte shift) is
 * the original's.
 * What it took (8 runs + the full pragma sweep, no pragma helps): the .data weight rows as a
 * word copy into a local (`T353W w = *(T353W *)D_00370000`, guide §6), tu_0020A1F0.c's
 * inlines (t20a_rand / stop / target / state), the row index k = !(fB8 & 0x200) as a local
 * BEFORE the draw (89.9% when computed in the loop: its flag load comes after the seed).
 * Tried without effect: i = 0 before the draw, for (sum = 0, i = 0; ...), the pick as an
 * inline (83-86%), a row pointer, a flat index, u32 / int k / sum / r; a separate counter j
 * for the second loop (84.5%: the counter must be the first loop's i); `w.v[k][(int)i]`
 * gives the original's length (207) but recomputes i * 4 in the loop (89.9%).
 * Lead: what keeps the IV start unfolded - an i that is not a known 0 at the loop head (the
 * first loop's i flowing in through a path the optimizer does not fold?).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00353EC0.c --variants staging/nonmatching/tu_00353EC0/func_00353EC0.c --short
 */
//@ func_00353EC0 0x353EC0
//== best
void func_00353EC0(T353E *e)
{
    T353W w = *(T353W *)D_00370000;
    T353E *p;
    u32 i;
    u32 r;
    u32 sum;

    t353_stop(e->f14);
    for (p = &D_004F5940[4], i = 4; i < 143; i++, p++) {
        if (p->fB8 & 0x8000) {
            break;
        }
    }
    if (i >= 143 || (p->f10->f84 & 2)) {
        if (e->f10) {
            e->f10->f84 &= ~0x200;
        }
        t353_target(e, NULL);
        return;
    }
    t353_target(e, p);
    func_0020EE40(e);
    if (vu0Distance2XZ(&e->f14->f40, &p->f14->f40) < 360000.0f) {
        int k = !(e->fB8 & 0x200);  /* before the draw: its flag load comes first */

        r = t353_rand() % 100;
        sum = 0;
        for (i = 0; i < 6; i++) {
            sum += w.v[k][i];
            if (r < sum) {
                break;
            }
        }
        t353_state(e, 2);
        switch (i) {
        case 0:
            func_0020D840(e, 1);
            break;
        case 1:
            func_00278750(e, 0);
            break;
        case 2:
            func_00278750(e, 1);
            break;
        case 3:
            func_00278750(e, 2);
            break;
        case 4:
            func_0020D840(e, 2);
            break;
        case 5:
            func_00278750(e, 7);
            break;
        }
    } else {
        func_00210220(e);
    }
}
