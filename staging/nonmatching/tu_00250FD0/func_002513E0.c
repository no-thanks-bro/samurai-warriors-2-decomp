/* func_002513E0 (0x2513E0, 0x180, tu_00250FD0) - PARKED, batch 166. 61.7% (43 bad, 92 / 94).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_002513E0.c
 * The slot search and the copy for split screen are the original's; the original has two
 * more instructions: it reloads D_004E2F70 for the split-screen test after the slot stores
 * and keeps n, best and j in other registers (t1 / t2 / t3, here t5 / t1 / t2 or with this
 * declaration order closer). `if (i >= n)` vs `n <= i`, four declaration orders tried.
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_002513E0 0x2513E0
//== best
void func_002513E0(int ch, int kind, int lv) {
    T250St *const s = &D_005833E8;
    int best;
    int j;
    int i;
    int n;
    n = 10;
    if (D_004E2F70[0] & 2) {
        n = 5;
    }
    if (s->f53 == 1) {
        return;
    }
    for (i = 0; i < n; i++) {
        if (s->chara[i] == 0xFF) {
            break;
        }
    }
    if (n <= i) {
        best = 0;
        i = 0;
        for (j = 0; j < n; j++) {
            if (best < s->time[j]) {
                best = s->time[j];
                i = j;
            }
        }
    }
    if (i < n) {
        s->chara[i] = ch;
        s->kind[i] = kind;
        s->time[i] = 0;
        s->lv[i] = lv;
        if (D_004E2F70[0] & 2) {
            s->time[i + 5] = s->time[i];
            s->kind[i + 5] = s->kind[i];
            s->lv[i + 5] = s->lv[i];
            s->chara[i + 5] = s->chara[i];
        }
        if (kind == 0x1C) {
            s->f53 = 1;
            for (j = 0; j < 10; j++) {
                if (s->kind[j] != 0x1C && s->time[j] == 0) {
                    s->chara[j] = 0xFF;
                    s->kind[j] = 0x1D;
                    s->lv[j] = 6;
                }
            }
        }
    }
}
