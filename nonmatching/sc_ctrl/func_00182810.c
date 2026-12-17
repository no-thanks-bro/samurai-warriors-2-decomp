/* func_00182810 - NON-MATCHING (batch 40).
 * 4 bad of 105 (98.1%, orig 105 / comp 105; 6 runs). Residual: scheduling only - in the
 * second block the original loads x (`lwc1 f1, 0x1C(sp)`) before `best = NULL` (`daddu a3,
 * zero, zero`); ours has the two swapped. Block 1 and every register are exact.
 * What got it here (block-local initialised declarations, everything of block 2 set before the
 * D_004E2F70 & 2 test as in the original): `ScMap *map = SC_MAP0;` with the loop pointer
 * `SC_MAP0->pt` folded (block 1) but `ScMap *const map = &D_0058DE30;` (block 2: e = a1 + 0x10);
 * declaration order best / i / m (m before i swaps a0 / a2); `for (i = 0; ...)` (an `int i = 0`
 * initialiser lands before the other set-up); fx / fy declared x-first (f1 / f0) but assigned
 * y-first after `m` (the load order). Tried: plain / const map per block, the six best / m / i
 * orders, x / y declaration and assignment orders, `best = NULL` after the loads (5 bad), an
 * inline helper per block (76 bad: per-access lui).
 * Batch 231: func_00188EC0 (C now) has the same two blocks inside a loop and matches with them
 * as written here; `#pragma opt_loop_invariants off` (its fix) leaves this one at 4 bad.
 * Uses the types of src/sc_ctrl.c (ScMap.pt / f280 added in batch 40, ScPt8, SC_MAP0): run
 *   tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --variants scratch_x/v.c
 * with this file's text after a `//== try` line. */
void func_001F8580(ScPt8 *p, f32 *x, f32 *y);
void func_00219AA0(int a, int b);
//@ func_00182810 0x182810
void func_00182810(ScPt8 *p) {
    f32 x;
    f32 y;
    func_001F8580(p, &x, &y);
    {
        ScMap *map = SC_MAP0;
        ScMapEnt *e = SC_MAP0->pt;
        f32 fx;
        f32 fy;
        ScMapEnt *best = NULL;
        int i;
        int m = 0xF0;
        fy = y;
        fx = x;
        for (i = 0; i < 12; i++, e++) {
            if (e->f0 == 0) {
                best = e;
                break;
            }
            if ((int)e->f0 < m) {
                m = e->f0;
                best = e;
            }
        }
        if (best != NULL) {
            best->f0 = 0xF0;
            best->f10 = fx;
            best->f14 = fy;
            best->f4 = 0;
            best->f8 = 0;
            best->fC = 0;
            if (D_0058DE23.b0) {
                map->f280 = 0xF0;
                func_00219AA0(0, 0);
            } else if (map->f280 > 0) {
                map->f280 = 0xF0;
            }
        }
    }
    {
        ScMap *const map = &D_0058DE30;
        ScMapEnt *e = map->pt;
        f32 fx;
        f32 fy;
        ScMapEnt *best = NULL;
        int i;
        int m = 0xF0;
        fy = y;
        fx = x;
        if (D_004E2F70[0] & 2) {
            for (i = 0; i < 12; i++, e++) {
                if (e->f0 == 0) {
                    best = e;
                    break;
                }
                if ((int)e->f0 < m) {
                    m = e->f0;
                    best = e;
                }
            }
            if (best != NULL) {
                best->f0 = 0xF0;
                best->f10 = fx;
                best->f14 = fy;
                best->f4 = 0;
                best->f8 = 0;
                best->fC = 0;
                if (D_0058E0B3.b0) {
                    map->f280 = 0xF0;
                    func_00219AA0(1, 0);
                } else if (map->f280 > 0) {
                    map->f280 = 0xF0;
                }
            }
        }
    }
}
