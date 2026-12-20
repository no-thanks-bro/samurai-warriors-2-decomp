/* func_00231C50 (0x231C50, 0x410) -- PARKED, best 96.5% (10 bad, comp 260 vs orig 260; batch 97,
   `//== best`); `//== b96` = batch 96's fix file, 96.2% (11 bad); batch 72's attempt was 92.7%.
   Sorts player p's item list (GameChara.f2C[0..n-1], n = the record list count of D_00598B1C[p])
   by eleven keys per item (s[k] first, then the others; func_00231BD0 compares), and keeps the
   selected item's index (GameChara.fC4).
   Re-run:
     tools/dk.sh python3 tools/mwcc_try.py src/StatePreBattle.c --variants nonmatching/StatePreBattle/func_00231C50.c --short
   Structure, frame, stack layout and all loads / stores are exact. Batch 96 (register numbering
   rule, docs/notes/batch96.md): the order loop's second counter is j instead of n
   (`for (i = 0, j = 1; i < 11 && j < 11; i++) { if (i != k) order[j++] = i; }`), so the 11-key
   clear loop is j's LATER web: numbered after the loop's pointer IV and coloured first, it takes
   t2 and the IV t3 as in the original (batch 72's residual (1), and the t3 / t4 swap of the first
   unrolled `s[k + 1] += v` with it).
   Left (register colouring only, all 11 bad lines): the copy-back loop computes `&gc->fC4`
   before the loop guard (orig: after the guard, in t0, with sel & 0xFF in t1; ours ps in t1, sel
   in t0). Batch 96 tried: all 12 pairs of the order loop's and the key loop's counter; ps at the
   top of the copy-back loop body (95.8%) or inside the if (93.1%); ps declared at the top; the
   8-loop's counter j / m / n; the copy-back as a guarded do-while with a new `int s = sel`
   (96.2%, 13 bad: the copy-back colours become the original's, but the `daddu t3` leaves the
   `blez` delay slot and the t3 / t4 swap comes back).
   Batch 97 (1 run, 6 forms of the copy-back): `i = 0; if (i < n) { u8 *ps = &gc->fC4; do {...}
   while (++i < n); }` = 96.5% (10 bad, `//== best`): the preheader ORDER is now the original's
   (`andi` after the guard, then `addiu`), but its two registers are swapped (ours andi t0 / ps
   t1, original andi t1 / ps t0), and the t3 / t4 swap of the first unrolled `s[k + 1] += v`
   (0x231DD8-0x231DF0) is back (5 of the 10 bad). The do-while with `sel` itself (no `int s`):
   95.8%; `for (ps = &gc->fC4, i = 0; ...)`: 96.2%. Next idea (batch 96's rule): ps must be
   numbered after the compiler's andi -> make it a LATER web of a pointer variable used earlier
   (`u8 *ps = &gc->fC4; u8 sel = *ps;` at the top, `ps = &gc->fC4;` again before the do-while).
   What made batch 72's version close: every read of the count through the cast view of the
   unit's first .bss object (`SPB_N(p)` = `((SpbBss *)D_00598480)->pl[p].n`: MWCC keeps the
   address in s2 and re-reads it after each loop - a `u8 *pn` pointer gives one load CSE'd across
   the loops, 52.7%); `u8 sel`; a block-local `u8 *ps = &gc->fC4;` before the copy-back loop
   (gc's register then becomes the loop's IV, as in the original).
   Tried in batch 72 (12 runs): the order-loop test `i < 11` / `i <= 10`; `int sel` / `(u8)sel`;
   record loop through `SpbRec *r` / `rec[i]` / a pointer IV; the key loop as `j <= 10`, `j != 3`
   first, an `int *q` pointer, a switch, `s[3]` constant, a separate counter (n / m / k); all 24
   orders of the scalar declarations.
   Batch 290 Part D: unchanged with the static same-unit callee(s) made global - not linkage. */
#define SPB_N(p) (((SpbBss *)D_00598480)->pl[p].n)
//@ func_00231C50 0x231c50
//== best
void func_00231C50(int p, int k)
{
    SpbRec rec[8];
    SpbRec t;
    int order[11];
    SpbChara *gc = &SPGS->chara[SPGS->pl[p].chara];
    u8 sel = gc->fC4;
    int i;
    int j;
    int n;

    order[0] = k;
    for (i = 0, j = 1; i < 11 && j < 11; i++) {
        if (i != k) {
            order[j++] = i;
        }
    }
    for (i = 0; i < SPB_N(p); i++) {
        rec[i].idx = i;
        rec[i].it = gc->f2C[i];
        for (j = 0; j < 11; j++) {
            if (j == 3) {
                rec[i].s[j] = (D_00378680 + rec[i].it.id)[0x1B18];
            } else {
                rec[i].s[j] = 0;
            }
        }
        rec[i].s[0] = (u8)(rec[i].it.id % 4);
        for (j = 0; j < 8; j++) {
            rec[i].s[rec[i].it.k[j] + 1] += rec[i].it.v[j];
        }
    }
    for (i = 1; i < SPB_N(p); i++) {
        t = rec[i];
        for (j = i - 1; j >= 0 && func_00231BD0(&rec[j], &t, order, 0); j--) {
            rec[j + 1] = rec[j];
        }
        rec[j + 1] = t;
    }
    n = SPB_N(p);
    i = 0;
    if (i < n) {
        u8 *ps = &gc->fC4;
        do {
            if (sel == rec[i].idx) {
                *ps = i;
            }
            gc->f2C[i] = rec[i].it;
        } while (++i < n);
    }
}
//== b96
void func_00231C50(int p, int k)
{
    SpbRec rec[8];
    SpbRec t;
    int order[11];
    SpbChara *gc = &SPGS->chara[SPGS->pl[p].chara];
    u8 sel = gc->fC4;
    int i;
    int j;
    int n;

    order[0] = k;
    for (i = 0, j = 1; i < 11 && j < 11; i++) {
        if (i != k) {
            order[j++] = i;
        }
    }
    for (i = 0; i < SPB_N(p); i++) {
        rec[i].idx = i;
        rec[i].it = gc->f2C[i];
        for (j = 0; j < 11; j++) {
            if (j == 3) {
                rec[i].s[j] = (D_00378680 + rec[i].it.id)[0x1B18];
            } else {
                rec[i].s[j] = 0;
            }
        }
        rec[i].s[0] = (u8)(rec[i].it.id % 4);
        for (j = 0; j < 8; j++) {
            rec[i].s[rec[i].it.k[j] + 1] += rec[i].it.v[j];
        }
    }
    for (i = 1; i < SPB_N(p); i++) {
        t = rec[i];
        for (j = i - 1; j >= 0 && func_00231BD0(&rec[j], &t, order, 0); j--) {
            rec[j + 1] = rec[j];
        }
        rec[j + 1] = t;
    }
    n = SPB_N(p);
    {
        u8 *ps = &gc->fC4;
        for (i = 0; i < n; i++) {
            if (sel == rec[i].idx) {
                *ps = i;
            }
            gc->f2C[i] = rec[i].it;
        }
    }
}
