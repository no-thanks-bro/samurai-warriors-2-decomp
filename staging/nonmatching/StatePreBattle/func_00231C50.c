/* func_00231C50 (0x231C50, 0x410) -- PARKED, batch 72: best 92.7% (23 bad, comp 260 vs orig 260).
   Sorts player p's item list (GameChara.f2C[0..n-1], n = the record list count of D_00598B1C[p])
   by eleven keys per item (s[k] first, then the others; func_00231BD0 compares), and keeps the
   selected item's index (GameChara.fC4).
   Re-run (in staging: put the `//== best` function below in place of the placeholder in a scratch
   copy of staging/StatePreBattle.c as a `//@ func_00231C50 0x231c50` tagged definition, then
   --variants against that copy - checked so, 92.7%; after the promotion against the INCLUDE_ASM
   line of src/StatePreBattle.c):
     tools/dk.sh python3 tools/mwcc_try.py src/StatePreBattle.c --variants nonmatching/StatePreBattle/func_00231C50.c --short
   Structure, frame, stack layout and all loads / stores are exact. Left (register colouring
   only): (1) the 11-key clear loop's counter and its pointer IV are swapped (orig j = t2, ptr = t3;
   ours j = t3, ptr = t2), which also swaps t3 / t4 in the first unrolled `s[k + 1] += v` copy;
   (2) the copy-back loop computes `&gc->fC4` before the loop guard (orig: after the guard, in t0,
   with sel & 0xFF in t1; ours ps in t1, sel in t0).
   What made it this close: every read of the count through the cast view of the unit's first
   .bss object (`SPB_N(p)` = `((SpbBss *)D_00598480)->pl[p].n`: MWCC keeps the address in s2 and
   re-reads it after each loop - a `u8 *pn` pointer gives one load CSE'd across the loops, 52.7%);
   `u8 sel`; a block-local `u8 *ps = &gc->fC4;` before the copy-back loop (gc's register then
   becomes the loop's IV, as in the original).
   Tried (12 runs): the order-loop test `i < 11` / `i <= 10`; `int sel` / `(u8)sel`; record loop
   through `SpbRec *r` / `rec[i]` / a pointer IV; the key loop as `j <= 10`, `j != 3` first, an
   `int *q` pointer, a switch, `s[3]` constant, a separate counter (n / m / k); all 24 orders of
   the scalar declarations; `ps` at the top of the loop body or inside the if. Ideas left: the
   declaration order of rec / t / order / gc (stack layout fixes rec > t > order, but the scalar
   web colouring may follow gc / sel), the key loop with the table value read before the loop. */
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
    for (i = 0, n = 1; i < 11 && n < 11; i++) {
        if (i != k) {
            order[n++] = i;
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
