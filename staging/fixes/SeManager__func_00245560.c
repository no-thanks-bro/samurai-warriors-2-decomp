/* Fix file, batch 96 (study: which value gets which s-register).
   func_00245560 (0x245560, 0x1B0) -- MATCH. Replaces the parked attempt
   nonmatching/SeManager/func_00245560.c (batch 4: 87.7%, 13 bad: the unit counter k in t0 and
   the voice bank b in a3 where the original has k a3 / b t0, and the list base
   `addiu t1,sp,0x40` one slot late).
   Found by batch 96's scan of the parked files for register-only diffs.
   What made it match (batch 96's web rule):
   - ONE counter k for all three loops (the parked attempt had i for the first and last loop):
     the unit loop is k's later web, numbered after every other value and coloured first, so it
     takes the lower register (a3) and b moves to t0 -- alone this gives 99.1% (2 bad, only the
     addiu slot);
   - the write pointer is set in the unit loop's for-init (`w = list` between p and k) instead
     of a statement before the loop: the order of the for-init decides the slot of that addiu.
   Checked against the parked standalone file with batch 96's snapshot of include/, and against
   the live src/SeManager.c (commit 23cc92a, INCLUDE_ASM line; voice_bank and SE_NUM_BANKS are
   defined above it) / include/ at the end of batch 96:
     tools/dk.sh python3 tools/mwcc_try.py src/SeManager.c --variants staging/fixes/SeManager__func_00245560.c
     -> fix  MATCH  0 bad  comp 106  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/SeManager.c staging/fixes/SeManager__func_00245560.c fix,
   then delete this file, nonmatching/SeManager/func_00245560.c and its name in the comment at
   the top of src/SeManager.c. No new data, no new declarations. */
//@ func_00245560 0x245560
//== fix
void func_00245560(void) {
    int list[15];
    int c;
    int b;
    u32 j;
    u32 n;
    Unit88 *p;
    int *w;
    u32 k;
    for (k = 0; k < 15; k++) {
        list[k] = 0x2B;
    }
    n = 0;
    for (p = &D_004E5BE0.unit[4], w = list, k = 4; k < 0x184; k++, p++) {
        if ((p->flags & 1) && (p->flags & 0x400)) {
            c = p->info->chara;
            b = voice_bank(c);
            if (b != SE_NUM_BANKS && (b < 0x3F || b > 0x49)) {
                for (j = 0; j < n; j++) {
                    if (c == list[j]) {
                        break;
                    }
                }
                if (j >= n) {
                    if (n >= 15) {
                        break;
                    }
                    *w++ = c;
                    n++;
                }
            }
        }
    }
    for (k = 0; k < n; k++) {
        b = voice_bank(list[k]);
        if (b != SE_NUM_BANKS) {
            func_00244AD0(b, 1);
        }
    }
}
