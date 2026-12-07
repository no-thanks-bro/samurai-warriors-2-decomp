/* Fix file, batch 120 (study: swapped register pairs where a parameter is coloured first).
   func_001DD0D0 (0x1DD0D0, 0x2B0) -- MATCH. Replaces the parked attempt
   nonmatching/tu_001DB650/func_001DD0D0.c (batch 112: 82.9%, 29 bad: g / l in s3 / s2 and
   n / sum in s1 / s0, the original n s3, sum s2, g s1, l s0).
   The one change: the loop counter `i` (and the member pointer `t`, now at function scope)
   are declared BEFORE `n` and `sum`. Any order with `i` before `n / sum` matches (a 120-order
   permutation of n+sum / mode / i / t / ok in a miniature: exactly the orders with i before
   n / sum give 0 bad; the place of mode, t and ok does not matter).
   Why (docs/notes/batch120.md, "The rule"): MWCC's allocator removes values from the
   interference graph in number order and defers a value whose degree is still too high when
   it is reached; a deferred value is coloured before all the others and gets the lowest free
   register. The parameters (numbered first) are deferred in both versions; n / sum are
   deferred only when they are numbered before i - numbered after it, i is already removed when
   they are reached, their degree drops under the limit and they keep the high registers.
   Checked against src/tu_001DB650.c (commit 7cf6de6, INCLUDE_ASM line) with a snapshot of
   include/ and again with the live include/:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_001DB650.c --variants staging/fixes/tu_001DB650__func_001DD0D0.c
     -> fix  MATCH  0 bad  comp 170  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/tu_001DB650.c staging/fixes/tu_001DB650__func_001DD0D0.c fix
   (the //@ tag goes above the definition; drop the INCLUDE_ASM line, its PARKED comment and the
   prototype line below it), delete this file and nonmatching/tu_001DB650/func_001DD0D0.c,
   check with --data. */
//@ func_001DD0D0 0x1DD0D0
//== fix
void func_001DD0D0(TdbGrp *g, TdbUnit *l) {
    u16 m[3];
    u32 i;
    TdbUnit *t;
    u32 mode = D_004E2F70[0] & 0xC;
    int ok;
    int n = 0;
    int sum = 0;
    for (i = 0; i < 5; i++) {
        t = g->f34[i];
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
