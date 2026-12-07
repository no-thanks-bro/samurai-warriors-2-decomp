/* func_001DD0D0 - NON-MATCHING (batch 112; promoted in batch 113): 29 bad of 170 (82.9%), register colour only.
 * Sums the strength of the five groups a group fights (f34[]), sets/clears the attack flag 2 and
 * sends the messages 7 / 8. Every instruction matches except four s-registers: the original has
 * n s3, sum s2, g s1, l s0 (the zeros first in the prologue), ours g s3, l s2, n s1, sum s0 -
 * the parameters coloured first against the numbering rule (batch 96 "Open").
 * Tried (5 runs): local copies of g / l, decl orders and types of n / sum / mode / ok,
 * `register`, an inline for sum / n (value and parameter orders); the compare forms
 * (`power + 200 <= sum / n`, `l->f74 > 1`, `power + 300 > sum / n`) took it from 75.9%.
 * Batch 113: a --variants file against src/tu_001DB650.c (the unit's types are types.h's Unit88 /
 * Rec6C now; its helper tdb_power is above the INCLUDE_ASM line).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001DB650.c --variants nonmatching/tu_001DB650/func_001DD0D0.c --short
 */

//@ func_001DD0D0 0x1DD0D0
//== best
void func_001DD0D0(TdbGrp *g, TdbUnit *l) {
    u16 m[3];
    int n = 0;
    int sum = 0;
    u32 mode = D_004E2F70[0] & 0xC;
    int ok;
    u32 i;
    for (i = 0; i < 5; i++) {
        TdbUnit *t = g->f34[i];
        if (t) {
            n++;
            if (t->f10 < 0x70) {
                sum += tdb_power(TDB_GRP(t->f10), mode);
            } else {
                sum += 100;
            }
        }
    }
    ok = 0;
    if (n > 0 && l->f74 < 3) {
        ok = 1;
    } else if (n >= 5) {
        if (tdb_power(g, mode) + 200 <= sum / n) {
            ok = 1;
        }
    }
    if (!ok) {
        g->flags &= ~2;
        return;
    }
    g->flags |= 2;
    g->f50 = 0x1C20;
    if (l->flags & 0x20000) {
        return;
    }
    m[0] = 7;
    m[1] = l - TDB_UNITS;
    if (l->flags & 0x200) {
        m[2] = 1;
    } else {
        m[2] = 0;
    }
    func_002484A0(m, 3, 0);
    if (l->flags & 0x400) {
        if (l->f74 > 1) {
            if (tdb_power(g, D_004E2F70[0] & 0xC) + 300 > sum / n) {
                return;
            }
        }
        m[0] = 8;
        func_002484A0(m, 3, 1);
    }
}
