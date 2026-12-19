/* func_00115C60 - NON-MATCHING (batch 272): best 73.8% (22 bad, orig 61 / compiled 61 insns)
 * against staging/tu_00114ED0.c (a --variants file: the version below replaces the
 * function's placeholder there). The CD path builder: copies at most 0x5D characters of
 * the name, upper-cased, '/' -> '\\', leading '/' / '.' dropped, then
 * sprintf(out, "\\%s;1", buf). Diff class: registers - the original loads the character
 * into v1 and compares / passes `andi a0, v1, 0xFF` (a second value), keeps the "seen a
 * character" flag in a1, the counter i in s3 and the source pointer in s1 (an IV made from
 * the parameter: `in[i]` gives that, 72.1% -> 73.8%); ours loads straight into a0 and keeps
 * the flag in v1. The control flow and the stores are the original's.
 * Tried (8 runs + the full pragma sweep): pointer walk / `in[i]` / a `u8 c` or `char c`
 * local, a switch on the character in both case orders (57-63%), the 24 orders of the four
 * locals, toupper with a u8 parameter (68.3%).
 * Lead: the `andi` copy looks like a conversion of the character to another type before the
 * compares (an `int` / `char` parameter of an inline is-separator helper?).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00114ED0.c --variants staging/nonmatching/tu_00114ED0/func_00115C60.c --short
 */
//@ func_00115C60 0x115c60
//== best
void func_00115C60(char *out, u8 *in)
{
    char buf[0x60];
    int i;
    int n;
    int f;
    char *p;

    p = buf;
    n = 0;
    f = 0;
    for (i = 0; i < 0x5D; i++) {
        u8 c = in[i];

        if (c == 0) {
            buf[n] = c;
            break;
        }
        if (c == '/') {
            if (!f) {
                continue;
            }
            *p = '\\';
        } else if (c == '.') {
            if (!f) {
                continue;
            }
            *p = '.';
        } else {
            *p = func_00121310(c);
        }
        f = 1;
        p++;
        n++;
    }
done:
    func_00120820((u8 *)out, "\\%s;1", buf);
}
