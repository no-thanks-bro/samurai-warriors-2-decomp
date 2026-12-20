/* func_00182810 (sc_ctrl, 0x1B0) - MATCH, batch 292 Part C (study): the head of block 2 as plain
 * assignments in the order e = map->pt; fy = y; best = NULL; m = 0xF0; fx = x; (the locals declared
 * without initialisers) - then MWCC keeps best = NULL (daddu a3) below the second lwc1 and the
 * addiu of e, as the original. One gen_variants sweep over the 120 orders of those five statements:
 * six orders match (03124 03142 03412 30124 30142 30412: e before best and m, fy before best, fx last
 * or next to m), the others 4-6 bad. Batch 40's best was 98.1% (4 bad; initialised declarations).
 * The two prototypes above the tag: sc_ctrl.c declares func_00219AA0 only below this function and
 * func_001F8580 not at all - put them into the unit's declarations above func_00182810 (or move
 * the existing func_00219AA0 line up).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_00182810.c -f func_00182810
 * then delete nonmatching/sc_ctrl/func_00182810.c */
void func_001F8580(ScPt8 *p, f32 *x, f32 *y);
void func_00219AA0(int k, int on);
//@ func_00182810 0x182810
//== fix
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
        ScMapEnt *e;
        f32 fx;
        f32 fy;
        ScMapEnt *best;
        int i;
        int m;
        e = map->pt;
        fy = y;
        best = NULL;
        m = 0xF0;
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
