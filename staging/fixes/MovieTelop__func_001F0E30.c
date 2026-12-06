/* Fix file, batch 102 (study: how MWCC numbers compiler values).
   func_001F0E30 (0x1F0E30, 0x3B0) -- MATCH. Replaces the parked attempt
   nonmatching/MovieTelop/func_001F0E30.c (batch 42: 96.2%, 11 bad). Two changes to its best form:
   (1) the block offset is a named local, `int off = D_00582DD8[0];` declared first, used in
       `hdr = D_0039C5EC + (off & ~3)` and written back as `D_00582DD8[0] = off + 8;` (in place of
       `D_00582DD8[0] += 8`). A named local ranks before the unnamed CSE value of the D_0039C5EC
       load, so off gets t3 and the base t1 as in the original (7 bad -> 0). Naming the base
       too (`u8 *base`) brings the 7 back.
   (2) `line = 0;` stands BEFORE the cnt pair `D_00582DC0[0] = 0; D_00582DC1[0] = 0;` (the
       original: lui v0; sb DC0; lui v0; sb DC1; ours had the two luis interleaved; 4 bad -> 0).
   Checked against src/MovieTelop.c (commit 77afdeb, INCLUDE_ASM line) with a snapshot of
   include/ and again with the live include/:
     tools/dk.sh python3 tools/mwcc_try.py src/MovieTelop.c --variants staging/fixes/MovieTelop__func_001F0E30.c
     -> fix  MATCH  0 bad  comp 234  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/MovieTelop.c staging/fixes/MovieTelop__func_001F0E30.c fix --func-only
   then add the four externs below to the unit's extern list by hand (they are the labels the
   original's relocations use: D_00582DA0 / DA4 / DC0 / DC1 inside D_00582B90; the harness
   reports no inconsistent data; no new data), delete this file,
   nonmatching/MovieTelop/func_001F0E30.c and the PARKED comment above the INCLUDE_ASM line,
   update the Status line at the top of the unit (15/16) and check with --data. */
extern u8 D_00582DC0[];
extern u8 D_00582DC1[];
extern int D_00582DA0[];
extern int D_00582DA4[];
//@ func_001F0E30 0x1F0E30
//== fix
void func_001F0E30(void)
{
    int off = D_00582DD8[0];
    int len = 1;
    int *hdr = (int *)((u8 *)D_0039C5EC + (off & ~3));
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
    D_00582DD8[0] = off + 8;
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
    line = 0;
    D_00582DC0[0] = 0;
    D_00582DC1[0] = 0;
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
