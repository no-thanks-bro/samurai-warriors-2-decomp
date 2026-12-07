/* func_00210120 - NON-MATCHING (batch 126, harness): 9 bad of 63 (85.9%), 64 insns.
 * Class: which pointer survives the call to func_0020F9B0. The original loads the leader
 * character once (a1 = T20A_E(u->f14)->f14), copies its f90 to pos, and keeps rot = c + 0x50
 * in s1 (lwc1 f12, 4(s1) after the call). With a Chara *c local MWCC keeps c in s1 and
 * folds rot->y to 0x54(s1) (82.5%); writing rot from the full expression (this version)
 * keeps rot in s1 but computes it before the f90 address and adds one instruction.
 * What helped: nested ifs with one return 0 at the end (the original's early exits all
 * branch to the shared return 0), 68.7% -> 82.5%.
 * Tried (5 runs): c / t (entry) / rot locals in all declaration orders, rot before or after
 * the copy, rot as (u8 *)c + 0x50, an inline wrapper taking rot, the copy and rot both
 * through T20A_E (the copy-first form reloads f14: 49%).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0020ABD0.c --variants staging/nonmatching/tu_0020ABD0/func_00210120.c --short
 */
//@ func_00210120 0x210120
//== best
int func_00210120(T20AE *e) {
    T20AU *u;
    Chara *c;
    QVec *rot;
    QVec pos;
    T20AE *t;
    if (!(e->fB8 & 0xC5EC)) {
        u = e->f10;
        if (!(u->flags & 0x4000000)) {
            if (u->f7A == 0 || u->f7A == 1 || (u->f7A == 2 && e->f7C == 3)) {
                rot = &T20A_E(u->f14)->f14->f50;
                vu0CopyVector(&pos, &T20A_E(u->f14)->f14->f90);
                func_0020FE90(e, &pos, !(func_0020F9B0(e) != 0), rot->y);
                func_0020FB30(e, &pos);
                e->fBC |= 4;
                return 1;
            }
        }
    }
    return 0;
}
