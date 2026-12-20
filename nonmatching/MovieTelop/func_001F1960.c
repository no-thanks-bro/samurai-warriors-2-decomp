/* 2026-11-28 batch 42 (reread model, 3 runs): 88 bad / 239 insns -> 83 bad / 243 insns (66.7%;
 * the old 67.5% had 4 instructions missing). The re-reads are all reproduced now:
 *  - the header words: each L->f210 / f214 / x0 store is a store through a pointer, which kills
 *    the loads of struct members and scalars (so D_0039C5E8, a gp scalar, is reloaded already)
 *    but never of the incomplete arrays D_00582B78[] / D_00582B7C[]. Written here as a second
 *    symbol for the second read (D_00582B74[1] = B78, D_00582B78[1] = B7C: R1, no declaration
 *    change). The model's own form, the 0x582B70 reader block as one struct (n, f4, f8, fC,
 *    f10) with every access a member, gives exactly the same code (tried with a stand-in
 *    symbol; converting the unit would touch func_001F1870 / func_001F1D30).
 *  - the parse loop: `c = *(volatile u8 *)str;` (nothing between the loop test and the read).
 *  - `int len;` declared before `int found;` puts found / len in v0 / v1 (101 -> 83 bad).
 * Left (83 bad, all in the found part): GPR colouring - str in a2 instead of a1 (the addu
 * str = D_0039C5E8 + B80 takes the pointer operand's register), and with it the parse loop's
 * constants (0x3A / 0x5D / 0xA / 0xF0 / 0x5B in v0 / t2 / t1 / a3 / v1, c in t0). Declaration
 * order of str / q / c and `str = buf; str += B80;` change nothing. The volatile read alone,
 * without the header reloads, is worse (127 bad): judge it on the 243-insn form only.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/MovieTelop.c --variants nonmatching/MovieTelop/func_001F1960.c --short
 * (a --variants file: the body replaces the INCLUDE_ASM line of src/MovieTelop.c). The
 * batch-7 whole-unit copy this file used to be is in git history.
 * Batch 290 Part D: unchanged with the static same-unit callee(s) made global - not linkage.
 */
/* func_001F1960 - NON-MATCHING (MovieTelop.c, batch 7).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/MovieTelop/func_001F1960.c --diff
 * Score: 88 bad, orig 243 / comp 239, 67.5% (2 harness runs, 5 variants).
 * Residual pattern: the same parse-loop shape as the parked func_001F0E30 (the original
 * reloads `lbu t0,0(a1)` at the top of the "[text:ruby]" loop, MWCC reuses the loop-test
 * load); also the header words D_00582B78 / D_00582B7C are read twice in the original
 * (separate luis, reload after the store to L->f210) but once here, and found/k sit in
 * v0/t1 vs v1/t1. Parked at first sight per the batch-7 rule (same residual as 0x1F0E30).
 * Tried: while / guarded do-while / for(;;) break loops, "+ 4" header reads, decl order.
 * Structure [V]: clear e[2][22] text/ruby; scan the language list at D_0039C5E8+B74 up to
 * ',' (found = a byte equals D_004E2DC4[0], k = bytes + 1, B74 += k); copy the 4 header
 * words (B78, B7C) into f210/f214/x0/y0; string at B80 (B80 += strlen + 1); if found, parse
 * "[text:ruby]" groups of line 0, a '
' starts line 1 (one text) and ends the parse;
 * f234 = 0; func_001F16D0(L); B78 += 8; B7C += 8. */
//@ func_001F1960 0x1F1960
//== best
void func_001F1960(TelopLayout *L)
{
    int i;
    int j;
    u8 *p;
    int len;
    int found;
    u8 k;
    u8 *str;
    u8 *q;
    u8 c;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 22; j++) {
            L->e[i][j].text = NULL;
            L->e[i][j].ruby = NULL;
        }
    }
    p = (u8 *)D_0039C5E8 + D_00582B74[0];
    k = 1;
    found = 0;
    for (; *p != ','; p++, k++) {
        if (*p == D_004E2DC4[0]) {
            found = 1;
        }
    }
    D_00582B74[0] += k;
    L->f210 = ((int *)((u8 *)D_0039C5E8 + D_00582B78[0]))[0];
    L->f214 = ((int *)((u8 *)D_0039C5E8 + D_00582B74[1]))[1];
    L->x0 = ((int *)((u8 *)D_0039C5E8 + D_00582B7C[0]))[0];
    L->y0 = ((int *)((u8 *)D_0039C5E8 + D_00582B78[1]))[1];
    str = (u8 *)D_0039C5E8 + D_00582B80[0];
    len = 1;
    for (q = str; *q; q++) {
        len++;
    }
    D_00582B80[0] += len;
    if (found) {
        L->cnt[0] = 0;
        L->cnt[1] = 0;
        if (*str != '[') {
            L->e[0][0].text = str;
            L->cnt[0]++;
        }
        while (*str) {
            c = *(volatile u8 *)str;
            if (c == '[') {
                *str++ = 0;
                L->e[0][L->cnt[0]].text = str;
            } else if (c == ':') {
                *str++ = 0;
                L->e[0][L->cnt[0]].ruby = str;
            } else if (c == ']') {
                *str++ = 0;
                L->cnt[0]++;
                if (*str != '[' && *str != ']' && *str != 0 && *str != 0x0A) {
                    L->e[0][L->cnt[0]].text = str;
                    L->cnt[0]++;
                }
            } else if (c == 0x0A) {
                *str++ = 0;
                if (*str != '[' && *str != ']' && *str != 0 && *str != 0x0A) {
                    L->e[1][L->cnt[1]].text = str;
                    L->cnt[1]++;
                }
                break;
            } else if ((c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xF0) || (c >= 0xFA && c < 0xFD)) {
                str += 2;
            } else if (c == 0xF0) {
                str += 2;
            } else {
                str++;
            }
        }
    }
    L->f234 = 0;
    func_001F16D0(L);
    D_00582B78[0] += 8;
    D_00582B7C[0] += 8;
}
