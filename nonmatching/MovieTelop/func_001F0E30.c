/* 2026-11-28 batch 42 (reread model, 4 runs): 90.6% -> 96.2% (11 bad, 234/234). The parse-loop
 * reload is solved: the loop test `while (*str)` and the body's `c = *str` have nothing between
 * them on the back edge, so only a volatile read gives the original's second lbu: written
 * `c = *(volatile u8 *)str;` (22 bad). The header words are stored through their own labels
 * D_00582DA0 / D_00582DA4 (not D_00582B90.f210 / f214), and `str = buf + D_00582DDC[0];` comes
 * AFTER those two stores (11 bad; str first in the declarations: 22-24 bad). Left: buf / DD8 in
 * t3 / t1 instead of t1 / t3 in the prologue (GPR colouring: a buf local, operand order and
 * declaration order changed nothing), and the cnt[0] / cnt[1] = 0 pair (the original: lui v0;
 * sb DC0; lui v0; sb DC1 in that order; ours interleaves them; separate D_00582DC0 / DC1 labels,
 * chained `=` in either order, members, and a 2-pass loop all give the same).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/MovieTelop.c --variants nonmatching/MovieTelop/func_001F0E30.c --short
 * (this file is a --variants file: the text before //== is shared, the body replaces the
 * INCLUDE_ASM line of src/MovieTelop.c). The batch-7 whole-unit copy this file used to be is
 * in git history.
 */
/* func_001F0E30 - NON-MATCHING (MovieTelop.c, batch 5, promoted in batch 7).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/MovieTelop/func_001F0E30.c --diff
 * Current score (batch 7, with the real-build headers): 25 bad, orig 234 / comp 234, 90.6%.
 * Residual pattern: prologue order / lui sharing / loop-test reload (none of the 7 known patterns).
 */
/* PARKED func_001F0E30 (0x3B0): 25 bad of 234 (90.6%), 4 runs. Residuals: (1) prologue
   order/registers (the original computes `DD8 & ~3` into t0 from t3 before loading DDC);
   (2) cnt[0] = cnt[1] = 0 use two luis in the original (named D_00582DC0/D_00582DC1, i.e.
   probably separate accesses MWCC did not merge), one here; (3) the parse loop reloads
   `lbu t3,0(t1)` at the top in the original, MWCC here reuses the loop-test load (andi).
   Parser for "[text:ruby]" groups and SJIS lead bytes (0x80-0x9F, 0xE0-0xEF, 0xFA-0xFC skip 2,
   0xF0 = 2-byte escape). Found: `>= N && <= M` spelling of the SJIS ranges (35 -> 25 bad). */
/* (batch 67: the two lines above were lost in batch 42, which left this comment open and the
   whole function commented out - tools/check_parked.sh found it.) */
extern u8 D_00582DC0[];
extern u8 D_00582DC1[];
extern int D_00582DA0[];
extern int D_00582DA4[];
//@ func_001F0E30 0x1F0E30
//== best
void func_001F0E30(void)
{
    int len = 1;
    int *hdr = (int *)((u8 *)D_0039C5EC + (D_00582DD8[0] & ~3));
    u8 *str;
    u8 *q;
    int i;
    int j;
    u8 line;
    u8 c;
    u8 *pc;

    D_00582DA0[0] = hdr[0];
    D_00582DA4[0] = hdr[1];
    str = (u8 *)D_0039C5EC + D_00582DDC[0];
    D_00582DD8[0] += 8;
    for (q = str; *q; q++) {
        len++;
    }
    D_00582DDC[0] += len;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 22; j++) {
            D_00582B90.e[i][j].text = NULL;
            D_00582B90.e[i][j].ruby = NULL;
        }
    }
    D_00582DC0[0] = 0;
    D_00582DC1[0] = 0;
    line = 0;
    if (*str != '[') {
        D_00582B90.e[0][0].text = str;
        D_00582DC0[0]++;
    }
    while (*str) {
        c = *(volatile u8 *)str;
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || (c >= 0xFA && c <= 0xFC)) {
            str += 2;
        } else if (c == 0xF0) {
            str += 2;
        } else if (c == '[') {
            *str++ = 0;
            D_00582B90.e[line][D_00582B90.cnt[line]].text = str;
        } else if (c == ':') {
            *str++ = 0;
            D_00582B90.e[line][D_00582B90.cnt[line]].ruby = str;
        } else if (c == ']') {
            *str++ = 0;
            pc = &D_00582B90.cnt[line];
            (*pc)++;
            if (*str != '[' && *str != ']' && *str != 0 && *str != 0x0A) {
                D_00582B90.e[line][*pc].text = str;
                (*pc)++;
            }
        } else if (c == 0x0A) {
            *str++ = 0;
            line++;
            if (*str != '[' && *str != ']' && *str != 0 && *str != 0x0A) {
                D_00582B90.e[line][D_00582B90.cnt[line]].text = str;
                D_00582B90.cnt[line]++;
            }
        } else {
            str++;
        }
    }
    func_001F1540();
    D_00582DD4[0]++;
}
