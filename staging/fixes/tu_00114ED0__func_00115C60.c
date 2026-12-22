/* What it is: writes the CD path of a file name to out: "\\NAME;1", in upper case, '/' as '\\',
 * a '/' or '.' before the first other character dropped.
 * func_00115C60 (tu_00114ED0, 0x100): MATCH (was 73.8%), batch 332 Part E. What made it match: the
 * character as an int, tested for 0, then copied into a u8 for the compares and the call; the
 * source walked by a pointer copied from a const copy of the parameter; the locals declared in the
 * order of the original's registers (i, n, q, f, p).
 *
 * Edits outside the function (its literal is the unit's first .rodata; with it "cdrom0:" of
 * func_00115E80 comes from C too), before the fix file goes in:
 *   config/units.csv, rodata range:  tu_00114ED0,c,0x114ED0-0x118010,0x374840-0x374850,,
 *   sed -i -e '/^\/\* \.rodata: "cdrom0:"/,/^extern const char D_00374848\[\];$/d' \
 *          -e 's/func_00120C98(buf, D_00374848);/func_00120C98(buf, "cdrom0:");/' src/tu_00114ED0.c
 * Fallback without the data range: `extern const char D_00374840[];` in place of the literal.
 */
//@ func_00115C60 0x115c60
//== fix
void func_00115C60(char *out, u8 *in)
{
    u8 *const src = in;
    char buf[0x60];
    int i;
    int n;
    u8 *q;
    int f;
    char *p;

    i = 0;
    n = 0;
    q = src;
    f = 0;
    p = buf;
    for (; i < 0x5D; i++, q++) {
        int c = *q;
        u8 d;

        if (c == 0) {
            buf[n] = c;
            break;
        }
        d = c;
        if (d == '/') {
            if (!f) {
                continue;
            }
            *p = '\\';
        } else if (d == '.') {
            if (!f) {
                continue;
            }
            *p = '.';
        } else {
            *p = func_00121310(d);
        }
        f = 1;
        p++;
        n++;
    }
    func_00120820((u8 *)out, "\\%s;1", buf);
}
