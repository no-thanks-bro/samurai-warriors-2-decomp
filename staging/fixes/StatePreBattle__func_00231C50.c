/* Fix file, batch 96 (study: which value gets which s-register).
   func_00231C50 (0x231C50, 0x410) -- NOT A MATCH, an improvement only: 96.2% (was 92.7%, 23 bad,
   in the parked attempt nonmatching/StatePreBattle/func_00231C50.c of batch 72).
   What changed (batch 96's web rule): the order loop's second counter is j instead of n
   (`for (i = 0, j = 1; i < 11 && j < 11; i++) { if (i != k) order[j++] = i; }`), so the 11-key
   clear loop is j's LATER web: numbered after the loop's compiler-made pointer IV and coloured
   first, it takes t2 and the IV t3, as in the original (residual (1) of batch 72 gone, and the
   t3 / t4 swap of the first unrolled `s[k + 1] += v` with it). n stays the count.
   Left: residual (2) of batch 72 -- the copy-back loop computes `&gc->fC4` before the loop
   guard (original: after the guard, in t0, with sel & 0xFF in t1; ours ps in t1, sel in t0).
   Batch 96 also tried (3 runs): all 12 pairs of the order loop's and the key loop's counter
   (j / j is the only gain; n / j is batch 72's); ps at the top of the copy-back loop body
   (95.8%) or inside the if (93.1%); ps declared at the top of the function (`u8 *ps;` or
   `u8 *ps = &gc->fC4; u8 sel = *ps;`: no change); the 8-loop's counter j / m / n (no change).
   (q1, 1 run with this file's check) the copy-back as a guarded do-while that sets ps after the
   guard, as in batch 96's miniature of this loop (scratch, function q1: there it gives the
   original's preheader exactly) --
        `if (n > 0) { int s = sel; u8 *ps = &gc->fC4; i = 0;
         do { if (s == rec[i].idx) *ps = i; gc->f2C[i] = rec[i].it; } while (++i < n); }`
   -- 96.2% too (13 bad): the copy-back's colours are now the original's (`andi t1,s6,0xFF`,
   `addiu t0,s5,0xC4`, both after the `blez`), but the `daddu t3` leaves the delay slot (a nop
   there, the nop after `sb t3,0(t0)` gone) and the t3 / t4 swap of the first unrolled
   `s[k + 1] += v` comes back. Next ideas: q1 with `sel` itself instead of `int s` (s is a new
   real web, numbered last, which may be what moves the 8-loop's temps); the same loop as
   `i = 0; if (i < n) do ... while (++i < n);`.
   Checked against src/StatePreBattle.c (commit 93ef307, INCLUDE_ASM line) with batch 96's
   snapshot of include/, and against the live src/StatePreBattle.c / include/ at the end of
   batch 96:
     tools/dk.sh python3 tools/mwcc_try.py src/StatePreBattle.c --variants staging/fixes/StatePreBattle__func_00231C50.c
     -> fix  diff  11 bad  comp 260  96.2%
   (--diff: every bad line is in the copy-back loop's preheader -- `addiu t1,s5,0xC4` before the
   `blez`, where the original has `addiu t0,s5,0xC4` after `andi t1,s6,0xFF` -- and the two uses
   of those registers; everything above it is exact.)
   Use: replace the `//== best` function of nonmatching/StatePreBattle/func_00231C50.c with this
   one (and its header's numbers); the function stays parked. The head's SPB_N macro is the
   parked file's. */
#define SPB_N(p) (((SpbBss *)D_00598480)->pl[p].n)
//@ func_00231C50 0x231c50
//== fix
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
