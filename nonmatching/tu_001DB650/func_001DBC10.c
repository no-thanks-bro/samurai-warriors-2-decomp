/* func_001DBC10 - NON-MATCHING (batch 112; promoted in batch 113): 10 bad of 268 (97.4%), scheduling only.
 * The leader leaves its group; the members join the nearest group of the side (func_001DB650,
 * `left` places each) or a new group (func_001DCBA0), else they go home (func_001F5DC0).
 * Exact: the stack (left 0xDC, c 0xD8, c2 0xD4 - declared in that order), every register (the
 * member loop reuses `l`, the leader variable: its later web is coloured first, s1, as in the
 * original; a separate `TdbUnit *m` takes s2), the do-while member count (tdb_count), the
 * materialised `t != NULL` test (TdbBool), `idx == 0x1F9` then the range test as two arms.
 * Not exact (10 insns): the original forms the /44 magic as `lui v0; ori v1, v0` after `lw a1`
 * and puts `addiu v0, 0x1F9; nop` after the mult (ours: `lui v1; ori v1, v1` before), and has
 * one more dead nop after `beqz at` of the range test; the `||` form gives that branch shape
 * (beq to the shared arm) but one nop short (15 bad).
 * Tried (8 runs): ||, nested, range (>= && <=), switch (two case groups), an inline for the
 * test (value / if-return / r = 1 forms), an inline for idx; none moves the magic constant.
 * Batch 113: a --variants file against src/tu_001DB650.c (the unit's types are types.h's Unit88 /
 * Rec6C now; its helpers tdb_count / tdb_leave are above the INCLUDE_ASM line).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001DB650.c --variants nonmatching/tu_001DB650/func_001DBC10.c --short
 */

TdbGrp *func_001DCBA0(int first);
void func_001DD930(TdbGrp *g);

//@ func_001DBC10 0x1DBC10
//== best
void func_001DBC10(TdbUnit *u) {
    int left;
    TdbCell c;
    TdbCell c2;
    TdbGrp *g;
    TdbUnit *l;
    int side;
    int searched;
    u32 count;
    TdbUnit *p;
    u32 j;
    TdbGrp *best;
    u32 k;
    if (u->f10 == 0x70) {
        return;
    }
    g = TDB_GRP(u->f10);
    l = g->u[0];
    tdb_leave(g, u);
    side = u->f79;
    c.w = u->f40.w;
    searched = 0;
    if (u != l) {
        return;
    }
    count = tdb_count(g);
    best = func_001DB650(g, u, (u32 *)&left);
    for (k = 0; k < 13; k++) {
        l = g->u[k];
        if (!l) {
            continue;
        }
        tdb_leave(g, l);
        if (l->f7A == 3) {
            continue;
        }
        if (best) {
            TdbUnit *lead = best->u[0];
            TdbUnit *t;
            func_001C1E70(NULL, l, best);
            l->f00 = lead;
            func_001DBA80(best, 4, 0);
            l->f7A = 0;
            t = l->f18;
            {
                TdbBool has = t != NULL;
                if (has) {
                    func_001F4880(l, t, 0);
                    l->f18 = NULL;
                    l->f84 |= 0x10;
                }
            }
            func_001F6240(l, lead->f7B);
            left--;
            if (left <= 0) {
                best = func_001DB650(g, u, (u32 *)&left);
            }
        } else {
            int idx = (UBaseRec *)l->info - D_004C7850[0];
            int need = 0;
            if (idx == 0x1F9) {
                need = 1;
            } else if ((u32)(idx - 0x1FA) < 4) {
                need = 1;
            } else if (count >= 5 - D_004E2F94[0] / 2) {
                need = 1;
            } else if (!searched) {

                searched = 1;
                for (p = TDB_UNITS, j = 0; j < 0x184; j++, p++) {
                    if (tdb_unit_ok(p) && side == p->f79 && (p->flags & 0x800)) {
                        c2.w = p->f40.w;
                        if (func_0018C8C0((u8 *)&c2, (u8 *)&c) < 2) {
                            need = 1;
                            break;
                        }
                    }
                }
            }
            if (need) {
                best = func_001DCBA0(0);
                if (!best) {
                    func_001F5DC0(l);
                    continue;
                }
                func_001DD930(best);
                l->f7C = 5;
                l->flags |= 0x1000;
                func_001C1E70(NULL, l, best);
                l->f04 = NULL;
                l->flags &= ~8;
                l->f00 = NULL;
                func_001F6240(l, 0);
                left = 7;
            } else {
                func_001F5DC0(l);
            }
        }
    }
    g->flags = 0;
}
